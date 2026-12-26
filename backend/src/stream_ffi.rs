// SPDX-License-Identifier: GPL-3.0-only
//! One shared Rust buffer per live media lease, one cursor per decoder.
//! WinHTTP and the cancellable wait live in the host. Every call on a lease
//! is serialized by the same host mutex. No host pointers survive a call.
use crate::stream::{Shared, StreamReader};
use std::{io::ErrorKind, panic::AssertUnwindSafe, ptr, sync::Arc};

const LIMIT: u64 = 16 * 1024 * 1024 * 1024;
#[unsafe(no_mangle)]
extern "C" fn pm_blocks_new(len: u64) -> *mut Arc<Shared> {
    if !(1..=LIMIT).contains(&len) {
        return ptr::null_mut();
    }
    Box::into_raw(Box::new(Shared::create(len)))
}

#[unsafe(no_mangle)]
unsafe extern "C" fn pm_blocks_drop(value: *mut Arc<Shared>) {
    // SAFETY: the owning host object disposes the handle once after all its readers.
    if !value.is_null() {
        drop(unsafe { Box::from_raw(value) });
    }
}

#[unsafe(no_mangle)]
extern "C" fn pm_reader_new(blocks: &Arc<Shared>) -> *mut StreamReader {
    std::panic::catch_unwind(|| Box::into_raw(Box::new(StreamReader::new(blocks.clone()))))
        .unwrap_or(ptr::null_mut())
}
#[unsafe(no_mangle)]
unsafe extern "C" fn pm_reader_drop(value: *mut StreamReader) {
    // SAFETY: the worker has joined and no reads are active when the host closes a cursor.
    if !value.is_null() {
        drop(unsafe { Box::from_raw(value) });
    }
}

#[unsafe(no_mangle)]
extern "C" fn pm_reader_claim(value: &mut StreamReader, first: &mut u64, last: &mut u64) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        if let Some((a, b)) = value.request() {
            *first = a;
            *last = b;
            1
        } else {
            0
        }
    }))
    .unwrap_or(-1)
}

#[unsafe(no_mangle)]
extern "C" fn pm_reader_release(value: &mut StreamReader) {
    value.release();
}

#[unsafe(no_mangle)]
unsafe extern "C" fn pm_reader_put(value: &mut StreamReader, data: *const u8, len: usize) -> usize {
    if data.is_null() || len > 256 * 1024 {
        return 0;
    }
    // SAFETY: host supplies a readable response block for this call only.
    let bytes = unsafe { std::slice::from_raw_parts(data, len) };
    std::panic::catch_unwind(AssertUnwindSafe(|| value.publish(bytes)))
        .unwrap_or(None)
        .unwrap_or(0)
}

#[unsafe(no_mangle)]
unsafe extern "C" fn pm_reader_read(
    value: &mut StreamReader,
    pos: u64,
    dest: *mut u8,
    len: usize,
) -> isize {
    if dest.is_null() || len > isize::MAX as usize {
        return -1;
    }
    // SAFETY: sole caller holds a writable span of len bytes, separate from the cache.
    let out = unsafe { std::slice::from_raw_parts_mut(dest, len) };
    std::panic::catch_unwind(AssertUnwindSafe(|| match value.read_at(pos, out) {
        Ok(n) => n as isize,
        Err(e) if e.kind() == ErrorKind::WouldBlock => 0,
        Err(_) => -1,
    }))
    .unwrap_or(-1)
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn two_readers_share_header_and_do_not_duplicate_claims() {
        let blocks = Shared::create(4_095_000);
        let mut a = StreamReader::new(blocks.clone());
        let mut b = StreamReader::new(blocks.clone());
        assert_eq!(a.request(), Some((0, 65535)));
        assert_eq!(b.request(), Some((65536, 327679)));
        assert!(a.publish(&[0; 2]).is_none());
        a.publish(&vec![7; 65536]).unwrap();
        b.release();
        let mut data = [0; 1024];
        assert_eq!(b.read_at(0, &mut data).unwrap(), 1024);
        assert_eq!(data, [7; 1024]);
        drop(a);
        drop(b);
        let mut reopened = StreamReader::new(blocks.clone());
        assert_eq!(reopened.request(), None);
        for i in [1_000_000, 3_456_789, 4_094_999, 800_001] {
            assert_eq!(
                reopened.read_at(i, &mut data).unwrap_err().kind(),
                ErrorKind::WouldBlock
            );
            let (a, b) = reopened.request().unwrap();
            assert!(a <= i && b >= i);
            reopened.publish(&vec![5; (b - a + 1) as usize]).unwrap();
            assert!(reopened.read_at(i, &mut data).unwrap() > 0);
            assert!(blocks.bytes() <= 65536 + 2 * 262144);
        }
        assert_eq!(reopened.read_at(0, &mut data).unwrap(), 1024);
        assert_eq!(data, [7; 1024]);
    }
    #[test]
    fn sparse_windows_release_detached_readers_and_reuse_claims() {
        let blocks = Shared::create(LIMIT);
        let mut a = StreamReader::new(blocks.clone());
        let mut b = StreamReader::new(blocks.clone());
        a.request().unwrap();
        a.publish(&vec![9; 65536]).unwrap();
        let mut data = [0; 1];
        let offset = LIMIT / 2;
        assert!(b.read_at(offset, &mut data).is_err());
        let range = b.request().unwrap();
        b.publish(&vec![5; (range.1 - range.0 + 1) as usize]).unwrap();
        let pending = b.request();
        assert_eq!(blocks.bytes(), 65536 + 262144);
        drop(b);
        assert_eq!(blocks.bytes(), 65536);
        assert_eq!(a.read_at(0, &mut data).unwrap(), 1);
        assert_eq!(data, [9]);
        assert!(a.read_at(offset, &mut data).is_err());
        assert_eq!(a.request(), Some(range));
        a.publish(&vec![2; 262144]).unwrap();
        assert_eq!(a.request(), pending);
        a.release();
        assert!(a.read_at(LIMIT - 1, &mut data).is_err());
        assert_eq!(a.request().unwrap().1, LIMIT - 1);
    }
    #[test]
    fn invalid_lengths_are_rejected() {
        assert!(pm_blocks_new(0).is_null());
        assert!(pm_blocks_new(LIMIT + 1).is_null());
    }
}
