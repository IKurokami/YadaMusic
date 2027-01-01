# YadaMusic Plugin Store

[Hướng dẫn tiếng Việt](VI.md) · [Offline kits and source](https://github.com/IKurokami/YadaMusic/tree/plugin-store) · [Developer guide](DEVELOPMENT.md) · [Plugin Studio](STUDIO.md)

## Get a plugin

In Windows 2.8.1 open **Plugins → Discover** or **Settings → Plugins**. You can browse the included descriptions offline. **Refresh catalog** checks a signed list on GitHub. Select **Get** to see the permissions, version, size and source link. Confirm **Download and enable** to fetch that plugin. Native code runs with your Windows permissions.

| Plugin | Version | Edition | What it does |
|---|---|---|---|
| [Discord Rich Presence](native/native-discord) | 1.0.1 | Full + Lite | Share listening status with Discord. |
| [Spotify](native/native-spotify) | 0.5.0 | Full + Lite | Browse Spotify and play local or YouTube Music matches. |
| [Titlebar Volume](native/native-titlebar) | 1.1.0 | Full + Lite | Check volume and toggle mute in the titlebar. |
| [Yada Fonts](native/native-fonts) | 1.1.0 | Full + Lite | Preview fonts for the interface, headings, songs and lyrics. |
| [Yada Remote](native/native-remote) | 1.3.0 | Full + Lite | Pair a browser on your local network to control playback. |
| [Yada Scrobbler](native/native-scrobbler) | 1.2.0 | Full + Lite | Keep a journal and optionally sync with Last.fm or ListenBrainz. |
| [Yada Smart Mix](native/native-smart-mix) | 1.1.0 | Full + Lite | Build live playlists with rules and listening history. |
| [Yada Visualizer](native/native-visualizer) | 1.1.0 | Full + Lite | Choose room effects. Karaoke requires Full. |
| [YouTube Comments](native/native-youtube-comments) | 1.1.0 | Full + Lite | Read comments on supported YouTube tracks. |
| [B-2 Spirit](entries/b2-spirit) | 1.1.0 | Full | Add an animated companion and refresh motion. |
| [osu](native/native-osu) | 1.3.0 | Full | Browse local beatmaps and use Pulse. |

**Spotify 0.5.0** keeps the playback behavior of 0.2.0. You can sign in, browse your library and choose a track. Audio comes from a matching local file or YouTube Music. The recording may differ. Choose **Open in Spotify** for Spotify's own player.

## Manage installations

- **Installed → Settings** changes preferences, restores defaults, disables a plugin or uninstalls it. Disable preserves the download and data. Enable checks the existing files. If a file is missing or damaged, remove the plugin and reinstall it.
- **Updates** requires confirmation before a new version downloads. You can roll back one version without a network request. Rollback clears option overrides and keeps private data.
- **Uninstall** removes both installed versions, settings, plugin-specific local data and session files from this profile. If another process holds a file, the player queues cleanup and retries when the file is released or on a later startup. Your Studio source projects, separate kits, library files and external service accounts stay intact.
- An old built-in registration stays disabled until you choose to download the separate plugin or remove it. Older supported signed packages continue to use local files.
- For recovery, close the player and run `YadaMusic.exe --safe-mode --plugins`. Use **Disable all plugins** or uninstall a problem plugin. Back up your profile before repairing malformed data.

## Develop locally

Start in [Plugin Studio](STUDIO.md) or review the [design guide](DESIGN.md), [Lua tutorial](PACKAGES.md), [API reference](API.md), [C++ SDK](MARKET.md), [native views](NATIVE-VIEWS.md), [panel UI](PANEL-UI.md) and [live operations](sdk/LIVE.md).

Use `--plugin b2-spirit` or append `:settings`, `:docs` or `:code` to the ID. Before installing, inspect the project on GitHub. After installation, the Code tab and editable copy use the downloaded project. B-2 Spirit loads its Lua and PNG assets on demand and uses Full's shared aircraft renderer.

## Submit a plugin

1. Fork YadaMusic. Create a new folder under `plugins/entries/`. Use a lowercase ID beginning with a letter, up to 48 letters, digits or hyphens. The `native-` prefix is reserved.
2. Edit `plugin.json`. Match `id` to the folder and `author` to your GitHub login. Start at `1.0.0`. Choose `both`, `full` or `lite`. Supply the license, changes, description, category, settings, effects and minimum permissions. Include copyright and licensing details in the Lua header.
3. For API 3 include a manifest, a main script, and optional lowercase PNG, Lua and Markdown files. For API 2 edit `main.lua` using the [API reference](API.md). For API 1 submit only `plugin.json`. The publisher supplies `review`, `files` and `source`.
4. Test using a **new** temporary profile. Substitute your plugin ID and executable path. Run from the repository root with Python 3.10+.

```powershell
py tools/plugin_review.py preview b2-spirit out/test-spirit
YadaMusic.exe --profile "$PWD/out/test-spirit" --plugins
```

The preview tool writes a new profile and refuses to overwrite an existing directory. It validates source as data. Starting the player runs the plugin. Use a new test directory for each iteration. Close other instances first.

5. Open a pull request using the [plugin checklist](../.github/PULL_REQUEST_TEMPLATE/plugin.md) against `IKurokami/YadaMusic:main`. Change only one plugin's files. Explain the permissions, test steps, expected output and impact on playback. Include a screenshot for UI changes. The maintainer reviews the code and manually merges acceptable changes. For updates keep the same login and ID and increase the numeric three-part version. Leave the catalog unchanged.

C++ proposals require manual native code review. The [local Store](MARKET.md) loads signed V1 modules independently of player builds. See [Native extensions](API.md#native-extensions).

## Maintainer guide

- The [Community plugins workflow](../.github/workflows/plugins.yml) reviews PRs with the trusted base validator and read-only credentials. A maintainer merge can produce a catalog artifact for review. Signing remains a separate release step.
- Validate the merged submission with `py tools/plugin_review.py publish 123`, using the actual PR number. Run `py tools/plugin_review.py check` and `py tests/plugin_review.py`. Review the final diff, author, dependencies, license and permissions. Test each supported edition in a disposable profile.
- Follow [Publish a Store revision](DEVELOPMENT.md#publish-a-store-revision). The player reads the signed [directory](https://raw.githubusercontent.com/IKurokami/YadaMusic/plugin-store/index.json). The source catalog and legacy market files in this repository are publishing inputs.
- To withdraw a community entry, use `py tools/plugin_review.py block ID` with its ID and publish a new signed directory. Review remediation before using `unblock`. The change takes effect after a successful refresh or a player update.

The submission process takes inspiration from [Windhawk Mods](https://github.com/ramensoftware/windhawk-mods). YadaMusic uses its own plugin API. Shell mods remain separate.

## Testing motion locally

Run `plugin_test` for flight simulation, scroll direction, drag, roll buffering, reduced motion, preview bounds and Store transactions. Pass a test fixture from the retired preview as its only argument to check withdrawal in memory.

On a Full Release build, build the optional `companion_bench` target. It draws a 512 × 512 offscreen scene with hardware D3D11 and Direct2D. Each size gets 40 warm-up frames followed by 600 samples, waiting for GPU completion on each frame. Compare against 5 ms for 200 Hz. Run with other workloads idle. This measures the model draw path including synchronization, excluding Lua, player composition, presentation and the monitor.
