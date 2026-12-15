// SPDX-License-Identifier: GPL-3.0-only
// Adapted from ytm-rs src/jsc.rs for synchronous host Http callbacks.
use crate::Http;
use anyhow::Result;
use rquickjs::{Context, Runtime, qjs};
use std::collections::HashMap;
use std::path::Path;
use std::sync::{LazyLock, Mutex};
use std::time::{Duration, Instant};

const LIB: &str = include_str!("../assets/ejs/yt.solver.lib.min.js");
const CORE: &str = include_str!("../assets/ejs/yt.solver.core.min.js");
const PLAYER_TTL: Duration = Duration::from_secs(3600);
const JS_LIMIT: Duration = Duration::from_secs(60);
const UA: &str = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/140.0.0.0 Safari/537.36";

#[derive(Clone)]
pub struct Player {
    pub id: String,
    pub sts: u32,
}

#[derive(Default)]
struct State {
    player: Option<(Player, Instant)>,
    failed: Option<Instant>,
    loaded: HashMap<String, Vec<u8>>,
}

static STATE: LazyLock<Mutex<State>> = LazyLock::new(Mutex::default);

pub fn prepare(http: &Http, dir: &Path) -> Result<Player> {
    {
        let state = STATE.lock().unwrap();
        if let Some((p, _)) = state.player.as_ref().filter(|(_, at)| at.elapsed() < PLAYER_TTL) {
            return Ok(p.clone());
        }
        if state
            .failed
            .is_some_and(|at| at.elapsed() < Duration::from_secs(600))
        {
            anyhow::bail!("the player couldn't be prepared a moment ago");
        }
    }

    let res = prepare_uncached(http, dir);
    let mut state = STATE.lock().unwrap();
    match &res {
        Ok(p) => state.player = Some((p.clone(), Instant::now())),
        Err(_) => state.failed = Some(Instant::now()),
    }
    res
}

fn prepare_uncached(http: &Http, dir: &Path) -> Result<Player> {
    let iframe_bytes = http
        .get("https://www.youtube.com/iframe_api")
        .header("User-Agent", UA)
        .send()?;
    let iframe = std::str::from_utf8(iframe_bytes)?;
    let id = player_id(iframe).ok_or_else(|| anyhow::anyhow!("no player version in iframe_api"))?;
    let ejs_dir = dir.join("ejs");
    let script = ejs_dir.join(format!("{id}.js"));
    let sts = match std::fs::read_to_string(ejs_dir.join(format!("{id}.sts")))
        .ok()
        .and_then(|s| s.trim().parse().ok())
    {
        Some(sts) if script.exists() => sts,
        _ => {
            let url = format!(
                "https://www.youtube.com/s/player/{id}/player_ias.vflset/en_US/base.js"
            );
            let base_bytes = http.get(url).header("User-Agent", UA).send()?;
            let base = std::str::from_utf8(base_bytes)?;
            let sts = signature_timestamp(base)
                .ok_or_else(|| anyhow::anyhow!("no signatureTimestamp in player {id}"))?;
            let pre = preprocess(base)?;
            if let Ok(old) = std::fs::read_dir(&ejs_dir) {
                for f in old.flatten() {
                    let _ = std::fs::remove_file(f.path());
                }
            }
            std::fs::create_dir_all(&ejs_dir)?;
            std::fs::write(&script, pre)?;
            std::fs::write(ejs_dir.join(format!("{id}.sts")), sts.to_string())?;
            sts
        }
    };
    Ok(Player { id, sts })
}

pub fn solve(
    dir: &Path,
    player: &Player,
    n: Option<&str>,
    sig: Option<&str>,
) -> Result<(Option<String>, Option<String>)> {
    if n.is_none() && sig.is_none() {
        return Ok((None, None));
    }
    let ejs_dir = dir.join("ejs");
    let path = ejs_dir.join(format!("{}.js", player.id));
    let cached = path.with_extension("qbc");

    let bytecode = {
        let mut state = STATE.lock().unwrap();
        if let Some(bc) = state.loaded.get(&player.id) {
            bc.clone()
        } else {
            let bc = match std::fs::read(&cached) {
                Ok(bc) => bc,
                Err(_) => {
                    let pre = std::fs::read_to_string(&path)?;
                    let bc = compile(&pre)?;
                    let _ = std::fs::write(&cached, &bc);
                    bc
                }
            };
            state.loaded.clear();
            state.loaded.insert(player.id.clone(), bc.clone());
            bc
        }
    };

    let rt = Runtime::new()?;
    rt.set_max_stack_size(64 << 20);
    watchdog(&rt);
    let ctx = Context::full(&rt)?;
    if let Err(e) = ctx.with(|ctx| run_bytecode(&ctx, &bytecode)) {
        // Cached bytecode might be from a different QuickJS version; recompile once.
        let pre = std::fs::read_to_string(&path)?;
        let fresh = compile(&pre)?;
        let _ = std::fs::write(&cached, &fresh);
        if let Ok(mut state) = STATE.lock() {
            state.loaded.insert(player.id.clone(), fresh.clone());
        }
        ctx.with(|ctx| run_bytecode(&ctx, &fresh))
            .map_err(|_| e)?;
    }

    ctx.with(|ctx| {
        let run = |kind: &str, input: Option<&str>| -> Result<Option<String>> {
            let Some(input) = input else { return Ok(None) };
            let src = format!("_r.{kind}({})", serde_json::to_string(&input)?);
            let out: String = ctx.eval(src).map_err(|e| js_err(&ctx, e))?;
            Ok(Some(out))
        };
        Ok((run("n", n)?, run("sig", sig)?))
    })
}

fn js_err(ctx: &rquickjs::Ctx, e: rquickjs::Error) -> anyhow::Error {
    if matches!(e, rquickjs::Error::Exception) {
        let ex = ctx.catch();
        let msg = ex
            .as_exception()
            .map(|x| x.to_string())
            .or_else(|| ex.as_string().and_then(|s| s.to_string().ok()));
        anyhow::anyhow!("js: {}", msg.unwrap_or_else(|| "exception".into()))
    } else {
        anyhow::anyhow!("js: {e}")
    }
}

fn watchdog(rt: &Runtime) {
    let deadline = Instant::now() + JS_LIMIT;
    rt.set_interrupt_handler(Some(Box::new(move || Instant::now() >= deadline)));
}

fn preprocess(base: &str) -> Result<String> {
    let rt = Runtime::new()?;
    rt.set_max_stack_size(64 << 20);
    watchdog(&rt);
    let ctx = Context::full(&rt)?;
    ctx.with(|ctx| {
        let input = serde_json::json!({
            "type": "player",
            "player": base,
            "output_preprocessed": true,
            "requests": []
        });
        let src = format!(
            "{LIB}\nObject.assign(globalThis, lib);\n{CORE}\nJSON.stringify(jsc({input}))"
        );
        let out: String = ctx.eval(src).map_err(|e| js_err(&ctx, e))?;
        let v: serde_json::Value = serde_json::from_str(&out)?;
        v["preprocessed_player"]
            .as_str()
            .map(str::to_owned)
            .ok_or_else(|| anyhow::anyhow!("solver returned no player: {out:.200}"))
    })
}

fn compile(pre: &str) -> Result<Vec<u8>> {
    let rt = Runtime::new()?;
    rt.set_max_stack_size(64 << 20);
    watchdog(&rt);
    let ctx = Context::full(&rt)?;
    let src = format!("var _r = {{n: null, sig: null}};\n(function (_result) {{\n{pre}\n}})(_r);\n\0");
    ctx.with(|ctx| unsafe {
        let c = ctx.as_raw().as_ptr();
        let flags = (qjs::JS_EVAL_TYPE_GLOBAL | qjs::JS_EVAL_FLAG_COMPILE_ONLY) as i32;
        let f = qjs::JS_Eval(
            c,
            src.as_ptr().cast(),
            (src.len() - 1) as _,
            c"solver.js".as_ptr(),
            flags,
        );
        if qjs::JS_IsException(f) {
            return Err(js_err(&ctx, rquickjs::Error::Exception));
        }
        let mut len = 0;
        let flags = (qjs::JS_WRITE_OBJ_BYTECODE
            | qjs::JS_WRITE_OBJ_STRIP_SOURCE
            | qjs::JS_WRITE_OBJ_STRIP_DEBUG) as i32;
        let buf = qjs::JS_WriteObject(c, &mut len, f, flags);
        qjs::JS_FreeValue(c, f);
        anyhow::ensure!(!buf.is_null(), "js: couldn't write bytecode");
        let out = std::slice::from_raw_parts(buf, len as usize).to_vec();
        qjs::js_free(c, buf.cast());
        Ok(out)
    })
}

fn run_bytecode(ctx: &rquickjs::Ctx, bc: &[u8]) -> Result<()> {
    unsafe {
        let c = ctx.as_raw().as_ptr();
        let f = qjs::JS_ReadObject(
            c,
            bc.as_ptr(),
            bc.len() as _,
            qjs::JS_READ_OBJ_BYTECODE as i32,
        );
        if qjs::JS_IsException(f) {
            return Err(js_err(ctx, rquickjs::Error::Exception));
        }
        let r = qjs::JS_EvalFunction(c, f);
        if qjs::JS_IsException(r) {
            return Err(js_err(ctx, rquickjs::Error::Exception));
        }
        qjs::JS_FreeValue(c, r);
    }
    Ok(())
}

fn player_id(iframe: &str) -> Option<String> {
    iframe.match_indices("player").find_map(|(i, _)| {
        let rest = iframe[i + 6..].trim_start_matches(['\\', '/']);
        let id = rest.get(..8)?;
        (id.bytes().all(|b| b.is_ascii_hexdigit()) && rest[8..].starts_with(['\\', '/']))
            .then(|| id.to_owned())
    })
}

fn signature_timestamp(base: &str) -> Option<u32> {
    ["signatureTimestamp", "sts"].iter().find_map(|key| {
        base.match_indices(key).find_map(|(i, _)| {
            let rest = base[i + key.len()..].trim_start().strip_prefix(':')?.trim_start();
            let digits: String = rest.chars().take_while(char::is_ascii_digit).collect();
            (digits.len() == 5).then(|| digits.parse().ok()).flatten()
        })
    })
}
