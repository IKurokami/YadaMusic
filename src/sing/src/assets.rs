// SPDX-License-Identifier: GPL-3.0-only
// NuGet range reader and asset metadata adapted from Aeri 8050c35d, see licenses/ytm-rs.md.
use super::Model;
use sha2::{Digest, Sha256};
use std::{fs, io::Read, path::Path, time::Duration};

struct Asset {
    file: &'static str,
    url: &'static str,
    entry: Option<&'static str>,
    size: u64,
    download: u64,
    sha256: &'static str,
}
const RUNTIME: [Asset; 2] = [
    Asset {
        file: "onnxruntime.dll",
        url: "https://api.nuget.org/v3-flatcontainer/microsoft.ml.onnxruntime.directml/1.24.4/microsoft.ml.onnxruntime.directml.1.24.4.nupkg",
        entry: Some("runtimes/win-x64/native/onnxruntime.dll"),
        size: 17_328_152,
        download: 6_039_111,
        sha256: "e7eedec6a6f26dc39dc948276a75ef6d2bee3fff944d874ceed0bbd3b97bff40",
    },
    Asset {
        file: "DirectML.dll",
        url: "https://api.nuget.org/v3-flatcontainer/microsoft.ai.directml/1.15.4/microsoft.ai.directml.1.15.4.nupkg",
        entry: Some("bin/x64-win/DirectML.dll"),
        size: 18_527_776,
        download: 9_332_741,
        sha256: "9c9e6d822561c6c41b90e6994b3e8857cf1d66dbfb1e0c4c799c7c89b4e92da1",
    },
];

fn get(url: &str, range: Option<String>, size: u64) -> anyhow::Result<Vec<u8>> {
    let mut request = ureq::get(url)
        .config()
        .timeout_global(Some(Duration::from_secs(120)))
        .build();
    if let Some(ref span) = range {
        request = request.header("Range", format!("bytes={span}"));
    }
    let response = request.call()?;
    anyhow::ensure!(
        response.status() == if range.is_some() { 206 } else { 200 },
        "HTTP {}",
        response.status()
    );
    let mut result = Vec::with_capacity(size as usize);
    response
        .into_body()
        .into_reader()
        .take(size + 1)
        .read_to_end(&mut result)?;
    anyhow::ensure!(result.len() == size as usize, "incomplete download");
    Ok(result)
}
fn fetch(a: &Asset) -> anyhow::Result<Vec<u8>> {
    let Some(name) = a.entry else {
        return get(a.url, None, a.size);
    };
    let read = |at: u64, len: u64| get(a.url, Some(format!("{at}-{}", at + len - 1)), len);
    let tail = get(a.url, Some("-65536".into()), 65536)?;
    let (offset, size) = find_eocd(&tail)?;
    anyhow::ensure!(size <= 4 << 20, "package directory too large");
    let e = find_entry(&read(offset, size)?, name)?;
    anyhow::ensure!(
        e.comp == a.download && e.size == a.size,
        "unexpected package"
    );
    let start = e.local + data_offset(&read(e.local, 30)?)?;
    inflate(e.method, &read(start, e.comp)?, e.size)
}
fn verified(data: &[u8], a: &Asset) -> bool {
    data.len() == a.size as usize && format!("{:x}", Sha256::digest(data)) == a.sha256
}
pub fn install(root: &Path, model: &Model) -> anyhow::Result<()> {
    fs::create_dir_all(root)?;
    let selected = Asset {
        file: model.file,
        url: model.url,
        entry: None,
        size: model.size,
        download: model.size,
        sha256: model.sha256,
    };
    for a in RUNTIME.iter().chain([&selected]) {
        let path = root.join(a.file);
        if fs::metadata(&path).is_ok_and(|s| s.len() == a.size) && verified(&fs::read(&path)?, a) {
            continue;
        }
        let data = fetch(a)?;
        anyhow::ensure!(verified(&data, a), "invalid {}", a.file);
        let part = path.with_extension(format!("{}.part", std::process::id()));
        {
            use std::io::Write;
            let mut temp = fs::File::create_new(&part)?;
            temp.write_all(&data)?;
            temp.sync_all()?;
        }
        if let Err(err) = fs::rename(&part, &path) {
            let _ = fs::remove_file(&part);
            if !verified(&fs::read(&path)?, a) {
                return Err(err.into());
            }
        }
    }
    Ok(())
}
fn u16_at(b: &[u8], i: usize) -> anyhow::Result<u16> {
    Ok(u16::from_le_bytes(
        b.get(i..i + 2)
            .ok_or_else(|| anyhow::anyhow!("a cut-off zip"))?
            .try_into()?,
    ))
}

fn u32_at(b: &[u8], i: usize) -> anyhow::Result<u32> {
    Ok(u32::from_le_bytes(
        b.get(i..i + 4)
            .ok_or_else(|| anyhow::anyhow!("a cut-off zip"))?
            .try_into()?,
    ))
}

/// The central directory's offset and size, from the zip's end.
fn find_eocd(tail: &[u8]) -> anyhow::Result<(u64, u64)> {
    let i = tail
        .windows(4)
        .rposition(|w| w == b"PK\x05\x06")
        .ok_or_else(|| anyhow::anyhow!("not a zip"))?;
    let (size, off) = (u32_at(tail, i + 12)?, u32_at(tail, i + 16)?);
    anyhow::ensure!(
        size != u32::MAX && off != u32::MAX && size > 0,
        "a zip64 file"
    );
    Ok((off as u64, size as u64))
}

#[derive(Debug, PartialEq)]
struct Entry {
    method: u16,
    comp: u64,
    size: u64,
    /// Its local header's offset.
    local: u64,
}

fn find_entry(cd: &[u8], name: &str) -> anyhow::Result<Entry> {
    let mut p = 0;
    while cd.get(p..p + 4) == Some(b"PK\x01\x02") {
        let (nl, el, cl) = (
            u16_at(cd, p + 28)? as usize,
            u16_at(cd, p + 30)? as usize,
            u16_at(cd, p + 32)? as usize,
        );
        if cd.get(p + 46..p + 46 + nl) == Some(name.as_bytes()) {
            let e = Entry {
                method: u16_at(cd, p + 10)?,
                comp: u32_at(cd, p + 20)? as u64,
                size: u32_at(cd, p + 24)? as u64,
                local: u32_at(cd, p + 42)? as u64,
            };
            anyhow::ensure!(
                e.comp != u32::MAX as u64
                    && e.size != u32::MAX as u64
                    && e.local != u32::MAX as u64,
                "a zip64 entry"
            );
            return Ok(e);
        }
        p += 46 + nl + el + cl;
    }
    anyhow::bail!("{name} isn't in the package")
}

/// Where an entry's data starts, from its local header.
fn data_offset(local: &[u8]) -> anyhow::Result<u64> {
    anyhow::ensure!(local.get(..4) == Some(b"PK\x03\x04"), "not a zip entry");
    Ok(30 + u16_at(local, 26)? as u64 + u16_at(local, 28)? as u64)
}

fn inflate(method: u16, data: &[u8], size: u64) -> anyhow::Result<Vec<u8>> {
    match method {
        0 => Ok(data.to_vec()),
        8 => {
            let mut out = Vec::with_capacity(size as usize);
            flate2::read::DeflateDecoder::new(data)
                .take(size + 1)
                .read_to_end(&mut out)?;
            Ok(out)
        }
        m => anyhow::bail!("compression method {m}"),
    }
}
