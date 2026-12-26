"""Summarize one or more startup_probe.py JSONL files without trimming slow runs."""
import argparse
import csv
import json
import math
import statistics as stats
from pathlib import Path

# Consecutive disjoint UI-thread spans. Concurrent events belong in the
# timeline, never add them to the serial total.
PATH = [
    ("CreateProcess call","create"), ("Loader and early CRT after return","crt"),
    ("CRT to C++ bracket","constructors"), ("C++ initializer bracket","constructed"),
    ("Remaining CRT","entry"), ("WinRT apartment","apartment"), ("Configuration","config"),
    ("Application construction","app"), ("Class and icons","windowClass"),
    ("HWND and placement","window"), ("Input and DWM","input"), ("Audio state","audio"),
    ("Provider object","provider"), ("Schedule DB and editor","load"),
    ("D2D factory","factory"), ("Startup device","device"), ("Window target","surface"),
    ("Acquire fonts including fallback","font"), ("Apply available state","drained"),
    ("Theme fallback","theme"), ("Show window","shown"), ("Enter renderer","render"),
    ("Prepare layout","layout"), ("Chrome and first text","chrome"), ("Rail","rail"),
    ("Compose page","page"), ("Composite pane","pane"), ("Player layout","artStart"),
    ("Sleeve and fader","artEnd"), ("Track labels","labels"), ("Transport","controls"),
    ("Remaining layout","laidOut"), ("Overlays and accessibility","submit"),
    ("EndDraw","raster"), ("First Present","present"), ("Start pumping","pump"),
    ("Dispatch first click","mouseDown"), ("Focus native editor","focus"),
    ("First accepted character","text")]
TIMES = ("create crt constructors constructed entry apartment config app windowClass window input "
         "audio provider load factory fontStart fontReady device surface font drained theme "
         "hwnd visible mediaKeys shown render layout firstText textReady firstGlyph chrome rail page pane artStart artEnd "
         "labels controls laidOut submit raster present framePixels pump firstClick mouseDown "
         "focus editor text textFrame textPixels resume hydrated navKey navigation navFrame navPixels "
         "wheelSent wheel scrollFrame scrollPixels gpuStart gpuPrepared switchBegin hardware closing").split()
INTERVALS = dict(fontWork=("fontStart","fontReady"), clickToDispatch=("firstClick","mouseDown"),
                 clickToFocus=("firstClick","focus"), firstDraw=("render","present"),
                 firstLayout=("layout","laidOut"), textLayout=("firstText","textReady"),
                 glyph=("textReady","firstGlyph"), gpuWork=("gpuStart","gpuPrepared"),
                 preparedToSwitch=("gpuPrepared","switchBegin"),
                 textToPixels=("text","textPixels"), navFeedback=("navKey","navFrame"),
                 scrollFeedback=("wheelSent","scrollFrame"), navVisible=("navKey","navPixels"),
                 scrollVisible=("wheelSent","scrollPixels"), handoff=("switchBegin","hardware"))
RESOURCES = ("initialWorkingMiB initialPrivateMiB initialCpuMs faults workingMiB privateMiB peakMiB cpuMs readKiB "
             "idleMs idleCpuMs idleCorePct idleWorkingMiB idlePrivateMiB").split()


def numbers(samples):
    data = sorted(samples)
    if not data:
        return "missing"
    return " / ".join(f"{v:.2f}" for v in (stats.median(data), *[data[math.ceil(p*len(data))-1] for p in (.95,.99,1)]))


def flatten(r):
    t = dict(r.get("times",{}))
    for k,(a,b) in INTERVALS.items():
        if a in t and b in t:
            t[k] = round(t[b]-t[a], 4)
    for key in ("workingMiB","privateMiB","cpuMs"):
        if key in r.get("initial",{}):
            t["initial"+key[0].upper()+key[1:]] = r["initial"][key]
    t.update(r.get("settled", {}))
    t.update(r.get("idle", {}))
    t["verified"] = int(bool(r.get("verified")))
    t["attempts"] = r.get("attempts",0)
    t["exit"] = r.get("exit",-1)
    t["failure"] = int(bool(r.get("failure")))
    t.update(r.get("transport",{}))
    t["focusTimeoutMs"] = r.get("focusTimeoutMs",2200)
    app = r.get("app",{})
    t["renderer"] = app.get("bootstrap", "?")
    t["monitorHz"] = app.get("monitorHz")
    for k in ("d3dModule","warpModule","textChanges"):
        t[k] = app.get(k)
    for k in ("scenario","lead","gpu","syncFonts","tracks","retryMs","feedback"):
        t[k] = r.get(k)
    for i,(phase,(when,elapsed)) in enumerate(zip(r.get("probePhases",[]),r.get("probes",[])),1):
        t[f"phase{i}"],t[f"sent{i}"],t[f"ackMs{i}"] = phase,when,elapsed
    return t


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runs",type=Path,nargs="+")
    parser.add_argument("--detail",nargs="*",default=[],help="File stems to expand and rank")
    parser.add_argument("--csv",type=Path)
    args = parser.parse_args()
    samples = []
    print("## Launch measurements\n")
    print("All times are milliseconds from immediately before CreateProcess unless labeled as intervals. "
          "Each group gives median / P95 / P99 / max using nearest ranks for percentiles. "
          "For 30 trials P99 equals the maximum. Counts show observed events over total launches. "
          "Failures and late frames remain in the data. An unobserved event has no latency.\n")
    for path in args.runs:
        raw = [json.loads(line) for line in path.read_text(encoding='utf-8').splitlines() if line.strip()]
        rows = [flatten(r) for r in raw]
        if not rows:
            raise ValueError(f"Empty run file {path}")
        samples.extend(dict(series=path.stem, sample=i, **row) for i,row in enumerate(rows,1))
        n = len(rows)
        valid = sum(r["verified"] and not r["exit"] and not r["failure"] for r in rows)
        first = sum(r["attempts"]==1 and r["verified"] and "focus" in r and
                    not r["exit"] and not r["failure"] for r in rows)
        print(f"### {path.stem}\n")
        print(f"{valid}/{n} verified the entire input string and exited cleanly. "
              f"{first}/{n} verified it with one posted click.\n")
        print("| Event | Observed | Median / P95 / P99 / max |\n|---|---:|---:|")
        detail = path.stem in args.detail
        keys = TIMES if detail else ["entry","present","framePixels","focus","text","textPixels",
                      "navigation","navFrame","navPixels","wheel","scrollFrame","scrollPixels","hardware"]
        for k in [*keys,*INTERVALS,*RESOURCES]:
            values = [r[k] for r in rows if k in r]
            if values or k in ("focus","text","textPixels","hardware"):
                print(f"| {k} | {len(values)}/{n} | {numbers(values)} |")
        print()
        phases = {}
        for r in raw:
            for phase,(_,latency) in zip(r.get("probePhases",[]), r.get("probes",[])):
                phases.setdefault(phase,[]).append(latency)
        for phase,vals in phases.items():
            print(f"Character acknowledgement during {phase} over {len(vals)} probes was {numbers(vals)} ms.\n")
        if not detail:
            continue
        rank = []
        prev = None
        for name, end in PATH:
            spans = [r[end]-r.get(prev,0) for r in rows if end in r and (prev is None or prev in r)]
            # Debug controls can have a different startup order. A clock
            # boundary observed out of order cannot be a serial cost.
            if any(v < 0 for v in spans):
                print(f"Skipping {name} in the ranking because markers changed order. "
                      "Individual timestamps remain in the table.\n")
                prev = end
                continue
            if spans:
                rank.append((stats.median(spans),name,spans))
            prev = end
        print("#### Ranked serial intervals through accepted input\n")
        print("| Work | Observed | Median / P95 / P99 / max |\n|---|---:|---:|")
        for _, name, spans in sorted(rank,reverse=True):
            print(f"| {name} | {len(spans)}/{n} | {numbers(spans)} |")
        print()
    if args.csv:
        keys = ["series","sample","renderer","scenario","lead","gpu","syncFonts","tracks","retryMs",
                "feedback","focusTimeoutMs","monitorHz","d3dModule","warpModule","textChanges","cursor","resumeTrack","verified","attempts",
                "failure","exit",*TIMES,*INTERVALS,*RESOURCES]
        keys.extend(f"{field}{i}" for i in range(1,5) for field in ("phase","sent","ackMs"))
        with args.csv.open("w",newline="",encoding="utf-8") as f:
            writer = csv.DictWriter(f,fieldnames=keys,extrasaction="ignore",lineterminator="\n")
            writer.writeheader()
            writer.writerows(samples)


if __name__ == "__main__":
    main()
