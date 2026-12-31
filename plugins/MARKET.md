# Plugin Store and Windows SDK

Windows 2.7.0 includes an offline catalog and the public key for optional native packages. Open **Plugins**, choose an entry, read its code and permissions and confirm **Get** or **Install**. Native files download only when requested. **Refresh** checks the community Lua catalog and signed native offers. Installed modules work offline unless they need an external service.

### Update a plugin without reinstalling YadaMusic

On Windows 2.7.0 and later, open **Plugins**, click **Refresh** and select **Updates**. Choose **Update** on the plugin and confirm the permissions. The Store keeps matching settings and the previous package for rollback. No new player installer is needed for compatible packages. Refresh checks for offers without installing new code. An adjacent offline PluginStore folder takes precedence over GitHub.

See [YouTube Comments and Discord Rich Presence](SOCIAL.md) for live panels, background jobs and building optional social modules. The [design guide](DESIGN.md) covers both plugin types.

### Offline installation

Download one [offline kit](https://github.com/IKurokami/YadaMusic/tree/plugin-store) for a fresh portable copy. Extract the PluginStore folder next to YadaMusic.exe. Reopen the player and confirm installation in Plugins. A local PluginStore overrides online offers. With the player closed, move the folder away after installation to use normal online discovery. Keep other kits separate since each includes its own catalog. B-2 Spirit can already be enabled offline on Full.

In **Installed** disable or uninstall a module. Open its settings to roll back an update. For recovery run `YadaMusic.exe --safe-mode --plugins` after closing the player.

## Publish a reviewed C++ package

1. Review source, ownership, dependencies and distribution rights. Build from the reviewed revision. Update the version and manifest before signing. Create a staging feed outside the repository or in ignored output, seeded with the current **plugins/market.json** as **catalog.json**. Run the add command below using the matching private key kept outside the repository. Never regenerate the production key for an update.
2. Push new objects under **objects/SHA256** on the [plugin-store branch](https://github.com/IKurokami/YadaMusic/tree/plugin-store). Keep previously published objects available. For offline kits include a catalog containing just that package and its referenced objects under PluginStore.
3. Submit the resulting catalog as **plugins/market.json** on main. Verify with `py tests/store_release.py --online`. The embedded public key is **plugins/store-key.txt**. A clean build trusts this key by default. Existing build trees can reset a cached test key with `-UYADA_STORE_PUBLIC_KEY`.
4. Check installation, restart, safe mode, disable, re-enable, damaged files and removal using a disposable profile. For example, run `out/local/build/plugin_market_test.exe out/empty-profile online native-discord test` with a build pinned to the production public key.

## Build a test feed

Use an x64 MSVC developer shell with CMake, Ninja, Python with cryptography, and the project's normal Full dependencies. Keep signing keys private and outside source control, the feed, the CI logs and every archive. Generate a key once for a new test player. Subsequent plugins must be signed with that same key. An empty public key disables external native packages. A new signing identity requires a trusted player update.

~~~powershell
New-Item -ItemType Directory -Force out/local
$public = py tools/plugin_market.py init --key out/local/test.pem
cmake -S . -B out/local/build -G Ninja -DCMAKE_BUILD_TYPE=Release -DYADA_LYRIC_EFFECTS=ON -DYADA_BUILD_OSU_PLUGIN=ON "-DYADA_STORE_PUBLIC_KEY=$public"
cmake --build out/local/build --target YadaMusic osu_plugin plugin_market_test
$feed = "out/local/build/bin/PluginStore"
py tools/plugin_market.py add --project plugins/native/native-osu --bin out/local/build/bin/plugins/native-osu --market $feed --key out/local/test.pem
py tests/plugin_market.py out/local/build $feed out/local/test.pem
~~~

To add a second module, compile just its DLL, inspect the output and source, then sign the reviewed package. In the player use **Refresh**. The example registers a control in the normal music titlebar. Its placement is configurable.

~~~powershell
cl /nologo /std:c++20 /LD /MT /O2 /EHsc /Iplugins/sdk plugins/sdk/examples/transport/plugin.cpp /Fo:out/local/plugin.obj /Fe:out/local/plugin.dll /link /IMPLIB:out/local/plugin.lib
py tools/plugin_market.py add --project plugins/sdk/examples/transport --bin out/local --market $feed --key out/local/test.pem
~~~

The raw osu build archive is an intermediate artifact. To distribute locally copy **PluginStore** beside the player, with catalog.json and its objects together. The player only needs the public key. For Lua, put a complete reviewed API 1–3 catalog with a newer revision at **PluginStore/lua.json**. See [Lua permissions](API.md). Local refresh reads these files. Without a PluginStore directory, normal release builds check both GitHub catalogs.

## Review and trust

A native DLL runs with the user's Windows privileges. Review the entire source, build chain, dependencies and licenses before signing. For community contributions, use the merged review number as the manifest review value. Build from reviewed source. Never sign binaries submitted by an unknown party. A valid signature identifies the signer and protects package integrity. It does not isolate crashes, file access or hostile native code. Use sandboxed Lua where possible.

The [osu project](native/native-osu) shows the two JSON inputs. Use an ID beginning with native-, API 2, permission native, and a source field naming the entry source file. Supply the version, edition, attribution, manual review and options. Increment the semantic version on every change. The package.json project list embeds UTF-8 code and docs for inspection. Optional images lists lowercase PNG filenames including icon.png. The signed metadata must fit in 256 KiB. Payload names are plain filenames, up to 16 files of 64 MiB each, including plugin.dll. Ship any required notices with the payload. Link runtime dependencies statically where possible. The entry DLL uses the system-only dependency search path.

Each package carries a P-256 signature over sorted compact UTF-8 JSON without the signature field, including the SHA-256 of each payload. Use strings and integers in metadata. The Windows loader verifies with CNG, rechecks on restart and locks the installed files during use. The index is unsigned. Removing an entry prevents new discovery after refresh. Use the community block list for withdrawal. Offline clients cannot receive immediate withdrawals. A remote Lua catalog cannot supply native modules.

Installation stages files under the profile before committing plugins.json. The Store keeps the previous package for rollback and can launch an installed plugin without a feed. An older or conflicting version is rejected during refresh. A broken installation is disabled. Remove and reinstall to recover. The Rust renderer can retain global threads, so its DLL stays resident until exit. Files in use are collected on a later startup. Use a separate profile per running instance.

## ABI 1

Windows 2.8 appends optional snapshot and shape functions. Use [the size-checked C++ helpers](sdk/LIVE.md). The original event prefix and ABI number are unchanged.

Include [yada_plugin.h](sdk/yada_plugin.h). Export YadaPluginV1 and check abi and size before reading fields. Keep DllMain trivial. Events are synchronous on the UI thread. Do not block, propagate exceptions, retain host pointers or call host functions from other threads. Stop and join owned workers at shutdown. Updates and settings changes can produce another shutdown and startup pair.

- **startup** and **shutdown** manage module resources. Player notifications include track, page, playback, seek, volume, lyrics, audio, queue, liked, playlists, focus, blur and resize.
- **views** registers controls each frame. Use send with sidebar.add, an item ID, label and selected flag. The sidebar has four extension positions. titlebar.left and titlebar.right reserve space with an ID, accessible name and width in DIPs. Narrow windows may omit an accessory.
- **views** also accepts view.text, view.prefix, view.radius, view.ink, view.fill and view.paint with a selector as key. For colors use a numeric RGB value. For view.paint the value identifies a paint callback. See the [selector guide](NATIVE-VIEWS.md).
- **inspect** supports text queries against the built document. **paint** supplies target, width, height, hover, press and time. Use draw with UTF-8 text for a label or null for a rounded rectangle. Colors use ARGB. Use animate for another frame while motion is necessary.
- **activate** supplies the clicked item ID as target. Commands include play (toggle), mute, next, previous, toast (message in value) and navigate (page name in key). The reserved native-osu package uses osu.enable on startup and osu.open on activation. The player supplies the existing Full library surface, queue, Island, chart timing and rendering bridge.
- **query** returns a UTF-8 size including the terminator, or zero for absent or empty results. Keys include page, layout, dark, reduced, playing, muted, volume, position, duration, directory, track.title, track.artist, track.album, setting.NAME, text:SELECTOR and text during painting. The host copies a result only when capacity is sufficient.

The V1 boundary exposes the operations above. New host services or access to private C++ types still require a player change. The [built-in C++ API](API.md#native-extensions) remains separate.
