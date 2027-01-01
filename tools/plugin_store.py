# SPDX-License-Identifier: GPL-3.0-only
"""Assemble a reviewed, signed Store directory. This tool never commits or pushes."""
from argparse import ArgumentParser
from base64 import b64decode
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
import re
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec, utils

ROOT = Path(__file__).resolve().parents[1]
PLUGINS = ROOT / 'plugins'
LISTING = 'id name author version description changes category edition license api permissions review'.split()
SDK = 'yada.hpp yada_plugin.h yada_live.h yada_providers.h yada_mix_settings.h yada_catalog.h yada_catalog_json.h yada_surface.h'.split()
LIMIT = 256 * 1024


def check(condition, message):
    if not condition:
        raise ValueError(message)


def canonical(obj):
    return json.dumps(obj, sort_keys=True, separators=(',', ':'), ensure_ascii=False, allow_nan=False).encode()


def digest(data):
    return sha256(data).hexdigest()


def load(path):
    return json.loads(path.read_bytes())


def safe_name(name):
    check(re.fullmatch(r'[a-zA-Z0-9][a-zA-Z0-9_.-]{0,79}', name) and '..' not in name and
          not name.endswith('.'), f'Unsafe filename {name!r}')
    return name


def read_file(folder, name, maximum=64 << 20):
    path = folder / safe_name(name)
    check(path.resolve().parent == folder.resolve() and path.is_file() and not path.is_symlink(),
          f'Expected a regular file inside {folder}: {name}')
    data = path.read_bytes()
    check(0 < len(data) <= maximum, f'Invalid size: {name}')
    return data


def write(path, data):
    path.parent.mkdir(exist_ok=True, parents=True)
    if path.exists() and path.read_bytes() == data:
        return
    tmp = path.with_name(path.name + '.new')
    with tmp.open('xb') as stream:
        stream.write(data)
    tmp.replace(path)


def archive(files):
    output = BytesIO()
    with ZipFile(output, 'w', compression=ZIP_DEFLATED) as z:
        for name, data in sorted(files.items()):
            info = ZipInfo(name, (2000, 1, 1, 0, 0, 0))
            info.create_system = 3
            info.external_attr = 0o100644 << 16
            z.writestr(info, data, compress_type=ZIP_DEFLATED, compresslevel=9)
    return output.getvalue()


def public_key(path):
    xy = bytes.fromhex(path.read_text().strip())
    check(len(xy) == 64, 'Expected the pinned P-256 public key')
    return ec.EllipticCurvePublicKey.from_encoded_point(ec.SECP256R1(), b'\x04' + xy)


def verify(obj, public):
    unsigned = dict(obj)
    sig = bytes.fromhex(unsigned.pop('signature'))
    check(len(sig) == 64, 'Bad signature length')
    signature = utils.encode_dss_signature(int.from_bytes(sig[:32], 'big'), int.from_bytes(sig[32:], 'big'))
    public.verify(signature, canonical(unsigned), ec.ECDSA(hashes.SHA256()))


def sign(obj, key):
    check('signature' not in obj, 'Refusing to re-sign an existing signature')
    raw = key.sign(canonical(obj), ec.ECDSA(hashes.SHA256(), deterministic_signing=True))
    return dict(obj, signature=''.join(f'{n:064x}' for n in utils.decode_dss_signature(raw)))


def description(package, blobs):
    raw = canonical(package)
    check(len(raw) <= LIMIT, f'Manifest exceeds 256 KiB: {package["id"]}')
    sha = digest(raw)
    blobs[sha] = raw
    result = {k: package[k] for k in LISTING}
    if 'services' in package:
        result['services'] = package['services']
    result.update(object=sha, bytes=sum(map(len, blobs.values())),
                  count=len(package.get('files', package.get('project', {'plugin.json': ''}))) +
                        len(package.get('images', {})) + len(package.get('artifacts', {})))
    return result


def native_package(project, binaries, key, previous):
    meta = load(project / 'plugin.json')
    check(meta['id'] == project.name and project.name.startswith('native-') and
          'native' in meta['permissions'] and meta['api'] == 2 and meta['review'] >= 0,
          f'Invalid native manifest: {project}')
    check(not set(meta).intersection({'signature', 'project', 'artifacts', 'abi'}), 'Unexpected package fields')
    spec = load(project / 'package.json')
    check('plugin.dll' in spec['payload'] and 'plugin.json' in spec['project'] and
          meta['source'] in spec['project'], 'Incomplete project')
    for kind, maximum in [('project', 64), ('payload', 16)]:
        names = spec[kind]
        check(0 < len(names) <= maximum and len({x.lower() for x in names}) == len(names),
              f'Invalid {kind} filenames')
    sources = {name: read_file(project, name, LIMIT).decode().replace('\r\n', '\n')
               for name in spec['project']}
    artifacts, blobs = {}, {}
    for name in spec['payload']:
        check(len(name) < 64 and name.lower() != 'receipt.json', 'Invalid artifact name')
        data = previous[name] if name in previous else read_file(binaries, name)
        artifacts[name] = digest(data)
        blobs[artifacts[name]] = data
    if spec.get('images'):
        from base64 import b64encode
        meta['images'] = {name: b64encode(read_file(project, name, LIMIT)).decode()
                          for name in spec['images']}
    return sign(dict(meta, abi=1, artifacts=artifacts, project=sources), key), blobs


def project_files(p):
    if 'project' in p:
        src = {safe_name(k): v.encode() for k, v in p['project'].items()}
        for name, value in p.get('images', {}).items():
            src[safe_name(name)] = b64decode(value, validate=True)
        return src
    # Exact source as delivered to the Lua VM, without base64-wrapped images.
    src = {safe_name(k): b64decode(v, validate=True) if k.endswith('.png') else v.encode()
           for k, v in p.get('files', {}).items()}
    if p['api'] == 2:
        src['main.lua'] = p['source'].encode()
    manifest = {k: v for k, v in p.items() if k not in ('files', 'review', 'source')}
    src['plugin.json'] = (json.dumps(manifest, ensure_ascii=False, indent=2) + '\n').encode()
    return src


def version(s):
    check(re.fullmatch(r'\d+\.\d+\.\d+', s), f'Invalid version {s}')
    return tuple(int(x) for x in s.split('.'))


def build(args):
    base, out = args.base.resolve(), args.output.resolve()
    check(out != ROOT and out != base and not out.is_relative_to(base),
          'Use a separate empty staging directory, outside the live Store')
    check(not out.exists() or not any(out.iterdir()), 'Staging directory must be empty')
    key_path = args.key.resolve()
    check(all(not key_path.is_relative_to(p) for p in (out, ROOT, base)),
          'Keep the private key outside the project, output and Store')
    key = serialization.load_pem_private_key(key_path.read_bytes(), password=None)
    public = public_key(PLUGINS / 'store-key.txt')
    check(key.public_key().public_numbers() == public.public_numbers(), 'Signing key does not match player')
    old = {}
    if (base / 'index.json').exists():
        prev = load(base / 'index.json')
        verify(prev, public)
        check(args.revision > prev['revision'], 'Increase the Store revision')
        old = {p['id']: p for p in prev['plugins']}
    lua = load(PLUGINS / 'catalog.json')
    check(lua['schema'] == 1 and 0 < args.revision <= 0xffffffff, 'Invalid revision')
    config = load(PLUGINS / 'store-projects.json')
    built = config['build']
    check(len(set(built)) == len(built), 'Duplicate build project')
    check(len(lua['plugins']) + len(built) <= 256, 'Too many projects')
    submissions = [(p, {}) for p in lua['plugins']]
    released = {}
    for p in load(PLUGINS / 'market.json')['packages']:
        verify(p, public)
        blobs = {h: read_file(base / 'objects', h) for h in p['artifacts'].values()}
        check(all(digest(data) == h for h, data in blobs.items()), 'Invalid base object')
        released[p['id']] = (p, blobs)
    for plugin_id in built:
        safe_name(plugin_id)
        prior = {}
        # Reuse exact public bytes for already published versions, including
        # DLLs with a compiler timestamp. Reconstruct the manifest from the
        # local sources and reject changes without a version bump below.
        local = load(PLUGINS / 'native' / plugin_id / 'plugin.json')
        if plugin_id in old and local['version'] == old[plugin_id]['version']:
            h = old[plugin_id]['object']
            raw = read_file(base / 'objects', h, LIMIT)
            check(digest(raw) == h, f'Invalid published manifest for {plugin_id}')
            current = json.loads(raw)
            verify(current, public)
            check(current['id'] == plugin_id and current['version'] == local['version'], 'Wrong published package')
            for filename, sha in current['artifacts'].items():
                data = read_file(base / 'objects', sha)
                check(digest(data) == sha, f'Invalid published artifact for {plugin_id}/{filename}')
                prior[filename] = data
        for filename in config.get('reuse', {}).get(plugin_id, []):
            meta, data = released[plugin_id]
            prior.setdefault(filename, data[meta['artifacts'][filename]])
        submissions.append(native_package(PLUGINS / 'native' / plugin_id, args.bin / plugin_id, key, prior))
    submissions.extend(item for name, item in released.items() if name not in built)

    entries = {}
    kits, source_zips = {}, {}
    sdk = {f'plugins/sdk/{n}': read_file(PLUGINS / 'sdk', n).replace(b'\r\n', b'\n') for n in SDK}
    license_text = (ROOT / 'LICENSE').read_bytes().replace(b'\r\n', b'\n')
    for p, blobs in submissions:
        name = p['id']
        check(re.fullmatch('[a-z][a-z0-9-]{0,47}', name) and name not in entries and
              name not in lua['blocked'] and p['review'] >= 0, f'Invalid or duplicate id: {name}')
        check(all(digest(v) == k for k, v in blobs.items()), f'Invalid artifact for {name}')
        native = 'native' in p['permissions']
        check(native == name.startswith('native-'), f'Wrong plugin type: {name}')
        if native:
            verify(p, public)
            check(p['abi'] == 1 and 'plugin.dll' in p['artifacts'], 'Invalid ABI')
            check(set(p['artifacts'].values()) == set(blobs), 'Missing artifacts')
        else:
            check((p['api'] == 1 and p.get('effects') and 'source' not in p and 'files' not in p) or
                  (p['api'] == 2 and p.get('source') and 'files' not in p) or
                  (p['api'] == 3 and 'main.lua' in p['files'] and 'source' not in p), 'Invalid community package')
        item = description(p, blobs)
        if name in old:
            prior = old[name]
            check(prior['author'] == p['author'] and
                  (version(p['version']) > version(prior['version']) or prior == item),
                  f'Bump the version of {name} before changing content')
        entries[name] = item
        for h, data in blobs.items():
            write(out / 'objects' / h, data)
        prefix = 'plugins/' + ('native/' if native else 'entries/') + name + '/'
        files = {prefix + filename: data for filename, data in project_files(p).items()}
        for filename, data in files.items():
            write(out / filename, data)
        if native:
            files.update(sdk)
        files['LICENSE'] = license_text
        source_zips[name] = archive(files)
        subset = sign(dict(schema=2, revision=args.revision, blocked=lua['blocked'], plugins=[item]), key)
        kit = {'PluginStore/index.json': canonical(subset)}
        kit.update({'PluginStore/objects/' + h: data for h, data in blobs.items()})
        kits[name] = archive(kit)
        print(f'{name:26} {p["version"]:10} {len(blobs):2} objects  {item["bytes"]:9} bytes')

    native_sources = {p.parent.name for p in (PLUGINS / 'native').glob('*/plugin.json')}
    check(native_sources == {n for n in entries if n.startswith('native-')}, 'Unlisted or missing native plugin')
    check(0 < len(entries) <= 256, 'Invalid number of packages')
    for folder, packages in [('source', source_zips), ('offline', kits)]:
        checksums = []
        for name, data in sorted(packages.items()):
            write(out / folder / (name + '.zip'), data)
            checksums.append(f'{digest(data)}  {name}.zip\n')
        write(out / folder / 'SHA256SUMS.txt', ''.join(checksums).encode())
    for filename, data in sdk.items():
        write(out / filename, data)
    write(out / 'LICENSE', license_text)
    write(out / 'plugins/store-key.txt', (PLUGINS / 'store-key.txt').read_bytes().strip() + b'\n')
    index = sign(dict(schema=2, revision=args.revision, blocked=lua['blocked'], plugins=list(entries.values())), key)
    verify(index, public)
    write(out / 'index.json', (json.dumps(index, ensure_ascii=False, indent=2) + '\n').encode())
    print(f'Checked and signed {len(entries)} packages for revision {args.revision}')


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--base', required=True, type=Path, help='Existing plugin-store worktree')
    parser.add_argument('--output', required=True, type=Path, help='Empty release staging directory')
    parser.add_argument('--key', required=True, type=Path, help='Offline P-256 signing key')
    parser.add_argument('--bin', required=True, type=Path, help='Path to store-packages')
    parser.add_argument('--revision', required=True, type=int)
    build(parser.parse_args())
