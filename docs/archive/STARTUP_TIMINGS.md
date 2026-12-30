# Internal startup timings · Windows 2.3.0

| Milestone in ms | Lite median | Full median |
| --- | ---: | ---: |
| firstPresentMs | 62.41 (5/5) | 62.66 (5/5) |
| interactiveMs | 62.41 (5/5) | 62.66 (5/5) |
| indexReadyMs | 64.18 (5/5) | 65.03 (5/5) |
| firstCatalogMs | 146.59 (5/5) | 148.16 (5/5) |
| hardwarePreparedMs | 523.24 (5/5) | 532.25 (5/5) |
| graphicsHandoffMs | 47.21 (5/5) | 49.72 (5/5) |

These native metrics start inside the app. Graphics handoff is an interval. Parentheses show the number of launches reporting each event. A zero in the CSV represents an event that was not recorded.

[Samples](../benchmarks/v2.3.0/startup.csv) · [Visible window measurements](STARTUP_RESULTS.md) · [Launch order](../guides/STARTUP.md)
