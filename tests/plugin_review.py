"""Offline tests for publication policy. No GitHub writes or plugin execution."""
import copy
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools import plugin_review as r


class Policy(unittest.TestCase):
    def setUp(self):
        self.catalog = r.parse(r.CATALOG.read_bytes())
        self.files = r.local("b2-spirit")
        self.manifest = r.parse(self.files["plugin.json"])
        self.manifest["version"] = "1.1.1"
        self.pr = dict(base=dict(repo=dict(full_name=r.REPO), ref="main"),
                       merged=True, merged_by=dict(login=r.OWNER), changed_files=1,
                       user=dict(login=r.OWNER), head=dict(sha="c"*40))
        self.changes = [dict(filename="plugins/entries/b2-spirit/plugin.json", status="modified")]

    def entry(self):
        self.files["plugin.json"] = r.encode(self.manifest)
        return r.package("b2-spirit", self.files, self.manifest["author"], 39)

    def test_update(self):
        target = r.update(self.catalog, self.entry())
        self.assertEqual(target["revision"], self.catalog["revision"]+1)
        item = next(p for p in target["plugins"] if p["id"] == "b2-spirit")
        self.assertEqual(item["review"], 39)
        self.assertRaises(ValueError, r.update, target, self.entry())

    def test_live_permissions(self):
        permissions = ["audio.spectrum", "audio.beat", "track.palette", "stats.read",
                       "remix.read", "remix.control", "playback.loop", "playback.speed"]
        self.manifest["permissions"].extend(permissions)
        self.manifest["events"] = ["remix", "room"]
        self.assertTrue(set(permissions) <= set(self.entry()["permissions"]))
        self.manifest["permissions"].append("native")
        self.assertRaises(ValueError, self.entry)

    def test_new(self):
        self.manifest.update(id="fresh", author="guest")
        self.files["plugin.json"] = r.encode(self.manifest)
        item = r.package("fresh", self.files, "guest", 15)
        self.assertEqual(r.update(self.catalog, item)["plugins"][-1], item)
        self.assertRaises(ValueError, r.package, "fresh", self.files, "someone", 15)

    def test_takeover(self):
        self.manifest["author"] = "someone"
        self.assertRaises(ValueError, r.update, self.catalog, self.entry())

    def test_review(self):
        self.assertEqual(r.reviewed_path(self.pr, self.changes, True), "b2-spirit")
        for change in [dict(merged=False), dict(merged_by=dict(login="guest")), dict(changed_files=2)]:
            self.assertRaises(ValueError, r.reviewed_path, dict(self.pr, **change), self.changes, True)
        for name in ["plugins/catalog.json", "../x", "plugins/entries/native-test/main.lua",
                     "plugins/native/native-volume-limit/plugin.inl", ".github/workflows/plugins.yml"]:
            self.changes[0]["filename"] = name
            self.assertRaises(ValueError, r.reviewed_path, self.pr, self.changes, True)

    def test_blocked(self):
        self.catalog["blocked"].append("b2-spirit")
        self.assertRaises(ValueError, r.update, self.catalog, self.entry())

    def test_bad_manifest(self):
        original = copy.deepcopy(self.manifest)
        for changes in [dict(permissions=["native"]), dict(permissions=["shell"]),dict(permissions=["overlay","overlay"]), dict(review=0),
                        dict(source="main.lua"), dict(api=4), dict(version="0.01.0"), dict(api=True),
                        dict(effects={"accent":"#ffff00"}),dict(name="long"*22)]:
            self.manifest = dict(original, **changes)
            self.assertRaises(ValueError, self.entry)
        self.assertRaises(ValueError, r.parse, b'{"id":1,"id":2}')

    def test_multiple_files(self):
        self.files["switches.lua"]=b"return 123"
        self.files["notes.md"]=b"# Hello"
        self.assertIn("switches.lua",self.entry()["files"])
        for name in ["../path.lua","side.dll","switches.zip","/demo.lua","bad.png"]:
            self.files[name]=b"bad"
            self.assertRaises(ValueError,self.entry)
            del self.files[name]

    def test_documented_package(self):
        import re
        docs=(r.STORE / "PACKAGES.md").read_text(encoding="utf-8")
        manifest,main,extra=re.findall(r"```(?:json|lua)\n(.*?)\n```",docs,re.S)
        files={"plugin.json":manifest.encode(),"main.lua":main.encode(),"replay.lua":extra.encode()}
        entry=r.package("my-controls",files,"YourLogin",42)
        self.assertEqual(entry["settings"][0]["type"],"text")
        self.assertIn("replay.lua",entry["files"])
        self.assertEqual(entry["events"],["track","playback"])

    def test_panel_validation(self):
        self.manifest["panels"]=[{"heading":"Preview","image":"missing.png"}]
        self.assertRaises(ValueError,self.entry)
        self.manifest["panels"]=[{"heading":"Preview","image":"cover.png"}]
        self.assertTrue(self.entry()["panels"])
        self.manifest["events"]=["audio","audio"]
        self.assertRaises(ValueError,self.entry)

    def test_music_and_layout(self):
        self.manifest["effects"]={"dock":"bottom"}
        self.manifest["sources"]=[{"title":"Demo","url":"https://example.org/music"}]
        self.assertRaises(ValueError,self.entry)
        self.manifest["permissions"]+=["music.source","player.layout"]
        self.assertTrue(self.entry()["sources"])
        for url in ["file:///demo","https://127.0.0.1/local","http://example.org/music"]:
            self.manifest["sources"][0]["url"]=url
            self.assertRaises(ValueError,self.entry)

    def test_source_limits(self):
        for raw in [b"",b"\x1bLua",b"\0",b"x"*32769]:
            self.files["main.lua"] = raw
            self.assertRaises(ValueError, self.entry)

    def test_reviewed_blob_matches_local(self):
        entry = self.entry()
        def read_git(*args):
            if args[0] == "fetch":
                return b""
            if args[0] == "rev-parse":
                return b"c"*40
            if args[0] == "ls-tree":
                return b"".join(f"100644 blob {i}\tplugins/entries/b2-spirit/{k}\0".encode()
                                for i,k in enumerate(self.files))
            raw = list(self.files.values())[int(args[-1])]
            return str(len(raw)).encode() if args[1]=="-s" else raw

        with patch.object(r, "git", read_git), patch.object(r, "api", side_effect=[self.pr, self.changes]*2), \
                patch.object(r, "local", return_value=dict(self.files)) as local:
            self.assertIn(entry, r.submission(39, self.catalog, True)["plugins"])
            local.return_value["main.lua"] = b"error('changed')"
            self.assertRaises(ValueError, r.submission, 39, self.catalog, True)

    def test_preview_separate_profile(self):
        with TemporaryDirectory() as temp:
            p = Path(temp)/"preview"
            with patch.object(sys, "argv", ["tool", "preview", "b2-spirit", str(p)]):
                r.main()
                self.assertEqual(r.parse((p/"plugins.json").read_bytes())["installed"][0]["package"]["review"], -1)
                self.assertRaises(FileExistsError, r.main)


if __name__ == "__main__":
    unittest.main()
