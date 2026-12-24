<div align="center">
  <img src="media/yadamusic.svg" width="100%" alt="YadaMusic for Windows x64. Local tracks and YouTube Music in one player.">
  <p><strong><a href="https://github.com/IKurokami/YadaMusic/releases/download/v1.1.0/YadaMusic-Full.zip">Download Full · 59.4 MiB</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/download/v1.1.0/YadaMusic-Lite.zip">Download Lite · 6.7 MiB</a></strong></p>
  <p>Windows x64 &nbsp; · &nbsp; Portable ZIP &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/tag/v1.1.0">What's new in v1.1.0</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases">All releases</a></p>
</div>

## Start listening

Both editions play local files and YouTube Music, show timed lyrics and support shared listening rooms. Choose **Full** for animated lyrics, dedicated fonts and Furifont readings. Choose **Lite** for a smaller download with standard lyrics and word highlighting.

Extract the entire ZIP into a new folder and open **YadaMusic.exe**. Use **Add music** for local songs or **Home** for YouTube Music. You can browse as a guest.

**Upgrading from a previous release?** On first launch, YadaMusic copies your existing library, playlists, saved mixes, preferences and imported lyrics into `%LOCALAPPDATA%\YadaMusic`. Your previous library stays in place. Sign in again to use your YouTube Music account. A custom `--profile` skips this import.

![Chạm hoàng hôn in YadaMusic with a ten-band equalizer and a wave of light across the cover](media/player.jpg)

## Follow the music

Move the pointer across the **Y** in the title bar, then over the album cover. The highlight follows your movement and the bars respond to the music. Open **Settings → About YadaMusic and shortcuts** to move the light across a vinyl record. For a quieter interface, turn on **Reduce motion** in **Settings → Appearance**.

[Watch the pointer interaction · 10 seconds](media/about.mp4) · [How the logo and animation work](docs/Brand.md)

## Listen together

Press **Ctrl + T** or select the headphones on the navigation rail. The room opens over the album artwork. A circular visualizer reacts to bass, mids and treble as you listen.

Choose your network and **Create room**, or select a host in **Nearby rooms** and wait for approval. A private invite (`Ctrl + I`) also works when discovery is unavailable. Request or add songs from YouTube Music, see who added or moved each track, manage lobby permissions, and keep the room connected via **Back to player** — including Remix and Equalizer. Full and Lite use the same room protocol. See [room controls and connection help](LISTEN_TOGETHER.md).

![An, Minh and Linh listening together with a shared queue and a circular visualizer](media/together.jpg)

Select **?** in the lower-right corner or press **F1** for searchable keyboard shortcuts.

## YadaMusic Remix

Select a song and press **Ctrl + R** in either edition. The sparkle button in the compact player and Now playing also opens **Remix**. Pick Slowed + Reverb, Nightcore, 8D Audio, Underwater, Vintage, Karaoke or Bass Boost. Drag the cover horizontally for speed and vertically for reverb. Hold **Compare** to hear the original at the current position. **Original** restores global speed and bass settings. **Reset** starts at 1×. [Remix guide in Vietnamese](REMIX.md)

**Save as** adds a local version for this song. Choose **Use by default for this song** to apply it on future plays. Unsaved drafts stay in memory until exit. Direct links without a stable song ID are preview-only. Playback effects never modify the source or export audio. Karaoke attenuates centered stereo content and may reduce instruments.

Under **Settings → Sound and playback**, set a nonzero Crossfade duration and choose **Beat mix** to try matching tempos. Classic is the default. Repeat-one, insufficient PCM, uncertain timing, a tempo gap over 4% or too little overlap use Classic. Online playback can reuse beat data from an earlier listen in the same session.

![Nửa đêm in Remix with speed, reverb and decay controls](media/remix.jpg)

## See YadaMusic in action

These silent clips use a demo library with fictional songs. Select a preview to open the recording.

<p align="center">
  <a href="media/about.mp4"><img src="media/about.jpg" width="31%" alt="The Y and eighth note on a moving vinyl record"></a>
  <a href="media/together.mp4"><img src="media/together.jpg" width="31%" alt="Three listeners in a room"></a>
  <a href="media/recents.mp4"><img src="media/recents.jpg" width="23%" alt="Switching between recent pages"></a>
  <a href="media/compact.mp4"><img src="media/compact.jpg" width="13%" alt="Control center in a compact window"></a>
</p>

- [Pointer and playback · 10 seconds](media/about.mp4) — Move across the title bar, album cover and About card.
- [Listen Together · 8 seconds](media/together.mp4) — Create a private room, welcome two listeners and return to the player.
- [Recent pages · 7 seconds](media/recents.mp4) — Switch between Remix, Library and Equalizer with the card view (`Ctrl + M`).
- [Compact window · 8 seconds](media/compact.mp4) — Change the theme in Control center, open the drawer and try Search.

### Synchronized lyrics

Follow the current line beside the album cover. If your track has word timing, the highlight follows each word. [Lyrics guide in Vietnamese](LYRICS.md)

![Timed Vietnamese lyrics for Chạm hoàng hôn in the dark theme](media/lyrics.jpg)

## While listening

- **Pulse rhythm game** — Choose a song, then press **Ctrl + G** or select **Z X** in Now playing. [How to play and tune a map](PULSE.md)
- **Sound** — Choose a preset, adjust ten EQ bands, boost the bass or set the crossfade between songs.
- **Playback speed** — Open Equalizer and choose **Speed Up** to keep the original pitch or **Nightcore** to raise it. Use **−** and **+** to adjust the speed from 1.05× to 1.50×. Select **Normal** to return to 1×.
- **Queue** — Press and hold a track, drag to **Play next** and release. Press and hold the cover in **Now playing** for a full-window preview.
- **Lyrics** — If the selected font lacks Vietnamese accents, YadaMusic uses Google Sans Flex for the entire line.
- **Control Center** — Press **Ctrl + J** or drag down from the title bar button. Press **Esc** to close it. [Gestures and shortcuts in Vietnamese](EXPRESSIVE.md)

## Checking a Windows x64 build

Run `tools\build.cmd` from the repository root with the MSVC x64 toolchain, Windows SDK, Rust, FFmpeg and the native build dependencies available. Run `ctest --test-dir out -C Release --output-on-failure` to repeat the offline suite. For a muted playback run, use `out\audio_test.exe --soak "path-to-song.mp3" 605 7`. Omit the final 7 for the baseline. Use a song at least 30 seconds long. The reported p95 measures the time from a speed update to seeing the changed rate at the WASAPI callback, excluding speaker latency.

## Portable Windows builds

Run `tools\build.cmd` for **Lite**. Both editions build the same player interface, Listen Together, Remix and Pulse from the current source. Lite keeps synchronized lyrics, word highlighting when timing is available, captions and sync controls. It uses the UI and system fonts. The kinetic renderer, effect catalog and dedicated lyric fonts are excluded.

Run `tools\build.cmd -DYADA_LYRIC_EFFECTS=ON` for **Full**, including animated lyrics, font selection and Furifont readings. A later run without flags selects Lite again.

The script runs the tests and writes `dist\YadaMusic-Lite.zip` or `dist\YadaMusic-Full.zip` alongside a matching unpacked folder. For an already configured CMake build, `cmake --build out --target portable` packages the selected edition without running tests.

## Licence and credits

YadaMusic for Windows is distributed under [GNU GPL v3](LICENSE). See the [third-party notices](licenses/) for component licences and [Android project credits](licenses/Upstream.md). Both editions include these notices under **Settings → About YadaMusic and shortcuts → Open-source licences**.
