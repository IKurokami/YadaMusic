# osu for YadaMusic Full

Open Plugins (Ctrl+Shift+P), search for osu and choose Install or Get. Review the full access warning. After confirming, click Open or use the new sidebar item. Disabling stops scanning, startup resume and Pulse. Existing songs can finish playing. Remove from Installed to uninstall. No manual extraction or restart is necessary.

## Playback

F5 rescans the library. Select a local song and a difficulty or pull down on the Island to enter Pulse. The player remembers the filters and the previous difficulty for each song. Safe mode skips plugins.

## Installation and removal

Version 1.3.0 requires the surface-v1 service in the new Store client. A dedicated YadaPulse.exe process owns the renderer DLL and exits when Pulse closes. Uninstall removes the installed binaries, receipts, rollback version and cached osu index. Your existing osu installation, charts, audio and regular music library are never part of the package. If upgrading from an older kit, update the plugin before opening Pulse.

## Implementation

The signed package includes the V1 sidebar and Island adapter, YadaOsu.exe, pulse_aria.dll and license notices. Full supplies the page, queue and animation hooks. Before enabling, the Store verifies the signed metadata and each file. Native modules have your Windows account's privileges.

The C++ worker scans local stable Songs folders and configured beatmap directories. It reads an in-memory snapshot of lazer's client.realm and resolves local beatmap, audio and background files. No .NET runtime is required. Custom locations, encrypted databases and incompatible schemas may be missed. The worker returns JSON through a bounded pipe. Disabling cancels pending requests and invalidates queued results.

## Build

Follow the local Store build in plugins/MARKET.md. The osu_plugin target builds the artifacts separately from the player. The raw build archive is for packaging only. Test the reader with osu_library_test. Pass a directory containing Songs or client.realm to YadaOsu.exe for an isolated scan. Without arguments it discovers local installations. Its output contains absolute local paths.

Realm Core v20.1.2 is pinned in CMakeLists.txt. The package includes its Apache 2.0 license and upstream third-party notices.
