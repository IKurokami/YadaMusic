# API 3 packages

[Player commands](API.md) · [Review and installation](README.md) · [Manifest example](entries/b2-spirit/plugin.json)

## A minimal multi-file plugin

Create a directory named `my-controls` under `plugins/entries`. Use your GitHub login for the author and declare the permissions your plugin needs. This example creates a panel, a text field and two buttons.

**plugin.json**

```json
{
  "api": 3,
  "id": "my-controls",
  "name": "My Controls",
  "version": "1.0.0",
  "author": "YourLogin",
  "category": "Playback",
  "description": "Two playback shortcuts.",
  "edition": "both",
  "license": "MIT",
  "changes": "First version.",
  "permissions": ["ui", "playback.control", "track.read"],
  "events": ["track", "playback"],
  "settings": [
    {"key":"caption","type":"text","group":"Display","label":"Caption","choices":["Playing"]},
    {"key":"seconds","type":"range","label":"Rewind","choices":["5","10","15","30"]}
  ],
  "panels": [{"heading":"Transport","text":"Select a song before using the buttons."}],
  "effects": {}
}
```

**main.lua**

```lua
local replay = use("replay.lua")
emit("title", yada.settings.caption)
emit("note", yada.track and yada.track.title or "No song selected")
emit("button1", "Replay " .. yada.settings.seconds .. "s")
emit("button2", yada.playing and "Pause" or "Play")
if yada.event == "command" then
    if yada.command == 1 then replay() end
    if yada.command == 2 then emit(yada.playing and "pause" or "play", 1) end
end
```

**replay.lua**

```lua
return function()
    emit("seek", math.max(0, yada.position - tonumber(yada.settings.seconds)))
end
```

A complete package contains `plugin.json`, `main.lua` and up to 23 other files. Names use a lowercase letter followed by up to 47 lowercase letters, numbers or hyphens and one extension. Lua modules share the current restricted environment. Each `use("file.lua")` runs the module and returns one value. There are 24 imports per invocation. Paths, bytecode and arbitrary imports are unavailable. API 3 provides Lua UTF-8 helpers, string case conversion, slicing and length, and table concatenation, insertion, removal, packing and unpacking. String patterns, bytecode dumping, string repetition and table sorting are disabled.

Include `guide.md` and other Markdown files for the Docs tab. The viewer renders headings and paragraphs. The read-only Code tab groups files under Sources, Assets, Documentation and Configuration. The tree is derived from file extensions. The actual bundle uses flat file names. Provide a square `icon.png` for listing and detail views, a wide `cover.png` for Discover, and additional PNGs for Preview. The gallery excludes `icon.png` and `sprites.png`. Package size counts the decoded files including the manifest. It excludes external local textures. The Store uses the manifest author, category, version, edition, changes, license, description and permissions offline. Images are limited to eight PNGs, 96 KiB each and 1024 × 1024 pixels. Use a wide 3:1 banner. The assembled JSON, including base64, must still fit the package limit.

## Page and settings

- Add up to 12 `panels` with `heading`, optional `text` and optional `image` referencing a bundled PNG. The player renders native controls. A plugin can update its card and emit `button1` through `button8`. On click, `yada.command` is 1–8 or 0 for the original `button`.
- Settings use `key`, `label`, optional `group` and `hint`, and a list of strings in `choices`. Set `default` to one of the choices or omit it to use the first. For a choice with at least three items, `fullOnly` may name the last item to hide in Lite. It cannot be the default. Use `when` with an earlier field and exact value, such as `mode=Follow`, for a conditional control. A package may have 48 fields. Use `choice`, `range`, `toggle` (On/Off), `color` (#RRGGBB) or `text` (one default, up to 512 UTF-8 bytes per saved value). Non-text fields take 2–64 values. Each change restarts the host and delivers `startup` with the new settings. Local data is plain text. Never request passwords or service keys.
- `player.layout` supports `"effects":{"dock":"bottom","order":"artist"}`. The dock preference applies where Material would normally show a side player. `yada.apple` and `yada.glass` indicate the selected style and glass preference with layout or theme permission. Compiled modules handle custom layout geometry.
- Provide `music.source` and a `sources` array with up to 64 objects like `{"title":"Station","url":"https://example.org/stream"}`. Use public direct media links that you may distribute. The host shows the destination and plays a selected source through its normal decoder. URLs are stored with track metadata. Credentials, signed temporary links, web search, service login, playlist discovery and arbitrary HTTP callbacks are outside this Lua interface. A trusted native module can implement a provider with the existing Source resolver.

## Events and access

Windows 2.8 adds [live fields and control commands](sdk/LIVE.md) to API 3. Declare only the permissions used by the script.

Declare an `events` array for opt-in event names. An empty or absent list defaults to page, track, playback and lyrics. `startup`, `command`, explicitly requested `tick` and overlay frames have dedicated delivery. No ordering guarantee exists across track changes. The host can discard obsolete results. Refresh your display from snapshots.

| Event or action | Permission | Behavior |
| --- | --- | --- |
| `page`, `track`, `playback`, `lyrics`, `theme` | Corresponding snapshot permissions | Use [the API 2 fields](API.md#permissions). Theme outputs from the theme event are ignored to prevent loops. |
| `focus`, `blur`, `resize` | `window.read` | `focused`, `width`, `height` in logical pixels |
| `seek`, `liked` | `track.read` | Current position or changed like state |
| `volume`, `audio` | `audio` | Volume, mute and normalization state |
| `queue` | `queue.read` | Queue snapshot and `repeatMode` |
| `playlists` | `playlists.read` | Up to 128 local `playlists` with name and count |
| `like`, `bookmark` | `library.control` | User command to toggle the current favorite or save its position |
| `playLibrary` | `library.read` + `playback.control` | Play a one-based item from the current library snapshot |
| `queueLibrary`, `nextLibrary` | `library.read` + `queue.control` | Append or play next from the same snapshot |
| Room snapshot | `room.read` | `room` and `guest` booleans, no participant identities |

## Overlay frames

Declare `overlay` to receive `frame`. These callbacks run on a worker, draw only in the player window and never consume input. Return early from your normal command handler for frames. Use `draw` and `remember` instead of `emit` there. The host limits the overlay to 180 primitives per invocation and four active layers. Frame delivery slows during inactivity and pauses while minimized, asleep, occluded or in modal UI. Avoid per-frame metadata processing. Respect `yada.reduced` with the `ui` permission.

- Read `time` and `dt` in seconds, `width`, `height`, `x`, `y`, `inside`, `wheel`, `pressed` and `click`. When `click` is nonzero, `clickX` and `clickY` give the last button-down hotspot in the same window coordinates as `x` and `y`. Use `clickX or x` and `clickY or y` on older hosts. Button bits are 1 for left, 2 for right and 4 for middle. Optional `stageX`, `stageY`, `stageWidth` and `stageHeight` identify the center and size of a visible settings preview.
- `remember(1, value)` updates one of 32 finite numeric slots, available as `yada.memory[1]` on the next frame. They reset when the plugin host restarts. Persistent data uses the separate `storage` command.
- The host tracks the pointer before handling captured drags. During motion it schedules callbacks with the display, coalescing requests while a previous frame is in flight. Integrate position using elapsed time. The callback rate depends on display, workload and reduced motion.
- `draw("model", x, y, scale, heading, bank, "b2", opacity, roll, phase, animating)` draws the built-in flying wing on Full. Check `yada.full` first. Scale is in (0, 4], heading in radians measured from the downward axis toward the right, bank in [-1, 1], roll is 0 for level flight, 1 or 2 for opposite axial rotations and phase is in [0, 1]. Set the optional boolean `animating` to true only while moving to request display cadence between pointer events. Omit it or pass false when parked. Reduce Motion and suspended windows override this hint. Use `yada.refreshing` to suspend trails while the player owns the aircraft. The first B-2 layer joins standard refresh automatically. See [flight.lua](entries/b2-spirit/flight.lua) for an example.
- `draw("box", x, y, width, height, radius, 0x1e90ff, opacity)` and `draw("line", x1, y1, x2, y2, thickness, 0x1e90ff, opacity)` use logical pixels.
- `draw("image", x, y, w, h, radius, "cover.png", 1)` displays a bundled PNG. `draw("sprite", x, y, w, h, 0, "sprites.png", 1, columns, rows, index)` draws a zero-based cell in row-major order. Up to 64 rows and columns are supported. The optional `local.textures` permission permits PNG sheets from `assets/plugins/<id>/` beside the executable. File names are flat. Local sheets are decoded on demand and never passed into Lua as bytes. A numbered family (`name0.png` through `name7.png`) denotes eight views of the same character. The player can preload adjacent views and temporarily use the nearest view of that family while turning.

This API is intentionally scoped. Check the [native hooks](API.md#native-extensions) for full-trust extensions. Only compile code reviewed as part of YadaMusic itself.
