# Startup · Windows 2.3.0

Windows 11 Home build 26300, Core i5-12500H, 16 logical processors, 16 GB RAM, 200 Hz display. December 27, 2026. All results are from this PC.

| Player | Window ms | Search ready ms | Ready range ms | Restore ms |
| --- | ---: | ---: | ---: | ---: |
| YadaMusic Lite | 40 | 183 | 181–200 | 14.4 |
| YadaMusic Full | 53 | 186 | 169–201 | 18.0 |
| Aeri 0.5.0 | 342 | 459 | 338–472 | 18.6 |
| SimpMusic 2.9.0 | 5181 | 5209 | 4508–5718 | 11.2 |
| Pear Desktop 3.12.1 | 2387 | 2905 | 2800–3389 | 11.1 |

The window and search columns use medians across five warm launches. Restore is the median across two minimized trials. The window measurement uses the first detected visible window of at least 400,000 square pixels. The search check also requires an answer to WM_NULL.

[Individual launches](docs/benchmarks/v2.3.0/launch.csv) · [Internal timings](STARTUP_TIMINGS.md) · [Visible window method and exclusions](docs/MEMORY_BENCHMARKS.md)
