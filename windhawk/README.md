# YadaMusic Taskbar Now Playing

Experimental Windows 11 x64 integration for desktop Full and Lite. The app and bridge are built separately. The toggle is off by default. Requires [YadaMusic 2.5.1 or later](https://github.com/IKurokami/YadaMusic/releases/latest).

## Set up the player

1. On a [supported Windows 11 x64 build](#compatibility-and-limits), open [Windhawk](https://windhawk.net/) **2.0 beta 1 or newer**. In **Settings**, turn on **Show external mods**.
2. In **Explore**, search for **YadaMusic Taskbar Now Playing** by **IKurokami**. This [external listing is awaiting review](https://github.com/ramensoftware/windhawk-mods/pull/9392#issuecomment-8146874327). Check the [source](https://raw.githubusercontent.com/IKurokami/windhawk-mods/90997d782794e30bf705f3c89ec1d8ad8543197b/mods/yadamusic-taskbar.wh.cpp) before you install it. Enable only one copy. If you already run local mod **0.2.1**, you can keep it.
3. In YadaMusic Full or Lite, enable **Settings → General → Startup and closing → Taskbar Now Playing**. Start a song. The first connection can take up to 30 seconds.
4. Hover over the cover near the system tray to open Now Playing. Click the microphone to show lyrics or the cover to open the app. Right-click anywhere on the compact player and choose **Exit** to quit. Click outside the menu to dismiss it.

The mod reserves space in the taskbar. YadaMusic draws the controls. Turning off the setting, quitting the player or disabling the mod releases that space. If you use tray mode, the tray icon remains available until the slot appears.

### Manual installation

If the listing is missing or you use an older Windhawk version, choose **Create a New Mod**. Replace the entire template with the [standalone source for 0.2.1](https://raw.githubusercontent.com/IKurokami/windhawk-mods/90997d782794e30bf705f3c89ec1d8ad8543197b/mods/yadamusic-taskbar.wh.cpp) or your generated file `out/shell/yadamusic-taskbar.wh.cpp`. Choose **Compile Mod**, enable the mod and follow steps 3 and 4 above. To upgrade a local copy, replace its source and recompile. Disable the local copy before switching to the catalog version. Version 0.2.1 waits for the taskbar to load after sign-in or an Explorer restart.

### Using the panel

Hover over the cover for 210 ms. Move into the panel to seek, adjust volume, swipe the cover, like the song, shuffle, repeat or open Up next. Click **Follow** to resume scrolling after browsing lyrics. Vertical and narrow slots hide the song title. To reopen a closing panel, move the pointer out and back in once the animation ends.

### Troubleshooting

If the switch says **Waiting for the YadaMusic Windhawk mod**, check the mod compilation log, the Windows build, the filename `YadaMusic.exe`, and that only one player is connected in the session. **Waiting for a compatible taskbar layout** indicates that the handshake succeeded but a visible slot hasn't been reported. **Taskbar surface unavailable** means the graphics or connection worker failed and is retrying. Please report the Windows build, status, taskbar orientation, scaling and Windhawk log if this happens. Never copy the DLL into Explorer manually.

<p align="center">
  <a href="../media/v251-bottom.png"><img src="../media/v251-bottom.png" width="557" alt="Compact controls and track details on the bottom taskbar"></a>
</p>
<p align="center">
  <a href="../media/v251-bottom-open.png"><img src="../media/v251-bottom-open.png" width="40%" alt="Now Playing above the bottom taskbar"></a>
  <a href="../media/v251-side-open.png"><img src="../media/v251-side-open.png" width="42%" alt="Now Playing along the right edge of the desktop"></a>
  <a href="../media/v251-side.png"><img src="../media/v251-side.png" width="8%" alt="Artwork and playback buttons on the vertical taskbar"></a>
</p>

*Windows desktop screenshots captured during playback of “gọi tên em” by Thái Đinh.*

## Build and test

Use the [normal desktop build](../README.md#build-from-source). Both editions compile the client in `src/taskbar`. For the bridge, run from the repository root in PowerShell 7 with an installed x64 Windhawk toolchain.

```powershell
.\windhawk\build.ps1
.\windhawk\test.cmd
```

`build.ps1 -SourceOnly` just assembles the source. For a catalog submission, pass `-FormatStyle path/to/windhawk-mods/.clang-format` to format the standalone source with clang-format before compilation. Pass `-Windhawk` for a nonstandard installation or `-OutDir` for another output directory. The DLL is a link check against the installed Windhawk engine. The build script makes no registry or Explorer changes. Use the standalone source in Windhawk's editor. Rebuild it whenever the shared protocol, slot host or mod changes.

The tests require an x64 MSVC developer shell or VS 2022 Build Tools and the Windows SDK with C++/WinRT. They run on an isolated pipe and a private, hidden XAML island. They use the real compositor, including a cross-process swap chain. No changes to the user's taskbar are required.

### Hidden rendering comparison

Set the environment variable `YADAMUSIC_TASKBAR_SNAPSHOT` to an existing, writable test directory. Run the desktop binary in an isolated profile with `--snapshot <directory>/reference.png --size 1295x814 --dpi 96 --dark --page library --track 1 --mute --profile <directory>/profile <music-directory>`. Use a local track with embedded artwork. The app captures the opening, resting and queue states on all four edges in hidden composition targets. Creating a `motion` subdirectory first also saves a 60 Hz bottom-edge sequence. Clear the variable after the test.

Run `./tests/taskbar-frames.ps1 -Directory <directory>` to check opacity falloff, direction and the sampled color difference from the main player. The comparison samples the shared transport keys. The glass background has its own alpha checks. The queue image is produced only after a mouse move, button down and button up on the rendered grip. A zero in each *-backdrop.txt verifies that Windows accepted the composition graph. Snapshots contain the player layer only and never record the desktop. Repeat with `--light` for the light palette. These checks do not verify pointer routing or timing in a running Explorer session.

## Owners and lifetime

* **YadaMusic** publishes immutable song snapshots using the existing Windows media artwork pipeline. One worker owns the D3D11 device, Direct2D/DirectWrite rendering, WIC cover decode and one DXGI swap chain per active slot. Drawing occurs on a track, artwork, play-state, size or appearance change. A position-only update does not repaint. Transport commands return to the main app's media handlers, including listening rooms.
* **Startup** checks for the tray module at initialization and again after Windhawk activates its hooks. If the module is absent, a Windhawk load notification signals an event for the worker. The worker waits for that event or shutdown, without a time limit. Symbol resolution happens outside the notification callback. Only a process with a compatible tray module starts the pipe server.
* **Windhawk** resolves one typed SystemTrayFrame measure symbol. The hook returns the original result and defers changes to a message-only window on the XAML thread. A stack gets a first child. A grid with explicit tracks gets a separate Auto row or column. Existing indexes, tray icon sizes, task buttons, overflow handlers and system settings are left intact. The mod measures the existing tray and limits the player to the available space. A detected sibling overlap or unsupported layout releases the view. Theme, layout, root and pointer notifications are event-driven. Teardown revokes events and removes the exact objects owned by the mod.
* **Composition** uses a [DirectComposition surface handle](https://learn.microsoft.com/en-us/windows/win32/api/dcomp/nf-dcomp-dcompositioncreatesurfacehandle) bound to a clipped sprite via [ICompositorInterop](https://learn.microsoft.com/en-us/windows/win32/api/windows.ui.composition.interop/nf-windows-ui-composition-interop-icompositorinterop-createcompositionsurfaceforhandle). The app obtains a write handle from the verified shell process. The visual is a child of the taskbar, so shell movement, clipping, z-order, auto-hide and desktop visibility are inherited. The compact player stays inside the reserved slot. For the reveal, a borderless non-activating YadaMusic surface abuts the taskbar inside the monitor work area. The app UI thread uses its existing Direct2D device, shared image cache and App::player renderer. The panel owns its hit targets, gestures, queue scroll and lyrics scroll. A fixed opacity mask fades into the taskbar as the player slides beneath it. Only the two outside corners are rounded. No frames pass through IPC.
* **Desktop glass** uses Windows Composition with DWMWA_USE_HOSTBACKDROPBRUSH. The compositor clips live desktop content to the player alpha using a source-in composite. The app shader adds cover color, highlight, pointer response and rim refraction. The panel stays topmost without taking keyboard focus. High Contrast and disabled Liquid Glass use solid materials. If the host backdrop is unavailable the app retains its tinted shader and the DirectComposition presentation path. Protected surfaces and secure desktops are outside the scope of this feature.
* **Expansion and collapse** use one reversible spring. The cover, title, artist and each transport key travel between their actual positions in the slot and the player. Only the portion of each element still intersecting the slot is drawn by the compact player. Its worker receives physical rectangles inside YadaMusic. Other monitors are unaffected. Once open, the slot stays reserved and transparent, with no playback hit targets. Leaving it reserved keeps neighboring icons stationary. Narrow and vertical bars have no labels to transfer, so the labels appear inside the player. The leave timer checks the pointer against the panel footprint before dismissing it.
* A stop event cancels pending pipe operations. Disconnect invalidates queued messages and posts removal to each UI thread. A new connection creates a fresh generation. The app retries with exponential backoff from 0.5 to 30 seconds and wakes on TaskbarCreated. When the server first listens, it sends the registered YadaMusic.NowPlaying.Ready.v1 wake-up to the player's top-level windows. This only interrupts the retry delay. The client still verifies the pipe peer. Windhawk owns the lifecycle of hooks when Explorer restarts.
* When the saved setting is on, connection starts during preference restoration, before library indexing completes. If the pipe works but the first visible slot never arrives, the app renews the reservation up to three times after successive delays of 1.8, 3.6 and 7.2 seconds. A visible layout cancels this timer. A temporary hide after a successful presentation leaves the slot intact.
* Hover is rendered in YadaMusic. A 145 ms ease-out transition starts from the current intensity of each region, including when reversing direction. A short leave delay lets the pointer cross from the compact player into the panel. The spring retains velocity on reversal. The panel uses the existing Cadence scheduler for the target display during motion and input, targeting 30 Hz for steady playback. It releases its composition resources after closing. Windows and app reduced-motion preferences are respected. Touch input keeps its existing tap behavior.

## Wire protocol v1

One local, message-mode pipe per Windows session, named `\\.\pipe\YadaMusic.NowPlaying.v1.<session>`. The server requires a first instance, rejects remote clients, and restricts access to the shell user's SID. Both ends check the process SID and session. The app verifies the server PID against GetShellWindow. The mod checks the client image basename. This is a same-user boundary. The filename check provides no publisher authentication. No file paths, media data, pointers or arbitrary commands are accepted over IPC.

Each little-endian message is exactly 48 bytes. The shared definition and bounds checks live in [protocol.h](../src/taskbar/protocol.h). Fields in order are magic `YMTB` (u32), revision and opcode (u16 each), flags, slot, serial, width, height and DPI (u32), x and y (i32), and surface handle value (u64). The handle is meaningful only in the verified server process. Unused fields are zero.

| Flow | Meaning |
| --- | --- |
| Hello → Welcome | Capability bits for surface, pointer, dynamic sizing, multiple roots and style. The bridge requires the original v1 feature set and returns the intersection. HoverInput (bit 5) is optional. |
| Create / Resize → | Preferred long dimension in DIPs, 64–512. The shell can allocate less or decline. |
| ← Layout | Slot 1–16 and generation, physical size and screen position, DPI, surface, visibility, orientation, theme and high contrast. Coalesced per slot. |
| ← Tap | Slot and generation, local physical x/y and optional secondary-click flag. The app checks bounds and interprets buttons. |
| ← Hover | Opcode 11. Negotiated only. Local physical x/y with zero flags, or Leave (bit 5) and zero coordinates for exit or cancellation. The queue coalesces moves per slot independently of layout and taps. |
| Destroy → / ← Removed | Release all slots or retire one generation when a root disappears. Disconnect also releases all slots. |
| Ping ↔ Pong | Five-second heartbeat. A silent connection expires after 16 seconds, checked at heartbeat intervals. Writes have a 1.5-second deadline. |

The worker performs overlapped I/O. The bounded 64-record outgoing queue reserves capacity for the latest layout per root. Broken pipes, invalid sizes or protocol versions and invalid state transitions close the connection.

## Compatibility and limits

Windows 11 x64 builds 22621, 22631, 26100, 26200 and 26300 are candidates. Other builds are declined. Symbol availability and the XAML structure are additional gates. The host must expose SystemTrayFrame in SystemTray.dll or Taskbar.View.dll and a compatible SystemTrayFrameGrid. A replacement taskbar or third-party vertical layout that removes this structure cannot host the player. The shell controls alignment and overflow. Each observed root uses its own DPI and orientation. Only one YadaMusic instance can occupy the bridge per session.

Development checks on build 26300.10253 with Windhawk 1.7.3 cover compilation, wire validation, cancellation, graphics and hidden XAML layouts. The screenshots document bottom and right taskbars during playback on one Windows desktop. Broader live Explorer validation is still required. Test left and center alignment, both horizontal edges, vertical edges, tray overflow under load, other Windhawk mods, mixed-DPI monitors, hot-plug, auto-hide, exclusive fullscreen, desktop switching, shell restart, client crash and mod disable. Verify that no icons overlap and that removing the player restores the original layout on each monitor. There is no claim of production qualification on these builds.

## References and licensing

The integration uses the project's [GPLv3 license](../LICENSE). [Windhawk](https://github.com/ramensoftware/windhawk) provides mod loading and symbol resolution. The [Windhawk mod collection](https://github.com/ramensoftware/windhawk-mods) and [Vertical Taskbar](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-vertical.wh.cpp) were consulted for Windows symbol names and layout conventions. [TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor) was reviewed as a design reference. No third-party mod implementation, TrafficMonitor code, artwork or engine binaries are bundled.
