# YadaMusic changelog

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
