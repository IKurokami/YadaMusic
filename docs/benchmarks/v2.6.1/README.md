# YadaMusic 2.6.1 playback and interaction measurements

Windows 11 build 26300, Intel Core i5-12500H with 16 logical processors, 200 Hz. YadaMusic Full x64 used the Apple Music layout with motion enabled. Taskbar Now Playing was **off** for both builds. Every measured YadaMusic profile had `taskbarPlayer=0` and hidden mode also bypasses Windhawk startup. No changes were made to the user's profile.

## Synchronized lyrics

One 55-second run per binary. CPU is the increase in process kernel plus user time per elapsed second from the 5 s sample through 54.5 s. Percentage is normalized across all 16 logical processors. Memory values are medians in MiB from the indicated time ranges. Private working set (WS) is resident private RAM. Private commit also includes nonresident pages.

| Player | CPU ms/s | CPU % | WS 5–40 s | Commit 5–40 s | WS 50–54.5 s | Commit 50–54.5 s |
|---|---:|---:|---:|---:|---:|---:|
| 2.6.0 | 207.07 | 1.294 | 34.17 | 91.04 | 35.12 | 92.68 |
| 2.6.1 | 130.37 | 0.815 | 30.89 | 87.54 | 32.57 | 89.91 |
| Aeri 0.5.1 | 126.58 | 0.791 | 70.37 | 117.05 | 22.65 | 117.78 |

At 45 s Aeri's private working set fell from 71.24 MiB to 5.12 MiB and then grew again. Its commit remained near 118 MiB. [Aeri's Windows memory policy](https://github.com/grapedjuice/aeri/blob/9edd79e2eb8d21ddca6b1c97feac8d15ef797f75/src/trim.rs) requests working set trims. The timing depends on memory activity. YadaMusic only requests release of unused heap resources on a worker after startup.

## Remix

One 15-second run per Full build with a single playing song and the Remix page visible. CPU and median memory cover 5–14.5 s. These measurements exclude live mixing and manual DJ input.

| Player | CPU ms/s | CPU % | WS MiB | Commit MiB |
|---|---:|---:|---:|---:|
| 2.6.0 | 455.6 | 2.847 | 37.47 | 92.45 |
| 2.6.1 | 268.11 | 1.676 | 34.54 | 89.9 |

The two playback scenarios had zero reported audio underruns on both YadaMusic builds. For static playback between animations, 2.6.1 can submit once every three refreshes at 200 Hz. Playback-only P95 frame intervals therefore rise to about 15 ms. Direct input pre-empts the slower deadline. Word-timed lyrics, live decks and visible transitions keep the interactive path.

## Interaction

Medians of three 16-second runs per build, in milliseconds. The built-in `--exercise` sequence drives navigation, wheel scrolling, tab changes, mini player and player expansion every 460 ms. Trial order was old/new, new/old, old/new. Each percentile is calculated per run before taking the median.

| Full | Responses/run | Input to present P95 | Frame P50 | Frame P95 | Frame P99 | Draw P95 |
|---|---:|---:|---:|---:|---:|---:|
| 2.6.0 | 34 | 15.117 | 5.113 | 33.672 | 41.58 | 2.193 |
| 2.6.1 | 34 | 15.021 | 5.147 | 33.784 | 41.781 | 2.628 |

## Method and limitations

- Isolated, muted 1280 × 800 sessions. Same local 60 s, 48 kHz stereo PCM16 WAV and 56 lines with 1 s timestamps. YadaMusic used a sidecar LRC and an offline seeded library. Aeri 0.5.1 used its local synced lyric format, Downloads with Now Playing open, and an offscreen background window. Its binary matched the installed executable byte for byte. The Aeri screenshot at 55 s confirmed active playback and lyrics.
- [Process samples](samples.csv) recorded at 500 ms intervals with GetProcessTimes and PROCESS_MEMORY_COUNTERS_EX2 for each player PID. The collector starts just after process creation. [Frame reports](frames.csv) come from YadaMusic's built-in instrumentation. Zero response samples indicate that no input was generated in that run.
- These tests measure process CPU and memory plus internal YadaMusic timing. They do not measure GPU energy, on-screen scanout, physical input latency, streaming or long-session memory. The apps have different renderers and background services. Small differences from a single playback run may be normal variation.
