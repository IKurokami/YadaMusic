# YadaMusic for Windows

Run the Full or Lite Setup EXE. Setup installs for the current user under
`%LOCALAPPDATA%\Programs\YadaMusic\Full` or `...\Lite`. Use the Start Menu
shortcut, the optional desktop shortcut or `YadaLauncher.exe`. Each edition
has its own installation and update preference. Both editions and the portable
player use the existing YadaMusic profile. Uninstalling from Windows keeps that profile.

**Settings → About** includes **Automatic updates** and **Check for updates**.
With automatic updates enabled, the installed player checks every time it
starts or reopens from the tray, even after a recent check. It also checks
every six hours while running, including in the tray. A resume or clock
change recalculates the time left since the last attempt. Manual checks
also bypass the wait and restart the interval.

After the download is verified, use the up arrow beside the window controls
in Apple Music, the **Update** button in Material 3 Expressive, or
**Settings → About → Restart to update**. Choose **Restart now** or **Later**
to keep listening. In the tray, use **Restart to update** or exit the player
and reopen it from its shortcut.
There is no service or scheduled task. Portable ZIP builds omit the updater.

Early 2.3.x installers may show an SslProtocolType error before reaching GitHub.
Run the latest Setup for your edition once to repair it. Keep YadaUpdate.exe.config
beside YadaUpdate.exe so the .NET Framework worker uses system TLS defaults.

The worker checks the signed manifest for its edition from the latest stable
GitHub release. For a newer version, it copies matching files locally and
downloads new or changed files as individual gzip streams. Files unchanged
in every supported installer are only distributed in Setup. Use Setup to
repair a missing or damaged copy of one of those files. The download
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
3. Collect the verified assets from Windows PowerShell. The script checks
   the signed Full and Lite manifests in `baselines/vX.Y.Z` for every older
   supported installer, including early 2.3.x builds. It omits a payload
   only when the same file at the same path is present in every earlier
   build of that edition. This allows direct upgrades across skipped versions.
   Keep the full feed locally for recovery.

```powershell
$version = '2.4.0'  # replace with the new version
$files = & .\installer\release-files.ps1 -Version $version
# Use $files plus the portable ZIPs and report to generate SHA256SUMS-Windows.txt.
# On an existing draft, use labels while preserving the updater's URLs.
$uploads = & .\installer\release-files.ps1 -Version $version -ForGitHub
gh release upload "v$version" @uploads
```

4. Add the portable ZIPs, report and checksums to the same draft. Link the
   four downloads at the top of the notes. Verify the upload against the
   selected files before publishing as latest. Keep non-Windows releases out
   of the latest stable slot.
5. Commit both final signed manifests from `feed` to
   `installer/baselines/vX.Y.Z/` for the next release. Preserve the exact
   bytes and retain earlier versions, including versions with retired files.

The bootstrap reads `releases/latest/download/YadaMusic-{Full,Lite}.manifest`.
Payloads resolve under `releases/download/vX.Y.Z/yada-<sha256>.gz`. The
public key authenticates the exact UTF-8 manifest body, including edition,
version, paths, sizes and hashes, using RSA/SHA-256. The client never accepts
a download host or executable command from a manifest.
