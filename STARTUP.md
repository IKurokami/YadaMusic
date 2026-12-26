# Starting YadaMusic and resuming playback

The first frame draws live controls. When a valid queue entry is already
available, the player shows the previous song and saved position. A slow
profile can fill them in later. Library size, cover downloads, lyrics, account
results and the online Home feed do not gate the first frame.

See the [Windows measurements and decisions](STARTUP_RESULTS.md) for the
paired comparison, stage timings, failures and remaining stalls.

## Startup order

1. The file worker opens SQLite and looks up the selected queue slot, song,
   credits, saved settings and pinned mix. The query skips the bookmark range
   and the serialized shuffle order. An implicit queue can use the last saved
   track ID. Account restoration starts separately after the first frame.
2. The window draws the actual controls with WARP and the existing solid
   material style. This avoids running the refraction shader on the CPU.
   After that frame, a worker creates the hardware device, drawing context and glass shaders.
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

## Interactive launch path

```mermaid
flowchart LR
    Start["QPC before CreateProcessW"] --> Loader["PE, imports, TLS, CRT"] --> Main["wWinMain and WinRT STA"]
    Main --> Win["Class, HWND, input, local state"]
    Main --> Fonts["Shell worker builds a private DirectWrite collection"]
    Fonts --> Edit["Preload RichEdit module"]
    Win --> Resume["File worker reads SQLite resume state"]
    Win --> Target["WARP, D2D context, HWND target"]
    Target --> State["Adopt completed resources and settings"]
    Fonts -. ready or local fallback .-> State
    Resume -. if ready .-> State
    State --> Draw["Live chrome, selected page, player, hit targets"]
    Draw --> Present["EndDraw and Present"]
    Present --> Desktop["DWM desktop pixels"]
    Present --> Pump["TSF and Win32 input pump"]
    Edit -. optional .-> Pump
    Pump --> User["Focus native editor, accept text, navigate"]
    User --> Feedback["Submit response and observe changed pixels"]
    Resume --> Index["Build index on file worker after startup drain"]
    Index --> Queue["Replay pending playback and scrolling"]
    Pump --> Queue
    Pump --> Account["Restore account on demand or after first frame"]
    Pump --> Worker["Prepare D3D, shaders and D2D on hardware worker"]
    Worker --> Test["Validate offscreen render and device status"]
    Test --> Quiet["Wait for input and gesture safety"]
    Quiet --> Switch["Attach swap chain, redraw at current size"]
    Pump --> Later["Artwork, device monitor, unlock events and cache"]
```

The window can process a search or change pages before the index arrives. A late resume never reinstalls the initial page or search text. The queue retains pending Next, Previous and Play operations in order. Each pump can apply one queued transport command. Wheel deltas on a loading list are consumed once the list has bounds. Changing destination clears that pending motion. Win32 still owns focus, capture and TSF composition.

The worker builds only the UI collection, including both icon faces and any configured custom font. It publishes with release/acquire ordering. The window never joins it to draw. If preparation misses the renderer deadline, the window builds an independent collection. Lyric faces remain lazy. A production GPU switch retains DirectWrite layouts and clears factory-bound geometry. The private hardware factory, context and brushes transfer only after their last worker use. DXGI still requires retiring the previous flip chain before binding a replacement to the same HWND. The offscreen check can reject a bad device but cannot guarantee a successful first window Present.

### Scheduling

| Priority | Work admitted |
|---|---|
| P0 | Native input in TSF order, including text composition and pointer capture |
| P1 | Due UI frames, hit testing, animation and visual feedback |
| P2 | Explicit playback and navigation, ordered transport replay, account-dependent actions |
| P3 | One hardware worker with cancellation and an input quiet period |
| P4 | Visible covers, with startup requests metered one per scheduling phase |
| P5 | Endpoint monitor, session notification, cache maintenance and speculative playback preparation |

This is cooperative scheduling. Each wake handles messages, a due frame and bounded mailbox work. A 1 ms mailbox budget is checked between callbacks, with an input check between jobs. A 2 ms service deadline uses the same Win32 event wait, with a 35 ms grace period for the driver. Existing long D2D, driver, RichEdit and COM calls remain indivisible. Worker priorities use the normal Windows scheduler. The program creates no resident helper.

### Measurements from outside the process

Use a 64-bit Python 3.11+ interpreter with Pillow on an unlocked Windows desktop. Configure Release builds with `YADA_INTERACTIVE_TESTS=ON`. Select `YADA_LYRIC_EFFECTS=ON` for Full and `OFF` for Lite. Run on an unobstructed display with room for the default 1330 by 858 DIP layout. Pixel checks were designed for the wide light-theme layout. Each launch uses a temporary profile and 96 generated SQLite records. It needs no real tracks, credentials, clipboard or system-wide key injection. It raises only the newly created window for pixel sampling. Use an idle test desktop.

```powershell
py tests/startup_probe.py out/startup-lite/bin/YadaMusic.exe --count 30 --duration 1600 --out lite.jsonl
py tests/startup_probe.py out/startup-full/bin/YadaMusic.exe --count 30 --duration 1600 --out full.jsonl
py tests/startup_probe.py out/startup-lite/bin/YadaMusic.exe --scenario locked --count 1
py tests/startup_probe.py out/startup-lite/bin/YadaMusic.exe --lead queue --count 5
py tests/startup_probe.py out/startup-lite/bin/YadaMusic.exe --feedback --count 5
py tests/startup_probe.py out/startup-lite/bin/YadaMusic.exe --handoff --count 30 --duration 2200 --out handoff.jsonl
py tests/startup_summary.py lite.jsonl full.jsonl handoff.jsonl --detail lite full --csv timings.csv
```

The probe starts QPC immediately before the Windows CreateProcess call. It records the return separately. On seeing the new visible HWND, it posts a real down/up pair to the existing search hit target. It waits for native focus, posts six WM_CHAR messages to that child and verifies the complete string with WM_GETTEXT. This measures the application's Win32 message path. It excludes physical keyboard, mouse and HID latency. The native `input` test covers the editor and composition path separately. No click is retried by default. A legacy recovery run can explicitly pass `--retry-ms 64`. Retries make that trial fail the one-click assertion even when an eventual retry succeeds.

`--report` contains raw QPC counts. The probe subtracts its process origin. `focus` requires GetFocus on the bound edit. `text` records the first changed query. `textFrame`, `navFrame`, `scrollFrame` and `hardware` require successful window submission. `scrollFrame` also requires a positive scroll offset. `framePixels` and `textPixels` are sampled desktop observations. The first matches the actual wordmark and the second matches the typed glyph region against the final verified sample. These include compositor and polling delay. They cannot establish panel scanout, detect every transient flash, or prove that every element is complete. Samples are kept in memory only.

For an interleaved comparison pass `--control path/to/control.exe --out series.jsonl`. An optional `--idle-ms 2500` samples the process again after the normal observation period. Use `--duration 2500` or longer to let scrolling and promotion finish. The idle CPU percentage is relative to one logical core and includes any late work. The launcher alternates candidate and control order and writes the latter to `series-control.jsonl`. Each executable has its own temporary profile. Inspect both output files for failed controls. Regression thresholds apply to the candidate.

The normal trial observes the editor for 150 ms, then posts Escape and Q, then a wheel event after 48 ms. Absolute times for later actions include this dwell. Use their individual intervals or `--lead queue` to send Q and the wheel first. `--feedback` isolates the title and row text pixels with a 740 ms settling interval before scrolling. It rejects movement smaller than the preceding background noise. `--handoff` sweeps extra Unicode characters across the expected handoff, checks the complete string after each, and classifies them by the actual switch timestamps. These measured round trips include message and verification overhead. Empty event counts, retries and failures must be reported. `--max-focus-p95` and `--max-pixels-p95` enable machine-specific gates.

Use `--scenario locked` to hold an exclusive SQLite lock for at least 550 ms and until verified typing, capped at 1.5 seconds. Add `--transport` to issue Next, Next, Previous and Pause before focus, then check the persisted track, slot and queue against a silent WAV fixture. The test requires accepted input before hydration and eventual scrolling. `cpu` starts up to eight temporary busy processes. `memory` touches 768 MiB only if at least 2304 MiB is available. `offline` makes the application's WinHTTP and catalog transports return failures without changing the machine network. `fresh-image` uses unbuffered copies of the executable and packaged DLLs under a new name. This is a file-cache proxy. A real cold trial needs a controlled reboot between launches. Do not flush OS caches, stop protection services or mix debugger/ETW diagnostics with comparative timing samples.

### Renderer and loader controls

| Control | Implementation |
|---|---|
| `--renderer warp` | Production temporary WARP device, existing Canvas, solid materials. Full glass on promotion or permanent WARP fallback. |
| `--renderer d2d` | Experimental Direct2D software HWND target. The system may internally load WARP. |
| `--renderer dib` | Experimental top-down persistent BGRA DIB and BitBlt. DirectWrite glyph outlines and D2D paths feed the same Canvas commands through GDI+. Cached outlines, premultiplied blending and x64 SSE2 clears. |
| `--renderer hardware` | Synchronous direct hardware control with software recovery. |
| `--gpu before/during/after/idle` | Start hardware before the CPU renderer, before drawing, just after first presentation, or with a 35 ms scheduling delay (default). |
| `--sync-fonts` | Compare synchronous font collection creation using the same font files. |

For D2D and DIB use a separate build configured with `-DYADA_BOOTSTRAP_EXPERIMENTS=ON`. The default disables those targets. The probe rejects a mismatched renderer and flags a DIB launch that loaded D3D11 or WARP before promotion. The DIB experiment approximates group opacity, color glyphs, highlight effects and some animated clipping. Unsupported views request a full renderer. This path does not meet production visual parity. The disabled-by-default paths are diagnostic controls only.

```powershell
py tests/startup_images.py out/startup-lite/bin/YadaMusic.exe --out images.json
./tests/startup_trace.ps1 -Exe out/startup-lite/bin/YadaMusic.exe -Directory trace-1 -PresentMon C:\Tools\PresentMon.exe
```

The image diagnostic uses a separate isolated hidden child under Windows debug events. It records the executable, DLL notifications and initial loader breakpoint. Its timestamps include debugger overhead. For kernel timing run the second command from a Visual Studio developer shell with trace permissions. It writes dumpbin output if available, starts a uniquely named WPR GeneralProfile and stops only its own successful session. PresentMon is optional. In WPA filter by the PID from JSONL, correlate image loads, thread waits, faulting pages, file reads and CPU stacks with QPC and PresentMon. Separate the worker's composition chain from the HWND chain. QPC alone cannot isolate import fixups, TLS, individual DLL costs or GPU utilization. The CRT markers surround the compiler initializer range and leave Microsoft's normal entry point intact.

### Architecture decisions

* The indexed, asynchronous SQLite resume read remains authoritative. It tolerates delayed access and preserves the partial-close guard. Per-song lyric preferences are parsed on the file worker. A second memory-mapped snapshot would need invalidation across SQLite WAL commits, migration and external writes. A measurable read on the interaction dependency path would be needed to justify that consistency cost.
* Use MSVC [delay imports](https://learn.microsoft.com/en-us/cpp/build/reference/linker-support-for-delay-loaded-dlls?view=msvc-170) for FFmpeg, Media Foundation, networking, WTS and D3D11. The decoder checks its executable-local SDK on demand. DXGI is reached through COM interfaces. DirectComposition and WebView2 have no separately removable eager import here. Keep DirectWrite and D2D available for the first real render. The linked Rust library has no separate process startup. Provider construction and account work are distinct.
* Keep the previous Release optimization policy. Whole-program optimization, PGO training and section ordering need controlled build and page-fault comparisons. They have no measured win here.

### BloodQL comparison

[BloodQL's launcher](https://github.com/UrosNikolic/bloodql/blob/b3845edd4eaf356421940c3dfc308e9d3e02008f/tools/measure.py#L217-L270) times from launching the process to a Wayland surface commit with an attached buffer. Its [startup trials](https://github.com/UrosNikolic/bloodql/blob/b3845edd4eaf356421940c3dfc308e9d3e02008f/tools/measure.py#L9570-L9622) include 30 quiet launches, 20 file-eviction runs and 60 under load. Missing frames cost 5000 ms. [Blood's Wayland implementation](https://github.com/anomalyco/blood/blob/f4abc7c2642ddc6bb58c847d211d27b9b310fccb/pkg/ui/linux/wayland_linux.c) creates a GPU context. The [published 29 ms median and 47 ms maximum](https://github.com/UrosNikolic/bloodql/blob/b3845edd4eaf356421940c3dfc308e9d3e02008f/docs/SPEED.md) describe a Linux first-picture benchmark. Use them as context only. Here the interaction probe observes native focus, actual input and compositor-visible feedback separately.

## Regression check

Build with `YADA_INTERACTIVE_TESTS=ON` and FFmpeg available to generate
signals. Run the following command in the build directory.

```powershell
ctest -R "^(input|startup_locked_input|startup_graphics|startup_resume|desktop_prime_cancel|desktop_responsiveness|library|audio|codec|stream)$" --output-on-failure -V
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

- `interactiveMs` is a historical frame-readiness marker. Use the QPC focus, text and pixel measurements for user interaction.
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
