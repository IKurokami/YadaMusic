// SPDX-License-Identifier: GPL-3.0-only
// ytm-rs contributors, 5330dfa917c6ae3d71fc9ef51d7746bf2734cc41 (ytm.rs)
// Windows extraction and changes 2026-12-13. See docs/Backend.md and tools/extract_ytm.py.
/// `search` filters, as the chips on music.youtube.com's results set them.
pub enum Filter {
    Songs,
    Albums,
    Artists,
    /// Playlists made by YouTube Music (not the community ones).
    Playlists,
    /// Playlists made by YouTube Music's listeners, which the site keeps on their own
    /// shelf.
    Community,
    Videos,
}

impl Filter {
    pub fn params(&self) -> &'static str {
        match self {
            Filter::Songs => "EgWKAQIIAWoQEAMQBBAJEAoQBRAREBAQFQ%3D%3D",
            Filter::Albums => "EgWKAQIYAWoQEAMQBBAJEAoQBRAREBAQFQ%3D%3D",
            Filter::Artists => "EgWKAQIgAWoQEAMQBBAJEAoQBRAREBAQFQ%3D%3D",
            Filter::Playlists => "EgeKAQQoADgBahIQAxAEEAkQDhAKEAUQERAQEBU%3D",
            Filter::Community => "EgeKAQQoAEABahIQAxAEEAkQDhAKEAUQERAQEBU%3D",
            Filter::Videos => "EgWKAQIQAWoQEAMQBBAJEAoQBRAREBAQFQ%3D%3D",
        }
    }
}
use serde_json::{Value, json};
pub fn payload(op: u32, key: &str, params: &str, token: &str) -> anyhow::Result<Value> {
    let radio = matches!(op, 4 | 5);
    if !token.is_empty() {
        if radio {
            let t = token;
            let body = json!({ "continuation": t, "enablePersistentPlaylistPanel": true, "isAudioOnly": true });
            return Ok(body);
        }
        return Ok(json!({ "continuation": token }));
    }
    Ok(match op {
        0 => {
            let query = key;
            if params.is_empty() {
                json!({"query":query})
            } else {
                json!({ "query": query, "params": params })
            }
        }
        1 => {
            let id = key;
            let params = (!params.is_empty()).then_some(params);
            let mut body = if id == "FEmusic_home" {
                json!({ "browseId": "FEmusic_home" })
            } else {
                json!({ "browseId": id })
            };
            if let Some(p) = params {
                body["params"] = json!(p);
            }
            body
        }
        2 => {
            let video_id = key;
            json!({ "videoId": video_id })
        }
        3 => {
            let input = key;
            json!({ "input": input })
        }
        4 | 5 => {
            let video_id = key;
            let mix = (op == 5).then_some(key);
            match mix {
                Some(mix) => {
                    json!({ "playlistId": mix, "params": "wAEB", "enablePersistentPlaylistPanel": true, "isAudioOnly": true })
                }
                None => json!({
                    "videoId": video_id,
                    "playlistId": format!("RDAMVM{video_id}"),
                    "params": "wAEB8gECeAE%3D",
                    "enablePersistentPlaylistPanel": true,
                    "isAudioOnly": true,
                    "tunerSettingValue": "AUTOMIX_SETTING_NORMAL",
                }),
            }
        }
        6 => json!({"videoId":key,"isAudioOnly":true,"enablePersistentPlaylistPanel":true}),
        _ => anyhow::bail!("Unknown request"),
    })
}
