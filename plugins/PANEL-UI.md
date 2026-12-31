# Native panels and sidebar symbols

The Windows host keeps ABI 1. A plugin can check `event.panelUI()` or query
`panel.ui` and compare the returned string with `2`. An empty answer means
the plugin should use the original header, button, item, note and status commands.
See [YouTube Comments](native/native-youtube-comments/plugin.cpp) for both paths.

## Navigation

Register a slot during each views event. Use a stable key. The host owns hit
testing, focus, theme selection, disabled motion and the Material ink drop.
It accepts up to four plugin slots across all owners. On an activate event
the target is the slot key.

```cpp
if (event.name() == "views") {
    bool selected = event.get("panel") == "1";
    if (!event.sidebar("thread", "Comments", "comments", selected))
        event.send("sidebar.comments", "thread", "Comments", selected);
}
if (event.name() == "activate" && event.target() == "thread")
    event.send("panel.open");
```

Supported symbols are comments, album, audio, radio, music, lyrics, heart,
activity, folder, list, people, clock, search, grid, settings, globe, mic,
cloud and star. Windows 2.8 adds scrobble (listening ring), wave (continuous waveform) and devices (remote control).
Unknown names return false. The raw operation is
`sidebar.symbol.<name>`. The other fields are key, label and selected.

## Content

Emit commands in reading order during panel. All strings are UTF-8. The first
string is limited to 256 bytes, the second to 16384 bytes. The panel accepts
208 commands. Use distinct positive action identifiers up to 65535. The
panel.action target contains the action number as decimal text. Send top
only when the page should scroll back to the beginning.

```cpp
event.send("track.header", "Comments", title);
event.tool(3, "Refresh", "refresh");
event.tool(5, "Settings", "settings");
event.tab(1, "Top", !newest);
event.tab(2, "Newest", newest);
event.post(author, avatar, time, body, metric, replyCaption, replyId, foldId, expanded);
```

* Use header for a title or track.header to include the current cover.
  Place tools immediately after it. Supported symbols are back, refresh,
  settings, add and search. Other values use the overflow glyph.
* Consecutive tabs form one selection group. Send section for a subheading
  and empty for a title with a secondary explanation.
* A post emits byline, post or post.expanded, and foot. Supply a public
  YouTube profile thumbnail or an empty string for an initial. Only approved
  Google image origins are loaded. No requests are made in offline mode.
  Leave metric and replyCaption empty to hide them. Use a zero foldId
  to show the full body. A positive foldId enables a four-line preview.
  Toggle expanded on that action and retain it per post in the current view.
* Keep network work in event.work. Update the model and call wake when ready.
  Never retain the event or its context past the call.

## Remote pairing

Send `pairing` with a title, an optional error message and a bit mask, then
`pairing.network` with the adapter name and address. The flags are running
(1), connected (2), code hidden (4), loopback only (8) and multiple adapters
(16). While the code is visible, send `pairing.code` with a browser address
and PIN and draw the QR code in the `pair` paint region.

Panel actions 1 through 6 start, stop, refresh adapters, change adapter,
toggle code visibility and copy the browser address. Action 9 opens settings.
Use `e.send("clipboard.copy",address)` during a panel action. Keep the
session key and PIN out of the copied address.

## Custom drawing

Use `event.region("chart", 160)` to reserve a full-width scrolling region.
The host clamps its height to 16–640 DIPs, clips to the region, and only
dispatches paint for visible content with that key as target. Paint uses
the existing ABI draw function with local coordinates. Use width, height
and seconds from the event. Request another frame with animate only while
movement is needed. The host respects Reduce Motion. Use native tools,
tabs or buttons for interactive elements and keyboard navigation.

Palette queries return unsigned ARGB as decimal strings. Available names
are theme.ink, theme.sub, theme.accent, theme.onAccent, theme.surface and
theme.background. Read them during painting to follow the current theme.
