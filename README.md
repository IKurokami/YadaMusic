# YadaMusic Plugin Store

## Included in Windows 2.8.0 · Full and Lite

[Install Windows 2.8.0](https://github.com/IKurokami/YadaMusic/releases/tag/v2.8.0), open **Plugins → Discover** and select **Get**. The player already contains these optional plugins. It updates them with the app. Use the links below for setup guides and source files.

- [Yada Remote 1.2.0](https://github.com/IKurokami/YadaMusic/tree/v2.8.0/plugins/native/native-remote) · [Source ZIP](source/native-remote.zip)
- [Yada Scrobbler 1.1.0](https://github.com/IKurokami/YadaMusic/tree/v2.8.0/plugins/native/native-scrobbler) · [Source ZIP](source/native-scrobbler.zip)
- [Yada Visualizer 1.0.0](https://github.com/IKurokami/YadaMusic/tree/v2.8.0/plugins/native/native-visualizer) · [Source ZIP](source/native-visualizer.zip)

[Source checksums](source/SHA256SUMS.txt) · [Plugin Studio](https://github.com/IKurokami/YadaMusic/blob/v2.8.0/plugins/STUDIO.md)

The source ZIPs contain the corresponding plugin folder and license. Building these native integrations requires the [YadaMusic source tree](https://github.com/IKurokami/YadaMusic/tree/v2.8.0). For offline installation of these three plugins, use Full or Lite directly.

## Individual offline kits

Open Plugins in YadaMusic 2.7.0 or newer to install one item. The app checks the signature and hashes before loading native code. You can also download a single offline kit for a fresh portable folder. Extract it beside YadaMusic.exe, reopen Plugins and select Get. An adjacent PluginStore folder overrides online discovery. Close the player and move that folder away to return to GitHub updates. B-2 Spirit already ships as a selectable Lua package with the player.

[Source, permissions and developer guide](https://github.com/IKurokami/YadaMusic/tree/main/plugins)

- [osu 1.2.0](offline/native-osu.zip) · full
- [Discord Rich Presence 1.0.1](offline/native-discord.zip) · both
- [YouTube Comments 1.1.0](offline/native-youtube-comments.zip) · both
- [B-2 Spirit](offline/b2-spirit.zip) · full
