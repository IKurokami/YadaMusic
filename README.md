<div align="center">
  <img src="assets/Brand.png" width="76" alt="">
  <h1>Pixel Music</h1>
  <p>Play your local library and YouTube Music in one Windows app.</p>
  <p><strong><a href="https://github.com/IKurokami/pixel-music-windows/releases/download/v0.1-rc.3/Pixel_v0.1_RC3_Portable.zip">Download Pixel Music v0.1 RC3 for Windows x64</a></strong><br>
  Release candidate · Portable ZIP · No installation required</p>
  <p><a href="https://github.com/IKurokami/pixel-music-windows/releases/tag/v0.1-rc.3">What's new in RC3?</a> · <a href="https://github.com/IKurokami/pixel-music-windows/releases">All releases</a></p>
</div>

![Pixel Music playing A Walk by Tycho alongside the 10-band equalizer](media/player.jpg)

## Get started

Extract the entire ZIP and run **PixelMusic.exe**. Choose **Add music** to import local tracks or open **Home** to browse YouTube Music. You can listen as a guest or sign in for personalized recommendations.

## See Pixel Music in action

Select a thumbnail to watch a silent screen recording.

<p align="center">
  <a href="media/home.mp4"><img src="media/home.jpg" width="38%" alt="From Equalizer to Home"></a>
  <a href="media/recents.mp4"><img src="media/recents.jpg" width="37%" alt="Switching between recent cards"></a>
  <a href="media/compact.mp4"><img src="media/compact.jpg" width="21%" alt="Control Center in a compact window"></a>
</p>

- [Home and Equalizer · 10 seconds](media/home.mp4) — Choose the Rock preset, return to Home and open a playlist.
- [Multitasking · 6 seconds](media/recents.mp4) — Swipe between Radio, Music tuner and Home.
- [Compact window · 10 seconds](media/compact.mp4) — Search for a song, open Control Center and switch themes.

## While listening

- **Sound** — Choose a preset, adjust ten EQ bands, boost the bass or set the crossfade between songs.
- **Playback speed** — Open Equalizer and choose **Speed Up** to keep the original pitch or **Nightcore** to raise it. Use **−** and **+** to adjust the speed from 1.05× to 1.50×. Select **Normal** to return to 1×.
- **Queue** — Press and hold a track, drag to **Play next** and release. Press and hold the cover in **Now playing** for a full-window preview.
- **Lyrics** — Follow along word by word. If the selected font lacks Vietnamese accents, Pixel Music uses Google Sans Flex for the entire line. [Lyrics guide in Vietnamese](LYRICS.md)
- **Control Center** — Press **Ctrl + J** or drag down from the title bar button. Press **Esc** to close it. [Gestures and shortcuts in Vietnamese](EXPRESSIVE.md)

## Portable Windows builds

Run `tools\build.cmd` for **Lite**. It keeps synchronized karaoke, word highlighting when timing is available, captions and sync controls. It uses the UI and system fonts. The kinetic renderer, effect catalog and dedicated lyric fonts are excluded.

Run `tools\build.cmd -DPIXEL_LYRIC_EFFECTS=ON` for **Full**, including animated lyrics, font selection and Furifont readings. A later run without flags selects Lite again.

The script runs the tests and writes `dist\PixelMusic-Lite.zip` or `dist\PixelMusic-Full.zip` alongside a matching unpacked folder. For an already configured CMake build, `cmake --build out --target portable` packages the selected edition without running tests.
