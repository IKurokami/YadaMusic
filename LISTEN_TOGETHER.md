# Listen together

Listen together uses the same player, queue, music search, lyrics, Remix and Equalizer as the rest of Pixel Music. Use the updated build on every computer in a room. Full and Lite use the same room protocol.

## Join or start a room

1. Press **Ctrl + T** or select the headphones on the navigation rail. The profile row uses the active YouTube Music channel when available. Edit your name before joining. Select the avatar to choose a photo, change its shape, return to your account photo or remove the photo. Pixel Music remembers these choices per profile.
2. Select the network row to cycle through available IPv4 adapters. **Refresh networks** checks for newly connected adapters.
3. The host selects **Create room**. **Visible nearby** is on by default. Turn it off before creating the room to use private invitations only.
4. On the same network, select the host in **Nearby rooms**. The host can accept or decline the listener in **Lobby**. Wait for acceptance before starting playback together.
5. When multicast is unavailable, the host can use **Copy invite** or **Ctrl + I**. Send the invitation privately. Each guest chooses **Use an invite**, pastes it and selects **Join room**. Anyone who receives the invitation and can reach the host can join directly.

## Return to the player

Use **Full screen** or **F11** to fill the monitor. Press **F11** again or **Esc** to restore your previous window. Drag the thin bar under the playback buttons to adjust volume. The bar expands on hover. Press **M** to toggle mute.

**Back to player** and **Ctrl + T** close the room view while keeping you connected. **Esc** closes the current editor, detail view or picker first. The headphones show the number of listeners. The animated room indicator in Now playing and Play queue opens the same room. A notification dot marks requests or listeners waiting to join. On narrow windows use the tabs over the left column.

Volume and mute affect only your device. With playback access, press Space to play or pause and Ctrl + Left or Right to skip. Select the artwork to open lyrics. Edits made in **Remix** and **Equalizer** change the host's mix for everyone with one audio processing pass. Holding **Compare** switches the room to the original sound until the listener releases it.

A guest who selects **Leave room** returns to their personal queue, position and sound settings. **End room** disconnects guests and retires the host's invitation. The host keeps the edited queue. Pulse analysis on a guest needs a playable YouTube Music recording or a matching local copy.

## Build the queue together

- Select **Add a song**, search for a recording, choose a liked track or open **Browse music** for the ordinary YouTube Music catalog. Song links also work. Select **Add to end**, **Play next** or **Play now** before choosing the recording.
- Guests can add songs directly by default. The host plays the selected recording through the host's music service. A guest's local file stays on their computer. Selecting it opens a search for a corresponding recording. The host can also play local files offline.
- **Open queue** shows the playing song and the rest of the order, including earlier songs. Move items with the drag handle or arrow controls. Right-click a row for actions such as **Play next**. The queue identifies the person who added each occurrence and its most recent mover. **Room activity** shows the last 24 changes, including removals and position changes.
- Guests with direct addition and queue editing access can send an album or playlist of up to 2,500 YouTube Music songs at once. Duplicate occurrences keep independent identities. A long host queue shares a moving window of up to 10,000 songs around playback.

## Review requests and manage access

The host can turn on **Review songs** under **Requests**. Guests then select **Request song** and choose a recording. Listeners can vote on other people's requests, undo votes and withdraw their own selections. Sort by **Top votes** or **Oldest**. Open a request to see who sent it, who voted, and the requested placement. The host can play it now, put it next, add it to the end or decline it. Turning review off leaves pending items for the host to decide.

The room accepts up to 12 outstanding requests, including at most five per guest. The same video can have only one pending request. A listener's pending requests and votes disappear when they disconnect.

In **Lobby**, select a guest to change **Request songs**, **Add without approval**, **Edit queue**, **Play or pause**, **Skip and seek**, or **Remix and equalizer**. **Guest playback** sets play, pause, skip and seek for the room. **Review songs** controls direct additions across the room. Per-person choices apply to the current connection.

## Connections and privacy

- One host can serve up to 15 guests. Select an on-link private IPv4 network or an available Tailscale or Radmin VPN adapter. Start the VPN before refreshing the network list. A network change requires a new room.
- Nearby announcements on the chosen interface use UDP multicast at `239.255.77.85:47537` with TTL 1. They expose the host display name, listener count, network endpoint and a temporary public key. The private invitation, music and photos stay out of these announcements. Display names are chosen by users. Confirm who is joining before approving a request.
- A private invitation contains a temporary TCP endpoint and a randomly generated room secret. Treat it like a password. Each connection uses [Noise](https://noiseprotocol.org/noise.html) through [snow](https://docs.rs/snow/). Pixel Music does not create router mappings, change firewall rules or maintain a public room directory.
- The host sends the app's playback before local volume using [Opus](https://opus-codec.org/) stereo at 48 kHz and a target of 160 kbit/s per listener. Output buffering and network delay affect timing. The app captures neither the microphone nor desktop audio.
- Room members receive playback state, queue titles, artists, public video IDs, credits, artwork, display names, optional portraits, permissions, requests and recent changes. Credentials, stream URLs, unselected search results and library paths stay local.
- Custom photos are saved as a 96 × 96 centre crop. Shared cover images are re-encoded without file metadata. Full covers use up to 2,048 pixels and 2 MiB. Queue thumbnails use up to 192 pixels and 96 KiB. Available detail depends on the original artwork.

If **Nearby rooms** is empty, check the selected adapter and the host's visibility setting. Some VPNs, guest Wi-Fi networks and access points block multicast. Try the private invitation. If joining also fails, check direct connectivity and the Windows Firewall rule for Pixel Music on the host. Keep the firewall enabled.

## Design references

The layout adapts the clock and three columns in [Caelestia's lock screen](https://github.com/caelestia-dots/shell/tree/main/modules/lock) for listeners, playback and the queue. Host controls draw on [YTM-RS Jam](https://github.com/grapedjuice/ytm-rs/blob/main/src/jam.rs). Adapter selection draws on the Windows [TailRemote direct network implementation](https://github.com/LewisOrton/tailremote/blob/main/windows/host/DirectNetwork.cpp). Pixel Music uses its own room protocol. It does not require TailRemote or Tailscale Serve.
