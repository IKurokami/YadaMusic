# Designing a YadaMusic plugin

[Store and submissions](README.md) · [Lua reference](API.md) · [Package tutorial](PACKAGES.md) · [Windows SDK](MARKET.md) · [Native views](NATIVE-VIEWS.md)

## Choose the smallest useful interface

| Goal | Starting point | Where it runs |
| --- | --- | --- |
| Offer a palette or a simple declarative option | Manifest and effects in [API.md](API.md) | Player applies approved values |
| Add controls, a page, a multi-file companion or a music source | [Lua API 3](PACKAGES.md) and [B-2 Spirit](entries/b2-spirit) | Restricted Lua environment |
| Add a native sidebar panel or talk to a desktop service | [YouTube Comments](native/native-youtube-comments), [Discord](native/native-discord), [SDK](sdk/yada.hpp) | Signed Windows x64 module with full process access |
| Request space in the title bar or customize a component | [Selectors and slots](NATIVE-VIEWS.md) | Reviewed C++ extension within the supported interface |

Start with one user action. A good first PR adds one capability and asks for only the permissions that action requires. New host services require a player release. Packages using existing services can ship independently.

## Make it discoverable

- Pick a stable lowercase ID. Include the edition, semantic version, author, license, category and one sentence describing what changes after installation. Use the changes field to explain what an update will do.
- Design for a short first line. Put usage, privacy, recovery and limitations in the documentation. Include the source files that produced the package. Only include artwork you can distribute.
- Use **Overview** for the decision to install, **Settings** for persistent choices, **Docs** for instructions and **Code** for inspection. Avoid asking for credentials or copying a second app title bar.
- Use host controls and label each action. Test narrow and wide windows, both layouts, dark and light palettes, reduced motion, keyboard focus and display scaling. Keep the song title readable when a sidebar or the player changes size.

![Store overview](../media/v270-store.png)
![Package source browser](../media/v270-code.png)

## Prototype in a clean profile

Copy the [minimal package](PACKAGES.md) to `plugins/entries/my-controls`. Replace the example author with your GitHub login. From the repository root in PowerShell, with Python 3.10 or newer, run

```powershell
$profile = Join-Path $PWD ("out/preview-" + [guid]::NewGuid())
py tools/plugin_review.py preview my-controls $profile
& "C:\path\to\YadaMusic.exe" --profile $profile --plugins
```

The preview stays local. Test with no song, a paused song and a track change. Disable the plugin in the middle of its work, then start the player again. Test an invalid value, an offline request and an older saved setting. Document expected results in the PR. The [submission checklist](../.github/PULL_REQUEST_TEMPLATE/plugin.md) covers licensing, access and rollback.

## Respect playback and shutdown

Paint callbacks should read a prepared snapshot. Move I/O, network requests and file indexing off the rendering thread. Associate each response with a track ID or generation so a late response cannot replace newer data. Release resources on disable. Never keep borrowed host pointers across callbacks. For native modules, see the panel and worker examples in [SOCIAL.md](SOCIAL.md). Use the host job API to keep module lifetime tied to callbacks.

Keep sharing opt-in. Explain destinations and data sent. A native module has the same privileges as the player. Signing authenticates the reviewed package and provides no isolation. If a plugin prevents startup, close the player and launch `YadaMusic.exe --safe-mode --plugins`.

## Review and release

Community Lua PRs change one folder under `plugins/entries`. The trusted validator checks submissions as data. The maintainer reviews and merges manually. [Publishing rules](README.md#maintainer-guide) explain catalog updates and withdrawals. Native changes go through a separate source PR and an offline signing step described in [MARKET.md](MARKET.md). CI never receives either production private key.

The [Windows workflow](../.github/workflows/windows.yml) validates package signatures, builds two native clients, tests a private IPC endpoint and checks updater recovery. Use **Actions → Windows and plugin SDK → Run workflow** for Full and Lite portable builds. These artifacts are for testing. The maintainer separately prepares the signed Windows update manifests and release installers.
