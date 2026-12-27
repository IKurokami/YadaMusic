"""Measure only new, isolated YadaMusic children. Windows x64, Python + Pillow.
Sampling is external. Separate these runs from startup latency comparisons.
"""
import argparse
import contextlib
import csv
import ctypes as c
from ctypes import wintypes as w
import json
import math
import os
from pathlib import Path
import sqlite3
import statistics
import subprocess
import tempfile
import time
from startup_probe import Gui, Memory, MS, kernel, point, post, seed, tick, transport_fixture, user

MiB = 1024**2


class Counters(Memory):
    _fields_ = [('privateWS', c.c_size_t), ('sharedCommit', c.c_uint64)]


class Region(c.Structure):
    _fields_ = [('base', c.c_size_t), ('allocation', c.c_size_t), ('initial', w.DWORD),
                ('partition', w.WORD), ('size', c.c_size_t), ('state', w.DWORD),
                ('protect', w.DWORD), ('type', w.DWORD)]


kernel.VirtualQueryEx.argtypes = (w.HANDLE, c.c_void_p, c.POINTER(Region), c.c_size_t)
kernel.VirtualQueryEx.restype = c.c_size_t
kernel.K32GetProcessMemoryInfo.argtypes = (w.HANDLE, c.c_void_p, w.DWORD)
user.ShowWindowAsync.argtypes = (w.HWND, c.c_int)
user.IsIconic.argtypes = (w.HWND,)
user.GetDpiForWindow.argtypes = (w.HWND,)
user.IsChild.argtypes = (w.HWND,w.HWND)
user.IsWindowVisible.argtypes = (w.HWND,)


class GpuCounter:
    # PDH separates dedicated and shared WDDM usage. These are different
    # classifications from DXGI local/nonlocal segments, especially on UMA.
    class Value(c.Structure):
        _fields_ = [("status",w.DWORD),("value",c.c_int64)]

    def __init__(self):
        pdh = self.dll = c.windll.pdh
        self.handle, self.counters = w.HANDLE(), {}
        if pdh.PdhOpenQueryW(None,0,c.byref(self.handle)):
            return
        for name in ('Dedicated Usage','Shared Usage','Total Committed'):
            counter = w.HANDLE()
            path = r'\GPU Process Memory(*)' + '\\' + name
            if not pdh.PdhAddEnglishCounterW(self.handle,path,0,c.byref(counter)):
                self.counters[name] = counter

    def close(self):
        if self.handle:
            self.dll.PdhCloseQuery(self.handle)
            self.handle = None

    def read(self,pid):
        class Item(c.Structure):
            _fields_ = [('name',w.LPWSTR),('sample',GpuCounter.Value)]
        result = {}
        if not self.handle or self.dll.PdhCollectQueryData(self.handle):
            return result
        for name,counter in self.counters.items():
            size, count = w.DWORD(), w.DWORD()
            get = self.dll.PdhGetFormattedCounterArrayW
            get(counter, 0x400, c.byref(size), c.byref(count), None)
            if not 0 < size.value < 16*MiB:
                continue
            data = c.create_string_buffer(size.value)
            if get(counter, 0x400, c.byref(size), c.byref(count), data):
                continue
            a = c.cast(data,c.POINTER(Item))
            matches = [a[i].sample.value for i in range(count.value) if
                       a[i].sample.status in (0,1) and a[i].name.startswith(f"pid_{pid}_")]
            if matches:
                result[name] = sum(matches)
        return result


def snapshot(process):
    m = Counters()
    m.size = c.sizeof(m)
    if not kernel.K32GetProcessMemoryInfo(process, c.byref(m), m.size):
        raise c.WinError()
    return dict(private=m.private, privateWS=m.privateWS, totalWS=m.working,
                peakWS=m.peak, peakPrivate=m.quota[-1], faults=m.faults,
                sharedCommit=m.sharedCommit)


def regions(process):
    # Do not suspend threads. This walk is an approximate snapshot of
    # the target. A guarded reservation is only a proxy for stack space.
    out = dict(reservedOnly=0, committedVA=0, image=0, mapped=0, privateVA=0,
               guardedCommitted=0, guardedReserved=0, guards=0)
    blocks, guarded = {}, set()
    r = Region()
    addr = 0
    while kernel.VirtualQueryEx(process, addr, c.byref(r), c.sizeof(r)):
        if r.state in (0x1000, 0x2000):
            group = blocks.setdefault(r.allocation, [0, 0])
            group[0] += r.size
            if r.state == 0x1000:
                out['committedVA'] += r.size
                group[1] += r.size
                out[{0x1000000:'image', 0x40000:'mapped', 0x20000:'privateVA'}[r.type]] += r.size
                if r.protect & 0x100:
                    guarded.add(r.allocation)
            else:
                out['reservedOnly'] += r.size
        if r.base + r.size <= addr:
            raise RuntimeError("Invalid region")
        addr = r.base + r.size
    for a in guarded:
        out['guardedReserved'] += blocks[a][0]
        out['guardedCommitted'] += blocks[a][1]
    out['guards'] = len(guarded)
    return out


def fixture(folder, args):
    seed(folder, args.tracks)
    if args.mode in ('play', 'minplay'):
        transport_fixture(folder)
        if args.page == 'lyrics':
            text = ''.join(f'[00:0{n}.00]Dòng {n} lời bài hát\n' for n in range(8))
            for track in folder.glob('silent-*.wav'):
                track.with_suffix('.lrc').write_text(text,encoding='utf-8')
    if not args.no_sidecars and args.mode in ('scroll', 'navigate', 'minimize', 'resize'):
        from PIL import Image
        # Local independent sidecars exercise real WIC decode and upload.
        for i in range(1, min(512, args.tracks)+1):
            Image.new("RGB", (512, 512), ((i*37)%255,(i*17)%255,(i*3)%255)).save(folder/f"{i}.jpg")
    with contextlib.closing(sqlite3.connect(folder/"library.db")) as db, db:
        db.executemany("INSERT OR REPLACE INTO prefs VALUES(?,?)",
                       [('onlineSuggestions','0'), ('syncSources','0'), ('autoplayRadio','0')])


def search(hwnd, tid, i):
    scale = user.GetDpiForWindow(hwnd)/96
    xy = point(round(339*scale),round(38*scale))
    if i==0:
        post(hwnd, 0x201, 1, xy)
        post(hwnd, 0x202, 0, xy)
    gui = Gui(c.sizeof(Gui))
    until = time.monotonic()+.45
    while time.monotonic()<until:
        if user.GetGUIThreadInfo(tid,c.byref(gui)) and gui.focus and user.IsChild(hwnd,gui.focus):
            break
        time.sleep(.005)
    else:
        raise RuntimeError('Search lost focus')
    value = f'Record {i+1}'
    buf = c.create_unicode_buffer(64)
    # Select the previous query in the native editor and verify replacement.
    if i and not user.SendMessageTimeoutW(gui.focus,0xb1,0,-1,2,300,None):
        raise RuntimeError('Search selection timed out')
    for ch in value:
        post(gui.focus,0x102,ord(ch),1)
    until = time.monotonic()+.35
    while time.monotonic()<until:
        if user.SendMessageTimeoutW(gui.focus,13,len(buf),c.addressof(buf),2,300,None) and buf.value==value:
            return
        time.sleep(.005)
    raise RuntimeError(f'Expected {value!r}, editor returned {buf.value!r}')


def launch(exe, args):
    with tempfile.TemporaryDirectory(prefix="yada-mem-") as tmp:
        folder = Path(tmp)
        fixture(folder, args)
        report = folder / 'metrics.json'
        argsv = [str(exe), '--profile', str(folder), '--report', str(report),
                 '--mute', '--light', '--page', args.page]
        if args.mode in ('play', 'minplay'):
            argsv += ['--play']
        if args.mode == 'navigate':
            argsv += ['--exercise']
        if args.mode == '4k':
            argsv += ['--test-hidden','--seconds','60','--size','1920x1080','--dpi','192']
        env = dict(os.environ, YADAMUSIC_OFFLINE='1')
        for k in ('YADAMUSIC_WARP','YADAMUSIC_BOOTSTRAP','YADAMUSIC_GPU_START','YADAMUSIC_MEMORY_REPORT'):
            env.pop(k, None)
        env.pop('YADAMUSIC_MEMORY_HEAP',None)
        if args.heap:
            env["YADAMUSIC_MEMORY_HEAP"] = "1"
        if args.warp:
            env["YADAMUSIC_WARP"] = "1"
        if args.detail:
            env["YADAMUSIC_MEMORY_REPORT"] = str(folder/'memory.csv')
        gpu = GpuCounter() if args.gpu else None
        gpu_samples = []
        next_gpu = 750
        start = tick()
        proc = subprocess.Popen(argsv, env=env)
        handle = w.HANDLE(int(proc._handle))
        hwnd = None
        samples, marks, maps = [], {}, {}
        elapsed = lambda: (tick()-start)*MS
        next_action = 1650
        action_count = 0
        try:
            while elapsed() < args.seconds*1000:
                if proc.poll() is not None:
                    raise RuntimeError(f"Unexpected child exit {proc.returncode}")
                stamp = elapsed()
                samples.append(dict(ms=round(stamp,3), **snapshot(handle)))
                if hwnd is None and stamp >= 60:
                    owner = w.DWORD()
                    h = None
                    while True:
                        h = user.FindWindowExW(None,h,"YadaMusic.Desktop",None)
                        if not h:
                            break
                        tid = user.GetWindowThreadProcessId(h,c.byref(owner))
                        if owner.value == proc.pid:
                            hwnd = h
                            break
                if gpu and stamp >= next_gpu:
                    gpu_samples.append(dict(ms=round(stamp,3), **gpu.read(proc.pid)))
                    next_gpu = stamp+800
                if hwnd and stamp > 1500 and 'settled' not in maps:
                    maps['settled'] = regions(handle)
                if hwnd and stamp >= next_action:
                    if args.mode in ('minimize','minplay'):
                        if action_count == 0:
                            user.ShowWindowAsync(hwnd, 6)
                            marks['minimize'] = stamp
                            next_action = stamp + args.hold*1000
                        elif action_count == 1:
                            if not user.IsIconic(hwnd):
                                raise RuntimeError("Minimization failed")
                            maps["minimized"] = regions(handle)
                            user.ShowWindowAsync(hwnd, 9)
                            marks['restore'] = elapsed()
                            next_action = math.inf
                    elif args.mode == 'search' and stamp < args.seconds*1000-900:
                        search(hwnd,tid,action_count)
                        marks['queries'] = action_count+1
                        next_action = stamp+420
                    elif args.mode == 'scroll' and stamp < args.seconds*1000-args.settle*1000:
                        pt = w.POINT(395, 407)
                        user.ClientToScreen(hwnd, c.byref(pt))
                        delta = -480 if action_count % 100 < 50 else 480
                        post(hwnd, 0x20a, (delta & 65535)<<16, point(pt.x,pt.y))
                        next_action = stamp+85
                    elif args.mode == 'resize' and stamp < args.seconds*1000-1500:
                        wh = [(950, 680), (1540, 980), (1330, 858)][action_count%3]
                        if not user.SetWindowPos(hwnd, None, 0,0,*wh,0x4016):
                            raise c.WinError()
                        next_action = stamp+225
                    else:
                        next_action = math.inf
                    action_count += 1
                time.sleep(.004 if stamp < 1300 else .045)
            if not hwnd:
                raise RuntimeError('Missing window')
            if 'minimize' in marks and ('restore' not in marks or user.IsIconic(hwnd)):
                raise RuntimeError('Missing restore')
            if args.mode not in ('4k','minimize','minplay') and user.IsIconic(hwnd):
                raise RuntimeError('Test window was minimized externally')
            maps["end"] = regions(handle)
        finally:
            if gpu:
                gpu.close()
            owner = w.DWORD()
            if hwnd and user.GetWindowThreadProcessId(hwnd, c.byref(owner)) and owner.value == proc.pid:
                user.PostMessageW(hwnd, 16, 0, 0)
            try:
                proc.wait(10)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()
                raise RuntimeError("Child teardown timed out")
        if proc.returncode:
            raise RuntimeError(f"Failed exit {proc.returncode}")
        app = json.loads(report.read_text())
        # Published 2.0 controls expose final counters but no QPC milestones.
        # Keep their external samples without inventing a handoff interval.
        times = {k:round((q-start)*MS,3) for k,q in app.get('qpc',{}).items() if q}
        def nearest(t):
            return min(samples, key=lambda r:abs(r['ms']-t))
        phases = {k:nearest(times[k]) for k in ('entry','device','surface','present','gpuStart',
                    'gpuPrepared','switchBegin','hardware','hydrated') if k in times}
        for label, lo, hi in [('startup',0,times.get('hardware',-1)),
                              ('overlap',times.get('gpuStart',math.inf),times.get('hardware',0)),
                              ('run',0,math.inf)]:
            seg = [s for s in samples if lo<=s['ms']<=hi]
            if seg:
                phases[label+'Peak'] = max(seg,key=lambda s:s['private'])
        if 'restore' in marks:
            phases['minimized'] = nearest(marks['restore']-100)
        phases['end'] = samples[-1]
        detail = folder/'memory.csv'
        perf = {k:app[k] for k in ('inputToPresentP95','intervalP95','drawP95','responseSamples',
                                  'textChanges','searchMs','graphicsHandoffMs') if k in app}
        return dict(mode=args.mode, tracks=args.tracks, page=args.page, seconds=args.seconds,
                    settle=args.settle, perf=perf, warp=args.warp, noSidecars=args.no_sidecars,
                    phases=phases, events=marks, maps=maps, times=times,
                    frames=app['presents'], audio=app['audioFrames'], underruns=app['underruns'],
                    software=app['software'], samples=samples, gpu=gpu_samples,
                    detail=detail.read_text().splitlines() if detail.exists() else [])


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("exe",type=Path)
    p.add_argument("--control",type=Path)
    p.add_argument("--out",type=Path,help="Create a new JSONL sample file")
    p.add_argument("--count",type=int,default=3)
    p.add_argument("--tracks",type=int,default=96)
    p.add_argument("--seconds",type=float,default=3)
    p.add_argument("--mode",default="idle",choices=['idle','play','scroll','minimize','minplay','resize','navigate','4k','search'])
    p.add_argument("--page",default='queue',choices=['queue','library','music','lyrics','remix','settings'])
    p.add_argument("--no-sidecars",action="store_true",
                   help="Run the same interactions without generating JPEG artwork")
    p.add_argument("--hold",type=float,default=6)
    p.add_argument("--settle",type=float,default=1.3,help="Seconds at rest after scrolling")
    p.add_argument("--require-hardware",action="store_true")
    p.add_argument("--warp",action="store_true")
    p.add_argument("--detail",action="store_true")
    p.add_argument("--gpu",action="store_true",help="Sample dedicated/shared WDDM counters with PDH")
    p.add_argument("--heap",action="store_true",help="Opt in to intrusive default heap walks")
    p.add_argument("--max-private-mib",type=float,help="Limit final private commit in MiB")
    p.add_argument("--max-private-ws-mib",type=float,
                   help="Limit final resident private memory of the foreground player in MiB")
    p.add_argument("--max-growth-mib",type=float)
    p.add_argument("--max-tail-growth-mib",type=float,
                   help="Limit growth of median private bytes between the final two active 10 s windows")
    args = p.parse_args()
    if args.heap:
        args.detail = True
    if args.mode in ('minimize','minplay') and args.seconds < args.hold+3:
        p.error('Allow three extra seconds for minimize and restore')
    if args.mode == 'scroll' and (args.settle < 0 or args.seconds-args.settle<2):
        p.error('Allow two seconds before the post-scroll rest')
    if args.warp and args.require_hardware:
        p.error('Cannot require hardware with forced WARP')
    if args.max_tail_growth_mib is not None and args.seconds-(args.settle if args.mode=='scroll' else 0)<25:
        p.error('A trend measurement needs at least 25 seconds of workload')
    if args.count<1 or args.seconds<2 or args.tracks<3 or args.hold<=0:
        p.error('Invalid duration or count')
    runs = [('candidate',args.exe.resolve(strict=True))]
    if args.control:
        runs.append(('control',args.control.resolve(strict=True)))
    failed = False
    with (args.out.open('x',encoding='utf-8') if args.out else contextlib.nullcontext()) as out:
        for i in range(args.count):
            for role,exe in (runs if i%2==0 else reversed(runs)):
                r=launch(exe,args)
                r.update(role=role,iteration=i+1)
                if out:
                    print(json.dumps(r),file=out,flush=True)
                end=r['phases']['end']
                print(i+1,role,'private WS end / sampled peak, private commit end / peak (MiB)',
                      *[round(b/MiB,2) for b in (end['privateWS'],max(s['privateWS'] for s in r['samples']),
                                                  end['private'],end['peakPrivate'])],
                      'frames',r['frames'],'underruns',r['underruns'],flush=True)
                if role=='candidate':
                    if args.max_tail_growth_mib is not None:
                        stop = (args.seconds-(args.settle if args.mode=='scroll' else 0))*1000
                        def median_at(t):
                            return statistics.median(x['private'] for x in r['samples'] if t-10000<=x['ms']<t)
                        change = (median_at(stop)-median_at(stop-10000))/MiB
                        print(f'Last two 10 s windows changed by {change:.2f} MiB',flush=True)
                        failed |= change>args.max_tail_growth_mib
                    if args.detail:
                        stages = list(csv.DictReader(r['detail']))
                        if args.mode in ('minimize','minplay'):
                            minimized = [x for x in stages if x['phase']=='minimized']
                            failed |= not minimized or any(int(x['glass']) for x in minimized)
                        failed |= any(int(x['transfer']) for x in stages if x['phase']=='firstHardware')
                        failed |= any(int(x['transfer'])>4*MiB or int(x['pendingArt'])>32*MiB for x in stages)
                    failed |= bool(not end['privateWS'] or not r['frames'] or r['underruns'] or
                        (args.require_hardware and ('hardware' not in r['times'] or r['software'])) or
                        (args.mode=='search' and not r['events'].get('queries')) or
                        (args.mode in ('play','minplay') and not r['audio']) or
                        (args.detail and not r['detail']) or
                        (args.max_private_mib and end['private']>args.max_private_mib*MiB) or
                        (args.max_private_ws_mib is not None and end['privateWS']>args.max_private_ws_mib*MiB) or
                        (args.max_growth_mib and ('hardware' not in r['phases'] or
                         end['private']-r['phases']['hardware']['private']>args.max_growth_mib*MiB)))
    if failed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
