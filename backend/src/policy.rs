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
}
