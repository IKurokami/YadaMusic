<div align="center">
  <h1>YadaMusic</h1>
  <p>Keep the song—or its music video—in view while you browse. Mix two tracks, follow synced lyrics, or invite friends to sing and talk together.</p>
  <p><strong><a href="https://yadamusic.pages.dev/">Explore YadaMusic</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/download/v2.2.0/YadaMusic-Full.zip">Windows Full (2.2.0)</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/download/v2.2.0/YadaMusic-Lite.zip">Windows Lite (2.2.0)</a> &nbsp; · &nbsp; <a href="https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0">Android &amp; iOS preview</a></strong></p>
  <a href="media/v21-video-hero.jpg"><img src="media/v21-video-hero.jpg" width="100%" alt="YadaMusic 2.1.0 playing Blinding Lights official video dissolved into right-panel Now playing with a recessed volume bar and icon-only Image/Video toggle"></a>
  <a href="media/v21-video-lyrics.jpg"><img src="media/v21-video-lyrics.jpg" width="49%" alt="Apple Music lyrics view pairing live synced lyrics with the music video and icon-only Image/Video toggle"></a>
  <a href="media/v21-queue-pinned.jpg"><img src="media/v21-queue-pinned.jpg" width="49%" alt="Up next queue in right-panel Now playing shrinking the playing artwork and controls cleanly to the top"></a>
  <p><a href="https://yadamusic.pages.dev/features">See the gallery</a> &nbsp; · &nbsp; <a href="#whats-new-in-220">What’s new in 2.2.0</a> &nbsp; · &nbsp; <a href="https://yadamusic.pages.dev/guide">User guide</a> &nbsp; · &nbsp; <a href="CHANGELOG.md">Changelog</a></p>
</div>

## Get YadaMusic

**Windows 2.2.0 is now available (December 26, 2026).** [Check the SHA-256 sums](https://github.com/IKurokami/YadaMusic/releases/download/v2.2.0/SHA256SUMS-Windows.txt).

| Platform | Download | What you get |
| --- | --- | --- |
| Windows x64 · **2.2.0 stable** | [Full ZIP · 60.1 MiB](https://github.com/IKurokami/YadaMusic/releases/download/v2.2.0/YadaMusic-Full.zip) | The complete player with music videos, animated lyrics, dedicated lyric fonts and Furifont readings. |
| Windows x64 · **2.2.0 stable** | [Lite ZIP · 7.4 MiB](https://github.com/IKurokami/YadaMusic/releases/download/v2.2.0/YadaMusic-Lite.zip) | The same player, videos, rooms, Remix and Pulse with standard timed lyrics and word highlighting. |
| Android 8+ · **0.2.0 preview** | [APK · 4.7 MiB](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-Android-0.2.0-preview.apk) | A debug-signed test build with background playback, a local music scanner and Remix Studio. |
| iOS & iPadOS 18+ · **0.2.0 preview** | [Simulator · 8.2 MiB](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-iOS-0.2.0-Simulator.zip) · [Xcode project](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-iOS-0.2.0-source.zip) | An unsigned Simulator app for Mac. To run it on an iPhone or iPad, build and sign the project in Xcode. |

Download the SHA-256 checksums from the [Windows 2.2.0 release](https://github.com/IKurokami/YadaMusic/releases/tag/v2.2.0) or the [mobile prerelease](https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0). [Earlier versions](https://github.com/IKurokami/YadaMusic/releases) are still available.

**On Windows**, extract the whole ZIP into a new folder and open `YadaMusic.exe`. Choose **Add music** for local files or **Home** to browse YouTube Music. Guest browsing works without an account. Sign in for your personal library.

**Upgrading from Pixel Music** brings your default library, playlists, saved mixes, preferences and imported lyrics into `%LOCALAPPDATA%\YadaMusic` on first launch. The old profile stays in place. Sign in again for personalized results. A custom `--profile` keeps its data separate.

**On mobile**, play your own audio, make playlists, reorder the queue and follow line-timed LRC lyrics. Android can browse the online catalog as a guest. iOS can save YouTube Music links and open them again. Online playback opens outside the app. The mobile previews do not yet include account sync, shared rooms, DJ decks or Pulse. See the [Android guide](android/README.md) and [iPhone and iPad guide](ios/README.md).

## What’s new in 2.2.0

- **Swipe songs in the queue** to play one next or remove a single occurrence. Pull down to refresh online pages or open the Island mini-player.
- **Preview Liquid Glass** by holding the dimming slider. New profiles use the Apple Music lyrics list by default. You can switch back to Classic from the lyrics gear menu.
- **Start browsing while the library loads.** Windows prepares hardware rendering in the background. The player also limits cached artwork and shares buffered ranges between streaming readers.

[Full changelog](CHANGELOG.md) · [Download Windows 2.2.0](https://github.com/IKurokami/YadaMusic/releases/tag/v2.2.0)

## Windows 2.1.0 highlights

<p align="center">
  <a href="media/v21-video-expanded.jpg"><img src="media/v21-video-expanded.jpg" width="49%" alt="Expanded player playing Blinding Lights official video without a Liquid Glass frame"></a>
  <a href="media/v21-carousel.jpg"><img src="media/v21-carousel.jpg" width="49%" alt="Explore page featuring Material 3 Expressive multi-browse carousels on Moods &amp; genres and Trending"></a>
</p>
<p align="center">
  <a href="media/v21-settings-search.jpg"><img src="media/v21-settings-search.jpg" width="49%" alt="Settings search filtering for video and surfacing the Show music videos toggle"></a>
  <a href="media/v21-karaoke-voice.jpg"><img src="media/v21-karaoke-voice.jpg" width="49%" alt="Karaoke room with open Voice chat mode, Share mic, Local mic off and Voice levels"></a>
</p>

- **YouTube Music video playback**: Songs with an official video play synchronized, muted H.264 MP4 video directly inside right-panel Now playing, the expanded player, Cover Lyrics and Apple Music lyrics (collapsed bottom bar stays artwork-only). Toggle instantly between **Image** and **Video** using the icon-only switch, or disable videos globally in **Settings → Playback → Show music videos**.
- **Dissolved hero & recessed volume bar**: In basic right-panel Now playing, video flows seamlessly beneath the top bar buttons and dissolves downward into the controls with a recessed volume groove tucked inside the edge. Liquid Glass outer frames are removed across all video modes, with hover highlights and dwell previews suppressed on the bleeding hero surface.
- **Lean video RAM & minimize pause**: Default video targets are capped at 480p (Automatic) and 720p30 (High), downscaled straight into a single BGRA buffer (`640px` side panel, `1280px` expanded/lyrics) with reused MFT output buffers. Minimizing, hiding or occluding the window stops video decoding immediately and releases the decoder and GPU surface after 5 seconds idle or in Image mode.
- **Settings search**: Press **Ctrl + F** in **Settings** to filter across General, Playback, Library, Privacy and About by name, description or keywords. Press **Esc** to clear.
- **Pinned Up next & smoother lyrics motion**: Opening **Up next** in right-panel Now playing shrinks the live sleeve and pushes live controls to the top above the rising queue (removing the duplicate card inside the queue sheet), using a single-surface video morph. Switching between right-panel lyrics and **Apple Music** lyrics crossfades smoothly with artwork flight and playhead anchoring, and right-panel lyrics keep video running inside the compact 46×46 sleeve.
- **Material 3 Expressive carousels & adaptive skeletons**: Carousels on Home and Explore step smoothly through Large, Medium and thin Small trailing capsules. Vertical scroll compression and spring physics are sharper while unclipped rows stay crisp at 1.0×, and skeleton placeholders match shape kinds and decelerate gently as content loads.
- **Karaoke voice chat & 500% mic gain**: Enable open concurrent **Voice chat** inside Karaoke rooms so everyone can talk at once, boost individual remote microphones up to **500%**, and monitor **Voice sync** delay. Hosts also receive join and song request alerts in Dynamic Island and Windows tray notifications when minimized.
- **DJ Beat strip & offline deck video export**: Remix adds dual-lane beat alignment, quick mixer browsing, double-click **Load A / B** deck cloning, **Q** beat snap, **Key** pitch lock, and offline 1080p MP4 deck rendering via `--deck-audio` / `--deck-video` and [`tools/render_decks.py`](tools/render_decks.py) ([docs/deck-export.md](docs/deck-export.md)).

## Windows performance

These archived results cover Windows 2.0.0 only. They do not describe 2.2.0.

Baseline audio-only comparison measured on **Windows 2.0.0 (`d0d830c`)** — time to a visible search control and responsive window fell from **550 to 199 ms** for Full and **514 to 244 ms** for Lite.

| Windows player | Search visible | Idle RAM | Minimized RAM | Streaming RAM | Streaming CPU | CPU while scrolling and playing |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| **YadaMusic Full · 2.0.0 d0d830c** | **199 ms** | 33.8 MiB | 33.4 MiB | 44.3 MiB | 0.44% | 6.49% |
| **YadaMusic Lite · 2.0.0 d0d830c** | **244 ms** | 33.5 MiB | 33.2 MiB | 43.9 MiB | 0.45% | 6.51% |
| Full · [8210179](https://github.com/IKurokami/YadaMusic/commit/8210179fb7de703b18b174bbd36cd8596da64695) | 550 ms | 30.5 MiB | 30.0 MiB | 39.1 MiB | 0.47% | 7.77% |
| Lite · 8210179 | 514 ms | 32.2 MiB | 31.9 MiB | 38.5 MiB | 0.64% | 6.72% |
| [Aeri (ytm-rs) 0.5.0](https://github.com/grapedjuice/ytm-rs/releases/tag/v0.5.0) | 834 ms | 57.3 MiB | 57.1 MiB | 60.4 MiB | 0.41% | 0.85% |
| [SimpMusic 2.9.0](https://github.com/maxrave-dev/SimpMusic/releases/tag/v2.9.0) | 5,693 ms | 450.8 MiB | 408.1 MiB | 510.0 MiB | 4.76% | 6.18% |
| [YouTube Music](https://music.youtube.com/) · Chrome 159 | 2,456 ms | 422.4 MiB | 366.5 MiB | — | — | — |
| [Pear Desktop 3.12.1](https://github.com/pear-devs/pear-desktop/releases/tag/v3.12.1) | 5,845 ms | 828.4 MiB | 981.3 MiB | — | — | — |

We measured five warm launches per configuration on one Windows 11 laptop with an i5-12500H and 16 GiB RAM. Search visibility is a startup proxy. Results and artwork may still be loading. RAM is the median private working set of the process tree. CPU is the mean share of all 16 logical processors. Idle and minimized each cover two 12-second runs. Streaming covers one 14-second run of the same muted track per verified player, followed by a minimized run and 32 scroll events over 16 seconds. The lists differ across players.

SimpMusic used its original JAR and bundled Java runtime with an isolated launcher and first-run prompts disabled. Chrome ran in a separate app window. We excluded a blank Chrome playback window and a Pear advertisement (—). Pear's minimized RAM varied from 444 to 1,085 MiB across runs. [Offline report and 1,800 samples (ZIP)](https://github.com/IKurokami/YadaMusic/releases/download/v2.0.0/YadaMusic-Benchmark-d0d830c.zip)

## Browse without losing your place

Open an artist on the left while the current track stays on the right. Hold a song to preview its credits, queue it next or save it to a playlist. Press **Esc** to step back. For a collaboration, select the artist names to see each artist separately.

<p align="center">
  <a href="media/v2-preview.jpg"><img src="media/v2-preview.jpg" width="49%" alt="Previewing On &amp; On over the library while Mortals stays in Now playing"></a>
  <a href="media/v2-artist.jpg"><img src="media/v2-artist.jpg" width="49%" alt="Elektronomia’s top songs with On &amp; On by Cartoon, Jéja and Daniel Levi"></a>
</p>

- **Add to queue** puts songs below the playing track in the order you add them. **Play next** moves a selection to the front. After those songs finish, playback continues through **Autoplay** one track at a time. Hold and drag a row to change its position. Shuffle leaves queued songs in order.
- Choose a radio filter in **Up next** to refresh Autoplay from the playing track. The current song keeps playing. Earlier songs and manual picks keep their positions even if the new suggestions take a while to load.
- **Local artist portraits** use `artist.jpg` next to a song or in the artist folder above an album. PNG and WebP work too.
- **Settings → General → Appearance** controls **Liquid Glass dimming** and Reduce motion. Hold the slider to preview the change in the Island player or search panel. The thumb shows the current percentage. At 0% the original colours are preserved. Higher values darken the sharp backdrop and brighten text, icons and buttons inside the glass.
- **Lyrics** stay in Now playing while you browse. Select the microphone beside the timer, choose a timed line to seek, or press **Follow** to return to the current line. Under **Settings → Library → Lyrics sources**, pick a default or choose a source for one song — including local files, embedded tags, online services and a **Custom API** (SRT, WebVTT, QRC text, TTML and LRC supported). Choose **Classic** or **Apple Music** under **Lyrics list theme**. Full adds kinetic effects. [Lyrics and timing](LYRICS.md) · [Gestures and previews](EXPRESSIVE.md)

## Mix two tracks or save a sound

Press **Ctrl + R** to open Remix. In **Decks**, use **Find tracks** to search the library and load either deck. The two waveforms share a playhead with dual-lane beat alignment. Line up the beat markers by ear and sight, or press **Sync** on the incoming deck. Open **DJ keys** with **Ctrl + /** to customize the two pad banks. [Deck layout](docs/DDJ-FLX4.md) · [Remix controls](REMIX.md)

<p align="center">
  <a href="media/v21-decks-beatstrip.jpg"><img src="media/v21-decks-beatstrip.jpg" width="49%" alt="Remix two-deck mixer with dual waveforms, Beat FX, quick browsing and pitch lock"></a>
  <a href="media/v21-studio-blend.jpg"><img src="media/v21-studio-blend.jpg" width="49%" alt="Sound Studio blending Lo-fi Café with Bass Club EQ on a ten-band equalizer"></a>
</p>

Try **Studio → This song → Full mix → Lo-fi Café**. Switch to **EQ + bass** and select **Bass Club** to change the tone while keeping the tape effect. Hold **Compare** to hear the original. **Save as** stores a version for that track. Choose **All songs** to edit the shared default. Editing leaves the original files intact.

For headphone cueing, open **Settings → Playback → Audio devices**. Choose your speakers as **Main output**, a different device as **Second output** and **DJ cue** as the mode. Press **CUE** on the incoming deck to hear it before moving the crossfader. [Audio routing](REMIX.md#thiết-bị-âm-thanh)

## Listen together and sing

Press **Ctrl + T** on Windows. Select a network and choose **Create room** or **Create karaoke room**. Friends on the same LAN or VPN can use **Nearby rooms** or a private invite from **Ctrl + I**. Both Windows editions can join the same room.

<p align="center">
  <a href="media/v2-room.jpg"><img src="media/v2-room.jpg" width="49%" alt="The Listen together lobby with Blank by Disfigure and the upcoming tracks"></a>
  <a href="media/v21-about.jpg"><img src="media/v21-about.jpg" width="49%" alt="Settings and About showing YadaMusic Full 2.1.0 with search bar"></a>
</p>

Register for a solo, open a duet or join a partner. Turn on **Voice chat** so everyone can speak at once, and adjust individual participant mic levels up to **500%**. The host manages turns, receives live Dynamic Island / tray notifications for requests and joins, and can reduce vocals. Microphones start muted. **Ctrl + Shift + M** toggles sharing and **Hear myself** controls local monitoring. [Room setup and timing](LISTEN_TOGETHER.md)

## Find your way around

| Keys | Action |
| --- | --- |
| **F1** or **?** | Search keyboard shortcuts. |
| **Ctrl + F** | Search inside **Settings** (when Settings is open), or search music. |
| **Ctrl + K** | Search for music. |
| **Ctrl + J** | Open Control center. |
| **Ctrl + M** | Switch between recent pages. |
| **Ctrl + G** | Play [Pulse](PULSE.md) with the selected song. |
| **Ctrl + Shift + M** | Toggle room microphone in Karaoke. |
| **Shift + F10** | Open the menu for the focused item. |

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
