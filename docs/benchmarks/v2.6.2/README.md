# YadaMusic 2.6.2 · Windows performance

This local build includes the [2.6.1 playback optimizations](../v2.6.1/README.md). The installed version was left in place for comparison.

## Windows session test

The test delivered session-lock and unlock notifications at 3 s and 11 s to the isolated player process. The desktop stayed unlocked. During the simulated lock, the 2.6.2 renderer slept while the audio pipeline continued. The working set excludes shared pages.

| Full | CPU ms/s at 4–10 s | Private working set, MiB | Audio frames over 16 s | Underruns |
|---|---:|---:|---:|---:|
| 2.6.1 | 111.97 | 29.34 | 765600 | 0 |
| 2.6.2 | 5.21 | 27.15 | 759840 | 0 |

The power-state tests also cover display wake before unlock, unlock before display wake, duplicate signals, and the reduced-motion progress timer. Physical display power, remote desktops, a live Windhawk panel and power consumption were not tested.

## Playback and interaction

| Full | Lyrics CPU ms/s | Lyrics private MiB, 5–40 s | Lyrics private MiB, 50–54.5 s | Remix CPU ms/s |
|---|---:|---:|---:|---:|
| 2.6.1 | 130.37 | 30.89 | 32.57 | 268.10 |
| 2.6.2 | 130.37 | 31.30 | 33.73 | 238.50 |

| Full | Input to present P95 | Frame P50 | Frame P95 | Frame P99 | Draw P95 |
|---|---:|---:|---:|---:|---:|
| 2.6.1 | 15.021 | 5.147 | 33.784 | 41.781 | 2.628 |
| 2.6.2 | 12.837 | 5.196 | 33.829 | 41.772 | 2.452 |

Timings are milliseconds. Motion columns are the median of three 16-second runs of the built-in exercise sequence per build. Frame intervals include intentional pacing between interactions. The Lyrics figures use one run per build. Remix uses the median of three runs per build. CPU measurements span 5–54.5 s for Lyrics and 5–14.5 s for Remix. The 2.6.1 Lyrics and Motion figures are from the earlier benchmark on this laptop. Session and Remix used both binaries in this round. Normal variation can dominate small differences.

Windows 11 build 26300, Intel Core i5-12500H, 200 Hz. All trials used Full, Taskbar Now Playing disabled, muted offscreen windows at 1280 × 800, a local 48 kHz stereo PCM16 signal with line-timed lyrics and an isolated offline profile. Measurements cover the player process. They exclude GPU time and physical display latency. [Raw Windows samples](samples.csv) and [individual runs](runs.csv) are included.

## Implementation

- Suspend the main and taskbar render paths on session lock or display off. Resume when both conditions clear. Pause video decoding while hidden and keep audio and scheduled deck actions running.
- Stop the progress timer when minimized or hidden. Windows can coalesce progress ticks and idle cleanup using [SetCoalescableTimer](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setcoalescabletimer).
- Use [Windows thread memory priority and EcoQoS](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-setthreadinformation) on scoped background jobs. Bulk library scans only lower memory priority. Cleanup can opt into EcoQoS. Worker tests checked the original policies after normal return and exception unwinding.
- Keep DirectWrite measurements with their layouts, reuse measured rows within the frame, and release unused heap pages after cache cleanup under memory pressure. No new animation cap is applied in 2.6.2.
