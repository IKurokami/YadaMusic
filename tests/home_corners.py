"""Run with Python and Pillow against a staged YadaMusic.exe on Windows."""
import os
import sqlite3
import subprocess
import sys
import tempfile
import wave
from contextlib import closing
from pathlib import Path

from PIL import Image


def snapshot(exe, profile, dpi):
    file = profile / f"home-{dpi}.png"
    subprocess.run(
        [exe, "--profile", profile, "--snapshot", file, "--mute", "--light",
         "--size", "1342x881", "--dpi", str(dpi)],
        env=dict(os.environ, YADAMUSIC_OFFLINE="1"),
        creationflags=subprocess.CREATE_NO_WINDOW, timeout=45, check=True)
    with Image.open(file) as image:
        return image.convert("RGB")


def seed(profile):
    # A dark, borderless swatch makes exposure of the light canvas measurable.
    with closing(sqlite3.connect(profile / "library.db")) as db, db:
        db.execute("delete from entries")
        db.execute("delete from songs")
        for i in range(15):
            path = profile / f"Album {i}" / "silent.wav"
            path.parent.mkdir()
            with wave.open(str(path), "wb") as wav:
                wav.setparams((1, 2, 8000, 0, "NONE", "NONE"))
                wav.writeframes(bytes(16000))
            Image.new("RGB", (451, 391), (20, 60, 110)).save(path.parent / "cover.png")
            track = 14695981039346656037
            for char in str(path).lower():
                track = ((track ^ ord(char)) * 1099511628211) & 0xffffffffffffffff
            track = (track & 0x7fffffffffffffff) | 0x100000000
            db.execute("insert into songs values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                       (track, str(path), f"Track {i}", f"Artist {i}", f"Album {i}",
                        "", "WAV", 1, 8000, 16, 0, 1767092200 + i, 10 + i, 1, -1, 0, 0))
            db.execute("insert into entries values('',?,?)", (i, track))
        db.executemany("insert or replace into prefs values(?,?)",
                       {"cursor":"0", "syncSources":"0", "interfaceStyle":"1",
                        "taskbarPlayer":"0", "onlineSuggestions":"0"}.items())


def check(image, dpi):
    scale = dpi / 96
    # Top Picks and Recently Played in the 1342 x 881 desktop layout.
    count = 0
    for y, height, columns, radius in [(115, 322, 4, 10), (502, 164 + 2/3, 6, 9)]:
        step = 1084 / columns
        for column in range(columns):
            x = 250 + step * column
            sample = (round((x + 45) * scale), round((y + 45) * scale))
            assert image.getpixel(sample)[0] < 60, (dpi, sample, "cover missing")
            for right in (False, True):
                for bottom in (False, True):
                    cx = (x + (step - 16 - radius if right else radius)) * scale
                    cy = (y + (height - radius if bottom else radius)) * scale
                    for i in range(round(radius * scale)):
                        for j in range(round(radius * scale)):
                            px = int(cx + (i if right else -i))
                            py = int(cy + (j if bottom else -j))
                            # Exclude pixels touched by the AA boundary.
                            if (px+.5-cx)**2 + (py+.5-cy)**2 > (radius*scale-1)**2:
                                continue
                            red = image.getpixel((px, py))[0]
                            assert red < 65, (dpi, column, px, py, red)
                            count += 1
    print(f"{dpi} DPI: 40 corners, {count} interior pixels OK", flush=True)


if __name__ == "__main__":
    player = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        snapshot(player, root, 96)
        seed(root)
        for resolution in [96, 120, 144, 192]:
            check(snapshot(player, root, resolution), resolution)
