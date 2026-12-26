# Memory architecture

The application remains a native Win32 process. Full and Lite use the same ownership rules. The large optional lyric renderer is compiled into Full. A reference counted handle crossing a worker boundary owns its data until the callback returns. The window thread owns interaction, layout, Direct2D drawing and the currently presented surface.

## Launch and device lifetime

```mermaid
flowchart TD
  A[Process entry] --> B[HWND, input and resume request]
  B --> C[WARP and first real layout]
  C --> D[First present and input pump]
  B --> E[File worker reads SQLite resume data]
  E --> F[Post resume, then build library index]
  D --> G[Hardware worker, offscreen validation]
  G --> H{Ready and safe to switch?}
  H -->|gesture or composition| D
  H -->|yes| I[Drop UI device references and retire WARP]
  I --> J[Attach the new chain to the same HWND]
  J --> K[Replay bounded artwork, first hardware present]
  H -->|preparation failed| L[Keep WARP, release transfers]
  J -->|attach failed| M[Recreate WARP on demand]
  K --> N[Pressure or idle cleanup]
  F --> N
```

* `App::resetGraphics` first drops device-specific previews, lyric surfaces and navigation snapshots. The window, native text editor, input state, animation clock and DirectWrite layouts survive. Promotion waits for pointer capture, active gestures and composition to finish.
* `Canvas::prepareHardware` creates a candidate on a worker. The current renderer continues drawing. Both devices can exist until the worker validates the replacement. There is only one HWND swap chain. The first hardware present follows retirement of the old chain. A failed attach recovers through WARP, so retaining a second inactive canvas indefinitely is unnecessary.
* `Canvas::releaseDevice` detaches the target and unregisters occlusion, releases pages, scene, artwork, video, brushes, glass views, render target, contexts, latency handle, old swap chain and DXGI factory. It clears deferred D3D bindings and flushes on retirement. The temporary device also gets a DXGI trim. This flush is outside the ordinary frame loop. Geometry from a replaced D2D factory is invalidated before its successor is used.
* A local transfer batch owns decoded pixels during replay. Each successful upload frees the corresponding vector. An exception destroys remaining vectors. A normal hardware upload stores only the resulting bitmap. Worker completions move the backing vector into the temporary cache while preserving theme and crop metadata. If a sharper image already exists a failed upgrade cannot replace it with a worse thumbnail.
* Failure before adoption keeps the working WARP renderer, drops the transfer list and restores the full effects pipeline where supported. The experimental DIB and software Direct2D modes have no resident standby renderer after promotion. Device loss uses the same teardown and rebuild path.
* Two BGRA8 buffers and frame latency one remain in production. The payload estimate is `width × height × 8` bytes. The actual driver allocation can have different pitch, tracking data and compositor surfaces. Reducing the chain to a single buffer would require changing presentation semantics. No triple-buffer win was established.

## Budgets and eviction

All byte sizes are binary units. Entry limits and logical texture sizes constrain application ownership. Driver allocations, allocator slack, WIC internals and a worker still holding a shared response are outside those figures.

| Owner | Active budget or bound | Last use and eviction |
| --- | --- | --- |
| `Canvas::images` | 168 entries, 40 MiB BGRA payload, up to four recent large player keys | LRU, count and cost charged on replacement. Idle target 112 entries / 6 MiB. Minimized target 56 / 3 MiB. Low memory target 2 MiB. The soft pass spares the selected song and covers drawn in the last two image frames. |
| `Canvas::transfer` | 4 MiB, 32 WARP entries or 8 in the experimental DIB path | Exists for the temporary renderer. Replacement removes the older key. Oversized covers are requested again on the new device. |
| `residency::Artwork` | 32 admitted local or catalog jobs, 16 MiB of requested square BGRA pixels, up to 16 MiB extra for selected artwork | One ticket per key. The UI charges until completion even after cancellation. Four missed frames or minimization marks obsolete jobs except the selected song. A worker checks before doing work and the completion checks again. A read already inside WIC can finish. |
| Missing artwork and palette hints | Soft limits of 4,096 missing keys and 2,048 theme seeds | After presentation, remove at most 64 hints per table while inspecting at most 512 entries. Skip current, pending and visible keys. Keep palette information for cached covers. No full cache flush on an online miss. |
| Local and remote decoders | One local picture worker, three catalog lanes. The foreground cover can jump the queue. | Local jobs capture the path. Online workers hold immutable encoded data during WIC decode. Other sources such as room art and avatars use their existing source-specific limits and the shared pending-key set. |
| `MetadataCache` | 6 MiB including string capacities and key lengths, 96 entries. SQLite disk budget defaults to 24 MiB and caps at 64 MiB. | Deduplicate in-flight requests. TTL and cost-based eviction. Pressure and minimize drop memory and release SQLite cache pages. Existing readers, request epochs and persistent responses survive. |
| `Canvas` text and geometry | 540 layouts, 90 formats, 190 paths, 24 gradients, 8 radial brushes | Crowded idle caches shrink to 240 layouts and 128 paths. Pressure or minimize retains up to 96 layouts, 32 formats and 64 paths and releases gradients. Fonts and fallback families remain intact. |
| D2D and DirectWrite | D2D cache hint 2 MiB during bootstrap and 8 MiB after adoption | D2D clears aged resources on crowded cleanup and clears unused resources on minimize or pressure. Glyph atlas ownership stays with DirectWrite and D2D. This hint cannot cap the driver's total memory. |
| `GlassPipeline` | One reusable region, rounded to 256 by 128 pixel increments. A frosted pass can request seven mip levels. | Allocate on demand. Release a stale capture after the grace period, after a resize burst leaves it larger than the window plus its allocation rounding, pressure, minimize or retirement. Never reduce effect samples or player resolution in response to pressure. |
| Pages, scene and previews | Current page, transition sources and up to 20 history thumbnails of at most 640 × 408 pixels | Discard a safe minimized page and scene. Protect reverse navigation, overview, sidebar, room transitions, dragging and modal state. Device replacement clears all device references. |
| Store | Library SQLite page cache target 2 MiB, metadata DB 512 KiB | Scoped statements. File worker requests `PRAGMA shrink_memory` after hydration of 4,096 or more tracks and during minimize or pressure. No forced WAL checkpoint or database rewrite. |
| Rust range leases | 64 KiB header, 256 KiB later ranges. Per reader one behind and three starting at the cursor. Header and final block may remain. | Sparse resident ranges and outstanding claims. A second decoder shares bytes and cannot claim a pending range twice. Detaching one reader prunes unneeded blocks. The last warm window can serve a decoder reopening a lease. |
| Audio | 64 blocks of 1,024 frames, two float channels and one cue channel plus timing data. Five blocks of base prebuffer plus room timing margin. | The audio engine allocates its ring when required. Pressure cleanup never touches decoder state, callback memory, the next track, microphone or active decks. HLS retains its existing 16 MiB per-segment safety check. |

### Grace period and pressure handling

`residency::Lifetime` implements Uninitialized → Initializing → Active → Idle → Evictable → Released for the capture texture. Reuse marks it active and updates the monotonic timestamp. The default grace is 3,000 ms. `YADAMUSIC_CACHE_GRACE_MS` selects 500–60,000 ms for experiments. A one-shot window timer is scheduled after artwork uploads, capture changes, adoption and minimize. A capture going idle restarts the grace interval. Input, scrolling, dragging and native composition can postpone a foreground cleanup.

The Win32 pump waits for a low-memory notification alongside input, the frame clock and file picker. After a notification it waits for the opposite signal. This avoids spinning on a signaled, level-triggered handle. A short timer gives pending input priority. No polling thread runs in production. Events request normal cache eviction, Direct2D resource release and, for minimized devices, DXGI trim. The implementation does not set working-set sizes, empty the working set, page out user data or move allocations to a helper process.

### Artwork and visible UI

At 54 physical pixels or less a 96 px thumbnail still covers the short axis of a 16:9 source. Other thumbnail tiers are 128, 384, 512, 768 and 1,024. Player tiers remain 256, 640, 1,024, 1,280 and 2,048. Small online cells reuse the 128 px compressed rendition. WIC scales before copying into a PBGRA vector. A 96 × 96 square uses 36 KiB against 64 KiB at 128 × 128. The 43.75% difference applies to that pixel payload alone.

UI pages draw visible rows and track node use by frame. The UI sweeps stale nodes periodically or when the node map exceeds 1,024. Search and grouping still require a complete searchable index. Hydration builds that map directly on the file worker after posting a small resume result. SQLite remains authoritative. A local `Track` has a null catalog handle. Remote records share an immutable bundle of image URL, artist ID and album ID. Refresh replaces the bundle without invalidating in-flight snapshots. The Release x64 record shrank from 440 to 360 bytes before separately allocated text. The direct difference for 30,000 tracks is 2.29 MiB. Heap size classes, SQLite and driver behavior also affect process measurements.

## Optional resources

Existing components have separate safety conditions. Only the capture uses the explicit six-state helper. These are the equivalent lifecycle boundaries for other owners.

| Component | When needed | Safe release boundary |
| --- | --- | --- |
| InnerTube, authentication and networking | The provider object is available at startup. Restoration, credentials, catalog pages, radio, suggestions and artwork use staged worker requests. | Cancellation tokens supersede obsolete requests. Response bodies obey request limits. The curl pool holds at most eight idle multi handles with a six-connection setting per handle. Pressure evicts the metadata cache. |
| WebView2 | Sign-in and profile management create a site on demand. | The window closes its controller and drops web handles. Late callbacks check generation. User profile data is preserved. |
| FFmpeg, Media Foundation and audio | Decoder work follows a source or explicit action. Device scanning and any next-song preparation are separate from the first frame. | Workers own readers, media sessions and callbacks. Stop and cancellation follow the existing playback lifecycle. No forced library unload. |
| Music video | A catalog recording may need an availability probe even in image mode to display the toggle. The decoder needs an open video surface. | Five seconds without video closes the decoder and frees its CPU frame. The UI clears invalidated bitmaps. |
| Kinetic lyrics | Full builds construct effect resources when drawing lyrics. | Release after the lyric reveal transition or on device loss. |
| Remix, Pulse, rooms and karaoke | Explicit activation, playback or a prepared deck starts work. Clips are limited to about eight seconds. | Deck reset, leaving Pulse, stopping room ownership or disarming microphone returns the relevant resources. Preserve shared monitoring and live audio. |

Workers start on first enqueue. A started worker may retain a thread stack while waiting on its condition variable. The post-start idle path does not synchronously join workers. Shutdown first cancels work and drains dependent owners before releasing the audio engine and providers. There is no automatic DLL unloading while callbacks remain possible.

## Choices and remaining costs

* The [BloodQL graphics patch](https://github.com/UrosNikolic/bloodql/blob/b3845edd4eaf356421940c3dfc308e9d3e02008f/patches/0001-low-graphics-memory.patch) controls graphics allocation policy in its own backend. YadaMusic uses D3D11 and Direct2D. The directly applicable ideas are scoped allocations, bounded caches and measurement of actual residency.
* A reserved virtual range is not a private commitment. The sparse Rust index addresses up to 16 GiB without reserving a per-block table. The old 65,537 optional slice handles at that limit alone occupied about 1 MiB on x64. Ordinary short tracks save much less. The small linear search trades constant indexing for bounded active-window scans. The FFI copies the supplied bytes once into owned storage before returning. No borrowed host pointers cross async work.
* Arena replacement, broad string interning, custom heaps and mapped SQLite pages were not adopted. The observed costs do not establish that any would improve both commit and latency. An arena retaining a high-water allocation would need its own release policy.
* Persistent warm drivers, the text stack, library search strings, started workers, compressed responses and user-created content still cost memory. Protected keys can temporarily keep the artwork hints above their soft limits. The logical budgets do not constitute an application-wide hard limit. See [measurements and open validation](MEMORY_BENCHMARKS.md).
