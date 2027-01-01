"""Verify the public Store as data. No DLL or Lua code is run by this check."""
from argparse import ArgumentParser
from base64 import b64decode
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
import re
from urllib.request import urlopen
from zipfile import ZipFile

from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.asymmetric import ec, utils

ROOT = Path(__file__).resolve().parents[1]
PLUGINS = ROOT / 'plugins'
URL = 'https://raw.githubusercontent.com/IKurokami/YadaMusic/plugin-store/'
FIELDS = set('id name author version description changes category edition license api permissions review'.split())
HEX = re.compile(r'[a-f0-9]{64}')
KEY = ec.EllipticCurvePublicKey.from_encoded_point(
    ec.SECP256R1(), b'\x04' + bytes.fromhex((PLUGINS / 'store-key.txt').read_text().strip()))


def check(condition, message):
    if not condition:
        raise ValueError(message)


def canonical(data):
    return json.dumps(data, ensure_ascii=False, sort_keys=True, separators=(',', ':'), allow_nan=False).encode()


def digest(data):
    return sha256(data).hexdigest()


def verify(obj):
    body = dict(obj)
    sig = bytes.fromhex(body.pop('signature'))
    check(len(sig) == 64, 'Bad signature size')
    der = utils.encode_dss_signature(int.from_bytes(sig[:32], 'big'), int.from_bytes(sig[32:], 'big'))
    KEY.verify(der, canonical(body), ec.ECDSA(hashes.SHA256()))


def directory(index):
    verify(index)
    check(set(index) == {'schema', 'revision', 'blocked', 'plugins', 'signature'}, 'Unexpected directory fields')
    check(index['schema'] == 2 and 0 < index['revision'] <= 0xffffffff, 'Bad revision')
    check(0 < len(index['plugins']) <= 256, 'Bad directory size')
    seen = set()
    for item in index['plugins']:
        name = item['id']
        check(re.fullmatch('[a-z][a-z0-9-]{0,47}', name) and name not in seen and
              name not in index['blocked'], f'Invalid, withdrawn or duplicate entry {name}')
        seen.add(name)
        expected = FIELDS | {'object', 'bytes', 'count'}
        check(set(item) in (expected, expected | {'services'}), f'Payload in index for {name}')
        check(HEX.fullmatch(item['object']) and item['bytes'] > 0 and item['count'] > 0, name)
        check(('native' in item['permissions']) == name.startswith('native-'), name)
        check(item['edition'] in ('full', 'lite', 'both') and item['review'] >= 0, name)
    return seen


def native(entry):
    verify(entry)
    name = entry['id']
    check(entry['abi'] == 1 and 'native' in entry['permissions'], name)
    meta = json.loads(entry['project']['plugin.json'])
    check(all(entry.get(k) == v for k, v in meta.items()), 'Metadata mismatch')
    spec = json.loads(entry['project']['package.json'])
    check(set(entry['artifacts']) == set(spec['payload']), 'Payload mismatch')
    check(set(entry['project']) == set(spec['project']), 'Source mismatch')
    check('plugin.dll' in entry['artifacts'], 'Missing module')
    for file, h in entry['artifacts'].items():
        check(re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9._-]{0,62}', file) and HEX.fullmatch(h), 'Invalid artifact')


def verify_package(item, get_object):
    name = item['id']
    data = get_object(item['object'])
    p = json.loads(data)
    check(len(data) <= 262144 and canonical(p) == data, f'Invalid manifest {name}')
    check(all(item[k] == p[k] for k in FIELDS) and item.get('services') == p.get('services'), name)
    objects = {item['object']: data}
    if 'native' in item['permissions']:
        native(p)
        for filename, h in p['artifacts'].items():
            objects[h] = get_object(h)
            if filename.lower().endswith(('.dll', '.exe')):
                check(objects[h].startswith(b'MZ'), f'Bad Windows binary {filename}')
        count = len(p['project']) + len(p['artifacts']) + len(p.get('images', {}))
    else:
        check('artifacts' not in p and 'project' not in p, name)
        check((p['api'] == 1 and p.get('effects') and 'source' not in p and 'files' not in p) or
              (p['api'] == 2 and p.get('source') and 'files' not in p) or
              (p['api'] == 3 and 'main.lua' in p['files'] and 'source' not in p), name)
        for k, value in p.get('files', {}).items():
            if k.endswith('.png'):
                check(b64decode(value, validate=True).startswith(b'\x89PNG\r\n\x1a\n'), k)
        count = len(p.get('files', {'plugin.json': ''}))
    check(item['bytes'] == sum(map(len, objects.values())) and item['count'] == count, 'Size mismatch')
    return p, objects


def check_kits(store, item, p, objects):
    name = item['id']
    for folder in ('source', 'offline'):
        checksums = {line.split()[1]: line.split()[0]
                     for line in (store / folder / 'SHA256SUMS.txt').read_text().splitlines()}
        data = (store / folder / (name + '.zip')).read_bytes()
        check(digest(data) == checksums[name + '.zip'], f'Bad {folder} ZIP {name}')
        with ZipFile(BytesIO(data)) as z:
            paths = set(z.namelist())
            check(len(paths) == len(z.namelist()) and all(
                not s.startswith('/') and '\\' not in s and ':' not in s and '..' not in s.split('/')
                for s in paths), f'Unexpected archive path {name}')
            if folder == 'offline':
                check(paths == {'PluginStore/index.json'} | {'PluginStore/objects/' + h for h in objects}, name)
                subset = json.loads(z.read('PluginStore/index.json'))
                check(directory(subset) == {name} and subset['plugins'] == [item], f'Wrong kit {name}')
                for h, content in objects.items():
                    check(z.read('PluginStore/objects/' + h) == content, f'Wrong kit object {h}')
            else:
                prefix = 'plugins/' + ('native/' if 'project' in p else 'entries/') + name + '/'
                check('LICENSE' in paths and prefix + 'plugin.json' in paths, f'Source incomplete {name}')
                files = dict(p.get('project', p.get('files', {})))
                files.update(p.get('images', {}))
                if 'project' not in p and p['api'] == 2:
                    files['main.lua'] = p['source']
                for file, value in files.items():
                    raw = b64decode(value, validate=True) if file.endswith('.png') else value.encode()
                    check(z.read(prefix + file) == raw and (store / prefix / file).read_bytes() == raw,
                          f'Source mismatch {name}/{file}')


def check_player(player, index):
    exe = player.read_bytes()
    check(b'"schema": 2' in exe and index['signature'].encode() in exe, 'Player lacks the signed directory')
    # Distinct code and asset fragments are stronger evidence than plugin names,
    # which intentionally occur in listing metadata and host view adapters.
    candidates = list((PLUGINS / 'native').glob('*/plugin.*'))
    candidates += [PLUGINS / 'native/native-remote/remote.html', PLUGINS / 'native/native-spotify/session.h',
                   PLUGINS / 'native/native-spotify/client.h', PLUGINS / 'native/native-spotify/parsers.h']
    candidates += list((PLUGINS / 'entries').glob('*/*'))
    for path in candidates:
        if not path.is_file() or path.suffix == '.json':
            continue
        data = path.read_bytes()
        if path.suffix != '.png':
            data = data.replace(b'\r\n', b'\n')
        check(data not in exe, f'Embedded plugin content {path}')
    check(not any((player.parent / n).exists() for n in ('PluginStore', 'PluginPackages', 'plugins')),
          'Remove optional content from the player distribution')


def validate(store=None, online=False, player=None):
    fallback = json.loads((PLUGINS / 'store-index.json').read_bytes())
    ids = directory(fallback)
    expected = {f.parent.name for f in (PLUGINS / 'native').glob('*/plugin.json')}
    expected |= {p['id'] for p in json.loads((PLUGINS / 'catalog.json').read_bytes())['plugins']}
    check(ids == expected, f'Project/index mismatch {ids ^ expected}')
    legacy = json.loads((PLUGINS / 'market.json').read_bytes())
    check(legacy['schema'] == 1 and 0 < len(legacy['packages']) <= 128, 'Bad legacy input')
    for entry in legacy['packages']:
        native(entry)
    if player:
        check_player(player, fallback)
    if not (store or online):
        print(f'OK: signed fallback, {len(ids)} listings, {len(legacy["packages"])} legacy signatures')
        return
    def fetch(path, limit=64 << 20):
        if online:
            with urlopen(URL + path, timeout=60) as response:
                data = response.read(limit + 1)
        else:
            data = (store / path).read_bytes()
        check(0 < len(data) <= limit, f'Invalid length {path}')
        return data
    index = json.loads(fetch('index.json', 2 << 20))
    directory(index)
    check(index['revision'] >= fallback['revision'], 'Remote revision is stale')
    if index['revision'] == fallback['revision']:
        check(index == fallback, 'Revision conflict')
    seen = {}
    def get_object(h):
        check(HEX.fullmatch(h), 'Invalid object name')
        if h not in seen:
            seen[h] = fetch('objects/' + h)
            check(digest(seen[h]) == h, f'Bad object {h}')
        return seen[h]
    for item in index['plugins']:
        package, blobs = verify_package(item, get_object)
        if store:
            check_kits(store, item, package, blobs)
        print(item['id'], item['version'], len(blobs), 'objects verified')
    print('OK:', len(index['plugins']), 'packages,', len(seen), 'unique objects')


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--online', action='store_true')
    parser.add_argument('--store', type=Path, help='Local staged directory for archive and payload verification')
    parser.add_argument('--player', type=Path, help='Built Windows player, without offline kits')
    args = parser.parse_args()
    validate(args.store, args.online, args.player)
