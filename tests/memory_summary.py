"""Export independent launches from memory_probe JSONL. Python 3.11+, no Windows dependencies."""
import argparse
import csv
import json
from pathlib import Path
from statistics import median

MIB = 1024**2


def mib(n):
    return round(n/MIB, 3) if n is not None else ''


def summarize(label, r):
    phases, maps = r['phases'], r['maps']['end']
    end = phases['end']
    events = r['events']
    gpu = [g for g in r.get('gpu', []) if 'Shared Usage' in g]
    before_restore = [g for g in gpu if events.get('minimize', 0) < g['ms'] < events.get('restore', 0)]
    last = gpu[-1] if gpu else {}
    stages = list(csv.DictReader(r.get('detail', [])))
    closing = next((d for d in stages if d['phase']=='beforeClose'), {})
    out = dict(batch=label, role=r['role'], run=r['iteration'], mode=r['mode'], page=r['page'],
               seconds=r['seconds'], tracks=r['tracks'], software=int(r['software']),
               frames=r['frames'], audioFrames=r['audio'], underruns=r['underruns'])
    out.update({k:mib(end.get(k)) for k in ('private','privateWS','peakPrivate','totalWS','peakWS','sharedCommit')})
    out.update({k+'Private':mib(phases.get(k,{}).get('private'))
                for k in ('device','present','gpuStart','gpuPrepared','overlapPeak','hardware','minimized')})
    out['minimizedWS'] = mib(phases.get('minimized',{}).get('privateWS'))
    out['minimizedSharedGpu'] = mib(before_restore[-1]['Shared Usage']) if before_restore else ''
    out['dedicatedGpu'] = mib(last.get('Dedicated Usage'))
    out['sharedGpu'] = mib(last.get('Shared Usage'))
    out['commitGpu'] = mib(last.get('Total Committed'))
    out['peakSharedGpu'] = mib(max((g['Shared Usage'] for g in gpu),default=None))
    out.update({k:mib(maps[k]) for k in ('committedVA','reservedOnly','image','mapped','privateVA',
                                         'guardedReserved','guardedCommitted')})
    out['guardedRegions'] = maps['guards']
    out.update({k:mib(int(closing[k])) if closing and int(closing[k])>=0 else ''
                for k in ('localGPU','transfer','art','pages','glass','trackBytes')})
    out['heapBusy'] = mib(int(closing['heapBusy'])) if closing and int(closing['heapBlocks']) else ''
    out['queries'] = events.get('queries','')
    out['settle'] = r.get('settle','') if r['mode']=='scroll' else ''
    stop = (r['seconds']-(out['settle'] or 0))*1000
    def tail(t):
        return median(x['private'] for x in r['samples'] if t-10000<=x['ms']<t)
    out['tailGrowth'] = mib(tail(stop)-tail(stop-10000)) if stop>=25000 else ''
    out.update({k:r.get('perf',{}).get(k,'') for k in
                ('graphicsHandoffMs','intervalP95','drawP95','inputToPresentP95','responseSamples','textChanges')})
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('files',type=Path,nargs='+',help='JSONL files, glob patterns supported')
    ap.add_argument('--csv',type=Path,help='New output path, memory columns are MiB')
    ap.add_argument('--phases',type=Path,help='Optional device-stage CSV in original bytes and QPC ticks')
    args = ap.parse_args()
    rows, stages = [], []
    for pattern in args.files:
        paths = sorted(pattern.parent.glob(pattern.name))
        if not paths:
            ap.error(f'No matches for {pattern}')
        for path in paths:
            batch = []
            for line in path.read_text(encoding='utf-8').splitlines():
                r = json.loads(line)
                batch.append(summarize(path.stem,r))
                for sample in csv.DictReader(r.get('detail',[])):
                    stages.append(dict(batch=path.stem,role=r['role'],run=r['iteration'],**sample))
            if not batch:
                ap.error(f'No complete runs in {path}')
            rows.extend(batch)
            for role in ('control','candidate'):
                group = [r for r in batch if r['role']==role]
                if not group:
                    continue
                print(path.stem,role,len(group),end=' ')
                for k in ('private','privateWS','peakPrivate','overlapPeakPrivate','sharedGpu','minimizedWS'):
                    vals = [r[k] for r in group if r[k]!='']
                    if vals:
                        print(f'{k}={median(vals):.2f}',end=' ')
                print()
    for dest,table in ((args.csv,rows),(args.phases,stages)):
        if dest:
            if not table:
                ap.error(f'No samples for {dest}, use --detail during measurement for device stages')
            with dest.open('x',encoding='utf-8',newline='') as out:
                writer = csv.DictWriter(out,fieldnames=table[0].keys(),lineterminator='\n')
                writer.writeheader()
                writer.writerows(table)


if __name__=='__main__':
    main()
