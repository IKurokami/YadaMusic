<div align="center">
  <h1>YadaMusic</h1>
  <p>Keep the song—or its music video—in view while you browse. Mix two tracks, follow synced lyrics, or invite friends to sing and talk together.</p>
  <p><strong><a href="https://yadamusic.pages.dev/">Explore YadaMusic</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/download/v2.3.0/YadaMusic-Full.zip">Windows Full (2.3.0)</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/download/v2.3.0/YadaMusic-Lite.zip">Windows Lite (2.3.0)</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0">Android &amp; iOS preview</a></strong></p>
  <a href="media/v230-full-osu.png"><img src="media/v230-full-osu.png" width="100%" alt="YadaMusic Full 2.3.0 with the local osu! library and a song expanded to show four difficulties"></a>
  <a href="media/v230-full-pulse.png"><img src="media/v230-full-pulse.png" width="49%" alt="Pulse showing the notes of a local osu! beatmap"></a>
  <a href="media/v230-lite-lyrics.png"><img src="media/v230-lite-lyrics.png" width="49%" alt="Word highlighting in YadaMusic Lite 2.3.0"></a>
  <p><a href="https://yadamusic.pages.dev/features">See the gallery</a> &nbsp; · &nbsp; <a href="#whats-new-in-230">What’s new in 2.3.0</a> &nbsp; · &nbsp; <a href="https://yadamusic.pages.dev/guide">User guide</a> &nbsp; · &nbsp; <a href="CHANGELOG.md">Changelog</a></p>
</div>

## Get YadaMusic

**Windows 2.3.0 is now available (December 27, 2026).** [Check the SHA-256 sums](https://github.com/IKurokami/YadaMusic/releases/download/v2.3.0/SHA256SUMS-Windows.txt).

| Platform | Download | What you get |
| --- | --- | --- |
| Windows x64 · **2.3.0 stable** | [Full ZIP · 66.1 MiB](https://github.com/IKurokami/YadaMusic/releases/download/v2.3.0/YadaMusic-Full.zip) | Video, Remix, karaoke, kinetic lyrics, Furifont and local osu! playback. The osu! scanner requires .NET Runtime x64 8 or later. |
| Windows x64 · **2.3.0 stable** | [Lite ZIP · 7.1 MiB](https://github.com/IKurokami/YadaMusic/releases/download/v2.3.0/YadaMusic-Lite.zip) | Audio playback, word highlighting, a ten-band EQ and shared listening rooms. |
| Android 8+ · **0.2.0 preview** | [APK · 4.7 MiB](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-Android-0.2.0-preview.apk) | A debug-signed test build with background playback, a local music scanner and Remix Studio. |
| iOS & iPadOS 18+ · **0.2.0 preview** | [Simulator · 8.2 MiB](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-iOS-0.2.0-Simulator.zip) · [Xcode project](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-iOS-0.2.0-source.zip) | An unsigned Simulator app for Mac. To run it on an iPhone or iPad, build and sign the project in Xcode. |

Download the SHA-256 checksums from the [Windows 2.3.0 release](https://github.com/IKurokami/YadaMusic/releases/tag/v2.3.0) or the [mobile prerelease](https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0). [Earlier versions](https://github.com/IKurokami/YadaMusic/releases) are still available.

**On Windows**, extract the whole ZIP into a new folder and open `YadaMusic.exe`. Choose **Add music** for local files or **Home** to browse YouTube Music. Guest browsing works without an account. Sign in for your personal library.

**Upgrading from Pixel Music** brings your default library, playlists, saved mixes, preferences and imported lyrics into `%LOCALAPPDATA%\YadaMusic` on first launch. The old profile stays in place. Sign in again for personalized results. A custom `--profile` keeps its data separate.

**On mobile**, play your own audio, make playlists, reorder the queue and follow line-timed LRC lyrics. Android can browse the online catalog as a guest. iOS can save YouTube Music links and open them again. Online playback opens outside the app. The mobile previews do not yet include account sync, shared rooms, DJ decks or Pulse. See the [Android guide](android/README.md) and [iPhone and iPad guide](ios/README.md).

## What’s new in 2.3.0

- **Full** finds local osu!stable and osu!lazer libraries. Pick a difficulty in the list or pull down the Island while an osu! track is playing. Release at the bottom to enter [Pulse](PULSE.md). The last song, individual difficulty choices and dropdown settings are saved.
- **Lite** keeps the ten-band equalizer, audio playback, lyrics and shared listening. Video, Remix, DJ decks, karaoke, Pulse and the animated refresh are available in Full.
- **Both editions** highlight timed words in the Apple Music lyrics view. Settings now includes a confirmed reset for the local profile.

[Full changelog](CHANGELOG.md) · [Download Windows 2.3.0](https://github.com/IKurokami/YadaMusic/releases/tag/v2.3.0)

<p align="center">
  <a href="media/v230-lite-home.png"><img src="media/v230-lite-home.png" width="49%" alt="Lite · Home and Now playing"></a>
  <a href="media/v230-lite-eq.png"><img src="media/v230-lite-eq.png" width="49%" alt="Lite · Ten-band equalizer"></a>
</p>

## Windows performance

Windows 11 Home build 26300, Core i5-12500H, 16 logical processors, 16 GB RAM, 200 Hz display. December 27, 2026. All results are from this PC.

| Windows player | Search ready | Idle MiB | Minimized MiB | Idle CPU |
| --- | ---: | ---: | ---: | ---: |
| YadaMusic Lite | 183 ms | 29.9 | 28.5 | 0.01% |
| YadaMusic Full | 186 ms | 29.8 | 28.2 | <0.01% |
| Aeri 0.5.0 | 459 ms | 54.7 | 54.5 | <0.01% |
| SimpMusic 2.9.0 | 5209 ms | 464.2 | 446.7 | 6.34% |
| Pear Desktop 3.12.1 | 2905 ms | 736.1 | 957.5 | 3.47% |

Search ready is the median of five warm launches until the search control appears and the window responds. RAM is median private working set across the process tree over two eight-second runs per state. A small CPU reading can round to zero.

[Playback, CPU, GPU, scrolling, exclusions and methodology](docs/MEMORY_BENCHMARKS.md) · [Offline report and CSV samples](https://github.com/IKurokami/YadaMusic/releases/download/v2.3.0/YadaMusic-Benchmark-2.3.0.zip)

## Browse without losing your place

Open an artist on the left while the current track stays on the right. Hold a song to preview its credits, queue it next or save it to a playlist. Press **Esc** to step back. For a collaboration, select the artist names to see each artist separately.

<p align="center">
  <a href="media/v230-lite-preview.png"><img src="media/v230-lite-preview.png" width="49%" alt="Lite · Track preview over the music library"></a>
  <a href="media/v230-full-artist.png"><img src="media/v230-full-artist.png" width="49%" alt="Full · Elektronomia beside Now playing"></a>
</p>

- **Add to queue** puts songs below the playing track in the order you add them. **Play next** moves a selection to the front. After those songs finish, playback continues through **Autoplay** one track at a time. Hold and drag a row to change its position. Shuffle leaves queued songs in order.
- Choose a radio filter in **Up next** to refresh Autoplay from the playing track. The current song keeps playing. Earlier songs and manual picks keep their positions even if the new suggestions take a while to load.
- **Local artist portraits** use `artist.jpg` next to a song or in the artist folder above an album. PNG and WebP work too.
- **Settings → General → Appearance** controls **Liquid Glass dimming** and Reduce motion. Hold the slider to preview the change in the Island player or search panel. The thumb shows the current percentage. At 0% the original colours are preserved. Higher values darken the sharp backdrop and brighten text, icons and buttons inside the glass.
- **Lyrics** stay in Now playing while you browse. Select the microphone beside the timer, choose a timed line to seek, or press **Follow** to return to the current line. Under **Settings → Library → Lyrics sources**, pick a default or choose a source for one song — including local files, embedded tags, online services and a **Custom API** (SRT, WebVTT, QRC text, TTML and LRC supported). Choose **Classic** or **Apple Music** under **Lyrics list theme**. Full adds kinetic effects. [Lyrics and timing](LYRICS.md) · [Gestures and previews](EXPRESSIVE.md)

## Mix two tracks or save a sound in Full

Press **Ctrl + R** to open Remix. In **Decks**, use **Find tracks** to search the library and load either deck. The two waveforms share a playhead with dual-lane beat alignment. Line up the beat markers by ear and sight, or press **Sync** on the incoming deck. Open **DJ keys** with **Ctrl + /** to customize the two pad banks. [Deck layout](docs/DDJ-FLX4.md) · [Remix controls](REMIX.md)

<p align="center">
  <a href="media/v230-full-decks.png"><img src="media/v230-full-decks.png" width="49%" alt="Full · DJ decks and mixer"></a>
  <a href="media/v230-full-studio.png"><img src="media/v230-full-studio.png" width="49%" alt="Full · Studio with Bass Club selected"></a>
</p>

Try **Studio → This song → Full mix → Lo-fi Café**. Switch to **EQ + bass** and select **Bass Club** to change the tone while keeping the tape effect. Hold **Compare** to hear the original. **Save as** stores a version for that track. Choose **All songs** to edit the shared default. Editing leaves the original files intact.

For headphone cueing, open **Settings → Playback → Audio devices**. Choose your speakers as **Main output**, a different device as **Second output** and **DJ cue** as the mode. Press **CUE** on the incoming deck to hear it before moving the crossfader. [Audio routing](REMIX.md#thiết-bị-âm-thanh)

## Listen together and sing

Press **Ctrl + T** on Windows. Select a network and choose **Create room** in either edition or **Create karaoke room** in Full. Friends on the same LAN or VPN can use **Nearby rooms** or a private invite from **Ctrl + I**. Both Windows editions can join the same room.

<p align="center">
  <a href="media/v230-lite-room.png"><img src="media/v230-lite-room.png" width="49%" alt="Lite · Shared listening room"></a>
  <a href="media/v230-full-karaoke.png"><img src="media/v230-full-karaoke.png" width="49%" alt="Full · Karaoke room setup"></a>
</p>

In Full, register for a solo, open a duet or join a partner. Turn on **Voice chat** so everyone can speak at once, and adjust individual participant mic levels up to **500%**. The host manages turns, receives live Dynamic Island / tray notifications for requests and joins, and can reduce vocals. Microphones start muted. **Ctrl + Shift + M** toggles sharing and **Hear myself** controls local monitoring. [Room setup and timing](LISTEN_TOGETHER.md)

[Check your edition and version in Settings → About](media/v230-full-about.png)

## Find your way around

| Keys | Action |
| --- | --- |
| **F1** or **?** | Search keyboard shortcuts. |
| **Ctrl + F** | Search inside **Settings** (when Settings is open), or search music. |
| **Ctrl + K** | Search for music. |
| **Ctrl + J** | Open Control center. |
| **Ctrl + M** | Switch between recent pages. |
| **Ctrl + G** | Return to the current osu! song and choose its [Pulse](PULSE.md) difficulty in Full. |
| **Ctrl + Shift + M** | Toggle room microphone in Karaoke. |
| **Shift + F10** | Open the menu for the focused item. |

The screenshots show real catalog entries and album artwork in YadaMusic for Windows. The downloads do not include the displayed tracks. [About the logo and the vinyl animation](docs/Brand.md)

## Build from source

On Windows, use MSVC with C++23 and the Windows SDK, CMake, Ninja, Rust with Cargo and FFmpeg. Full also requires a .NET SDK capable of building the bundled osu! indexer. Run one of these commands from the repository root.

```bat
tools\build.cmd
tools\build.cmd -DYADA_LYRIC_EFFECTS=ON
```

The first command builds Lite and the second builds Full. Each runs tests and writes a portable ZIP and unpacked folder under `dist`. Add `-DYADA_INTERACTIVE_TESTS=ON` to include desktop interaction tests. Live and account tests are disabled by default.

In this source tree, Lite plays audio, supports listening rooms and includes a 10-band equalizer. Pulling down refreshes the page immediately. Full also includes video, karaoke, Pulse, DJ and remix tools, animated refresh and kinetic lyrics. Both editions highlight words in the Apple Music lyrics view when word timings are available. Reduce motion disables the sweep.

The two editions share a local profile by default. **Settings → Privacy → Danger zone → Delete all app data** resets that profile for both editions. After confirmation the player restarts with an empty library. Original media files and online accounts are preserved.

To repeat tests or package the configured edition, run the following commands in the build environment.

```bat
ctest --test-dir out --output-on-failure
cmake --build out --target portable
```

Build the [Android preview](android/README.md#build) with JDK 17 and the Gradle wrapper. On macOS, use Xcode 26.1 or later and run `sh ios/check.sh` for the [iOS checks](ios/README.md).

## License and credits

[GNU GPL v3](LICENSE) · [Third-party notices](licenses/) · [Upstream credits](licenses/Upstream.md)

Windows users can also open **Settings → About → Open-source licences**.
