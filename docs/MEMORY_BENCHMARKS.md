# Windows memory measurements

## Findings

On this machine the strongest reproducible improvement was the local library. With 30,000 synthetic tracks the Full process ended 6.93 MiB lower in private bytes and Lite 3.85 MiB lower in the final matched pairs. A separate earlier pair also favored the compact library by 8.26 MiB and 6.55 MiB respectively. Smaller samples show considerable run-to-run variation.

The process still spends about 59–60 MiB of private working set at idle. The 25 MiB goal and 15–20 MiB stretch goal remain open. During local playback with the window minimized private WS was about 70 MiB. No production streaming footprint below 35 MiB was demonstrated. The WARP retirement drop is real, but it does not establish a lower peak or a smaller hardware renderer.

[Ownership and budgets](MEMORY_ARCHITECTURE.md) · [Process samples](memory_samples.csv) · [Device stages](memory_phases.csv) · [Interaction samples](memory_input.csv)

## Follow-up comparison with Windows 2.0.0

The controls in the original memory pass already included startup changes. For this separate check, the control is the Full executable from the published 2.0.0 benchmark. Its SHA-256 matched the local 2.0.0 package (`BD6D7B81B0BD0597758018D81062D67612B80E03BB28DB4BD93EC46082475F56`). The candidate is the final Full build after the resize adjustment. See the `compare20-` batches in [the process samples](memory_samples.csv).

The 33.8 MiB figure in the README came from two 12-second Home samples at 1280 × 800, after a seven-second wait. The captured GPU medians were 32.7–32.8 MiB dedicated and 5.4–6.2 MiB shared. This follow-up used the queue on a 144 Hz Intel display instead of the 200 Hz setup recorded in those logs. Both executables reported zero dedicated GPU use and about 43 MiB shared GPU at idle. This is evidence of a different graphics memory profile. No controlled GPU switch was performed, so the difference cannot be assigned exclusively to GPU selection.

| Workload | 2.0.0 private WS | New private WS | 2.0.0 private commit | New private commit | 2.0.0 / new shared GPU |
| --- | ---: | ---: | ---: | ---: | ---: |
| 96 local entries, 6 s, median of 2 runs each | 61.25 | 60.54 | 86.19 | 84.92 | 42.67 / 42.56 |
| 500 entries with JPEGs, 20 s including 6 s of rest, 1 run each | 141.43 | 126.17 | 169.88 | 153.66 | 84.48 / 79.03 |

All figures are MiB at the endpoint. The two workloads have different libraries and cannot be subtracted to measure scrolling cost. In the same 500-entry run the new process already used 94.74 MiB private WS at 1 s, before the first wheel event at about 1.65 s. It reached 127.16 MiB just before scrolling stopped. Draw P95 was 4.46 ms for 2.0.0 and 4.75 ms for the candidate. Frame interval P95 was 7.20 and 7.22 ms. The older report lacks QPC timestamps, so the probe leaves its internal phase measurements blank.

### Separating the artwork workload

The `covers20-` batches repeat the 500-entry workload with device and heap diagnostics on the current Full build only. The control for this check omits the sidecar JPEGs. It exercises fallback drawing and missing-file lookups. Each condition ran once.

| At 20 s | Private WS | Private commit | Default heap busy | Shared GPU | Live cover payload |
| --- | ---: | ---: | ---: | ---: | ---: |
| Without JPEGs | 88.37 | 118.67 | 42.54 | 58.21 | 0 |
| With JPEGs | 136.45 | 164.50 | 44.58 | 79.34 | 4.90 |

With covers, the idle pass reduced layouts from 540 to 240 and covered pixels from 6.87 to 4.90 MiB. The CPU transfer buffer was already empty after hardware adoption. Private WS stayed high even as measured live allocations fell. The whole artwork path, including decoding, drawing, upload and graphics allocations, accounts for a significant workload difference. The 48 MiB endpoint gap is not the size of a CPU bitmap cache. These counters overlap and cannot attribute every remaining byte. This test did not use a live feed, streaming video or the user's profile.

Reproduce the first two rows with `$old` pointing at a 2.0.0 Full package and `$exe` at the current Full build.

```powershell
py tests/memory_probe.py $exe --control $old --count 2 --seconds 6 --gpu --out compare20-idle.jsonl
py tests/memory_probe.py $exe --control $old --mode scroll --tracks 500 --seconds 20 --settle 6 --count 1 --gpu --out compare20-scroll.jsonl
py tests/memory_probe.py $exe --mode scroll --tracks 500 --seconds 20 --settle 6 --count 1 --gpu --heap --no-sidecars --out covers20-none.jsonl
py tests/memory_probe.py $exe --mode scroll --tracks 500 --seconds 20 --settle 6 --count 1 --gpu --heap --out covers20-jpg.jsonl
```

## Scope and controls

* Windows 11 build 26300, Core i5-12500H, 15.71 GiB usable RAM, 1920 × 1080 desktop on Intel Iris Xe driver 31.0.101.5333. A second NVIDIA adapter was present. These results characterize this Intel display path. Release x64, MSVC 19.44, version 2.1.0. Full enables lyric effects and Lite disables them.
* The controls were preserved Release executables from the local working tree **before** the memory edits. They already included startup changes. The checkout was based on `5ebb9450cdf0eb9b06b39d50a94e7e10d2023b13` with other local edits. A clean build of that commit alone will differ. SHA-256 of the preserved Full control is `EF96867931E63A8FF12E6772D076DE1012ADE705F593E02921B641EE93BB026D`. Lite is `EE51EC3B6ECBD0B92CB3932FD5AF4C9C3D9307B0ABF434314EB3CE38733FB101`.
* The harness uses an isolated temporary SQLite profile for each memory trial. It prepares tracks before launch, disables network access through the app's offline feature, mutes test playback, and targets only the window belonging to its child PID. The main fixture is a queue of 96 local records. Local cover workloads generate up to 512 sidecar JPEGs. The playback fixture uses three silent 8 s WAV files. The lyrics fixture adds timestamped Vietnamese LRC sidecars.
* These are fresh processes with a warm OS cache. Nothing flushed the Windows file cache or forced paging. The historical idle figure was not used. Fresh profiles do not establish cold disk performance. No system volume, IME, security or working-set setting was changed.
* External sampling starts just before process creation. It requests samples about every 4 ms for 1.3 s and every 45 ms thereafter. Python scheduling and GPU queries add jitter. OS peak private commit and sampled overlap peaks are distinct. A sample nearest a QPC milestone can fall on either side of it. In-process device markers provide the separate teardown observations below. Memory capture, heap diagnostics and the latency trials ran separately.
* `final-` identifies the paired cache, record and decoder pass. `other-` covers additional workloads and separate instrumented runs. `pair-` is an earlier iteration. The final hint limit affects thousands of distinct keys, beyond these small paired cover fixtures. The 30-trial input series and longer checks use the build with the hint limit. Each pair starts candidate first and reverses order on every second repetition. With only one pair there is no order balancing. Coarse results are evidence for the tested workload, not a confidence bound.

## Paired memory results

Numbers are MiB, **control → candidate**. Each cell reports the median of the indicated runs per executable. Private is process private commit. WS is private resident memory. Peak is the OS private commit high-water mark by the last sample. Shared GPU is the final PDH reading. The Intel process counters reported zero dedicated usage. Driver shared usage can overlap CPU memory, so never add the columns.

| Build | Workload | n | Private | WS | Peak | Shared GPU |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Full | Idle at 5 s | 3 | 84.64 → 83.18 | 60.60 → 59.30 | 84.77 → 86.27 | 42.56 → 42.56 |
| Lite | Idle at 5 s | 3 | 84.11 → 83.52 | 60.10 → 59.67 | 85.77 → 85.80 | 42.56 → 43.44 |
| Full | 30k tracks at 5 s | 1 | 113.12 → 106.19 | 85.57 → 81.94 | 113.14 → 106.88 | 43.47 → 43.44 |
| Lite | 30k tracks at 5 s | 1 | 112.44 → 108.59 | 86.23 → 81.39 | 112.46 → 108.60 | 43.47 → 42.56 |
| Full | 500 tracks, scroll and settle | 1 | 170.08 → 162.56 | 141.12 → 134.97 | 172.54 → 164.92 | 89.77 → 84.04 |
| Lite | 500 tracks, scroll and settle | 1 | 161.33 → 158.85 | 133.80 → 131.21 | 166.15 → 161.60 | 85.77 → 83.00 |
| Full | After minimize and restore, covers | 1 | 106.27 → 95.83 | 81.61 → 70.94 | 118.31 → 117.86 | 58.95 → 54.15 |
| Lite | After minimize and restore, covers | 1 | 107.89 → 97.76 | 83.06 → 72.23 | 117.84 → 121.25 | 58.95 → 54.33 |
| Full | Playing WAV at 4 s | 1 | 94.60 → 94.24 | 69.62 → 69.03 | 94.61 → 94.25 | 48.98 → 48.35 |
| Lite | Playing WAV at 4 s | 1 | 97.43 → 92.26 | 70.15 → 67.36 | 97.44 → 92.27 | 49.52 → 47.53 |
| Full | WAV and lyrics page at 6 s | 1 | 92.90 → 91.60 | 68.73 → 67.11 | 97.09 → 91.62 | 45.79 → 45.72 |
| Lite | WAV and lyrics page at 6 s | 1 | 93.58 → 92.22 | 68.82 → 67.64 | 97.32 → 93.93 | 45.76 → 45.72 |

The scroll fixture posts wheel input beginning at 1.65 s and rests for the last 5 s of a 19 s run. Two early 19 s probes with a shorter 1.3 s rest had a worse Lite endpoint (158.59 → 164.41 MiB) and a better Full endpoint (164.54 → 160.53 MiB). The earlier experiment preceded the 96 px cell tier and crowded-cache cleanup. Rest duration differed, so it cannot isolate either change. The nominal 28 KiB saving per eligible square thumbnail can be checked independently.

### While minimized

The harness minimizes at about 1.65 s and restores after six seconds. The private sample is the closest to 100 ms before restore. GPU uses the last preceding PDH reading. These samples describe the hidden interval, separate from the restored endpoint.

| Build | Workload | Private | WS | Shared GPU |
| --- | --- | ---: | ---: | ---: |
| Full | Queue with covers | 106.27 → 77.80 | 81.61 → 53.45 | 65.15 → 36.65 |
| Lite | Queue with covers | 107.89 → 80.42 | 83.06 → 55.20 | 65.41 → 37.28 |
| Full | Playing WAV | 94.41 → 96.48 | 69.34 → 69.79 | 48.22 → 34.31 |
| Lite | Playing WAV | 94.70 → 95.52 | 69.67 → 70.53 | 47.61 → 34.34 |

The playback case freed GPU resources while private commit and private WS increased slightly. The restored endpoints were 111.93 → 98.55 MiB private on Full and 107.42 → 97.73 MiB on Lite. The savings vary with driver reclamation timing. A single minimize comparison cannot guarantee a release amount.

## Allocation breakdown and renderer handoff

One separate opt-in diagnostic launch per build. Cells show private commit / private WS in MiB at the exact diagnostic call. DXGI reports the current process's local segment usage. The hardware adapter has 128 MiB of dedicated capacity. This is not its measured usage. Nonlocal usage was zero. On this UMA system the PDH dedicated/shared categories differ from DXGI's local/nonlocal segments.

| Stage | Full | Lite | DXGI local Full / Lite |
| --- | ---: | ---: | ---: |
| Entry to wWinMain | 2.29 / 1.51 | 2.23 / 1.52 | unavailable |
| WARP device and window target | 5.64 / 4.04 | 5.65 / 4.12 | 0 / 0 |
| First real present | 24.87 / 17.50 | 22.27 / 17.48 | 0 / 0 |
| Hardware prepared while WARP exists | 83.77 / 55.58 | 81.33 / 53.93 | 9.50 / 9.50 |
| WARP retired before replacement chain | 59.57 / 35.75 | 58.81 / 35.46 | 9.50 / 9.50 |
| First hardware frame | 82.36 / 57.28 | 81.82 / 57.36 | 34.64 / 34.64 |
| Before close at 5 s | 84.79 / 59.57 | 84.52 / 60.14 | 40.79 / 41.67 |

Retirement coincided with 24.20 MiB lower private commit on Full and 22.52 MiB on Lite. The first hardware draw allocated much of that difference again. Those drops compare two phases of the same build. Paired median sampled peaks between GPU start and first hardware frame were 84.50 → 86.02 MiB Full and 83.41 → 84.11 MiB Lite. **The overlap peak did not improve on the 96-track idle case.** With 30k records it was 110.39 → 106.67 and 109.06 → 106.24 respectively. This includes concurrent library work.

| End-of-run allocation view | Full | Lite | Interpretation |
| --- | ---: | ---: | --- |
| Default heap busy | 37.22 MiB, 24,588 blocks | 37.21 MiB, 24,572 blocks | HeapWalk, excludes other heaps and virtual allocations |
| Total working set | 98.56 MiB | 99.06 MiB | Includes shared resident pages |
| Shared commit | 16.22 MiB | 16.22 MiB | Process status API |
| Committed VA | 345.27 MiB | 316.89 MiB | Includes image and mapped regions |
| Image / mapped / private VA | 231.56 / 39.46 / 74.24 | 203.39 / 39.46 / 74.04 | VirtualQueryEx, MiB |
| Reserve-only VA | 4,303.57 MiB | 4,304.80 MiB | Reserved address ranges with no commitment |
| Guarded regions | 28 with 0.89 MiB committed | 29 with 0.94 MiB committed | Proxy for stacks, 28 and 29 MiB reservations including commit |
| BGRA surfaces | 8.71 MiB swap, 3.00 page, 1.50 glass | Same | Logical texture payload, excludes driver bookkeeping |
| Cover payload / transfer / video | 0 / 0 / 0 | 0 / 0 / 0 | Queue without artwork in this specific run |
| PDH GPU commit | 43.46 MiB | 44.34 MiB | Last external reading |
| Track payload | 34,560 B | 34,560 B | 96 × 360 B, excluding allocated strings |

A forced-WARP diagnostic comparison ended at 48.32 MiB private / 38.07 MiB private WS Full and 48.81 / 38.20 Lite. This explains why the driver path warrants more work. Forcing software would give up normal hardware acceleration. It was rejected as a production memory optimization. The logical page and heap quantities above overlap other views of process memory. The unassigned driver, library and runtime residual cannot be subdivided reliably without allocation stacks.

## Interaction cross-check

Thirty launches for each build and role, 120 processes in total. Each launch used a single click, verified the focused native child, posted real character messages including Vietnamese text, read back the complete text and exercised the queue and scroll. All 120 passed the one-click and text checks. These trials used the separate startup probe without memory diagnostics. This checks Unicode editing. It does not automate a specific Vietnamese IME's composition session.

Each cell gives **median / P95 / P99 / maximum** in ms. Nearest rank gives P99 equal to maximum for 30 trials. Times start just before CreateProcess, except the last three rows which are intervals. Pixel samples are screen captures. Navigation and wheel intervals here end at internal presentation. No separate screen-change dwell was used for those two actions in this series.

| Metric | Full control | Full candidate | Lite control | Lite candidate |
| --- | ---: | ---: | ---: | ---: |
| First frame pixels | 126.53 / 137.33 / 145.59 / 145.59 | 126.18 / 146.58 / 147.66 / 147.66 | 126.61 / 144.75 / 157.70 / 157.70 | 126.14 / 136.31 / 136.64 / 136.64 |
| Search focus observed | 130.93 / 146.99 / 153.96 / 153.96 | 127.87 / 158.43 / 160.33 / 160.33 | 129.92 / 145.93 / 169.72 / 169.72 | 129.89 / 142.17 / 148.52 / 148.52 |
| Text accepted | 136.11 / 175.67 / 179.51 / 179.51 | 132.02 / 192.57 / 193.11 / 193.11 | 138.03 / 173.06 / 178.72 / 178.72 | 136.16 / 165.64 / 190.34 / 190.34 |
| Text visible | 188.70 / 233.01 / 244.54 / 244.54 | 186.75 / 223.41 / 228.94 / 228.94 | 189.26 / 209.26 / 212.70 / 212.70 | 186.22 / 205.79 / 232.96 / 232.96 |
| First hardware present | 386.91 / 1286.23 / 1300.55 / 1300.55 | 381.08 / 1292.53 / 1303.91 / 1303.91 | 1266.57 / 1298.47 / 1313.54 / 1313.54 | 388.03 / 1289.48 / 1293.05 / 1293.05 |
| Navigation feedback | 21.42 / 30.09 / 38.58 / 38.58 | 23.84 / 29.09 / 30.58 / 30.58 | 24.15 / 28.02 / 33.75 / 33.75 | 21.90 / 32.15 / 33.69 / 33.69 |
| Scroll feedback | 10.29 / 34.42 / 36.06 / 36.06 | 10.55 / 31.65 / 31.73 / 31.73 | 24.44 / 34.69 / 35.78 / 35.78 | 10.64 / 33.09 / 34.44 / 34.44 |
| Switch to first hardware frame | 21.95 / 28.41 / 32.22 / 32.22 | 23.48 / 26.72 / 28.77 / 28.77 | 23.99 / 30.95 / 32.43 / 32.43 | 23.74 / 30.29 / 35.47 / 35.47 |

The input sweep deliberately postpones promotion during active interaction. The first hardware times cluster on either side of the quiet period. Do not infer a threefold graphics speedup from the Lite median. Of 120 extra character posts per candidate build, nine in Full and eleven in Lite landed during replacement. Their median / maximum readback delays were 13.05 / 20.57 ms and 15.15 / 33.15 ms. Forty-four more per candidate arrived during preparation.

Median acceptance and pixel times improved slightly. **A no-regression claim would be premature.** Full P95 focus and acceptance were slower. The two worst Full acceptance trials also had first presents at 135.47 and 140.90 ms against a 116.89 ms median. Lite navigation P95 and the slowest visible-text sample increased. In the 500-track scroll pairing Lite frame interval P95 was 7.16 → 7.14 ms. These observations do not prove equivalent animation smoothness across all features.

## Additional workloads and follow-up changes

| Candidate workload | Full private / WS / peak / shared GPU, MiB | Lite private / WS / peak / shared GPU, MiB |
| --- | ---: | ---: |
| Replacing the native search query 15 times in 9 s | 93.90 / 67.09 / 93.91 / 47.25 | 95.89 / 68.73 / 95.91 / 48.66 |
| Page exercise for 15 s including Remix, lyrics and Settings | 207.97 / 180.30 / 207.97 / 102.99 | 206.03 / 178.34 / 206.84 / 102.42 |
| 3,840 × 2,160 render target at 192 DPI | 110.73 / 84.33 / 149.58 / 61.60 | 111.18 / 82.63 / 147.52 / 61.30 |

The 4K run used the hidden test window with a 1,920 × 1,080 DIP request. It measures allocation at that pixel count, not presentation on a physical 4K monitor. Earlier standalone controls ended at 128.32 and 121.39 MiB private. The early controls did not sample PDH and their CSV batches are prefixed `baseline-`. Their single executable was labeled candidate by the harness. They are contextual observations only.

### Cache growth and navigation

* Lite scrolled 500 entries for a 55 s run, with 9 s of rest at the end. The last two active 10 s median private-byte windows differed by +0.74 MiB. Peak private was 165.86 MiB and the endpoint was 152.85 MiB private / 126.49 MiB WS, with 89.83 MiB of shared GPU usage. At close, the application held 4.90 MiB of covers, 240 text layouts and 128 paths. The transfer batch and pending decode charges were empty. Draw P95 was 4.79 ms and frame interval P95 was 7.11 ms over a run with 6,591 presents.
* Full navigated repeatedly for 55 s. The same median change was −0.18 MiB. Private commit reached 215.37 MiB and ended at 211.55 MiB with 185.41 MiB private WS and 93.63 MiB shared GPU. At close, the measured glass region was 4.38 MiB, page surfaces 8.71 MiB and covers 3.58 MiB. The transfer and pending charges were empty. There were 5,897 presents. Draw P95 was 6.10 ms and input-to-present P95 was 19.01 ms. Frequent navigation can refill graphics and layout caches between cleanup passes.
* Both runs passed the short 16 MiB trend guard. A flat final interval over 55 s still permits slow leaks and does not meet an hours-long stability criterion. The active navigation level is high. Further work needs driver allocation stacks and explicit accounting for each history preview and transition surface.

### Resize experiment

The earlier immediate-shrink policy dropped the capture texture on every substantial downsize. Short back-and-forth resize tests raised private memory. Two matched Full comparisons against the original executable reproduced an unfavorable median of 157.96 → 164.27 MiB (`resize-rematch`).

For `resize-trial` the control is the immediate-shrink memory build. The candidate retains the region through a resize burst and checks for excess capacity at the next idle pass. The sampled texture size then stayed at 5.25 MiB across the burst, where the immediate variant cycled through 4.50, 3.75, 2.50 and 5.25 MiB. Across both execution orders, median private commit fell from 176.13 to 166.64 MiB, private WS from 142.45 to 136.18 MiB, and peak private from 176.31 to 166.84 MiB. Draw P95 fell from 5.39 to 4.99 ms. Frame interval P95 was about 13.9 ms on both. The tradeoff is retaining a temporarily larger region. The deferred policy was adopted in both builds.

The post-adoption comparison with the original controls (`retained-*-resize`) was mixed. At 7 s Full ended at 153.04 → 162.06 MiB private, 122.21 → 132.11 MiB private WS and 78.91 → 71.92 MiB shared GPU. Lite ended at 158.63 → 158.44 MiB private, 128.70 → 129.49 MiB private WS and 78.41 → 78.36 MiB shared GPU. The isolated change improved on immediate shrink but **Full still has a resize regression against the original executable** in that last pair.

An instrumented minimize repeat (`retained-*-verify`) saw page and glass bytes reach zero before restore on both editions. Full still retained 109.10 MiB private and 84.50 MiB private WS while minimized, whereas Lite retained 78.65 MiB private and 53.85 MiB private WS. Shared GPU usage was 37.33 and 36.60 MiB respectively. Resource release is reproducible in the application counters. A specific process-memory reduction is not.

The 30-pair input series above was collected immediately before the resize-only follow-up. After adoption both Release builds passed four targeted CTests each, the minimize resource check and three more launch pairs each. The latter are smoke checks and are separate from the 120-row latency CSV. The final executable hashes are `4079D1580B5E1DC7C3D2F4DEA5CE97798BAD133F87C59D61312D01C9D6DE64C9` for Full and `872A667F77F1DD40E1384235247C20049D0D9E57A3AE6F35DA85300FCD0198DE` for Lite.

## Reproducing the measurements

Run from the repository root on an unlocked Windows desktop with x64 Python 3.11 or newer and Pillow. Use matching Release builds with the same SDK, runtime DLLs and assets. Save each pre-change executable together with its assets and DLLs in a separate directory. The following examples match the local directory names. Choose new output filenames for each run. The probes use exclusive creation to preserve evidence.

```powershell
$build = 'full'  # Repeat with lite
$exe = "out/startup-$build/bin/YadaMusic.exe"
$old = "out/membench/base-$build/YadaMusic.exe"
py tests/memory_probe.py $exe --control $old --gpu --require-hardware --count 3 --seconds 5 --out "idle-$build.jsonl"
py tests/memory_probe.py $exe --control $old --gpu --count 1 --seconds 5 --tracks 30000 --out "large-$build.jsonl"
py tests/memory_probe.py $exe --control $old --gpu --count 1 --mode scroll --tracks 500 --seconds 19 --settle 5 --out "scroll-$build.jsonl"
py tests/memory_probe.py $exe --control $old --gpu --count 1 --mode minimize --seconds 10 --hold 6 --out "min-$build.jsonl"
py tests/memory_probe.py $exe --control $old --gpu --count 1 --mode minplay --seconds 10 --hold 6 --out "minplay-$build.jsonl"
py tests/memory_probe.py $exe --control $old --gpu --count 1 --mode play --seconds 4 --out "play-$build.jsonl"
py tests/memory_probe.py $exe --control $old --gpu --count 1 --mode play --page lyrics --seconds 6 --out "lyrics-$build.jsonl"
py tests/memory_probe.py $exe --gpu --heap --count 1 --seconds 5 --out "device-$build.jsonl"
py tests/memory_probe.py $exe --detail --gpu --mode scroll --tracks 500 --count 1 --seconds 55 --settle 9 --max-tail-growth-mib 16 --out "soak-$build.jsonl"
py tests/memory_summary.py "idle-*.jsonl" "large-*.jsonl" "scroll-*.jsonl" "min*.jsonl" "play-*.jsonl" "lyrics-*.jsonl" "device-*.jsonl" "soak-*.jsonl" --csv readings.csv --phases stages.csv
py tests/startup_probe.py $exe --control $old --count 30 --duration 1450 --handoff --out "input-$build.jsonl"
py tests/startup_summary.py "input-$build-control.jsonl" "input-$build.jsonl" --csv "input-$build.csv"
```

The other memory modes are `--mode search --seconds 9`, `--mode navigate --seconds 15`, `--mode resize --seconds 7`, `--mode 4k --seconds 5` and `--warp --seconds 4`. Use `--gpu` to sample Windows GPU Process Memory through PDH. Missing readings are left blank. Use `--detail` for device phase counters and `--heap` only for separate diagnostics. The harness supports machine-specific `--max-private-mib`, `--max-growth-mib` from first hardware frame, and `--max-tail-growth-mib` for the change between consecutive 10 s medians. A 16 MiB trend limit is a smoke-test threshold for this fixture. It is not a universal application allowance. A missing hardware milestone fails `--require-hardware`.

`memory_samples.csv` stores memory fields in MiB. `memory_phases.csv` stores original byte counts, counts of objects, and raw QPC ticks. A negative DXGI value denotes unavailable. Zero heap blocks at non-walk stages means no heap reading. `memory_input.csv` contains the individual startup, focus, key, pixel and probe timings. The external process only inspects its own child. It uses targeted window messages without global input injection.

## Regression tests and coverage limits

* CMake registers `memory_residency` for lifetime transitions, foreground admission, duplicate keys, cancel/finish accounting, protected LRU eviction and 100,000 hint insertions. `startup_graphics` verifies real pixels after upload, resize, hardware adoption, repeated resource release, recovery and permanent software fallback. Build with `YADA_INTERACTIVE_TESTS=ON` to include `memory_restore` and `startup_locked_input` if Python and Pillow are available.
* The Lite selection passed 13/13 including Rust policy, audio, library, codec, streaming, music, graphics and 30k responsiveness. The Full selection passed 9/9. After the final hint changes both builds passed another seven targeted tests each. These sets overlap. An earlier Full focus test lost focus. Its isolated rerun and subsequent suites passed. A minimized diagnostic launch and an incorrectly doubled render size from harness development were excluded from the matched comparisons.
* The local HTTP streaming fixture exercised seeks, interrupted transfers, concurrent readers, track replacement, refusal, cancellation and transitions. The range tests reported 327,680 bytes of peak buffered payload in the interruption, whole-response and transient scenarios. The instrumented seek and transition checks reported zero underruns. The Rust test covers a 16 GiB lease, detached cursor and claim reuse. The playback matrix also reported zero underruns. These checks do not measure the production UI on a continuous live music stream.
* A separate build of the graphics test with `YADA_GPU_DIAGNOSTICS=1` ran D3D11 debug-layer live-object reporting. Both retirement calls returned success. Each listed only the live device itself with three references during reporting. No texture, view, swap chain or context was listed as externally retained. This is a snapshot with debug interfaces held. It cannot prove absence of all COM leaks or test physical adapter removal.
* The [WPR heap recording](https://learn.microsoft.com/en-us/windows-hardware/test/wpt/recording-for-heap-analysis) attempt failed with `0xc5585011` when enabling the system profiling policy. Windows settings were left unchanged. WPA, VMMap, UMDH and the full Visual Studio memory profiler were unavailable in this environment. No ETW heap attribution is claimed. A default-heap walk cannot attribute an allocation to a stack. [DXGI process segment readings](https://learn.microsoft.com/en-us/windows/win32/api/dxgi1_4/nf-dxgi1_4-idxgiadapter3-queryvideomemoryinfo), PDH, process counters and guarded VA ranges answer different questions.
* Remaining validation includes an independent VMMap and WPA breakdown, real long-duration network playback, catalog video, physical device removal, low-memory notifications under controlled pressure, sign-in, rooms, microphone and deck lifecycle stress, and multi-hour leak testing. These runs did not change Windows security or network settings. They do not prove every tail-latency target, compare triple buffering, or isolate the effect of every change independently.
