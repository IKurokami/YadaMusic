# SPDX-License-Identifier: GPL-3.0-only
"""YadaMusic Studio offline phrase timing for stereo clips and Prepare stems."""

import math
import os
import shutil
import subprocess
import tempfile
from pathlib import Path

import numpy as np
import soundfile as sf
import soxr

RATE = 48000
PARTS = ("vocals", "drums", "bass", "music")


def _executable():
    # Only use a locally installed CLI. A project cannot supply a command.
    bundled = Path(__file__).resolve().parent / "rubberband" / "rubberband-r3.exe"
    if bundled.is_file():
        return str(bundled)
    exe = shutil.which("rubberband-r3") or shutil.which("rubberband")
    if not exe:
        raise FileNotFoundError("Install Rubber Band 4 CLI on PATH for offline warp")
    return exe


def _points(frames, length, anchors):
    pts = [(0, 0), *anchors, (frames, length)]
    for (a, b), (c, d) in zip(pts, pts[1:]):
        if not all(type(n) is int for n in (a, b, c, d)) or c <= a or d <= b:
            raise ValueError("Use increasing interior sample pairs on both clocks")
        if not 0.25 <= (d - b) / (c - a) <= 4:
            raise ValueError("Stretch must stay between 0.25 and 4 per segment")
    return pts


def warp(x, length, *, anchors=(), semitones=0, formants=True, fade_ms=(0, 0),
         work=None):
    """Map a 48 kHz stereo phrase in one pass, without restarting at each marker.

    Anchors are interior (original, target) sample offsets. The endpoints are
    implicit. Keeping the pass continuous preserves breaths across markers.
    """
    x = np.asarray(x, dtype=np.float32)
    if x.ndim != 2 or x.shape[1] != 2 or len(x) < 2 or not np.isfinite(x).all():
        raise ValueError("Expected a finite stereo phrase")
    if not -12 <= semitones <= 12:
        raise ValueError("Use a pitch offset between -12 and +12 semitones")
    points = _points(len(x), length, anchors)
    left, right = (round(t * RATE / 1000) for t in fade_ms)
    if min(left, right) < 0 or left + right > length:
        raise ValueError("Fades must fit inside the phrase")
    if len(points) == 2 and length == len(x) and semitones == 0:
        y = x.copy()
    elif (len(points) == 2 and not formants and
          abs(len(x) - length * 2 ** (semitones / 12)) <= 0.51):
        # Pitch follows the speed exactly. Avoid a phase vocoder here.
        y = soxr.resample(x, RATE, RATE * length / len(x), quality="VHQ")
    else:
        with tempfile.TemporaryDirectory(dir=work) as d:
            tmp = Path(d)
            src, dst = tmp / "in.wav", tmp / "out.wav"
            gain = 0.25 / max(1.0, float(np.max(np.abs(x))))
            sf.write(src, x * gain, RATE, subtype="FLOAT")
            args = [_executable(), "-3", "--centre-focus", "-q", "--ignore-clipping",
                    "-t", str(length / len(x)), "-p", str(semitones)]
            if formants and semitones:
                args.append("-F")
            if len(points) > 2:
                grid = tmp / "anchors.txt"
                grid.write_text("".join(f"{a} {b}\n" for a, b in points[1:]), "ascii")
                args.extend(["-M", grid])
            subprocess.run([*args, src, dst], check=True, stdin=subprocess.DEVNULL)
            y, rate = sf.read(dst, dtype="float32", always_2d=True)
            if rate != RATE or y.shape[1] != 2:
                raise ValueError("Unexpected stretcher output format")
            y /= gain
    # Some CLI builds round fractional ratios to the adjacent frame.
    if abs(len(y) - length) > 1 or not np.isfinite(y).all():
        raise ValueError(f"Expected {length} frames, received {len(y)} or invalid PCM")
    if len(y) < length:
        y = np.pad(y, ((0, 1), (0, 0)), mode="edge")
    y = y[:length]
    for n, edge in ((left, y), (right, y[::-1])):
        if n:
            edge[:n] *= np.sin(np.linspace(0, math.pi / 2, n))[:, None] ** 2
    return y


def render_phrase(job, folder):
    """Write a new, lossless float WAV for a deck edit. Times in sample frames."""
    src = (folder / job["source"]).resolve(strict=True)
    dest = folder / job["output"]
    if dest.exists():
        raise FileExistsError(dest)
    if dest.suffix.lower() != ".wav":
        raise ValueError("Use .wav for the floating-point phrase")
    start, end = job["range"]
    if not 0 <= start < end or max(end - start, job["length"]) > RATE * 1200:
        raise ValueError("Use a phrase up to 20 minutes")
    if "stem" in job:
        if src.stat().st_size % 32 or end * 32 > src.stat().st_size:
            raise ValueError("Incomplete YadaMusic stem range")
        part = PARTS.index(job["stem"])
        x = np.memmap(src, "f", "r", offset=start * 32, shape=(end-start, 4, 2))
        x = x[:, part]
    else:
        with sf.SoundFile(src) as f:
            if f.samplerate != RATE or f.channels != 2 or end > len(f):
                raise ValueError("Expected stereo 48 kHz and a valid range")
            f.seek(start)
            x = f.read(end-start, dtype="float32")
    dest.parent.mkdir(parents=True, exist_ok=True)
    y = warp(x, job["length"], anchors=job.get("anchors", ()),
             semitones=job.get("semitones", 0), formants=job.get("formants", True),
             fade_ms=job.get("fade_ms", (5, 10)), work=dest.parent)
    with tempfile.TemporaryDirectory(dir=dest.parent) as d:
        tmp = Path(d) / "phrase.wav"
        sf.write(tmp, y, RATE, subtype="FLOAT")
        # Publish only after writing the last frame and never overwrite a take.
        if os.name == "nt":
            tmp.rename(dest)
        else:
            os.link(tmp, dest)


