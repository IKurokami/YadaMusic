<div align="center">
  <img src="assets/Brand.png" width="76" alt="">
  <h1>Pixel Music</h1>
  <p>Play your local library and YouTube Music in one Windows app.</p>
  <p><strong><a href="https://github.com/IKurokami/pixel-music-windows/releases/download/v0.1-rc.4/PixelMusic-Full.zip">Download RC4 Full</a> &middot; <a href="https://github.com/IKurokami/pixel-music-windows/releases/download/v0.1-rc.4/PixelMusic-Lite.zip">Download RC4 Lite</a></strong><br>
  Windows x64 &middot; Release candidate · Portable ZIP · No installation required</p>
  <p><a href="https://github.com/IKurokami/pixel-music-windows/releases/tag/v0.1-rc.4">What's new in RC4?</a> · <a href="https://github.com/IKurokami/pixel-music-windows/releases">All releases</a></p>
</div>

![Pixel Music playing A Walk by Tycho alongside the 10-band equalizer](media/player.jpg)

## Get started

Choose **Full** for animated lyrics and dedicated fonts or **Lite** for synchronized lyrics with standard fonts.

Extract the entire ZIP and run **PixelMusic.exe**. Choose **Add music** to import local tracks or open **Home** to browse YouTube Music. You can listen as a guest or sign in for personalized recommendations.

## Pixel Remix (source build)

Open **Remix** in Now playing, Song options or Equalizer. Pick Slowed + Reverb, Nightcore, 8D Audio, Underwater, Vintage, Karaoke or Bass Boost. Drag the cover horizontally for speed and vertically for reverb. Hold **Compare** to hear the original at the current position. **Original** restores the global speed and bass settings. **Reset** starts at 1×.

**Save as** adds a local version for this song. Choose **Use by default for this song** to apply it on future plays. Unsaved drafts stay in memory until exit. Direct links without a stable song ID are preview-only. Playback effects never modify the source or export audio. Karaoke attenuates centered stereo content and may reduce instruments.

Under **Settings → Sound and playback**, set a nonzero Crossfade duration and choose **Beat mix** to try matching tempos. Classic is the default. Repeat-one, insufficient PCM, uncertain timing, a tempo gap over 4% or too little overlap use Classic. Online playback can reuse beat data from an earlier listen in the same session.

### Checking a Windows x64 build

Run `tools\build.cmd` from the repository root with the MSVC x64 toolchain, Windows SDK, Rust, FFmpeg and the native build dependencies available. Run `ctest --test-dir out -C Release --output-on-failure` to repeat the offline suite. For a muted playback run, use `out\audio_test.exe --soak "path-to-song.mp3" 605 7`. Omit the final 7 for the baseline. Use a song at least 30 seconds long. The reported p95 measures the time from a speed update to seeing the changed rate at the WASAPI callback, excluding speaker latency.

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

- **Pulse rhythm game** — Choose a song, then press **Ctrl + G** or select **Z X** in Now playing. [How to play and tune a map](PULSE.md)
- **Sound** — Choose a preset, adjust ten EQ bands, boost the bass or set the crossfade between songs.
- **Playback speed** — Open Equalizer and choose **Speed Up** to keep the original pitch or **Nightcore** to raise it. Use **−** and **+** to adjust the speed from 1.05× to 1.50×. Select **Normal** to return to 1×.
- **Queue** — Press and hold a track, drag to **Play next** and release. Press and hold the cover in **Now playing** for a full-window preview.
- **Lyrics** — Follow along word by word. If the selected font lacks Vietnamese accents, Pixel Music uses Google Sans Flex for the entire line. [Lyrics guide in Vietnamese](LYRICS.md)
- **Control Center** — Press **Ctrl + J** or drag down from the title bar button. Press **Esc** to close it. [Gestures and shortcuts in Vietnamese](EXPRESSIVE.md)

## Portable Windows builds

Run `tools\build.cmd` for **Lite**. It keeps synchronized karaoke, word highlighting when timing is available, captions and sync controls. It uses the UI and system fonts. The kinetic renderer, effect catalog and dedicated lyric fonts are excluded.

Run `tools\build.cmd -DPIXEL_LYRIC_EFFECTS=ON` for **Full**, including animated lyrics, font selection and Furifont readings. A later run without flags selects Lite again.

The script runs the tests and writes `dist\PixelMusic-Lite.zip` or `dist\PixelMusic-Full.zip` alongside a matching unpacked folder. For an already configured CMake build, `cmake --build out --target portable` packages the selected edition without running tests.
