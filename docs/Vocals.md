# Local vocal separation in Full

**Karaoke** and **Auto Remix** start with AI disabled. Selecting a mode only edits the dialog. **Enable** starts preparation. **Cancel** leaves the active mode alone. **Turn off** cancels the worker. Switching to Manual clears the Auto Remix preference. Karaoke overrides Auto Remix for the duration of the room.

## Windows build

Build the Full Windows x64 target with CMake and Cargo. The `sing_worker` dependency builds `src/sing/Cargo.lock` in release mode and installs `YadaSing.exe` next to the player. The model files and runtime DLLs are excluded from the app package. Lite has no worker target.

The worker downloads only the chosen model from the [UVR model repository](https://github.com/TRvlvr/model_repo/releases/tag/all_public_uvr_models) and the required DLLs from [ONNX Runtime DirectML 1.24.4](https://www.nuget.org/packages/Microsoft.ML.OnnxRuntime.DirectML/1.24.4) and [DirectML 1.15.4](https://www.nuget.org/packages/Microsoft.AI.DirectML/1.15.4). These third-party assets have their own terms. Each file's size and SHA-256 are checked before use. The shared runtime and model files are kept under the active YadaMusic profile's `sing` directory.

| Selection | Model | Approximate first download including runtime |
| --- | --- | --- |
| All vocals | Kim_Vocal_2.onnx | 82.2 MB |
| Lead only | UVR_MDXNET_KARA_2.onnx | 68.2 MB |

## Processing

The controller starts the worker in a kill-on-close Windows job with private stdin and stdout pipes. A GPU failure triggers one CPU fallback. After 60 seconds of inactivity the worker exits and is recreated on demand. The host sends a four-byte YS01 greeting and expects R for ready or D for a download error. Each request and reply contains 284160 stereo frames at 48 kHz, interleaved little-endian float32. Requests contain original audio and replies contain estimated vocals. No song file, playback URL, account information or microphone input is sent to a model server.

The decoder replays its own read-ahead PCM, keyed by absolute source frame before SoundTouch, with 25% overlap between inference windows. A new reader discards obsolete results on seeks. Inference runs separately from the output callback. A 20 ms ramp limits discontinuities when a window becomes available or runs out. Results are estimates, especially for layered leads. Under load, at startup or after seeking the original voice may be heard until the worker catches up.

The karaoke host applies this to the music before broadcast. The room state carries the existing reduction flag and optional leadOnly flag. The Auto Remix path processes B’s sampled rhythm and gradually restores B’s lead as the overlap ends. The separate Studio Vocal cut control remains available.

## Tests

Run CTest targets `vocal_defaults`, `listening_room`, `karaoke_room`, `dsp`, `geometry` and `glass`. Run `cargo test --locked --release --manifest-path src/sing/Cargo.toml` for resampling. For inference, build `vocals_test` and run `vocals_test.exe <prepared-sing-directory>` next to the worker with both models installed. This test uses synthetic PCM, compares replay after seeking and exercises both Auto Remix modes. It does not open audio devices.
