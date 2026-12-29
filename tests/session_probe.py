"""Windows x64 offline page/track soak. Only creates hidden child processes.

Run with Python 3.11+ and Pillow. Uses the startup probe's database schema,
a temporary profile and synthetic WAV files. No Explorer integration required.
"""
import argparse
import contextlib
import csv
import ctypes as c
from ctypes import wintypes as w
import json
import os
from pathlib import Path
import sqlite3
import statistics
import subprocess
import tempfile
import time
import wave

from PIL import Image
from startup_probe import Memory, kernel, seed


class Counters(Memory):
    _fields_ = [('privateWS', c.c_size_t), ('sharedCommit', c.c_uint64)]


def fixtures(folder, count):
    seed(folder, count)
    # Independent paths and covers matter. Repeating a one-track queue
    # doesn't exercise artwork, lyrics, history or title invalidation.
    with contextlib.closing(sqlite3.connect(folder / 'library.db')) as db, db:
        db.execute("INSERT OR IGNORE INTO lists VALUES('')")
        db.executemany("INSERT OR REPLACE INTO prefs VALUES(?,?)", [
            ('taskbarPlayer', '0'), ('autoMix', '0'), ('repeat', '1'),
            ('cursor', '0'), ('resumeTrack', '1'), ('syncSources', '0')])
        for i in range(count):
            path = folder / f'{i:04}' / 'test.wav'
            path.parent.mkdir()
            with wave.open(str(path), 'wb') as sound:
                sound.setparams((2, 2, 48000, 0, 'NONE', ''))
                sound.writeframes(bytes(72000 * 4))
            path.with_suffix('.lrc').write_text(f'[00:00.01]Signal {i}\n[00:00.75]Fixture {i}\n')
            color = tuple(k * i % 255 for k in (71, 31, 67))
            Image.new('RGB', (512, 512), color).save(path.parent / 'cover.jpg')
            db.execute("""UPDATE songs SET path=?, title=?, artist=?, album=?,
                       format='WAV', duration=1.5 WHERE id=?""",
                       (str(path), f'Fixture {i:03}', f'Artist {i//4}', f'Album {i}', i+1))


def paused_panel(exe, out, profile):
    # --snapshot renders on a private window and never enables the shell mod.
    (out / 'idle').mkdir()
    cmd = [exe, '--profile', profile, '--snapshot', out / 'page.png', '--size',
           '1070x680', '--dpi', '96', '--dark', '--page', 'library', '--track', '1', '--mute']
    subprocess.run(cmd, check=True, timeout=45,
                   env=dict(os.environ, YADAMUSIC_OFFLINE='1', YADAMUSIC_TASKBAR_SNAPSHOT=str(out)))
    for side in ('bottom', 'top', 'left', 'right'):
        log = (out / 'idle' / f'{side}.txt').read_text()
        if 'idle and wake passed' not in log or not (out / f'{side}-queue.png').exists():
            raise RuntimeError(f'{side} panel check failed, {log}')
    print('All four edges settled, woke on invalidation, and opened the queue')


def run(exe, out, profile, duration):
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = 0
    report = out / 'report.json'
    cmd = [exe, '--test-hidden', '--profile', profile, '--report', report,
           '--size', '1280x800', '--dpi', '96', '--seconds', str(duration),
           '--mute', '--page', 'lyrics', '--track', '1', '--play', '--exercise']
    with subprocess.Popen(cmd, startupinfo=info, env=dict(os.environ, YADAMUSIC_OFFLINE='1')) as child:
        try:
            handle = w.HANDLE(child._handle)
            times = (c.c_uint64 * 4)()
            mem = Counters(c.sizeof(Counters))
            start = time.perf_counter()
            with (out / 'samples.csv').open('w', newline='') as f:
                writer = csv.writer(f)
                writer.writerow(['ms', 'cpu', 'privateWS', 'commit', 'working'])
                for tick in range(1, duration * 2):
                    time.sleep(max(0, start + tick * .5 - time.perf_counter()))
                    if child.poll() is not None:
                        raise RuntimeError(f'Player exited early at tick {tick}')
                    if not kernel.K32GetProcessMemoryInfo(handle, c.byref(mem), mem.size):
                        raise c.WinError()
                    if not kernel.GetProcessTimes(handle, *(c.byref(times, i*8) for i in range(4))):
                        raise c.WinError()
                    writer.writerow([round((time.perf_counter()-start)*1000, 2),
                                     (times[2]+times[3])/10000, mem.privateWS, mem.private, mem.working])
            if child.wait(timeout=30):
                raise RuntimeError(f'Player exited with {child.returncode}')
        finally:
            if child.poll() is None:
                child.kill()
    with contextlib.closing(sqlite3.connect(profile / 'library.db')) as db:
        unique, plays = db.execute("SELECT count(*), sum(plays) FROM songs WHERE plays>0").fetchone()
    data = json.loads(report.read_text())
    with (out / 'samples.csv').open() as f:
        memory = [int(row['privateWS']) / 2**20 for row in csv.DictReader(f)]
    print(f"{unique} distinct tracks, {plays} plays, {data['underruns']} audio underruns")
    print(f"Private working set median {statistics.median(memory):.2f} MiB, peak {max(memory):.2f} MiB")
    if unique < 2 or data['underruns'] or not data['audioFrames']:
        raise RuntimeError('Check playback, queue and audio device')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe', type=Path)
    parser.add_argument('output', type=Path, help='New directory for report and samples')
    parser.add_argument('--panel-only', action='store_true', help='Check paused panel scheduling on 2.6.3+')
    parser.add_argument('--seconds', type=int, default=150)
    parser.add_argument('--tracks', type=int, default=128)
    args = parser.parse_args()
    if not 10 <= args.seconds <= 86400 or not 2 <= args.tracks <= 4096:
        parser.error('Use 10–86400 seconds and 2–4096 tracks')
    args.output.mkdir(parents=True, exist_ok=False)
    with tempfile.TemporaryDirectory(prefix='yada-session-') as temp:
        fixtures(Path(temp), 2 if args.panel_only else args.tracks)
        if args.panel_only:
            paused_panel(args.exe.resolve(strict=True), args.output.resolve(), Path(temp))
        else:
            run(args.exe.resolve(strict=True), args.output.resolve(), Path(temp), args.seconds)
