# YadaMusic for Windows

Run the Full or Lite Setup EXE. Setup installs for the current user under
`%LOCALAPPDATA%\Programs\YadaMusic\Full` or `...\Lite`. Use the Start Menu
shortcut, the optional desktop shortcut or `YadaLauncher.exe`. Each edition
has its own installation and update preference. Both editions and the portable
player use the existing YadaMusic profile. Uninstalling from Windows keeps that profile.

**Settings → About** includes **Automatic updates** and **Check for updates**.
On launch the native launcher starts the player first. When automatic checks
are enabled and the last attempt was at least 12 hours ago, it starts a
low-priority worker. Manual checks bypass the timer. There is no service or
scheduled task. Portable ZIP builds do not include the launcher or the worker.

Early 2.3.x installers may show an SslProtocolType error before reaching GitHub.
Run the latest Setup for your edition once to repair it. Keep YadaUpdate.exe.config
beside YadaUpdate.exe so the .NET Framework worker uses system TLS defaults.

The worker checks the signed manifest for its edition from the latest stable
GitHub release. For a newer version, it copies matching files locally and
downloads missing or changed files as individual gzip streams. The download
unit is a whole file. Every staged file must match its SHA-256 and size.
The worker switches `active.txt` atomically only after verifying the complete
directory. The running player keeps playing. Reopen from the shortcut to use
the new build. Allow disk space for staging and the previous build.
The launcher can fall back to the previous executable if the new one cannot
be started. Reinstall to repair a damaged installation or upgrade the launcher.

## Build and verify

Use a VS 2022 x64 developer shell with CMake, Ninja, Roslyn, Windows PowerShell
5.1 and Inno Setup 6. The worker uses the Windows .NET Framework. Full also
needs the usual .NET runtime for osu! scanning. Configure two Release trees with
`YADA_LYRIC_EFFECTS=ON` for Full and `OFF` for Lite.

The release machine needs the matching RSA private key at
`%LOCALAPPDATA%\YadaMusic-Signing\windows-v1.xml`. Keep a secure backup
outside the repository. Only `public.xml` is embedded. A fork establishing
a separate signing identity can use `key.ps1 -Initialize` with both key paths
absent and its own GitHub release URL in Update.cs. A new identity cannot update
installations trusting the old key. Manifest signing is separate from Windows
Authenticode signing.

```powershell
cmake --build out/startup-Full --target installer --parallel 7
cmake --build out/startup-Lite --target installer --parallel 7
powershell.exe -NoProfile -ExecutionPolicy Bypass -File installer/test.ps1
```

The test uses temporary keys and local files. It covers edition isolation,
tampering, missing unchanged blobs, added and retired files, disabling automatic
updates, no-op checks and downgrade prevention.

## Release

1. Increment the three-part version in CMakeLists.txt and src/YadaMusic.rc.
   Never reuse a published version to deliver changed binaries.
2. Build both installers. Outputs go in `dist/windows/vX.Y.Z`. Each installer
   is self-contained. The `feed` subfolder holds both signed manifests and
   compressed blobs shared between editions.
3. From Windows PowerShell, collect the verified assets for the release.
   This omits unused blobs left by local rebuilds.

```powershell
$version = '2.3.0'  # replace with the new version
$files = & .\installer\release-files.ps1 -Version $version
```

4. Upload the returned files as individual assets on the same GitHub draft
   release tagged `vX.Y.Z`. Preserve every file name. Publish as latest only
   when both manifests and all referenced blobs are present. Keep non-Windows
   releases out of the latest stable slot.

The bootstrap reads `releases/latest/download/YadaMusic-{Full,Lite}.manifest`.
Payloads resolve under `releases/download/vX.Y.Z/yada-<sha256>.gz`. The
public key authenticates the exact UTF-8 manifest body, including edition,
version, paths, sizes and hashes, using RSA/SHA-256. The client never accepts
a download host or executable command from a manifest.
