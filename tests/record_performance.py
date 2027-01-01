"""Exercise the actual Full player and worker without screen/input automation.
Usage: py tests/record_performance.py path/to/Full/YadaMusic.exe [new-folder]
Requires Pillow, ffprobe and an audio endpoint. The test profile is muted.
"""

import json
import os
import random
import sqlite3
import struct
import subprocess
import sys
import tempfile
import wave
from pathlib import Path

from startup_probe import seed

player = Path(sys.argv[1]).resolve(strict=True)
if len(sys.argv) > 2:
    root = Path(sys.argv[2]).resolve()
    root.mkdir()
else:
    root = Path(tempfile.mkdtemp(prefix="YadaPerformance"))
print(root, flush=True)
seed(root, 2)
rng = random.Random(46)
with sqlite3.connect(root / "library.db") as db:
    for i in [1, 2]:
        source = root / f"test{i}.wav"
        with wave.open(str(source), "wb") as f:
            f.setparams((2, 2, 48000, 0, "NONE", ""))
            for j in range(24):
                block = bytearray(24000 * 4)
                for k in range(2400):
                    value = int(rng.uniform(-1, 1) * 11000 * (1 - k / 2400))
                    struct.pack_into("<hh", block, k * 4, value, value // i)
                f.writeframes(block)
        db.execute(
            "UPDATE songs SET path=?,duration=12,format='WAV' WHERE id=?",
            (str(source), i),
        )
    db.executemany(
        "INSERT OR REPLACE INTO prefs VALUES(?,?)",
        [
            ("autoMix", "0"),
            ("cursor", "0"),
            ("resumeTrack", "1"),
            ("syncSources", "0"),
            ("interfaceStyle", "0"),
            ("taskbarPlayer", "0"),
            ("yearWelcome", "0"),
            ("volume", "0"),
        ],
    )
db.close()
(root / "test-performance.flag").touch()
env = dict(os.environ, YADAMUSIC_OFFLINE="1")


def exercise():
    subprocess.run(
        [
            player,
            "--profile",
            root,
            "--test-hidden",
            "--mute",
            "--exercise",
            "--seconds",
            "190",
            "--page",
            "remix",
            "--track",
            "1",
            "--report",
            root / "test.json",
        ],
        env=env,
        creationflags=subprocess.CREATE_NO_WINDOW,
        check=True,
        timeout=220,
    )


exercise()
(take,) = (root / "Takes").glob("Take *")
(clip,) = (root / "Takes").glob("Mix *.mp4")
rows = [json.loads(r) for r in (take / "moves.jsonl").read_text().splitlines()]
assert any(r[1][0] == 67 for r in rows)
assert any(r[1][3][4] for r in rows)
assert any(r[1][2][1][1] == 0 for r in rows)
assert any(r[1][4] > 0 and r[1][5] > 0 for r in rows)
total = (take / "master.f32").stat().st_size // 8
assert total == rows[-1][0] and total > 48000
assert (
    max(abs(x[0]) for x in struct.iter_unpack("<f", (take / "master.f32").read_bytes()))
    > 0.01
)
info = json.loads(
    subprocess.check_output(
        ["ffprobe", "-loglevel", "error", "-show_streams", "-of", "json", clip]
    )
)
video, audio = info["streams"]
assert int(video["nb_frames"]) == (total + 1599) // 1600
assert abs(float(audio["duration"]) - total / 48000) < 0.025
print(
    "OK",
    len(rows),
    "automation samples,",
    total,
    "stereo frames,",
    video["nb_frames"],
    "video frames",
)

(root / "reopen-take.flag").touch()
exercise()
(wav,) = (root / "Takes").glob("Mix *.wav")
duration = float(
    subprocess.check_output(
        [
            "ffprobe",
            "-loglevel",
            "error",
            "-show_entries",
            "stream=duration",
            "-of",
            "csv=p=0",
            wav,
        ]
    )
)
assert abs(duration - (total - 24000) / 48000) < 1e-5
print("Reopened, removed 0.5 s, WAV duration verified", duration)
