# Starting YadaMusic and resuming playback

The first useful frame contains the player with the previous song and saved
position, whenever the profile has a valid queue entry. The window can appear
earlier if the profile is slow. Library size, cover downloads, lyrics, account
results and the online Home feed do not gate the first frame.

## Startup order

1. The file worker opens SQLite and looks up the selected queue slot, song,
   credits, saved settings and pinned mix. The query skips the bookmark range
   and the serialized shuffle order. An implicit queue can use the last saved
   track ID. Account restoration runs separately.
2. The window draws the actual controls with WARP and the existing solid
   material style. This avoids running the refraction shader on the CPU.
   After that frame, a worker creates the hardware device and glass shaders.
   On supported drivers the worker also submits one pixel to an offscreen
   composition swap chain. Some drivers defer startup work until this first
   Present. Even offscreen, it can block a window resize, so the worker
   checks for recent input before submitting. It releases that swap chain
   before handing off the device. Only the window thread touches the window's
   swap chain and drawing context. Snapshots skip the temporary renderer.
   Set `YADAMUSIC_WARP=1` to stay on software with normal materials.
3. A separate message starts the full library read. The file worker builds the
   lookup tables, validates shuffle state, and decodes bookmarks. The UI takes
   ownership of these containers and preserves the active playback clock.
   Closing before this point cancels the read without saving an incomplete
   queue. When a missing entry leaves a gap in the saved slot numbers, the
   player retains the mapping until it saves a new queue.
4. The window thread checks for 200 ms of quiet after input or resizing,
   releases the temporary swap chain, attaches the prepared device and
   redraws at the current size. Passive mouse movement stops extending the
   deadline after the first two seconds. Active drags, scrolling and live
   Pulse rounds still defer the switch. Up to 32 recent decoded covers
   totalling at most 4 MiB can be reused across this transition. The temporary
   renderer has a 2 MiB Direct2D texture budget, rising to 8 MiB on the
   final device. If hardware preparation fails, the existing WARP window
   restores normal materials. If the adapter cannot present to the window,
   the renderer falls back to WARP. The window thread handles device loss.

This trades extra CPU time and a short-lived increase in private memory
for an earlier interactive frame. Temporary animations target at most
60 Hz during activity and 30 Hz at idle. Input can pre-empt an animation
wait. A driver call already in progress can still stall a frame.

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

Build with `YADA_INTERACTIVE_TESTS=ON` and FFmpeg available to generate
signals. Run the following command in the build directory.

```powershell
ctest -R "^(startup_graphics|startup_resume|library|audio|codec|stream)$" --output-on-failure -V
```

`startup_graphics` draws before hardware preparation, resizes while the
worker runs, and checks the latest cover pixels and material style across
the handoff. It also exercises cancellation, software fallback, forced WARP
and device recovery.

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

- `firstPresentMs` measures the first submitted frame. It excludes process
  creation and does not measure when a physical display scans out the image.
- `playButtonMs` measures the first frame with an enabled Play control.
- `resumeReadMs`, `indexReadyMs` and `libraryPresentMs` separate the small
  selection read, completion of indexing, and display of the full library.
- `graphicsReadyMs` records initial rendering setup. `hardwarePreparedMs`
  records when the worker finished preparing a GPU. `deviceReadyMs` reports
  when the final renderer was attached, including later device recoveries.
  It can remain zero if the player closes before the switch.
- `graphicsHandoffMs` is the interval on the window thread for replacing
  the temporary renderer and drawing the next frame. Time spent waiting for
  a gesture to finish is excluded. `software` describes the renderer at exit.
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
Time external window visibility from CreateProcess to IsWindowVisible for
the new process's main window. That can precede the first paint. Measure
UI Automation readiness separately, since finding the enabled Play button
includes cross-process calls. A WM_NULL probe reports message-loop delays
and cannot measure the time to draw a response to a click.
Compare process CPU time and private working set at Play availability, then
again at a fixed time after launch. Record total working set (including
shared pages) and private commit separately. Sample through a long series
of track changes with distinct covers to check whether memory stabilizes.
Report cold network playback separately from local playback and from Play
after a short wait. A zero startup event indicates that it was never observed.

## References

The startup order follows [Microsoft's guidance on time to interaction](https://learn.microsoft.com/en-us/windows/apps/develop/performance/app-startup-performance)
and [SQLite's indexed lookup model](https://www.sqlite.org/queryplanner.html).
The audio estimate is based on the [WASAPI endpoint buffer](https://learn.microsoft.com/en-us/windows/win32/coreaudio/stream-management).
