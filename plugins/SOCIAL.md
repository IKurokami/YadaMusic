# Social plugins for Windows

YadaMusic 2.7.0 supports two independent signed C++ plugins. Install either one from Plugins. Comments adds a sidebar item. Discord runs in the background. On version 2.7.0 use Installed → Discord Rich Presence → Settings. Hosts supporting background panels also offer connection status from Installed. The player already owns the YouTube Music track identity. Neither plugin needs credentials.

## YouTube Comments

Play or select a YouTube Music song. Open **Comments** from the sidebar. The plugin reads the current video ID on the panel event and updates when the track changes. It uses the exact video ID associated with the selected recording. A music video and an album track can have separate conversations. Choose Top or Newest, browse pages and open replies. Refresh reloads the discussion.

This reader uses YouTube's public web interface, which can change. It does not post comments. Some songs have no public thread. No title-based guessing is used for local files. Requests run on background workers without account cookies. Superseded results are discarded. On unload the host retains the module until outstanding work returns.

## Discord Rich Presence

Install **Discord Rich Presence** and open its Settings. Turn on **Share activity** to publish your listening status on Discord Desktop. The public Application ID for YadaMusic is prefilled. Leave Discord running and allow activity sharing in Discord's privacy settings. If needed, toggle Share activity or use Reconnect on hosts with a status panel.

Sharing and inclusion of non-YouTube tracks are off by default. **Cover art** uses a public YouTube Music cover, falling back to a video thumbnail. Local artwork is never uploaded. You can separately adjust artwork, timestamps, the listening link and pause behavior. The plugin sends data through local Discord IPC. It requires no bot token, client secret, OAuth session or remote relay. See [Discord RPC](https://docs.discord.com/developers/topics/rpc).

## Development

Use a player with the new panel and background API. Older preview builds lack these services. Follow the [local signing guide](MARKET.md). From the project root in a Visual Studio x64 developer shell, replace the include directory as needed.

~~~powershell
plugins\native\build-social.cmd out\local\build\include out\local\modules
foreach ($id in 'native-youtube-comments','native-discord') {
    py tools/plugin_market.py add --key out/local/test.pem --market out/local/build/bin/PluginStore --project "plugins/native/$id" --bin "out/local/modules/$id"
}
py tests/social_plugins.py out/local/modules
~~~

The final command makes live public discussion requests. It checks the Discord plugin with sharing off. The standalone tests use nlohmann/json from the build include directory.

~~~powershell
cl /std:c++20 /MT /EHsc /utf-8 /DNOMINMAX /Iout/local/build/include /Iplugins/native/native-discord tests/discord_presence.cpp /Fo:out/local/rpc.obj /Fe:out/local/rpc.exe
out/local/rpc.exe
cl /std:c++20 /MT /EHsc /utf-8 /DNOMINMAX /Iout/local/build/include /Iplugins/native/native-youtube-comments tests/youtube_comments.cpp /Fo:out/local/comments.obj /Fe:out/local/comments.exe /link winhttp.lib
out/local/comments.exe
~~~

The RPC test uses a private named pipe and never changes real Discord activity. The comments test fetches text metadata only.

## SDK additions

Include [yada.hpp](sdk/yada.hpp). Check Event::valid before using the optional ABI 1 tail.

- Read track.videoId for the active YouTube Music recording, track.artwork for the public artwork URL, track.online for network sources, panel to check if this module's panel is open and offline for the test network flag. On YadaMusic 2.7.0 the plugin briefly checks for late covers during layout. On hosts with background panels it can use track.cover and the artwork event instead.
- Register sidebar.comments or sidebar.audio in views. On activate send panel.open.
- On panel emit header, status, note, item and button rows. A button carries a positive integer slot and optionally the body primary. The host lays out text, controls, scroll and accessibility. On panel.action read the slot from target. Send top to reset scrolling or settings to open the plugin preferences.
- Event::work accepts a background function capturing owned data. It receives a wake callback that requests a repaint. Never capture the event, app pointer or query callbacks. Cancel outstanding work on shutdown. Wake is valid only until that function returns.

See the [native panel UI guide](PANEL-UI.md) for the responsive layout, custom regions, theme colors and sidebar symbols used in this preview.
