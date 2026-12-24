<div align="center">
  <h1>YadaMusic</h1>
  <p>Keep the song in view while you browse. Mix two tracks, follow the lyrics or invite friends to sing.</p>
  <p><strong><a href="https://yadamusic.pages.dev/">Explore YadaMusic</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/download/v2.0.0/YadaMusic-Full.zip">Windows Full</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/download/v2.0.0/YadaMusic-Lite.zip">Windows Lite</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0">Android &amp; iOS preview</a></strong></p>
  <a href="media/v2-riza.jpg"><img src="media/v2-riza.jpg" width="100%" alt="RIZA’s blue artist page beside Eve’s AIYOU in Now playing"></a>
  <a href="media/v2-artist.jpg"><img src="media/v2-artist.jpg" width="49%" alt="Elektronomia’s top songs with On &amp; On by Cartoon, Jéja and Daniel Levi"></a>
  <a href="media/v2-decks.jpg"><img src="media/v2-decks.jpg" width="49%" alt="On &amp; On and Sky High loaded on the two Remix decks"></a>
  <p><a href="https://yadamusic.pages.dev/features">See the gallery</a> &nbsp; · &nbsp; <a href="https://yadamusic.pages.dev/guide">User guide</a> &nbsp; · &nbsp; <a href="CHANGELOG.md">What changed</a></p>
</div>

## Get YadaMusic

| Platform | Download | What you get |
| --- | --- | --- |
| Windows x64 · **2.0.0 stable** | [Full ZIP · 59.8 MiB](https://github.com/IKurokami/YadaMusic/releases/download/v2.0.0/YadaMusic-Full.zip) | The complete player with animated lyrics, dedicated lyric fonts and Furifont readings. |
| Windows x64 · **2.0.0 stable** | [Lite ZIP · 7.1 MiB](https://github.com/IKurokami/YadaMusic/releases/download/v2.0.0/YadaMusic-Lite.zip) | The same player, rooms, Remix and Pulse with standard timed lyrics and word highlighting. |
| Android 8+ · **0.2.0 preview** | [APK · 4.7 MiB](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-Android-0.2.0-preview.apk) | A debug-signed test build with background playback, a local music scanner and Remix Studio. |
| iOS & iPadOS 18+ · **0.2.0 preview** | [Simulator · 8.2 MiB](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-iOS-0.2.0-Simulator.zip) · [Xcode project](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-iOS-0.2.0-source.zip) | An unsigned Simulator app for Mac. To run it on an iPhone or iPad, build and sign the project in Xcode. |

Download the SHA-256 checksums from the [Windows release](https://github.com/IKurokami/YadaMusic/releases/tag/v2.0.0) or the [mobile prerelease](https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0). [Earlier versions](https://github.com/IKurokami/YadaMusic/releases) are still available.

**On Windows**, extract the whole ZIP into a new folder and open `YadaMusic.exe`. Choose **Add music** for local files or **Home** to browse YouTube Music. Guest browsing works without an account. Sign in for your personal library.

**Upgrading from Pixel Music** brings your default library, playlists, saved mixes, preferences and imported lyrics into `%LOCALAPPDATA%\YadaMusic` on first launch. The old profile stays in place. Sign in again for personalized results. A custom `--profile` keeps its data separate.

**On mobile**, play your own audio, make playlists, reorder the queue and follow line-timed LRC lyrics. Android can browse the online catalog as a guest. iOS can save YouTube Music links and open them again. Online playback opens outside the app. The mobile previews do not yet include account sync, shared rooms, DJ decks or Pulse. See the [Android guide](android/README.md) and [iPhone and iPad guide](ios/README.md).

## Browse without losing your place

Open an artist on the left while the current track stays on the right. Hold a song to preview its credits, queue it next or save it to a playlist. Press **Esc** to step back. For a collaboration, select the artist names to see each artist separately.

<p align="center">
  <a href="media/v2-preview.jpg"><img src="media/v2-preview.jpg" width="49%" alt="Previewing On &amp; On over the library while Mortals stays in Now playing"></a>
  <a href="media/v2-queue.jpg"><img src="media/v2-queue.jpg" width="49%" alt="The Up next drawer beside a seven-song NCS library"></a>
</p>

- **Up next** lets you hold a row and drag it into place. **Play all next** and **Add all to queue** keep the displayed order, even when a song appears twice.
- **Local artist portraits** use `artist.jpg` next to a song or in the artist folder above an album. PNG and WebP work too.
- **Settings → General → Appearance** controls Liquid Glass blur and Reduce motion. Set blur to 0% for a clear preview or raise it to soften the background. [See the compact controls](media/v2-compact.jpg).
- **Lyrics** follow the current line and highlight words when the file includes word timing. The Full edition adds kinetic effects. [Lyrics and timing](LYRICS.md) · [Gestures and previews](EXPRESSIVE.md)

## Mix two tracks or save a sound

Press **Ctrl + R** to open Remix. In **Decks**, load a song on each side, set a cue, loop a section and use the crossfader. Open **DJ keys** with **Ctrl + /** to customize the two pad banks. [Deck layout](docs/DDJ-FLX4.md) · [Remix controls](REMIX.md)

![Sound Studio applying the Bass Club preset to Sky High with a ten-band equalizer](media/v2-studio.jpg)

Try **Studio → This song → Full mix → Lo-fi Café**. Switch to **EQ + bass** and select **Bass Club** to change the tone while keeping the tape effect. Hold **Compare** to hear the original. **Save as** stores a version for that track. Choose **All songs** to edit the shared default. Editing leaves the original files intact.

For headphone cueing, open **Settings → Playback → Audio devices**. Choose your speakers as **Main output**, a different device as **Second output** and **DJ cue** as the mode. Press **CUE** on the incoming deck to hear it before moving the crossfader. [Audio routing](REMIX.md#thiết-bị-âm-thanh)

## Listen together and sing

Press **Ctrl + T** on Windows. Select a network and choose **Create room** or **Create karaoke room**. Friends on the same LAN or VPN can use **Nearby rooms** or a private invite from **Ctrl + I**. Both Windows editions can join the same room.

<p align="center">
  <a href="media/v2-room.jpg"><img src="media/v2-room.jpg" width="49%" alt="The Listen together lobby with Blank by Disfigure and the upcoming tracks"></a>
  <a href="media/v2-karaoke.jpg"><img src="media/v2-karaoke.jpg" width="49%" alt="The karaoke room creation button beside Heroes Tonight by Janji and Johnning"></a>
</p>

Register for a solo, open a duet or join a partner. The host manages turns and can reduce vocals. Microphones start muted. **Ctrl + Shift + M** toggles sharing and **Hear myself** controls local monitoring. The backing track follows a shared clock. Live voices can still arrive late over a VPN. [Room setup and timing](LISTEN_TOGETHER.md)

## Find your way around

| Keys | Action |
| --- | --- |
| **F1** or **?** | Search keyboard shortcuts. |
| **Ctrl + K** | Search for music. |
| **Ctrl + J** | Open Control center. |
| **Ctrl + M** | Switch between recent pages. |
| **Ctrl + G** | Play [Pulse](PULSE.md) with the selected song. |
| **Shift + F10** | Open the menu for the focused item. |

<p align="center">
  <a href="media/v2-player.jpg"><img src="media/v2-player.jpg" width="49%" alt="Expanded Now playing with the sunset artwork of On &amp; On"></a>
  <a href="media/v2-about.jpg"><img src="media/v2-about.jpg" width="49%" alt="Settings and About showing YadaMusic Full 2.0.0 beside Heroes Tonight"></a>
</p>

The screenshots show real catalog entries and album artwork in YadaMusic for Windows. The downloads do not include the displayed tracks. [About the logo and the vinyl animation](docs/Brand.md)

## Build from source

On Windows, use MSVC with C++23 and the Windows SDK, CMake, Ninja, Rust with Cargo and FFmpeg. Run one of these commands from the repository root.

```bat
tools\build.cmd
tools\build.cmd -DYADA_LYRIC_EFFECTS=ON
```

The first command builds Lite and the second builds Full. Each runs tests and writes a portable ZIP and unpacked folder under `dist`. Add `-DYADA_INTERACTIVE_TESTS=ON` to include desktop interaction tests. Live and account tests are disabled by default. To repeat tests or package the configured edition, run the following commands in the build environment.

```bat
ctest --test-dir out --output-on-failure
cmake --build out --target portable
```

Build the [Android preview](android/README.md#build) with JDK 17 and the Gradle wrapper. On macOS, use Xcode 26.1 or later and run `sh ios/check.sh` for the [iOS checks](ios/README.md).

## License and credits

[GNU GPL v3](LICENSE) · [Third-party notices](licenses/) · [Upstream credits](licenses/Upstream.md)

Windows users can also open **Settings → About → Open-source licences**.
