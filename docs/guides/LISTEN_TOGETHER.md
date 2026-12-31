# Listen together

Listen together uses the same player, queue, music search, lyrics and Remix controls as the rest of YadaMusic. Full and Lite use the same room protocol.

## Join or start a room

1. Press **Ctrl + T** or select the headphones on the navigation rail. The profile row uses the active YouTube Music channel when available. Edit your name before joining. Select the avatar to choose a photo, change its shape, return to your account photo or remove the photo. YadaMusic remembers these choices per profile.
2. Select the network row to cycle through available IPv4 adapters. **Refresh networks** checks for newly connected adapters.
3. Select the headphones (**Create room**) for listening or the microphone (**Create karaoke room**) for singing together. On narrower windows, the microphone button reads **Karaoke**. **Visible nearby** is on by default. Turn it off before creating the room to use private invitations only.
4. On the same network, select the host in **Nearby rooms**. The host can accept or decline the listener in **Lobby**. Wait for acceptance before starting playback together.
5. When multicast is unavailable, the host can use **Copy invite** or **Ctrl + I**. Send the invitation privately. Each guest chooses **Use an invite**, pastes it and selects **Join room**. Anyone who receives the invitation and can reach the host can join directly.

## Sing together

The host starts as the current singer. A turn identifies who plans to sing. It gives no extra playback rights and never switches on a microphone.

### Choose the artwork effect

On Windows 2.8, open **Settings → Themes → Room visualizer**. Install **Yada Visualizer** once. In its Settings, choose a preview under **Listen Together** or **Karaoke** (Full). Each room type remembers its own effect. **System** uses the original artwork style. The change is local to this device and the artwork still opens lyrics.

### Register a song or duet

1. Select **Register a song**. Choose **Solo** to put your name on a song, **Open duet** to invite a partner, or **Music only** to add a track without reserving a turn. Choose the placement and recording. When the host reviews requests, the singing choice stays with the request.
2. In **Up next**, a microphone with a plus marks an available song. A plain microphone marks a solo, a person with a plus marks an open duet, and two people mark a full duet. Select the icon to see the singers or register. Use **Register solo** or **Open duet** on an available song. To join another singer, open their **Join duet** button and choose **Join duet**. The first join the host accepts fills the second spot. Two copies of a song can have different singers.
3. Select the current singer above the artwork or **Singers** on a queued song to review a turn. The lead can open a duet or return to **Sing solo**. Use **Withdraw**, **Leave duet** or **Pass turn** to step out. When one partner leaves, the other keeps the turn and the duet reopens.
4. The host can choose **Lead** and **Duet** beside a member, clear a future reservation or use **Next singer** to rotate through the room. Starting a registered song brings its singers on stage. An unregistered song keeps the current lead. Completed reservations leave the list when playback moves on.

On narrow windows, the placement buttons can read **To end**, **Next** and **Now**. The same icons appear when the host reviews a song request. Long singer names can move the roles below the names. Use the microphone to assign the lead and the pair of people to assign the duet partner. The person with an arrow above the artwork advances to the next singer. Hover over a shortened label or an icon for the full action.

The room can hold up to 128 active or upcoming registrations. Guests need **Request songs** to register or join a duet. They can still leave their own turn if that permission is removed.

Choose a song and select **Open lyrics** or the artwork to sing along. Each device uses its own lyrics for the track. If lyrics are missing, use the usual lyrics search or import controls. Press **Ctrl + T** to return to the room without interrupting playback.

**Reduce vocals** starts off in every karaoke room. The host can select **All vocals** to reduce the lead and backing voices, or **Lead only** to preserve harmonies where possible. Review the warning and select **Enable**. Open the same control to switch models, cancel preparation or select **Turn off**. Leaving the room clears this choice. Guests hear the processed mix without installing a model. Microphone audio is separate.

Full downloads the chosen model and shared runtime on first use (up to 83 MB). Processing runs on the host PC and uses additional GPU or CPU time and memory. Some voices may remain. While processing catches up or after an error, the original music is audible. Karaoke takes priority over the Auto Remix vocal setting. [How vocal separation works](../Vocals.md)

### Route karaoke audio

Open **Audio devices** from the karaoke microphone bar or **Settings → Playback**. The host and each guest choose their own devices. Device names and IDs stay on the local PC.

- **Main output** plays the backing track. **Karaoke voices** plays other singers and **Hear myself**. Choose **Follow main output** to keep both on the same speakers.
- **Room microphone** is the source for **Share mic**. **Remix microphone** is the local monitor on the host's mixer. Sharing takes over monitoring so the same voice does not play twice.
- Changing an active input switches the source. To set up in silence, mute first. Removing a pinned mic stops capture. After reconnecting it, explicitly enable it again. **Windows default** follows the system selection.

### Control your microphone

All microphones start off. Anyone in a karaoke room can select **Share mic** or press **Ctrl + Shift + M**, even while music is paused, without a turn or playback controls. Select **Mute my mic** or press the shortcut again to stop sharing. **Cancel mic** cancels a pending start. Leaving or disconnecting stops room capture. No other participant can turn on your microphone.

**Hear myself** controls only your own monitor while sharing. Turning it off keeps your voice live for everyone else. In the lyrics view, the mic and headphones buttons sit beside the playback controls when there is enough space. The host relays each voice to the other participants and leaves it out of the sender's return audio. Use headphones to reduce feedback.

For local monitoring alone the host can select **Local mic off** during playback. Select **Local mic on** to stop monitoring. Adjust the level on the Remix mixer. Scroll below the mixer for **Voice EQ**, **Mic echo** and **Talkover**. Talkover lowers the music on your device while you speak. These controls leave the guest stream unchanged and never open the microphone on their own. When you start sharing with a local monitor already on, **Hear myself** takes over. The mixer mic button then controls that same monitor.

### Balance karaoke voices

Open **Voice levels** on the microphone bar (the speaker icon on narrow windows) or under **Audio devices**. Levels last for this room. Moving a slider leaves muted microphones off.

- If everyone hears your voice too quietly, open **My audio** and raise **Mic boost** in small steps. Try +6 dB first. It increases the shared input and your own monitor. The meter shows the peak before limiting. If it stays silent while sharing, check **Audio devices → Room microphone**. If it frequently turns red, lower the boost.
- If only your headphones are too quiet, enable **Hear myself** and raise **Self-monitor volume** from 100% to 150% or 200%. Check the master volume and **Audio devices → Karaoke voices**. The monitor can go up to 400%. The Remix mic dial follows this level during karaoke.
- If all the other singers sound quiet against the music, raise **Other singers** on your PC.

For a duet, open **Voice levels → Singers**. The host can keep their mic muted and adjust **Room** under each singer’s name. For example, raise one singer by 6 dB and lower the other by 3 dB. Use the updated player on each PC to hear the host’s adjustments. Each listener can add a **This device** adjustment on top of the room setting. These changes leave the singer’s own headphone monitor alone. The reset arrow beside a slider returns just that adjustment to 0 dB.

### Music timing over a VPN

Use an updated build on each computer. For a Radmin VPN session, select **Radmin VPN** on the host before creating the room. Wait for **Measuring latency…** to change to a number on both computers before starting the first verse.

**RTT** shows the estimated round trip to the host. With multiple guests the host shows the slowest round trip. **Music** shows the target lead for sending the backing track. **Voice sync** shows the extra delay on this listening device while another mic is live.

The host decodes upcoming music, timestamps it against the host playback clock and sends the samples ahead of time. Each guest schedules them against that clock, accounting for Opus buffering, output latency and device drift. The host adjusts how far ahead it sends when the network changes. Local playback continues at the same rate. Lyrics and the visualizer follow the music on each device.

Each mic packet carries the time of the beat its singer heard. A listener with a muted mic, including the host, buffers the backing locally for up to 600 ms. The player schedules each incoming voice against the same beat, allowing for the extra hop when another guest sings. Switching roles changes this reserve gradually. Allow a moment for timing to settle. Pausing lets queued sound finish.

The shared buffer is capped at 800 ms. **Sync limit** means the estimated delay exceeds the budget. An affected guest buffers extra music locally to keep sound playing and sees their own later target. Other devices keep the shared schedule. A sudden stall can cause a gap as the player skips late samples.

When you share your mic, your headphone monitor stays local. Your partner's voice still has to travel over the network after they hear the beat. On a high-ping Radmin or Tailscale link, use the backing track to stay in time. Wired headphones and a stable connection help.

#### Fine-tune one guest's music

Keep **Music · Auto** unless you can hear a consistent timing difference against a shared reference. RTT alone cannot tell you which way to adjust. A 300 ms round trip could take 150 ms each way, or 190 ms to reach you and 110 ms to return. The second path can leave your music about 40 ms late. Headset or Bluetooth buffering can also affect what you hear.

1. On the guest PC, open **Audio devices** beside the microphone controls. Find **Music · Auto** below **Main output**.
2. If your beat is late, select **Earlier**. If it arrives early, select **Later**. Each press changes the requested offset by 10 ms, up to 120 ms in either direction. In the 190/110 ms example, four presses of **Earlier** request −40 ms.
3. Wait for the next timing exchange before comparing again. The mic bar shows the applied **Local** offset. For an earlier beat the host may increase the shared buffer first. **Offset limited** means the connection leaves too little delivery time for the full advance.
4. Choose **Reset** for automatic timing. Leaving the room also clears this adjustment.

The offset moves the music and lyrics together on your PC. The player includes your correction in mic timestamps and listener timing. Your headphone monitor stays local. Use a shared reference when calibrating because your partner's voice takes time to reach you.

## Return to the player

Use **Full screen** or **F11** to fill the monitor. Press **F11** again or **Esc** to restore your previous window. Drag the thin bar under the playback buttons to adjust volume. The bar expands on hover. Press **M** to toggle mute.

**Back to player** and **Ctrl + T** close the room view while keeping you connected. **Esc** closes the current editor or detail view first. Hover over the headphones or the room indicator to see how many people are listening, how many want to join and how many songs await review. On narrow windows use the tabs over the left column.

### Review requests while browsing

The host sees a notice in the room. On another page the top island expands with the sender, the requested action and controls to accept or decline. Use the arrow to cycle through pending items. Closing the notice leaves the request pending. Hover over the room shortcut and select **Review** to bring it back. When YadaMusic is minimized or another window has focus, Windows can show a desktop notification. Select it to return to the app.

**Room roles** lets the host choose permissions before admitting someone, or change a member's role from a song request. A new guest keeps the room defaults unless you pick a role. **Request only** allows requests. **Add songs** allows requests, direct additions and queue edits. **DJ** also grants playback, skipping, seeking and sound controls. Individual permissions remain available in **Lobby**.

Volume and mute affect only your device. With playback access, press Space to play or pause and Ctrl + Left or Right to skip. Select the artwork to open lyrics. With sound access, choose **Remix → Studio** and edit **This song** or **All songs**. Listeners hear the host’s mix, including EQ, effects and Intensity. Hold **Compare** to bypass Studio temporarily. Karaoke room vocal reduction remains active. Leaving the room restores the guest’s own settings and drafts.

While you are a guest, your personal **Restore draft** action stays hidden. Changing songs or leaving the room keeps your local drafts intact, even if the room plays a recording from your library. Use **Save as** to keep a version of the shared mix.

A guest who selects **Leave room** returns to their personal queue, position and sound settings. **End room** disconnects guests and retires the host's invitation. The host keeps the edited queue. Pulse analysis on a guest needs a playable YouTube Music recording or a matching local copy.

## Build the queue together

- Select **Add a song**, **Request song** or **Register a song** to open Search. Enter a title, paste a YouTube Music song link or switch to **Library**. A watch link that also contains a playlist selects just that recording. A guest choosing a private file can search for a matching recording to share.
- Select the placement before choosing a result. **Add to queue** follows earlier manual picks and precedes autoplay. **Play next** goes immediately after the current song. **Play now** starts that selection if permitted. **Back to room** cancels the search.
- A filter in **Up next** uses the current song to refresh **Autoplay**. Played songs, the current position and pending manual picks stay in the queue. Updated guests see the same boundary between manual picks and autoplay as the host.
- Guests can add songs directly by default. The host plays the selected recording through the host's music service. A guest's local file stays on their computer. Selecting it opens a search for a corresponding recording. The host can also play local files offline.
- In **Up next** beside Now playing and in the small listening and karaoke queues, hold anywhere on a movable song row for about a third of a second, then drag up or down. The cover and row buttons work too. Stay near an edge to scroll. Release to move the song or press **Esc** to cancel. A quick tap keeps its normal action. A stationary hold on an **Up next** cover previews it. Guests need **Edit queue** to reorder songs.
- **Open queue** shows the playing song and the rest of the order, including earlier songs. Move items with the drag handle or arrow controls. Right-click a row for actions such as **Play next**. The queue identifies the person who added each occurrence and its most recent mover. **Room activity** shows the last 24 changes, including removals and position changes.
- Guests with direct addition and queue editing access can send an album or playlist of up to 2,500 YouTube Music songs at once. Duplicate occurrences keep independent identities. A long host queue shares a moving window of up to 10,000 songs around playback.

## Review requests and manage access

The host can turn on **Review songs** under **Requests**. Guests then select **Request song** and choose a recording. Listeners can vote on other people's requests, undo votes and withdraw their own selections. Sort by **Top votes** or **Oldest**. Open a request to see who sent it, who voted, and the requested placement. The host can play it now, put it next, add it to the end or decline it. Turning review off leaves pending items for the host to decide.

The room accepts up to 12 outstanding requests, including at most five per guest. Ordinary music requests for the same video are combined. Different singers can request their own turns on the same recording. A listener's pending requests and votes disappear when they disconnect.

In **Lobby**, select a guest to change **Request songs**, **Add without approval**, **Edit queue**, **Play or pause**, **Skip and seek**, or **Edit sound**. **Guest playback** sets play, pause, skip and seek for the room. **Review songs** controls direct additions across the room. Only the host can assign another person, rotate the current lead and change room vocal reduction. Microphone sharing and self-monitoring are independent of these permissions. Per-person choices apply to the current connection.

## Connections and privacy

- One host can serve up to 15 guests. Select an on-link private IPv4 network or an available Tailscale or Radmin VPN adapter. Start the VPN before refreshing the network list. A network change requires a new room.
- Nearby announcements on the chosen interface use UDP multicast at `239.255.77.85:47537` with TTL 1. They expose the host display name, listener count, network endpoint and a temporary public key. The private invitation, music and photos stay out of these announcements. Display names are chosen by users. Confirm who is joining before approving a request.
- A private invitation contains a temporary TCP endpoint and a randomly generated room secret. Treat it like a password. Each connection uses [Noise](https://noiseprotocol.org/noise.html) through [snow](https://docs.rs/snow/). YadaMusic does not create router mappings, change firewall rules or maintain a public room directory.
- The host sends the app's playback before local volume using [Opus](https://opus-codec.org/) stereo at 48 kHz and a target of 160 kbit/s per listener. Output buffering and network delay affect timing. This music stream excludes microphone input and desktop audio. Karaoke rooms also share the singer assignment, vocal reduction setting and voice streams from participants who turned on **Share mic**.
- Room members receive playback state, queue titles, artists, public video IDs, credits, artwork, display names, optional portraits, permissions, requests and recent changes. Credentials, stream URLs, unselected search results and library paths stay local.
- Custom photos are saved as a 96 × 96 centre crop. Shared cover images are re-encoded without file metadata. Full covers use up to 2,048 pixels and 2 MiB. Queue thumbnails use up to 192 pixels and 96 KiB. Available detail depends on the original artwork.

If **Nearby rooms** is empty, check the selected adapter and the host's visibility setting. Some VPNs, guest Wi-Fi networks and access points block multicast. Try the private invitation. If joining also fails, check direct connectivity and the Windows Firewall rule for YadaMusic on the host. Keep the firewall enabled.

## Check karaoke timing in a Windows build

Run the following from the project root with the build directory for your edition.

```powershell
ctest --test-dir out/yada-lite -V -R '^(karaoke_room|microphone_controls|listening_playback|karaoke_calibration)$'
```

- `karaoke_room` checks registration, duet contention and microphone routing with synthetic audio. It measures quiet input, monitoring, peak limiting and two simultaneous voices with separate host and listener levels. It also simulates clock drift, unequal network delays, local timing adjustments and a link beyond the shared limit. Loopback tests compare a nearby guest with one delayed by 140–148 ms each way, and two guests with opposite 210/90 ms and 90/210 ms paths.
- `microphone_controls` uses simulated devices to check start, cancel, mute and routing changes.
- `listening_playback` needs a working Windows audio output. It compares the host and a guest over the delayed link at startup and after a pause. Both outputs use zero volume. The meters sample the signal before local volume at roughly 10 ms intervals. Physical speaker and headset delays are outside this test.
- `karaoke_calibration` runs the muted WASAPI check over two asymmetric paths. It measures the initial difference in automatic mode and the remaining difference after a guest adjusts by 60 ms in each direction.

## Design references

The layout adapts the clock and three columns in [Caelestia's lock screen](https://github.com/caelestia-dots/shell/tree/main/modules/lock) for listeners, playback and the queue. Host controls draw on [YTM-RS Jam](https://github.com/grapedjuice/ytm-rs/blob/main/src/jam.rs). Adapter selection draws on the Windows [TailRemote direct network implementation](https://github.com/LewisOrton/tailremote/blob/main/windows/host/DirectNetwork.cpp). YadaMusic uses its own room protocol. It does not require TailRemote or Tailscale Serve.
