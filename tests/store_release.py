"""Check the signed Store without loading or executing any submitted binaries."""
from pathlib import Path
import argparse
import hashlib
import json
import re
import urllib.request
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.asymmetric import ec, utils

ROOT = Path(__file__).resolve().parents[1] / "plugins"


def check(condition, message):
    if not condition:
        raise ValueError(message)


def validate(online):
    public = bytes.fromhex((ROOT / "store-key.txt").read_text().strip())
    key = ec.EllipticCurvePublicKey.from_encoded_point(ec.SECP256R1(), b"\x04" + public)
    market = json.loads((ROOT / "market.json").read_bytes())
    check(market["schema"] == 1 and 0 < len(market["packages"]) <= 128, "Bad feed")
    seen = set()
    fetched = set()
    for entry in market["packages"]:
        signature = bytes.fromhex(entry.pop("signature"))
        check(len(signature) == 64, "Invalid signature size")
        der = utils.encode_dss_signature(int.from_bytes(signature[:32], "big"),
                                         int.from_bytes(signature[32:], "big"))
        data = json.dumps(entry, sort_keys=True, ensure_ascii=False, separators=(",", ":")).encode()
        key.verify(der, data, ec.ECDSA(hashes.SHA256()))
        name = entry["id"]
        check(re.fullmatch("native-[a-z0-9-]+", name) and name not in seen, "Invalid ID")
        seen.add(name)
        check(entry["abi"] == 1 and "native" in entry["permissions"], name)
        # The signed package can lag the source on main between releases.
        meta = json.loads(entry["project"]["plugin.json"])
        check(all(entry.get(k) == v for k, v in meta.items()), "Metadata mismatch")
        spec = json.loads(entry["project"]["package.json"])
        check(set(entry["artifacts"]) == set(spec["payload"]), "Payload mismatch")
        check(set(entry["project"]) == set(spec["project"]), "Source mismatch")
        check("plugin.dll" in entry["artifacts"], "Missing module")
        for digest in entry["artifacts"].values():
            check(re.fullmatch("[0-9a-f]{64}", digest), "Invalid object ID")
            if online and digest not in fetched:
                url = "https://raw.githubusercontent.com/IKurokami/YadaMusic/plugin-store/objects/" + digest
                with urllib.request.urlopen(url, timeout=45) as response:
                    blob = response.read((64 << 20) + 1)
                check(0 < len(blob) <= 64 << 20 and hashlib.sha256(blob).hexdigest() == digest, digest)
                fetched.add(digest)
        print(name, entry["version"], "verified")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--online", action="store_true")
    validate(parser.parse_args().online)
