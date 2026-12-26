# Windows interactive startup measurements

**The first search click now works during startup. The 50 ms interaction goal remains open.** Tests used real Win32 messages, a native RichEdit child and sampled desktop pixels. All times below are milliseconds from just before CreateProcessW unless described as intervals.

[Launch order and reproduction](STARTUP.md) · [Stage timings, ranked costs and tails](STARTUP_TIMINGS.md) · [Individual samples](tests/startup_samples.csv) · [External probe](tests/startup_probe.py)

## First interaction

The normal warm trial posts one down/up pair when the real window becomes visible. It types six characters, reads the resulting text back, then navigates and scrolls. Each cell gives median / P95 / P99 / maximum over 30 launches. At this sample count P99 is the slowest launch. No launch was removed.

| Event | Lite | Full |
|---|---:|---:|
| First window submission | 93.67 / 123.64 / 134.20 / 134.20 | 92.57 / 139.35 / 140.36 / 140.36 |
| First matching desktop wordmark | 105.66 / 133.99 / 147.55 / 147.55 | 104.92 / 148.18 / 149.58 / 149.58 |
| Native focus confirmed in app | 113.79 / 150.79 / 153.57 / 153.57 | 112.96 / 160.84 / 162.75 / 162.75 |
| First changed query | 117.73 / 155.25 / 156.97 / 156.97 | 115.66 / 163.72 / 165.63 / 165.63 |
| First matching typed pixels | 180.26 / 228.18 / 252.70 / 252.70 | 167.06 / 215.21 / 231.06 / 231.06 |
| First hardware frame submitted | 1151.70 / 1186.11 / 1321.55 / 1321.55 | 1147.43 / 1186.47 / 1193.25 / 1193.25 |

Both builds accepted the first click and retained all six characters in 30/30 trials. A visibility-only benchmark would have stopped at 47.68 ms for Lite and 45.71 ms for Full. The first click still waited a median 46.80 / 45.28 ms for dispatch while the UI thread finished the first frame.

## Paired comparison

The earlier instrumented WARP builds and the candidate were also launched in alternating AB/BA order. A fresh synthetic profile is shared by trials of each binary. Both builds receive the same click at window visibility. On a missed click the probe waits until 2.2 s from process launch, records a failure and closes only that child. A miss has no measured focus latency.

| Build | First click and verified input | Entry | Submission | Wordmark | Focus | First edit | Typed pixels |
|---|---:|---:|---:|---:|---:|---:|---:|
| Lite control | 0/30 | 31.01 | 173.41 | 319.14 | Missed | Missed | Missed |
| Lite candidate | 30/30 | 25.35 | 152.13 | 196.05 | 176.40 | 179.68 | 228.99 |
| Full control | 0/30 | 31.01 | 174.55 | 318.46 | Missed | Missed | Missed |
| Full candidate | 30/30 | 25.81 | 150.03 | 194.57 | 175.58 | 178.57 | 227.65 |

The workload varied considerably between sessions. Compare binaries within the paired runs. Absolute times from the standalone warm runs describe a different session. The paired Lite maximum includes a 473.77 ms interval between creating the D2D factory and obtaining the WARP device. The timer cannot distinguish waiting for the scheduler from execution inside the driver. Both runs used the same 144 Hz display mode. Other UI work landed in the working tree between the two builds, so a paired difference describes the complete builds.

## Critical path

The [ranked timeline](STARTUP_TIMINGS.md) lists individual UI intervals for `l-ship` and `f-ship`. These were the largest median costs on the path to the first character. The layout rows are part of the first draw. The parent and child run concurrently around CreateProcess return. Loader time after return is the remaining elapsed interval, including early CRT work.

| Serial interval | Lite | Full |
|---|---:|---:|
| Dispatch first mouse-down through native focus | 19.50 | 18.99 |
| WARP device acquisition | 17.52 | 17.47 |
| CreateProcess return to early C initializer | 12.99 | 12.41 |
| Show window including DWM and activation | 10.84 | 10.74 |
| Player sleeve and fader | 9.83 | 9.43 |
| EndDraw | 8.33 | 8.08 |
| Chrome including first text | 7.64 | 7.61 |

First draw took 37.32 / 36.95 ms including 27.29 / 26.95 ms of layout and drawing commands. DirectWrite collection work ran concurrently for 7.46 / 7.73 ms. The median cost of adopting the result rounded to 0.00 ms. The full library became available at 124.82 / 124.05 ms. Neither the library nor the GPU is required for the first edit.

The 200 Hz loader experiment used 30 Lite trials per configuration. With delayed imports the median entry time went from 31.16 to 24.76 ms and first submission from 155.71 to 149.28 ms. This was a sequential relink experiment. The old launcher allowed a retry every 64 ms. No trial in either group succeeded with just one posted click. The initial Full series used the same retry protocol. These series are kept separate from the 144 Hz launch comparisons.

The PE delay table includes 15 DLLs, including D3D11, FFmpeg, Media Foundation, WinHTTP, Winsock and WTS. D2D, DirectWrite, ICU and winsqlite3 are still normal imports. An isolated debugger run observed D3D11 and WARP after the initial loader breakpoint and FFmpeg after first submission. Its timestamps include debugger pauses. The compiler initializer bracket does not separate TLS, C runtime internals, import fixups or individual Rust functions.

## Renderer decision

The opt-in Lite experiments used the same layout and Canvas, six launches per mode. These are exploratory medians. Private commit is sampled 150 ms after the editor receives focus, so different amounts of background work may have completed.

| Path | Submit | Focus | First edit | Typed pixels | Private MiB |
|---|---:|---:|---:|---:|---:|
| WARP | 110.93 | 134.17 | 137.08 | 193.27 | 77.12 |
| Direct2D software HWND | 102.66 | 127.35 | 129.67 | 202.01 | 87.89 |
| Persistent DIB | 88.43 | 113.82 | 116.13 | 240.46 | 32.97 |
| Direct hardware | 137.07 | 161.88 | 164.77 | 217.30 | 82.38 |

**Keep WARP in production.** The DIB reached focus first, loaded neither D3D11 nor WARP at the startup checkpoint and used less initial memory. Its visible typing lagged WARP by 47.19 ms and clipping, color glyphs and opacity still differ. The D2D software target loaded both graphics modules on this computer. Direct hardware delayed the first edit. The experimental paths are excluded by default. SQLite remains authoritative. A second startup snapshot was deferred because the lock tests demonstrate independence from the database and invalidation across WAL commits would need additional work. No PGO, LTCG or code-order change was justified by a controlled comparison.

Timing the hardware worker in a separate five-trial screen gave the following Lite medians.

| Start worker | Focus | Typed pixels |
|---|---:|---:|
| Before CPU context | 170.22 | 243.88 |
| Before first draw | 136.99 | 213.14 |
| Just after first submission | 138.98 | 198.37 |
| After 35 ms scheduling grace | 133.20 | 176.86 |

The grace period is preemptible by messages. It avoids racing early driver work against the first response. A separate synchronous-font control reached the end of ShowWindow at 51.63 ms versus 48.63 ms with overlapping fonts and immediate post-frame hardware scheduling. Small samples are directional. There is no evidence that 35 ms is optimal on every machine.

## Handoff and input checks

* In the main warm sample, measured switch intervals on the UI thread were 26.71 / 36.20 / 49.23 / 49.23 ms for Lite and 25.45 / 28.69 / 29.84 / 29.84 ms for Full. The worker's preparation interval includes its wait for an input gap. Scrolling extends the wait before promotion.
* A separate Lite sweep sent four extra characters per launch, including Vietnamese Unicode, and checked the full string after each. All 120 checks succeeded. The table groups them by the actual application timestamps. Acknowledgement includes message delivery and WM_GETTEXT verification. It excludes the next redraw.
* The queue-first sample posted Q and a wheel event back to back at visibility. Across three Lite launches the first navigation frame arrived at 96.00 ms and the first frame with actual scrolling at 120.49 ms. A separate pixel check matched the final queue heading after a median 437.83 ms, including the animated transition. Row movement was visible 23.71 ms after the wheel event. The heading test measures a match to the final text position and can miss earlier feedback.
* All six locked-database trials kept the saved queue and ended at slot 1, track 2 after Next, Next, Previous and Pause. First edits preceded hydration by hundreds of milliseconds. Navigation worked before the data arrived. Scroll movement waited for the list bounds. Median scroll submission from the wheel event was 333.11 ms on Lite and 323.71 ms on Full.

| Phase at key post | Characters | Median / P95 / P99 / max acknowledgement |
|---|---:|---:|
| Worker preparing or waiting | 40 | 1.71 / 4.63 / 6.23 / 6.23 |
| Switching renderer | 11 | 14.19 / 25.26 / 25.26 / 25.26 |
| Hardware active | 69 | 1.65 / 3.69 / 4.54 / 4.54 |

The HWND, editor, focus, capture checks and UI timeline survive promotion. The graphics regression test exercises resize, recovery, software fallback and cover reuse. The handoff still blocks some inputs for more than one 144 Hz refresh (6.94 ms). The 4 ms UI-thread goal remains open. No test here can rule out a single-frame flash or reproduce every installed Vietnamese input method.

## Test conditions

Windows build 26300 on a Core i5-12500H, 16 logical processors, 16 GiB RAM, Intel Iris Xe and GeForce RTX 3060 Laptop GPU. The display ran at 1920 × 1080, 96 DPI and 144 Hz for the final trials. All executables were native x64 Release builds. The tests ran on an active desktop. CPU frequency, power state and competing programs were uncontrolled. QPC was shared across processes. A synthetic 96-track profile, muted output and light theme were used for the external probe. The 30,000-track resume test runs separately.

The initial targeted CTest runs passed 6/6 in Lite and 5/5 in Full, including the test signal fixture in both counts. Tests included locked input and playback, native composition, startup resume and graphics recovery. Lite also exercised cancellation of speculative playback. An earlier locked-input run during several simultaneous compilations missed the first text frame. The lock fixture now waits for text verification with a hard timeout. The final runs were taken after the builds finished.

WPR GeneralProfile returned `0xc5585011` when enabling the system profiling policy. PresentMon exited with code 1 and produced no CSV. No WPA analysis was possible. No privilege, security or machine network settings were changed. Desktop polling observes the compositor with sampling delay. GPU utilization, disk service time, true panel scanout and a reboot-cold startup remain unmeasured.

## Load and idle checks

The following short series have four launches each. Times are medians over observed events. An application can confirm focus after the external test has already timed out, leaving fewer typed samples. The fresh-image test copies the executable and its DLLs to an unused directory without buffering. System DLLs and the OS remain warm. Offline mode injects failures into both HTTP transports.

| Condition | Verified | App focus | First edit | Typed pixels |
|---|---:|---:|---:|---:|
| Fresh image Lite | 4/4 | 215.90 | 218.42 | 281.50 |
| Fresh image Full | 4/4 | 262.67 | 264.37 | 318.37 |
| Offline Lite | 4/4 | 177.44 | 180.13 | 235.03 |
| Offline Full | 4/4 | 178.91 | 182.59 | 239.13 |
| Extra 768 MiB Lite | 4/4 | 175.71 | 177.80 | 238.00 |
| Extra 768 MiB Full | 4/4 | 180.13 | 182.95 | 241.28 |
| Eight busy processes Lite | 4/4 | 537.11 | 540.19 | 587.03 |
| Eight busy processes Full | 2/4 | 1621.59 | 482.42 (2) | 538.22 (2) |

**Two CPU-pressure Full launches missed the 2.2 s focus deadline.** The window was marked visible near 100 ms. The UI thread returned from the show/activation interval around 2.47 and 4.14 s. It eventually recorded focus at 2.58 and 4.24 s after launch, too late to verify typing. A separate four-run diagnostic with a 6.5 s deadline (`cpu-extended-full`) observed all four edits by 271 ms. It failed to reproduce the two long stalls. This leaves the cause unresolved. Two paired Lite launches and two CPU-stressed Lite launches also ended before a hardware frame was recorded.

The separate `retry-*` experiment permitted a retry after 128 ms, then sampled the same queue from 2.5 to 5 s after launch. Three launches per build yielded the following medians. All control launches used two clicks. Every candidate launch used one. These first-edit values include the time to retry. One Lite candidate took 1.09 s to gain focus after a long WARP creation interval.

| Build | First edit | Typed pixels | Working MiB | Private MiB | CPU ms over 2.5 s |
|---|---:|---:|---:|---:|---:|
| Lite control | 242.51 | 297.21 | 110.59 | 96.79 | 0.00 |
| Lite candidate | 181.38 | 259.55 | 110.86 | 97.94 | 15.63 |
| Full control | 260.22 | 295.00 | 111.51 | 97.92 | 0.00 |
| Full candidate | 181.63 | 237.84 | 110.71 | 98.03 | 0.00 |

Private commit was slightly higher on the candidates. This short sample and the coarse CPU accounting tick cannot establish idle parity. The timing tables also give process I/O counters, working set, private commit, page faults and total process CPU across cores. File reads can come from cache and faults can be soft.

## Reproducing the runs

Use the [probe setup](STARTUP.md#measurements-from-outside-the-process). Keep builds and their application-local DLLs and fonts in separate directories. Each output path must be unused. These commands show the Lite series. Substitute Full in the paths and filenames for the corresponding Full series.

```powershell
$player = 'out/startup-lite/bin/YadaMusic.exe'
$control = 'out/startbench/base-lite/YadaMusic.exe'
py tests/startup_probe.py $player --count 30 --duration 1550 --out l-ship.jsonl
py tests/startup_probe.py $player --control $control --count 30 --duration 1450 --out pair-lite.jsonl
py tests/startup_probe.py $player --control $control --count 3 --retry-ms 128 --duration 2500 --idle-ms 2500 --out retry-lite.jsonl
py tests/startup_probe.py $player --handoff --count 30 --duration 1900 --out hand-final.jsonl
py tests/startup_probe.py $player --transport --scenario locked --count 3 --duration 2000 --out l-commands.jsonl
py tests/startup_probe.py $player --lead queue --count 3 --duration 1800 --out nav-final.jsonl
py tests/startup_probe.py $player --feedback --count 3 --duration 2100 --out pixel-final.jsonl
foreach ($mode in 'fresh-image','offline','memory','cpu') {
    py tests/startup_probe.py $player --scenario $mode --count 4 --duration 1700 --out "$mode-lite.jsonl"
}
py tests/startup_summary.py l-ship.jsonl pair-lite-control.jsonl pair-lite.jsonl hand-final.jsonl --detail l-ship --csv measurements.csv
```

The one-click, renderer and stress series were recorded before a separate fix to room search. The 30,000-song responsiveness test caught a room picker query carrying into the next personal search. Closing the picker now clears its live query before restoring the preceding page. The test reads the actual edit control before typing the next query.

The benchmark candidates were saved locally as `out/startbench/bench-lite/YadaMusic.exe` and `bench-full/YadaMusic.exe`. Each copy has its application DLLs and assets alongside it. The final rebuilt executables are in `out/startup-lite/bin` and `out/startup-full/bin`. Each passed three additional single-click, typing, navigation, scrolling and hardware checks (`room-smoke-*`) while the test executable was compiling. Those six short checks are reported separately from the 30-trial warm samples.

The rebuilt releases each passed 5/5 targeted CTest cases with the existing test-signal fixture. These covered input, locked startup, resume, graphics and `desktop_responsiveness`. In the 30,000-song test, Lite measured 113 input frames with input-to-submission P95/P99 of 12.45/17.14 ms. Full measured 115 with 13.19/16.50 ms. These measure a running player's responses. They exclude display scanout. The 94 timed command handlers per build had P95 of 0.39 ms on Lite and 0.23 ms on Full.

The baseline executables are local instrumented builds of the earlier working tree. They require the same QPC report keys for the comparison. A checkout of HEAD alone does not recreate them. The loader and renderer screens used earlier intermediate builds. The [CSV](tests/startup_samples.csv) preserves timestamps, failure flags, click counts and individual handoff probes for the reported series without user content. The raw JSONL and trace logs remain under the ignored local `out/startbench` directory.

| Local executable | SHA-256 |
|---|---|
| Lite control | `1B112C4C9DAFA86A1A7A8D15D4FA9855BF80E73218D0AA9F10398B406A80CAA3` |
| Full control | `2FB8A7AC23AE5C588381FB7170F38605F695AADA8CFE2B62E0EEC4A18F776E16` |
| Lite candidate | `FCD22F0700AC037708849CB4326C27428B80FB713EE93F3CE0B09116B430E135` |
| Full candidate | `2919D010BF2D671272C96FB5F0B4156CF940D29634E50902276D543ED624A286` |
| Lite after room fix | `EE51EC3B6ECBD0B92CB3932FD5AF4C9C3D9307B0ABF434314EB3CE38733FB101` |
| Full after room fix | `EF96867931E63A8FF12E6772D076DE1012ADE705F593E02921B641EE93BB026D` |
