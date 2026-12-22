# Starting Pixel Music and resuming playback

The first useful frame contains the player with the previous song and saved
position, whenever the profile has a valid queue entry. The window can appear
earlier if the profile is slow. Library size, cover downloads, lyrics, account
results and the online Home feed do not gate the first frame.

## Startup order

1. The file worker opens SQLite and looks up the selected queue slot, song,
   credits, saved settings and pinned mix. The query skips the bookmark range
   and the serialized shuffle order. An implicit queue can use the last saved
   track ID. Account restoration runs separately.
2. The window draws the actual controls on a temporary WARP device. The GPU
   worker only creates the Direct3D device. The window thread owns presentation,
   the switch to the GPU, and device loss recovery. Preview captures and
   explicit software rendering keep their normal single-device paths.
3. A separate message starts the full library read. The file worker builds the
   lookup tables, validates shuffle state, and decodes bookmarks. The UI takes
   ownership of these containers and preserves the active playback clock.
   Closing before this point cancels the read without saving an incomplete
   queue. When a missing entry leaves a gap in the saved slot numbers, the
   player retains the mapping until it saves a new queue.

M4A, MP3 and FLAC files on local drives can reuse the bundled FFmpeg decoder
with a private file handle. Media Foundation remains available for files
that the decoder cannot open. Local and network reads have separate paths.

The application can prepare one previously played song while paused. On Home,
this may use the network for a YouTube Music track when the cache setting is
nonzero. It uses the existing account, resolver and short-lived stream lease.
No new on-disk audio cache is created. A normal launch never starts the audio
endpoint or records a play until playback is requested. Explicit play commands
still work. A prepared endpoint is released after six idle seconds and the
unused prepared track expires after thirty seconds.

## Regression check

Build with `PIXEL_INTERACTIVE_TESTS=ON` and FFmpeg available to generate
signals. Run the following command in the build directory.

```powershell
ctest -R "^(startup_resume|library|audio|codec|stream)$" --output-on-failure -V
```

`startup_resume` uses an isolated, muted window and 30,000 generated records.
It invokes Play through Windows UI Automation, checks that playback advances
from 42.3 seconds, pauses, resumes, closes the window and inspects the saved
queue, selected occurrence, shuffle order, play count and bookmark. The
console reports elapsed time from the test launcher and process memory.
The player writes `startup-metrics.json` alongside `desktop_test.exe`.

## Reading the measurements

Times in the report are milliseconds from entry to `wWinMain` unless the
metric describes an interval. External launch timings also include Windows
process creation and loading the executable.

- `firstPresentMs` measures the first submitted frame.
- `playButtonMs` measures the first frame with an enabled Play control.
- `resumeReadMs`, `indexReadyMs` and `libraryPresentMs` separate the small
  selection read, completion of indexing, and display of the full library.
- `graphicsReadyMs` and `deviceReadyMs` separate initial rendering setup from
  the final device becoming available.
- `playRequestMs` records the first Play intent, including a request made while
  the account is being restored.
- `launchToAudioMs` and `playToAudioMs` end at the first output callback
  containing a non-silent track sample, before local gain or additional sound
  effects. A muted diagnostic run can measure this event. `firstAudioMs`
  measures the first block for the most recent load, including silent samples.
- `estimatedPlayToOutputMs` also includes the sample offset, limiter lookahead
  and WASAPI endpoint queue. Speakers, external processors and Bluetooth can
  add latency. Only a physical measurement can capture that additional time.
- `audioFrames` and `underruns` distinguish delivered audio from a moving
  playhead and reveal starvation during playback.

For comparisons, alternate the builds on the same profile and display mode.
Compare process CPU time and private memory at Play availability, then again
at a fixed time after launch. Report cold network playback separately from
local playback and from Play after a short wait. A zero startup event indicates
that it was never observed.

## References

The startup order follows [Microsoft's guidance on time to interaction](https://learn.microsoft.com/en-us/windows/apps/develop/performance/app-startup-performance)
and [SQLite's indexed lookup model](https://www.sqlite.org/queryplanner.html).
The device handoff uses [Direct3D thread ownership](https://learn.microsoft.com/en-us/windows/win32/direct3d11/overviews-direct3d-11-render-multi-thread-intro)
and [DXGI resource trimming](https://learn.microsoft.com/en-us/windows/win32/api/dxgi1_3/nf-dxgi1_3-idxgidevice3-trim).
The audio estimate is based on the [WASAPI endpoint buffer](https://learn.microsoft.com/en-us/windows/win32/coreaudio/stream-management).
