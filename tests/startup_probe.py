"""External Windows startup probe. Run on an unlocked, unobstructed desktop.
No global input, clipboard, existing profile or machine settings are touched.
Requires Python 3.11+ x64 and Pillow. See docs/guides/STARTUP.md for definitions.
"""
import argparse
import contextlib
import ctypes as c
from ctypes import wintypes as w
import json
import math
import os
import shutil
import sys
import threading
from pathlib import Path
import sqlite3
import statistics
import subprocess
import tempfile
import time
import wave
import _winapi
from PIL import Image, ImageChops

user, kernel, gdi = c.windll.user32, c.windll.kernel32, c.windll.gdi32
user.SetProcessDpiAwarenessContext(c.c_void_p(-4))
for f in (user.FindWindowExW, user.GetDC, gdi.CreateCompatibleDC, gdi.CreateDIBSection, gdi.SelectObject):
    f.restype = w.HANDLE
# Declare pointer arguments also on 64-bit Windows.
user.WindowFromPoint.restype = w.HWND
user.WindowFromPoint.argtypes = (w.POINT,)
user.GetWindowThreadProcessId.argtypes = (w.HWND, c.POINTER(w.DWORD))
user.GetGUIThreadInfo.argtypes = (w.DWORD, c.c_void_p)
user.FindWindowExW.argtypes = (w.HWND, w.HWND, w.LPCWSTR, w.LPCWSTR)
user.SetWindowPos.argtypes = (w.HWND, w.HWND, c.c_int, c.c_int, c.c_int, c.c_int, w.UINT)
user.PostMessageW.argtypes = (w.HWND, w.UINT, w.WPARAM, w.LPARAM)
gdi.SelectObject.argtypes = (w.HDC, w.HANDLE)
gdi.CreateCompatibleDC.argtypes = (w.HDC,)
gdi.CreateDIBSection.argtypes = (w.HDC, c.c_void_p, w.UINT, c.c_void_p, w.HANDLE, w.DWORD)
gdi.BitBlt.argtypes = (w.HDC, c.c_int, c.c_int, c.c_int, c.c_int, w.HDC, c.c_int, c.c_int, w.DWORD)
gdi.DeleteObject.argtypes = gdi.DeleteDC.argtypes = (w.HANDLE,)
user.ReleaseDC.argtypes = (w.HWND, w.HDC)
user.SendMessageTimeoutW.argtypes = (w.HWND, w.UINT, w.WPARAM, w.LPARAM, w.UINT, w.UINT, c.c_void_p)
freq = c.c_int64()
kernel.QueryPerformanceFrequency(c.byref(freq))
MS = 1000 / freq.value


def tick():
    stamp = c.c_int64()
    kernel.QueryPerformanceCounter(c.byref(stamp))
    return stamp.value


class Gui(c.Structure):
    _fields_ = [('size', w.DWORD), ('flags', w.DWORD), ('active', w.HWND), ('focus', w.HWND),
                ('rest', w.HWND * 4), ('rect', w.RECT)]


class Memory(c.Structure):
    _fields_ = [('size', w.DWORD), ('faults', w.DWORD), ('peak', c.c_size_t),
                ('working', c.c_size_t), ('quota', c.c_size_t * 6), ('private', c.c_size_t)]


def sample(process):
    mem = Memory(c.sizeof(Memory))
    handle = w.HANDLE(process)
    if not c.windll.psapi.GetProcessMemoryInfo(handle, c.byref(mem), mem.size):
        raise c.WinError()
    times = (c.c_int64 * 4)()
    if not kernel.GetProcessTimes(handle, *(c.byref(times, i * 8) for i in range(4))):
        raise c.WinError()
    io = (c.c_int64 * 6)()
    kernel.GetProcessIoCounters(handle, c.byref(io))
    return dict(faults=mem.faults, workingMiB=mem.working / 2**20, privateMiB=mem.private / 2**20,
                peakMiB=mem.peak / 2**20, cpuMs=(times[2]+times[3])/10000, readKiB=io[3]/1024)


class Pixels:
    """Sample only the real wordmark and text region from the composed desktop."""
    def __init__(self):
        self.screen = user.GetDC(None)
        self.dc = gdi.CreateCompatibleDC(self.screen)
        self.bits = c.c_void_p()
        self.bitmap = self.previous = None

    def configure(self, hwnd, region=(0, 21, 450, 35)):
        p = w.POINT()
        user.ClientToScreen(hwnd, c.byref(p))
        self.scale = user.GetDpiForWindow(hwnd) / 96
        x, y, width, height = [round(d*self.scale) for d in region]
        self.x, self.y = p.x+x, p.y+y
        self.size = (width, height)
        width, height = self.size
        header = (w.DWORD * 10)(40, width, -height, 0x200001)
        self.bitmap = gdi.CreateDIBSection(self.screen, header, 0, c.byref(self.bits), None, 0)
        if not self.bitmap:
            raise c.WinError()
        self.previous = gdi.SelectObject(self.dc, self.bitmap)

    def grab(self):
        width, height = self.size
        if not gdi.BitBlt(self.dc, 0, 0, width, height, self.screen, self.x, self.y, 0x00CC0020):
            raise c.WinError()
        gdi.GdiFlush()
        data = c.string_at(self.bits, width * height * 4)
        return tick(), Image.frombytes("RGB", self.size, data, "raw", "BGRX").convert('L')

    def close(self):
        if self.bitmap:
            gdi.SelectObject(self.dc, self.previous)
            gdi.DeleteObject(self.bitmap)
        gdi.DeleteDC(self.dc)
        user.ReleaseDC(None, self.screen)


def match(frames, scale, lo, hi, after):
    # In the 1200+ DIP layout the island expands to the right. The text
    # moves a few DIP with its spring. Match ink, not the changing tint.
    def ink(im, offset):
        return im.crop((round(lo*scale)+offset, 0, round(hi*scale)+offset, im.height)).point(
            [255 if i < 147 else 0 for i in range(256)])
    template = ink(frames[-1][1], 0)
    count = template.histogram()[255]
    if not 45*scale*scale < count < template.width*template.height*.35:
        return None
    offsets = [0] if lo < 200 else range(-math.ceil(7*scale), math.ceil(7*scale)+1)
    for stamp, im in frames:
        if stamp < after:
            continue
        for dx in offsets:
            diff = ImageChops.difference(template, ink(im, dx)).histogram()[255]
            if diff < .42*count:
                return stamp
    return None


def post(hwnd, msg, key=0, data=0):
    if not user.PostMessageW(hwnd, msg, key, data):
        raise c.WinError()


def point(x, y):
    return (x & 65535) | ((y & 65535) << 16)


def queue_input(hwnd, scale, stamps, observe=False, immediate=False):
    """Optionally measure the real Queue heading and row movement in separate runs."""
    sampler = Pixels() if observe else None
    headers, rows = [], []
    def capture_for(milliseconds):
        deadline = tick()+milliseconds/MS
        while tick() < deadline:
            if user.WindowFromPoint(w.POINT(sampler.x+30, sampler.y+25)) == hwnd:
                stamp, im = sampler.grab()
                headers.append((stamp, im.crop((0, 0, im.width, round(50*scale)))))
                # Central row text. Exclude thumbnail animation, the controls
                # at the far right, and the currently playing row.
                rows.append((stamp, im.crop((round(44*scale), round(248*scale), im.width, im.height))))
            time.sleep(.004)
    try:
        if sampler:
            sampler.configure(hwnd, (177, 95, 212, 442))
        stamps["navKey"] = tick()
        post(hwnd, 0x100, ord('Q'), 0x100001)
        post(hwnd, 0x101, ord('Q'), 0xc0100001)
        if sampler:
            capture_for(740)
        elif not immediate:
            time.sleep(.048)
        p = w.POINT(round(394*scale), round(410*scale))
        user.ClientToScreen(hwnd, c.byref(p))
        stamps["wheelSent"] = tick()
        post(hwnd, 0x20a, (65536-120)<<16, point(p.x, p.y))
        if sampler and rows:
            stamps["navPixels"] = match(headers, scale, 0, 182, stamps["navKey"])
            before = rows[-1][1]
            def changed(img):
                return sum(ImageChops.difference(before, img).histogram()[30:])
            noise = max(changed(img) for _, img in rows[-5:])
            threshold = max(85*scale**2, 3*noise)
            rows.clear()
            capture_for(310)
            # A single changed sample can be an overlay. Require movement
            # in successive samples and in the final sample.
            if rows and changed(rows[-1][1]) > threshold:
                for (stamp, img), (_, following) in zip(rows, rows[1:]):
                    if min(changed(img), changed(following)) > threshold:
                        stamps["scrollPixels"] = stamp
                        break
    finally:
        if sampler:
            sampler.close()


def seed(folder, count):
    # Use the application's schema, never read or modify a real user's DB.
    source = (Path(__file__).resolve().parents[1]/"src/store.cpp").read_text(encoding="utf-8")
    schema = source.split('exec(R"(PRAGMA journal_mode=WAL;', 1)[1].split(')"', 1)[0]
    with contextlib.closing(sqlite3.connect(folder/"library.db")) as db, db:
        db.executescript(schema)
        db.executemany("INSERT INTO songs VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                       ((i, str(folder/f'{i}.flac'), f'Record {i}', 'Artist', 'Album', '', 'FLAC',
                         165, 48000, 16, 0, 0, 0, 0, -1, 0, 0) for i in range(1, count+1)))
        db.executemany("INSERT INTO entries VALUES('',?,?)", ((i, i+1) for i in range(count)))


def transport_fixture(folder):
    # Silence keeps the real decoder running without requiring music assets.
    with contextlib.closing(sqlite3.connect(folder/"library.db")) as db, db:
        for i in (1, 2, 3):
            path = folder/f"silent-{i}.wav"
            with wave.open(str(path), "wb") as f:
                f.setparams((1, 2, 48000, 0, "NONE", ""))
                f.writeframes(bytes(48000*2*8))
            db.execute("UPDATE songs SET path=?, format='WAV', duration=8 WHERE id=?", (str(path), i))
        db.executemany("INSERT OR REPLACE INTO prefs VALUES(?,?)",
                       [("cursor","0"), ("position","0"), ("resumeTrack","1"), ("syncSources","0")])


def launch(exe, folder, args, env):
    report = folder/"metrics.json"
    report.unlink(missing_ok=True)
    cmd = subprocess.list2cmdline([str(exe), "--profile", str(folder), "--light", "--mute",
                                  "--report", str(report), *args.extra])
    pixels = Pixels()
    startinfo = subprocess.STARTUPINFO()
    frames, stamps, probes = [], {}, []
    process = thread = hwnd = None
    result = {"scenario": args.scenario, "tracks": args.tracks, "lead": args.lead, "feedback": args.feedback, "renderer": args.renderer or "default",
              "gpu": args.gpu or "default", "retryMs": args.retry_ms, "syncFonts": args.sync_fonts,
              "focusTimeoutMs": args.focus_timeout_ms}
    expected = "WWWWWW"
    try:
        start = tick()
        process, thread, pid, tid = _winapi.CreateProcess(str(exe), cmd, None, None, False, 0,
                                                        env, None, startinfo)
        stamps["create"] = tick()
        result.update(pid=pid, start=start, hz=freq.value)
        def age():
            return (tick()-start)*MS
        while age() < 5000:
            if not _winapi.WaitForSingleObject(process, 0):
                hwnd = None
                raise RuntimeError("Process exited during startup")
            hwnd = user.FindWindowExW(None, hwnd, "YadaMusic.Desktop", None)
            owner = w.DWORD()
            if hwnd and user.GetWindowThreadProcessId(hwnd, c.byref(owner)) == tid and owner.value == pid:
                stamps.setdefault("hwnd", tick())
                if user.IsWindowVisible(hwnd):
                    break
                hwnd = None
            if not hwnd:
                time.sleep(.0006)
        else:
            hwnd = None
            raise RuntimeError("No visible YadaMusic window")
        stamps["visible"] = tick()
        # The launcher may lack foreground rights. Raise only the new
        # window for capture without activating it or moving the pointer.
        if not user.SetWindowPos(hwnd, -1, 0, 0, 0, 0, 0x4013):
            raise c.WinError()
        pixels.configure(hwnd)
        scale = pixels.scale
        result["dpi"] = round(scale*96)
        xy = point(round(339*scale), round(38*scale))
        if args.transport:
            # Two Next events, Previous, Pause. The sequence should land
            # on the second saved entry even when the DB is still locked.
            stamps["mediaKeys"] = tick()
            for vk in [0xb0, 0xb0, 0xb1, 0xb3]:
                post(hwnd, 0x100, vk, 1)
                post(hwnd, 0x101, vk, 0xc0000001)
        if args.lead == "queue":
            queue_input(hwnd, scale, stamps, immediate=True)
            # The queue-first trial measures the first two messages.
            # Give the page time to settle before changing focus.
            time.sleep(.54)
        info = Gui(c.sizeof(Gui))
        child = None
        while age() < args.focus_timeout_ms:
            if "click" not in stamps or (args.retry_ms and not child and (tick()-stamps["click"])*MS > args.retry_ms):
                stamps.setdefault("firstClick", tick())
                stamps["click"] = tick()
                post(hwnd, 0x201, 1, xy)
                post(hwnd, 0x202, 0, xy)
                result["attempts"] = result.get("attempts", 0)+1
            if not child and user.GetGUIThreadInfo(tid, c.byref(info)) and info.focus and user.IsChild(hwnd, info.focus):
                child = info.focus
                stamps["editor"] = tick()
                for ch in expected:
                    post(child, 0x102, ord(ch), 1)
            if user.WindowFromPoint(w.POINT(pixels.x+88, pixels.y+8)) == hwnd:
                frames.append(pixels.grab())
            if child and (tick()-stamps["editor"])*MS > 150:
                break
            time.sleep(.0008)
        if not child:
            raise RuntimeError(f"No native search focus observed by {args.focus_timeout_ms} ms")
        buf = c.create_unicode_buffer(128)
        def verify():
            return user.SendMessageTimeoutW(child, 13, len(buf), c.addressof(buf), 2, 400, None) and buf.value == expected
        result["verified"] = bool(verify())
        if args.scenario == "locked" and result["verified"]:
            args.typed.set()
        result["initial"] = sample(process)
        if args.handoff:
            # The player waits for a quiet period. Vary arrival across the
            # boundary, then verify every subsequent character, in order.
            # Sweep both sides of promotion. Classify hits against the
            # actual switch interval from the process after it closes.
            offset = args.probe_start + (args.iteration * 17) % args.probe_span
            deadline = stamps["editor"] + offset/MS
            time.sleep(max(0, (deadline-tick())/freq.value))
            for ch in 'iệtx':
                expected += ch
                sent = tick()
                post(child, 0x102, ord(ch), 1)
                while not verify() and (tick()-sent)*MS < 500:
                    time.sleep(.0006)
                probes.append((sent, tick()))
                result["verified"] &= buf.value == expected
                time.sleep(.008)
        post(hwnd, 0x100, 27, 1)
        post(hwnd, 0x101, 27, 0xc0000001)
        if args.lead == "search":
            queue_input(hwnd, scale, stamps, args.feedback)
        time.sleep(max(.55, (args.duration-age())/1000))
        result["settled"] = sample(process)
        if args.idle_ms:
            # Measure the same quiet page in both binaries. The editor has
            # been released, the queue is open and no further input is sent.
            begin = tick()
            time.sleep(args.idle_ms/1000)
            end = sample(process)
            elapsed = (tick()-begin)*MS
            delta = end["cpuMs"]-result["settled"]["cpuMs"]
            result["idle"] = dict(idleMs=round(elapsed,4), idleCpuMs=delta,
                                  idleCorePct=round(100*delta/elapsed,4),
                                  idleWorkingMiB=end["workingMiB"], idlePrivateMiB=end["privateMiB"])
        stamps["closing"] = tick()
    except Exception as ex:
        result["failure"] = str(ex)
    finally:
        if hwnd and process and user.GetWindowThreadProcessId(hwnd, c.byref(owner)) == tid and owner.value == pid:
            user.PostMessageW(hwnd, 16, 0, 0)
        if process:
            if _winapi.WaitForSingleObject(process, 6500 if hwnd else 50):
                _winapi.TerminateProcess(process, 1)
                _winapi.WaitForSingleObject(process, 5000)
                result["failure"] = "Timed out"
            result["exit"] = _winapi.GetExitCodeProcess(process)
            _winapi.CloseHandle(thread)
            _winapi.CloseHandle(process)
        pixels.close()
    if args.transport:
        with contextlib.closing(sqlite3.connect(folder/"library.db")) as db:
            state = dict(db.execute("SELECT k,v FROM prefs WHERE k IN ('cursor','resumeTrack')"))
            slots = db.execute("SELECT slot,id FROM entries WHERE name='' ORDER BY slot").fetchall()
            result["transport"] = state
            if state != {"cursor":"1","resumeTrack":"2"} or slots != [(i,i+1) for i in range(args.tracks)]:
                result["failure"] = result.get("failure", "Early transport failed to preserve selection or queue")
    app = json.loads(report.read_text()) if report.exists() else {}
    if args.renderer and app.get("bootstrap") != args.renderer:
        result["failure"] = result.get("failure", f'Requested {args.renderer}, got {app.get("bootstrap")}')
    if args.renderer == "dib" and args.gpu not in ("before","during") and (app.get("d3dModule") or app.get("warpModule")):
        result["failure"] = "DIB startup loaded the D3D stack"
    result["app"] = app
    stamps.update({k:v for k,v in app.get("qpc", {}).items() if v})
    if frames:
        # A missed click still has an observable first frame.
        if args.lead == "search":
            stamps["framePixels"] = match(frames, scale, 70, 187, stamps.get("submit", start))
        if result.get("verified") and stamps.get("textFrame"):
            stamps["textPixels"] = match(frames, scale, 292, 369, stamps["textFrame"])
        result["pixelSamples"] = len(frames)
    result["times"] = {k:round((v-start)*MS, 4) for k,v in stamps.items() if v}
    result["intervals"] = {key:round((stamps[b]-stamps[a])*MS, 4) for key,a,b in (
        ("clickToFocus","firstClick","focus"), ("clickToDispatch","firstClick","mouseDown"),
        ("textToPixels","text","textPixels"), ("navFeedback","navKey","navFrame"),
        ("scrollFeedback","wheelSent","scrollFrame"), ("handoff","switchBegin","hardware"),
        ("navVisible","navKey","navPixels"), ("scrollVisible","wheelSent","scrollPixels"))
        if stamps.get(a) and stamps.get(b)}
    result["probes"] = [[round((s-start)*MS, 4), round((t-s)*MS, 4)] for s,t in probes]
    result["probePhases"] = [
        "handoff" if stamps.get("switchBegin", math.inf) <= when < stamps.get("hardware", math.inf)
        else "hardware" if when >= stamps.get("hardware", math.inf)
        else "preparing" if when >= stamps.get("gpuStart", math.inf) else "bootstrap"
        for when,_ in probes]
    return result


def summary(rows):
    print(f"runs {len(rows)}, verified {sum(bool(r.get('verified')) for r in rows)}, "
          f"one click {sum(r.get('attempts') == 1 for r in rows)}")
    print("metric            hits   median      p95      p99      max (ms)")
    for key in ("create", "crt", "entry", "shown", "present", "framePixels", "focus", "editor", "text",
                "textFrame", "textPixels", "navigation", "navFrame", "wheel", "scrollFrame", "hardware",
                "clickToDispatch","clickToFocus","textToPixels","navFeedback","scrollFeedback","navPixels","scrollPixels","navVisible","scrollVisible","handoff"):
        values = sorted(v[key] for r in rows if key in (v:=r["times"] | r.get("intervals",{})))
        if values:
            print(f'{key:16s} {len(values):3d}/{len(rows)}', *[f'{x:8.2f}' for x in (
                statistics.median(values), *[values[math.ceil(p*len(values))-1] for p in (.95,.99,1)])])


@contextlib.contextmanager
def stress(args):
    """Bound the load to this test. Do not evict system caches or swap out other apps."""
    workers, reserve = [], None
    try:
        if args.scenario == 'cpu':
            for _ in range(min(8, max(1, os.cpu_count()//2))):
                workers.append(subprocess.Popen([sys.executable, "-c", "while True: pass"],
                                                creationflags=subprocess.CREATE_NO_WINDOW))
            time.sleep(.4)
        if args.scenario == 'memory':
            stats = (c.c_uint64 * 8)(64)
            if not kernel.GlobalMemoryStatusEx(stats) or stats[2] < 2304*2**20:
                raise RuntimeError("Insufficient free RAM for a bounded 768 MiB allocation")
            reserve = bytearray(768*2**20)
            reserve[::4096] = b'x' * (len(reserve)//4096)
        yield
    finally:
        for process in workers:
            process.terminate()
            process.wait()
        del reserve


@contextlib.contextmanager
def conditions(exe, folder, args):
    env = dict(os.environ)
    env.pop("YADAMUSIC_WARP", None)
    for key in ("YADAMUSIC_BOOTSTRAP", "YADAMUSIC_GPU_START", "YADAMUSIC_OFFLINE", "YADAMUSIC_SYNC_FONTS"):
        env.pop(key, None)
    if args.sync_fonts:
        env["YADAMUSIC_SYNC_FONTS"] = "1"
    if args.renderer:
        env["YADAMUSIC_BOOTSTRAP"] = args.renderer
    if args.gpu:
        env["YADAMUSIC_GPU_START"] = args.gpu
    with contextlib.ExitStack() as cleanup:
        if args.scenario == 'fresh-image':
            # Cold-file proxy only. The OS, system libraries and driver are warm.
            dest = Path(cleanup.enter_context(tempfile.TemporaryDirectory(prefix="yada-image-")))
            for f in [exe, *exe.parent.glob("*.dll")]:
                if not kernel.CopyFileExW(str(f), str(dest/f.name), None, None, None, 0x1000):
                    raise c.WinError()
            shutil.copytree(exe.parent/"assets", dest/"assets")
            exe = dest/exe.name
        if args.scenario == 'offline':
            env['YADAMUSIC_OFFLINE'] = '1'
        if args.scenario == 'locked':
            db = cleanup.enter_context(contextlib.closing(sqlite3.connect(folder/"library.db", check_same_thread=False)))
            db.execute("PRAGMA journal_mode=DELETE")
            db.execute("BEGIN EXCLUSIVE")
            # Hold through a verified edit even on a slow first launch.
            # Keep a hard cap below Store::open's two-second busy timeout.
            args.typed = threading.Event()
            def release():
                args.typed.wait(.95)
                db.rollback()
            timer = threading.Timer(.55, release)
            timer.start()
            cleanup.callback(timer.join)
            cleanup.callback(args.typed.set)
        yield exe, env


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--out", type=Path, help="New JSONL file. If omitted, only print results.")
    parser.add_argument("--control", type=Path, help="Alternate AB/BA with an instrumented control executable")
    parser.add_argument("--transport", action="store_true", help="Exercise queued media keys and check the saved selection")
    parser.add_argument("--retry-ms", type=int, default=0, help="Legacy comparison only. By default post exactly one click.")
    parser.add_argument("--count", type=int, default=30)
    parser.add_argument("--tracks", type=int, default=96)
    parser.add_argument("--focus-timeout-ms", type=int, default=2200,
                        help="Deadline from launch for observing native focus. Report separately if changed.")
    parser.add_argument("--duration", type=int, default=1380, help="minimum observation time, ms")
    parser.add_argument("--idle-ms", type=int, default=0, help="Extra quiet interval to sample process CPU and memory")
    parser.add_argument("--scenario", choices=["warm","cpu","memory","locked","fresh-image","offline"], default="warm")
    parser.add_argument("--renderer", choices=["warp","dib","d2d","hardware"])
    parser.add_argument("--gpu", choices=["before","during","after","idle"])
    parser.add_argument("--lead", choices=["search","queue"], default="search")
    parser.add_argument("--feedback", action="store_true", help="Isolate Queue and scroll pixel changes after settling")
    parser.add_argument("--sync-fonts", action="store_true")
    parser.add_argument("--handoff", action="store_true")
    parser.add_argument("--probe-start", type=int, default=196, help="First handoff probe offset after focus in ms")
    parser.add_argument("--probe-span", type=int, default=73, help="Sweep width in ms")
    parser.add_argument("--max-focus-p95", type=float, help="Optional machine-specific regression limit in ms")
    parser.add_argument("--max-pixels-p95", type=float, help="Optional machine-specific typed-text limit in ms")
    parser.add_argument("--extra", nargs=argparse.REMAINDER, default=[])
    args = parser.parse_args()
    exe = args.exe.resolve(strict=True)
    rows = []
    if args.lead == "queue" and (args.feedback or args.scenario == "locked"):
        parser.error("Use a separate queue-first trial without the database lock or pixel dwell")
    if args.probe_span < 1 or args.probe_start < 0:
        parser.error("Invalid handoff sweep")
    if args.focus_timeout_ms < 1:
        parser.error("Focus timeout must be positive")
    if args.idle_ms < 0 or args.retry_ms < 0 or args.duration < 0:
        parser.error("Negative durations are invalid")
    if args.count < 1 or args.tracks < 32:
        parser.error("Supply at least one run and enough tracks to scroll (32+)")
    if args.control and not args.out:
        parser.error("--control needs --out for separate candidate and control JSONL")
    control = []
    with contextlib.ExitStack() as cleanup:
        runs = [(exe, args.out, rows)]
        if args.control:
            old = args.control.resolve(strict=True)
            runs.append((old, args.out.with_name(args.out.stem+"-control.jsonl"), control))
        cases = []
        for binary, path, series in runs:
            out = cleanup.enter_context(path.open("x", encoding="utf-8")) if path else None
            folder = Path(cleanup.enter_context(tempfile.TemporaryDirectory(prefix="yada-probe-")))
            seed(folder, args.tracks)
            cases.append((binary, out, series, folder))
        cleanup.enter_context(stress(args))
        for i in range(args.count):
            args.iteration = i
            for binary, out, series, folder in (cases if i%2 == 0 else reversed(cases)):
                if args.transport:
                    transport_fixture(folder)
                with conditions(binary, folder, args) as (program, env):
                    row = launch(program, folder, args, env)
                series.append(row)
                if out:
                    print(json.dumps(row), file=out, flush=True)
                print(i+1, "control" if series is control else "candidate", row.get("failure", ""),
                      row["times"].get("editor"), row["times"].get("textPixels"),
                      row.get("attempts"), row.get("verified"), flush=True)
    if control:
        print("Control")
        summary(control)
        print("Candidate")
    summary(rows)
    required = {"focus","text","textFrame","framePixels","textPixels","navigation","navFrame","wheel","scrollFrame"}
    if args.lead == "queue":
        required.remove("framePixels")
    if args.feedback:
        required.update(("navPixels", "scrollPixels"))
    if args.handoff:
        required.add("hardware")
    for key, limit in (("focus",args.max_focus_p95), ("textPixels",args.max_pixels_p95)):
        if limit is not None:
            p95 = sorted(r["times"].get(key, math.inf) for r in rows)[math.ceil(.95*len(rows))-1]
            if p95 > limit:
                raise SystemExit(f"{key} p95 {p95:.2f} ms exceeds budget {limit} ms")
    if args.scenario == "locked" and any(not r["times"].get("hydrated") or
            r["times"].get("text", math.inf) >= r["times"]["hydrated"] for r in rows):
        raise SystemExit("Text must reach the real editor before the locked library has hydrated")
    if any(r.get("failure") or r.get("exit") or not r.get("verified") or r["attempts"] != 1 or
           not required.issubset(r["times"]) for r in rows):
        raise SystemExit(1)


if __name__ == "__main__":
    main()
