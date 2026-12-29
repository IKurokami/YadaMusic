"""Build a local, manually reviewed Windows Store feed. Requires cryptography."""
from pathlib import Path
from argparse import ArgumentParser
import base64
import hashlib
import json
from cryptography.hazmat.primitives import hashes, serialization as ser
from cryptography.hazmat.primitives.asymmetric import ec, utils


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["init", "add"])
    parser.add_argument("--key", type=Path, required=True)
    parser.add_argument("--market", type=Path)
    parser.add_argument("--project", type=Path)
    parser.add_argument("--bin", type=Path)
    args = parser.parse_args()
    if args.action == "init":
        key = ec.generate_private_key(ec.SECP256R1())
        with args.key.open("xb") as out:
            out.write(key.private_bytes(ser.Encoding.PEM, ser.PrivateFormat.PKCS8, ser.NoEncryption()))
        print(key.public_key().public_bytes(ser.Encoding.X962, ser.PublicFormat.UncompressedPoint)[1:].hex())
        return
    if not (args.market and args.project and args.bin):
        parser.error("add requires --market, --project and --bin")
    market = args.market
    if args.key.resolve().is_relative_to(market.resolve()):
        parser.error("Keep signing keys outside the Store")
    key = ser.load_pem_private_key(args.key.read_bytes(), password=None)
    meta = json.loads((args.project / "plugin.json").read_bytes())
    if not meta['id'].startswith('native-') or 'native' not in meta['permissions']:
        parser.error('Expected a native plugin manifest')
    spec = json.loads((args.project / "package.json").read_bytes())
    if 'plugin.dll' not in spec['payload']:
        parser.error("Missing plugin.dll")
    objects = market / "objects"
    objects.mkdir(exist_ok=True, parents=True)
    meta["abi"] = 1
    meta["artifacts"] = {}
    meta["project"] = {}
    for category, directory in [('project', args.project), ('payload', args.bin)]:
        for name in spec[category]:
            path = (directory / name).resolve()
            if not path.is_relative_to(directory.resolve()) or '\\' in name or '..' in name:
                parser.error('Unsafe package path')
            if category == 'project':
                meta['project'][name] = path.read_text(encoding='utf8')
            else:
                if path.name != name:
                    parser.error('Payload must contain plain filenames')
                data = path.read_bytes()
                digest = hashlib.sha256(data).hexdigest()
                meta['artifacts'][name] = digest
                obj = objects / digest
                if not obj.exists() or obj.read_bytes() != data:
                    tmp = obj.with_suffix('.new')
                    tmp.write_bytes(data)
                    tmp.replace(obj)
    for name in spec.get('images', []):
        path = (args.project / name).resolve()
        if not path.is_relative_to(args.project.resolve()) or path.name != name or not name.endswith('.png'):
            parser.error('Expected a PNG filename')
        meta.setdefault('images', {})[name] = base64.b64encode(path.read_bytes()).decode('ascii')
    payload = json.dumps(meta, ensure_ascii=False, sort_keys=True, separators=(',', ':')).encode()
    if len(payload) > 261980:
        parser.error('Metadata and sources must fit in 256 KiB')
    signature = key.sign(payload, ec.ECDSA(hashes.SHA256()))
    meta["signature"] = ''.join(f'{n:064x}' for n in utils.decode_dss_signature(signature))
    catalog = market / "catalog.json"
    feed = json.loads(catalog.read_bytes()) if catalog.exists() else dict(schema=1, packages=[])
    feed['packages'] = [p for p in feed['packages'] if p["id"] != meta["id"]] + [meta]
    tmp = catalog.with_suffix(".new")
    tmp.write_text(json.dumps(feed, ensure_ascii=False), encoding="utf8")
    tmp.replace(catalog)
    print(meta["id"], meta["version"], catalog)


if __name__ == "__main__":
    main()
