# YadaMusic Plugin Store

Use [Plugin Studio](STUDIO.md) to create, edit and install a project locally on Windows. [Yada Remote](native/native-remote) is a working example of a C++ plugin with a phone browser interface.

Windows 2.8.0 adds [live audio, room artwork, playback and deck controls](sdk/LIVE.md). [Yada Visualizer](native/native-visualizer) uses these APIs on both editions, with a separate Karaoke setting on Full. [Yada Scrobbler](native/native-scrobbler) keeps a local journal on both editions, with optional Last.fm and ListenBrainz sync.

[Native panels and sidebar symbols](PANEL-UI.md) in Windows 2.7.1 add tabs, conversation rows, theme colors and custom drawing. Check `event.panelUI()` before using panel UI 2. ABI 1 remains compatible with 2.7.0.

[Design guide](DESIGN.md) · [Lua tutorial](PACKAGES.md) · [C++ SDK](MARKET.md) · [Offline kits](https://github.com/IKurokami/YadaMusic/tree/plugin-store)

Open **Plugins** on the left of the player or use **Settings → Plugins**. Discover and Categories work offline. Refresh checks the local PluginStore when present. Otherwise it checks both GitHub catalogs. Remote, Scrobbler and Visualizer ship with both editions and can be enabled with **Get**. External native modules are signed and downloaded individually when you confirm installation. Review the source and permissions before installing or updating.

In **Installed**, open the plugin's Settings to change values, restore defaults, disable, uninstall or return to the previous version. Rollback clears option overrides and keeps private plugin data. Uninstall removes the previous version, settings and data. Conflicting accents use the last active entry in catalog order. High contrast takes priority.

For recovery, close the player and run `YadaMusic.exe --safe-mode --plugins`. This skips activation for one run. Disable the offending plugin or use **Disable all plugins** at the bottom of Installed. Back up the profile before repairing a malformed `plugins.json`. Local installation state is trusted profile data. Avoid importing someone else's profile.

## Development build

[API 3](API.md) packages add a dedicated Overview, Settings, Docs and Code view. Start the player with `--plugin b2-spirit` or append `:settings`, `:docs` or `:code` to the ID. Source and documentation can be read before installation.

[B-2 Spirit](entries/b2-spirit) is the current example. It uses the 3D mesh in Full and requires no external images at runtime. In Full, open Plugins → B-2 Spirit, select Get and confirm. The aircraft banks during pursuit, boosts on a held click and rolls on scroll. It takes over the standard refresh flight and returns while the page settles. Lite can browse the package but does not ship the aircraft renderer.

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

- Before opening submissions, protect `main`, require [code owner review](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-code-owners), dismiss stale approvals and restrict direct pushes. [CODEOWNERS](../.github/CODEOWNERS) requests review by @IKurokami. Repository settings control enforcement.
- [Community plugins](../.github/workflows/plugins.yml) uses the base validator with a read-only token for PRs. It reads Git blobs without executing contributor Lua. Checks cover changed files, author, version, metadata, size, paths, permissions and ownership. Review the final diff and license, reject obfuscated code and unnecessary access, and test supported editions with disposable profiles.
- After an owner merge the publisher checks the merged PR identity and compares the submitted package with main. It writes only `plugins/catalog.json`, increments its revision and pushes a separate commit. No publication occurs on a direct source push. Use **Actions → Community plugins → Run workflow** on main with the merged PR number to retry a failed or concurrent publication.
- If branch rules prohibit the bot push, leave them in place. On an up-to-date main checkout with authenticated GitHub CLI, run `py tools/plugin_review.py publish 123` with the actual merged PR number. Inspect the diff and submit that single file through the protected branch process. Use `py tools/plugin_review.py check` to verify the catalog and `py tests/plugin_review.py` to test policy.
- To withdraw a plugin run `py tools/plugin_review.py block b2-spirit`, inspect and publish the catalog diff. Use `unblock` after remediation. Blocked IDs cannot be installed or enabled. Withdrawal reaches clients on their next successful manual refresh or in a build containing it. Offline copies cannot receive an immediate withdrawal.
- The [official catalog](https://raw.githubusercontent.com/IKurokami/YadaMusic/main/plugins/catalog.json) includes the source and PR number. The player uses bundled data and newer cached revisions in `plugin-catalog.json`. It rejects downgrades and changed packages reusing the same version. Publication trusts main and HTTPS. Lua packages have no separate signature. Native modules use the separate signed market. A profile holds up to 32 installs. The feed supports 256 entries and 2 MiB.

The contributor flow takes inspiration from [Windhawk Mods](https://github.com/ramensoftware/windhawk-mods). YadaMusic plugins use their own API. Windhawk shell mods remain separate.


## Testing motion locally

Run `plugin_test` for flight simulation, scroll direction, drag, roll buffering, reduced motion, preview bounds and Store transactions. Pass a test fixture from the retired preview as its only argument to check withdrawal in memory.

On a Full Release build, build the optional `companion_bench` target. It draws a 512 × 512 offscreen scene with hardware D3D11 and Direct2D. Each size gets 40 warm-up frames followed by 600 samples, waiting for GPU completion on each frame. Compare against 5 ms for 200 Hz. Run with other workloads idle. This measures the model draw path including synchronization, excluding Lua, player composition, presentation and the monitor.
