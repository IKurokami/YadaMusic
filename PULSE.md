# Pulse in YadaMusic Full

Open **osu!** in the sidebar. Full scans the local osu!lazer and osu!stable libraries on first visit or when resuming an osu! song at startup. Use Refresh after adding or removing beatmaps. No sign-in or online search is needed.

1. Select a song to play it. The same scrolling list expands to show its difficulties. Click a difficulty to launch Pulse through the Island.
2. Search by song, artist, difficulty or mapper. The star range and mode and collection selectors filter individual difficulties. Sort and group act on the remaining songs. Selecting the last star value removes the upper bound. Stable charts without ratings appear when the lower bound is zero.
3. Use Up and Down to choose a difficulty and Enter to start. Space toggles playback, Left and Right seek five seconds and F11 toggles fullscreen. Click the viewer or press Esc to return. Ctrl + G returns to the current osu! track in the library.
4. While an osu! song is playing, pull the Island down from any page where it is available. The library opens and begins preparing the selected chart as you drag. Release near the bottom edge to enter Pulse. Release earlier to stay in the library and cancel preparation.

Full remembers the last osu! song and the difficulty chosen for each song. If the last track was from osu!, the player restores its position paused on a normal launch. Sort, Group, mode and collection are saved between sessions. Search text and the star range reset. If the saved difficulty is missing or filtered out, the first visible difficulty is highlighted until you choose another or the saved one becomes available again.

The single list adapts osu!lazer’s [beatmap panel](https://github.com/ppy/osu/blob/master/osu.Game/Screens/Select/PanelBeatmap.cs), [carousel](https://github.com/ppy/osu/blob/master/osu.Game/Graphics/Carousel/Carousel.cs) and [filters](https://github.com/ppy/osu/blob/master/osu.Game/Screens/Select/FilterControl.cs) for Direct2D. The mode selector filters local charts. Lazer collections and existing grades come from the local database. Grades use the best stored result per chart and ruleset across local profiles because YadaMusic does not sign in to osu!. No scores are written.

Pulse draws the local background and timed notes over the existing audio clock. It has no player judgement, score display, hit sounds, video or storyboard layers. For osu!standard, Full uses the [same renderer](https://github.com/Ohdmire/osu-replay-render/tree/a5bbe038e0659420c067765c205cb5320dff6436) as [Aria](https://github.com/Ohdmire/Aria/blob/72c8f0cdb1294f8db5d76e45b168e4b662c11a49/src/wall/mod.rs#L3332-L3353). Pulse uses the bundled skin, beatmap colours, normal speed, 70% background brightness and no HUD or cursor. The library generates autoplay data internally. The app does not collect player input for scoring or save results. Taiko, catch and mania retain simplified visuals.

Keep pulse_aria.dll next to YadaMusic.exe. The player loads the DLL when it first prepares a standard difficulty. A compatible GPU backend is required. Leaving Pulse releases the active scene and rendering resources. Missing render support leaves the library open with an error. After extracting a missing component, refresh the library or click the difficulty again.

## Local discovery

Keep OsuIndex.exe next to YadaMusic.exe. The indexer uses the x64 .NET runtime 8 or newer. It checks common installation directories, file associations, configured stable beatmap folders and lazer storage. An installation in an unregistered custom directory may be missed. It uses a temporary copy of client.realm, removes that copy after scanning, and resolves the existing files by hash. Music is grouped by local audio file and each distinct chart is retained. The index lives in memory. Original game files remain untouched.

The Windows Full build uses the .NET SDK and restores Realm 20.1.0 from NuGet. Tests cover grouping, cancellation, mode timing, the Island and viewer navigation. Run osu_library_test.exe --installed from the build's bin directory for an optional local scan. It prints aggregate counts only.

## Pixel comparison on Windows

Full builds require Rust with Cargo and the MSVC x64 toolchain. CMake builds the renderer with the exact dependencies in src/osu/aria/Cargo.lock. The standalone reference runs the original library separately from YadaMusic. The comparison requires Python and Pillow. From a developer shell at the project root, use the directory of your Full build in place of out/startup-Full if needed.

~~~powershell
cargo build --locked --release --manifest-path src/osu/aria/Cargo.toml --example reference --target-dir out/startup-Full/aria-target
py tests/aria_pixels.py out/startup-Full/bin/YadaMusic.exe out/startup-Full/aria-target/release/examples/reference.exe out/pulse/comparison
~~~

The script creates a synthetic local song, compares the captured PNG to the unpadded BGRA output at eight fixed times, and writes report.json. Any channel mismatch fails the test. Compare on the same GPU at the same render resolution. The test covers settled frames at 96 DPI, excluding the Island transition, audio latency and customised Aria settings.
