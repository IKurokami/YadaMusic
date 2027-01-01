# Plugin development for Windows 2.8.1

[Public Store](https://github.com/IKurokami/YadaMusic/tree/plugin-store) · [Player source](https://github.com/IKurokami/YadaMusic/tree/v2.8.1) · [SDK](https://github.com/IKurokami/YadaMusic/tree/main/plugins/sdk) · [Studio](https://github.com/IKurokami/YadaMusic/blob/main/plugins/STUDIO.md)

## What ships in the player

Full and Lite include an offline list of signed descriptions, the trust key, the Lua runtime, developer headers and shared UI and playback services. Neither player needs the implementation folders under `plugins/native` or `plugins/entries` to build the `YadaMusic` target. The optional publication targets and their source tests use those folders.

The default Store uses `https://raw.githubusercontent.com/IKurokami/YadaMusic/plugin-store/`. Starting a fresh profile reads the embedded index. Refresh requests only `index.json`. An explicit installation or update fetches the selected manifest at `objects/<sha256>`, verifies the listing and reads its named artifacts. Enabling a downloaded plugin uses verified local files. A missing DLL requires a repair by the user. The installer, automatic updater, catalog refresh and ordinary launches never fetch plugin payloads. An enabled plugin may make its own runtime requests, for example to load album artwork.

## Choosing a host API

Start with the smallest contract for the job. A plugin that uses existing operations can update independently. New rendering surfaces, service versions and host adapters still require a player release.

| Requirement | Contract | Reference |
|---|---|---|
| Style or player order | Declarative API 1 | [Effects](https://github.com/IKurokami/YadaMusic/blob/main/plugins/API.md) |
| Scripted events, panels, images and motion | API 2 Lua or a multi-file API 3 package | [B-2 Spirit](https://github.com/IKurokami/YadaMusic/tree/plugin-store/plugins/entries/b2-spirit) |
| Panels, sidebar, titlebar, media controls and drawing | Native ABI 1, `YadaPluginV1` | [Example](https://github.com/IKurokami/YadaMusic/tree/plugin-store/plugins/native/native-titlebar) |
| Audio snapshots, heartbeat, queue and room effects | Size-checked live operations | [Live SDK](https://github.com/IKurokami/YadaMusic/blob/main/plugins/sdk/LIVE.md) |
| Private state across package updates | `data-v1` and `data.directory` | Spotify, Yada Scrobbler |
| Catalog, account summary, cancellation and cover art | `catalog-v1`, `YadaCatalogV1` and `YadaCancelV1` | Spotify |
| Bounded playlist selection | `mix-v1` and `YadaMixV1` | Yada Smart Mix |
| Font roles | `fonts-v1` and `YadaFontsV1` | Yada Fonts |
| Supervised renderer process | `surface-v1`, `YadaSurfaceV1` | Full's osu integration |

### Implement a provider

Use [yada_providers.h](https://github.com/IKurokami/YadaMusic/blob/main/plugins/sdk/yada_providers.h) and list the required services in `plugin.json`. The host rejects unknown service versions and missing required exports. Keep ABI 1 function pointers, buffers and context values inside their documented lifetimes. Never pass a C++ container, allocation to be freed by the other side, or exception across this boundary.

- **Catalog.** A host worker calls the provider with an operation, UTF-8 JSON arguments, a stop callback and a reply callback. Return exactly one nonempty reply of up to 16 MiB. Structured calls use `{"result":[...]}` or `{"error":"..."}`. The account summary and binary artwork have separate handlers. The host copies the reply synchronously. Cancellation can race completion. Honor `stopped`, handle repeated cancellation and forget the request before the call returns. Keep credentials inside the module. See [client](https://github.com/IKurokami/YadaMusic/blob/main/src/ui/catalog_client.h) and [provider](https://github.com/IKurokami/YadaMusic/blob/main/plugins/native/native-spotify/plugin.cpp).
- **Data.** `directory` locates the verified package. Treat it as read-only. Use `data.directory` for private state in the current profile. Close writers at shutdown. Spotify stores its session there and Scrobbler keeps its journal there. A native DLL runs with the user's Windows privileges. These paths are storage conventions. Windows still grants the DLL the host process's access.
- **Selection.** `YadaMixV1` validates the filter rules and returns a job. Feed borrowed song records to `consider`, write ordered IDs into the fixed-capacity output with `finish`, and call `release` once on every success, error or cancellation path. The host owns the library, UI, playback and history database. The module owns rule evaluation, filtering and ordering.
- **Fonts.** The module maps the four settings `interface`, `headings`, `songs` and `lyrics` to host-provided font IDs. The player resolves installed fonts, draws previews and resets roles when the module is disabled.
- **Surface.** The current worker protocol is reserved for `native-osu`. Full pins the signed DLL, worker and renderer files. The child receives an inherited mapping, two events and a parent handle. Open, frame and close requests share one bounded pixel buffer. The worker exits when the parent goes away. The host keeps navigation, chart timing and the visible surface.

Native providers are separate downloads. Some UI remains specific to the feature. In particular, the player still renders Spotify pages, the mix editor, font previews and Pulse. Adding a second catalog provider with a new UI requires a matching host adapter. Simply choosing another ID does not grant the integrations reserved for the reviewed modules.

## Profile and removal

| Location under the current profile | Purpose |
|---|---|
| `plugin-index.json` | Last verified online directory. Contains listings only. |
| `plugins.json` | Installed manifests, editable settings, local data, optional previous version and Studio references. An installed Lua project's source lives here. |
| `PluginPackages/<digest>/` | Verified native files and `receipt.json`. The digest identifies the authenticated native manifest. |
| `plugin-data/<id>/` | Provider-owned session, journal and caches. |
| `PluginCleanup/<id>.json` | Temporary cleanup intent if a worker or another process still has a file open. |
| `PluginProjects/dev-…/` | User-owned Studio source and local builds. |

Disable cancels work and preserves the installation. An update keeps one previous version for offline rollback. Rollback clears setting overrides. Removal drops the current and previous manifest, private data and installed files. The player also removes owned osu cache entries, map preferences and Smart Mix activity. Failed changes preserve the last committed profile. A locked file may remain until the last handle closes or a later startup. Uninstall leaves user-created projects, external beatmaps, music, manually downloaded archives and independent offline kits intact. It cannot recall information already sent to a remote service.

The player accepts up to 32 installed entries. Older unsigned built-in registrations stay disabled until the user explicitly downloads the new package or removes them. A valid signed installation can still load from local files after upgrading. Use `YadaMusic.exe --safe-mode --plugins` for recovery.

## Publish a Store revision

Run the following commands from the **player** repository in a VS 2022 x64 developer shell with a configured Full build. The Store worktree must be a separate checkout of `plugin-store`. Use Python 3.10 or later with `cryptography` supporting deterministic ECDSA. Only a release maintainer with the matching signing key can publish a trusted revision.

1. Review source, permissions, licensing and dependencies. For a community submission, validate the merged PR with `py tools/plugin_review.py publish 123` using its real PR number. Inspect `plugins/catalog.json`. A merge alone never publishes executable content.
2. For native projects, increase the three-part version whenever changing code, metadata or binaries. Declare source and payload filenames in `package.json`. List rebuilt modules in `plugins/store-projects.json`. The older signed `plugins/market.json` supplies the reviewed Discord and YouTube Comments packages and selected osu dependencies. Unchanged versions reuse the exact signed binaries. The publisher rejects changed source under an old version.
3. Build the modules separately and stage a fresh signed revision. The example assumes the sibling worktree is named `MusicPlayer-Store`. Keep the private key outside both trees. Use a new output directory and a strictly higher revision each time.

```powershell
$store = (Resolve-Path ../MusicPlayer-Store).Path
$revision = (Get-Content "$store/index.json" -Raw | ConvertFrom-Json).revision + 1
$stage = "out/store-$revision"
cmake --build out/Full --target store_plugins store_lifecycle_test
py tools/plugin_review.py check
py tests/plugin_review.py
py tools/plugin_store.py --base $store --bin out/Full/store-packages --output $stage --revision $revision --key "$env:LOCALAPPDATA/YadaMusic-Signing/store-v1.pem"
py tests/store_release.py --store $stage
```

4. Check every change to `index.json` and the two sets of archives. Update `plugins/store-index.json` on the player branch from the approved stage for the next player build. Rebuild both editions. Merge the stage into the Store worktree while preserving all historical hash objects and existing documentation. Update the Store README and guides. The optional third argument in the lifecycle test exercises upgrade and rollback from the previous signed feed, which needs its old objects in the worktree.

```powershell
cmake --build out/Full --target YadaMusic store_lifecycle_test
cmake --build out/Lite --target YadaMusic store_lifecycle_test
py tests/store_release.py --store $store --player out/Full/bin/YadaMusic.exe
py tests/store_release.py --store $store --player out/Lite/bin/YadaMusic.exe
out/Full/store_lifecycle_test.exe $store plugins/market.json
out/Lite/store_lifecycle_test.exe $store
```

5. Review the staged Git files for both branches. Publish **plugin-store first**, verify the raw GitHub files, then publish the matching player source. The lifecycle test executes signed DLLs. Run it only for trusted releases in a disposable test environment. The Python verifier reads the data without executing the packages.

```powershell
py tests/store_release.py --online
out/Full/store_lifecycle_test.exe --online
out/Lite/store_lifecycle_test.exe --online
```

The signed directory uses schema 2. Native packages also carry a separate P-256 signature. Hashes cover exact object bytes. Preserve object names and line endings. Never reuse a published revision for changed contents. To withdraw a package, remove its listing and add the ID to the next signed blocked list. A disconnected client learns of withdrawals after a successful refresh or a player update.
