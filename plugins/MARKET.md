# Plugin Store and Windows SDK

[Install, update and remove plugins](README.md) · [Offline kits and source archives](https://github.com/IKurokami/YadaMusic/tree/plugin-store) · [Develop, test and submit](DEVELOPMENT.md)

Windows 2.8.1 ships a signed listing and public key. Browsing a fresh profile works offline. **Refresh catalog** checks `index.json`. **Get** opens a review page. Confirm **Download and enable** to download the manifest and payload from GitHub. The host verifies the package before activating it. Disabling keeps the files and settings. Uninstall removes this profile’s current and previous packages and private data, retrying files that are still locked.

Build and test changes locally in [Plugin Studio](STUDIO.md). See the [developer guide](DEVELOPMENT.md) for the review process, package format, host services, validation and publication. Keep signing material outside the repository.

## ABI 1

Windows 2.8 appends optional snapshot and shape functions. Use [the size-checked C++ helpers](sdk/LIVE.md). The original event prefix and ABI number are unchanged.

Include [yada_plugin.h](sdk/yada_plugin.h). Export YadaPluginV1 and check abi and size before reading fields. Keep DllMain trivial. Events are synchronous on the UI thread. Do not block, propagate exceptions, retain host pointers or call host functions from other threads. Stop and join owned workers at shutdown. Updates and settings changes can produce another shutdown and startup pair.

- **startup** and **shutdown** manage module resources. Player notifications include track, page, playback, seek, volume, lyrics, audio, queue, liked, playlists, focus, blur and resize.
- **views** registers controls each frame. Use send with sidebar.add, an item ID, label and selected flag. The sidebar has four extension positions. titlebar.left and titlebar.right reserve space with an ID, accessible name and width in DIPs. Narrow windows may omit an accessory.
- **views** also accepts view.text, view.prefix, view.radius, view.ink, view.fill and view.paint with a selector as key. For colors use a numeric RGB value. For view.paint the value identifies a paint callback. See the [selector guide](NATIVE-VIEWS.md).
- **inspect** supports text queries against the built document. **paint** supplies target, width, height, hover, press and time. Use draw with UTF-8 text for a label or null for a rounded rectangle. Colors use ARGB. Use animate for another frame while motion is necessary.
- **activate** supplies the clicked item ID as target. Commands include play (toggle), mute, next, previous, toast (message in value) and navigate (page name in key). The reserved native-osu package uses osu.enable on startup and osu.open on activation. The player supplies the existing Full library surface, queue, Island, chart timing and rendering bridge.
- **query** returns a UTF-8 size including the terminator, or zero for absent or empty results. Keys include page, layout, dark, reduced, playing, muted, volume, position, duration, directory, track.title, track.artist, track.album, setting.NAME, text:SELECTOR and text during painting. The host copies a result only when capacity is sufficient.

Use the [host API reference](API.md) to check the available commands. Adding a new service or rendering surface requires a compatible player update.
