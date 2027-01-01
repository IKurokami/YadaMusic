# SPDX-License-Identifier: GPL-3.0-only
"""Run with the Full Studio interpreter and Rubber Band 4 on PATH."""

import shutil
import sys
import tempfile
import unittest
from pathlib import Path

import numpy as np
import soundfile as sf

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from phrase_warp import RATE, render_phrase, warp
from performance import command_audio, decoded_peak, encode_take_audio


class PhraseWarpTests(unittest.TestCase):
    def test_encoded_peak_and_clocks(self):
        import subprocess

        from performance import ffmpeg

        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            x = np.zeros((RATE * 2, 2), np.float32)
            rng = np.random.default_rng(12)
            x[RATE // 2:RATE] = rng.uniform(-0.91, 0.91, (RATE // 2, 2))
            src = root / "take.f32"
            x.tofile(src)
            args, chain = command_audio(src, 0, len(x), False)
            track = encode_take_audio(root, args, chain)
            self.assertLessEqual(decoded_peak(track), .89125)
            pcm = subprocess.check_output(
                [*ffmpeg(), "-i", track, "-map", "0:a:0", "-f", "f32le", "pipe:1"]
            )
            y = np.frombuffer(pcm, "<f4").reshape(-1, 2)
            # Older decoders expose part of the final padded AAC frame.
            self.assertLess(abs(len(y) - len(x)), 1024)
            self.assertGreater(np.std(y[RATE // 2:RATE]), 0.1)
            self.assertLess(np.std(y[:RATE // 2 - 2048]), 0.001)

    def test_stem_selection_edges_and_no_overwrite(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            x = np.zeros((RATE, 4, 2), np.float32)
            x[:, 0] = [0.4, -0.2]
            x[:, 1] = 0.9
            x.tofile(root / "parts.f32")
            job = dict(source="parts.f32", output="clip.wav", stem="vocals",
                       range=[1000, 25000], length=24000, fade_ms=[5, 5])
            render_phrase(job, root)
            y, rate = sf.read(root / "clip.wav")
            self.assertEqual((len(y), rate), (24000, RATE))
            np.testing.assert_allclose(y[240:-240], x[1240:24760, 0])
            np.testing.assert_allclose(y[[0, -1]], 0, atol=1e-7)
            with self.assertRaises(FileExistsError):
                render_phrase(job, root)

    def test_invalid_markers_and_fades(self):
        x = np.zeros((RATE, 2))
        for points in [[(0, 0)], [(RATE, RATE)], [(70, 60), (50, 70)],
                       [(50, 70), (100, 60)], [(100, 800)]]:
            with self.assertRaises(ValueError):
                warp(x, RATE, anchors=points)
        with self.assertRaises(ValueError):
            warp(x, RATE, fade_ms=(600, 500))

    def test_linked_speed(self):
        x = np.sin(2 * np.pi * 220 * np.arange(RATE) / RATE)
        y = warp(np.stack((x, x), axis=1), RATE // 2, semitones=12, formants=False)
        self.assertEqual(len(y), RATE // 2)
        self.assertEqual(np.abs(np.fft.rfft(y[:, 0])).argmax() * 2, 440)

    @unittest.skipUnless(shutil.which("rubberband-r3") or shutil.which("rubberband"),
                         "Rubber Band CLI missing")
    def test_continuous_stretch_pitch_and_downbeat(self):
        x = np.zeros((RATE * 3, 2), np.float32)
        x[:, :] = (0.08 * np.sin(2 * np.pi * 220 * np.arange(len(x)) / RATE))[:, None]
        x[RATE:RATE + 480] += np.random.default_rng(3).normal(0, 0.22, (480, 1))
        y = warp(x, 160000, anchors=[(RATE, 64800), (RATE * 2, 103200)],
                 semitones=1, formants=True)
        self.assertEqual(len(y), 160000)
        self.assertTrue(np.all(np.isfinite(y)))
        np.testing.assert_allclose(y[:, 0], y[:, 1], atol=1e-6)
        peak = np.abs(y[:, 0]).argmax()
        self.assertLess(abs(peak - 64800), 1800)
        wave = y[6500:54500, 0]
        self.assertLess(abs(np.abs(np.fft.rfft(wave)).argmax() - 233.08), 2)
        self.assertGreater(np.std(wave.reshape(-1, 480), axis=1).min(), .01)


if __name__ == "__main__":
    unittest.main()

