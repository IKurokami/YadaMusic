# ytm-rs source and licensing notice

This Windows distribution contains modified code from [ytm-rs 0.4.2](https://github.com/grapedjuice/ytm-rs/tree/5330dfa917c6ae3d71fc9ef51d7746bf2734cc41), copyright the ytm-rs contributors, under **GPL-3.0-only**. The combined application is distributed under GNU GPL version 3. See `LICENSE` for the complete terms including warranty and source obligations. The original Pixel Music notices remain in `PixelMusic-upstream.md`.

On 13 December 2026 the Windows port extracted parts of `src/innertube.rs`, `src/ytmapi.rs` and `src/ytm.rs` into `backend/src`. Changes cover the synchronous native HTTP adapter, operation payloads, supported formats, playback restrictions, expiry, cancellation and the Rust/C++ interface. `tools/extract_ytm.py` reproduces the modified source. `docs/Backend.md` documents the call paths, exact source ranges, other adaptations and exclusions. Rust crate notices appear in `licenses/rust-dependencies.txt`.

Preserve the copyright and license notices. When distributing the binaries, accompany them with corresponding source including scripts and build information in accordance with GNU GPL v3 section 6. No build step needs a private credential. Do not distribute a user's profile or OAuth client configuration.
