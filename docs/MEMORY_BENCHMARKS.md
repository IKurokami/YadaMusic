# Windows performance · YadaMusic 2.3.0

Windows 11 Home build 26300, Core i5-12500H, 16 logical processors, 16 GB RAM, 200 Hz display. December 27, 2026. All results are from this PC.

## Home and startup

| Windows player | Search ready | Idle MiB | Minimized MiB | Idle CPU |
| --- | ---: | ---: | ---: | ---: |
| YadaMusic Lite | 183 ms | 29.9 | 28.5 | 0.01% |
| YadaMusic Full | 186 ms | 29.8 | 28.2 | <0.01% |
| Aeri 0.5.0 | 459 ms | 54.7 | 54.5 | <0.01% |
| SimpMusic 2.9.0 | 5209 ms | 464.2 | 446.7 | 6.34% |
| Pear Desktop 3.12.1 | 2905 ms | 736.1 | 957.5 | 3.47% |

## Playback and rendering

| Edition | Workload | Launch to audio ms | Audio frames | Underruns | Frame interval P50 / P95 ms |
| --- | --- | ---: | ---: | ---: | ---: |
| Lite | local | — | 1,643,040 | 0 | 5.05 / 41.64 |
| Full | local | — | 1,644,960 | 0 | 5.05 / 41.64 |
| Lite | online | 868.6 | 1,615,200 | 0 | 5.06 / 41.73 |
| Full | online | 794.4 | 1,614,720 | 0 | 5.06 / 41.75 |
| Lite | lyrics | — | 656,640 | 0 | 5.03 / 5.32 |
| Full | lyrics | — | 645,120 | 0 | 5.04 / 5.35 |
| Full | osu | 3592.6 | 1,149,600 | 0 | 5.08 / 41.71 |
| Full | pulse | 3481.7 | 670,560 | 0 | 5.03 / 5.62 |

Frame statistics cover moving intervals in each complete YadaMusic run, including startup. They do not measure sustained FPS. The first audio timestamp measures the app's playback path, before hardware output latency. A dash marks a missing event, recorded as zero in the native CSV.

## Resource use by workload

| Player | Workload | Private MiB | WS MiB | Commit MiB | CPU | GPU | Ping ms |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| YadaMusic Lite | Idle | 29.9 | 122.7 | 89.5 | 0.01% | 0.00% | 0.08 |
| YadaMusic Lite | Minimized | 28.5 | 121.3 | 76.3 | 0.02% | 0.00% | 0.07 |
| YadaMusic Lite | Wheel | 44.5 | 137.8 | 141.3 | 5.77% | 20.79% | 2.83 |
| YadaMusic Full | Idle | 29.8 | 122.9 | 88.3 | <0.01% | 0.00% | 0.11 |
| YadaMusic Full | Minimized | 28.2 | 121.3 | 75.6 | 0.01% | 0.00% | 0.08 |
| YadaMusic Full | Wheel | 44.8 | 138.2 | 134.8 | 5.70% | 19.01% | 3.32 |
| Aeri 0.5.0 | Idle | 54.7 | 120.0 | 99.0 | <0.01% | 0.00% | 0.08 |
| Aeri 0.5.0 | Minimized | 54.5 | 119.8 | 98.6 | 0.01% | 0.00% | 0.10 |
| Aeri 0.5.0 | Wheel | 55.1 | 120.6 | 99.1 | 0.08% | 0.00% | 0.09 |
| SimpMusic 2.9.0 | Idle | 464.2 | 580.5 | 804.1 | 6.34% | 27.72% | 0.11 |
| SimpMusic 2.9.0 | Minimized | 446.7 | 563.0 | 786.6 | 0.06% | 0.00% | 0.13 |
| SimpMusic 2.9.0 | Wheel | 452.7 | 571.3 | 798.9 | 5.63% | 19.38% | 0.10 |
| Pear Desktop 3.12.1 | Idle | 736.1 | 1266.8 | 972.5 | 3.47% | 0.02% | 0.11 |
| Pear Desktop 3.12.1 | Minimized | 957.5 | 1488.3 | 1223.6 | 4.59% | 0.00% | 0.13 |
| Pear Desktop 3.12.1 | Wheel | 1063.3 | 1596.7 | 1350.8 | 3.61% | 1.12% | 0.11 |
| YadaMusic Lite | Local WAV · playing | 43.9 | 149.2 | 107.4 | 0.32% | 3.88% | 0.07 |
| YadaMusic Lite | Local WAV · minimized | 43.0 | 148.3 | 91.2 | 0.01% | 0.00% | 0.07 |
| YadaMusic Lite | Local WAV · wheel | 51.3 | 156.6 | 114.0 | 4.58% | 23.54% | 0.56 |
| YadaMusic Lite | Local WAV · paused | 45.1 | 150.4 | 102.6 | <0.01% | 0.00% | 0.11 |
| YadaMusic Full | Local WAV · playing | 42.5 | 148.1 | 104.8 | 0.26% | 3.76% | 0.07 |
| YadaMusic Full | Local WAV · minimized | 41.3 | 146.9 | 88.0 | 0.01% | 0.00% | 0.11 |
| YadaMusic Full | Local WAV · wheel | 50.0 | 155.6 | 112.7 | 4.68% | 24.63% | 0.60 |
| YadaMusic Full | Local WAV · paused | 44.4 | 150.0 | 101.9 | <0.01% | 0.00% | 0.08 |
| YadaMusic Lite | Online audio · playing | 41.3 | 144.1 | 107.7 | 0.03% | 1.65% | 0.12 |
| YadaMusic Lite | Online audio · minimized | 38.1 | 140.8 | 86.3 | 0.07% | 0.00% | 0.06 |
| YadaMusic Lite | Online audio · wheel | 46.1 | 149.2 | 113.9 | 5.05% | 20.87% | 0.51 |
| YadaMusic Lite | Online audio · paused | 44.5 | 147.8 | 105.9 | <0.01% | 0.00% | 0.13 |
| YadaMusic Full | Online audio · playing | 44.8 | 151.4 | 116.5 | 0.13% | 0.78% | 0.07 |
| YadaMusic Full | Online audio · minimized | 40.2 | 146.8 | 89.8 | 0.07% | 0.00% | 0.07 |
| YadaMusic Full | Online audio · wheel | 50.4 | 157.5 | 121.7 | 5.29% | 23.40% | 1.05 |
| YadaMusic Full | Online audio · paused | 47.9 | 155.0 | 111.2 | <0.01% | 0.00% | 0.07 |
| Aeri 0.5.0 | Online audio · playing | 65.3 | 132.0 | 110.4 | 0.44% | 0.93% | 0.09 |
| Aeri 0.5.0 | Online audio · minimized | 63.5 | 130.3 | 108.7 | 0.02% | 0.00% | 0.09 |
| Aeri 0.5.0 | Online audio · wheel | 63.3 | 130.1 | 108.5 | 0.06% | 0.00% | 0.09 |
| SimpMusic 2.9.0 | Online audio · playing | 528.2 | 655.2 | 838.1 | 5.46% | 45.29% | 0.09 |
| SimpMusic 2.9.0 | Online audio · minimized | 469.3 | 596.4 | 776.3 | 0.16% | 0.00% | 0.09 |
| SimpMusic 2.9.0 | Online audio · wheel | 522.6 | 653.1 | 852.9 | 7.08% | 43.66% | 0.09 |
| Pear Desktop 3.12.1 | Online audio · playing | 596.8 | 1135.9 | 817.7 | 3.23% | 0.02% | 0.14 |
| Pear Desktop 3.12.1 | Online audio · minimized | 590.8 | 1130.0 | 809.4 | 0.89% | 0.00% | 0.16 |
| Pear Desktop 3.12.1 | Online audio · wheel | 497.9 | 1039.0 | 721.0 | 5.06% | 1.28% | 0.18 |
| YadaMusic Lite | Lyrics · playing | 39.2 | 143.9 | 96.2 | 1.71% | 12.24% | 0.11 |
| YadaMusic Full | Lyrics · playing | 38.5 | 143.5 | 94.5 | 1.69% | 12.73% | 0.14 |
| YadaMusic Full | osu! library · playing | 42.4 | 143.5 | 134.2 | 0.07% | 0.76% | 0.07 |
| YadaMusic Full | osu! library · wheel | 46.3 | 147.7 | 146.9 | 7.06% | 14.11% | 1.21 |
| YadaMusic Full | Pulse · playing | 185.5 | 318.0 | 463.2 | 3.39% | 30.00% | 0.07 |

## How to read the measurements

Five warm launches per player after a separate warm-up. Search ready is the median time from starting the process to seeing contrast in the search control and receiving a window response. The probe samples a fixed region per app with PrintWindow and checks WM_NULL. The feed can still be loading.

The second and fifth runs include a five-second settling period, eight seconds on Home, eight seconds minimized, then 20 wheel messages over ten seconds after restoring the window. The resource target is 1280 × 800. All players use separate test profiles. The applications can cache or load different content. Aeri had a paused item. Pear Desktop uses an isolated user directory and sometimes continued loading after minimization. Wheel rows measure the cost of sending the same input. The views and distance moved vary. One Pear run produced identical before and after images. Avoid treating these rows as a smoothness ranking.

Samples are taken every 500 ms. RAM is median private working set summed across the process tree. Total working set (WS) may double-count shared pages. Commit is private bytes. CPU uses differences in user and kernel time divided by elapsed time across 16 logical processors. Small readings can round to zero. GPU is the mean of the highest aggregate engine utilization reported by Windows for the tree per sample. Ping measures a synchronous WM_NULL response and excludes rendering. Application tests and browser checks overlapped some of the SimpMusic trials and external streaming runs. The process counters exclude unrelated apps, but system load can still influence comparisons.

The initial Lite second run closed while minimized and was repeated in full. Chrome 159 in app mode displayed the page during warm-up but failed the 46-second search check on five measured attempts. No Chrome values were substituted. SimpMusic's initial profile failed its readiness check. SimpMusic 2.9.0 ran with its bundled runtime, an isolated Java launcher and separate preconfigured profiles with first-run prompts suppressed. Its probe uses a 450 ms confirmation and timestamps the first match.

For YadaMusic, local playback uses a 90-second stereo PCM WAV at 48 kHz in a synthetic 10,000-entry library. The lyrics run uses timed sidecar text. The online run starts the same 207-second track (TI9w3sLjrqo) with video disabled in YadaMusic. YadaMusic runs muted and the native audio counters confirm output. Each playback scenario runs once. Playing and wheel activity each cover ten seconds, minimized playback eight seconds, and pause five seconds. Lyrics and Pulse are each sampled for ten seconds. The osu! library run uses one local song and a second ten-second window of wheel input. Pulse uses the fourth difficulty of the same track. Lyrics uses a window and audio check because that view has no search control. Its earlier startup attempts timed out looking for a search box and were excluded. Online playback comparisons only include runs with verified music. External players have different queue layouts, codecs and background services. The first Pear playback attempt showed an ad and was discarded. A repeat reached the target track. For external players, the checks used the visible title, playback state, active audio session and progress indicator. SimpMusic did not report a duration to Windows. Its player showed the track advancing with its volume at zero. The table omits unsupported or unverified cases.

## Files

[Offline report and CSV samples](https://github.com/IKurokami/YadaMusic/releases/download/v2.3.0/YadaMusic-Benchmark-2.3.0.zip) · [CSV files](benchmarks/v2.3.0/) · [Startup details](../STARTUP_RESULTS.md) · [Memory management](MEMORY_ARCHITECTURE.md)

1,052 half-second samples. Reproduce individual YadaMusic scenarios with [the startup probe](../tests/startup_probe.py) and [the memory probe](../tests/memory_probe.py). The cross-player harness uses a separate visible-window readiness check as described above.
