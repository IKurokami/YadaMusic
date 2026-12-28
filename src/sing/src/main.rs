// SPDX-License-Identifier: GPL-3.0-only
// MDX transforms and model metadata adapted from Aeri 8050c35d, see licenses/ytm-rs.md.
use anyhow::{Context, anyhow, bail};
use ort::session::Session;
use ort::value::Tensor;
use realfft::num_complex::Complex32;
use realfft::{ComplexToReal, RealFftPlanner, RealToComplex};
use std::{
    io::{Read, Write},
    path::Path,
    sync::Arc,
};
mod assets;
#[derive(PartialEq)]
enum Ep {
    DirectMl,
    Cpu,
}
/// MDX-Net models' rate and STFT hop.
pub const MODEL_RATE: u32 = 44_100;
pub const HOP: usize = 1024;

pub struct Model {
    pub id: &'static str,
    pub file: &'static str,
    pub url: &'static str,
    pub size: u64,
    pub sha256: &'static str,
    pub n_fft: usize,
    pub dim_f: usize,
    pub dim_t: usize,
    pub compensate: f32,
    /// The model gives the vocal; otherwise the instrumental (the vocal is what's left).
    pub primary_vocals: bool,
}

impl Model {
    /// A segment, in samples at `MODEL_RATE`.
    pub fn seg_len(&self) -> usize {
        HOP * (self.dim_t - 1)
    }
}

macro_rules! uvr {
    ($file:literal) => {
        concat!(
            "https://github.com/TRvlvr/model_repo/releases/download/all_public_uvr_models/",
            $file
        )
    };
}

/// The models Sing can use (UVR's model_data.json for their parameters), chosen in its card.
pub static MODELS: [Model; 2] = [
    // Takes out the lead vocal and keeps backing vocals and harmonies. A doubled or layered
    // lead can pass for backing and stay in.
    Model {
        id: "kara_2",
        file: "UVR_MDXNET_KARA_2.onnx",
        url: uvr!("UVR_MDXNET_KARA_2.onnx"),
        size: 52_786_726,
        sha256: "bf32e15105a09c0f7dddd2b67346146334d6f3ecb399ed7638eba2ab07cbf5f4",
        n_fft: 5120,
        dim_f: 2048,
        dim_t: 256,
        compensate: 1.065,
        primary_vocals: false,
    },
    // All vocals, backing ones too.
    Model {
        id: "kim_vocal_2",
        file: "Kim_Vocal_2.onnx",
        url: uvr!("Kim_Vocal_2.onnx"),
        size: 66_759_214,
        sha256: "ce74ef3b6a6024ce44211a07be9cf8bc6d87728cc852a68ab34eb8e58cde9c8b",
        n_fft: 7680,
        dim_f: 3072,
        dim_t: 256,
        compensate: 1.009,
        primary_vocals: true,
    },
];
/// One segment at the song's `rate` in, its vocal at the same rate out.
fn separate(
    sep: &mut Mdx,
    rate: u32,
    l: &[f32],
    r: &[f32],
) -> anyhow::Result<(Vec<f32>, Vec<f32>)> {
    let n = l.len();
    if n == 0 {
        return Ok((Vec::new(), Vec::new()));
    }
    let seg = sep.seg_len();
    let (mut ml, mut mr) = if rate == MODEL_RATE {
        (l.to_vec(), r.to_vec())
    } else {
        resample(l, r, rate, MODEL_RATE)?
    };
    ml.resize(seg, 0.0);
    mr.resize(seg, 0.0);
    let (mut vl, mut vr) = sep.run(&ml, &mr)?;
    if rate != MODEL_RATE {
        // Only what the segment had, back at its rate.
        let used = ((n as u64 * MODEL_RATE as u64).div_ceil(rate as u64) as usize + 64).min(seg);
        (vl, vr) = resample(&vl[..used], &vr[..used], MODEL_RATE, rate)?;
    }
    vl.resize(n, 0.0);
    vr.resize(n, 0.0);
    Ok((vl, vr))
}

/// Stereo from `from` to `to` Hz, delay-compensated (rubato's `process_all`).
pub fn resample(l: &[f32], r: &[f32], from: u32, to: u32) -> anyhow::Result<(Vec<f32>, Vec<f32>)> {
    use rubato::Resampler;
    let frames = l.len();
    let inter: Vec<f32> = l.iter().zip(r).flat_map(|(a, b)| [*a, *b]).collect();
    let mut fft =
        rubato::Fft::<f32>::new(from as usize, to as usize, 1024, 2, rubato::FixedSync::Both)?;
    let input = rubato::audioadapter_buffers::direct::InterleavedSlice::new(&inter, 2, frames)?;
    let mut out = fft.process_all(&input, frames, None)?.take_data();
    // Its length rounds up in floating point, one frame over where the ratio is exact.
    out.truncate((frames as u64 * to as u64).div_ceil(from as u64) as usize * 2);
    Ok((
        out.iter().step_by(2).copied().collect(),
        out.iter().skip(1).step_by(2).copied().collect(),
    ))
}

/// MDX-Net: the STFT is outside the graph. Input and output `[1, 4, dim_f, dim_t]` with
/// channels (L re, L im, R re, R im), periodic Hann, hop 1024, centered (reflect pad).
struct Mdx {
    s: Session,
    m: &'static Model,
    fwd: Arc<dyn RealToComplex<f32>>,
    inv: Arc<dyn ComplexToReal<f32>>,
    win: Vec<f32>,
    inp: String,
    out: String,
}

impl Mdx {
    fn load(
        runtime: &Path,
        model_file: &Path,
        m: &'static Model,
        ep: Ep,
        threads: usize,
    ) -> anyhow::Result<Self> {
        let lib = runtime.join("onnxruntime.dll");
        if ep == Ep::DirectMl {
            ort::util::preload_dylib(runtime.join("DirectML.dll"))
                .map_err(|e| anyhow!("{e}"))
                .context("load DirectML.dll")?;
        }
        let env = ort::init_from(&lib)
            .map_err(|e| anyhow!("load {}: {e}", lib.display()))?
            .with_name("YadaSing")
            .build()
            .map_err(|e| anyhow!("{e}"))?;
        let e = |e: ort::Error<ort::session::builder::SessionBuilder>| anyhow!("{e}");
        let mut b = Session::builder(&env)
            .map_err(|e| anyhow!("{e}"))?
            .with_optimization_level(ort::session::builder::GraphOptimizationLevel::Level3)
            .map_err(e)?
            .with_dimension_override("batch_size", 1)
            .map_err(e)?;
        b = match ep {
            #[cfg(windows)]
            Ep::DirectMl => b
                .with_memory_pattern(false)
                .map_err(e)?
                .with_parallel_execution(false)
                .map_err(e)?
                .with_execution_providers([ort::ep::DirectML::default().build().error_on_failure()])
                .map_err(e)?,
            _ => b
                .with_intra_threads(threads)
                .map_err(e)?
                .with_inter_threads(1)
                .map_err(e)?
                .with_intra_op_spinning(false)
                .map_err(e)?,
        };
        let s = b.commit_from_file(model_file).map_err(|e| anyhow!("{e}"))?;
        let inp = s
            .inputs()
            .first()
            .ok_or_else(|| anyhow!("model without inputs"))?
            .name()
            .to_string();
        let out = s
            .outputs()
            .first()
            .ok_or_else(|| anyhow!("model without outputs"))?
            .name()
            .to_string();
        let mut p = RealFftPlanner::<f32>::new();
        let n = m.n_fft;
        let win = (0..n)
            .map(|i| 0.5 - 0.5 * (2.0 * std::f32::consts::PI * i as f32 / n as f32).cos())
            .collect();
        Ok(Self {
            fwd: p.plan_fft_forward(n),
            inv: p.plan_fft_inverse(n),
            s,
            m,
            win,
            inp,
            out,
        })
    }

    fn seg_len(&self) -> usize {
        self.m.seg_len()
    }

    /// Spectrogram of one channel, cut to dim_f bins, bins 0..3 zeroed (as UVR does).
    fn stft(&self, x: &[f32]) -> Vec<Vec<Complex32>> {
        let (n_fft, hop) = (self.m.n_fft, HOP);
        let pad = n_fft / 2;
        let l = x.len() as i64;
        let p: Vec<f32> = (0..x.len() + 2 * pad)
            .map(|i| {
                let j = i as i64 - pad as i64;
                let j = if j < 0 {
                    -j
                } else if j >= l {
                    2 * (l - 1) - j
                } else {
                    j
                };
                x[j.clamp(0, l - 1) as usize]
            })
            .collect();
        let mut frame = self.fwd.make_input_vec();
        let mut spec = self.fwd.make_output_vec();
        (0..self.m.dim_t)
            .map(|t| {
                let o = t * hop;
                for (i, f) in frame.iter_mut().enumerate() {
                    *f = p[o + i] * self.win[i];
                }
                let _ = self.fwd.process(&mut frame, &mut spec);
                let mut s = spec[..self.m.dim_f].to_vec();
                for v in s.iter_mut().take(3) {
                    *v = Complex32::new(0.0, 0.0);
                }
                s
            })
            .collect()
    }

    fn istft(&self, frames: &[Vec<Complex32>], len: usize) -> Vec<f32> {
        let (n_fft, hop) = (self.m.n_fft, HOP);
        let pad = n_fft / 2;
        let mut y = vec![0f32; len + 2 * pad + n_fft];
        let mut wss = vec![0f32; y.len()];
        let mut spec = self.inv.make_input_vec();
        let mut out = self.inv.make_output_vec();
        let scale = 1.0 / n_fft as f32;
        for (t, f) in frames.iter().enumerate() {
            spec.iter_mut().for_each(|v| *v = Complex32::new(0.0, 0.0));
            spec[..self.m.dim_f].copy_from_slice(f);
            spec[0].im = 0.0;
            let _ = self.inv.process(&mut spec, &mut out);
            let o = t * hop;
            for i in 0..n_fft {
                y[o + i] += out[i] * scale * self.win[i];
                wss[o + i] += self.win[i] * self.win[i];
            }
        }
        (0..len)
            .map(|i| y[i + pad] / wss[i + pad].max(1e-8))
            .collect()
    }

    fn run(&mut self, l: &[f32], r: &[f32]) -> anyhow::Result<(Vec<f32>, Vec<f32>)> {
        let (df, dt) = (self.m.dim_f, self.m.dim_t);
        let specs = [self.stft(l), self.stft(r)];
        let mut data = vec![0f32; 4 * df * dt];
        for (c, spec) in specs.iter().enumerate() {
            for (t, frame) in spec.iter().enumerate() {
                for (f, v) in frame.iter().enumerate() {
                    data[((2 * c) * df + f) * dt + t] = v.re;
                    data[((2 * c + 1) * df + f) * dt + t] = v.im;
                }
            }
        }
        let tensor = Tensor::from_array(([1usize, 4, df, dt], data)).map_err(|e| anyhow!("{e}"))?;
        let outs = self
            .s
            .run(ort::inputs![self.inp.as_str() => tensor])
            .map_err(|e| anyhow!("{e}"))?;
        let y = outs[self.out.as_str()]
            .try_extract_tensor::<f32>()
            .map_err(|e| anyhow!("{e}"))?
            .1
            .to_vec();
        drop(outs);
        if y.len() != 4 * df * dt {
            bail!("model output of {} values, not {}", y.len(), 4 * df * dt);
        }
        let comp = self.m.compensate;
        let len = l.len();
        let mut res = specs.iter().enumerate().map(|(c, spec)| {
            let frames: Vec<Vec<Complex32>> = (0..dt)
                .map(|t| {
                    (0..df)
                        .map(|f| {
                            let p = Complex32::new(
                                y[((2 * c) * df + f) * dt + t],
                                y[((2 * c + 1) * df + f) * dt + t],
                            ) * comp;
                            // Karaoke models give the instrumental (with backing vocals): the
                            // lead vocal is the input spectrum minus it.
                            if self.m.primary_vocals {
                                p
                            } else {
                                spec[t][f] - p
                            }
                        })
                        .collect()
                })
                .collect();
            self.istft(&frames, len)
        });
        let vl = res.next().unwrap_or_default();
        let vr = res.next().unwrap_or_default();
        Ok((vl, vr))
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    /// Resampling there and back keeps a segment where it was: no lag the vocal would then
    /// carry against the song.
    #[test]
    fn resampling_keeps_the_timing() {
        let n = 48_000;
        let tone: Vec<f32> = (0..n)
            .map(|i| (i as f32 * 2.0 * std::f32::consts::PI * 440.0 / 48_000.0).sin() * 0.5)
            .collect();
        let (l, r) = resample(&tone, &tone, 48_000, MODEL_RATE).unwrap();
        assert_eq!(l.len(), 44_100);
        assert_eq!(l, r);
        let (back, _) = resample(&l, &r, MODEL_RATE, 48_000).unwrap();
        assert_eq!(back.len(), n);
        // Best lag within ±20 samples is 0.
        let err = |lag: i64| -> f32 {
            (1000..n - 1000)
                .map(|i| (back[i] - tone[(i as i64 + lag) as usize]).abs())
                .sum()
        };
        let best = (-20..=20)
            .min_by(|a, b| err(*a).total_cmp(&err(*b)))
            .unwrap();
        assert_eq!(best, 0);
        assert!(err(0) / ((n - 2000) as f32) < 1e-3, "{}", err(0));
    }
}

const FRAMES: usize = 284160;

fn run() -> anyhow::Result<()> {
    let mut args = std::env::args_os().skip(1);
    let root = std::path::PathBuf::from(args.next().context("data folder")?);
    let id = args.next().context("model")?;
    let model = MODELS.iter().find(|m| id == m.id).context("model")?;
    let ep = match args.next().as_deref().and_then(|s| s.to_str()) {
        Some("cpu") => Ep::Cpu,
        Some("gpu") => Ep::DirectMl,
        _ => bail!("device"),
    };
    let mut input = std::io::stdin().lock();
    let mut output = std::io::stdout().lock();
    let mut version = [0; 4];
    input.read_exact(&mut version)?;
    anyhow::ensure!(&version == b"YS01", "protocol");
    if let Err(e) = assets::install(&root, model) {
        output.write_all(b"D")?;
        output.flush()?;
        return Err(e);
    }
    let threads = (std::thread::available_parallelism().map_or(4, usize::from) / 2).clamp(2, 4);
    let mut engine = Mdx::load(&root, &root.join(model.file), model, ep, threads)?;
    output.write_all(b"R")?;
    output.flush()?;
    let mut buf = vec![0u8; FRAMES * 8];
    let mut l = vec![0f32; FRAMES];
    let mut r = l.clone();
    while input.read(&mut buf[..1])? != 0 {
        input.read_exact(&mut buf[1..])?;
        for (i, frame) in buf.chunks_exact(8).enumerate() {
            l[i] = f32::from_le_bytes(frame[..4].try_into()?);
            r[i] = f32::from_le_bytes(frame[4..].try_into()?);
        }
        let (vl, vr) = separate(&mut engine, 48000, &l, &r)?;
        for (i, frame) in buf.chunks_exact_mut(8).enumerate() {
            anyhow::ensure!(vl[i].is_finite() && vr[i].is_finite(), "non-finite vocal");
            frame[..4].copy_from_slice(&vl[i].to_le_bytes());
            frame[4..].copy_from_slice(&vr[i].to_le_bytes());
        }
        output.write_all(&buf)?;
        output.flush()?;
    }
    Ok(())
}
fn main() -> anyhow::Result<()> {
    run()
}
