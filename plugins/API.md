# Windows plugin API

See the [live SDK](sdk/LIVE.md) for Windows 2.8 native snapshots, room visualizers, drawing, controller events and the corresponding Lua API 3 permissions.

[Native panels and sidebar symbols](PANEL-UI.md) in Windows 2.7.1 add tabs, conversation rows, theme colors and custom drawing. Check `event.panelUI()` before using panel UI 2. ABI 1 remains compatible with 2.7.0.

Read the [Store guide](README.md) for testing, submissions and publication. See [the parser](../src/plugins/store.cpp) and [review checks](../tools/plugin_review.py) for exact validation. Use UTF-8. JSON is limited to 16 KiB. Every Lua or Markdown file is limited to 32 KiB. API 3 allows 256 KiB for the assembled package, including encoded images. Earlier API versions accept 48 KiB.

## Declarative effects

All API levels support `effects`. With `theme` permission set `"accent": "#007AFF"` or use `"$shade"` to read a setting named `shade`. All choices must be valid RGB hex colors. With `player.layout` set `"order": "artist"` to show the artist first. API 1 requires at least one effect. API 2 and 3 may use an empty effects object.

See [API 3 packages](PACKAGES.md) for named modules, controls, cards, sprites, extra events and music sources. API 1 and 2 allow 12 settings with 2–20 choices each.

## Lua events

Each event runs the UTF-8 source in a fresh [Lua 5.4](https://www.lua.org/manual/5.4/) state on a worker. No script runs on the audio or drawing threads. Read `yada.api`, `yada.full`, `yada.event` and `yada.settings`. Globals reset between events.

```lua
-- Permissions: ui, playback.control
local seconds = tonumber(yada.settings.seconds) or 10
emit("button", "Replay " .. seconds .. " seconds")
if yada.event == "command" then
    emit("seek", math.max(0, yada.position - seconds))
end
```

- `startup` runs after restoring plugins and when the host restarts after configuration changes. Use it to build your card.
- `page`, `track`, `playback` and `lyrics` report navigation, track loads, playback state and available lyric data. Data is a snapshot and may be absent during loading.
- `command` is sent to the plugin whose card button was pressed. Emit at most one playback, audio, queue or navigation action. The host suppresses actions during modal dialogs, setup, guest playback or Pulse.
- `tick` is opt-in via `emit("timer","on")` with `ui`. Expect about one event per second during active playback with an awake display. Send `"off"` to unsubscribe. Avoid expensive work. The host caps pending batches at eight and can drop events or discard stale track results.

## Permissions

All fields below belong to `yada`. Outputs use `emit(key, value)` with a string or number. For actions without parameters use `"1"`. Time and duration are in seconds. Arrays start at 1.

| Permission | Snapshot | Outputs |
| --- | --- | --- |
| `ui` | `page`, `dark`, `reduced` | `title`, `note` and `button` on the Store panel, `toast` outside tick, `timer` |
| `theme` | `page`, `dark`, `reduced` | `accent` as `#RRGGBB` |
| `player.layout` | — | Declarative artist order |
| `track.read` | `track` when available, `playing`, `position`, `duration` | — |
| `playback.control` | `playing`, `position`, `duration` | Command only. `play`, `pause`, `next`, `previous`, `seek` |
| `queue.read` | `queue` (first 64), `cursor`, `total` | — |
| `queue.control` | — | Command only. `jump` to a one-based index, `shuffle`, `repeat` |
| `library.read` | `library` (up to 64 tracks), `libraryCount` | — |
| `lyrics.read` | `line`, `lyrics` (first 128 rows with `time` and `text`) | — |
| `audio` | `volume`, `normalized` | Command only. `volume` from 0 to 1, `normalize` on/off |
| `navigation` | — | Command only. `navigate` to home, library, liked, playlists, history, queue, lyrics, stats, bookmarks, settings or remix (Full) |
| `storage` | `data` saved for this plugin | Command only. `save` replaces the local UTF-8 string, up to 2 KiB |

Track objects contain `title`, `artist`, `album`, `genre`, `format`, `duration` and `liked`. The API exposes no credentials, paths, network requests, OS calls or arbitrary code loading. Available Lua helpers are `math`, `type`, `tonumber`, `tostring`, `ipairs`, `pairs`, `next`, `select`, `assert` and `error`.

The [runtime](../src/plugins/runtime.cpp) caps the Lua allocator at 2 MiB per invocation. It checks the 80,000 instruction and 50 ms execution budgets every 1,000 VM instructions. This is cooperative resource limiting inside the app process. It provides no OS-level isolation. Up to 12 outputs of 2 KiB each are accepted. Script failure or a denied output discards that batch for the plugin and stops its activity. Inspect the plugin card to retry.

## Native extensions

Native packages use API 2 metadata, `native` permission and the Windows x64 ABI 1 entry point `YadaPluginV1`. [Titlebar Volume](native/native-titlebar/plugin.cpp) demonstrates event handling and [view registration](NATIVE-VIEWS.md). Use [panel UI](PANEL-UI.md) for settings or content and [live operations](sdk/LIVE.md) for audio, playback and room events. Each call has a bounded lifetime. Copy borrowed data before returning and keep blocking work off the UI thread.

Windows 2.8.1 supports optional service contracts for provider-owned data, catalog requests, font roles, smart playlist selection and supervised render workers. See [the provider contracts](DEVELOPMENT.md#implement-a-provider) and [public C headers](sdk/yada_providers.h). The manifest names required services. An incompatible host refuses activation.

[Build and distribute a plugin](MARKET.md) separately from the player. Only reviewed signed native packages belong in the public Store. Native code can access your Windows account. A signature verifies the publisher and integrity of the package. It cannot prevent a trusted module from hanging the player or accessing personal files. Use a disposable profile when developing.
