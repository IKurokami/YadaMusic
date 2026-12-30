# Windows player comparison · December 30, 2026

Windows 11 build 26300, Intel Core i5-12500H, 16 logical processors, 16 GB RAM. We measured Full only. Each program started separately on an inactive Windows desktop with an isolated profile. No login, music playback, interaction or custom plugins. This is a short startup test. Network requests, onboarding, window size and the work each player performs on launch can vary.

| Windows player | First window | Private RAM | CPU |
| --- | ---: | ---: | ---: |
| YadaMusic Full 2.7.1 · Taskbar off | 68.16 ms | 34.34 MiB | 0.000% |
| [Aeri 0.5.1](https://github.com/grapedjuice/aeri/releases/tag/v0.5.1) | 236.38 ms | 57.87 MiB | 0.022% |
| [Pear Desktop 3.12.1](https://github.com/pear-devs/pear-desktop/releases/tag/v3.12.1) | 4,831.66 ms | 675.34 MiB | 3.335% |

[Window samples](players.csv) · [Tray samples](tray.csv) · [Measurement script](../../../tests/player_comparison.py)

## What the measurements mean

- **First window** starts before CreateProcess and ends at the first visible top-level window with a client area at least 500 × 320 pixels, checked about every 5 ms. This does not establish first paint, search readiness, playback latency or animation smoothness. YadaMusic ran muted with the Material layout. Pear Desktop used the YouTube Music executable from its Windows package.
- **Private RAM** sums Windows private working set across the process and descendants. Each run takes the median of ten samples spaced 500 ms apart starting nine seconds after process creation. Shared memory, dedicated GPU memory and external services are excluded.
- **CPU** is the change in total process-tree user and kernel seconds divided by elapsed seconds and logical processor count. Zero indicates that no increase was measurable. Short-lived child processes can affect the counter. Pear was still doing background work at the sampling point.
- Trial 0 warms each profile. The table reports the median of trials 1–3 in rotated order. The apps keep their own defaults and rendering paths on this inactive desktop. These results describe this PC and workload only. Older search-readiness scores use a different endpoint.
- [SimpMusic 2.9.0](https://github.com/maxrave-dev/SimpMusic/releases/tag/v2.9.0) showed an Unexpected Error dialog when launched from an extracted Windows package in isolation. No valid main window was measured. The dialog and failed trials are excluded.

## Taskbar Now Playing

We started Full in the system tray on the live desktop with a separate offline library containing three silent WAV files. Playback was paused and the main window stayed closed. The timing window was seconds 4–8.5. All three trials per mode contribute to these medians.

| Tray mode | Private RAM | CPU | Shell status before shutdown |
| --- | ---: | ---: | --- |
| Taskbar off | 2.848 MiB | 0.000% | Off in 3/3 |
| Taskbar on | 15.555 MiB | 0.000% | Connected in 3/3 |

The difference is **12.707 MiB** inside YadaMusic. Explorer and the Windhawk host are excluded. The report records bridge status before disconnect. It does not test hover or measure every frame of the taskbar animation.

## Repeat the test

Use Windows x64 with Python, pywin32, psutil and Pillow. Use a fresh work directory, install Aeri at its standard Program Files path and extract the tested Windows packages to match the paths in the script. Place the entire YadaMusic Full portable build under `full`. Run from the repository root.

```powershell
py tests/player_comparison.py out/release271 players 14 4 yada aeri pear
# Optional live desktop run with the Windhawk mod enabled
py tests/player_comparison.py out/release271 tray 9 3 tray-off tray-on
```

Use new labels for repeat runs to avoid reusing old profiles or overwriting CSVs. The script closes its trial processes only. Each YadaMusic report has a companion `.taskbar.txt` file. Verify that every enabled run says **Connected to the Windows taskbar** before comparing RAM.
