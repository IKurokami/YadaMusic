// SPDX-License-Identifier: GPL-3.0-only
// ytm-rs contributors, 5330dfa917c6ae3d71fc9ef51d7746bf2734cc41 (stream.rs)
// Windows extraction and changes 2026-12-13. See docs/Backend.md and tools/extract_ytm.py.
use std::io::{self, Read, Seek, SeekFrom};
use std::sync::{Arc, Mutex};
type Bytes = Arc<[u8]>;
const BLOCK: u64 = 256 * 1024;
/// The first block is smaller: a decoder opens after a few hundred bytes, so playback
/// waits on this one alone, and it still holds seconds of audio while the next arrive.
const FIRST: u64 = 64 * 1024;
const AHEAD: usize = 3;
const BEHIND: usize = 1;
/// Block `idx`'s first byte in a file.
fn block_start(idx: usize) -> u64 {
    if idx == 0 {
        0
    } else {
        FIRST + (idx as u64 - 1) * BLOCK
    }
}

/// The block holding byte `pos` of a file.
fn block_of(pos: u64) -> usize {
    if pos < FIRST {
        0
    } else {
        1 + ((pos - FIRST) / BLOCK) as usize
    }
}

/// How many blocks a file of `total` bytes takes.
fn block_count(total: u64) -> usize {
    if total == 0 {
        0
    } else {
        block_of(total - 1) + 1
    }
}
struct Inner {
    // A lease can address 16 GiB. Store only the few ranges a decoder
    // actually holds, including in-flight claims shared between readers.
    count: usize,
    resident: Vec<(usize, Bytes)>,
    in_flight: Vec<usize>,
    /// Each open reader's id and the block it last read (windowed files keep only
    /// what's near these).
    wants: Vec<(u64, usize)>,
}
impl Inner {
    fn get(&self, idx: usize) -> Option<&Bytes> {
        self.resident.iter().find(|(i, _)| *i == idx).map(|(_, b)| b)
    }
    fn release(&mut self, idx: usize) {
        if let Some(at) = self.in_flight.iter().position(|&i| i == idx) {
            self.in_flight.swap_remove(at);
        }
    }
    fn prune(&mut self) {
        let mut j = 0;
        while j < self.resident.len() {
            if self.in_window(self.resident[j].0) {
                j += 1;
            } else {
                self.resident.swap_remove(j);
            }
        }
    }
    /// Whether block `i` belongs in memory now.
    fn in_window(&self, i: usize) -> bool {
        i == 0
            || i + 1 == self.count
            || self
                .wants
                .iter()
                .any(|&(_, w)| i + BEHIND >= w && i < w + AHEAD)
    }
}

pub struct Shared {
    total: u64,
    inner: Mutex<Inner>,
}
impl Shared {
    pub fn create(total: u64) -> Arc<Self> {
        let n = block_count(total);
        Arc::new(Self {
            total,
            inner: Mutex::new(Inner {
                count: n,
                in_flight: Vec::new(),
                wants: Vec::new(),
                resident: Vec::with_capacity(8),
            }),
        })
    }
    fn claim(&self, wanted: usize, ahead: usize) -> Option<usize> {
        let mut inner = self.inner.lock().unwrap();
        let n = inner.count;
        let start = wanted.min(n.saturating_sub(1));
        for i in start..n.min(start + ahead) {
            if inner.get(i).is_some() || inner.in_flight.contains(&i) {
                continue;
            }
            inner.in_flight.push(i);
            return Some(i);
        }
        None
    }

    fn put(&self, idx: usize, data: Bytes) {
        let mut inner = self.inner.lock().unwrap();
        inner.release(idx);
        inner.resident.push((idx, data));
        inner.prune();
    }
    pub fn bytes(&self) -> usize {
        let inner = self.inner.lock().unwrap();
        inner.resident.iter().map(|(_, b)| b.len()).sum()
    }
    fn range(&self, idx: usize) -> (u64, u64) {
        (block_start(idx), block_start(idx + 1).min(self.total) - 1)
    }
}
pub struct StreamReader {
    shared: Arc<Shared>,
    pos: u64,
    id: u64,
    /// The block this reader last read.
    block: usize,
    // A reopened decoder can read cached headers before seeking to its new position.
    cold: bool,
    pending: Option<usize>,
}
impl StreamReader {
    pub fn new(shared: Arc<Shared>) -> Self {
        static NEXT: std::sync::atomic::AtomicU64 = std::sync::atomic::AtomicU64::new(0);
        let id = NEXT.fetch_add(1, std::sync::atomic::Ordering::Relaxed);
        let cold;
        {
            let mut inner = shared.inner.lock().unwrap();
            cold = inner.get(0).is_none();
            inner.wants.push((id, 0));
        }
        Self {
            shared,
            pos: 0,
            id,
            block: 0,
            cold,
            pending: None,
        }
    }
    pub fn request(&mut self) -> Option<(u64, u64)> {
        if self.pending.is_some() {
            return None;
        }
        let idx = self.shared.claim(
            self.block,
            if self.block == 0 && !self.cold {
                1
            } else {
                AHEAD
            },
        )?;
        self.pending = Some(idx);
        Some(self.shared.range(idx))
    }
    pub fn release(&mut self) {
        if let Some(idx) = self.pending.take() {
            self.shared.inner.lock().unwrap().release(idx);
        }
    }
    pub fn publish(&mut self, data: &[u8]) -> Option<usize> {
        let idx = self.pending?;
        let (from, to) = self.shared.range(idx);
        if data.len() as u64 != to - from + 1 {
            return None;
        }
        self.pending = None;
        self.shared.put(idx, Arc::from(data));
        Some(self.shared.bytes())
    }
    pub fn read_at(&mut self, pos: u64, out: &mut [u8]) -> io::Result<usize> {
        if pos >= self.shared.total {
            return Ok(0);
        }
        self.seek(SeekFrom::Start(pos))?;
        self.read(out)
    }
}

impl Drop for StreamReader {
    fn drop(&mut self) {
        self.release();
        let mut inner = self.shared.inner.lock().unwrap();
        inner.wants.retain(|&(id, _)| id != self.id);
        // A seek or second deck can detach while the first keeps playing.
        // Preserve the last primed window for a decoder reopening this lease.
        if !inner.wants.is_empty() {
            inner.prune();
        }
    }
}
impl StreamReader {
    // The host parks its decoder on a cancellable condition variable on WouldBlock.
    pub fn block_at(&mut self, idx: usize) -> io::Result<Bytes> {
        let mut inner = self.shared.inner.lock().unwrap();
        if idx != self.block {
            self.block = idx;
            if let Some(w) = inner.wants.iter_mut().find(|(id, _)| *id == self.id) {
                w.1 = idx;
            }
        }
        inner.get(idx).cloned().ok_or(io::ErrorKind::WouldBlock.into())
    }
}

impl Read for StreamReader {
    fn read(&mut self, out: &mut [u8]) -> io::Result<usize> {
        if out.is_empty() || self.pos >= self.shared.total {
            return Ok(0);
        }
        let idx = block_of(self.pos);
        let block = self.block_at(idx)?;
        let off = (self.pos - block_start(idx)) as usize;
        let n = out.len().min(block.len() - off);
        out[..n].copy_from_slice(&block[off..off + n]);
        self.pos += n as u64;
        Ok(n)
    }
}

impl Seek for StreamReader {
    fn seek(&mut self, to: SeekFrom) -> io::Result<u64> {
        let total = self.shared.total as i64;
        let new = match to {
            SeekFrom::Start(p) => p as i64,
            SeekFrom::End(off) => total.saturating_add(off),
            SeekFrom::Current(off) => (self.pos as i64).saturating_add(off),
        };
        if new < 0 {
            return Err(io::Error::new(
                io::ErrorKind::InvalidInput,
                "seek before start",
            ));
        }
        self.pos = new as u64;
        Ok(self.pos)
    }
}

pub fn second_host(url: &str) -> Option<String> {
    let rest = url.split_once("://")?.1;
    let host = rest.split(['/', ':', '?']).next()?;
    if !host.ends_with(".googlevideo.com") {
        return None;
    }
    let param = |name: &str| {
        let (path, query) = url.split_once('?').unwrap_or((url, ""));
        query
            .split('&')
            .find_map(|p| p.strip_prefix(name)?.strip_prefix('='))
            .or_else(|| {
                let mut parts = path.split('/');
                parts.find(|p| *p == name)?;
                parts.next()
            })
    };
    let mn = param("mn")?.replace("%2C", ",").replace("%2c", ",");
    let cluster = mn.split(',').nth(1)?;
    let server = param("fvip")?;
    let fits = |s: &str, ok: fn(char) -> bool| !s.is_empty() && s.chars().all(ok);
    if !cluster.starts_with("sn-")
        || !fits(cluster, |c| c.is_ascii_alphanumeric() || c == '-')
        || !fits(server, |c| c.is_ascii_digit())
    {
        return None;
    }
    let next = format!("rr{server}---{cluster}.googlevideo.com");
    (next != host).then(|| url.replacen(&format!("//{host}"), &format!("//{next}"), 1))
}
