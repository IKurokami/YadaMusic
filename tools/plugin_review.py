"""Review data only. Never import, evaluate or build submitted plugins."""
import argparse
import base64
from pathlib import Path
import json
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
STORE = ROOT / "plugins"
CATALOG = STORE / "catalog.json"
OWNER = "IKurokami"
REPO = OWNER + "/YadaMusic"
ID = r"[a-z][a-z0-9-]{0,47}"
VERSION = r"(?:0|[1-9][0-9]{0,5})"
PERMS = set("theme player.layout track.read playback.control queue.read queue.control "
            "lyrics.read library.read ui navigation audio storage overlay music.source window.read playlists.read library.control room.read local.textures "
            "audio.spectrum audio.beat track.palette stats.read remix.read remix.control playback.loop playback.speed".split())
FIELDS = dict(name=72, author=39, description=360, category=24, license=40, changes=480)


def need(condition, message):
    if not condition:
        raise ValueError(message)


def unique(pairs):
    obj = dict(pairs)
    need(len(obj) == len(pairs), "Duplicate JSON key")
    return obj


def parse(data):
    return json.loads(data.decode("utf-8"), object_pairs_hook=unique)


def encode(obj):
    return (json.dumps(obj, indent=2, ensure_ascii=False, allow_nan=False) + "\n").encode()


def text(value, length):
    need(isinstance(value, str) and 0 < len(value.encode()) <= length and
         value.isprintable(), "Invalid text or field length")


def version(value):
    need(re.fullmatch(rf"{VERSION}\.{VERSION}\.{VERSION}", value), "Use x.y.z")
    return tuple(map(int, value.split(".")))


def valid_id(key):
    need(re.fullmatch(ID, key) and not key.startswith("native-"), "Invalid or reserved ID")


def package(key, files, author, review):
    valid_id(key)
    need(len(files["plugin.json"]) <= 16384, "Manifest too large")
    p = parse(files["plugin.json"])
    need(set(p) == set(FIELDS) | {"id", "version", "edition", "api", "permissions",
                                  "settings", "effects"} | (set(p)&{"sources","events","panels"}), "Unexpected or missing fields")
    for field, size in FIELDS.items():
        text(p[field], size)
    need(p["id"] == key and p["author"] == author and re.fullmatch("[a-zA-Z0-9-]+", author),
         "Use the directory ID and exact GitHub login")
    need(type(review) is int and (0 < review < 2**31 or review == 0 and author == OWNER),
         "Missing review")
    version(p["version"])
    need(p["edition"] in ("full", "lite", "both"), "Unknown edition")
    need(type(p["api"]) is int and p["api"] in (1, 2, 3), "Unknown API")
    perms = p["permissions"]
    need(type(perms) is list and len(set(perms)) == len(perms) and set(perms) <= PERMS,
         "Unknown, duplicate or privileged permission")
    need(type(p["settings"]) is list and len(p["settings"]) <= (48 if p["api"]==3 else 12), "Too many settings")
    options = {}
    for opt in p["settings"]:
        need({"key","label","choices"} <= set(opt) <= {"key","label","choices","group","type","hint","default","when","fullOnly"}, "Invalid setting")
        if p["api"] < 3:
            need(len(opt)==3, "Rich settings require API 3")
        if "group" in opt:
            text(opt["group"],48)
        if "hint" in opt:
            text(opt["hint"],160)
        kind=opt.get("type","choice")
        need(kind in ("choice","range","toggle","color","text"), "Unknown control")
        text(opt["label"], 56)
        name, choices = opt["key"], opt["choices"]
        need(re.fullmatch(ID, name) and len(name) <= 32 and name not in options, "Invalid key")
        need(type(choices) is list and (len(choices)==1 if kind=="text" else 2 <= len(choices) <= (64 if p["api"]==3 else 20)), "Invalid choices")
        for choice in choices:
            text(choice, 64)
        need(len(set(choices)) == len(choices), "Repeated choice")
        if kind=="toggle":
            need(set(choices)=={"Off","On"}, "Expected On/Off")
        if kind=="color":
            need(all(re.fullmatch("#[a-fA-F0-9]{6}", c) for c in choices), "Invalid swatch")
        if "when" in opt:
            text(opt["when"],97)
            dep, sep, expected=opt["when"].partition("=")
            need(sep and expected in options.get(dep,[]), "Unknown setting condition")
        if "fullOnly" in opt:
            need(kind=="choice" and len(choices)>2 and opt["fullOnly"]==choices[-1], "Invalid Full choice")
        if "default" in opt:
            need(opt["default"] in choices and opt["default"]!=opt.get("fullOnly"), "Invalid default")
        options[name] = choices
    effects = p["effects"]
    need(type(effects) is dict and set(effects) <= {"order", "accent", "dock"}, "Unknown effect")
    if "dock" in effects:
        need(p["api"]==3 and "player.layout" in perms and effects["dock"]=="bottom","Invalid dock")
    if "order" in effects:
        need("player.layout" in perms and effects["order"] == "artist", "Invalid order")
    if "accent" in effects:
        v = effects["accent"]
        if v.startswith("$"):
            need(v[1:] in options and len(options[v[1:]])>1,"Choose a fixed color setting")
        colors = options[v[1:]] if v.startswith("$") else [v]
        need("theme" in perms and all(re.fullmatch("#[a-fA-F0-9]{6}", c) for c in colors),
             "Invalid accent")
    if "panels" in p:
        need(p["api"]==3 and "ui" in perms and type(p["panels"]) is list and len(p["panels"])<=12,"Invalid panels")
        for panel in p["panels"]:
            need(set(panel)<={"heading","text","image"}, "Unexpected panel field")
            text(panel["heading"],64)
            if "text" in panel:
                text(panel["text"],512)
            if "image" in panel:
                need(panel["image"].endswith(".png") and panel["image"] in files, "Panel image not bundled")
    if "events" in p:
        events=p["events"]
        need(type(events) is list and p["api"]==3 and len(events)<=32 and len(set(events))==len(events)
             and all(re.fullmatch(ID,k) for k in events), "Invalid event subscription")
    if "sources" in p:
        need(p["api"]==3 and "music.source" in perms and type(p["sources"]) is list and
             len(p["sources"])<=64, "Sources require API 3 and music.source")
        for row in p["sources"]:
            need(set(row)=={"title","url"}, "Unexpected source field")
            text(row["title"],80)
            text(row["url"],512)
            match=re.fullmatch(r"https://([a-z0-9.-]+\.[a-z]{2,})/[^ @#\\]*",row["url"])
            need(match and not match[1].endswith((".local",".localhost")), "Expected public HTTPS stream")
    if p["api"]<3:
        need(not set(perms)&{"overlay","music.source","local.textures","playlists.read","library.control","window.read","room.read",
                            "audio.spectrum","audio.beat","track.palette","stats.read","remix.read","remix.control","playback.loop","playback.speed"}, "Requires API 3")
    if p["api"] == 3:
        need("main.lua" in files and 2 <= len(files) <= 25, "Missing entry point or too many files")
        bundle={}
        images=0
        for name,raw in sorted(files.items()):
            if name=="plugin.json":
                continue
            need(re.fullmatch(ID+r"\.(lua|png|md)",name), "Use lowercase flat module names")
            if name.endswith(".png"):
                images+=1
                need(images<=8 and 24<len(raw)<=98304 and raw.startswith(b"\x89PNG\r\n\x1a\n\0\0\0\rIHDR")
                     and all(0<int.from_bytes(raw[i:i+4],"big")<=1024 for i in (16,20)), "Invalid PNG")
                bundle[name]=base64.b64encode(raw).decode()
            else:
                need(0<len(raw)<=32768 and b"\0" not in raw and b"\x1b" not in raw, "Invalid text module")
                bundle[name]=raw.decode().replace("\r\n","\n")
        p["files"]=bundle
    elif p["api"] == 1:
        need(set(files) == {"plugin.json"} and effects and set(perms) <= {"theme", "player.layout"},
             "API 1 is declarative only")
    else:
        need(set(files) == {"plugin.json", "main.lua"}, "Expected plugin.json and main.lua")
        source = files["main.lua"]
        need(0 < len(source) <= 32768 and b"\0" not in source and b"\x1b" not in source,
             "Use Lua source up to 32 KiB")
        p["source"] = source.decode("utf-8").replace("\r\n", "\n")
    p["review"] = review
    need(len(encode(p)) <= (262144 if p["api"]==3 else 49152), "Package exceeds size limit")
    return p


def local(key):
    valid_id(key)
    folder = STORE / "entries" / key
    need(not folder.is_symlink(), "Invalid path")
    files = {}
    for path in folder.iterdir():
        need(path.is_file() and not path.is_symlink() and path.stat().st_size <= 98304,
             "Only regular source files are allowed")
        files[path.name] = path.read_bytes()
    return files


def validate(catalog):
    need(catalog["schema"] == 1 and type(catalog["revision"]) is int and
         0 < catalog["revision"] < 2**32 and len(encode(catalog)) <= 2**21, "Invalid catalog")
    ids = set()
    for p in catalog["plugins"]:
        key = p["id"]
        need(key not in ids, "Duplicate plugin")
        ids.add(key)
        files = {"plugin.json": encode({k: v for k, v in p.items() if k not in ("source", "review","files")})}
        if "files" in p:
            for name,v in p["files"].items():
                files[name]=base64.b64decode(v,validate=True) if name.endswith(".png") else v.encode()
        if "source" in p:
            files["main.lua"] = p["source"].encode()
        need(package(key, files, p["author"], p["review"]) == p, "Package mismatch")
    need(len(ids) <= 256 and type(catalog["blocked"]) is list, "Invalid catalog lists")
    for key in catalog["blocked"]:
        need(re.fullmatch(ID, key), "Invalid block list")
    return ids


def update(catalog, entry):
    key = entry["id"]
    need(key not in catalog["blocked"], "Revoked plugin")
    rows = catalog["plugins"].copy()
    for i, old in enumerate(rows):
        if old["id"] == key:
            need(old["author"] == entry["author"], "Only the original author can update")
            need(version(entry["version"]) > version(old["version"]), "Increase the version")
            need(entry["api"] >= old["api"], "Cannot downgrade API")
            rows[i] = entry
            break
    else:
        rows.append(entry)
    result = dict(catalog, plugins=rows, revision=catalog["revision"] + 1)
    validate(result)
    return result


def reviewed_path(pr, changes, publish):
    need(pr["base"]["repo"]["full_name"] == REPO and pr["base"]["ref"] == "main",
         "Expected a YadaMusic main PR")
    if publish:
        need(pr["merged"] and pr["merged_by"]["login"] == OWNER,
             "The maintainer must merge this PR manually")
    need(len(changes) == pr["changed_files"] and 1 <= len(changes) <= 25, "One plugin per PR")
    ids = set()
    for file in changes:
        match = re.fullmatch(rf"plugins/entries/({ID})/(plugin\.json|{ID}\.(?:lua|png|md))", file["filename"])
        need(match and file["status"] in ("added", "modified","removed"), "Unexpected changes in PR")
        ids.add(match[1])
    need(len(ids) == 1, "One plugin per PR")
    key = ids.pop()
    valid_id(key)
    return key


def api(route):
    return parse(subprocess.check_output(["gh", "api", f"repos/{REPO}/{route}"]))


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT)


def submission(number, catalog, publish):
    need(0 < number < 2**31, "Invalid PR")
    pr = api(f"pulls/{number}")
    changes = api(f"pulls/{number}/files?per_page=100")
    key = reviewed_path(pr, changes, publish)
    sha = pr["head"]["sha"]
    need(re.fullmatch("[a-f0-9]{40}", sha), "Invalid revision")
    git("fetch", "--no-tags", "--depth=1", f"https://github.com/{REPO}.git",
        f"refs/pull/{number}/head")
    need(git("rev-parse", "FETCH_HEAD").decode().strip() == sha, "PR changed. Retry review")
    prefix = f"plugins/entries/{key}/"
    files = {}
    for line in git("ls-tree", "-z", sha, "--", prefix).split(b"\0"):
        if not line:
            continue
        meta, path = line.decode().split("\t", 1)
        mode, kind, blob = meta.split()
        need(mode == "100644" and kind == "blob" and path.startswith(prefix) and
             re.fullmatch(rf"plugin\.json|{ID}\.(?:lua|png|md)",path[len(prefix):]), "Invalid file, mode or symlink")
        need(len(files)<25 and int(git("cat-file", "-s", blob)) <= 98304, "File too large")
        files[path[len(prefix):]] = git("cat-file", "blob", blob)
    entry = package(key, files, pr["user"]["login"], number)
    if publish:
        need(package(key, local(key), entry["author"], number) == entry,
             "Reviewed content does not match main")
    return update(catalog, entry)


def main():
    parser = argparse.ArgumentParser()
    sub = parser.add_subparsers(dest="action", required=True)
    sub.add_parser("check")
    for action in ("review", "publish"):
        sub.add_parser(action).add_argument("pr", type=int)
    for action in ("block", "unblock"):
        sub.add_parser(action).add_argument("id")
    preview = sub.add_parser("preview")
    preview.add_argument("id")
    preview.add_argument("profile", type=Path)
    args = parser.parse_args()
    catalog = parse(CATALOG.read_bytes())
    ids = validate(catalog)
    if args.action == "check":
        for p in catalog["plugins"]:
            need(package(p["id"], local(p["id"]), p["author"], p["review"]) == p,
                 "Source differs from catalog for " + p["id"])
        print("Verified", len(ids), "published entries")
        return
    if args.action == "preview":
        files = local(args.id)
        # A preview is private to a fresh test profile and never enters the catalog.
        author = parse(files["plugin.json"])["author"]
        entry = package(args.id, files, author, 1)
        entry["review"] = -1
        args.profile.mkdir(parents=True, exist_ok=False)
        (args.profile / "plugins.json").write_bytes(encode(dict(schema=1, installed=[
            dict(package=entry, options={}, enabled=True)])))
        print("Open YadaMusic.exe --plugins --profile", args.profile.resolve())
        return
    if args.action in ("review", "publish"):
        catalog = submission(args.pr, catalog, args.action == "publish")
        if args.action == "review":
            print("Data checks passed. Manual review and merge are still required.")
            return
    else:
        need(args.id in ids or args.id in catalog["blocked"] or
             re.fullmatch("native-" + ID, args.id), "Unknown plugin")
        blocked = set(catalog["blocked"])
        (blocked.add if args.action == "block" else blocked.remove)(args.id)
        catalog.update(blocked=sorted(blocked), revision=catalog["revision"] + 1)
    validate(catalog)
    CATALOG.write_bytes(encode(catalog))
    print("Review the catalog diff and commit it to main to distribute revision", catalog["revision"])


if __name__ == "__main__":
    main()
