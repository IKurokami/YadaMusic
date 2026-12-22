<div align="center">
  <img src="assets/Brand.png" width="76" alt="">
  <h1>Pixel Music</h1>
  <p>Play your local library and YouTube Music in one Windows app.</p>
  <p><strong><a href="https://github.com/IKurokami/pixel-music-windows/releases/download/v1.0.0/PixelMusic-Full.zip">Download v1.0.0 Full</a> &middot; <a href="https://github.com/IKurokami/pixel-music-windows/releases/download/v1.0.0/PixelMusic-Lite.zip">Download v1.0.0 Lite</a></strong><br>
  Windows x64 &middot; Stable release · Portable ZIP · No installation required</p>
  <p><a href="https://github.com/IKurokami/pixel-music-windows/releases/tag/v1.0.0">Release notes for v1.0.0</a> · <a href="https://github.com/IKurokami/pixel-music-windows/releases">All releases</a></p>
</div>

![Pixel Music playing Từng Ngày Yêu Em alongside the 10-band equalizer with dynamic album colours](media/player.jpg)

## Get started

Choose **Full** (`60.4 MB`) for animated kinetic lyrics, dedicated fonts and Furifont readings, or **Lite** (`7.7 MB`) for synchronized lyrics with standard system fonts.

Extract the entire ZIP and run **PixelMusic.exe**. Choose **Add music** to import local tracks or open **Home** to browse YouTube Music. You can listen as a guest or sign in for personalized recommendations.

## Listen together

Press **Ctrl + T** or select the headphones on the navigation rail. The parallax wallpaper expands from the center of the window in `0.27s` while the Liquid Glass room launches from the button over `0.40s` with a **360° headphones spin** and settle. A real-time **NCS-style FFT visualizer** animates the center album artwork to the music.

Choose your network and **Create room**, or select a host in **Nearby rooms** and wait for approval. A private invite (`Ctrl + I`) also works when discovery is unavailable. Request or add songs from YouTube Music, see who added or moved each track, manage lobby permissions, and keep the room connected via **Back to player** — including Remix and Equalizer. Full and Lite use the same room protocol. See [room controls and connection help](LISTEN_TOGETHER.md).

![Pixel Music Listen Together room with three listeners, Liquid Glass panel, and live NCS-style morphing visualizer](media/together.jpg)

Select **?** in the lower-right corner or press **F1** for searchable keyboard shortcuts.

## Pixel Remix

Select a song and press **Ctrl + R** in either edition. The sparkle button in the compact player and Now playing also opens **Remix**. Pick Slowed + Reverb, Nightcore, 8D Audio, Underwater, Vintage, Karaoke or Bass Boost. Drag the cover horizontally for speed and vertically for reverb. Hold **Compare** to hear the original at the current position. **Original** restores global speed and bass settings. **Reset** starts at 1×. [Remix guide in Vietnamese](REMIX.md)

**Save as** adds a local version for this song. Choose **Use by default for this song** to apply it on future plays. Unsaved drafts stay in memory until exit. Direct links without a stable song ID are preview-only. Playback effects never modify the source or export audio. Karaoke attenuates centered stereo content and may reduce instruments.

Under **Settings → Sound and playback**, set a nonzero Crossfade duration and choose **Beat mix** to try matching tempos. Classic is the default. Repeat-one, insufficient PCM, uncertain timing, a tempo gap over 4% or too little overlap use Classic. Online playback can reuse beat data from an earlier listen in the same session.

![Pixel Remix panel with real-time presets, cover drag hint, speed and reverb sliders, and My Versions](media/remix.jpg)

## See Pixel Music in action

Select a thumbnail to watch a silent screen recording captured from **Pixel Music v1.0.0**.

<p align="center">
  <a href="media/home.mp4"><img src="media/home.jpg" width="32%" alt="Home, Explore and Equalizer"></a>
  <a href="media/together.mp4"><img src="media/together.jpg" width="32%" alt="Listen Together transition and NCS visualizer"></a>
  <a href="media/recents.mp4"><img src="media/recents.jpg" width="21%" alt="Switching between recent cards"></a>
  <a href="media/compact.mp4"><img src="media/compact.jpg" width="13%" alt="Control Center in a compact window"></a>
</p>

- [Home, Explore and Equalizer · 8 seconds](media/home.mp4) — Switch between Rock and Pop presets, return to Home, scroll grouped shelves and open Explore.
- [Listen Together · 8 seconds](media/together.mp4) — Open the room with the Liquid Glass 360° spin-and-burst reveal, watch the live NCS-style morphing visualizer and return to the player.
- [Multitasking · 7 seconds](media/recents.mp4) — Open Recents (`Ctrl + M`) and swipe between Home, Explore and Equalizer cards.
- [Compact window · 10 seconds](media/compact.mp4) — Open the Liquid Glass Control Center over grouped playlists, toggle dark/light themes and open Search.

### Explore & connected groups

All major browsing surfaces — Home shelves and sections, Explore, Search (including video, album, artist and playlist grids), Library collections, Music tuner and queue filters — use connected groups with four-corner rounding for selected items, press-hold shape morphing, dynamic top/bottom edge rounding when scrolling, and elastic overscroll scrollbars.

![Pixel Music Explore page with connected group cards across releases, moods and charts](media/explore.jpg)

## While listening

- **Pulse rhythm game** — Choose a song, then press **Ctrl + G** or select **Z X** in Now playing. [How to play and tune a map](PULSE.md)
- **Sound** — Choose a preset, adjust ten EQ bands, boost the bass or set the crossfade between songs.
- **Playback speed** — Open Equalizer and choose **Speed Up** to keep the original pitch or **Nightcore** to raise it. Use **−** and **+** to adjust the speed from 1.05× to 1.50×. Select **Normal** to return to 1×.
- **Queue** — Press and hold a track, drag to **Play next** and release. Press and hold the cover in **Now playing** for a full-window preview.
- **Lyrics** — Follow along word by word. If the selected font lacks Vietnamese accents, Pixel Music uses Google Sans Flex for the entire line. [Lyrics guide in Vietnamese](LYRICS.md)
- **Control Center** — Press **Ctrl + J** or drag down from the title bar button. Press **Esc** to close it. [Gestures and shortcuts in Vietnamese](EXPRESSIVE.md)

## Checking a Windows x64 build

Run `tools\build.cmd` from the repository root with the MSVC x64 toolchain, Windows SDK, Rust, FFmpeg and the native build dependencies available. Run `ctest --test-dir out -C Release --output-on-failure` to repeat the offline suite. For a muted playback run, use `out\audio_test.exe --soak "path-to-song.mp3" 605 7`. Omit the final 7 for the baseline. Use a song at least 30 seconds long. The reported p95 measures the time from a speed update to seeing the changed rate at the WASAPI callback, excluding speaker latency.

## Portable Windows builds

Run `tools\build.cmd` for **Lite**. Both editions build the same player interface, Listen Together, Remix and Pulse from the current source. Lite keeps synchronized lyrics, word highlighting when timing is available, captions and sync controls. It uses the UI and system fonts. The kinetic renderer, effect catalog and dedicated lyric fonts are excluded.

Run `tools\build.cmd -DPIXEL_LYRIC_EFFECTS=ON` for **Full**, including animated lyrics, font selection and Furifont readings. A later run without flags selects Lite again.

The script runs the tests and writes `dist\PixelMusic-Lite.zip` or `dist\PixelMusic-Full.zip` alongside a matching unpacked folder. For an already configured CMake build, `cmake --build out --target portable` packages the selected edition without running tests.
