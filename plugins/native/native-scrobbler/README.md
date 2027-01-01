# Yada Scrobbler

Install the plugin and open Scrobbler from the sidebar. The journal starts locally. Listen for half the track or four minutes, whichever comes first. Tracks of unknown length use four minutes. Skipping, seeking and buffering do not count as listening time.

## Connect Last.fm

If an older player included Scrobbler, confirm the new download once. The DLL uses the data-v1 service to open the previous journal at plugin-data/native-scrobbler/journal.dat. Disabling preserves the journal and queue. Removing deletes the local journal, queued submissions, local account data and settings. It cannot retract submissions already sent to a service.

1. Open Scrobbler → Account. Use your [Last.fm API account](https://www.last.fm/api/accounts) or choose Create API account. This build has no bundled API key.
2. Copy the API key, then choose Paste API key. Repeat with Paste shared secret. Only use these buttons for the credentials of your own Last.fm application.
3. Choose Get sign-in link, then Open Last.fm. Sign in and approve the application in your browser. Return to the plugin and choose Finish sign-in.
4. Check the account name and choose Enable Last.fm sync. Only new eligible plays are shared. Use Disconnect Last.fm to remove the saved credentials and cancel pending Last.fm uploads.

Last.fm receives the track, artist, optional album, duration and playback start timestamp. Scrobbles require a known duration over 30 seconds and at least half a track or four minutes of listening, whichever comes first. Optional Now Playing announcements omit the timestamp. See [desktop authentication](https://www.last.fm/api/desktopauth) and [scrobbling](https://www.last.fm/api/scrobbling).

## Connect ListenBrainz

Open the Account tab. Copy your user token from https://listenbrainz.org/settings/ and choose Paste token. Check the returned account name and confirm sync. ListenBrainz activity can be public. Only new eligible listens are shared. The plugin sends the track title, artist, album if available, start time and player name. A track needs a known artist to sync.

Local files and now playing announcements are excluded unless enabled in Settings. Now playing can reveal tracks even if skipped. Private mode suspends the journal and uploads, including retries. These controls apply only to this plugin.

## Storage

The last 250 entries, both upload queues and saved credentials share a Windows DPAPI protected file under plugin-data/native-scrobbler in this profile. Each destination has its own submission status and retry timer. Queue counts unique plays awaiting one or both services. When full, the journal drops the oldest nonqueued entry first. If every entry is pending, new listens cannot be recorded until space becomes available. Failed requests retry with backoff. An interrupted submission can be retried with the same timestamp.

Disconnect removes the saved token and keeps pending listens local. Clear journal removes all local entries, including pending ones. Neither action deletes listens already on the service. Disabling the plugin stops tracking. Disconnect and clear before uninstalling if you want to remove local account and history data.
