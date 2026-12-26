"""Windows x64 image-load diagnostic. Never use debug timings as benchmark data.

Only debug the new isolated child, without changing system trace settings,
reading its memory or intercepting other processes. Times include debugger
round trips. For unperturbed timings use startup_probe.py and ETW.
"""
import argparse
import ctypes as c
from ctypes import wintypes as w
import json
import os
from pathlib import Path
import subprocess
import tempfile
import time
import _winapi
from startup_probe import kernel, MS, tick, seed


class DebugEvent(c.Structure):
    # DEBUG_EVENT on x64. The largest union member is EXCEPTION_DEBUG_INFO.
    _fields_ = [("code", w.DWORD), ("pid", w.DWORD), ("tid", w.DWORD), ("data", c.c_uint64*20)]


kernel.WaitForDebugEvent.argtypes = (c.POINTER(DebugEvent), w.DWORD)
kernel.GetFinalPathNameByHandleW.argtypes = (w.HANDLE, w.LPWSTR, w.DWORD, w.DWORD)


def capture(exe, folder):
    if c.sizeof(c.c_void_p) != 8:
        raise RuntimeError("Requires a 64-bit Python interpreter")
    metrics = folder/"app.json"
    seed(folder, 96)
    cmd = subprocess.list2cmdline([str(exe), "--profile", str(folder), "--test-hidden",
                                  "--seconds", "1", "--report", str(metrics)])
    rows = []
    event = DebugEvent()
    name = c.create_unicode_buffer(32768)
    info = subprocess.STARTUPINFO()
    start = tick()
    process, thread, pid, _ = _winapi.CreateProcess(str(exe), cmd, None, None, False,
                                                  2, dict(os.environ), None, info)
    rows.append((tick(), "CreateProcess returned"))
    initial_break = True
    try:
        limit = time.monotonic()+25
        while time.monotonic() < limit:
            if not kernel.WaitForDebugEvent(c.byref(event), 3000):
                raise c.WinError()
            when = tick()
            status = 0x10002  # DBG_CONTINUE
            if event.code in (3, 6):  # CREATE_PROCESS, LOAD_DLL
                handle = event.data[0]
                path = "(unavailable)"
                if handle:
                    if kernel.GetFinalPathNameByHandleW(handle, name, len(name), 0):
                        path = Path(name.value).name
                    _winapi.CloseHandle(handle)
                rows.append((when, path))
            elif event.code == 1:
                if initial_break and event.data[0] & 0xffffffff == 0x80000003:
                    rows.append((when, "initial loader breakpoint"))
                    initial_break = False
                else:
                    status = 0x80010001  # Preserve normal exception handling.
            if not kernel.ContinueDebugEvent(pid, event.tid, status):
                raise c.WinError()
            if event.code == 5:
                break
        else:
            raise TimeoutError("Diagnostic child failed to close")
    finally:
        if _winapi.WaitForSingleObject(process, 1000):
            _winapi.TerminateProcess(process, 1)
        _winapi.CloseHandle(thread)
        _winapi.CloseHandle(process)
    qpc = json.loads(metrics.read_text())["qpc"]
    rows += [(value, f"[{key}]") for key, value in qpc.items() if value]
    return [dict(ms=round((t-start)*MS, 4), label=label) for t, label in sorted(rows)]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="yada-loader-") as folder:
        rows = capture(args.exe.resolve(strict=True), Path(folder))
    with args.out.open("x", encoding="utf-8") as dest:
        json.dump(rows, dest, indent=2)
    print(f"{len(rows)} image and application events recorded")
