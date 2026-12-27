// SPDX-License-Identifier: GPL-3.0-only
// Narrow host ABI for Aria's pinned osu_replay_render. The library owns
// the entire osu!standard drawing pipeline, including its original shaders.
use osu_replay_render::{
    CLEAR, Fonts, build_atlas_with_fonts, decode_image_file,
    draw::{Atlas, DrawList},
    game,
    render::Renderer,
    scene::{Assets, SceneState},
    skin,
};
use std::{
    ffi::{CStr, c_char},
    panic::{AssertUnwindSafe, catch_unwind},
    path::Path,
    ptr,
};

pub struct Player {
    game: game::GameData,
    skin: skin::ResolvedSkin,
    fonts: Fonts,
    atlas: Atlas,
    list: DrawList,
    scene: SceneState,
    renderer: Renderer,
    width: u32,
    height: u32,
    previous: Option<f64>,
}

impl Player {
    fn open(chart: &str, background: &str, w: u32, h: u32) -> Result<Self, String> {
        let source = std::fs::read(chart).map_err(|e| e.to_string())?;
        let osu = String::from_utf8_lossy(&source);
        let mut game =
            game::load_autoplay_content(osu.trim_start_matches('\u{feff}'), 0, false, false)?;
        if game.objects.is_empty() {
            return Err("No objects".into());
        }
        let mut skin = skin::load_skin(None)?;
        game::apply_skin_combo_colours(&mut game, &skin, false);
        let bg = if background.is_empty() {
            None
        } else {
            decode_image_file(Path::new(background)).ok()
        };
        let has_bg = bg.is_some();
        let (mut atlas, fonts) = build_atlas_with_fonts(
            bg,
            Some(w as f32 / h as f32),
            None,
            &mut skin,
            8192,
            None,
            None,
        );
        let renderer = Renderer::new(w, h, &atlas);
        atlas.release_cpu_copy();
        let mut scene = SceneState::new(&game, w, h);
        scene.hud.visible = false;
        scene.show_cursor = false;
        scene.show_cursor_trail = false;
        scene.show_cursor_ripples = false;
        scene.hit_animations = true;
        scene.kiai_flash = false;
        scene.break_lighten = false;
        scene.break_overlay = false;
        scene.letterbox_in_breaks = false;
        scene.snaking_in = true;
        scene.snaking_out = true;
        scene.has_bg = has_bg;
        scene.bg_opacity = has_bg.then_some(0.7);
        Ok(Self {
            game,
            skin,
            fonts,
            atlas,
            list: DrawList::new(),
            scene,
            renderer,
            width: w,
            height: h,
            previous: None,
        })
    }
    fn frame(&mut self, ms: f64, output: &mut [u8]) {
        if self
            .previous
            .is_some_and(|last| ms < last || ms - last > 250.0)
        {
            self.scene.reset_animations();
        }
        self.previous = Some(ms);
        let snap = game::snapshot_at(&self.game, ms);
        let f = &self.fonts;
        let assets = Assets {
            atlas: &self.atlas,
            skin: &self.skin,
            bold: &f.bold,
            semibold: &f.semibold,
            regular: &f.regular,
            venera: &f.venera,
            light: &f.light,
        };
        self.list.clear();
        self.scene
            .build_frame(&self.game, &assets, &snap, &mut self.list);
        self.list.finish();
        let pixels = self.renderer.render(&self.list, CLEAR);
        let pitch = self.renderer.padded_row as usize;
        for (to, from) in output
            .chunks_exact_mut(self.width as usize * 4)
            .zip(pixels.chunks(pitch))
        {
            to.copy_from_slice(&from[..to.len()]);
        }
    }
}

// The C++ worker serialises these calls and keeps both strings alive for open.
// Do not unwind across the DLL boundary on adapter or shader compilation errors.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn pulse_create(
    chart: *const c_char,
    bg: *const c_char,
    w: u32,
    h: u32,
) -> *mut Player {
    if chart.is_null() || bg.is_null() || w == 0 || h == 0 || w > 8192 || h > 8192 {
        return ptr::null_mut();
    }
    catch_unwind(|| {
        let path = unsafe { CStr::from_ptr(chart) }.to_string_lossy();
        let image = unsafe { CStr::from_ptr(bg) }.to_string_lossy();
        match Player::open(&path, &image, w, h) {
            Ok(player) => Box::into_raw(Box::new(player)),
            Err(e) => {
                eprintln!("Pulse: {e}");
                ptr::null_mut()
            }
        }
    })
    .unwrap_or(ptr::null_mut())
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn pulse_frame(
    player: *mut Player,
    ms: f64,
    output: *mut u8,
    len: usize,
) -> bool {
    if player.is_null() || output.is_null() || !ms.is_finite() {
        return false;
    }
    let state = unsafe { &mut *player };
    if len != state.width as usize * state.height as usize * 4 {
        return false;
    }
    catch_unwind(AssertUnwindSafe(|| {
        state.frame(ms, unsafe { std::slice::from_raw_parts_mut(output, len) })
    }))
    .is_ok()
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn pulse_destroy(player: *mut Player) {
    if !player.is_null() {
        let _ = catch_unwind(AssertUnwindSafe(|| drop(unsafe { Box::from_raw(player) })));
    }
}
