<div align="center">
  <h1>YadaMusic</h1>
  <p>Keep the song in view while you browse. Mix two tracks, follow the lyrics or invite friends to sing.</p>
  <p><strong><a href="https://yadamusic.pages.dev/">Explore YadaMusic</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/download/v2.0.0/YadaMusic-Full.zip">Windows Full</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/download/v2.0.0/YadaMusic-Lite.zip">Windows Lite</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0">Android &amp; iOS preview</a></strong></p>
  <a href="media/v2-riza.jpg"><img src="media/v2-riza.jpg" width="100%" alt="RIZA’s blue artist page beside Eve’s AIYOU in Now playing"></a>
  <a href="media/v2-artist.jpg"><img src="media/v2-artist.jpg" width="49%" alt="Elektronomia’s top songs with On &amp; On by Cartoon, Jéja and Daniel Levi"></a>
  <a href="media/v2-decks.jpg"><img src="media/v2-decks.jpg" width="49%" alt="On &amp; On and Sky High loaded on the two Remix decks"></a>
  <p><a href="https://yadamusic.pages.dev/features">See the gallery</a> &nbsp; · &nbsp; <a href="#windows-performance">Windows performance</a> &nbsp; · &nbsp; <a href="https://yadamusic.pages.dev/guide">User guide</a> &nbsp; · &nbsp; <a href="CHANGELOG.md">What changed</a></p>
</div>

## Get YadaMusic

**Windows 2.0.0 was rebuilt on December 24.** If you already have an earlier 2.0.0 ZIP, download it again for faster startup and synchronized lyrics in Now playing. [Check the new SHA-256 sums](https://github.com/IKurokami/YadaMusic/releases/download/v2.0.0/SHA256SUMS-Windows.txt).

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

## Windows performance

On our test laptop, the time to a visible search control and a responsive window fell from **550 to 199 ms** for Full and **514 to 244 ms** for Lite. Full used **5.2 MiB more private RAM** while streaming than the previous build.

| Windows player | Search visible | Idle RAM | Minimized RAM | Streaming RAM | Streaming CPU | CPU while scrolling and playing |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| **YadaMusic Full · d0d830c** | **199 ms** | 33.8 MiB | 33.4 MiB | 44.3 MiB | 0.44% | 6.49% |
| **YadaMusic Lite · d0d830c** | **244 ms** | 33.5 MiB | 33.2 MiB | 43.9 MiB | 0.45% | 6.51% |
| Full · [8210179](https://github.com/IKurokami/YadaMusic/commit/8210179fb7de703b18b174bbd36cd8596da64695) | 550 ms | 30.5 MiB | 30.0 MiB | 39.1 MiB | 0.47% | 7.77% |
| Lite · 8210179 | 514 ms | 32.2 MiB | 31.9 MiB | 38.5 MiB | 0.64% | 6.72% |
| [Aeri (ytm-rs) 0.5.0](https://github.com/grapedjuice/ytm-rs/releases/tag/v0.5.0) | 834 ms | 57.3 MiB | 57.1 MiB | 60.4 MiB | 0.41% | 0.85% |
| [SimpMusic 2.9.0](https://github.com/maxrave-dev/SimpMusic/releases/tag/v2.9.0) | 5,693 ms | 450.8 MiB | 408.1 MiB | 510.0 MiB | 4.76% | 6.18% |
| [YouTube Music](https://music.youtube.com/) · Chrome 159 | 2,456 ms | 422.4 MiB | 366.5 MiB | — | — | — |
| [Pear Desktop 3.12.1](https://github.com/pear-devs/pear-desktop/releases/tag/v3.12.1) | 5,845 ms | 828.4 MiB | 981.3 MiB | — | — | — |

We measured five warm launches per configuration on one Windows 11 laptop with an i5-12500H and 16 GiB RAM. Search visibility is a startup proxy. Results and artwork may still be loading. RAM is the median private working set of the process tree. CPU is the mean share of all 16 logical processors. Idle and minimized each cover two 12-second runs. Streaming covers one 14-second run of the same muted track per verified player, followed by a minimized run and 32 scroll events over 16 seconds. The lists differ across players.

SimpMusic used its original JAR and bundled Java runtime with an isolated launcher and first-run prompts disabled. Chrome ran in a separate app window. We excluded a blank Chrome playback window and a Pear advertisement (—). Pear's minimized RAM varied from 444 to 1,085 MiB across runs. [Explore the comparison](https://yadamusic.pages.dev/#performance) · [Offline report and 1,800 samples (ZIP)](https://github.com/IKurokami/YadaMusic/releases/download/v2.0.0/YadaMusic-Benchmark-d0d830c.zip)

## Browse without losing your place

Open an artist on the left while the current track stays on the right. Hold a song to preview its credits, queue it next or save it to a playlist. Press **Esc** to step back. For a collaboration, select the artist names to see each artist separately.

<p align="center">
  <a href="media/v2-preview.jpg"><img src="media/v2-preview.jpg" width="49%" alt="Previewing On &amp; On over the library while Mortals stays in Now playing"></a>
  <a href="media/v2-queue.jpg"><img src="media/v2-queue.jpg" width="49%" alt="The Up next drawer beside a seven-song NCS library"></a>
</p>

- **Up next** lets you hold a row and drag it into place. **Play all next** and **Add all to queue** keep the displayed order, even when a song appears twice.
- **Local artist portraits** use `artist.jpg` next to a song or in the artist folder above an album. PNG and WebP work too.
- **Settings → General → Appearance** controls Liquid Glass blur and Reduce motion. Set blur to 0% for a clear preview or raise it to soften the background. [See the compact controls](media/v2-compact.jpg).
- **Lyrics** stay in Now playing while you browse. Select the microphone beside the timer, choose a timed line to seek, or press **Follow** to return to the current line. Under **Settings → Library → Lyrics list theme**, choose **Classic** or **Apple Music**. Full adds kinetic effects. [Lyrics and timing](LYRICS.md) · [Gestures and previews](EXPRESSIVE.md)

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
