// SPDX-License-Identifier: GPL-3.0-only
//! In-process ytm-rs adapter. Calls are synchronous on the caller's cancellable workers.
//! All borrowed buffers are scoped to a single call.
mod innertube;
mod jsc;
mod policy;
mod room;
mod stream;
mod stream_ffi;
mod webmusic;
mod ytm;
mod ytmapi;

use anyhow::{Result, ensure};
use innertube::Want;
use serde_json::Value;
use std::{ffi::c_void, fmt::Write, panic::AssertUnwindSafe, path::Path};

#[repr(C)]
#[derive(Clone, Copy)]
struct Bytes {
    ptr: *const u8,
    len: usize,
}
impl Bytes {
    fn from(s: &str) -> Self {
        Self {
            ptr: s.as_ptr(),
            len: s.len(),
        }
    }
    fn slice(&self) -> &[u8] {
        if self.len == 0 {
            return &[];
        }
        // SAFETY: the host holds the input or response buffer until this invocation returns.
        unsafe { std::slice::from_raw_parts(self.ptr, self.len) }
    }
    fn text(&self) -> Result<&str> {
        Ok(std::str::from_utf8(self.slice())?)
    }
}

#[repr(C)]
struct Http {
    state: *mut c_void,
    exchange: extern "C" fn(*mut c_void, Bytes, Bytes, Bytes) -> Bytes,
    receive: extern "C" fn(*mut c_void, Bytes, u64, u64, u64, u64, u64, f32),
    counters: extern "C" fn(*mut c_void, u64, u64, u64, u64),
}
struct Request<'a> {
    http: &'a Http,
    url: String,
    headers: String,
    body: String,
}
impl Http {
    fn get(&self, url: impl Into<String>) -> Request<'_> {
        Request {
            http: self,
            url: url.into(),
            headers: String::new(),
            body: String::new(),
        }
    }
    fn post(&self, url: impl Into<String>) -> Request<'_> {
        Request {
            http: self,
            url: url.into(),
            headers:
                "Content-Type: application/json; charset=UTF-8\r\nAccept: application/json\r\n"
                    .into(),
            body: String::new(),
        }
    }
    fn measure(&self, doc: &Value) {
        let (mut count, mut direct, mut cipher) = (0, 0, 0);
        if let Some(formats) = doc["streamingData"]["adaptiveFormats"].as_array() {
            for f in formats.iter().take(256).filter(|f| {
                f["mimeType"]
                    .as_str()
                    .is_some_and(|m| m.starts_with("audio/"))
            }) {
                count += 1;
                if f.get("signatureCipher").is_some() || f.get("cipher").is_some() {
                    cipher += 1;
                } else if f["url"].as_str().is_some_and(policy::origin) {
                    direct += 1;
                }
            }
        }
        (self.counters)(
            self.state,
            count,
            direct,
            cipher,
            policy::timeline(doc) as u64,
        );
    }
}
impl<'a> Request<'a> {
    fn header(mut self, name: &str, value: &str) -> Self {
        if !value.is_empty() && !value.contains(['\r', '\n', '\0']) {
            let _ = write!(self.headers, "{name}: {value}\r\n");
        }
        self
    }
    fn json(mut self, payload: &Value) -> Self {
        self.body = payload.to_string();
        self
    }
    fn send(self) -> Result<&'a [u8]> {
        let reply = (self.http.exchange)(
            self.http.state,
            Bytes::from(&self.url),
            Bytes::from(&self.headers),
            Bytes::from(&self.body),
        );
        ensure!(
            !reply.ptr.is_null() && reply.len <= 8 * 1024 * 1024,
            "YouTube Music request failed"
        );
        // SAFETY: host owns this response for the duration of the synchronous call.
        Ok(unsafe { std::slice::from_raw_parts(reply.ptr, reply.len) })
    }
}

fn emit_stream(http: &Http, s: &innertube::Stream, base_code: i32) -> i32 {
    let ttl = s.ttl.min(policy::expiry(&s.url).unwrap_or(s.ttl));
    let payload = format!("{}\n{}", s.url, s.user_agent);
    (http.receive)(
        http.state,
        Bytes::from(&payload),
        s.size,
        s.duration_ms,
        ttl,
        s.bitrate,
        s.itag,
        s.loudness_db.unwrap_or(f32::NAN),
    );
    if base_code != 0 {
        base_code
    } else if s.opus {
        2
    } else {
        1
    }
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_player(http: &Http, video: Bytes, visitor: Bytes, quality: u32) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let result = (|| {
            let id = video.text()?;
            let visitor = visitor.text()?;
            ensure!(
                id.len() == 11
                    && id
                        .bytes()
                        .all(|c| c.is_ascii_alphanumeric() || b"-_".contains(&c)),
                "Invalid song"
            );
            ensure!(
                !visitor.is_empty(),
                "YouTube Music visitor information unavailable"
            );
            let want = match quality {
                1 => Want::Economy,
                2 => Want::High,
                3 => Want::Aac,
                _ => Want::Play,
            };
            innertube::audio_stream(http, id, visitor, want)
        })();
        match result {
            Ok(s) => {
                let ttl = s.ttl.min(policy::expiry(&s.url).unwrap_or(s.ttl));
                (http.receive)(
                    http.state,
                    Bytes::from(&s.url),
                    s.size,
                    s.duration_ms,
                    ttl,
                    s.bitrate,
                    s.itag,
                    s.loudness_db.unwrap_or(f32::NAN),
                );
                if s.opus { 2 } else { 1 }
            }
            Err(e) => {
                let text = e.to_string();
                (http.receive)(http.state, Bytes::from(&text), 0, 0, 0, 0, 0, f32::NAN);
                if e.is::<innertube::Refused>() { -2 } else { -1 }
            }
        }
    }))
    .unwrap_or(-1)
}

/// Full ytm-rs resolver: supports WebMusic (signed-in Premium + QuickJS solver),
/// visionOS progressive, visionOS HLS (itag 234), and iOS Producer fallback.
/// `flags`: bit 0 = prefer_hls, bit 1 = force_webmusic, bit 2 = force_ios_producer, bit 3 = is_premium.
/// Return codes: 1=VisionOs AAC, 2=VisionOs Opus, 3=VisionOs HLS, 4=WebMusic AAC, 5=WebMusic Opus, 6=IosProducer AAC,
/// -2=Refused, -3=NeedsAccount, -1=Error.
#[unsafe(no_mangle)]
extern "C" fn pm_ytm_resolve(
    http: &Http,
    profile_dir: Bytes,
    video: Bytes,
    visitor: Bytes,
    cookie: Bytes,
    session_index: u32,
    page_id: Bytes,
    quality: u32,
    flags: u32,
) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let prefer_hls = (flags & 1) != 0;
        let force_webmusic = (flags & 2) != 0;
        let force_ios = (flags & 4) != 0;
        let is_premium = (flags & 8) != 0;

        let run = || -> Result<i32> {
            let dir = Path::new(profile_dir.text()?);
            let id = video.text()?;
            let visitor = visitor.text()?;
            let cookie = cookie.text()?;
            let page_id = page_id.text()?;
            ensure!(
                id.len() == 11
                    && id
                        .bytes()
                        .all(|c| c.is_ascii_alphanumeric() || b"-_".contains(&c)),
                "Invalid song"
            );
            let want = match quality {
                1 => Want::Economy,
                2 => Want::High,
                3 => Want::Aac,
                _ => Want::Play,
            };

            if force_ios {
                let s = innertube::ios_producer_audio_stream(http, id, visitor)?;
                return Ok(emit_stream(http, &s, 6));
            }

            if (force_webmusic || (is_premium && !cookie.is_empty() && !prefer_hls))
                && !cookie.is_empty()
            {
                match webmusic::audio_stream(
                    http,
                    dir,
                    cookie,
                    session_index,
                    page_id,
                    visitor,
                    id,
                    want,
                ) {
                    Ok(s) => return Ok(emit_stream(http, &s, if s.opus { 5 } else { 4 })),
                    Err(e) if force_webmusic => return Err(e),
                    Err(e) => log::warn!("webmusic fallback for {id}: {e:#}"),
                }
            }

            if prefer_hls {
                match innertube::hls_audio(http, id, visitor) {
                    Ok(h) => {
                        let mut payload = String::from(innertube::UA);
                        for (start, seg_url) in &h.segments {
                            let _ = write!(payload, "\n{start:.6}\t{seg_url}");
                        }
                        (http.receive)(
                            http.state,
                            Bytes::from(&payload),
                            h.segments.len() as u64,
                            h.duration_ms,
                            h.ttl,
                            128000,
                            234,
                            h.loudness_db.unwrap_or(f32::NAN),
                        );
                        return Ok(3);
                    }
                    Err(e) => {
                        log::warn!("visionOS HLS failed for {id}: {e:#}");
                        if let Ok(s) = innertube::ios_producer_audio_stream(http, id, visitor) {
                            return Ok(emit_stream(http, &s, 6));
                        }
                        if !cookie.is_empty()
                            && is_premium
                            && let Ok(s) = webmusic::audio_stream(
                                http,
                                dir,
                                cookie,
                                session_index,
                                page_id,
                                visitor,
                                id,
                                want,
                            )
                        {
                            return Ok(emit_stream(http, &s, if s.opus { 5 } else { 4 }));
                        }
                        return Err(e);
                    }
                }
            }

            match innertube::audio_stream(http, id, visitor, want) {
                Ok(s) => Ok(emit_stream(http, &s, 0)),
                Err(e) => {
                    let needs_account = e.downcast_ref::<innertube::Refused>().is_some_and(|r| {
                        r.status == "LOGIN_REQUIRED" || r.status == "AGE_CHECK_REQUIRED"
                    });
                    if needs_account && !cookie.is_empty() {
                        if let Ok(s) = webmusic::audio_stream(
                            http,
                            dir,
                            cookie,
                            session_index,
                            page_id,
                            visitor,
                            id,
                            want,
                        ) {
                            return Ok(emit_stream(http, &s, if s.opus { 5 } else { 4 }));
                        }
                    }
                    if let Ok(h) = innertube::hls_audio(http, id, visitor) {
                        let mut payload = String::from(innertube::UA);
                        for (start, seg_url) in &h.segments {
                            let _ = write!(payload, "\n{start:.6}\t{seg_url}");
                        }
                        (http.receive)(
                            http.state,
                            Bytes::from(&payload),
                            h.segments.len() as u64,
                            h.duration_ms,
                            h.ttl,
                            128000,
                            234,
                            h.loudness_db.unwrap_or(f32::NAN),
                        );
                        return Ok(3);
                    }
                    if let Ok(s) = innertube::ios_producer_audio_stream(http, id, visitor) {
                        return Ok(emit_stream(http, &s, 6));
                    }
                    Err(e)
                }
            }
        };

        match run() {
            Ok(code) => code,
            Err(e) => {
                let text = e.to_string();
                (http.receive)(http.state, Bytes::from(&text), 0, 0, 0, 0, 0, f32::NAN);
                if let Some(r) = e.downcast_ref::<innertube::Refused>() {
                    if r.status == "LOGIN_REQUIRED" || r.status == "AGE_CHECK_REQUIRED" {
                        return -3;
                    }
                    return -2;
                }
                -1
            }
        }
    }))
    .unwrap_or(-1)
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_resolve_video(
    http: &Http,
    profile_dir: Bytes,
    video: Bytes,
    visitor: Bytes,
    cookie: Bytes,
    session_index: u32,
    page_id: Bytes,
    quality: u32,
    flags: u32,
) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let is_premium = (flags & 8) != 0;
        let run = || -> Result<innertube::VideoStream> {
            let dir = Path::new(profile_dir.text()?);
            let id = video.text()?;
            let visitor = visitor.text()?;
            let cookie = cookie.text()?;
            let page_id = page_id.text()?;
            ensure!(
                id.len() == 11
                    && id
                        .bytes()
                        .all(|c| c.is_ascii_alphanumeric() || b"-_".contains(&c)),
                "Invalid video"
            );
            let want = match quality {
                1 => Want::Economy,
                2 => Want::High,
                _ => Want::Play,
            };
            if is_premium && !cookie.is_empty() {
                match webmusic::video_stream(
                    http,
                    dir,
                    cookie,
                    session_index,
                    page_id,
                    visitor,
                    id,
                    want,
                ) {
                    Ok(v) => return Ok(v),
                    Err(e) => log::warn!("webmusic video fallback for {id}: {e:#}"),
                }
            }
            match innertube::video_stream(http, id, visitor, want) {
                Ok(v) => Ok(v),
                Err(e) => {
                    let needs_account = e.downcast_ref::<innertube::Refused>().is_some_and(|r| {
                        r.status == "LOGIN_REQUIRED" || r.status == "AGE_CHECK_REQUIRED"
                    });
                    if needs_account && !cookie.is_empty() {
                        if let Ok(v) = webmusic::video_stream(
                            http,
                            dir,
                            cookie,
                            session_index,
                            page_id,
                            visitor,
                            id,
                            want,
                        ) {
                            return Ok(v);
                        }
                    }
                    if let Ok(v) = innertube::ios_producer_video_stream(http, id, visitor, want) {
                        return Ok(v);
                    }
                    Err(e)
                }
            }
        };
        match run() {
            Ok(v) => {
                let ttl = v.ttl.min(policy::expiry(&v.url).unwrap_or(v.ttl));
                let payload = format!("{}\n{}", v.url, v.user_agent);
                // Pack width/height into the unused loudness_db slot? No — append line 3!
                let full = format!("{payload}\n{}x{}", v.width, v.height);
                (http.receive)(
                    http.state,
                    Bytes::from(&full),
                    v.size,
                    v.duration_ms,
                    ttl,
                    v.bitrate,
                    v.itag,
                    f32::NAN,
                );
                1
            }
            Err(e) => {
                let text = e.to_string();
                (http.receive)(http.state, Bytes::from(&text), 0, 0, 0, 0, 0, f32::NAN);
                if let Some(r) = e.downcast_ref::<innertube::Refused>() {
                    if r.status == "LOGIN_REQUIRED" || r.status == "AGE_CHECK_REQUIRED" {
                        return -3;
                    }
                    return -2;
                }
                -1
            }
        }
    }))
    .unwrap_or(-1)
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_catalog(
    http: &Http,
    endpoint: Bytes,
    version: Bytes,
    visitor: Bytes,
    country: Bytes,
    zone: Bytes,
    offset: i32,
    body: Bytes,
) -> i32 {
    pm_ytm_catalog_signed(
        http,
        endpoint,
        version,
        visitor,
        country,
        zone,
        offset,
        body,
        Bytes::from(""),
        0,
        Bytes::from(""),
        Bytes::from(""),
    )
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_catalog_signed(
    http: &Http,
    endpoint: Bytes,
    version: Bytes,
    visitor: Bytes,
    country: Bytes,
    zone: Bytes,
    offset: i32,
    body: Bytes,
    cookie: Bytes,
    session_index: u32,
    page_id: Bytes,
    language: Bytes,
) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let run = || -> Result<()> {
            let web = ytmapi::Web {
                version: version.text()?,
                visitor_data: visitor.text()?,
                country: country.text()?,
                language: language.text()?,
                tz: (zone.text()?, offset),
            };
            web.call_once_signed(
                http,
                endpoint.text()?,
                serde_json::from_slice(body.slice())?,
                cookie.text()?,
                session_index,
                page_id.text()?,
            )
        };
        i32::from(run().is_ok())
    }))
    .unwrap_or(0)
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_session_from_html(
    http: &Http,
    cookie: Bytes,
    html: Bytes,
    set_cookies: Bytes,
) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let run = || -> Result<()> {
            let info = webmusic::parse_session_from_html(
                cookie.text()?,
                html.text()?,
                set_cookies.text()?,
            )?;
            let out = serde_json::json!({
                "cookie": info.cookie,
                "session_index": info.session_index,
                "page_id": info.page_id,
                "visitor_data": info.visitor_data,
                "account_id": info.account_id,
                "name": info.name,
                "language": info.language,
                "region": info.region,
            })
            .to_string();
            (http.exchange)(
                http.state,
                Bytes::from(""),
                Bytes::from(""),
                Bytes::from(&out),
            );
            Ok(())
        };
        match run() {
            Ok(()) => 1,
            Err(e) => {
                let msg = e.to_string();
                (http.receive)(http.state, Bytes::from(&msg), 0, 0, 0, 0, 0, f32::NAN);
                0
            }
        }
    }))
    .unwrap_or(0)
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_check_premium(
    http: &Http,
    cookie: Bytes,
    session_index: u32,
    page_id: Bytes,
) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let run = || -> Result<bool> {
            webmusic::is_premium(http, cookie.text()?, session_index, page_id.text()?)
        };
        match run() {
            Ok(true) => 1,
            Ok(false) => 0,
            Err(_) => -1,
        }
    }))
    .unwrap_or(-1)
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_update_cookies(http: &Http, cookie: Bytes, set_cookies: Bytes) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let run = || -> Result<bool> {
            if let Some(updated) = webmusic::updated_cookies(cookie.text()?, set_cookies.text()?.lines()) {
                (http.exchange)(
                    http.state,
                    Bytes::from(""),
                    Bytes::from(""),
                    Bytes::from(&updated),
                );
                Ok(true)
            } else {
                Ok(false)
            }
        };
        match run() {
            Ok(true) => 1,
            Ok(false) => 0,
            Err(_) => -1,
        }
    }))
    .unwrap_or(-1)
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_sign_headers(
    http: &Http,
    cookie: Bytes,
    session_index: u32,
    page_id: Bytes,
    origin: Bytes,
) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let run = || -> Result<()> {
            let origin = origin.text()?;
            let cookie = cookie.text()?;
            let auth = webmusic::authorization(cookie, origin)?;
            let mut hdrs = format!(
                "User-Agent: {}\r\nCookie: {cookie}\r\nAuthorization: {auth}\r\nX-Goog-AuthUser: {session_index}\r\n",
                webmusic::UA
            );
            let page = page_id.text()?;
            if !page.is_empty() {
                let _ = write!(hdrs, "X-Goog-PageId: {page}\r\n");
            }
            (http.exchange)(
                http.state,
                Bytes::from(""),
                Bytes::from(&hdrs),
                Bytes::from(""),
            );
            Ok(())
        };
        i32::from(run().is_ok())
    }))
    .unwrap_or(0)
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_second_host(http: &Http, url: Bytes) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let run = || -> Result<bool> {
            if let Some(next) = stream::second_host(url.text()?) {
                (http.exchange)(
                    http.state,
                    Bytes::from(&next),
                    Bytes::from(""),
                    Bytes::from(""),
                );
                Ok(true)
            } else {
                Ok(false)
            }
        };
        match run() {
            Ok(true) => 1,
            Ok(false) => 0,
            Err(_) => 0,
        }
    }))
    .unwrap_or(0)
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_param(index: u32) -> Bytes {
    use ytm::Filter::*;
    Bytes::from(
        match index {
            1 => Songs,
            2 => Videos,
            3 => Albums,
            4 => Artists,
            5 | 7 => Playlists,
            6 => Community,
            255 => return Bytes::from(ytmapi::FALLBACK_VERSION),
            _ => return Bytes::from(""),
        }
        .params(),
    )
}

#[unsafe(no_mangle)]
extern "C" fn pm_ytm_payload(http: &Http, op: u32, key: Bytes, params: Bytes, token: Bytes) -> i32 {
    std::panic::catch_unwind(AssertUnwindSafe(|| {
        let run = || -> Result<()> {
            let data = ytm::payload(op, key.text()?, params.text()?, token.text()?)?.to_string();
            (http.exchange)(
                http.state,
                Bytes::from(""),
                Bytes::from(""),
                Bytes::from(&data),
            );
            Ok(())
        };
        i32::from(run().is_ok())
    }))
    .unwrap_or(0)
}
