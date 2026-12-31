# Yada Plugin Studio

In Windows 2.8.0, open **Plugins** and select **Plugin Studio**. The narrow sidebar calls it **Studio**. A first launch opens a working Lua example.

1. Choose **+ Lua** or **+ C++**, or open a plugin's **Code → Edit local copy**. Copies get a separate project ID. The original package stays intact.
2. Choose a project and a file from the two lists. Edit `main.lua` or `plugin.cpp`. In `plugin.json`, keep the ID equal to the project folder name.
3. Press **Ctrl+S** to save or **F5** to save, build and run. Check the output for errors. A failed compilation leaves the last running build in place. A successful change reloads plugins and ends any active Remote session.
4. Choose **Install locally** to build and keep this version across restarts. Editing source or pressing F5 alone does not replace the saved version.
5. Press **Ctrl+F5** or choose **Stop** to end a preview or disable a local installation. Use **Plugins → Installed** for settings, enabling and removal. Source files stay in your profile.

**Folder** opens `PluginProjects/dev-…` inside the active profile. Save edits before using **Reload** to pick up external changes. Add files at the project root. The builder reads up to 48 supported files, each at most 256 KiB. Keep `build` intact for installed versions. SDK files in `sdk` are refreshed on each C++ build.

## Choosing a language

- **Lua** uses the bundled interpreter. See the [Lua tutorial](PACKAGES.md) and [live API](sdk/LIVE.md).
- **C++** requires an x64 toolchain. Install Visual Studio 2022 Build Tools with Desktop development with C++ and a Windows SDK in the default location. Studio also detects Visual Studio 18 and prefers LLVM clang++ with lld if present in the default LLVM directory. It compiles `plugin.cpp` as a single translation unit. Include additional source from that entry point. See the [C++ SDK](sdk/LIVE.md) and [panel guide](PANEL-UI.md).

Visualizer, Scrobbler and [Remote](native/native-remote) include local build examples. To change the phone UI, edit the Remote copy's `remote.html`, press F5, then start a new session in the copy's panel. Other native plugins may need extra libraries or adaptation to the public SDK.

Only build trusted C++ code. Previewing a DLL runs it inside YadaMusic with your Windows permissions. Studio saves an approved build locally and checks the DLL before restoring it. Missing or changed files require a new build. Run `YadaMusic.exe --safe-mode --plugins` to open the player with plugins disabled if a build causes startup problems.
