# YadaMusic changelog

## Windows v2.8.1 · January 1, 2027

[Full Setup](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.1/YadaMusic-Full-2.8.1-Setup.exe) · [Lite Setup](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.1/YadaMusic-Lite-2.8.1-Setup.exe) · [Full ZIP](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.1/YadaMusic-Full.zip) · [Lite ZIP](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.1/YadaMusic-Lite.zip) · [SHA-256](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.1/SHA256SUMS-Windows.txt)

- **Catalog loading** appears in a floating status above the player. YouTube Music and Spotify share one indicator, keeping results, controls and scroll position in place during refresh. Reduce motion suppresses the spin and completion animation.
- **[Plugin Store](plugins/README.md)** lists 11 signed, on-demand downloads on Full and nine on Lite. Review the package before confirming, disable it without another download, roll back one version offline or uninstall it with its private settings, sessions and data. A locked file is retried later.
- **[Spotify 0.5.0](plugins/native/native-spotify)** adds an optional catalog. Playback still uses local files or YouTube Music matches. Use Open in Spotify for playback through Spotify.
- **Plugin development** adds a [catalog service API](plugins/API.md) and reviewed packages with source archives and offline kits.
- **Performance Studio setup** ships the scripts in Full. Install the optional Python environment and six model files with `.\studio\prepare-performance.ps1`.
- **Manual decks on Full** gain Voice, Drums, Bass and Music faders, solo, mute, swaps, tone, echo, sidechain and vocal chop. Prepare local files on demand with HTDemucs or HTDemucs FT. Reuse cached stems and beat analysis on subsequent takes.
- **Live performance** adds eight slices, roll, backspin, brake, echo, gate and slip jog. Beat This! supplies beat and downbeat markers. Key estimates, Camelot labels and suggested energy changes help plan transitions.
- **Recording and export** save the stereo master and deck movements. Reopen takes, trim, remove one interior segment and export WAV, FLAC or a rendered two-deck MP4 from the [manual controls](docs/PerformanceStudio.md).
- **Resource use** keeps separation and encoding outside the player process. A bounded queue moves recording writes off the audio callback. Video rendering reads automation incrementally.

## Windows v2.8.0 · December 31, 2026

[Full Setup](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.0/YadaMusic-Full-2.8.0-Setup.exe) · [Lite Setup](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.0/YadaMusic-Lite-2.8.0-Setup.exe) · [Full ZIP](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.0/YadaMusic-Full.zip) · [Lite ZIP](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.0/YadaMusic-Lite.zip) · [SHA-256](https://github.com/IKurokami/YadaMusic/releases/download/v2.8.0/SHA256SUMS-Windows.txt)

### Artist pages and Mini Player

- Drag a song onto the turntable to play it. The player returns the previous record to its sleeve, shows artwork on the new label and lets you drag the tonearm to seek. The artist header fades fully as you scroll.
- Open Mini Player with **Ctrl+Shift+P**. Set a sleep timer, search the local library and reorder upcoming songs inside the window. Lyrics stay above playback controls and highlight each word when word timing is available. Both layouts hide the volume slider while lyrics are open.

### Three optional plugins for Full and Lite

Open **Plugins → Discover** and choose **Get**. The three new plugins are included in the Windows packages.

- **Yada Remote 1.2.0** pairs a phone browser on a trusted LAN. Search the PC library or YouTube Music, add songs, drag to reorder, remove an entry or play it now. Swipe the cover to change tracks and tap timed lyrics to seek. Playback stays on the PC.
- **Yada Scrobbler 1.1.0** keeps a local listening journal. Sync new plays to Last.fm with your own API credentials or connect ListenBrainz.
- **Yada Visualizer 1.0.0** offers separate effects for Listen Together and Karaoke. Karaoke requires Full.

### Plugin development

Create, edit, run and install Lua or C++ projects in [Plugin Studio](plugins/STUDIO.md). The [live SDK](plugins/sdk/LIVE.md) adds access to live audio, room artwork, playback and deck controls. C++ builds require an x64 toolchain.

![Artist page in guest mode](media/v280-artist.png)
![Plugin Store](media/v280-plugins.png)

## Windows v2.7.1 · December 30, 2026

[Full Setup](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.1/YadaMusic-Full-2.7.1-Setup.exe) · [Lite Setup](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.1/YadaMusic-Lite-2.7.1-Setup.exe) · [Full ZIP](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.1/YadaMusic-Full.zip) · [Lite ZIP](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.1/YadaMusic-Lite.zip) · [SHA-256](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.1/SHA256SUMS-Windows.txt)

### What changed

- **Home** fits more Quick picks in Material 3 Expressive. Changing density keeps the current view and scroll position.
- **Now playing** connects the artwork to Up next when you swipe. The queue uses grouped tracks and keeps Settings clear of the list. Taskbar Now Playing follows the desktop queue state.
- **Apple Lyrics** shows the next songs directly on the background when no lyrics are available. Text controls and lyric sources share one settings panel.
- **Folders and library** reuse visible artwork when closing a preview, remember the scroll position and reduce repeated work in grouping, ordering, search and drawing.
- **Plugins** gain connected transitions, animated Material controls and sidebar selection. YouTube Comments 1.1.0 adds author photos, sorting and inline replies. Open **Plugins → Refresh → Updates** to update it separately.
- **For plugin authors** the native panel API adds tabs, posts, palette queries and drawing regions without changing ABI 1. See [panel UI 2](plugins/PANEL-UI.md).

### Windows measurements

Three warm starts on one Windows 11 PC. Median private RAM was **34.34 MiB** with a window and Taskbar off. In the tray it was **2.85 MiB** with Taskbar off and **15.56 MiB** with a live Windhawk connection. [Player comparison and raw samples](docs/benchmarks/v2.7.1/README.md).

An intact 2.7.0 installation can update just the signed manifest and compressed player. Calculated transfer sizes are 19.1 MiB for Full and 7.0 MiB for Lite, excluding protocol overhead.

## Windows v2.7.0 · December 29, 2026

[Full Setup](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.0/YadaMusic-Full-2.7.0-Setup.exe) · [Lite Setup](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.0/YadaMusic-Lite-2.7.0-Setup.exe) · [Full ZIP](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.0/YadaMusic-Full.zip) · [Lite ZIP](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.0/YadaMusic-Lite.zip) · [SHA-256](https://github.com/IKurokami/YadaMusic/releases/download/v2.7.0/SHA256SUMS-Windows.txt)

**Upgrading from 2.6.0?** On Full, open **Plugins → osu → Get** and confirm installation to bring back the osu! sidebar, library scanning and Pulse. The new C++ reader works without the former .NET scanner. Your local beatmaps stay in place.

### Plugin Store

- Browse **Plugins** from the sidebar or press **Ctrl + Shift + P**. Review permissions, documentation, source files and settings before you install. The Store follows the Apple Music and Material 3 Expressive layouts.
- Refresh to check GitHub for new plugins. Install only the ones you choose. In **Installed**, disable, update, roll back or remove them. Use `YadaMusic.exe --safe-mode --plugins` to recover if startup fails.
- [YouTube Comments](plugins/native/native-youtube-comments) follows the current YouTube Music video ID. Read public replies, switch between Top and Newest and load more comments. Some recordings have no public discussion.
- [Discord Rich Presence](plugins/native/native-discord) can show the current song, artwork, time and a listening link on Discord Desktop. Sharing and inclusion of local music both start off. Enable **Share activity** in the plugin settings.
- Full adds [osu](plugins/native/native-osu) for local stable and lazer collections and [B-2 Spirit](plugins/entries/b2-spirit) for pointer flight, scroll rolls, click effects and a connected refresh animation. Both social plugins work in Full and Lite.
- [Individual offline kits](https://github.com/IKurokami/YadaMusic/tree/plugin-store) are available separately. The manifest and gzip assets on the Windows release serve the automatic updater.

### Player changes since 2.6.0

- Apple Music now uses consistent shapes for Explore, Radio, artists, library, statistics, settings, Remix, dialogs and loading states. A shared crop for Home covers and captions closes gaps at fractional display scaling.
- Playback-only redraws on high-refresh displays follow the display cadence. Active gestures and live visuals retain their own timing. The renderer can sleep while the display is off or the session is locked.
- Taskbar Now Playing reuses text layouts and stops scheduling unnecessary redraws when paused. Navigation and artwork handling release stale resources during long sessions.

### For developers

- [Start with a plugin](plugins/DESIGN.md). API 3 supports multi-file Lua, settings, artwork, commands, overlays and music sources. The signed Windows x64 C++ SDK exposes a versioned ABI, UI selectors, title bar slots, panels and background work.
- Community Lua submissions use pull requests, validation and manual maintainer review. Native packages require separate review and signing. Windows checks cover the plugin SDK and updater. Full and Lite player builds are available from Actions.

This release combines the 2.6.1 through 2.6.5 development builds. The last public Windows release was 2.6.0.

## Windows v2.6.0 · December 29, 2026

[Download Full or Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.6.0) · [Player guide](https://yadamusic.pages.dev/guide) · [Apple Music layout](media/v260-home.png) · [Setup](media/v260-layout.png)

- **Two layouts** · Apple Music is the default when no layout is saved. Browse full-height pages with a library sidebar, Mac-style window controls and a floating player. Switch back to Material 3 Expressive in **Settings → Themes**. This is a visual layout for YadaMusic and does not connect to Apple’s streaming service.
- **Interactive Setup** · Try a layout for 1.5 seconds before the drawer returns. Choose light, dark or system colours and adjust motion independently. Settings now groups controls into seven tabs.
- **Library and sharing** · Hover over a folder to fan out its covers. Right-click or hold to browse a scrollable preview. Track menus now offer **Copy link**.
- **Navigation and playback** · Radio responds to Focused, Balanced and Discovery. Recent pages, refresh previews and taskbar controls follow the layout. Back history is bounded, and pressing Settings again closes it.
- **Windows updates** · With automatic updates enabled, installed copies check on launch, when reopened from the tray and every six hours while running. Use **Settings → About → Restart to update** when ready. Portable copies update manually.

## Windows v2.5.3 · December 28, 2026

[Download Full or Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.5.3) · [Setup preview](media/v253-setup.png) · [Recent pages](media/v253-recent.png)

- **Setup** · Preview the actual player in Light and Dark on the welcome screen. Choose **System** to follow the Windows app theme, or pick a fixed appearance. The previews work offline.
- **Motion** · Turn off **Reduce motion** in Setup or **Settings → General** to keep YadaMusic animations on even when Windows animation effects are off. The choice applies to the player and taskbar panel and survives a restart. Until you choose, YadaMusic follows Windows.
- **Recent pages** · Open Recent with **Ctrl+M**. Previews use the shape of each page and leave less empty space between windows. Short lists stay short. Arrow keys follow the layout, and the remaining pages move into place when you close one. Narrow windows keep the stack.
- **Taskbar** · Opening the desktop player from Taskbar Now Playing now brings the player forward as the animation ends, including when another window was covering it.

## Windows v2.5.2 · December 28, 2026

[Download Full or Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.5.2) · [Windhawk setup](windhawk/README.md) · [Vocal reduction](docs/Vocals.md)

- **Full and Lite** · The taskbar menu closes when you click outside. Moving the pointer back during collapse no longer reopens the panel. Move out and back in to open it again.
- **Now Playing** · The compact controls follow the player colors and play state. Opening the desktop player from the taskbar animates the cover and controls into place. The glass volume control has a smoother entrance.
- **Lyrics** · The taskbar and desktop share the lyrics toggle. Automatic keeps imported lyrics and prefers timed words over timed lines or plain text. Word highlighting depends on the available timestamps and motion settings.
- **Full only** · Karaoke hosts and Auto Remix users can choose **Lead only** or **All vocals**. Vocal reduction starts off. The first use downloads up to 83 MB and processes audio on your PC. Some vocals may remain.
- **Full only** · Interrupting a refresh before the B-2 fires now sends it back offscreen. Once it fires, the animation finishes.
- **Windhawk** · The [external catalog](https://github.com/ramensoftware/windhawk-mods/pull/9392#issuecomment-8146874327) lists companion mod 0.2.1 for Windhawk 2.0 beta 1 and later. Enable **Show external mods** in Settings to find it while review is pending.

## Windows v2.5.1 · December 28, 2026

[Download Full or Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.5.1) · [Windhawk setup and screenshots](windhawk/README.md)

- Full and Lite can show a compact player next to the system tray on compatible Windows 11 x64 taskbars. The feature is off by default and requires the separate YadaMusic Windhawk mod.
- The compact view shows cover art and playback buttons. Track and artist names fade at the edge when space is tight and disappear on a vertical taskbar.
- Hover to expand Now Playing from the taskbar edge. The cover, track details and controls move together. The panel supports seeking, volume, shuffle, repeat and the queue.
- YadaMusic remembers the setting, reconnects when the bridge returns and releases the space on exit. Unsupported Windows builds and layouts leave the feature inactive.

## Windows v2.5.0 · December 28, 2026

[Download Full or Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.5.0)

- **First-time setup.** Choose appearance and startup options, import music and test the output volume. Full also lets you choose a microphone and default Remix mode. Press **Esc** to go back or **Skip** to leave setup. Reopen it from **Settings → General → Run setup again**.
- **Music folders.** Hold **Ctrl** to select several folders. **Library → Folders** includes empty folders and folders with music in subfolders. Select an existing folder again to scan for new songs. Tiles slide into place as the grid changes.
- **Removing a folder.** Open **Add music → Manage music folders** or **Settings → Library → Music folders**. Clear the preselected checkbox to keep songs in your library and playlists. Files on disk and songs covered by another added folder stay intact.
- **Auto Remix in Full.** Mashup and Vinahouse show when tempo analysis is running. The player reuses the analysis across modes and saves it locally for later sessions. New profiles start in Mashup. Existing choices carry over.
- **Playback.** Removed automatic Crossfade and its Classic and Beat mix options. Choose **Manual** for sequential playback in Full. The crossfader remains available for live mixing.

<p align="center">
  <a href="media/v250-folders.png"><img src="media/v250-folders.png" width="49%" alt="Choosing local music folders in YadaMusic 2.5.0"></a>
  <a href="media/v250-devices.png"><img src="media/v250-devices.png" width="49%" alt="Testing an audio output and selecting an input in Full"></a>
</p>

Installed editions check every six hours by default. To update now, open **Settings → About → Check for updates**. Once the download finishes, quit completely and reopen YadaMusic. If the player stays in the tray, choose **Exit** there. For portable builds, extract the new ZIP into a fresh folder.

## Windows v2.4.2 · December 27, 2026

[Download Full or Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.4.2)

### Background updates

- **Six-hour checks.** Installed Full and Lite players check for updates every six hours while running, including in the system tray. On launch, the player checks whether six hours have passed since the last attempt.
- **After sleep.** If your PC slept through a scheduled check, YadaMusic checks when Windows wakes up. A clock change also recalculates the next check.
- **Manual checks.** Select **Settings → About → Check for updates** at any time. A manual check starts a fresh six-hour interval. Turn off **Automatic updates** to stop background checks.
- **Uninterrupted playback.** The updater downloads changed files in the background. The new version starts the next time you fully quit and reopen YadaMusic. If closing the window sends it to the tray, choose **Exit** from the tray menu first.

**Upgrading from 2.4.1?** The six-hour schedule starts when you first run 2.4.2. To get it now, open **Settings → About → Check for updates**, then quit and reopen the player when the update is ready. Portable ZIPs require a manual download.

![YadaMusic Full 2.4.2 showing automatic updates in Settings → About](media/v242-updates.png)

## Windows v2.4.1 · December 27, 2026

[Download Full or Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.4.1)

- **January 1 only.** Gold fireworks, seasonal artwork and a New Year Mix appear on Home when your Windows calendar reaches January 1. The regular theme returns on January 2, even if you leave the player open.
- **An offline greeting.** If you haven’t heard ABBA’s “Happy New Year” in this profile, the player can welcome you once. Both editions include a 16.36-second excerpt for computers without a local copy of the song.
- **While music is playing**, Full lowers the current song, plays the greeting on the second deck and brings the first song back up. Lite queues the greeting after the current song.
- **Settings → General → New Year welcome** controls the music independently of the theme. It starts on. You can turn it off before January 1.

The installer, portable ZIP and automatic update all carry the same FLAC excerpt. A local recording takes priority. The bundled excerpt stays out of the saved music library and queue.

![New Year welcome in General settings on Windows](media/v241-welcome.png)

## Windows v2.4.0 · December 27, 2026

[Download Full or Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.4.0) · [Full benchmarks](docs/MEMORY_BENCHMARKS.md)

### Windows integration

- Install Full or Lite for the current Windows user with Start Menu and optional desktop shortcuts. The two editions have separate installations and share your existing music profile. Uninstalling keeps that profile.
- Under **Settings → General → Startup and closing**, all three switches start off. **Start in system tray** defers graphics until you open the player. **Close to system tray** leaves playback running when you press X. **Play on startup** resumes the last song and saved position.
- Click the tray icon or launch the shortcut again to restore the hidden player. Right-click for Previous, Play or Pause, Next and Exit.
- Windows media controls can now show the current cover for supported local files, online songs, osu! backgrounds and shared listening rooms. Changing tracks clears stale artwork.

![Full 2.4.0 startup preferences](media/v240-startup.png)

### Automatic updates

- If an early 2.3.x installation reports an SslProtocolType error, run the 2.4.0 installer for your edition once. It includes the .NET runtime configuration needed to connect to GitHub.
- Installed copies check on launch at most once every 12 hours by default. **Settings → About** lets you switch this off or check manually. The player opens before the background check.
- An edition-specific signed file list and SHA-256 checks protect the switch to a complete update. The updater fetches only changed or missing files and keeps the previous build. Reopen via the shortcut to apply. Portable ZIPs stay manual.
- Setup files do not carry Windows Authenticode signatures. The update manifests have a separate RSA signature.

![Installed Full 2.4.0 update controls](media/v240-updates.png)

### Full playback and navigation

- Use Auto Remix in the decks for Mashup or Vinahouse transitions between the current and next songs. Tempo adapts for each pair, with safeguards against large slowdowns. Hold a mode to reset its settings.
- Resume a saved osu! song before a full scan finishes. Continue through the local queue or use Play next.
- Recent pages now stack, respond to swipes and support clearing all entries. Home stays outside the list. Now Playing follows the window edge on layout changes, keeping Home artwork stable.


## Windows v2.3.0 · December 27, 2026

[Full and Lite for Windows x64](https://github.com/IKurokami/YadaMusic/releases/tag/v2.3.0) · [Performance and test conditions](docs/MEMORY_BENCHMARKS.md)

### Full · osu! and Pulse

- Open **osu!** from the sidebar. Full scans local osu!stable and osu!lazer libraries. Search by artist, song, difficulty or mapper, and filter by mode, stars and collection.
- Choose a difficulty in the song list to see the background and notes in sync with playback. The standard mode uses Aria’s renderer. Pulse has no scoring. Other modes use simplified visuals.
- Pull down the Island while an osu! song is active. The library opens and prepares the chart as you drag. Release near the bottom edge to enter Pulse or release early to stay in the library. Press **Esc** to return.
- Full remembers the last song, playback position, each song’s difficulty and the four dropdowns. The search text and star range reset on launch. Fast scrolling keeps the large background anchored while the individual covers move.
- Extract the whole ZIP. Local scanning needs **.NET Runtime x64 8 or later** and the bundled OsuIndex.exe. Keep pulse_aria.dll beside YadaMusic.exe.

### Lite · audio and listening rooms

- Lite keeps audio, synced lyrics, shared listening, playlists and the ten-band EQ. Refresh runs immediately. Video, Pulse, karaoke voice, DJ decks, Remix and the animated refresh assets are exclusive to Full.

### Both editions

- The Apple Music lyrics layout highlights words when the track supplies word timings. Reduce motion disables the sweep.
- Updated Home and catalog loading, artwork memory management and streaming reads.
- **Settings → Privacy → Danger zone → Delete all app data** asks for confirmation and restarts with a blank profile. This clears local sign-in, library data, playlists, mixes and preferences for both editions if they share a profile. Original media and online accounts remain intact.

[Full library](media/v230-full-osu.png) · [Pulse](media/v230-full-pulse.png) · [Lite lyrics](media/v230-lite-lyrics.png)

## Windows v2.2.0 · December 26, 2026

[Download Full and Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.2.0) · [Website](https://yadamusic.pages.dev/)

### Queue and browsing

- Swipe a song in **Play queue** or **Up next** to reveal actions. Swipe right to play a song next or left to remove that occurrence. Drag to the checkmark to commit, or press **Esc** to cancel. Removing the playing song still requires a tap on **Remove**.
- Pull down at the top of an online music page to refresh it. The new animated transition respects **Reduce motion**.
- Pull down the **Island** for playback controls while a song is playing or for search shortcuts when idle.

### Appearance and lyrics

- Hold **Liquid Glass dimming** in **Settings → General → Appearance** for a live preview in the Island. The slider shows the percentage as you drag.
- New profiles open the lyrics list in the **Apple Music** style. Existing choices are preserved. Select **Classic** from the lyrics gear menu or **Settings → Library → Lyrics list theme**.

### Windows startup and playback

- The first window accepts input while the library and account finish loading. Playback requests wait for the saved queue when necessary.
- Hardware rendering is prepared on a worker after the first frame. The switch waits for a pause in typing, scrolling or resizing and keeps the same window.
- Local tracks use more compact records. Artwork caches have explicit limits and streaming readers share buffered ranges.
- The player loads the bundled FFmpeg libraries on demand and handles missing decoder files in incomplete installations.

## Windows v2.1.0 · December 25, 2026

[Download Full and Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.1.0) · [Explore the gallery](https://yadamusic.pages.dev/features)

**YouTube Music video playback & RAM optimization**

- YouTube Music tracks with an official video now play synchronized, muted H.264 MP4 adaptive DASH video directly inside Now playing, the expanded player, Cover Lyrics and Apple Music lyrics. The collapsed bottom bar stays artwork-only.
- Added an icon-only **Image / Video** toggle in Now playing, expanded player, Cover Lyrics and Apple Music lyrics. Rapid switching stays instant while keeping the decoder warm briefly.
- In right-panel Now playing, video wraps cleanly underneath the top-bar buttons and dissolves downward into the controls, with a recessed vertical volume groove tucked inside the frame instead of protruding Liquid Glass.
- Removed the Liquid Glass outer frame in all video modes (right panel, expanded player and Cover Lyrics), and disabled the inner hover highlight and dwell preview on the bleeding hero video.
- Right-panel lyrics now keep the video running smoothly inside the compact 46×46 sleeve.
- Added **Show music videos** under **Settings → Playback → Streaming quality**.
- **Memory & minimize fixes**: lowered default video targets from 1080p to 480p (Automatic) and 720p30 (High), replaced three full-resolution BGRA buffers with a single downscaled buffer (`640px` in side panel, `1280px` expanded/lyrics), reused MFT output buffers, stopped decoding immediately when minimized/hidden/occluded, and released the decoder and GPU video surface after 5 seconds idle or in Image mode.

**Settings search**

- Added a cross-section search bar in **Settings** that filters General, Playback, Library, Privacy and About with multi-word folded matching and keywords. Press **Ctrl + F** to focus, **Enter** to finish typing and **Esc** to clear.

**Karaoke voice chat & Listen Together alerts**

- Added open concurrent **Voice chat** mode inside Karaoke rooms so everyone can unmute and speak together, plus **500%** max remote participant mic volume and a **Voice sync** delay indicator.
- Added host notifications for room joins and song requests via Dynamic Island (accept, decline, open **Room roles**, step through queued requests) and Windows tray notifications when YadaMusic is in the background.
- Streamlined Listen Together permissions (**Request only**, **Add songs**, **DJ**) and queue placement (**Add to queue**, **Play next**, **Play now**).

**DJ Remix & Queue**

- Added dual-lane **Beat strip** alignment, quick mixer browsing arrows, double-click **Load A / Load B** to clone the opposite deck, **Shift + Load A / B**, hold **Sync** (1s) for master deck, **Shift + Sync** tempo range, **Q** beat snap and **Key** pitch lock.
- Added offline DJ deck video export via `--deck-audio` / `--deck-video` and `tools/render_decks.py` (see [docs/deck-export.md](docs/deck-export.md)).
- Separated manual **Add to queue** / **Play next** picks from **Autoplay** inside the queue model so manual picks keep their order across Shuffle and row dragging.

**Material 3 Expressive motion & lyrics**

- Upgraded Home carousels to Material 3 Expressive Multi-browse keylines (large hero cards lead while the two trailing items step down cleanly to Medium and a thin Small capsule).
- Tuned vertical scroll edge compression and spring physics while keeping unclipped items crisp at 1.0×.
- Redesigned skeleton loading transitions with shape-kind matching, closest-pair spatial settling, smooth morph deceleration and scroll/resize guards.
- Opening **Up next** in right-panel Now playing now shrinks the live artwork and pins the live controls to the top above the rising queue (removing the duplicate card inside the queue sheet), using a single-surface video morph so no inner rectangle flashes during transitions.
- Fixed the right-panel lyrics → Apple Music lyrics transition with smooth crossfade at original scale, bidirectional artwork flight and immediate scroll anchoring to the playhead.
- Replaced Liquid Glass blur passes with sharp **Liquid Glass dimming** (`0%` bit-exact clear interior with refracted rims).
- Expanded **Settings → Library → Lyrics sources** with explicit source selection (`Automatic`, `Local files`, `Embedded tags`, `YouTube Music`, `Better Lyrics`, `Unison`, `LRCLIB`, `Lyrics.ovh`, `Custom API`) plus SRT/WebVTT/QRC text support.

## Windows v2.0.0 · December 24, 2026

[Download Full and Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.0.0) · [Explore the gallery](https://yadamusic.pages.dev/features)

**December 24 refresh · [d0d830c](https://github.com/IKurokami/YadaMusic/commit/d0d830c96a84e482e8261e99b2fa0591a4155591)**

- Both Windows ZIPs show player controls while the GPU initializes.
- Switch between artwork and synchronized lyrics in Now playing. Select a timed line to seek and use **Follow** after scrolling ahead. Choose **Classic** or **Apple Music** under **Settings → Library → Lyrics list theme**.
- Download the updated Windows package again if you installed an earlier 2.0.0 build. The mobile 0.2.0 previews are unchanged.

**Also in 2.0.0**

- Browse an artist, inspect an album or open a song preview while Now playing stays in view. The grouped layout and queue drawer adapt to compact windows.
- The floating navigation bar leaves more room for content. Open the redesigned Settings and About views or press **F1** for the searchable shortcut overlay. Its opening and closing animation can reverse mid-transition.
- Choose the blur strength for previews and menus under **Settings → General → Appearance**. Reduce motion also applies to keyboard shortcuts.
- **Remix → Decks** adds two channels, cues, loops, performance pads and a crossfader. Customize the DJ keyboard layout and route the cue to a separate set of headphones.
- Adding a large collection now preserves the displayed order and duplicate tracks. Closing the player immediately after a queue edit lets the pending changes finish before saving.
- You can keep browsing while YadaMusic scans for nearby listening rooms.
- You can leave Pulse during track analysis and open it again while the previous read finishes. Late results from the old session no longer replace the new chart.
- Skipping a song during preloading no longer makes Pulse wait for that read to stop. Each audio reader handles cancellation independently.
- Remix looks up saved versions by song. The versions list and mixer skip offscreen controls, and **Duplicate** looks for an unused name on the selected song.
- Hold any movable **Up next** row for about a third of a second and drag it in Now playing, Listen together or Karaoke. Short taps on row buttons still work.
- Room icons distinguish available songs, solo turns, open duets and full duets. Compact controls keep their full names in tooltips and screen readers.
- **Karaoke** supports solo registrations, open duets, partner selection and host approval. **Ctrl + Shift + M** toggles your room mic at any time. **Hear myself** controls local monitoring separately.
- Karaoke participants now hear the backing track on a common schedule. The room adjusts for network jitter, late packets and each output device. Guests can fine-tune music and lyrics in 10 ms steps under **Audio devices**. [Music timing over a VPN](docs/guides/LISTEN_TOGETHER.md#music-timing-over-a-vpn) covers the remaining delay for live voices.
- **Remix → Studio** combines Song FX and Master EQ. Switch between **This song** and **All songs**, adjust nine combined presets with **Intensity**, and compare the result with the original. Choose **EQ + bass** or **FX + speed** to combine two presets directly. The playback settings shortcut opens Studio.
- **Versions** now saves the full mix. Import only EQ, bass and enhancements or only effects and speed to create a hybrid. Choose **Use for all songs** to copy a saved mix to the shared defaults while keeping the song draft. Previous saved mixes still load with their shared tone.
- Each side of a crossfade has its own EQ and enhancement history. Studio uses the existing room sound permissions and preserves personal drafts when guests leave.

## Android, iOS and iPadOS 0.2.0 preview · December 24, 2026

[Download the mobile prerelease](https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0)

- **Android 8+** supports file selection, on-device scanning, playlists, background playback, line-timed LRC lyrics, guest catalog browsing and Remix Studio. The preview APK uses a debug signature.
- **iOS and iPadOS 18+** support importing files, playlists, queue editing, synced LRC lyrics and saved YouTube Music links. The release includes an unsigned Simulator build and an Xcode project for local signing.
- Both previews play local audio. Online tracks open in an external app or browser. Desktop rooms, DJ decks and Pulse remain Windows features.

## v1.1.0 · December 24, 2026

- The Windows player is now **YadaMusic**. The new icon combines a Y and an eighth note. Launch `YadaMusic.exe` from either portable ZIP.
- Move the pointer over the title bar, cover art or the record in About. Direct2D draws the light, waves and radial bars in real time. **Reduce motion** turns off these effects.
- Open **About** to see the edition and version, visit the project on GitHub, read the bundled licences or find a keyboard shortcut.
- The first launch imports the previous default library and local lyrics once. The previous profile stays intact. Sign in again for personalized YouTube Music. Custom profiles stay separate.
- A new animated SVG, seven screenshots and four short recordings show the Windows interface. [All earlier releases remain available](https://github.com/IKurokami/YadaMusic/releases).

## v1.0.0 · December 22, 2026

First stable Windows x64 release in both **Full** and **Lite** editions.

- **Listen Together** — Host or join synchronized listening rooms over LAN or VPN (`Ctrl + T`), with nearby discovery, private invite codes (`Ctrl + I`), admission knocks, lobby permissions, song requests and voting, shared queue attribution, custom avatars/shapes, and unified Remix/Equalizer sync. Full and Lite share the same room protocol.
- **Liquid Glass room transitions & NCS visualizer** — Opening Listen Together plays a subtle parallax/zoom background clip reveal with a Liquid Glass inner card that flies, rounds into a square, spins 360°, and bursts open into place without borders or shadows. Connected transitions link creating/joining/leaving a room and admitting guests. Center album artwork morphs in real time to live FFT audio bands (bass/mid/high), layered echo waves, radial spectrum ticks, and bass glow.
- **Connected groups & expressive motion** — Extended connected grouping across Explore, Home shelves and sections, Search results (including video/album/artist/playlist grids), Library collections, Music tuner, and queue filter chips. Selected items round all 4 corners, scrolled lists dynamically round exposed top/bottom viewport edges, and press-holding morphs between selected and unselected shapes. All scrollbars now share elastic overscroll morphing.
- **Smooth Queue transitions** — Opening Play Queue from inside Listen Together no longer captures a stale mid-slide frame, matching the main app's smooth page transition.
- **Google WebView2 sign-in & Music Premium** — Fixed WebView2 environment options (`E_INVALIDARG`) so Device Bound Sessions disable flags apply reliably, expanded official regional Google sign-in host handling, and ported `ytm-rs` Music Premium menu detection (`922601b`).
- **Pulse & Shortcuts** — Updated Pulse hold/slide notes, retry windows, hit sounds (`S`), automatic album-art backgrounds with Display dim preview, and a searchable Keyboard Shortcuts overlay (`?` / `F1`).

## v0.1 RC4 · December 21, 2026

- **Full and Lite** both support synchronized lyrics and word highlighting. Full adds animated effects, dedicated fonts and Furifont readings.
- **Pulse** turns a track into a rhythm game. Press Ctrl + G, choose a difficulty and play with the mouse and Z / X. Exiting restores your playback position.
- **Liquid Glass** now has a blur slider in Appearance. The navigation menu also has an updated layout.

- Added Remix with seven real-time presets, pitch control, cover gestures, Compare, Reset and Undo.
- Added local My Versions, song defaults and session drafts. Each side of a crossfade has its own speed, filters and delay history.
- Added optional Beat mix with confidence checks and automatic Classic fallback. Reduced queued playback PCM to five blocks while keeping stream buffering independent.

## v0.1 RC3 · December 20, 2026

- **Playback speed** — Choose Speed Up to preserve pitch or Nightcore to raise it. Both modes work from 1.05× to 1.50× even when the equalizer is off. Select Normal to return to 1×.
- **Equalizer** — Boosting a band or turning on Bass boost no longer lowers the entire track by the amount of the boost. Adjustments blend smoothly, and a stereo limiter controls peaks after volume changes.
- **Long-press previews** — Hold the cover in Now playing to expand it without stretching. Open More options or Add to playlist directly from the preview. Press Esc to step back one layer at a time.
- **Queue** — Play next moves the selected occurrence of a song, even when the queue contains duplicates. Move to end sends the next track to the back. Nearby rows slide into place unless Reduce motion is enabled.
- **Performance** — The player skips drawing the hidden player during startup and allocates space for local tracks up front when loading a library.
- **Keyboard** — Releasing Alt after a mouse wheel gesture no longer opens the Windows menu loop.

## v0.1 RC2 · December 20, 2026

- **YouTube Music** — Home loads recommendations for the selected account and prompts you to sign in again when a session expires.
- **Lyrics** — Google Sans Flex covers the entire line when the selected font lacks Vietnamese accents. Auto mode keeps each line's effect consistent when you seek back.
- **Control Center** — Drag from the title bar, reverse direction mid-gesture or press Esc to cancel.
- **Liquid Glass** — Glass panels preserve more background detail, with a lighter overlay on the playback bar in light mode.
- **Multitasking** — Improved card dismissal and selection after a swipe. Cover art follows the drag as the player opens.
