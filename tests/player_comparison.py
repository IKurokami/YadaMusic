"""Local Windows player comparison. Requires pywin32 and psutil.
Runs the GUI trial on an inactive desktop. Never switch to it or automate
the user's input. Tray measurements are separate and opt-in."""

import csv
import ctypes as c
import os
import sqlite3
import statistics
import subprocess
import sys
import time
import uuid
from ctypes import wintypes as w
from pathlib import Path

import psutil
import win32api
import win32con as wc
import win32gui as wg
import win32process as wp
import win32service as ws
from startup_probe import seed, transport_fixture


class Counters(c.Structure):
    _fields_ = [
        ("cb", w.DWORD),
        ("faults", w.DWORD),
        ("base", c.c_size_t * 9),
        ("privateWS", c.c_size_t),
        ("sharedCommit", c.c_uint64),
    ]


def ram(pid):
    h = win32api.OpenProcess(0x410, False, pid)
    info = Counters(c.sizeof(Counters))
    if not c.windll.psapi.GetProcessMemoryInfo(
        w.HANDLE(int(h)), c.byref(info), info.cb
    ):
        raise OSError(pid)
    assert info.privateWS > 0
    return info.privateWS / 1048576


def run(key, trial):
    tray = key.startswith("tray")
    prof = root / key
    prof.mkdir(exist_ok=True)
    exe = paths[key]
    env = dict(os.environ)
    for name in [
        "APPDATA",
        "LOCALAPPDATA",
        "USERPROFILE",
        "TEMP",
        "TMP",
        "YTM_DATA_DIR",
    ]:
        f = prof / name
        f.mkdir(exist_ok=True)
        env[name] = str(f)
    for leaf in ["Local", "Roaming", "LocalLow"]:
        (prof / "USERPROFILE/AppData" / leaf).mkdir(parents=True, exist_ok=True)
    env["LOCALAPPDATA"] = str(prof / "USERPROFILE/AppData/Local")
    env["APPDATA"] = str(prof / "USERPROFILE/AppData/Roaming")
    args = [str(exe)]
    report = prof / (str(trial) + ".json")
    if key == "pear":
        args += ["--user-data-dir=" + str(prof / "data")]
    if key == "simp":
        env["JAVA_TOOL_OPTIONS"] = "-Duser.home=" + str(prof / "USERPROFILE")
    if key == "yada" or tray:
        if not (prof / "library.db").exists():
            seed(prof, 3 if tray else 0)
            if tray:
                transport_fixture(prof)
        with sqlite3.connect(prof / "library.db") as db:
            db.executemany(
                "INSERT OR REPLACE INTO prefs VALUES(?,?)",
                [
                    ("taskbarPlayer", str(int(key == "tray-on"))),
                    ("interfaceStyle", "0"),
                    ("closeToTray", "0"),
                    ("playOnStartup", "0"),
                    ("cursor", "0"),
                    ("resumeTrack", "1"),
                ],
            )
        db.close()
        args += ["--profile", str(prof), "--report", str(report), "--mute"]
        if tray:
            (prof / "start-in-tray").touch()
            env["YADAMUSIC_OFFLINE"] = "1"
        else:
            args += ["--seconds", str(duration + 2)]
    si = wp.STARTUPINFO()
    if not tray:
        si.lpDesktop = desktopName
    t = time.perf_counter()
    proc, _thread, pid, _tid = wp.CreateProcess(
        str(exe),
        subprocess.list2cmdline(args),
        None,
        None,
        False,
        0x08000400,
        env,
        str(exe.parent),
        si,
    )
    main = psutil.Process(pid)

    def windows():
        if tray:
            result = []
            wg.EnumWindows(
                lambda hwnd, _: (
                    result.append(hwnd)
                    if wp.GetWindowThreadProcessId(hwnd)[1] == pid
                    else None
                ),
                None,
            )
            return result
        try:
            return [
                h
                for h in desktop.EnumDesktopWindows()
                if wp.GetWindowThreadProcessId(h)[1] == pid
            ]
        except win32api.error:
            return []

    seen = 0
    times = []
    nextSample = duration - 5
    try:
        while time.perf_counter() - t < duration:
            at = time.perf_counter() - t
            if not main.is_running():
                raise RuntimeError((key, wp.GetExitCodeProcess(proc)))
            if not seen and not tray:
                for hwnd in windows():
                    try:
                        _x, _y, right, bottom = wg.GetClientRect(hwnd)
                        if (
                            wg.IsWindowVisible(hwnd)
                            and wg.GetClassName(hwnd) != "SunAwtDialog"
                            and right >= 500
                            and bottom >= 320
                        ):
                            seen = round((time.perf_counter() - t) * 1000, 2)
                            print(
                                key,
                                "window",
                                seen,
                                wg.GetClassName(hwnd),
                                right,
                                bottom,
                                flush=True,
                            )
                            break
                    except win32api.error:
                        continue
            if at >= nextSample:
                processes = [main] + main.children(recursive=True)
                memory = cpu = 0
                for p in processes:
                    try:
                        m = ram(p.pid)
                        a = p.cpu_times()
                        cpu += a.user + a.system
                        memory += m
                    except (OSError, psutil.Error):
                        pass
                times.append((at, memory, cpu, len(processes)))
                nextSample += 0.5
            time.sleep(0.005 if not seen and not tray else 0.025)
        if not tray and not seen:
            raise RuntimeError(
                "No large visible client "
                + key
                + " "
                + str(
                    [
                        (wg.GetClassName(h), wg.GetWindowText(h), wg.GetClientRect(h))
                        for h in windows()
                    ][:8]
                )
            )
    finally:
        children = main.children(recursive=True) if main.is_running() else []
        if main.is_running():
            for hwnd in windows():
                try:
                    if wg.GetClassName(hwnd) == "YadaMusic.Desktop" or (
                        not tray and wg.IsWindowVisible(hwnd)
                    ):
                        wg.PostMessage(hwnd, wc.WM_CLOSE, 0, 0)
                except win32api.error:
                    continue
            try:
                main.wait(3)
            except psutil.TimeoutExpired:
                if tray:
                    raise
                main.terminate()
                main.wait(4)
        for p in children:
            try:
                if p.is_running():
                    p.terminate()
            except psutil.Error:
                pass
    status = "n/a"
    if key == "yada" or tray:
        status = (
            Path(str(report) + ".taskbar.txt").read_text(encoding="utf-8-sig").strip()
        )
    if any(x[1] <= 0 for x in times) or times[-1][2] < times[0][2]:
        raise RuntimeError("Invalid counters")
    dt = times[-1][0] - times[0][0]
    out = [
        trial,
        key,
        seen,
        round(statistics.median(x[1] for x in times), 3),
        round(100 * (times[-1][2] - times[0][2]) / os.cpu_count() / dt, 4),
        len(times),
        times[-1][-1],
        status,
    ]
    print(out, flush=True)
    with (base / (label + ".csv")).open("a", newline="") as f:
        csv.writer(f).writerow(out)
    time.sleep(0.75)


if __name__ == "__main__":
    if len(sys.argv) < 6:
        raise SystemExit(
            "Usage: player_comparison.py BASE LABEL SECONDS TRIALS PLAYER ..."
        )
    base = Path(sys.argv[1]).resolve()
    label = sys.argv[2]
    if not label.replace("-", "").isalnum():
        raise SystemExit("Use letters, numbers and hyphens for the label")
    duration = int(sys.argv[3])
    if duration < 6 or int(sys.argv[4]) < 1:
        raise SystemExit("Use at least six seconds and one trial")
    exe = base / "full/YadaMusic.exe"
    paths = {
        "yada": exe,
        "tray-on": exe,
        "tray-off": exe,
        "aeri": Path(os.environ["ProgramFiles"]) / "ytm-rs/ytm-rs.exe",
        "simp": base / "simp/bin/SimpMusic.exe",
        "pear": base / "pear/YouTube Music.exe",
    }
    desktopName = "YadaBench" + uuid.uuid4().hex
    desktop = ws.CreateDesktop(desktopName, 0, 0x1FF, None)
    root = base / ("profiles-" + label)
    root.mkdir(exist_ok=False)
    keys = sys.argv[5:]
    with (base / (label + ".csv")).open("w", newline="") as f:
        csv.writer(f).writerow(
            [
                "trial",
                "player",
                "window_ms",
                "private_ws_mib",
                "cpu_percent",
                "samples",
                "processes",
                "taskbar",
            ]
        )
    for trial in range(int(sys.argv[4])):
        for key in keys[trial % len(keys) :] + keys[: trial % len(keys)]:
            run(key, trial)
