// SPDX-License-Identifier: GPL-3.0-only
// Adapted from ytm-rs src/webmusic.rs & src/ytmapi.rs for synchronous host Http callbacks.
use crate::{
    Http, Request,
    innertube::{Refused, Stream, VideoStream, Want, audio_format, loudness},
    jsc, policy,
};
use anyhow::{Result, ensure};
use serde_json::{Value, json};
use sha1::{Digest, Sha1};
use std::path::Path;
use std::time::{SystemTime, UNIX_EPOCH};
use url::Url;

pub const UA: &str = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/140.0.0.0 Safari/537.36";
const VERSION: &str = "1.20260707.12.00";
const WEB_VERSION: &str = "2.20260708.00.00";

pub struct SessionInfo {
    pub cookie: String,
    pub session_index: u32,
    pub page_id: String,
    pub visitor_data: String,
    pub account_id: String,
    pub name: String,
    pub language: String,
    pub region: String,
}

pub fn cookie_get<'a>(cookie: &'a str, name: &str) -> Option<&'a str> {
    cookie
        .split(';')
        .find_map(|kv| kv.trim().strip_prefix(name)?.strip_prefix('='))
}

pub fn has_auth_cookie(cookie: &str) -> bool {
    ["SAPISID", "__Secure-1PAPISID"]
        .iter()
        .any(|name| cookie_get(cookie, name).is_some_and(|v| !v.trim().is_empty()))
}

pub fn authorization(cookie: &str, origin: &str) -> Result<String> {
    let ts = SystemTime::now().duration_since(UNIX_EPOCH)?.as_secs();
    let parts: Vec<String> = [
        ("SAPISIDHASH", "SAPISID"),
        ("SAPISID1PHASH", "__Secure-1PAPISID"),
        ("SAPISID3PHASH", "__Secure-3PAPISID"),
    ]
    .iter()
    .filter_map(|(scheme, name)| {
        let sid = cookie_get(cookie, name)?.trim();
        if sid.is_empty() {
            return None;
        }
        let hash = Sha1::digest(format!("{ts} {sid} {origin}"));
        Some(format!("{scheme} {ts}_{hash:x}"))
    })
    .collect();
    ensure!(!parts.is_empty(), "signed-in session has no SAPISID cookie");
    Ok(parts.join(" "))
}

pub fn sign<'a>(
    req: Request<'a>,
    cookie: &str,
    session_index: u32,
    page_id: &str,
    origin: &str,
) -> Result<Request<'a>> {
    let auth = authorization(cookie, origin)?;
    let mut req = req
        .header("Cookie", cookie)
        .header("Authorization", &auth)
        .header("X-Goog-AuthUser", &session_index.to_string());
    if !page_id.is_empty() {
        req = req.header("X-Goog-PageId", page_id);
    }
    Ok(req)
}

pub fn updated_cookies<'a>(
    cookie: &str,
    set_cookies: impl IntoIterator<Item = &'a str>,
) -> Option<String> {
    let now_secs = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .unwrap_or_default()
        .as_secs();
    let year = 1970 + now_secs / 31_556_952;
    let mut jar: Vec<(String, String)> = cookie
        .split(';')
        .filter_map(|kv| {
            kv.trim()
                .split_once('=')
                .map(|(k, v)| (k.trim().to_owned(), v.to_owned()))
        })
        .collect();
    let mut changed = false;
    for line in set_cookies {
        let mut parts = line.split(';');
        let Some((name, value)) = parts.next().and_then(|kv| kv.trim().split_once('=')) else {
            continue;
        };
        let attr = |key: &str| {
            parts.clone().find_map(|a| {
                a.trim()
                    .split_once('=')
                    .filter(|(k, _)| k.eq_ignore_ascii_case(key))
                    .map(|(_, v)| v.trim())
            })
        };
        let wide = attr("domain").is_some_and(|d| {
            let d = d.trim_start_matches('.');
            d.eq_ignore_ascii_case("youtube.com") || d.eq_ignore_ascii_case("music.youtube.com")
        });
        let gone = value.is_empty()
            || attr("max-age").is_some_and(|a| a.parse::<i64>().is_ok_and(|a| a <= 0))
            || attr("expires")
                .and_then(|e| {
                    e.split(|c: char| !c.is_ascii_digit())
                        .find(|t| t.len() == 4)?
                        .parse::<u64>()
                        .ok()
                })
                .is_some_and(|y| y < year);
        if !wide || gone {
            continue;
        }
        match jar.iter_mut().find(|(k, _)| k == name) {
            Some((_, v)) if v == value => {}
            Some((_, v)) => {
                *v = value.to_owned();
                changed = true;
            }
            None => {
                jar.push((name.to_owned(), value.to_owned()));
                changed = true;
            }
        }
    }
    changed.then(|| {
        jar.iter()
            .map(|(k, v)| format!("{k}={v}"))
            .collect::<Vec<_>>()
            .join("; ")
    })
}

// Read a single JSON scalar in the page configuration. Preserve escaped names
// and tolerate whitespace and numeric SESSION_INDEX values.
fn config(html: &str, key: &str) -> String {
    let marker = format!("\"{key}\"");
    html.split(&marker)
        .skip(1)
        .find_map(|tail| {
            let raw = tail.trim_start().strip_prefix(':')?.trim_start();
            if raw.starts_with(['{', '[']) {
                return None;
            }
            let mut values = serde_json::Deserializer::from_str(raw).into_iter::<Value>();
            match values.next()?.ok()? {
                Value::String(text) => Some(text),
                Value::Number(n) => Some(n.to_string()),
                Value::Bool(b) => Some(b.to_string()),
                _ => None,
            }
        })
        .unwrap_or_default()
}

pub fn parse_session_from_html(cookie: &str, html: &str, set_cookies: &str) -> Result<SessionInfo> {
    let user = config(html, "USER_SESSION_ID");
    ensure!(
        !user.is_empty()
            && config(html, "LOGGED_IN") != "false"
            && config(html, "loggedOut") != "true",
        "Sign in to YouTube Music and try again"
    );
    let setting = |key, fallback| {
        let value = config(html, key);
        if value.is_empty() {
            config(html, fallback)
        } else {
            value
        }
    };
    let sync = setting("DATASYNC_ID", "datasyncId");
    // A delegated channel and its owner have distinct Home feeds. The first
    // part of datasyncId is a page ID only when the second part is populated.
    let (profile, owner) = sync.split_once("||").unwrap_or_default();
    let mut page_id = config(html, "DELEGATED_SESSION_ID");
    if page_id.is_empty() && !owner.is_empty() {
        page_id = profile.to_owned();
    }
    let account_id = if !page_id.is_empty() {
        page_id.clone()
    } else if !profile.is_empty() {
        profile.to_owned()
    } else {
        user
    };
    let session_index = config(html, "SESSION_INDEX").parse().unwrap_or(0);
    let merged = updated_cookies(cookie, set_cookies.lines()).unwrap_or_else(|| cookie.to_owned());
    ensure!(
        has_auth_cookie(&merged),
        "Signed-in session has no SAPISID cookie"
    );
    Ok(SessionInfo {
        cookie: merged,
        session_index,
        page_id,
        visitor_data: config(html, "VISITOR_DATA"),
        account_id,
        name: config(html, "ACCOUNT_NAME"),
        language: setting("INNERTUBE_CONTEXT_HL", "HL"),
        region: setting("INNERTUBE_CONTEXT_GL", "GL"),
    })
}

pub fn is_premium(http: &Http, cookie: &str, session_index: u32, page_id: &str) -> Result<bool> {
    let youtube = is_youtube_premium(http, cookie, session_index, page_id);
    if matches!(youtube, Ok(true)) {
        return Ok(true);
    }
    match has_music_premium(http, cookie, session_index, page_id) {
        Ok(true) => Ok(true),
        Ok(false) => youtube,
        Err(e) => {
            log::warn!("YouTube Music Premium check failed: {e:#}");
            match youtube {
                Ok(false) => Ok(false),
                Err(yt_err) => Err(yt_err),
                Ok(true) => Ok(true),
            }
        }
    }
}

fn is_youtube_premium(http: &Http, cookie: &str, session_index: u32, page_id: &str) -> Result<bool> {
    const YOUTUBE: &str = "https://www.youtube.com";
    let body = json!({
        "context": {
            "client": {
                "clientName": "WEB",
                "clientVersion": WEB_VERSION,
                "hl": "en",
                "gl": "US"
            }
        },
        "browseId": "FEwhat_to_watch"
    });
    let req = http
        .post("https://www.youtube.com/youtubei/v1/browse?prettyPrint=false")
        .header("User-Agent", UA)
        .header("X-YouTube-Client-Name", "1")
        .header("X-YouTube-Client-Version", WEB_VERSION)
        .header("Origin", YOUTUBE)
        .header("X-Origin", YOUTUBE);
    let raw = sign(req, cookie, session_index, page_id, YOUTUBE)?
        .json(&body)
        .send()?;
    let resp: Value = serde_json::from_slice(raw)?;
    let logo = &resp["topbar"]["desktopTopbarRenderer"]["logo"]["topbarLogoRenderer"];
    Ok(logo["iconImage"]["iconType"] == "YOUTUBE_PREMIUM_LOGO"
        || logo["tooltipText"]
            .to_string()
            .to_lowercase()
            .contains("premium"))
}

// Ported from ytm-rs 922601b (#1241): read YouTube Music's own account menu so
// YouTube Music Premium-only accounts count as Premium.
fn has_music_premium(http: &Http, cookie: &str, session_index: u32, page_id: &str) -> Result<bool> {
    const ORIGIN: &str = "https://music.youtube.com";
    let body = json!({
        "context": {
            "client": {
                "clientName": "WEB_REMIX",
                "clientVersion": VERSION,
                "hl": "en",
                "gl": "US"
            }
        }
    });
    let req = http
        .post("https://music.youtube.com/youtubei/v1/account/account_menu?prettyPrint=false")
        .header("User-Agent", UA)
        .header("X-YouTube-Client-Name", "67")
        .header("X-YouTube-Client-Version", VERSION)
        .header("Origin", ORIGIN)
        .header("X-Origin", ORIGIN);
    let raw = sign(req, cookie, session_index, page_id, ORIGIN)?
        .json(&body)
        .send()?;
    let resp: Value = serde_json::from_slice(raw)?;
    music_premium_in_menu(&resp).ok_or_else(|| anyhow::anyhow!("no account menu"))
}

fn music_premium_in_menu(menu: &Value) -> Option<bool> {
    fn all<'a>(v: &'a Value, key: &str, out: &mut Vec<&'a Value>) {
        match v {
            Value::Object(o) => {
                for (k, v) in o {
                    if k == key {
                        out.push(v);
                    }
                    all(v, key, out);
                }
            }
            Value::Array(a) => a.iter().for_each(|v| all(v, key, out)),
            _ => {}
        }
    }
    let find = |key: &str| {
        let mut out = Vec::new();
        all(menu, key, &mut out);
        out
    };
    if find("multiPageMenuRenderer").is_empty() {
        return None;
    }
    if find("activeAccountHeaderRenderer").is_empty() {
        return Some(false);
    }
    let links = find("compactLinkRenderer");
    let icon = |name: &str| links.iter().any(|l| l["icon"]["iconType"] == name);
    let browse = find("browseEndpoint");
    let urls = find("url");
    let page = |id: &str, path: &str| {
        browse.iter().any(|b| {
            b["browseId"] == id
                || b["canonicalBaseUrl"]
                    .as_str()
                    .is_some_and(|u| u.starts_with(path))
        }) || urls
            .iter()
            .any(|u| u.as_str().is_some_and(|u| u.contains(path)))
    };
    let upgrade = icon("UNLIMITED") || page("SPunlimited", "/music_premium");
    let member = icon("MONETIZATION_ON") || page("SPmemberships", "/paid_memberships");
    Some(!upgrade && member)
}

pub fn audio_stream(
    http: &Http,
    profile_dir: &Path,
    cookie: &str,
    session_index: u32,
    page_id: &str,
    visitor_data: &str,
    video_id: &str,
    want: Want,
) -> Result<Stream> {
    let player = jsc::prepare(http, profile_dir)?;
    let mut body = json!({
        "context": {
            "client": {
                "clientName": "WEB_REMIX",
                "clientVersion": VERSION,
                "hl": "en",
                "gl": "US"
            }
        },
        "videoId": video_id,
        "playbackContext": {
            "contentPlaybackContext": {
                "html5Preference": "HTML5_PREF_WANTS",
                "signatureTimestamp": player.sts
            }
        },
        "contentCheckOk": true,
        "racyCheckOk": true,
    });
    if !visitor_data.is_empty() {
        body["context"]["client"]["visitorData"] = json!(visitor_data);
    }

    const ORIGIN: &str = "https://music.youtube.com";
    let mut req = http
        .post("https://music.youtube.com/youtubei/v1/player?prettyPrint=false")
        .header("User-Agent", UA)
        .header("X-YouTube-Client-Name", "67")
        .header("X-YouTube-Client-Version", VERSION)
        .header("Origin", ORIGIN)
        .header("X-Origin", ORIGIN)
        .header("Referer", ORIGIN);
    if !visitor_data.is_empty() {
        req = req.header("X-Goog-Visitor-Id", visitor_data);
    }
    let raw = sign(req, cookie, session_index, page_id, ORIGIN)?
        .json(&body)
        .send()?;
    let resp: Value = serde_json::from_slice(raw)?;
    http.measure(&resp);

    let status = &resp["playabilityStatus"];
    if status["status"] != "OK" {
        return Err(Refused {
            status: status["status"].as_str().unwrap_or("UNPLAYABLE").to_owned(),
            reason: status["reason"]
                .as_str()
                .unwrap_or("no reason given")
                .to_owned(),
        }
        .into());
    }
    ensure!(
        resp["videoDetails"]["videoId"] == video_id
            && !policy::timeline(&resp)
            && resp["videoDetails"]["isLive"] != true
            && resp["videoDetails"]["isUpcoming"] != true,
        "This track requires the official YouTube Music player"
    );

    let formats = resp["streamingData"]["adaptiveFormats"]
        .as_array()
        .map(Vec::as_slice)
        .unwrap_or_default();
    let f = pick_format(formats, want)
        .ok_or_else(|| anyhow::anyhow!("no audio stream in web player response"))?;
    let itag = policy::number(&f["itag"]).unwrap_or(0);
    let size = policy::number(&f["contentLength"])
        .ok_or_else(|| anyhow::anyhow!("unknown stream size"))?;
    let duration_ms = policy::number(&f["approxDurationMs"]).unwrap_or(0);
    let loudness_db = loudness(&resp, f);
    let opus = f["mimeType"]
        .as_str()
        .is_some_and(|m| m.starts_with("audio/webm") && m.contains("opus"));
    let final_url = solve_format_url(profile_dir, &player, f)?;

    let ttl = resp["streamingData"]
        .get("expiresInSeconds")
        .and_then(policy::number)
        .unwrap_or(300)
        .min(21600);
    ensure!(ttl >= 15, "Stream expired");

    Ok(Stream {
        url: final_url,
        size,
        duration_ms,
        loudness_db,
        opus,
        itag,
        bitrate: policy::bitrate(f),
        ttl,
        user_agent: UA,
    })
}

pub fn video_stream(
    http: &Http,
    profile_dir: &Path,
    cookie: &str,
    session_index: u32,
    page_id: &str,
    visitor_data: &str,
    video_id: &str,
    want: Want,
) -> Result<VideoStream> {
    let player = jsc::prepare(http, profile_dir)?;
    let mut body = json!({
        "context": {
            "client": {
                "clientName": "WEB_REMIX",
                "clientVersion": VERSION,
                "hl": "en",
                "gl": "US"
            }
        },
        "videoId": video_id,
        "playbackContext": {
            "contentPlaybackContext": {
                "html5Preference": "HTML5_PREF_WANTS",
                "signatureTimestamp": player.sts
            }
        },
        "contentCheckOk": true,
        "racyCheckOk": true,
    });
    if !visitor_data.is_empty() {
        body["context"]["client"]["visitorData"] = json!(visitor_data);
    }

    const ORIGIN: &str = "https://music.youtube.com";
    let mut req = http
        .post("https://music.youtube.com/youtubei/v1/player?prettyPrint=false")
        .header("User-Agent", UA)
        .header("X-YouTube-Client-Name", "67")
        .header("X-YouTube-Client-Version", VERSION)
        .header("Origin", ORIGIN)
        .header("X-Origin", ORIGIN)
        .header("Referer", ORIGIN);
    if !visitor_data.is_empty() {
        req = req.header("X-Goog-Visitor-Id", visitor_data);
    }
    let raw = sign(req, cookie, session_index, page_id, ORIGIN)?
        .json(&body)
        .send()?;
    let resp: Value = serde_json::from_slice(raw)?;
    http.measure(&resp);

    let status = &resp["playabilityStatus"];
    if status["status"] != "OK" {
        return Err(Refused {
            status: status["status"].as_str().unwrap_or("UNPLAYABLE").to_owned(),
            reason: status["reason"]
                .as_str()
                .unwrap_or("no reason given")
                .to_owned(),
        }
        .into());
    }
    ensure!(
        resp["videoDetails"]["videoId"] == video_id
            && !policy::timeline(&resp)
            && resp["videoDetails"]["isLive"] != true
            && resp["videoDetails"]["isUpcoming"] != true,
        "This track requires the official YouTube Music player"
    );

    let formats = resp["streamingData"]["adaptiveFormats"]
        .as_array()
        .map(Vec::as_slice)
        .unwrap_or_default();
    let f = formats
        .iter()
        .take(256)
        .filter(|f| {
            policy::allowed_video_codec(f, true)
                && (f.get("url").is_some() || f.get("signatureCipher").is_some())
        })
        .min_by_key(|f| policy::video_rank(f, want))
        .ok_or_else(|| anyhow::anyhow!("no H.264 video stream in web player response"))?;
    let itag = policy::number(&f["itag"]).unwrap_or(0);
    let size = policy::number(&f["contentLength"])
        .ok_or_else(|| anyhow::anyhow!("unknown stream size"))?;
    let duration_ms = policy::number(&f["approxDurationMs"]).unwrap_or(0);
    let width = policy::number(&f["width"]).unwrap_or(0);
    let height = policy::number(&f["height"]).unwrap_or(0);
    let final_url = solve_format_url(profile_dir, &player, f)?;
    let ttl = resp["streamingData"]
        .get("expiresInSeconds")
        .and_then(policy::number)
        .unwrap_or(300)
        .min(21600);
    ensure!(ttl >= 15, "Stream expired");

    Ok(VideoStream {
        url: final_url,
        size,
        duration_ms,
        itag,
        bitrate: policy::bitrate(f),
        width,
        height,
        ttl,
        user_agent: UA,
    })
}

fn solve_format_url(profile_dir: &Path, player: &jsc::Player, f: &Value) -> Result<String> {
    let (raw_url, cipher) = match f["url"].as_str() {
        Some(u) => (u.to_owned(), None),
        None => {
            let c = f["signatureCipher"]
                .as_str()
                .ok_or_else(|| anyhow::anyhow!("format has no URL"))?;
            let q: Vec<(String, String)> = Url::parse(&format!("http://x/?{c}"))?
                .query_pairs()
                .into_owned()
                .collect();
            let get = |k: &str| q.iter().find(|(key, _)| key == k).map(|(_, v)| v.clone());
            let url = get("url").ok_or_else(|| anyhow::anyhow!("cipher has no url"))?;
            let s = get("s").ok_or_else(|| anyhow::anyhow!("cipher has no signature"))?;
            (url, Some((s, get("sp").unwrap_or_else(|| "signature".into()))))
        }
    };

    let mut parsed = Url::parse(&raw_url)?;
    let mut pairs: Vec<(String, String)> = parsed.query_pairs().into_owned().collect();
    let n = pairs.iter().find(|(k, _)| k == "n").map(|(_, v)| v.clone());
    let (n_out, sig_out) = jsc::solve(
        profile_dir,
        player,
        n.as_deref(),
        cipher.as_ref().map(|(s, _)| s.as_str()),
    )?;
    if let Some(n) = n_out {
        pairs
            .iter_mut()
            .filter(|(k, _)| k == "n")
            .for_each(|(_, v)| *v = n.clone());
    }
    if let (Some(sig), Some((_, sp))) = (sig_out, cipher) {
        pairs.push((sp, sig));
    }
    parsed.query_pairs_mut().clear().extend_pairs(pairs);
    let final_url: String = parsed.into();
    ensure!(
        policy::origin(&final_url),
        "Unexpected media origin in web music response"
    );
    Ok(final_url)
}

fn pick_format(formats: &[Value], want: Want) -> Option<&Value> {
    let itags: &[u64] = match want {
        Want::Aac => &[141, 140, 139],
        Want::Economy => &[139, 140, 251],
        Want::Play | Want::High => &[774, 141, 251, 140, 139],
    };
    itags.iter().find_map(|itag| {
        let f = audio_format(formats, *itag)?;
        if f["audioQuality"].as_str().unwrap_or("").contains("PREMIUM")
            && !matches!(*itag, 774 | 141)
        {
            return None;
        }
        Some(f)
    })
}

#[cfg(test)]
mod tests {
    use super::music_premium_in_menu;
    use serde_json::{Value, json};

    fn account_menu(header: bool, links: &[(&str, &str, &str)]) -> Value {
        let items: Vec<Value> = links
            .iter()
            .map(|(icon, id, path)| {
                json!({"compactLinkRenderer": {
                    "icon": {"iconType": icon},
                    "title": {"runs": [{"text": "translated"}]},
                    "navigationEndpoint": {"browseEndpoint": {"browseId": id, "canonicalBaseUrl": path}},
                }})
            })
            .collect();
        let mut menu = json!({
            "sections": [{"multiPageMenuSectionRenderer": {"items": items}}],
            "style": "MULTI_PAGE_MENU_STYLE_TYPE_ACCOUNT",
        });
        if header {
            menu["header"] = json!({"activeAccountHeaderRenderer": {"accountName": {"runs": [{"text": "Someone"}]}}});
        }
        json!({"actions": [{"openPopupAction": {"popup": {"multiPageMenuRenderer": menu}, "popupType": "DROPDOWN"}}]})
    }

    #[test]
    fn music_premium_is_read_from_the_account_menu() {
        const CHANNEL: (&str, &str, &str) = ("ACCOUNT_BOX", "UCabc", "/channel/UCabc");
        const UPGRADE: (&str, &str, &str) = ("UNLIMITED", "SPunlimited", "/music_premium");
        const MEMBERSHIPS: (&str, &str, &str) = ("MONETIZATION_ON", "SPmemberships", "/paid_memberships");
        const SETTINGS: (&str, &str, &str) = ("SETTINGS", "", "");
        assert_eq!(music_premium_in_menu(&account_menu(true, &[CHANNEL, MEMBERSHIPS, SETTINGS])), Some(true));
        assert_eq!(music_premium_in_menu(&account_menu(true, &[CHANNEL, UPGRADE, SETTINGS])), Some(false));
        assert_eq!(music_premium_in_menu(&account_menu(true, &[CHANNEL, UPGRADE, MEMBERSHIPS])), Some(false));
        assert_eq!(music_premium_in_menu(&account_menu(true, &[("UNLIMITED", "", ""), MEMBERSHIPS])), Some(false));
        assert_eq!(music_premium_in_menu(&account_menu(true, &[("", "", "/music_premium"), MEMBERSHIPS])), Some(false));
        assert_eq!(music_premium_in_menu(&account_menu(true, &[("MONETIZATION_ON", "", "")])), Some(true));
        assert_eq!(music_premium_in_menu(&account_menu(true, &[CHANNEL, SETTINGS])), Some(false));
        assert_eq!(music_premium_in_menu(&account_menu(false, &[UPGRADE, SETTINGS])), Some(false));
        assert_eq!(music_premium_in_menu(&account_menu(false, &[MEMBERSHIPS])), Some(false));
        assert_eq!(music_premium_in_menu(&json!({"responseContext": {}})), None);
    }
}
