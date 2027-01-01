# Spotify 0.5.0 for YadaMusic

This update preserves the playback behavior and session format of 0.2.0. The signed package version and description have changed. The runtime DLL is unchanged.

Spotify is an optional signed Windows x64 module for Full and Lite. Its backend is based on [Gravify](https://github.com/LoreanXavier/gravify). The player supplies the shared catalog views, worker queues and the versioned provider ABI. Sign-in, session refresh, requests, parsing and artwork retrieval run inside the downloaded module.

## Install and connect

1. Open **Plugins → Discover → Spotify → Get**. Review the permissions and confirm the download.
2. Open **Spotify** and choose **Sign in with Spotify**. Follow the verification link or scan the QR code. Complete approval with Spotify.
3. Check the account panel. The player can request home shelves, search, artists, albums, playlists, library, liked tracks, recent activity, charts, releases, genres, radio seeds and product settings. Available results depend on the account and service.
4. Use **Plugins → Installed → Spotify** to change preferences, disable or uninstall. Disable cancels requests and keeps the session. Uninstall deletes the module, saved settings and the entire profile-specific Spotify data folder, including staged and backup session files. This does not change your Spotify account or delete the Spotify desktop app.

This integration supplies metadata. It does not deliver Spotify audio. When you select a track the player first checks your library and can search its existing YouTube Music provider for a match.

## API boundary

The signed manifest requires catalog-v1 and data-v1. The DLL exports YadaPluginV1, YadaCatalogV1 and YadaCancelV1. The host receives a limited account summary and catalog data. The module owns the network client and all session credentials. Disable cancels pending calls and discards late UI completions.

## Security & Storage

- Sessions are stored exclusively under this YadaMusic profile at `plugin-data/native-spotify/session.dat`.
- Payloads are encrypted with Windows DPAPI through `pm::vault` using a dedicated purpose string (`YadaMusic Spotify session v1`).
- Writes follow Gravify's crash-safe atomic protocol: stage to `session.dat.new`, read-back decode verify, back up live file to `session.dat.prev`, replace with `MoveFileExW(..., MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)`, post-replace verify, and remove backup.
- Cross-process refresh-token rotation is serialized with a named Win32 mutex (`Local\YadaSpotifySessionRefresh`). Rotated tokens are held in memory before disk persistence so a transient write error never discards a rotated refresh token.
- Never reads or modifies `%LOCALAPPDATA%\Spotify\dbrts` or any official Spotify installation files.
- Tokens and device codes are wiped with `SecureZeroMemory` on destruction and redacted from error messages and UI output.
- Verification URLs opened in the browser are strictly checked to be HTTPS on Spotify-owned hosts (`spotify.com`, `www.spotify.com`, `accounts.spotify.com`).
