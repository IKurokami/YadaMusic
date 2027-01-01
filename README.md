# YadaMusic Plugin Store

[Windows 2.8.1](https://github.com/IKurokami/YadaMusic/releases/tag/v2.8.1) · [Hướng dẫn tiếng Việt](docs/VI.md) · [Developer guide](docs/DEVELOPMENT.md) · [Signed index](index.json)

## Install only what you choose

1. Open **Plugins → Discover** in Windows Full or Lite. The list works offline. **Refresh catalog** asks GitHub for the signed directory alone.
2. Pick a plugin. Check its version, permissions and linked source. **Get** opens a confirmation. **Download and enable** fetches that project's verified files. Native modules run with the player's Windows privileges.
3. In **Installed**, disable to keep settings, or uninstall to delete the package, previous version, settings, session and plugin-owned data. Windows may keep a file locked until a worker exits. The player retries cleanup at startup.

A former built-in registration can keep old settings while disabled. Confirm a fresh download to use it or uninstall to clear it. Spotify provides catalog integration. Audio comes from local files or YouTube Music matches.

| Plugin | Version | Edition | What it does | Files |
|---|---|---|---|---|
| [Discord Rich Presence](plugins/native/native-discord) | 1.0.1 | Full + Lite | Share listening status with Discord. | [Offline](offline/native-discord.zip) · [Source](source/native-discord.zip) |
| [Spotify](plugins/native/native-spotify) | 0.5.0 | Full + Lite | Browse Spotify and play local or YouTube Music matches. | [Offline](offline/native-spotify.zip) · [Source](source/native-spotify.zip) |
| [Titlebar Volume](plugins/native/native-titlebar) | 1.1.0 | Full + Lite | Check volume and toggle mute in the titlebar. | [Offline](offline/native-titlebar.zip) · [Source](source/native-titlebar.zip) |
| [Yada Fonts](plugins/native/native-fonts) | 1.1.0 | Full + Lite | Preview fonts for the interface, headings, songs and lyrics. | [Offline](offline/native-fonts.zip) · [Source](source/native-fonts.zip) |
| [Yada Remote](plugins/native/native-remote) | 1.3.0 | Full + Lite | Pair a browser on your local network to control playback. | [Offline](offline/native-remote.zip) · [Source](source/native-remote.zip) |
| [Yada Scrobbler](plugins/native/native-scrobbler) | 1.2.0 | Full + Lite | Keep a journal and optionally sync with Last.fm or ListenBrainz. | [Offline](offline/native-scrobbler.zip) · [Source](source/native-scrobbler.zip) |
| [Yada Smart Mix](plugins/native/native-smart-mix) | 1.1.0 | Full + Lite | Build live playlists with rules and listening history. | [Offline](offline/native-smart-mix.zip) · [Source](source/native-smart-mix.zip) |
| [Yada Visualizer](plugins/native/native-visualizer) | 1.1.0 | Full + Lite | Choose room effects. Karaoke requires Full. | [Offline](offline/native-visualizer.zip) · [Source](source/native-visualizer.zip) |
| [YouTube Comments](plugins/native/native-youtube-comments) | 1.1.0 | Full + Lite | Read comments on supported YouTube tracks. | [Offline](offline/native-youtube-comments.zip) · [Source](source/native-youtube-comments.zip) |
| [B-2 Spirit](plugins/entries/b2-spirit) | 1.1.0 | Full | Add an animated companion and refresh motion. | [Offline](offline/b2-spirit.zip) · [Source](source/b2-spirit.zip) |
| [osu](plugins/native/native-osu) | 1.3.0 | Full | Browse local beatmaps and use Pulse. | [Offline](offline/native-osu.zip) · [Source](source/native-osu.zip) |

## Offline use

Choose one **Offline** ZIP, check its [SHA-256](offline/SHA256SUMS.txt) and extract it next to a fresh portable `YadaMusic.exe`. Start the player, open Plugins and confirm the local installation. A sibling `PluginStore` folder selects that kit instead of GitHub. Close the player and move the kit away to restore online discovery. Back up other kits before replacing the folder. Uninstall leaves your own archives, extracted kits, music files and separate Studio projects alone.

The [source ZIPs](source/SHA256SUMS.txt) contain the published project and license, plus public SDK headers for native plugins. Use the [matching player tree](https://github.com/IKurokami/YadaMusic/tree/v2.8.1) for shared build dependencies. [Earlier offline kits](https://github.com/IKurokami/YadaMusic/tree/ab85d4c98eafdcda990588e5706d0e764347c69f/offline) remain available for the previous player.

## Distribution

The public [index](index.json) carries revision 10 and 11 listings. Each entry points to a manifest in `objects/` by SHA-256. Native manifests are also signed and point to individual binaries and notices. Objects are immutable. The player checks against its pinned public key. Source archives and offline archives are separate downloads. [Release process](docs/DEVELOPMENT.md#publish-a-store-revision) · [License](LICENSE)
