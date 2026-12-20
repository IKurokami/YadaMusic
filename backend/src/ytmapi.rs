// SPDX-License-Identifier: GPL-3.0-only
// ytm-rs contributors, 5330dfa917c6ae3d71fc9ef51d7746bf2734cc41 (ytmapi.rs)
// Windows extraction and changes 2026-12-13. See docs/Backend.md and tools/extract_ytm.py.
use crate::{Http, webmusic};
use serde_json::{Value, json};
const ORIGIN: &str = "https://music.youtube.com";
const CONSENT: &str = "SOCS=CAISAiAD";
/// Used until the live version is read from music.youtube.com.
pub const FALLBACK_VERSION: &str = "1.20261006.10.00";
pub struct Web<'a> {
    pub version: &'a str,
    pub visitor_data: &'a str,
    pub country: &'a str,
    pub language: &'a str,
    pub tz: (&'a str, i32),
}

impl Web<'_> {
    pub fn call_once_signed(
        &self,
        http: &Http,
        endpoint: &str,
        mut payload: Value,
        cookie: &str,
        session_index: u32,
        page_id: &str,
    ) -> anyhow::Result<()> {
        let web = self;
        let hl = if self.language.is_empty() {
            "en"
        } else {
            self.language
        };
        let gl = self.country;
        payload["context"] = json!({
            "client": {
                "clientName": "WEB_REMIX",
                "clientVersion": web.version,
                "platform": "DESKTOP",
                "originalUrl": ORIGIN,
                "visitorData": web.visitor_data,
                "hl": hl,
                "gl": gl,
                "timeZone": self.tz.0,
                "utcOffsetMinutes": self.tz.1,
            },
            "request": {"useSsl": true},
            "user": {"lockedSafetyMode": false},
        });
        let client = &mut payload["context"]["client"];
        if gl.is_empty() {
            client.as_object_mut().unwrap().remove("gl");
        }
        if self.tz.0.is_empty() {
            client.as_object_mut().unwrap().remove("timeZone");
            client.as_object_mut().unwrap().remove("utcOffsetMinutes");
        }
        let mut req = http
            .post(format!("{ORIGIN}/youtubei/v1/{endpoint}?prettyPrint=false"))
            .header("User-Agent", webmusic::UA)
            .header("Origin", ORIGIN)
            .header("X-Origin", ORIGIN)
            .header("Referer", ORIGIN)
            .header("X-YouTube-Client-Name", "67")
            .header("X-YouTube-Client-Version", web.version);
        if !web.visitor_data.is_empty() {
            req = req.header("X-Goog-Visitor-Id", web.visitor_data);
        }
        req = if !cookie.is_empty() {
            webmusic::sign(req, cookie, session_index, page_id, ORIGIN)?
        } else {
            req.header("Cookie", CONSENT)
        };
        req.json(&payload).send()?;
        Ok(())
    }
}
