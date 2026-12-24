# YadaMusic changelog

## Windows v2.0.0 · December 24, 2026

[Download Full and Lite](https://github.com/IKurokami/YadaMusic/releases/tag/v2.0.0) · [Explore the gallery](https://yadamusic.pages.dev/features)

**December 24 refresh · [d0d830c](https://github.com/IKurokami/YadaMusic/commit/d0d830c96a84e482e8261e99b2fa0591a4155591)**

- Both Windows ZIPs now show player controls while the GPU initializes. On one test laptop, the median time to a visible search control and responsive window fell from 550 to 199 ms for Full and from 514 to 244 ms for Lite. [See the comparison and test conditions](README.md#windows-performance).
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
- Karaoke participants now hear the backing track on a common schedule. The room adjusts for network jitter, late packets and each output device. Guests can fine-tune music and lyrics in 10 ms steps under **Audio devices**. [Music timing over a VPN](LISTEN_TOGETHER.md#music-timing-over-a-vpn) covers the remaining delay for live voices.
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
