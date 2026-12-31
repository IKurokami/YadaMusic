# YadaMusic live SDK for Windows 2.8

The Windows development build supports Lua API 3 and native ABI 1. Full and Lite share the data model. Karaoke, playback speed changes and DJ decks require Full. The API reads only the player’s output and metadata. It does not capture system sound or open the microphone.

## Native quick start

Include [yada.hpp](yada.hpp). Build a DLL using the [Store instructions](../MARKET.md). The original event prefix is unchanged. Check `Event::valid()`, then check `get("sdk.live") == "1"` for the extensions. The helpers check the size of the optional tail and return false on an older host. C callers must check the event size through the field they intend to use. Treat all event pointers as borrowed until return. Copy only values when sending work to a background thread.

```cpp
#include "yada.hpp"
void YadaPluginV1(const YadaEventV1* raw){
    yada::Event e{raw};
    if(!e.valid() || e.name()!="paint" || e.target()!="meter")return;
    YadaLiveV1 data{};
    if(e.get("reduced")=="1" || !e.snapshot(YADA_AUDIO | YADA_PALETTE,data))return;
    float step=raw->width/32;
    for(int i=0;i<32;++i){
        float h=data.bands[i]*raw->height;
        e.shape(YADA_LINE,(i+.5f)*step,raw->height,0,-h,step*.6f,0xff000000|data.accent);
    }
    if(e.get("playing")=="1")e.send("animate");
}
```

Register a [panel region](../PANEL-UI.md) with `e.region("meter",180)` during the panel callback. The complete [Visualizer example](../native/native-visualizer/plugin.inl) demonstrates registering navigation, picking an effect and painting a region.

### Live snapshots

Pass a bitmask and check `data.available` for the fields returned. See [yada_live.h](yada_live.h) for the exact C types. No host pointers appear in the result. Use `get("full")` to distinguish editions.

| Mask | Fields and units |
| --- | --- |
| `YADA_AUDIO` | 32 logarithmic `bands`, 128 signed `wave` samples averaged from 1024 mono samples, `bass`, `mid`, `high`, `energy`, `beat`. Wave spans −1 to 1. Levels span 0 to 1. Beat is a decaying bass onset. |
| `YADA_PALETTE` | `seed`, `accent`, `background`, `foreground` as RGB integers derived from cover art. The fallback seed is 0x5364b7. |
| `YADA_ROOM` | `live`, `guest`, `people`, `requests`. The `room` event reports changes to membership or request counts, live status, queue cursor or playback. No identities or invite details. |
| `YADA_STATS` | Library totals `plays`, `songs`, `liked`. Cached for up to five seconds and invalidated on track and like events. |
| `YADA_DECKS` | Full only. `cross` and `decks[0..1]` with loaded, playing, loop, position in seconds, analyzed or tapped BPM, channel level, low, mid, high and filter. `remix` signals a new published deck mix. |
| `YADA_TRANSPORT` | Configured `speed` ratio, `loopStart`, `loopEnd` in seconds. Both loop endpoints are zero when inactive. |

Read audio only while visible. A read requests 250 ms of analysis at 48 kHz. The first snapshot may be silent. Renew from paint or overlay frames. The audio callback never invokes plugin code. Values are recent independent samples, without a guarantee that all bins belong to the same audio block.

Use `get("lyrics.current")`, `lyrics.next`, `lyrics.index` (one-based, 0 before the first line), `lyrics.count`, `lyrics.active`, `lyrics.start`, `lyrics.end` and `lyrics.progress`. Start and end are document seconds. The current line follows the player's corrected lyric clock and can remain visible during a rest. Progress is the fractional UTF-16 position in that line.

### Playback sampling

Call `e.heartbeat()` on startup to receive a `heartbeat` event approximately once per second, including while paused or minimized. Use `get("track.id")` for the current library key and `get("playback.position")` for the decoder position in seconds. An empty position means the decoder has no matching track. Reset sampling on seek and start a new listen on a track event. The built-in [Yada Scrobbler](../native/native-scrobbler) demonstrates this API.

### Drawing and room artwork

`shape(kind,x,y,w,h,size,argb,endArgb)` is paint-only. Coordinates are local DIPs. For `YADA_LINE`, w and h are signed deltas and size is the stroke width. For `YADA_GRADIENT` and `YADA_COVER`, size is the corner radius. `YADA_GLOW` draws a radial glow in the rectangle. Colors are straight ARGB.

Register a choice field with 2–8 entries starting with **System**, then call `e.roomVisualizer("listen","listen")` or `e.roomVisualizer("karaoke","karaoke")` during startup. The second argument is the setting key. The player paints the first active non-System provider in catalog order. The host supplies a square paint region with target `room.listen` or `room.karaoke` and preserves artwork clicks, transitions and singer controls. Draw the artwork with `YADA_COVER`. The Settings picker requests `preview.<key>.<zero-based index>`. Keep previews static and respect Reduce Motion. Lite hides registered Karaoke pickers.

### Actions

**Editing the queue.** Read `queue.editable` and `queue.version`. The query `queue.page.0` returns JSON with `version`, `total` and up to 20 upcoming `rows`. Increase the offset for later pages. Each row has an opaque `item` identifying that occurrence. Send `e.send("queue.play",item)`, `e.send("queue.remove",item)` or `e.send("queue.move",item,destinationItem)` from a controller, activation or panel action. A move places the source at the destination's previous index. Re-read after an edit or version change. The host rejects obsolete tokens and edits to the current or past entries. Query `queue.thumb.<item>` for a small JPEG on demand. An empty result means pending and a single dash means unavailable.

**Search artwork.** Query `songs.thumb.<id>` with the complete result ID from a completed search in the same module. The response follows the same JPEG, pending and unavailable conventions as queue artwork. Only request visible thumbnails. Looking up artwork leaves the queue unchanged.

For asynchronous song search, call `e.send("songs.search.library","1","blue")` or `e.send("songs.search.music","2","blue")` with a unique numeric ticket (up to 16 digits) and a query up to 120 UTF-16 units. Poll `e.get("songs.results.1")` on controller ticks. Empty means pending. Success returns up to 24 JSON rows with `id`, `title`, `artist` and duration in seconds. An object containing `error` signals failure. Pass the returned string ID to `e.send("songs.enqueue",id)` to append to the manual queue or `e.send("songs.enqueue",id,"next")` to insert immediately after the current song. IDs are scoped to the module and expire after three minutes, eviction from the twelve most recent searches, controller unsubscribe or shutdown. Check `queue.available` before adding. `queue.upcoming` returns up to 20 rows in queue order without IDs.

[Yada Remote](../native/native-remote) calls `e.controller()` from `panel.action` when a user starts a session and `e.send("controller.unsubscribe")` from the stop action. For a controller that needs to run continuously, subscribe at startup.

Read `playback.available`, `playback.shuffle`, `playback.repeat` (0 off, 1 all, 2 one), and `queue.next` (display text). Call `e.send("playback.transport","pause")` from an activation, panel action or controller event. The other commands are `play`, `next`, `previous`, `previous-track`, `shuffle`, `repeat`, `mute`, `seek` and `volume`. The last two take a fraction from 0 to 1. For example, `e.send("playback.transport","seek",{},.5)` seeks halfway through the current track.

Use `previous-track` for a gesture that always moves back one entry. The normal `previous` command restarts playback after three seconds. For a preview of the adjacent cover, query `queue.thumb.<version>.previous` or `queue.thumb.<version>.next` using the current `queue.version`. These follow manual skips, including wraparound.

Native controllers can use `e.send("songs.replay",id)` with an ID previously read from `track.id` to play that song while preserving upcoming tracks. Check `queue.editable` and `playback.available` first. Remote resolves only handles from its current session.

Use `lyrics.previous`, `lyrics.next2` and `lyrics.next3` for surrounding lines. When `lyrics.version` changes to a nonempty value, query `lyrics.lines` once for a JSON object containing a boolean `timed` and a `lines` array of strings. For timed lyrics, call `e.send("lyrics.seek",version,{},index)` with the one-based line index. The host checks the version and applies the same time offsets as the desktop player.

The optional `timing` array has one `[startMs,endMs,words]` entry per line. Each word uses `[first,last,startMs,endMs]` with zero-based UTF-16 offsets into that line and an exclusive end offset. Times are absolute document milliseconds. An empty word list indicates line-only timing. Compare timestamps with `1000 * (playback.position + lyrics.shift)`. The shift includes the user offset, document offset and player lead in seconds. Read it alongside the current position since it can change independently of `lyrics.version`. If the timing array is absent, use `lyrics.index` and `lyrics.progress`.

The optional `track.thumbnail` query returns cached JPEG bytes for the current track. Both this query and `lyrics.lines` support up to 3 MiB. Use the returned string's size, since JPEG data can contain zero bytes. `file.<name>` reads a bundled file up to 256 KiB. Respect `hidden`, `offline` and `preview` when starting network services.

Native `activate` and `panel.action` callbacks may call these helpers. A hardware plugin can opt in with `e.controller()` on startup. Drain pending input on the UI thread during `controller` events, approximately every 33 ms. Never retain an event or send directly from a device callback. A true return means the host accepted the request. Deck-specific preconditions such as having BPM data still apply.

| C++ | Raw operation | Behavior |
| --- | --- | --- |
| `e.loop(12,16)`, `e.stopLoop()` | `playback.loop`, value `12,16` or `off` | One owner, minimum 250 ms, endpoints inside the current track. Implements practice looping by seeking with a 20 ms timer. Expect decoder and buffering latency. Track changes, unloading and deck operation cancel it. |
| `e.speed(.85)` | `playback.speed`, number .85 | Full. Edits the current song’s Studio speed from 0.70 to 1.50. Existing pitch mode and intensity apply. Rejects unreachable rates and Compare. |
| `e.deck("B.level=65")` | `remix.deck`, value `B.level=65` | Full, Remix page in manual mode. Prefix with A. or B. Use play (toggle), cue, sync, loop, in, out, half or double. Fader ranges are level and cross 0–100, tempo 70–150, low/mid/high −26 to 6, filter −100 to 100, trim −60 to 9. |

Commands are blocked during setup, modal dialogs, guest playback, Pulse, safe mode and plugin updates.

## Lua API 3

Declare permissions in the manifest. Values appear on the `yada` table, including overlay frames. The Lua sandbox filters every recipient even when several plugins share a worker batch. Subscribe to `room` or `remix` explicitly in `events`. Use a user-triggered `command` for actions. The player accepts one action per command.

| Permission | Fields or commands |
| --- | --- |
| `audio.spectrum` | `spectrum[1..32]`, `waveform[1..128]`, bass, mid, high, energy |
| `audio.beat` | beat |
| `track.palette` | palette.seed, palette.accent, palette.background, palette.foreground |
| `lyrics.read` | line, lineIndex, lineStart, lineEnd. Non-frame events also include up to 128 lyric rows. |
| `room.read` | room, guest, roomLive, people, requests |
| `stats.read` | stats.plays, stats.songs, stats.liked |
| `playback.loop` | loopStart, loopEnd, `emit("loop","12,16")` or `emit("loop","off")` |
| `playback.speed` | speed, `emit("speed",0.85)` on Full |
| `remix.read` | decks.cross, decks.A and decks.B on Full |
| `remix.control` | `emit("deck","A.low=-3")` on Full |

Example overlay with `overlay`, `ui`, `audio.spectrum` and `track.palette` permissions

```lua
if yada.event == "frame" and not yada.reduced and yada.spectrum then
    for i, level in ipairs(yada.spectrum) do
        local x = (i - 0.5) * yada.width / 32
        draw("line", x, 72, x, 72 - 36 * level, 3, yada.palette.accent, 0.85)
    end
end
```
