# YadaMusic 2.6.3 Windows performance checks

This local build includes the [2.6.2 changes](../v2.6.2/README.md). The Windhawk bridge and IPC protocol are unchanged.

## Taskbar Now Playing

The compact strip reuses its Direct2D swap-chain target until resize or replacement. The title, artist and fallback icon each have one reusable DirectWrite layout. Changing a title replaces its run. Changes in width update clipping and the fade. The panel keeps its own brushes on the UI thread.

In the hidden expanded player, a paused panel with settled artwork and controls stopped requesting frames on all four edges in both editions. Invalidating the parent produced a new frame and returned the panel to idle. Previously the settled state scheduled another paint every 300 ms. Playback, transition frames, loading placeholders and moving controls still update. Timers wake tooltips and restore lyric follow after scrolling.

| Compact strip, 280 × 48 at 96 DPI | Median thread cycles per draw | Range of batch averages |
|---|---:|---:|
| 2.6.2 | 1,336,946 | 1,303,226–1,377,451 |
| 2.6.3 | 221,202 | 212,546–237,213 |

The **83.5% reduction** applies to CPU cycles in the compact renderer. The test drew an offscreen bitmap using the app icon, changed the hover level on every frame, and alternated short and overflowing titles every 60 frames. Each process discarded one warmup batch and measured five batches of 1,500 draws with QueryThreadCycleTime. Process order was old, new, new, old. The test excluded Present, GPU time, desktop composition, IPC, the expanded player and Explorer. See [batch data](taskbar.csv).

The [Windows taskbar tests](../../../tests/taskbar.cpp) exercised composition across processes, resize, DPI, hover interruptions, context menus, themes, and pixel comparisons between cached and newly created text layouts. Offline panel snapshots also checked opening, lyrics and the queue. A live Windhawk session, mixed-monitor moves and Explorer restart remain unverified.

## Page and track rotation

Private working set counts resident private pages. Private commit includes memory that may be outside RAM. Both are process-level measurements. Each run sampled memory and CPU time every 500 ms. CPU is summed across threads in milliseconds per second. Frame intervals include deliberate pacing on static playback screens.

The table gives the arithmetic mean of the two run-level measurements for each version. Two runs are enough to show the observed range, but too few to claim a general improvement in RAM or CPU use.

| Full | 2.6.2 | 2.6.3 |
|---|---:|---:|
| Distinct tracks per run | 117, 118 | 114, 118 |
| Private working set median, MiB | 56.12 | 57.12 |
| Peak private working set, MiB | 60.03 | 60.36 |
| Private commit median, MiB | 203.23 | 198.83 |
| Peak private commit, MiB | 224.57 | 214.52 |
| Process CPU, ms/s | 289.75 | 284.29 |
| Input to present P95, ms | 10.68 | 9.74 |
| Draw P95, ms | 2.79 | 2.66 |
| Frame interval P95, ms | 33.60 | 33.59 |
| Audio underruns | 0 | 0 |

The new build used about 10 MiB less peak private commit and responded faster in this workload. Resident private memory varied across runs. In the packaged 2.6.3 run, the first 20-second window after startup measured 53.19 MiB and the last measured 57.41 MiB. The two 2.6.2 runs finished at 53.18 and 59.02 MiB. There is no clear reduction in resident RAM.

Navigation transfers collection IDs and captured rectangles to history. A discarded thumbnail can supply a matching texture for one frame, with fresh pixels at the same size and DPI. The eight-entry history limit stays unchanged. Cache trimming defers during transitions, and artwork aging and palette cleanup continue while the main window is hidden.

The hidden Full builds ran for 150 seconds per pass on a 200 Hz display, 1280 × 800, 96 DPI. Each used a copy of the same isolated profile, offline mode, muted output, manual mixing and **Taskbar Now Playing disabled**. The queue contained 128 separate 1.5-second synthetic stereo WAV files with individual IDs, 512 × 512 covers and local LRC files. The built-in exercise cycled through Library, Home, Lyrics, Queue, Remix and Settings with scrolling, tab switches, skipping and player expansion every 460 ms. Distinct tracks were counted from the test database. Automatic audio transitions exclude explicit skips. Run 2 used the first candidate. Run 3 used the packaged build after refinements to the hidden panel test and tray-only hint cleanup.

The benchmark compresses track changes into a short interval. It does not establish multi-hour memory stability, online streaming performance or real-world battery life. The memory residency test separately exercises 100,000 hint insertions, protects live artwork and checks the decode budget.

[Per-run results](runs.csv) · [Raw samples](samples.csv)

## Reproduction

From the repository root with Python 3.11+ x64 and Pillow, run the following against a packaged player. Each output directory must be new. The reusable probe creates silent WAVs and a temporary profile. The original comparison used a short synthetic signal cut from an existing test fixture. The panel check requires 2.6.3 or newer.

```powershell
py tests/session_probe.py out/Setup-263-full/YadaMusic.exe out/soak --seconds 150 --tracks 128
py tests/session_probe.py out/Setup-263-full/YadaMusic.exe out/panel --panel-only
.\windhawk\test.cmd
```

For the compact draw test use a Visual Studio x64 developer command prompt. To compare the earlier renderer, build the same test against the previous taskbar sources with the same compiler options and font.

```bat
if not exist out\draw\assets mkdir out\draw\assets
copy /y assets\GoogleSansFlex.ttf out\draw\assets\
cl /nologo /O2 /EHsc /std:c++20 /DUNICODE /D_UNICODE /DNOMINMAX /utf-8 /I src tests\taskbar_draw.cpp /Foout\draw\draw.obj /Feout\draw\draw.exe /link user32.lib advapi32.lib ole32.lib dcomp.lib dxgi.lib d3d11.lib d2d1.lib dwrite.lib windowscodecs.lib
out\draw\draw.exe
```
