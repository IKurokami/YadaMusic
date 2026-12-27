// SPDX-License-Identifier: GPL-3.0-only
// Standalone pixel oracle, following Aria src/wall/mod.rs (render_frame).
// Calls the upstream crate without the host DLL, C++ compositing or UI.
use osu_replay_render::{
    CLEAR, build_atlas_with_fonts, decode_image_file,
    draw::DrawList,
    game,
    render::Renderer,
    scene::{Assets, SceneState},
    skin,
};
use std::{env, fs, path::Path};

fn main() {
    let args: Vec<_> = env::args().collect();
    assert_eq!(
        args.len(),
        7,
        "map.osu background width height ms output.bgra"
    );
    let w: u32 = args[3].parse().unwrap();
    let h: u32 = args[4].parse().unwrap();
    let time: f64 = args[5].parse().unwrap();
    let mut game = game::load_autoplay(&args[1], 0, false, false).unwrap();
    let mut skin = skin::load_skin(None).unwrap();
    game::apply_skin_combo_colours(&mut game, &skin, false);
    let image = decode_image_file(Path::new(&args[2])).ok();
    let has_bg = image.is_some();
    let (atlas, fonts) = build_atlas_with_fonts(
        image,
        Some(w as f32 / h as f32),
        None,
        &mut skin,
        8192,
        None,
        None,
    );
    let mut renderer = Renderer::new(w, h, &atlas);
    let mut scene = SceneState::new(&game, w, h);
    scene.has_bg = has_bg;
    scene.bg_opacity = has_bg.then_some(0.7);
    scene.hud.visible = false;
    scene.show_cursor = false;
    scene.show_cursor_trail = false;
    scene.show_cursor_ripples = false;
    scene.break_lighten = false;
    scene.break_overlay = false;
    scene.letterbox_in_breaks = false;
    let snap = game::snapshot_at(&game, time);
    let assets = Assets {
        atlas: &atlas,
        bold: &fonts.bold,
        semibold: &fonts.semibold,
        regular: &fonts.regular,
        venera: &fonts.venera,
        light: &fonts.light,
        skin: &skin,
    };
    let mut list = DrawList::new();
    scene.build_frame(&game, &assets, &snap, &mut list);
    list.finish();
    let pixels = renderer.render(&list, CLEAR);
    let mut raw = Vec::new();
    for line in pixels.chunks_exact(renderer.padded_row as usize) {
        raw.extend_from_slice(&line[..4 * w as usize]);
    }
    assert_eq!(raw.len(), (w * h * 4) as usize);
    fs::write(&args[6], raw).unwrap();
}
