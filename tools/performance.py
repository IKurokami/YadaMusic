"""YadaMusic Full: isolated local stem preparation and offline take export."""

import itertools
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

RATE = 48000
HERE = Path(__file__).resolve().parent
os.environ["TORCH_HOME"] = str(HERE / "models")
CHECKPOINTS = HERE / "models/hub/checkpoints"
MODELS = {
    "htdemucs": ["955717e8-8726e21a.th"],
    "htdemucs_ft": [
        "f7e0c4bc-ba3fe64a.th",
        "d12395a8-e57c48e6.th",
        "92cfc3b6-ef3bcb9c.th",
        "04573f0d-f3cf25b2.th",
    ],
}


def ffmpeg():
    import imageio_ffmpeg

    return [
        imageio_ffmpeg.get_ffmpeg_exe(),
        "-hide_banner",
        "-loglevel",
        "error",
        "-nostdin",
        "-n",
    ]


def analyze(x):
    import numpy as np
    from beat_this.inference import Audio2Beats

    beats, bars = Audio2Beats(device="cpu", dbn=False)(x, RATE)
    beats = np.asarray(beats, dtype=float).ravel()
    bars = np.asarray(bars, dtype=float).ravel()
    bpm = 60 / np.median(np.diff(beats)) if len(beats) >= 8 else 0
    # Krumhansl-Schmuckler profiles, accumulated from local spectral peaks.
    bins = np.fft.rfftfreq(8192, 1 / RATE)
    use = (bins >= 55) & (bins <= 2500)
    notes = np.rint(69 + 12 * np.log2(bins[use] / 440)).astype(int) % 12
    chroma = np.zeros(12)
    win = np.hanning(8192)
    for i in range(0, len(x) - 8192, 12000):
        mags = abs(np.fft.rfft(x[i : i + 8192] * win))[use]
        peaks = (mags > np.roll(mags, 1)) & (mags > np.roll(mags, -1))
        chroma += np.bincount(notes[peaks], weights=mags[peaks] ** 0.65, minlength=12)
    major = [6.35, 2.23, 3.48, 2.33, 4.38, 4.09, 2.52, 5.19, 2.39, 3.66, 2.29, 2.88]
    minor = [6.33, 2.68, 3.52, 5.38, 2.60, 3.53, 2.54, 4.75, 3.98, 2.69, 3.34, 3.17]
    key = "Unknown"
    if chroma.std() > 1e-6:
        score, k, mode = max(
            (np.corrcoef(chroma, np.roll(prof, i))[0, 1], i, m)
            for m, prof in enumerate((major, minor))
            for i in range(12)
        )
        if score > 0.4:
            key = ["C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab", "A", "Bb", "B"][
                k
            ] + ("m" if mode else "")
            key += (
                "  "
                + str(((4 if mode else 7) + 7 * k) % 12 + 1)
                + ("A" if mode else "B")
            )
    sections = []
    if len(bars) > 9:
        # Suggest phrase cuts at the strongest changes in four-bar energy.
        rms = np.sqrt(np.mean(x[: len(x) // 480 * 480].reshape(-1, 480) ** 2, axis=1))
        edges = (bars * 100).astype(int)
        energy = np.array(
            [
                np.mean(rms[l:r]) if r > l and r <= len(rms) else 0
                for l, r in itertools.pairwise(edges)
            ]
        )
        changes = [
            (abs(energy[i : i + 4].mean() - energy[i - 4 : i].mean()), i)
            for i in range(4, len(energy) - 3)
        ]
        for strength, i in sorted(changes, reverse=True):
            if strength > 0.16 * energy.mean() and all(
                abs(i - j) >= 4 for j in sections
            ):
                sections.append(i)
            if len(sections) == 8:
                break
    return {
        "beats": beats.tolist(),
        "bars": bars.tolist(),
        "bpm": float(bpm),
        "key": key,
        "sections": bars[sorted(sections)].tolist(),
    }


def prepare(job):
    src = Path(job["source"]).resolve(strict=True)
    dest = Path(job["file"])
    dest.parent.mkdir(parents=True, exist_ok=True)
    meta = dest.with_suffix(".json")
    version = [2, src.stat().st_size, src.stat().st_mtime_ns, job["model"], str(src)]
    if dest.exists() and meta.exists():
        try:
            prev = json.loads(meta.read_text("utf8"))
            if (
                prev["version"] == version
                and dest.stat().st_size == prev["samples"] * 32
            ):
                return prev
        except (KeyError, TypeError, ValueError):
            pass
    for name in [*MODELS[job["model"]], "beat_this-final0.ckpt"]:
        if not (CHECKPOINTS / name).is_file():
            raise FileNotFoundError(name)
    import numpy as np
    import torch

    torch.set_num_threads(min(4, os.cpu_count() or 1))
    torch.manual_seed(0)
    with tempfile.TemporaryDirectory(dir=dest.parent) as tmp:
        raw = Path(tmp) / "audio"
        subprocess.run(
            [
                *ffmpeg(),
                "-i",
                src,
                "-map",
                "0:a:0",
                "-ac",
                "2",
                "-ar",
                "48000",
                "-t",
                "1201",
                "-f",
                "f32le",
                raw,
            ],
            check=True,
        )
        count = raw.stat().st_size // 8
        if not RATE <= count <= 1200 * RATE:
            raise ValueError("Use a track between 1 second and 20 minutes")
        import mmap

        with (
            raw.open("rb") as stream,
            mmap.mmap(stream.fileno(), 0, access=mmap.ACCESS_READ) as mapping,
        ):
            pcm = np.frombuffer(mapping, dtype="<f4").reshape(-1, 2)
            try:
                result = separate(pcm, job, tmp)
            finally:
                del pcm
        if (Path(tmp) / "out").stat().st_size != count * 32:
            raise ValueError("Incomplete stems")
        result.update(samples=count, version=version)
        (Path(tmp) / "info").write_text(json.dumps(result), "utf8")
        os.replace(Path(tmp) / "out", dest)
        os.replace(Path(tmp) / "info", meta)
        return result


def separate(pcm, job, tmp):
    import numpy as np
    import soxr
    import torch
    from demucs.apply import apply_model
    from demucs.pretrained import get_model

    count = len(pcm)
    if not RATE <= count <= 1200 * RATE:
        raise ValueError("Use a track between 1 second and 20 minutes")
    if shutil.disk_usage(tmp).free < count * 32 + 100_000_000:
        raise ValueError("Free disk space before preparing stems")
    with torch.inference_mode():
        result = analyze(pcm.mean(1))
        model = get_model(job["model"]).cpu().eval()
        order = [
            model.sources.index(name) for name in ("vocals", "drums", "bass", "other")
        ]
        step = RATE * 15
        overlap = RATE
        last = None
        with (Path(tmp) / "out").open("wb") as f:
            for a in range(0, count, step):
                print(f"Separating stems  {int(100 * a / count)}%", flush=True)
                b = min(a + step + overlap, count)
                signal = soxr.resample(pcm[a:b], RATE, model.samplerate)
                t = torch.from_numpy(signal.T.copy())
                avg = t.mean(0)
                scale = avg.std().clamp(min=1e-6)
                y = apply_model(
                    model,
                    ((t - avg.mean()) / scale)[None],
                    device="cpu",
                    shifts=0,
                    overlap=0.25,
                    progress=False,
                )[0]
                y = (
                    (y[order] * scale)
                    .permute(2, 0, 1)
                    .contiguous()
                    .numpy()
                    .reshape(-1, 8)
                )
                y = soxr.resample(y, model.samplerate, RATE)
                if len(y) < b - a:
                    y = np.pad(y, ((0, b - a - len(y)), (0, 0)))
                out = y[: b - a].reshape(-1, 4, 2)
                if last is not None:
                    n = len(last)
                    out[:n] += (last - out[:n]) * np.linspace(1, 0, n, dtype="f4")[
                        :, None, None
                    ]
                out[:, 3] += pcm[a:b] - out.sum(1)
                if not np.isfinite(out).all():
                    raise ValueError("Invalid separation")
                if b == count:
                    out.tofile(f)
                    break
                out[:step].tofile(f)
                last = out[step:].copy()
    return result


def command_audio(source, start, size, master):
    args = [
        "-f",
        "f32le",
        "-ar",
        "48000",
        "-ac",
        "2",
        "-skip_initial_bytes",
        str(start * 8),
        "-i",
        source,
    ]
    chain = f"atrim=end_sample={size},asetpts=N/SR/TB"
    if master:
        chain += ",acompressor=threshold=0.25:ratio=2:attack=12:release=145:makeup=1.4"
    chain += ",alimiter=limit=0.89:attack=5:release=80:level=false:latency=true"
    return args, chain


def decoded_peak(path):
    """Check the actual AAC decode at 4x rate, in bounded memory."""
    import numpy as np

    command = [
        *ffmpeg(), "-i", path, "-map", "0:a:0", "-ar", str(4 * RATE),
        "-ac", "2", "-c:a", "pcm_f32le", "-f", "f32le", "pipe:1",
    ]
    peak = None
    with subprocess.Popen(command, stdout=subprocess.PIPE) as decoder:
        while block := decoder.stdout.read(1024 * 1024):
            value = float(np.abs(np.frombuffer(block, dtype="<f4")).max())
            if not np.isfinite(value):
                decoder.kill()
                raise ValueError("Non-finite audio after AAC encoding")
            peak = value if peak is None else max(peak, value)
    if decoder.returncode or peak is None:
        raise RuntimeError("Could not verify AAC audio")
    return peak


def encode_take_audio(work, args, chain):
    """Encode from the original take. Never apply a second lossy generation."""
    gain = 1.0
    for attempt in range(4):
        audio = work / f"audio-{attempt}.m4a"
        filters = chain if not attempt else f"{chain},volume={gain:.9f}"
        subprocess.run(
            [*ffmpeg(), *args, "-af", filters, "-c:a", "aac", "-b:a", "320k", audio],
            check=True,
        )
        peak = decoded_peak(audio)
        if peak <= 0.89125:  # -1 dBTP
            return audio
        # Leave extra headroom for the encoder's changed quantization decisions.
        gain *= 0.83 / peak
        audio.unlink()
    raise RuntimeError("AAC true peak still exceeds the export ceiling")


def write_timeline(source, output, frames, step, start, cut_a, removed):
    """One-frame lookahead, bounded memory even for a long performance."""
    labels = ["", "Slice", "Roll", "Backspin", "Brake", "Echo", "Gate"]
    pulse = [None, None]
    until = [0, 0]
    with (
        source.open(encoding="utf8") as moves,
        output.open("w", encoding="utf8", newline="\n") as out,
    ):
        events = (json.loads(line) for line in moves if line.strip())
        current = next(events, None)
        if not current:
            raise ValueError("Empty performance")
        upcoming = next(events, None)
        for i in range(frames):
            pos = start + i * step
            if removed and pos >= cut_a:
                pos += removed
            while upcoming and upcoming[0] <= pos:
                if upcoming[0] < current[0]:
                    raise ValueError("Damaged automation")
                current = upcoming
                upcoming = next(events, None)
            row = current[1].copy()
            if upcoming and upcoming[0] > current[0]:
                t = min(1, max(0, (pos - current[0]) / (upcoming[0] - current[0])))
                after = upcoming[1]
                row[0] = round(row[0] * (1 - t) + after[0] * t)
                for deck in (2, 3):
                    d = row[deck] = row[deck].copy()
                    if abs(d[0] - after[deck][0]) < 0.2:
                        d[0] += (after[deck][0] - d[0]) * t
            active = []
            for side, d in enumerate(row[2:4]):
                if len(d) < 6:
                    continue
                seq, fx, slice_index, chop, duck, jog = d[5]
                if pulse[side] is not None and pulse[side] != seq:
                    until[side] = pos + round(
                        RATE * 60 * (2 if fx in (1, 2) else 1) / (row[8 + side] or 120)
                    )
                pulse[side] = seq
                if jog:
                    text = "Jog"
                elif pos < until[side] and 0 < fx < len(labels):
                    text = labels[fx] + (f" {slice_index + 1}" if fx == 1 else "")
                elif chop:
                    text = "Vocal chop"
                elif duck:
                    text = "Sidechain"
                else:
                    continue
                active.append("AB"[side] + " · " + text)
            if len(row) == 10:
                row.append("     ".join(active))
            out.write(json.dumps(row, separators=(",", ":")) + "\n")


def render(job):
    folder = Path(job["folder"])
    dest = Path(job["output"])
    dest.parent.mkdir(exist_ok=True, parents=True)
    if dest.exists():
        raise FileExistsError(dest)
    src = folder / "master.f32"
    start = job["first"]
    end = min(job["end"], src.stat().st_size // 8)
    count = end - start
    if start < 0 or count < 2400:
        raise ValueError("Take too short")
    cut_a, cut_b = job.get("omit", [0, 0])
    cut_a, cut_b = max(start, cut_a), min(end, cut_b)
    removed = max(0, cut_b - cut_a)
    if removed and (cut_a - start < 2400 or end - cut_b < 2400):
        raise ValueError("Cut overlaps the outside trim")
    count -= removed
    ext = dest.suffix
    with tempfile.TemporaryDirectory(dir=dest.parent) as work:
        work = Path(work)
        file = work / ("render" + ext)
        if removed:
            # Short ramps on the two edges avoid a discontinuity at the cut.
            joined = work / "joined.f32"
            trim = f"[0:a]asplit=2[a][b];[a]atrim=start_sample={start}:end_sample={cut_a},asetpts=N/SR/TB,afade=t=out:ss={cut_a - start - 240}:ns=240[x];[b]atrim=start_sample={cut_b}:end_sample={end},asetpts=N/SR/TB,afade=t=in:ns=240[y];[x][y]concat=n=2:v=0:a=1[m]"
            subprocess.run(
                [
                    *ffmpeg(),
                    "-f",
                    "f32le",
                    "-ar",
                    "48000",
                    "-ac",
                    "2",
                    "-i",
                    src,
                    "-filter_complex",
                    trim,
                    "-map",
                    "[m]",
                    "-f",
                    "f32le",
                    joined,
                ],
                check=True,
            )
            if joined.stat().st_size != count * 8:
                raise ValueError("Cut length mismatch")
            src = joined
        offset = 0 if removed else start
        args, chain = command_audio(src, offset, count, job["master"])
        if ext in (".flac", ".wav"):
            codec = "flac" if ext == ".flac" else "pcm_s24le"
            subprocess.run(
                [
                    *ffmpeg(),
                    *args,
                    "-af",
                    chain,
                    "-c:a",
                    codec,
                    "-sample_fmt",
                    "s32",
                    file,
                ],
                check=True,
            )
        elif ext == ".mp4":
            fps = job["fps"]
            step = RATE // fps
            frames = (count + step - 1) // step
            spec = json.loads((folder / "session.json").read_text("utf8"))
            spec.update(
                fps=fps,
                captured=True,
                frameCount=frames,
                masterFile=str(src.resolve()),
                masterStart=offset,
            )
            write_timeline(
                folder / "moves.jsonl",
                work / "frames.jsonl",
                frames,
                step,
                start,
                cut_a,
                removed,
            )
            for i, deck in enumerate(spec["decks"]):
                cover = work / f"cover{i}.jpg"
                path = Path(deck.pop("source"))
                if path.is_file():
                    subprocess.run(
                        [
                            *ffmpeg(),
                            "-i",
                            path,
                            "-an",
                            "-frames:v",
                            "1",
                            "-vf",
                            "scale=640:-1",
                            cover,
                        ],
                        check=False,
                        stderr=subprocess.DEVNULL,
                    )
                deck["cover"] = str(cover)
            project = work / "take.json"
            project.write_text(json.dumps(spec), "utf8")
            enc = job["codec"]
            codecs = [
                "libx264",
                "libx265",
                "libaom-av1",
                "h264_nvenc",
                "h264_qsv",
                "h264_amf",
            ]
            options = [
                ["-preset", "veryfast", "-crf", "17"],
                ["-preset", "fast", "-crf", "21", "-tag:v", "hvc1"],
                ["-cpu-used", "7", "-row-mt", "1", "-b:v", "0", "-crf", "28"],
            ]
            height = job["height"]
            width = height * 16 // 9
            # Keep the two decks legible in portrait by stacking the source regions.
            color = "format=yuv420p"
            dpi = {1080: 120, 1440: 160, 2160: 240}[height]
            vf = f"[0:v]{color}[v]"
            if job["portrait"]:
                vf = (
                    "[0:v]scale=1920:1080,split=3[a][b][c];[a]crop=640:840:18:202,scale=720:920[l];"
                    "[b]crop=640:840:1264:202,scale=720:920[r];[l][r]hstack=inputs=2[top];"
                    "[c]crop=600:840:660:202,scale=1160:1624,pad=1440:1640:140:8:0x0b0e18[mid];"
                    f"[top][mid]vstack=inputs=2,scale={height}:{width},{color}[v]"
                )
            # Measure before the video pass so a peak correction never entails
            # re-rendering the decks or decoding the encoded video.
            soundtrack = encode_take_audio(work, args, chain)
            encoder = [
                *ffmpeg(),
                "-f",
                "rawvideo",
                "-pix_fmt",
                "bgra",
                "-video_size",
                f"{width}x{height}",
                "-framerate",
                str(fps),
                "-i",
                "pipe:0",
                "-i",
                soundtrack,
                "-filter_complex",
                vf,
                "-map",
                "[v]",
                "-map",
                "1:a:0",
                "-c:v",
                codecs[enc],
                *(options[enc] if enc < 3 else ["-b:v", "18M"]),
                "-threads",
                "4",
                "-c:a",
                "copy",
                "-movflags",
                "+faststart",
                file,
            ]
            with subprocess.Popen(
                [
                    job["player"],
                    "--profile",
                    work / "profile",
                    "--dpi",
                    str(dpi),
                    "--deck-video",
                    project,
                ],
                stdout=subprocess.PIPE,
            ) as video:
                try:
                    subprocess.run(encoder, stdin=video.stdout, check=True)
                finally:
                    video.stdout.close()
            if video.returncode:
                raise RuntimeError("Video renderer failed")
        else:
            raise ValueError("Unknown format")
        file.rename(dest)


if __name__ == "__main__":
    request = Path(sys.argv[1])
    with (request.parent / "engine.log").open("w", encoding="utf8") as log:
        try:
            os.dup2(log.fileno(), 2)
        except OSError:
            pass
        sys.stderr = sys.stdout = log
        try:
            job = json.loads(request.read_text("utf-8-sig"))
            if job["op"] == "prepare":
                prepare(job)
            elif job["op"] == "warp":
                # The packaged worker runs with -I, so import from our own
                # directory only, never the directory containing the request.
                sys.path.insert(0, str(HERE))
                from phrase_warp import render_phrase

                render_phrase(job, request.parent)
            else:
                render(job)
        except Exception:  # noqa: BLE001 - report worker failures to the player log
            import traceback

            traceback.print_exc()
            sys.exit(1)
