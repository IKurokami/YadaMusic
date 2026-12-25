// SPDX-License-Identifier: GPL-3.0-only
// ytm-rs contributors, 5330dfa917c6ae3d71fc9ef51d7746bf2734cc41 (innertube.rs)
// Windows extraction and changes 2026-12-13. See docs/Backend.md and tools/extract_ytm.py.
use crate::{Http, policy};
use serde_json::{Value, json};

pub const UA: &str = "Mozilla/5.0 (Macintosh; Intel Mac OS X 15_7_3) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/26.0 Safari/605.1.15";
pub const IOS_PRODUCER_UA: &str = "com.google.ios.youtubeproducer/0.147.945 (iPhone16,2; U; CPU iOS 18_3_2 like Mac OS X;)";

/// The audio format a stream is picked in.
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Want {
    /// To play: whichever sounds best, Opus or AAC.
    Play,
    /// A download saved as .m4a: AAC only.
    Aac,
    /// Lowest available bitrate.
    Economy,
    High,
}

pub struct Stream {
    pub url: String,
    pub size: u64,
    pub duration_ms: u64,
    /// dB above YouTube's -14 LUFS loudness target (positive = louder).
    pub loudness_db: Option<f32>,
    /// Opus in WebM; otherwise AAC in MP4.
    pub opus: bool,
    pub itag: u64,
    pub bitrate: u64,
    pub ttl: u64,
    pub user_agent: &'static str,
}

pub struct HlsStream {
    pub segments: Vec<(f64, String)>,
    pub duration_ms: u64,
    pub loudness_db: Option<f32>,
    pub ttl: u64,
}

pub struct VideoStream {
    pub url: String,
    pub size: u64,
    pub duration_ms: u64,
    pub itag: u64,
    pub bitrate: u64,
    pub width: u64,
    pub height: u64,
    pub ttl: u64,
    pub user_agent: &'static str,
}

/// A format's loudness relative to YouTube's target, falling back to the track-level
/// figure in `playerConfig.audioConfig`.
pub fn loudness(resp: &Value, format: &Value) -> Option<f32> {
    format["loudnessDb"].as_f64().map(|v| v as f32).or_else(|| {
        let a = &resp["playerConfig"]["audioConfig"];
        let track = a["trackAbsoluteLoudnessLkfs"]
            .as_f64()
            .or_else(|| a["perceptualLoudnessDb"].as_f64())?;
        Some((track - a["loudnessTargetLkfs"].as_f64().unwrap_or(-14.0)) as f32)
    })
}

/// The audio format with `itag`, in the video's own language. A video with dubbed audio
/// lists each itag once for every language, the dubs first (Arabic leads, alphabetically).
/// The original track says so in its `xtags`; failing that, the default one.
pub fn audio_format(formats: &[Value], itag: u64) -> Option<&Value> {
    let same = || formats.iter().filter(move |f| f["itag"] == itag);
    same()
        .find(|f| f["xtags"].as_str().is_some_and(is_original))
        .or_else(|| same().find(|f| f["audioTrack"]["audioIsDefault"] == true))
        .or_else(|| same().next())
}

/// `xtags` (URL-safe base64 of a protobuf of key/value pairs) holds `acont=original` for a
/// video's original audio track, where a dub has `acont=dubbed` or `acont=dubbed-auto`.
fn is_original(xtags: &str) -> bool {
    use base64::Engine;
    // The pair's key and value, each after its field tag and length.
    const PAIR: &[u8] = b"\x05acont\x12\x08original";
    base64::engine::general_purpose::URL_SAFE_NO_PAD
        .decode(xtags.trim_end_matches('='))
        .is_ok_and(|b| b.windows(PAIR.len()).any(|w| w == PAIR))
}

/// Opus (itag 251, about 130-160 kbps) when the song has it and `want` takes it, else AAC.
pub fn audio_stream(
    http: &Http,
    video_id: &str,
    visitor_data: &str,
    want: Want,
) -> anyhow::Result<Stream> {
    let resp = player_with(http, video_id, visitor_data, &VISIONOS)?;
    pick_audio(&resp, video_id, want, "visionOS", VISIONOS.ua)
}

pub fn ios_producer_audio_stream(
    http: &Http,
    video_id: &str,
    visitor_data: &str,
) -> anyhow::Result<Stream> {
    let resp = player_with(http, video_id, visitor_data, &IOS_PRODUCER)?;
    pick_audio(&resp, video_id, Want::Aac, "iOS Producer", IOS_PRODUCER.ua)
}

pub fn video_stream(
    http: &Http,
    video_id: &str,
    visitor_data: &str,
    want: Want,
) -> anyhow::Result<VideoStream> {
    let resp = player_with(http, video_id, visitor_data, &VISIONOS)?;
    pick_video(&resp, video_id, want, "visionOS", VISIONOS.ua)
}

pub fn ios_producer_video_stream(
    http: &Http,
    video_id: &str,
    visitor_data: &str,
    want: Want,
) -> anyhow::Result<VideoStream> {
    let resp = player_with(http, video_id, visitor_data, &IOS_PRODUCER)?;
    pick_video(&resp, video_id, want, "iOS Producer", IOS_PRODUCER.ua)
}

pub fn hls_audio(
    http: &Http,
    video_id: &str,
    visitor_data: &str,
) -> anyhow::Result<HlsStream> {
    let resp = player_with(http, video_id, visitor_data, &VISIONOS)?;
    let ttl = policy::authorize(&resp, video_id)?;
    let master_url = resp["streamingData"]["hlsManifestUrl"]
        .as_str()
        .ok_or_else(|| anyhow::anyhow!("no HLS manifest in visionOS player response"))?;
    anyhow::ensure!(
        master_url.starts_with("https://"),
        "Unexpected HLS manifest scheme"
    );
    let get = |url: &str| -> anyhow::Result<String> {
        let bytes = http.get(url).header("User-Agent", UA).send()?;
        Ok(std::str::from_utf8(bytes)?.to_owned())
    };
    let formats = resp["streamingData"]["adaptiveFormats"]
        .as_array()
        .map(Vec::as_slice)
        .unwrap_or_default();
    let aac = audio_format(formats, 140);
    let track = aac.and_then(|f| f["audioTrack"]["id"].as_str());
    let master = get(master_url)?;
    let media_url = hls_audio_playlist(&master, "234", track)
        .ok_or_else(|| anyhow::anyhow!("no AAC audio (234) in the HLS manifest"))?;
    let (segments, listed) = hls_segments(&get(&media_url)?);
    anyhow::ensure!(!segments.is_empty(), "empty HLS audio playlist");
    let duration_ms = aac
        .and_then(|f| f["approxDurationMs"].as_str()?.parse().ok())
        .unwrap_or((listed * 1000.0) as u64);
    log::info!(
        "visionOS: {video_id} HLS itag 234 ({} segments)",
        segments.len()
    );
    Ok(HlsStream {
        segments,
        duration_ms,
        loudness_db: loudness(&resp, aac.unwrap_or(&Value::Null)),
        ttl,
    })
}

fn hls_audio_playlist(master: &str, group: &str, track: Option<&str>) -> Option<String> {
    let group = format!("GROUP-ID=\"{group}\"");
    let renditions = || {
        master.lines().filter(|l| {
            l.starts_with("#EXT-X-MEDIA:")
                && l.contains("TYPE=AUDIO")
                && l.contains(&group)
                && l.contains("URI=\"")
        })
    };
    let wanted = track.map(|t| format!("YT-EXT-AUDIO-CONTENT-ID=\"{t}\""));
    let l = wanted
        .and_then(|w| renditions().find(|l| l.contains(&w)))
        .or_else(|| renditions().next())?;
    let uri = &l[l.find("URI=\"")? + 5..];
    Some(uri[..uri.find('"')?].to_owned())
}

fn hls_segments(media: &str) -> (Vec<(f64, String)>, f64) {
    let (mut out, mut at, mut dur) = (Vec::new(), 0.0, 0.0);
    for line in media.lines().map(str::trim) {
        if let Some(d) = line.strip_prefix("#EXTINF:") {
            dur = d
                .split(',')
                .next()
                .and_then(|d| d.trim().parse().ok())
                .unwrap_or(0.0);
        } else if !line.is_empty() && !line.starts_with('#') && line.starts_with("https://") {
            out.push((at, line.to_owned()));
            at += dur;
            dur = 0.0;
        }
    }
    (out, at)
}

fn pick_audio(
    resp: &Value,
    video_id: &str,
    want: Want,
    client_label: &str,
    user_agent: &'static str,
) -> anyhow::Result<Stream> {
    // Opus in WebM (251) when it's wanted; AAC-LC in MP4 (140), HE-AAC (139) as fallbacks.
    let formats = resp["streamingData"]["adaptiveFormats"]
        .as_array()
        .map(Vec::as_slice)
        .unwrap_or_default();
    let ttl = policy::authorize(resp, video_id)?;
    let itags = policy::formats(formats, want);
    itags
        .iter()
        .find_map(|itag| {
            let f = audio_format(formats, *itag)?;
            if !policy::allowed(f) {
                return None;
            }
            log::info!(
                "{client_label}: {video_id} itag {itag} ({} kbps)",
                f["averageBitrate"]
                    .as_u64()
                    .or(f["bitrate"].as_u64())
                    .unwrap_or(0)
                    / 1000
            );
            Some(Stream {
                url: f["url"].as_str()?.to_owned(),
                size: f["contentLength"].as_str()?.parse().ok()?,
                duration_ms: f["approxDurationMs"]
                    .as_str()
                    .and_then(|d| d.parse().ok())
                    .unwrap_or(0),
                loudness_db: loudness(resp, f),
                opus: f["mimeType"].as_str()?.starts_with("audio/webm"),
                itag: *itag,
                bitrate: policy::bitrate(f),
                ttl,
                user_agent,
            })
        })
        .ok_or_else(|| anyhow::anyhow!("no audio stream in {client_label} player response"))
}

fn pick_video(
    resp: &Value,
    video_id: &str,
    want: Want,
    client_label: &str,
    user_agent: &'static str,
) -> anyhow::Result<VideoStream> {
    let formats = resp["streamingData"]["adaptiveFormats"]
        .as_array()
        .map(Vec::as_slice)
        .unwrap_or_default();
    let ttl = policy::authorize(resp, video_id)?;
    let itags = policy::video_formats(formats, want);
    itags
        .iter()
        .find_map(|itag| {
            let f = formats
                .iter()
                .find(|f| policy::number(&f["itag"]) == Some(*itag) && policy::allowed_video(f))?;
            Some(VideoStream {
                url: f["url"].as_str()?.to_owned(),
                size: policy::number(&f["contentLength"])?,
                duration_ms: policy::number(&f["approxDurationMs"]).unwrap_or(0),
                itag: *itag,
                bitrate: policy::bitrate(f),
                width: policy::number(&f["width"]).unwrap_or(0),
                height: policy::number(&f["height"]).unwrap_or(0),
                ttl,
                user_agent,
            })
        })
        .ok_or_else(|| anyhow::anyhow!("no H.264 video stream in {client_label} player response"))
}

struct Client {
    name: &'static str,
    id: &'static str,
    version: &'static str,
    ua: &'static str,
    model: &'static str,
    os: &'static str,
    os_version: &'static str,
}

const VISIONOS: Client = Client {
    name: "VISIONOS",
    id: "101",
    version: "1.02",
    ua: UA,
    model: "RealityDevice17,1",
    os: "visionOS",
    os_version: "26.5.23O471",
};

const IOS_PRODUCER: Client = Client {
    name: "IOS_PRODUCER",
    id: "92",
    version: "0.147.945",
    ua: IOS_PRODUCER_UA,
    model: "iPhone16,2",
    os: "iPhone",
    os_version: "18.3.2.22D82",
};

fn player_with(
    http: &Http,
    video_id: &str,
    visitor_data: &str,
    client: &Client,
) -> anyhow::Result<Value> {
    let body = json!({
        "context": {"client": {
            "clientName": client.name,
            "clientVersion": client.version,
            "deviceMake": "Apple",
            "deviceModel": client.model,
            "userAgent": client.ua,
            "osName": client.os,
            "osVersion": client.os_version,
            "hl": "en",
            "gl": "US",
            "visitorData": visitor_data,
        }},
        "videoId": video_id,
        "contentCheckOk": true,
        "racyCheckOk": true,
    });
    let resp = http
        .post("https://www.youtube.com/youtubei/v1/player?prettyPrint=false")
        .header("User-Agent", client.ua)
        .header("X-YouTube-Client-Name", client.id)
        .header("X-YouTube-Client-Version", client.version)
        .header("X-Goog-Visitor-Id", visitor_data)
        .header("Origin", "https://www.youtube.com")
        .json(&body)
        .send()?;
    let resp: Value =
        serde_json::from_slice(resp).map_err(|_| anyhow::anyhow!("Malformed player response"))?;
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
    Ok(resp)
}

/// The player's `playabilityStatus` when it won't play the video: `status` is
/// LOGIN_REQUIRED, UNPLAYABLE, ERROR and so on, `reason` the words it gives.
#[derive(Debug)]
pub struct Refused {
    pub status: String,
    pub reason: String,
}

impl std::fmt::Display for Refused {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "{}: {}", self.status, self.reason)
    }
}

impl std::error::Error for Refused {}
