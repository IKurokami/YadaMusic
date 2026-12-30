> [Current Windows comparison and live Taskbar measurements](benchmarks/v2.7.1/README.md). Earlier studies below use different workloads.

# Windows performance · YadaMusic Full 2.4.0

December 27, 2026 · Windows 11 Home build 26300 · Intel Core i5-12500H · 16 logical processors · 16 GB RAM.

[Interactive results](https://yadamusic.pages.dev/download#performance) · [Per-run CSV](benchmarks/v2.4.0/full.csv) · [Search launches](benchmarks/v2.4.0/launch.csv) · [Previous comparison](https://github.com/IKurokami/YadaMusic/blob/v2.3.0/docs/MEMORY_BENCHMARKS.md)

## Window or tray

| Median | Window | System tray |
| --- | ---: | ---: |
| Restore the saved song, autoplay off | 69.51 ms | 58.35 ms |
| Finish loading the one-track library | 173.77 ms | 59.16 ms |
| First frame, autoplay off | 143.48 ms | No frames |
| First signal with autoplay | 325.59 ms | 166.87 ms |
| Idle private working set | 34.73 MiB | 6.90 MiB |
| Playing private working set | 43.79 MiB | 8.57 MiB |
| Idle CPU | 0.000% | 0.000% |
| Playing CPU | 0.227% | 0.033% |

These are warm launches of Full. Lite was packaged but was not run in this test. An app already minimized after rendering can use more memory than a fresh tray session. No graphics device or frame was recorded during any tray-only run.

## Method

- Launch the release player executable directly with an isolated profile, one local 44.1 kHz mono WAV containing a test tone, muted output and lyric syncing off. Reset the playback position to zero. No launcher or updater time is included.
- Alternate the order of the four modes each round. Discard one warm-up per mode and keep five runs per mode. Medians are reported without trimming outliers. Timing varies with system load. These results do not predict a cold boot or online buffering.
- Measure from just before process creation to the player's performance-counter markers for restored playback state, library hydration and first present. Windows still creates a hidden message window for the tray. Restore time is independent of a first paint.
- For autoplay, use the player's launchToAudioMs timer from app startup to the first non-silent decoded signal in the audio callback, before volume scaling. This excludes hardware output latency. All ten playback runs reported zero underruns.
- After detecting the player window, wait 2.5 seconds, then take 12 samples at 250 ms intervals. Report median private working set for the player process and CPU time divided by elapsed time and 16 logical processors. A zero can reflect timer resolution.
- In a separate 1280 × 800 Home test, detect a visible window, search UI pixels and a successful WM_NULL reply. Five warm launches yielded a median of 171.29 ms (145.12–198.76 ms). The other players in the website comparison retain their [earlier measurements](benchmarks/v2.3.0/launch.csv) on this PC. Their results were not rerun for 2.4.0.

## Updating Full

The original Full 2.3.1 updater rejected the system TLS setting on this PC. The current Setup includes a 347-byte .NET configuration file to correct this. Run Setup once if you encounter this error. In an isolated 2.3.1 copy with the configuration added, a launch through YadaLauncher.exe automatically downloaded the signed manifest (2,926 bytes) and compressed YadaMusic.exe (16,664,425 bytes) from GitHub, about 15.90 MiB together. The standalone installer is 61.91 MiB. Totals exclude HTTP overhead. The active version changed in 3.85 seconds on one run. All 24 files matched the signed release and the next launch started 2.4.0. Network speed varies. A missing configuration file would add a 235-byte compressed payload if the older runtime can connect.
