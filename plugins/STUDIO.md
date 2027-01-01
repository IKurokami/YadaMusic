# Yada Plugin Studio

In Windows 2.8.1, open **Plugins** and select **Plugin Studio**. The narrow sidebar calls it **Studio**. A first launch opens a working Lua example.

1. Choose **+ → New Lua project** or **+ → New C++ project** beside the project name. To start from a Store project, first install it, then use **Code → Edit local copy**. You can read its source on GitHub before downloading. Copies get a separate project ID. The original package stays intact.
2. Click the project name to switch projects. Choose a file in the left panel or switch tabs above the editor. Switching files automatically saves your changes. Edit `main.lua` or `plugin.cpp`. In `plugin.json`, keep the ID equal to the project folder name.
3. Press **Ctrl+S** to save. Choose **Run** or press **F5** to save, build and run. The Output panel opens automatically. A failed compilation leaves the last running build in place. A successful change reloads plugins and ends any active Remote session.
4. Choose **… → Install locally** to build and keep this version across restarts. Editing source or pressing F5 alone does not replace the saved version.
5. Press **Ctrl+F5** or choose **Stop** to end a preview or disable a local installation. Use **Plugins → Installed** for settings, enabling and removal. Source files stay in your profile.

## Navigating the editor

| Action | Shortcut |
| --- | --- |
| Show or hide the Project panel | Ctrl+B |
| Show or hide Output | Ctrl+J |
| Pick a file | Ctrl+P |
| Next or previous file | Ctrl+Tab or Ctrl+Shift+Tab |
| Find in file | Ctrl+F |
| Next or previous match | F3 or Shift+F3 |
| Close search | Esc |

**… → Open project folder** opens `PluginProjects/dev-…` inside the active profile. Save edits before using **… → Reload from disk** to pick up external changes. Add files at the project root. The builder reads up to 48 supported files, each at most 256 KiB. Keep `build` intact for installed versions. SDK files in `sdk` are refreshed on each C++ build.

## Choosing a language

- **Lua** uses the bundled interpreter. See the [Lua tutorial](PACKAGES.md) and [live API](sdk/LIVE.md).
- **C++** requires an x64 toolchain. Install Visual Studio 2022 Build Tools with Desktop development with C++ and a Windows SDK in the default location. Studio also detects Visual Studio 18 and prefers LLVM clang++ with lld if present in the default LLVM directory. It compiles `plugin.cpp` as a single translation unit. Include additional source from that entry point. See the [C++ SDK](sdk/LIVE.md) and [panel guide](PANEL-UI.md).

Visualizer, Scrobbler, [Spotify](native/native-spotify) and [Remote](native/native-remote) include local build examples. A fork receives a separate ID. Player adapters reserved for a published ID, such as the Spotify catalog pages, remain bound to that ID. To change the phone UI, edit the Remote copy's `remote.html`, press F5, then start a new session in the copy's panel. Other native plugins may need extra libraries or adaptation to the public SDK.

Only build trusted C++ code. Previewing a DLL runs it inside YadaMusic with your Windows permissions. Studio saves an approved build locally and checks the DLL before restoring it. Missing or changed files require a new build. Run `YadaMusic.exe --safe-mode --plugins` to open the player with plugins disabled if a build causes startup problems.
