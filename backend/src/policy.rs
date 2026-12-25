// SPDX-License-Identifier: GPL-3.0-only
//! Windows playback contract around the ytm-rs format selector.
use crate::innertube::Want;
use anyhow::{Result, ensure};
use serde_json::Value;
use std::time::{SystemTime, UNIX_EPOCH};

pub fn number(v: &Value) -> Option<u64> {
    v.as_u64().or_else(|| v.as_str()?.parse().ok())
}
fn present(v: &Value) -> bool {
    match v {
        Value::Null | Value::Bool(false) => false,
        Value::Array(a) => !a.is_empty(),
        Value::String(s) => !s.is_empty(),
        _ => true,
    }
}
pub fn timeline(v: &Value) -> bool {
    // A standalone opaque heartbeat string is also present in responses
    // without any ad schedule. Never take a track with actual placements.
    [v, &v["streamingData"]].iter().any(|p| {
        [
            "adPlacements",
            "playerAds",
            "adSlots",
            "adBreaks",
            "adParams",
            "adSafetyReason",
        ]
        .iter()
        .any(|k| present(&p[*k]))
            || (!p["adBreakHeartbeatParams"].is_string() && present(&p["adBreakHeartbeatParams"]))
    })
}
fn protected(v: &Value) -> bool {
    [
        "drmFamilies",
        "licenseInfos",
        "drmTrackType",
        "drmParams",
        "drmInfo",
        "signatureCipher",
        "cipher",
        "requiresAuthentication",
        "requiresSubscription",
        "paidContentOverlay",
        "playbackRestriction",
        "paidContentMetadata",
        "paywall",
        "requiresPayment",
        "errorScreen",
        "liveStreamability",
    ]
    .iter()
    .any(|k| present(&v[*k]))
}
pub fn authorize(r: &Value, id: &str) -> Result<u64> {
    let data = &r["streamingData"];
    let details = &r["videoDetails"];
    ensure!(
        r["playabilityStatus"]["status"] == "OK"
            && details["videoId"] == id
            && !timeline(r)
            && !present(&details["isLive"])
            && !present(&details["isUpcoming"])
            && ![r, details, data, &r["playabilityStatus"]]
                .into_iter()
                .any(protected),
        "This track requires the official YouTube Music player"
    );
    let ttl = data
        .get("expiresInSeconds")
        .map_or(Some(300), number)
        .unwrap_or(0);
    ensure!(ttl >= 15, "Stream expired");
    Ok(ttl.min(21600))
}
pub fn bitrate(f: &Value) -> u64 {
    number(&f["averageBitrate"])
        .or_else(|| number(&f["bitrate"]))
        .unwrap_or_default()
}
pub fn expiry(url: &str) -> Option<u64> {
    let query = url.split_once('?')?.1;
    let end = query.split('&').find_map(|s| s.strip_prefix("expire="))?;
    Some(
        end.parse::<u64>().unwrap_or(0).saturating_sub(
            SystemTime::now()
                .duration_since(UNIX_EPOCH)
                .unwrap_or_default()
                .as_secs(),
        ),
    )
}
pub fn origin(url: &str) -> bool {
    url.strip_prefix("https://")
        .and_then(|s| s.split_once("/videoplayback?"))
        .is_some_and(|(host, _)| {
            host.ends_with(".googlevideo.com")
                && !host.starts_with('.')
                && !host.contains("..")
                && host
                    .bytes()
                    .all(|b| b.is_ascii_alphanumeric() || b == b'.' || b == b'-')
        })
}
pub fn allowed(f: &Value) -> bool {
    let mime = f["mimeType"].as_str().unwrap_or_default();
    let url = f["url"].as_str().unwrap_or_default();
    let kind = mime.split(';').next().unwrap_or_default();
    let supported = (kind == "audio/webm" && mime.contains("opus"))
        || (kind == "audio/mp4" && (!mime.contains("codecs=") || mime.contains("mp4a")));
    supported
        && !protected(f)
        && !f["audioQuality"].as_str().unwrap_or("").contains("PREMIUM")
        && origin(url)
        && expiry(url).unwrap_or(300) >= 15
        && bitrate(f) <= 4000000
        && (1..=16 * 1024 * 1024 * 1024u64).contains(&number(&f["contentLength"]).unwrap_or(0))
}
pub fn allowed_video_codec(f: &Value, allow_cipher: bool) -> bool {
    let mime = f["mimeType"].as_str().unwrap_or_default();
    let kind = mime.split(';').next().unwrap_or_default();
    let w = number(&f["width"]).unwrap_or(0);
    let h = number(&f["height"]).unwrap_or(0);
    let drm_or_paywall = [
        "drmFamilies",
        "licenseInfos",
        "drmTrackType",
        "drmParams",
        "drmInfo",
        "requiresAuthentication",
        "requiresSubscription",
        "paidContentOverlay",
        "playbackRestriction",
        "paidContentMetadata",
        "paywall",
        "requiresPayment",
        "errorScreen",
        "liveStreamability",
    ]
    .iter()
    .any(|k| present(&f[*k]));
    let cipher_ok = allow_cipher || (!present(&f["signatureCipher"]) && !present(&f["cipher"]));
    kind == "video/mp4"
        && mime.contains("avc1")
        && !drm_or_paywall
        && cipher_ok
        && w >= 120
        && h >= 120
        && w <= 1920
        && h <= 1920
        && bitrate(f) <= 25_000_000
        && (1..=16 * 1024 * 1024 * 1024u64).contains(&number(&f["contentLength"]).unwrap_or(0))
}
pub fn allowed_video(f: &Value) -> bool {
    let url = f["url"].as_str().unwrap_or_default();
    allowed_video_codec(f, false) && origin(url) && expiry(url).unwrap_or(300) >= 15
}
pub fn video_rank(f: &Value, want: Want) -> (i64, i64, i64) {
    let h = number(&f["height"]).unwrap_or(0) as i64;
    let fps = number(&f["fps"]).unwrap_or(30) as i64;
    // Cap default and High video targets to keep software H.264 decoder DPB RAM
    // modest (1080p allocates ~120+ MB in msmpeg2vdec.dll vs ~15-35 MB at 480-720p).
    let target = match want {
        Want::Economy => 360,
        Want::High => 720,
        Want::Play | Want::Aac => 480,
    };
    let tier = if h == target {
        0
    } else if h < target && h >= 360 {
        1
    } else if h > target && h <= 720 {
        2
    } else if h < 360 {
        3
    } else {
        4
    };
    // Always prefer <=30 fps to cut decoder buffers and CPU load.
    let fps_pen = if fps <= 30 { 0 } else { 1 };
    (tier, (h - target).abs(), fps_pen)
}
pub fn video_formats(formats: &[Value], want: Want) -> Vec<u64> {
    let mut ranked: Vec<_> = formats.iter().take(256).filter(|f| allowed_video(f)).collect();
    ranked.sort_by_key(|f| video_rank(f, want));
    ranked
        .into_iter()
        .filter_map(|f| number(&f["itag"]))
        .collect()
}
pub fn formats(formats: &[Value], want: Want) -> Vec<u64> {
    let mut ranked: Vec<_> = formats.iter().take(256).filter(|f| allowed(f)).collect();
    ranked.sort_by_key(|f| {
        let rate = bitrate(f) as i64;
        match want {
            Want::Economy => rate,
            Want::High => -rate,
            Want::Aac => {
                if f["itag"] == 140 {
                    0
                } else {
                    1
                }
            }
            Want::Play => match number(&f["itag"]) {
                Some(251) => -3,
                Some(140) => -2,
                Some(139) => -1,
                _ => (rate - 128000).abs(),
            },
        }
    });
    ranked
        .into_iter()
        .filter_map(|f| number(&f["itag"]))
        .filter(|n| want != Want::Aac || matches!(n, 140 | 139))
        .collect()
}

#[cfg(test)]
mod tests {
    use super::*;
    use serde_json::json;

    #[test]
    fn protects_lease_boundaries() {
        let id = "abcdefghijk";
        let mut doc = json!({"playabilityStatus":{"status":"OK"},"videoDetails":{"videoId":id},
                           "streamingData":{"expiresInSeconds":"99121"}});
        assert_eq!(authorize(&doc, id).unwrap(), 21600);
        assert!(authorize(&doc, "wrong").is_err());
        doc["streamingData"]["expiresInSeconds"] = json!(9);
        assert!(authorize(&doc, id).is_err());
        doc["streamingData"]["expiresInSeconds"] = json!(100);
        for key in [
            "adSlots",
            "adPlacements",
            "licenseInfos",
            "drmFamilies",
            "requiresPayment",
            "requiresAuthentication",
            "paidContentMetadata",
        ] {
            let mut restricted = doc.clone();
            restricted[key] = json!([{}]);
            assert!(authorize(&restricted, id).is_err(), "{key}");
        }
    }

    #[test]
    fn restricts_media_origin_and_expiry() {
        assert!(origin("https://r1.googlevideo.com/videoplayback?expire=12"));
        assert!(!origin(
            "https://r1.googlevideo.com.evil.example/videoplayback?expire=12"
        ));
        assert!(!origin(
            "https://bad@r1.googlevideo.com/videoplayback?expire=12"
        ));
        assert_eq!(
            expiry("https://r1.googlevideo.com/videoplayback?expire=12"),
            Some(0)
        );
    }

    #[test]
    fn ranks_h264_video_formats_and_rejects_unsupported() {
        let u = "https://r1.googlevideo.com/videoplayback?expire=9999999999";
        let fmts = vec![
            json!({"itag": 313, "width": 3840, "height": 2160, "fps": 30, "mimeType": "video/webm; codecs=\"vp9\"", "url": u, "contentLength": "5000"}),
            json!({"itag": 247, "width": 1280, "height": 720, "fps": 30, "mimeType": "video/webm; codecs=\"vp9\"", "url": u, "contentLength": "5000"}),
            json!({"itag": 398, "width": 1280, "height": 720, "fps": 30, "mimeType": "video/mp4; codecs=\"av01.0.05M.08\"", "url": u, "contentLength": "5000"}),
            json!({"itag": 137, "width": 1920, "height": 1080, "fps": 25, "mimeType": "video/mp4; codecs=\"avc1.640028\"", "url": u, "contentLength": "5000"}),
            json!({"itag": 298, "width": 1280, "height": 720, "fps": 60, "mimeType": "video/mp4; codecs=\"avc1.4D4020\"", "url": u, "contentLength": "5000"}),
            json!({"itag": 136, "width": 1280, "height": 720, "fps": 25, "mimeType": "video/mp4; codecs=\"avc1.4D401F\"", "url": u, "contentLength": "5000"}),
            json!({"itag": 135, "width": 854, "height": 480, "fps": 25, "mimeType": "video/mp4; codecs=\"avc1.4D401F\"", "url": u, "contentLength": "5000"}),
            json!({"itag": 134, "width": 640, "height": 360, "fps": 25, "mimeType": "video/mp4; codecs=\"avc1.4D401E\"", "url": u, "contentLength": "5000"}),
        ];
        assert_eq!(video_formats(&fmts, Want::Play), vec![135, 134, 136, 298, 137]);
        assert_eq!(video_formats(&fmts, Want::Economy), vec![134, 135, 136, 298, 137]);
        assert_eq!(video_formats(&fmts, Want::High), vec![136, 298, 135, 134, 137]);
    }
}
