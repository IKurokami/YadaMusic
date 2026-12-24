// SPDX-License-Identifier: GPL-3.0-only
//! A separate Noise channel for each TCP peer. The invitation is a new,
//! random 32-byte key for this room only. Never send it to the peer.
use snow::{Builder, HandshakeState, TransportState};
use std::panic::{AssertUnwindSafe, catch_unwind};

enum Channel {
    Handshake(Box<HandshakeState>),
    Connected(TransportState),
    Closed,
}

impl Channel {
    // Nearby rooms advertise only a fresh responder public key. Guests
    // still need the host's explicit approval before joining the session.
    fn nearby(key: &[u8; 32], host: bool) -> Option<Self> {
        let params = "Noise_NK_25519_ChaChaPoly_BLAKE2s".parse().ok()?;
        let builder = Builder::new(params)
            // Wire identifiers must match the clients already in the room.
            .prologue(b"Pixel Music nearby v2")
            .ok()?;
        let state = if host {
            builder.local_private_key(key).ok()?.build_responder()
        } else {
            builder.remote_public_key(key).ok()?.build_initiator()
        };
        Some(Self::Handshake(Box::new(state.ok()?)))
    }

    fn new(key: &[u8; 32], host: bool) -> Option<Self> {
        let params = "Noise_NNpsk0_25519_ChaChaPoly_BLAKE2s".parse().ok()?;
        let builder = Builder::new(params)
            .prologue(b"Pixel Music room v1")
            .ok()?
            .psk(0, key)
            .ok()?;
        let state = if host {
            builder.build_responder()
        } else {
            builder.build_initiator()
        };
        Some(Self::Handshake(Box::new(state.ok()?)))
    }

    fn message(&mut self, write: bool, data: &[u8], out: &mut [u8]) -> Option<usize> {
        match self {
            Self::Handshake(state) => {
                let n = if write {
                    state.write_message(data, out)
                } else {
                    state.read_message(data, out)
                }
                .ok()?;
                if state.is_handshake_finished() {
                    let Self::Handshake(done) = std::mem::replace(self, Self::Closed) else {
                        return None;
                    };
                    *self = Self::Connected(done.into_transport_mode().ok()?);
                }
                Some(n)
            }
            Self::Connected(state) => if write {
                state.write_message(data, out)
            } else {
                state.read_message(data, out)
            }
            .ok(),
            Self::Closed => None,
        }
    }
}

#[unsafe(no_mangle)]
extern "C" fn pm_nearby_keys(private: *mut [u8; 32], public: *mut [u8; 32]) -> bool {
    catch_unwind(|| {
        let params = "Noise_NK_25519_ChaChaPoly_BLAKE2s".parse().ok()?;
        let pair = Builder::new(params).generate_keypair().ok()?;
        // SAFETY: the room owns two separate writable 32-byte buffers.
        unsafe {
            (*private).copy_from_slice(&pair.private);
            (*public).copy_from_slice(&pair.public);
        }
        Some(())
    })
    .ok()
    .flatten()
    .is_some()
}

#[unsafe(no_mangle)]
extern "C" fn pm_nearby_create(key: *const [u8; 32], host: bool) -> *mut Channel {
    // SAFETY: the caller owns the 32-byte key for this synchronous call.
    catch_unwind(|| Channel::nearby(unsafe { &*key }, host))
        .ok()
        .flatten()
        .map_or(std::ptr::null_mut(), |c| Box::into_raw(Box::new(c)))
}

#[unsafe(no_mangle)]
extern "C" fn pm_room_create(key: *const [u8; 32], host: bool) -> *mut Channel {
    // SAFETY: the caller owns the 32-byte key for this synchronous call.
    catch_unwind(|| Channel::new(unsafe { &*key }, host))
        .ok()
        .flatten()
        .map_or(std::ptr::null_mut(), |c| Box::into_raw(Box::new(c)))
}

#[unsafe(no_mangle)]
extern "C" fn pm_room_message(
    channel: *mut Channel,
    write: bool,
    data: *const u8,
    len: usize,
    out: *mut u8,
    cap: usize,
) -> i32 {
    catch_unwind(AssertUnwindSafe(|| {
        // SAFETY: one room worker owns this channel. Its input and output
        // buffers are separate and valid for the duration of this call.
        unsafe {
            (*channel).message(
                write,
                std::slice::from_raw_parts(data, len),
                std::slice::from_raw_parts_mut(out, cap),
            )
        }
    }))
    .ok()
    .flatten()
    .map_or(-1, |n| n as i32)
}

#[unsafe(no_mangle)]
extern "C" fn pm_room_free(channel: *mut Channel) {
    // SAFETY: the peer's unique owner releases a live allocation exactly once.
    unsafe { drop(Box::from_raw(channel)) }
}
