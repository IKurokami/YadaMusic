// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_horror1
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_horror1(V root){
    V v_E = root[L"E"_k];
    V v_P = L"horror"_v;
    V v_TAGS = list({L"horror"_v});
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, assign({record({{L"set"_k, L"horror"_v}}), v_def}), v_P});
    });
    V v_U = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_isPort = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return V(v_env[L"H"_k] > (v_env[L"W"_k] * V(1.08)));
    });
    V v_strip = formula([=](Arguments args4) mutable -> V {
        V v_t = args4[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_hasLatin = formula([=](Arguments args5) mutable -> V {
        V v_t = args5[0];
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_t});
    });
    V v_flat = formula([=](Arguments args6) mutable -> V {
        V v_t = args6[0];
        return (v_hasLatin({v_t}) ? string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}) : v_strip({v_t}));
    });
    V v_fontsOf = formula([=](Arguments args7) mutable -> V {
        V v_st = args7[0];
        V v_roles = args7[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_bodyF = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_monoF = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_handOf = formula([=](Arguments args10) mutable -> V {
        V v_rng = args10[0];
        V v_st = args10[1];
        return (([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.75)}) : t;})(root[L"FONTS"_k][L"klee"_k]) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v})})}));
    });
    V v_tin = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_d = fallback(args11[1], V(0));
        V v_len = fallback(args11[2], V(0.4));
        V v_ease = fallback(args11[3], v_E[L"outCubic"_k]);
        return v_ease({root[L"clamp"_k]({((v_env[L"lt"_k] - v_d) / maximum({V(0.01), v_len}))})});
    });
    V v_tout = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_box = formula([=](Arguments args13) mutable -> V {
        V v_x0 = args13[0];
        V v_y0 = args13[1];
        V v_x1 = args13[2];
        V v_y1 = args13[3];
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"boxes"_k, list({})}});
    });
    V v_UB = root[L"unionBB"_k];
    V v_pad2 = formula([=](Arguments args14) mutable -> V {
        V v_n = args14[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_miAt = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        V v_t = args15[1];
        return (maximum({V(0), v_t}) / maximum({V(0.005), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])}));
    });
    V v_isDark = formula([=](Arguments args16) mutable -> V {
        V v_c = args16[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_lightOf = formula([=](Arguments args17) mutable -> V {
        V v_sc = args17[0];
        return (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > root[L"lum"_k]({v_sc[L"bg"_k]})) ? v_sc[L"fg"_k] : v_sc[L"bg"_k]);
    });
    V v_darkOf = formula([=](Arguments args18) mutable -> V {
        V v_sc = args18[0];
        return (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > root[L"lum"_k]({v_sc[L"bg"_k]})) ? v_sc[L"bg"_k] : v_sc[L"fg"_k]);
    });
    V v_nightC = formula([=](Arguments args19) mutable -> V {
        V v_sc = args19[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_isDark({v_sc[L"bg"_k]}) ? V(0.72) : V(0.9))});
    });
    V v_onCol = formula([=](Arguments args20) mutable -> V {
        V v_sc = args20[0];
        V v_fill = args20[1];
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry21 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"sub"_k], v_sc[L"accent"_k]});
        for(V entry21 : sourceentry21.each()){
            verifyBudget();
            V v_c = entry21;
            if(([&](V t)->V{return bool(t) ? t : V(v_c == v_fill);})(V(!v_c))){
                continue;
            }
            V v_k = root[L"contrast"_k]({v_c, v_fill});
            if(V(v_k > v_bv)){
                (v_bv = v_k);
                (v_best = v_c);
            }
        }
        return (V(v_bv >= V(2.6)) ? v_best : (V(root[L"lum"_k]({v_fill}) > V(0.5)) ? L"#111111"_v : L"#FFFFFF"_v));
    });
    V v_redOn = formula([=](Arguments args22) mutable -> V {
        V v_sc = args22[0];
        V v_fill = args22[1];
        return root[L"fitContrast"_k]({v_sc[L"accent"_k], v_fill, V(2.4)});
    });
    V v_fakeDate = formula([=](Arguments args23) mutable -> V {
        V v_seed = args23[0];
        V v_sep = fallback(args23[1], L"/"_v);
        V v_y = (V(1987) + (root[L"h"_k]({v_seed, V(1)}) % V(19)));
        V v_m = (V(1) + (root[L"h"_k]({v_seed, V(2)}) % V(12)));
        V v_d = (V(1) + (root[L"h"_k]({v_seed, V(3)}) % V(28)));
        return (L""_v + string(v_y) + string(v_sep) + string(v_pad2({v_m})) + string(v_sep) + string(v_pad2({v_d})));
    });
    V v_fakeTime = formula([=](Arguments args24) mutable -> V {
        V v_seed = args24[0];
        V v_t = args24[1];
        V v_s0 = (((V(2) * V(3600)) + (root[L"h"_k]({v_seed, V(4)}) % V(7200))) + V(std::floor((maximum({V(0), v_t})).number())));
        return (L""_v + string(v_pad2({(V(std::floor(((v_s0 / V(3600))).number())) % V(24))})) + L":"_v + string(v_pad2({(V(std::floor(((v_s0 / V(60))).number())) % V(60))})) + L":"_v + string(v_pad2({(v_s0 % V(60))})));
    });
    V v_slots = formula([=](Arguments args25) mutable -> V {
        V v_it = args25[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry26 = v_lay;
        for(V entry26 : sourceentry26.each()){
            verifyBudget();
            V v_g = entry26;
            if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                continue;
            }
            v_out.invoke(L"push"_k, {record({{L"ch"_k, v_g[L"ch"_k]}, {L"x"_k, (v_it[L"x"_k] + (v_g[L"x"_k] * v_sx))}, {L"y"_k, (v_it[L"y"_k] + (v_g[L"y"_k] * v_sy))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}, {L"li"_k, v_g[L"li"_k]}})});
        }
        return v_out;
    });
    V v_veilHole = formula([=](Arguments args27) mutable -> V {
        V v_env = args27[0];
        V v_cx = args27[1];
        V v_cy = args27[2];
        V v_R = args27[3];
        V v_a = args27[4];
        V v_col = args27[5];
        V v_inner = fallback(args27[6], V(0.35));
        V v_ry = fallback(args27[7], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.002));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        V v_W = v_env[L"W"_k];
        V v_H = v_env[L"H"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
        v_ctx.invoke(L"scale"_k, {V(1), v_ry});
        V v_g = v_ctx.invoke(L"createRadialGradient"_k, {V(0), V(0), maximum({V(0.1), (v_R * v_inner)}), V(0), V(0), maximum({V(1), v_R})});
        v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, V(0)})});
        v_g.invoke(L"addColorStop"_k, {V(0.55), root[L"rgba"_k]({v_col, (V(0.3) * v_a).invoke(L"toFixed"_k, {V(3)})})});
        v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, v_a.invoke(L"toFixed"_k, {V(3)})})});
        (v_ctx.at(L"fillStyle"_k) = v_g);
        v_ctx.invoke(L"fillRect"_k, {(((-v_W) * V(2)) - v_cx), ((-((v_H * V(2)) + v_cy)) / v_ry), (v_W * V(5)), ((v_H * V(5)) / v_ry)});
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    V v_NOISE = list({});
    V v_noiseCv = formula([=](Arguments args28) mutable -> V {
        V v_k = args28[0];
        (v_k = (((v_k % V(4)) + V(4)) % V(4)));
        if(v_NOISE[v_k]){
            return v_NOISE[v_k];
        }
        V v_w = V(96);
        V v_h = V(72);
        V v_c = makeCanvas();
        (v_c.at(L"width"_k) = v_w);
        (v_c.at(L"height"_k) = v_h);
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        V v_id = v_x.invoke(L"createImageData"_k, {v_w, v_h});
        for(V v_i = V(0); V(v_i < (v_w * v_h)); (v_i++)){
            verifyBudget();
            V v_v = (V(std::pow((root[L"r"_k]({v_i, v_k, V(4411)})).number(), (V(1.4)).number())) * V(255));
            (v_id[L"data"_k].at((v_i * V(4))) = (v_id[L"data"_k].at(((v_i * V(4)) + V(1))) = (v_id[L"data"_k].at(((v_i * V(4)) + V(2))) = v_v)));
            (v_id[L"data"_k].at(((v_i * V(4)) + V(3))) = V(255));
        }
        v_x.invoke(L"putImageData"_k, {v_id, V(0), V(0)});
        (v_NOISE.at(v_k) = v_c);
        return v_c;
    });
    V v_drawNoise = formula([=](Arguments args29) mutable -> V {
        V v_env = args29[0];
        V v_x = args29[1];
        V v_y = args29[2];
        V v_w = args29[3];
        V v_h = args29[4];
        V v_a = args29[5];
        V v_step = args29[6];
        V v_seed = args29[7];
        if(([&](V t)->V{return bool(t) ? t : V(v_h < V(1));})(([&](V t)->V{return bool(t) ? t : V(v_w < V(1));})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(v_env[L"pass"_k] != L"main"_v))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        V v_N = v_noiseCv({(v_step + v_seed)});
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
        V v_sx = V(std::floor(((root[L"r"_k]({v_seed, v_step, V(1)}) * V(32))).number()));
        V v_sy = V(std::floor(((root[L"r"_k]({v_seed, v_step, V(2)}) * V(24))).number()));
        v_ctx.invoke(L"drawImage"_k, {v_N, v_sx, v_sy, (v_N[L"width"_k] - v_sx), (v_N[L"height"_k] - v_sy), v_x, v_y, v_w, v_h});
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    V v_shaky = formula([=](Arguments args30) mutable -> V {
        V v_env = args30[0];
        V v_pts = args30[1];
        V v_col = args30[2];
        V v_lw = args30[3];
        V v_a = args30[4];
        V v_seed = args30[5];
        V v_amp = args30[6];
        V v_out = v_pts.invoke(L"map"_k, {formula([&](Arguments args31) mutable -> V {
            V v_p = args31[0];
            V v_i = args31[1];
            return list({(v_p[V(0)] + (root[L"rs"_k]({v_seed, v_i, V(1)}) * v_amp)), (v_p[V(1)] + (root[L"rs"_k]({v_seed, v_i, V(2)}) * v_amp))});
        })});
        v_env.invoke(L"line"_k, {v_out, v_col, v_lw, v_a, V(false)});
        return {};
    });
    v_reg({L"hrFlashlight"_v, record({
        {L"name"_k, L"懐中電灯"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"circle"_v},
        {L"fits"_k, formula([=](Arguments args32) mutable -> V {
            V v_n = args32[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args33) mutable -> V {
            V v_rng = args33[0];
            V v_cut = args33[1];
            V v_st = args33[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, (v_rng.invoke(L"chance"_k, {V(0.6)}) ? list({L"serif"_v, L"display"_v}) : list({L"display"_v}))})})}, {L"path"_k, v_rng.invoke(L"pick"_k, {list({L"read"_v, L"read"_v, L"search"_v})})}, {L"rk"_k, v_rng.invoke(L"range"_k, {V(0.85), V(1.1)})}, {L"dark"_k, v_rng.invoke(L"range"_k, {V(0.9), V(0.96)})}, {L"dust"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"sx"_k, v_rng.invoke(L"range"_k, {(-V(0.3)), V(0.3)})}, {L"sy"_k, v_rng.invoke(L"range"_k, {(-V(0.3)), V(0.3)})}});
        })},
        {L"render"_k, formula([=](Arguments args34) mutable -> V {
            V v_env = args34[0];
            V item35 = v_env;
            V v_W = item35[L"W"_k];
            V v_H = item35[L"H"_k];
            V v_sc = item35[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_isPort({v_env}) ? V(5) : V(10))});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * V(0.42)), record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.25)}})}), (v_H * V(0.24))});
            V v_it = record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.06)}, {L"lead"_k, V(1.25)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_sl = v_slots({assign({record(), v_it})});
            V v_m = root[L"measure"_k]({v_it});
            V v_R0 = maximum({((v_size * V(0.9)) * v_Pm[L"rk"_k]), (v_U({v_env}) * V(0.1))});
            V v_Rall = ((V(std::hypot((v_m[L"w"_k]).number(), (v_m[L"h"_k]).number())) * V(0.55)) + (v_size * V(0.5)));
            V v_dur = v_cut[L"dur"_k];
            V v_t0 = (V(v_Pm[L"path"_k] == L"search"_v) ? (v_dur * V(0.22)) : V(0.1));
            V v_t1 = (v_dur * V(0.72));
            V v_u = root[L"clamp"_k]({((v_lt - v_t0) / maximum({V(0.2), (v_t1 - v_t0)}))});
            V v_bx;
            V v_by;
            if(V(!v_sl[L"length"_k])){
                (v_bx = (v_W / V(2)));
                (v_by = (v_H / V(2)));
            }else{
                V v_f = (v_u * (v_sl[L"length"_k] - V(1)));
                V v_i = minimum({(v_sl[L"length"_k] - V(2)), V(std::floor((v_f).number()))});
                V v_k = v_E[L"inOutSine"_k]({(v_f - maximum({V(0), v_i}))});
                V v_a = v_sl[maximum({V(0), v_i})];
                V v_b = v_sl[minimum({(v_sl[L"length"_k] - V(1)), (v_i + V(1))})];
                (v_bx = (V(v_sl[L"length"_k] == V(1)) ? v_a[L"x"_k] : root[L"lerp"_k]({v_a[L"x"_k], v_b[L"x"_k], v_k})));
                (v_by = (V(v_sl[L"length"_k] == V(1)) ? v_a[L"y"_k] : root[L"lerp"_k]({v_a[L"y"_k], v_b[L"y"_k], v_k})));
            }
            if(([&](V t)->V{return bool(t) ? V(v_lt < v_t0) : t;})(V(v_Pm[L"path"_k] == L"search"_v))){
                V v_q = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_lt / v_t0)})});
                V v_sx = ((v_W * (V(0.5) + v_Pm[L"sx"_k])) + ((root[L"noise1"_k]({(v_lt * V(1.3)), v_s}) * v_W) * V(0.25)));
                V v_sy = ((v_H * (V(0.5) + v_Pm[L"sy"_k])) + ((root[L"noise1"_k]({(v_lt * V(1.1)), (v_s + V(3))}) * v_H) * V(0.2)));
                (v_bx = root[L"lerp"_k]({v_sx, v_bx, (v_q * v_q)}));
                (v_by = root[L"lerp"_k]({v_sy, v_by, (v_q * v_q)}));
            }
            V v_tr = v_env[L"ltb"_k];
            (v_bx += ((((root[L"noise1"_k]({(v_tr * V(2.2)), (v_s + V(5))}) * V(0.7)) + (root[L"noise1"_k]({(v_tr * V(7)), (v_s + V(6))}) * V(0.3))) * v_size) * V(0.18)));
            (v_by += ((((root[L"noise1"_k]({(v_tr * V(1.9)), (v_s + V(7))}) * V(0.7)) + (root[L"noise1"_k]({(v_tr * V(6.3)), (v_s + V(8))}) * V(0.3))) * v_size) * V(0.14)));
            V v_open = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - v_t1) / V(0.7))})});
            (v_bx = root[L"lerp"_k]({v_bx, (v_W / V(2)), v_open}));
            (v_by = root[L"lerp"_k]({v_by, (v_H / V(2)), v_open}));
            V v_R = (root[L"lerp"_k]({v_R0, maximum({v_R0, v_Rall}), v_open}) * (V(0.3) + (V(0.7) * v_tin({v_env, V(0), V(0.35)}))));
            V v_dip = (V(root[L"r"_k]({v_s, v_env[L"step"_k], V(31)}) < V(0.05)) ? V(0.55) : V(1));
            V v_dark = ((v_Pm[L"dark"_k] * v_tin({v_env, V(0), V(0.25)})) * (V(1) - (v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * V(0.6))));
            v_veilHole({v_env, v_bx, v_by, (v_R * v_dip), v_dark, v_nightC({v_sc}), V(0.32), V(0.86)});
            if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(v_Pm[L"dust"_k])){
                for(V v_k = V(0); V(v_k < V(14)); (v_k++)){
                    verifyBudget();
                    V v_ph = (root[L"r"_k]({v_s, v_k, V(41)}) * V(10));
                    V v_px = (v_bx + ((root[L"noise1"_k]({((v_tr * V(0.3)) + v_ph), (v_s + v_k)}) * v_R) * V(0.8)));
                    V v_py = (v_by + ((root[L"noise1"_k]({(((v_tr * V(0.25)) + v_ph) + V(4)), ((v_s + v_k) + V(50))}) * v_R) * V(0.7)));
                    V v_r = (v_U({v_env}) * root[L"rr"_k]({V(0.0012), V(0.003), v_s, v_k, V(42)}));
                    v_env.invoke(L"circle"_k, {v_px, v_py, v_r, v_sc[L"fg"_k], V(nullptr), V(0), ((V(0.35) * v_dark) * (V(0.5) + (V(0.5) * V(std::sin((((v_tr * V(2)) + v_ph)).number()))))), V(false)});
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"hrDoorGap"_v, record({
        {L"name"_k, L"扉の隙間"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v})})},
        {L"w"_k, V(0.9)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"vcols"_v},
        {L"fits"_k, formula([=](Arguments args36) mutable -> V {
            V v_n = args36[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args37) mutable -> V {
            V v_rng = args37[0];
            V v_cut = args37[1];
            V v_st = args37[2];
            V v_n = root[L"glyphCount"_k]({v_cut[L"text"_k]});
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"vert"_k, ([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.75)}) : t;})(([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_cut[L"text"_k]})) : t;})(V(v_n <= V(7))))}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"pause"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.26)})}, {L"wedge"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args38) mutable -> V {
            V v_env = args38[0];
            V item39 = v_env;
            V v_W = item39[L"W"_k];
            V v_H = item39[L"H"_k];
            V v_sc = item39[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_ctx = v_env[L"ctx"_k];
            V v_vert = V(!V(!v_Pm[L"vert"_k]));
            V v_text = (v_vert ? v_strip({v_cut[L"text"_k]}) : root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_isPort({v_env}) ? V(5) : V(11))}));
            V v_o = record({{L"track"_k, V(0.08)}, {L"lead"_k, V(1.2)}, {L"vertical"_k, v_vert}});
            V v_size = (v_vert ? minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.3)), (v_H * V(0.74)), v_o}), (v_W * V(0.2)), (v_H * V(0.2))}) : minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.78)), (v_H * V(0.36)), v_o}), (v_H * V(0.2))}));
            V v_it = assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_m = root[L"measure"_k]({v_it});
            V v_full = ((v_vert ? v_m[L"w"_k] : v_m[L"h"_k]) + (v_size * V(0.9)));
            V v_d = v_cut[L"dur"_k];
            V v_a1 = root[L"clamp"_k]({(v_lt / V(0.5))});
            V v_a2 = root[L"clamp"_k]({((v_lt - maximum({V(0.35), (v_d * v_Pm[L"pause"_k])})) / V(0.6))});
            V v_open = ((V(0.18) * v_E[L"outCubic"_k]({v_a1})) + (V(0.82) * v_E[L"inOutCubic"_k]({v_a2})));
            (v_open += ((root[L"rs"_k]({v_s, v_env[L"step"_k], V(11)}) * V(0.015)) * (([&](V t)->V{return bool(t) ? V(v_a2 < V(1)) : t;})(V(v_a2 > V(0))) ? V(1) : V(0))));
            (v_open *= (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            V v_g = maximum({V(0), (v_full * v_open)});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return v_bb;
            }
            V v_dk = v_nightC({v_sc});
            V v_L = v_lightOf({v_sc});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.97) * v_tin({v_env, V(0), V(0.2)})));
            (v_ctx.at(L"fillStyle"_k) = v_dk);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(-v_W), (-v_H), (v_W * V(3)), (v_H * V(3))});
            if(v_vert){
                V v_h = (v_m[L"h"_k] + (v_size * V(1.6)));
                v_ctx.invoke(L"rect"_k, {(v_cx - (v_g / V(2))), (v_cy - (v_h / V(2))), v_g, v_h});
            }else{
                V v_w = (v_m[L"w"_k] + (v_size * V(1.6)));
                v_ctx.invoke(L"rect"_k, {(v_cx - (v_w / V(2))), (v_cy - (v_g / V(2))), v_w, v_g});
            }
            v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
            v_ctx.invoke(L"restore"_k);
            if(V(v_g > V(1))){
                V v_rimA = (V(0.55) * minimum({V(1), (v_g / (v_size * V(0.3)))}));
                if(v_vert){
                    V v_h = (v_m[L"h"_k] + (v_size * V(1.6)));
                    V v_y0 = (v_cy - (v_h / V(2)));
                    V v_y1 = (v_cy + (v_h / V(2)));
                    v_env.invoke(L"line"_k, {list({list({(v_cx - (v_g / V(2))), v_y0}), list({(v_cx - (v_g / V(2))), v_y1})}), v_L, maximum({V(1), (v_size * V(0.02))}), v_rimA, V(false)});
                    v_env.invoke(L"line"_k, {list({list({(v_cx + (v_g / V(2))), v_y0}), list({(v_cx + (v_g / V(2))), v_y1})}), v_L, maximum({V(1), (v_size * V(0.02))}), (v_rimA * V(0.6)), V(false)});
                    if(v_Pm[L"wedge"_k]){
                        v_env.invoke(L"poly"_k, {list({list({(v_cx - (v_g / V(2))), v_y1}), list({(v_cx + (v_g / V(2))), v_y1}), list({((v_cx + (v_g * V(2.4))) + ((v_W * V(0.08)) * v_Pm[L"side"_k])), (v_H * V(1.05))}), list({((v_cx - (v_g * V(1.6))) + ((v_W * V(0.08)) * v_Pm[L"side"_k])), (v_H * V(1.05))})}), v_L, (V(0.07) * minimum({V(1), (v_g / v_size)})), V(false)});
                    }
                }else{
                    V v_w = (v_m[L"w"_k] + (v_size * V(1.6)));
                    V v_x0 = (v_cx - (v_w / V(2)));
                    V v_x1 = (v_cx + (v_w / V(2)));
                    v_env.invoke(L"line"_k, {list({list({v_x0, (v_cy - (v_g / V(2)))}), list({v_x1, (v_cy - (v_g / V(2)))})}), v_L, maximum({V(1), (v_size * V(0.02))}), (v_rimA * V(0.6)), V(false)});
                    v_env.invoke(L"line"_k, {list({list({v_x0, (v_cy + (v_g / V(2)))}), list({v_x1, (v_cy + (v_g / V(2)))})}), v_L, maximum({V(1), (v_size * V(0.02))}), v_rimA, V(false)});
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"hrWallScrawl"_v, record({
        {L"name"_k, L"壁の落書き"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.9)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"tile"_v},
        {L"fits"_k, formula([=](Arguments args40) mutable -> V {
            V v_n = args40[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args41) mutable -> V {
            V v_rng = args41[0];
            V v_cut = args41[1];
            V v_st = args41[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"hand"_k, v_handOf({v_rng, v_st})}, {L"rows"_k, v_rng.invoke(L"int"_k, {V(7), V(10)})}, {L"mainHand"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"red"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.16)})}, {L"rise"_k, v_rng.invoke(L"range"_k, {V(0.55), V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args42) mutable -> V {
            V v_env = args42[0];
            V item43 = v_env;
            V v_W = item43[L"W"_k];
            V v_H = item43[L"H"_k];
            V v_sc = item43[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_unit = v_flat({v_cut[L"text"_k]});
            V v_mainFont = (v_Pm[L"mainHand"_k] ? v_Pm[L"hand"_k] : v_Pm[L"font"_k]);
            V v_mt = root[L"splitLines"_k]({v_unit, (v_isPort({v_env}) ? V(5) : V(10))});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_mainFont, (v_W * V(0.8)), (v_H * V(0.3)), record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.1)}})}), (v_H * V(0.2))});
            V v_mm = root[L"measure"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_mainFont}, {L"size"_k, v_size}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.1)}})});
            V v_clear = record({{L"x0"_k, (((v_W / V(2)) - (v_mm[L"w"_k] / V(2))) - (v_size * V(0.4)))}, {L"x1"_k, (((v_W / V(2)) + (v_mm[L"w"_k] / V(2))) + (v_size * V(0.4)))}, {L"y0"_k, (((v_H / V(2)) - (v_mm[L"h"_k] / V(2))) - (v_size * V(0.35)))}, {L"y1"_k, (((v_H / V(2)) + (v_mm[L"h"_k] / V(2))) + (v_size * V(0.35)))}});
            V v_rows = v_Pm[L"rows"_k];
            V v_rh = (v_H / v_rows);
            V v_fs = (v_rh * V(0.58));
            V v_cw = root[L"measure"_k]({record({{L"text"_k, v_unit}, {L"font"_k, v_Pm[L"hand"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.02)}})})[L"w"_k];
            V v_slotsL = list({});
            V v_gN = maximum({V(1), root[L"glyphCount"_k]({v_unit})});
            for(V v_r = V(0); ([&](V t)->V{return bool(t) ? V(v_slotsL[L"length"_k] < V(240)) : t;})(V(v_r < v_rows)); (v_r++)){
                verifyBudget();
                V v_y = (((v_r + V(0.5)) * v_rh) + ((root[L"rs"_k]({v_s, v_r, V(1)}) * v_rh) * V(0.12)));
                V v_x = ((v_W * V(0.03)) + ((root[L"r"_k]({v_s, v_r, V(2)}) * v_fs) * V(2)));
                for(V v_k = V(0); ([&](V t)->V{return bool(t) ? V(v_x < (v_W * V(0.97))) : t;})(V(v_k < V(16))); (v_k++)){
                    verifyBudget();
                    V v_sz = (v_fs * root[L"rr"_k]({V(0.75), V(1.3), v_s, v_r, v_k, V(3)}));
                    V v_w = ((v_cw * v_sz) / v_fs);
                    V v_cxk = (v_x + (v_w / V(2)));
                    if(([&](V t)->V{return bool(t) ? V((v_x + v_w) < (v_W * V(1.02))) : t;})(V(!([&](V t)->V{return bool(t) ? V(v_x < v_clear[L"x1"_k]) : t;})(([&](V t)->V{return bool(t) ? V((v_x + v_w) > v_clear[L"x0"_k]) : t;})(([&](V t)->V{return bool(t) ? V((v_y - (v_sz * V(0.6))) < v_clear[L"y1"_k]) : t;})(V((v_y + (v_sz * V(0.6))) > v_clear[L"y0"_k]))))))){
                        v_slotsL.invoke(L"push"_k, {record({{L"x"_k, v_cxk}, {L"y"_k, v_y}, {L"sz"_k, v_sz}, {L"r"_k, v_r}, {L"k"_k, v_k}})});
                    }
                    (v_x += (v_w + (v_fs * root[L"rr"_k]({V(0.4), V(1.4), v_s, v_r, v_k, V(4)}))));
                }
            }
            V v_lim = maximum({V(8), minimum({V(64), V(std::floor(((V(420) / v_gN)).number()))})});
            if(V(v_slotsL[L"length"_k] > v_lim)){
                V v_st2 = (v_slotsL[L"length"_k] / v_lim);
                (v_slotsL = from(record({{L"length"_k, v_lim}}), formula([=](Arguments args44) mutable -> V {
                    V v__ = args44[0];
                    V v_i = args44[1];
                    return v_slotsL[V(std::floor(((v_i * v_st2)).number()))];
                })));
            }
            V v_K = v_slotsL[L"length"_k];
            V v_T = maximum({V(0.6), (v_cut[L"dur"_k] * v_Pm[L"rise"_k])});
            V v_out = v_tout({v_env});
            V v_glyphBudget = V(420);
            for(V v_q = V(0); V(v_q < v_K); (v_q++)){
                verifyBudget();
                V v_S = v_slotsL[v_q];
                V v_ta = (v_T * V(std::pow(((v_q / maximum({V(1), v_K}))).number(), (V(0.62)).number())));
                V v_e = root[L"clamp"_k]({((v_env[L"ltb"_k] - v_ta) / V(0.3))});
                if(V(v_e <= V(0))){
                    break;
                }
                if(V((v_glyphBudget -= v_gN) < V(0))){
                    break;
                }
                V v_shown = V(std::ceil(((v_e * v_gN)).number()));
                V v_seed = root[L"h"_k]({v_s, v_q, V(9)});
                V v_red = V(root[L"r"_k]({v_seed, V(5)}) < v_Pm[L"red"_k]);
                v_env.invoke(L"draw"_k, {record({
                    {L"text"_k, v_unit},
                    {L"font"_k, v_Pm[L"hand"_k]},
                    {L"size"_k, v_S[L"sz"_k]},
                    {L"x"_k, v_S[L"x"_k]},
                    {L"y"_k, v_S[L"y"_k]},
                    {L"track"_k, V(0.02)},
                    {L"rot"_k, (root[L"rs"_k]({v_seed, V(6)}) * V(5))},
                    {L"color"_k, (v_red ? v_sc[L"accent"_k] : v_sc[L"sub"_k])},
                    {L"alpha"_k, ((v_red ? V(0.7) : V(0.42)) * v_out)},
                    {L"ghost"_k, V(false)},
                    {L"charFn"_k, formula([=](Arguments args45) mutable -> V {
                        V v_i = args45[0];
                        return (V(v_i >= v_shown) ? record({{L"hide"_k, V(true)}}) : record({{L"dy"_k, ((root[L"rs"_k]({v_seed, v_i, V(7)}) * v_S[L"sz"_k]) * V(0.12))}, {L"rot"_k, (root[L"rs"_k]({v_seed, v_i, V(8)}) * V(9))}, {L"s"_k, (V(1) + (root[L"rs"_k]({v_seed, v_i, V(10)}) * V(0.12)))}}));
                    })}
                })});
            }
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_mainFont}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    })});
    v_reg({L"hrCctv"_v, record({
        {L"name"_k, L"監視モニター"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"editorial"_v})})},
        {L"w"_k, V(1)},
        {L"busy"_k, V(true)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"type"_v},
        {L"fits"_k, formula([=](Arguments args46) mutable -> V {
            V v_n = args46[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args47) mutable -> V {
            V v_rng = args47[0];
            V v_cut = args47[1];
            V v_st = args47[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"v"_k, v_rng.invoke(L"pick"_k, {list({L"quad"_v, L"quad"_v, L"single"_v})})}, {L"act"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"cam0"_k, v_rng.invoke(L"int"_k, {V(1), V(12)})}, {L"box"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args48) mutable -> V {
            V v_env = args48[0];
            V item49 = v_env;
            V v_W = item49[L"W"_k];
            V v_H = item49[L"H"_k];
            V v_sc = item49[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_st = v_env[L"step"_k];
            V v_mono = v_monoF({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_inA = v_tin({v_env, V(0), V(0.2)});
            V v_fs = root[L"clamp"_k]({(v_U({v_env}) * V(0.022)), V(11), V(28)});
            V v_m = (v_U({v_env}) * V(0.03));
            V v_lw = maximum({V(1), (v_U({v_env}) * V(0.0016))});
            V v_feedBg = root[L"mix"_k]({v_darkOf({v_sc}), L"#000000"_v, V(0.35)});
            V v_LC = v_lightOf({v_sc});
            V v_frameC = root[L"mix"_k]({v_feedBg, v_LC, V(0.5)});
            V v_date = v_fakeDate({v_s});
            V v_time = v_fakeTime({v_s, v_lt});
            V v_osd = formula([=](Arguments args50) mutable -> V {
                V v_x0 = args50[0];
                V v_y0 = args50[1];
                V v_x1 = args50[2];
                V v_y1 = args50[3];
                V v_n = args50[4];
                V v_live = args50[5];
                V v_bigFs = args50[6];
                V v_f = ([&](V t)->V{return bool(t) ? t : v_fs;})(v_bigFs);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"CAM "_v + v_pad2({v_n}))}, {L"font"_k, v_mono}, {L"size"_k, v_f}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + (v_f * V(0.8)))}, {L"y"_k, (v_y0 + (v_f * V(1.2)))}, {L"color"_k, v_LC}, {L"alpha"_k, ((V(0.85) * v_out) * v_inA)}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.1)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_date + L" "_v) + v_time)}, {L"font"_k, v_mono}, {L"size"_k, (v_f * V(0.9))}, {L"align"_k, L"right"_v}, {L"x"_k, (v_x1 - (v_f * V(0.8)))}, {L"y"_k, (v_y1 - (v_f * V(1.1)))}, {L"color"_k, v_LC}, {L"alpha"_k, ((V(0.75) * v_out) * v_inA)}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.06)}})});
                if(v_live){
                    if(V((v_st % V(4)) < V(2))){
                        v_env.invoke(L"circle"_k, {(v_x1 - (v_f * V(3.9))), (v_y0 + (v_f * V(1.2))), (v_f * V(0.32)), root[L"fitContrast"_k]({v_sc[L"accent"_k], v_feedBg, V(3)}), V(nullptr), V(0), (v_out * v_inA), V(false)});
                    }
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, L"REC"_v}, {L"font"_k, v_mono}, {L"size"_k, v_f}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x1 - (v_f * V(3.3)))}, {L"y"_k, (v_y0 + (v_f * V(1.2)))}, {L"color"_k, v_LC}, {L"alpha"_k, ((V(0.85) * v_out) * v_inA)}, {L"ghost"_k, V(false)}})});
                }
                return {};
            });
            V v_emptyFeed = formula([=](Arguments args51) mutable -> V {
                V v_x0 = args51[0];
                V v_y0 = args51[1];
                V v_x1 = args51[2];
                V v_y1 = args51[3];
                V v_k = args51[4];
                v_env.invoke(L"rect"_k, {v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), v_feedBg, v_inA, V(false)});
                V v_cx = (((v_x0 + v_x1) / V(2)) + ((root[L"rs"_k]({v_s, v_k, V(3)}) * (v_x1 - v_x0)) * V(0.12)));
                V v_cy = (((v_y0 + v_y1) / V(2)) + ((root[L"rs"_k]({v_s, v_k, V(4)}) * (v_y1 - v_y0)) * V(0.08)));
                V v_w = ((v_x1 - v_x0) * V(0.16));
                V v_h = ((v_y1 - v_y0) * V(0.2));
                V v_c = root[L"mix"_k]({v_feedBg, v_LC, V(0.25)});
                V v_a = ((V(0.8) * v_inA) * v_out);
                v_env.invoke(L"line"_k, {list({list({v_x0, v_y0}), list({(v_cx - v_w), (v_cy - v_h)})}), v_c, v_lw, v_a, V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x1, v_y0}), list({(v_cx + v_w), (v_cy - v_h)})}), v_c, v_lw, v_a, V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x0, v_y1}), list({(v_cx - v_w), (v_cy + v_h)})}), v_c, v_lw, v_a, V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x1, v_y1}), list({(v_cx + v_w), (v_cy + v_h)})}), v_c, v_lw, v_a, V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_cx - v_w), (v_cy - v_h)}), list({(v_cx + v_w), (v_cy - v_h)}), list({(v_cx + v_w), (v_cy + v_h)}), list({(v_cx - v_w), (v_cy + v_h)}), list({(v_cx - v_w), (v_cy - v_h)})}), v_c, v_lw, v_a, V(false)});
                v_drawNoise({v_env, v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), ((V(0.07) * v_inA) * v_out), v_st, (v_s + v_k)});
                if(V(root[L"r"_k]({v_s, v_k, V(5)}) < V(0.35))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, L"NO SIGNAL"_v}, {L"font"_k, v_mono}, {L"size"_k, (v_fs * V(1.1))}, {L"x"_k, ((v_x0 + v_x1) / V(2))}, {L"y"_k, ((v_y0 + v_y1) / V(2))}, {L"color"_k, root[L"mix"_k]({v_feedBg, v_LC, V(0.6)})}, {L"alpha"_k, (((V((v_st % V(6)) < V(4)) ? V(0.8) : V(0.3)) * v_inA) * v_out)}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.2)}})});
                }
                return {};
            });
            V v_bb = V(nullptr);
            V v_fx0 = v_m;
            V v_fy0 = v_m;
            V v_fx1 = (v_W - v_m);
            V v_fy1 = (v_H - v_m);
            if(V(v_Pm[L"v"_k] == L"quad"_v)){
                V v_g = (v_lw * V(3));
                V v_cols = V(2);
                V v_rows = V(2);
                V v_cw = (((v_W - (v_m * V(2))) - v_g) / v_cols);
                V v_chh = (((v_H - (v_m * V(2))) - v_g) / v_rows);
                for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                    verifyBudget();
                    V v_c = (v_k % V(2));
                    V v_r = V(std::floor(((v_k / V(2))).number()));
                    V v_x0 = (v_m + (v_c * (v_cw + v_g)));
                    V v_y0 = (v_m + (v_r * (v_chh + v_g)));
                    if(V(v_k == (v_Pm[L"act"_k] % V(4)))){
                        (v_fx0 = v_x0);
                        (v_fy0 = v_y0);
                        (v_fx1 = (v_x0 + v_cw));
                        (v_fy1 = (v_y0 + v_chh));
                        v_env.invoke(L"rect"_k, {v_x0, v_y0, v_cw, v_chh, v_feedBg, v_inA, V(false)});
                        continue;
                    }
                    v_emptyFeed({v_x0, v_y0, (v_x0 + v_cw), (v_y0 + v_chh), v_k});
                    v_osd({v_x0, v_y0, (v_x0 + v_cw), (v_y0 + v_chh), (v_Pm[L"cam0"_k] + v_k), V(false), (v_fs * V(0.8))});
                }
            }else{
                v_env.invoke(L"rect"_k, {v_fx0, v_fy0, (v_fx1 - v_fx0), (v_fy1 - v_fy0), v_feedBg, v_inA, V(false)});
            }
            V v_fw = (v_fx1 - v_fx0);
            V v_fh = (v_fy1 - v_fy0);
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (V(v_Pm[L"v"_k] == L"quad"_v) ? (v_port ? V(4) : V(7)) : (v_port ? V(5) : V(11)))});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_fw * V(0.82)), (v_fh * V(0.46)), record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.2)}})}), (v_fh * V(0.3))});
            v_drawNoise({v_env, v_fx0, v_fy0, v_fw, v_fh, ((V(0.05) * v_inA) * v_out), v_st, (v_s + V(7))});
            (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_fx0 + (v_fw / V(2)))}, {L"y"_k, (v_fy0 + (v_fh / V(2)))}, {L"track"_k, V(0.05)}, {L"lead"_k, V(1.2)}, {L"color"_k, v_LC}})}));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_sp = maximum({V(3), (v_fh / V(90))});
                for(V v_y = v_fy0; V(v_y < v_fy1); (v_y += (v_sp * V(2)))){
                    verifyBudget();
                    v_env.invoke(L"rect"_k, {v_fx0, v_y, v_fw, (v_sp * V(0.6)), L"#000000"_v, (V(0.12) * v_inA), V(false)});
                }
                V v_ry = (v_fy0 + ((((v_env[L"t"_k] * V(0.13)) + root[L"r"_k]({v_s, V(9)})) % V(1)) * v_fh));
                v_env.invoke(L"rect"_k, {v_fx0, v_ry, v_fw, (v_fh * V(0.05)), v_LC, ((V(0.03) * v_inA) * v_out), V(false)});
            }
            if(([&](V t)->V{return bool(t) ? v_bb : t;})(v_Pm[L"box"_k])){
                V v_e = (v_tin({v_env, (v_cut[L"inDur"_k] * V(0.6)), V(0.25)}) * v_out);
                V v_jx = ((root[L"rs"_k]({v_s, (v_st >> V(1)), V(21)}) * v_size) * V(0.08));
                V v_jy = ((root[L"rs"_k]({v_s, (v_st >> V(1)), V(22)}) * v_size) * V(0.08));
                V v_pd = (v_size * V(0.25));
                if(V(v_e > V(0))){
                    V v_x0 = ((v_bb[L"x0"_k] - v_pd) + v_jx);
                    V v_y0 = ((v_bb[L"y0"_k] - v_pd) + v_jy);
                    V v_x1 = ((v_bb[L"x1"_k] + v_pd) + v_jx);
                    V v_y1 = ((v_bb[L"y1"_k] + v_pd) + v_jy);
                    V v_L = (v_size * V(0.3));
                    V v_c = root[L"fitContrast"_k]({v_sc[L"accent"_k], v_feedBg, V(3)});
                    V v_lw2 = maximum({V(1.2), (v_lw * V(1.4))});
                    v_env.invoke(L"line"_k, {list({list({v_x0, (v_y0 + v_L)}), list({v_x0, v_y0}), list({(v_x0 + v_L), v_y0})}), v_c, v_lw2, v_e, V(false)});
                    v_env.invoke(L"line"_k, {list({list({(v_x1 - v_L), v_y0}), list({v_x1, v_y0}), list({v_x1, (v_y0 + v_L)})}), v_c, v_lw2, v_e, V(false)});
                    v_env.invoke(L"line"_k, {list({list({v_x0, (v_y1 - v_L)}), list({v_x0, v_y1}), list({(v_x0 + v_L), v_y1})}), v_c, v_lw2, v_e, V(false)});
                    v_env.invoke(L"line"_k, {list({list({(v_x1 - v_L), v_y1}), list({v_x1, v_y1}), list({v_x1, (v_y1 - v_L)})}), v_c, v_lw2, v_e, V(false)});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"MOTION "_v + v_pad2({(V(1) + (root[L"h"_k]({v_s, V(23)}) % V(9)))}))}, {L"font"_k, v_mono}, {L"size"_k, (v_fs * V(0.75))}, {L"align"_k, L"left"_v}, {L"x"_k, v_x0}, {L"y"_k, (v_y0 - (v_fs * V(0.7)))}, {L"color"_k, v_c}, {L"alpha"_k, (v_e * ((v_st % V(3)) ? V(1) : V(0.4)))}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.1)}})});
                }
            }
            v_osd({v_fx0, v_fy0, v_fx1, v_fy1, (v_Pm[L"cam0"_k] + (v_Pm[L"act"_k] % V(4))), V(true)});
            v_env.invoke(L"line"_k, {list({list({v_fx0, v_fy0}), list({v_fx1, v_fy0}), list({v_fx1, v_fy1}), list({v_fx0, v_fy1}), list({v_fx0, v_fy0})}), (V(v_Pm[L"v"_k] == L"quad"_v) ? root[L"fitContrast"_k]({v_sc[L"accent"_k], v_feedBg, V(3)}) : v_frameC), (v_lw * (V(v_Pm[L"v"_k] == L"quad"_v) ? V(1.6) : V(1))), (((V(v_Pm[L"v"_k] == L"quad"_v) ? V(0.85) : V(0.5)) * v_inA) * v_out), V(false)});
            return v_bb;
        })}
    })});
    V v_KANA = L"あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん"_v;
    V v_ABC = L"ABCDEFGHIJKLMNOPQRSTUVWXYZ"_v;
    v_reg({L"hrOuija"_v, record({
        {L"name"_k, L"降霊盤"_v},
        {L"tags"_k, v_TAGS},
        {L"w"_k, V(0.7)},
        {L"portrait"_k, V(0.8)},
        {L"ae"_k, L"type"_v},
        {L"fits"_k, formula([=](Arguments args52) mutable -> V {
            V v_n = args52[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args53) mutable -> V {
            V v_rng = args53[0];
            V v_cut = args53[1];
            V v_st = args53[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"fontB"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v})})})}, {L"jit"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.9)})}, {L"latin"_k, v_hasLatin({v_cut[L"text"_k]})}});
        })},
        {L"render"_k, formula([=](Arguments args54) mutable -> V {
            V v_env = args54[0];
            V item55 = v_env;
            V v_W = item55[L"W"_k];
            V v_H = item55[L"H"_k];
            V v_sc = item55[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_inA = v_tin({v_env, V(0), V(0.35)});
            V v_u = v_U({v_env});
            V v_lw = maximum({V(1), (v_u * V(0.0018))});
            V v_bw = minimum({(v_W * V(0.88)), (v_H * (v_port ? V(0.62) : V(1.2)))});
            V v_bh = (v_bw * (v_port ? V(0.72) : V(0.52)));
            V v_bx = (v_W / V(2));
            V v_by = (v_port ? (v_H * V(0.34)) : (v_H * V(0.36)));
            V v_plate = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], (v_isDark({v_sc[L"bg"_k]}) ? V(0.07) : V(0.06))});
            v_env.invoke(L"rrect"_k, {(v_bx - (v_bw / V(2))), (v_by - (v_bh / V(2))), v_bw, v_bh, (v_bh * V(0.14)), v_plate, (v_inA * v_out), V(false), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"sub"_k], V(0.6)}), v_lw});
            V v_rowsSrc = (v_Pm[L"latin"_k] ? list({v_ABC.invoke(L"slice"_k, {V(0), V(13)}), v_ABC.invoke(L"slice"_k, {V(13)}), L"1234567890"_v}) : list({v_KANA.invoke(L"slice"_k, {V(0), V(16)}), v_KANA.invoke(L"slice"_k, {V(16), V(32)}), v_KANA.invoke(L"slice"_k, {V(32)})}));
            V v_cells = list({});
            V v_bf = (v_bh * (v_Pm[L"latin"_k] ? V(0.1) : V(0.085)));
            v_rowsSrc.invoke(L"forEach"_k, {formula([&](Arguments args56) mutable -> V {
                V v_row = args56[0];
                V v_r = args56[1];
                V v_arr = flatten({v_row});
                V v_n = v_arr[L"length"_k];
                V v_R = (v_bw * (V(0.64) - (v_r * V(0.17))));
                V v_cy = (v_by + (v_bh * (V(0.52) + (v_r * V(0.04)))));
                V v_span = ((v_r ? V(96) : V(112)) * (v_port ? V(0.95) : V(1)));
                if(V(v_r == V(2))){
                    v_arr.invoke(L"forEach"_k, {formula([&](Arguments args57) mutable -> V {
                        V v_ch = args57[0];
                        V v_i = args57[1];
                        return v_cells.invoke(L"push"_k, {record({{L"ch"_k, v_ch}, {L"x"_k, (v_bx + ((((v_i - ((v_n - V(1)) / V(2))) * v_bw) * V(0.6)) / maximum({V(1), (v_n - V(1))})))}, {L"y"_k, (v_by + (v_bh * V(0.3)))}, {L"rot"_k, V(0)}})});
                    })});
                    return V{};
                }
                v_arr.invoke(L"forEach"_k, {formula([&](Arguments args58) mutable -> V {
                    V v_ch = args58[0];
                    V v_i = args58[1];
                    V v_a = ((((-V(90)) - (v_span / V(2))) + (v_span * (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : V(0.5)))) * root[L"DEG"_k]);
                    V v_x = (v_bx + ((V(std::cos((v_a).number())) * v_R) * V(0.78)));
                    V v_y = (v_cy + ((V(std::sin((v_a).number())) * v_R) * V(0.62)));
                    v_cells.invoke(L"push"_k, {record({{L"ch"_k, v_ch}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, (((v_a / root[L"DEG"_k]) + V(90)) * V(0.7))}})});
                    return {};
                })});
                return {};
            })});
            V v_col = root[L"mix"_k]({v_plate, v_sc[L"fg"_k], V(0.55)});
            V sourceentry59 = v_cells;
            for(V entry59 : sourceentry59.each()){
                verifyBudget();
                V v_c = entry59;
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_c[L"ch"_k]}, {L"font"_k, v_Pm[L"fontB"_k]}, {L"size"_k, v_bf}, {L"x"_k, v_c[L"x"_k]}, {L"y"_k, v_c[L"y"_k]}, {L"rot"_k, v_c[L"rot"_k]}, {L"color"_k, v_col}, {L"alpha"_k, (v_inA * v_out)}, {L"ghost"_k, V(false)}})});
            }
            V v_mono = v_Pm[L"fontB"_k];
            V v_cs = (v_bf * V(0.9));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, L"YES"_v}, {L"font"_k, v_mono}, {L"size"_k, v_cs}, {L"x"_k, (v_bx - (v_bw * V(0.36)))}, {L"y"_k, (v_by - (v_bh * V(0.36)))}, {L"color"_k, v_col}, {L"alpha"_k, (v_inA * v_out)}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.2)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, L"NO"_v}, {L"font"_k, v_mono}, {L"size"_k, v_cs}, {L"x"_k, (v_bx + (v_bw * V(0.36)))}, {L"y"_k, (v_by - (v_bh * V(0.36)))}, {L"color"_k, v_col}, {L"alpha"_k, (v_inA * v_out)}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.2)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, L"GOOD BYE"_v}, {L"font"_k, v_mono}, {L"size"_k, v_cs}, {L"x"_k, v_bx}, {L"y"_k, (v_by + (v_bh * V(0.42)))}, {L"color"_k, v_col}, {L"alpha"_k, (v_inA * v_out)}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.3)}})});
            V v_text = v_flat({v_cut[L"text"_k]});
            V v_chars = flatten({v_text}).invoke(L"filter"_k, {formula([&](Arguments args60) mutable -> V {
                V v_c = args60[0];
                return V(v_c != L" "_v);
            })});
            V v_n = v_chars[L"length"_k];
            V v_rowY = (v_port ? (v_H * V(0.74)) : (v_H * V(0.8)));
            V v_lines = (V(v_n > (v_port ? V(6) : V(12))) ? root[L"splitLines"_k]({v_text, V(std::ceil(((v_n / V(2))).number()))}) : v_text);
            V v_size = minimum({root[L"fitSize"_k]({v_lines, v_Pm[L"font"_k], (v_W * V(0.86)), (v_H * (v_port ? V(0.26) : V(0.2))), record({{L"track"_k, V(0.18)}, {L"lead"_k, V(1.2)}})}), (v_H * V(0.13))});
            V v_sl = v_slots({record({{L"text"_k, v_lines}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_rowY}, {L"track"_k, V(0.18)}, {L"lead"_k, V(1.2)}})});
            V v_span = (v_cut[L"dur"_k] * V(0.5));
            V v_times = list({});
            V v_acc = V(0);
            V v_ws = list({});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_w = (V(0.35) + ((v_Pm[L"jit"_k] * root[L"r"_k]({v_s, v_i, V(51)})) * V(2)));
                v_ws.invoke(L"push"_k, {v_w});
                (v_acc += v_w);
            }
            V v_c0 = V(0.25);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                (v_c0 += ((v_ws[v_i] / v_acc) * (v_span - V(0.25))));
                v_times.invoke(L"push"_k, {v_c0});
            }
            V v_target = formula([=](Arguments args61) mutable -> V {
                V v_i = args61[0];
                V v_ch = ([&](V t)->V{return bool(t) ? t : L""_v;})(v_chars[v_i]);
                if(regex(L"[ァ-ヶ]", L"").invoke(L"test"_k, {v_ch})){
                    (v_ch = fromCode((v_ch.invoke(L"charCodeAt"_k, {V(0)}) - V(96))));
                }
                (v_ch = v_ch.invoke(L"toUpperCase"_k));
                V v_c = v_cells.invoke(L"find"_k, {formula([&](Arguments args62) mutable -> V {
                    V v_q = args62[0];
                    return V(v_q[L"ch"_k] == v_ch);
                })});
                if(V(!v_c)){
                    (v_c = v_cells[(root[L"h"_k]({v_s, v_i, V(52)}) % v_cells[L"length"_k])]);
                }
                return v_c;
            });
            V v_px = v_bx;
            V v_py = (v_by + (v_bh * V(0.1)));
            V v_cur = (-V(1));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                if(V(v_env[L"ltb"_k] >= (v_times[v_i] - minimum({V(0.4), ((v_times[v_i] - (v_i ? v_times[(v_i - V(1))] : V(0))) * V(0.75))})))){
                    (v_cur = v_i);
                }
            }
            if(V(v_cur >= V(0))){
                V v_tA = (v_cur ? v_times[(v_cur - V(1))] : V(0));
                V v_tB = v_times[v_cur];
                V v_mv = minimum({V(0.4), ((v_tB - v_tA) * V(0.75))});
                V v_A = (v_cur ? v_target({(v_cur - V(1))}) : record({{L"x"_k, v_px}, {L"y"_k, v_py}}));
                V v_B = v_target({v_cur});
                V v_k = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"ltb"_k] - (v_tB - v_mv)) / v_mv)})});
                (v_px = (root[L"lerp"_k]({v_A[L"x"_k], v_B[L"x"_k], v_k}) + ((V(std::sin(((v_k * V(3.141592653589793))).number())) * v_bh) * V(0.06))));
                (v_py = (root[L"lerp"_k]({v_A[L"y"_k], v_B[L"y"_k], v_k}) + (v_bf * V(1.2))));
            }else{
                (v_py += (v_bf * V(1.2)));
            }
            (v_px += ((V(std::sin((((v_env[L"ltb"_k] * V(2.1)) + v_s)).number())) * v_bf) * V(0.12)));
            (v_py += ((V(std::cos((((v_env[L"ltb"_k] * V(1.7)) + v_s)).number())) * v_bf) * V(0.1)));
            V v_pr = (v_bf * V(1.2));
            V v_pc = v_sc[L"fg"_k];
            V v_pa = (v_inA * v_out);
            v_env.invoke(L"poly"_k, {list({list({v_px, (v_py - (v_pr * V(2.3)))}), list({(v_px + (v_pr * V(1.5))), (v_py + (v_pr * V(0.4)))}), list({(v_px + (v_pr * V(0.9))), (v_py + (v_pr * V(1.3)))}), list({(v_px - (v_pr * V(0.9))), (v_py + (v_pr * V(1.3)))}), list({(v_px - (v_pr * V(1.5))), (v_py + (v_pr * V(0.4)))})}), root[L"mix"_k]({v_plate, v_sc[L"fg"_k], V(0.12)}), (v_pa * V(0.85)), V(false)});
            v_env.invoke(L"line"_k, {list({list({v_px, (v_py - (v_pr * V(2.3)))}), list({(v_px + (v_pr * V(1.5))), (v_py + (v_pr * V(0.4)))}), list({(v_px + (v_pr * V(0.9))), (v_py + (v_pr * V(1.3)))}), list({(v_px - (v_pr * V(0.9))), (v_py + (v_pr * V(1.3)))}), list({(v_px - (v_pr * V(1.5))), (v_py + (v_pr * V(0.4)))}), list({v_px, (v_py - (v_pr * V(2.3)))})}), v_pc, (v_lw * V(1.4)), v_pa, V(false)});
            v_env.invoke(L"circle"_k, {v_px, (v_py - (v_pr * V(0.75))), (v_pr * V(0.62)), V(nullptr), v_pc, (v_lw * V(1.4)), v_pa, V(false)});
            if(V(v_cur >= V(0))){
                V v_B = v_target({v_cur});
                if(V(V(std::hypot(((v_B[L"x"_k] - v_px)).number(), ((v_B[L"y"_k] - (v_py - (v_bf * V(1.2))))).number())) < (v_bf * V(0.8)))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_B[L"ch"_k]}, {L"font"_k, v_Pm[L"fontB"_k]}, {L"size"_k, (v_bf * V(1.25))}, {L"x"_k, v_B[L"x"_k]}, {L"y"_k, v_B[L"y"_k]}, {L"rot"_k, v_B[L"rot"_k]}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_pa}, {L"ghost"_k, V(false)}})});
                }
            }
            V v_bb = V(nullptr);
            v_sl.invoke(L"forEach"_k, {formula([&](Arguments args63) mutable -> V {
                V v_g = args63[0];
                V v_i = args63[1];
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_g[L"y"_k]}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miAt({v_env, ([&](V t)->V{return bool(t) ? t : V(0);})(v_times[v_i])})}})})}));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_W * V(0.2)), (v_rowY - v_size), (v_W * V(0.8)), (v_rowY + v_size)});})(v_bb);
        })}
    })});
    v_reg({L"hrMissing"_v, record({
        {L"name"_k, L"尋ね人"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v})})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args64) mutable -> V {
            V v_n = args64[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args65) mutable -> V {
            V v_rng = args65[0];
            V v_cut = args65[1];
            V v_st = args65[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fontH"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"ang"_k, v_rng.invoke(L"range"_k, {(-V(3.5)), V(3.5)})}, {L"off"_k, v_rng.invoke(L"range"_k, {(-V(0.06)), V(0.06)})}, {L"torn"_k, v_rng.invoke(L"int"_k, {V(1), V(3)})}, {L"stains"_k, v_rng.invoke(L"int"_k, {V(1), V(3)})}});
        })},
        {L"render"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V item67 = v_env;
            V v_W = item67[L"W"_k];
            V v_H = item67[L"H"_k];
            V v_sc = item67[L"sc"_k];
            V v_ctx = item67[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_out = v_tout({v_env});
            V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.3))}), V(1.3)});
            if(V(v_q <= V(0))){
                return V(nullptr);
            }
            V v_ph = (v_H * V(0.9));
            V v_pw = minimum({(v_W * (v_port ? V(0.86) : V(0.5))), (v_ph * V(0.72))});
            V v_cx = ((v_W / V(2)) + ((v_Pm[L"off"_k] * v_W) * (v_port ? V(0.3) : V(1))));
            V v_cy = (v_H / V(2));
            V v_paper = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_lightOf({v_sc}), v_sc[L"sub"_k], V(0.12)}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.62)}));
            V v_ink = v_onCol({v_sc, v_paper});
            V v_red = v_redOn({v_sc, v_paper});
            V v_ang = v_Pm[L"ang"_k];
            V v_rad = (v_ang * root[L"DEG"_k]);
            V v_cs = V(std::cos((v_rad).number()));
            V v_sn = V(std::sin((v_rad).number()));
            V v_P2 = formula([=](Arguments args68) mutable -> V {
                V v_lx = args68[0];
                V v_ly = args68[1];
                return list({((v_cx + (v_lx * v_cs)) - (v_ly * v_sn)), ((v_cy + (v_lx * v_sn)) + (v_ly * v_cs))});
            });
            V v_sq = (V(1.06) - (V(0.06) * v_q));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {v_rad});
            v_ctx.invoke(L"scale"_k, {v_sq, v_sq});
            V v_x0 = ((-v_pw) / V(2));
            V v_y0 = ((-v_ph) / V(2));
            v_env.invoke(L"rect"_k, {(v_x0 + (v_u * V(0.012))), (v_y0 + (v_u * V(0.016))), v_pw, v_ph, L"#000000"_v, (V(0.25) * v_out), V(false)});
            v_env.invoke(L"rect"_k, {v_x0, v_y0, v_pw, v_ph, v_paper, v_out, V(false)});
            for(V v_k = V(0); V(v_k < v_Pm[L"stains"_k]); (v_k++)){
                verifyBudget();
                V v_sx = (v_x0 + (v_pw * root[L"rr"_k]({V(0.22), V(0.78), v_s, v_k, V(1)})));
                V v_sy = (v_y0 + (v_ph * root[L"rr"_k]({V(0.2), V(0.8), v_s, v_k, V(2)})));
                V v_R = (v_pw * root[L"rr"_k]({V(0.05), V(0.12), v_s, v_k, V(3)}));
                V v_pts = list({});
                for(V v_i = V(0); V(v_i < V(12)); (v_i++)){
                    verifyBudget();
                    V v_a = ((v_i / V(12)) * root[L"TAU"_k]);
                    V v_r = (v_R * (V(0.7) + (V(0.5) * root[L"r"_k]({v_s, v_k, v_i, V(4)}))));
                    v_pts.invoke(L"push"_k, {list({(v_sx + (V(std::cos((v_a).number())) * v_r)), (v_sy + ((V(std::sin((v_a).number())) * v_r) * V(0.8)))})});
                }
                v_env.invoke(L"blob"_k, {v_pts, root[L"mix"_k]({v_paper, v_sc[L"sub"_k], V(0.35)}), (V(0.35) * v_out), V(false)});
            }
            V v_hs = (v_pw * V(0.15));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, L"MISSING"_v}, {L"font"_k, v_Pm[L"fontH"_k]}, {L"size"_k, v_hs}, {L"x"_k, V(0)}, {L"y"_k, (v_y0 + (v_ph * V(0.09)))}, {L"track"_k, V(0.08)}, {L"color"_k, v_red}, {L"alpha"_k, v_out}, {L"ghost"_k, V(false)}, {L"sx"_k, V(0.92)}})});
            V v_fw = (v_pw * V(0.52));
            V v_fh = (v_fw * V(1.18));
            V v_fx = ((-v_fw) / V(2));
            V v_fy = (v_y0 + (v_ph * V(0.17)));
            V v_photo = root[L"mix"_k]({v_ink, v_paper, V(0.25)});
            v_env.invoke(L"rect"_k, {v_fx, v_fy, v_fw, v_fh, v_photo, v_out, V(false)});
            V v_sil = root[L"mix"_k]({v_ink, v_paper, V(0.05)});
            v_env.invoke(L"circle"_k, {V(0), (v_fy + (v_fh * V(0.42))), (v_fw * V(0.2)), v_sil, V(nullptr), V(0), v_out, V(false)});
            v_env.invoke(L"blob"_k, {list({list({((-v_fw) * V(0.42)), (v_fy + v_fh)}), list({((-v_fw) * V(0.36)), (v_fy + (v_fh * V(0.76)))}), list({((-v_fw) * V(0.12)), (v_fy + (v_fh * V(0.66)))}), list({(v_fw * V(0.12)), (v_fy + (v_fh * V(0.66)))}), list({(v_fw * V(0.36)), (v_fy + (v_fh * V(0.76)))}), list({(v_fw * V(0.42)), (v_fy + v_fh)})}), v_sil, v_out, V(false)});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_fy, V(0), (v_fy + v_fh)});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_paper, V(0.28)})});
                v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_paper, V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_paper, V(0.18)})});
                (v_ctx.at(L"globalAlpha"_k) = v_out);
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {v_fx, v_fy, v_fw, v_fh});
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            V sourceentry69 = list({(-V(1)), V(1)});
            for(V entry69 : sourceentry69.each()){
                verifyBudget();
                V v_sgn = entry69;
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {((v_sgn * v_pw) * V(0.4)), (v_y0 + (v_ph * V(0.005)))});
                v_ctx.invoke(L"rotate"_k, {((v_sgn * V(28)) * root[L"DEG"_k])});
                v_env.invoke(L"rect"_k, {((-v_pw) * V(0.1)), ((-v_pw) * V(0.03)), (v_pw * V(0.2)), (v_pw * V(0.06)), root[L"mix"_k]({v_paper, v_sc[L"sub"_k], V(0.25)}), (V(0.7) * v_out), V(false)});
                v_ctx.invoke(L"restore"_k);
            }
            V v_mono = v_monoF({v_env});
            V v_fs = (v_pw * V(0.034));
            V v_ly = ((v_fy + v_fh) + (v_ph * V(0.24)));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (((L"LAST SEEN "_v + v_fakeDate({v_s, L"."_v})) + L"  "_v) + v_fakeTime({v_s, V(0)}).invoke(L"slice"_k, {V(0), V(5)}))}, {L"font"_k, v_mono}, {L"size"_k, v_fs}, {L"x"_k, V(0)}, {L"y"_k, v_ly}, {L"color"_k, v_ink}, {L"alpha"_k, (v_out * V(0.85))}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.06)}})});
            V v_sub = v_flat({([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (V(v_sub[L"length"_k] > V(22)) ? (v_sub.invoke(L"slice"_k, {V(0), V(21)}) + L"…"_v) : v_sub)}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_fs * V(1.05))}, {L"x"_k, V(0)}, {L"y"_k, (v_ly + (v_fs * V(1.7)))}, {L"color"_k, v_ink}, {L"alpha"_k, (v_out * V(0.7))}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.05)}})});
            V v_tabs = V(7);
            V v_tw = (v_pw / v_tabs);
            V v_ty = (v_y0 + (v_ph * V(0.86)));
            V v_th = (v_ph * V(0.14));
            for(V v_k = V(0); V(v_k < v_tabs); (v_k++)){
                verifyBudget();
                if(V((root[L"h"_k]({v_s, v_k, V(61)}) % V(7)) < v_Pm[L"torn"_k])){
                    continue;
                }
                V v_tx = (v_x0 + (v_k * v_tw));
                v_env.invoke(L"line"_k, {list({list({v_tx, v_ty}), list({v_tx, (v_ty + v_th)})}), root[L"mix"_k]({v_paper, v_ink, V(0.4)}), maximum({V(1), (v_u * V(0.001))}), v_out, V(false)});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_tx + (v_tw / V(2))), (v_ty + (v_th / V(2)))});
                v_ctx.invoke(L"rotate"_k, {((-V(3.141592653589793)) / V(2))});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (((L"TEL 0"_v + ((root[L"h"_k]({v_s, V(7)}) % V(90)) + V(10))) + L"-"_v) + ((root[L"h"_k]({v_s, V(8)}) % V(9000)) + V(1000)))}, {L"font"_k, v_mono}, {L"size"_k, minimum({(v_tw * V(0.42)), (v_th * V(0.1))})}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_ink}, {L"alpha"_k, (v_out * V(0.8))}, {L"ghost"_k, V(false)}})});
                v_ctx.invoke(L"restore"_k);
            }
            v_env.invoke(L"line"_k, {list({list({v_x0, v_ty}), list({(v_x0 + v_pw), v_ty})}), root[L"mix"_k]({v_paper, v_ink, V(0.4)}), maximum({V(1), (v_u * V(0.001))}), v_out, V(false)});
            v_ctx.invoke(L"restore"_k);
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_port ? V(6) : V(7))});
            V v_lyY = ((v_fy + v_fh) + (v_ph * V(0.1)));
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_pw * V(0.86)), (v_ph * V(0.13)), record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.1)}})}), (v_pw * V(0.16))});
            V item70 = v_P2({V(0), (v_lyY * v_sq)});
            V v_lx = item70[0u];
            V v_lyy = item70[1u];
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * v_sq)}, {L"x"_k, v_lx}, {L"y"_k, v_lyy}, {L"rot"_k, v_ang}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_ink}, {L"plain"_k, V(false)}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_cx - (v_pw / V(2))), (v_cy - (v_ph / V(2))), (v_cx + (v_pw / V(2))), (v_cy + (v_ph / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"hrWrongOne"_v, record({
        {L"name"_k, L"一字だけ違う"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v, L"calm"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"mixed"_v},
        {L"fits"_k, formula([=](Arguments args71) mutable -> V {
            V v_n = args71[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args72) mutable -> V {
            V v_rng = args72[0];
            V v_cut = args72[1];
            V v_st = args72[2];
            V v_cs = flatten({v_flat({v_cut[L"text"_k]})}).invoke(L"map"_k, {formula([&](Arguments args73) mutable -> V {
                V v_c = args73[0];
                V v_i = args73[1];
                return list({v_c, v_i});
            })}).invoke(L"filter"_k, {formula([&](Arguments args74) mutable -> V {
                V item75 = args74[0];
                V v_c = item75[0u];
                return ([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(V(v_c != L" "_v));
            })});
            V v_kan = v_cs.invoke(L"filter"_k, {formula([&](Arguments args76) mutable -> V {
                V item77 = args76[0];
                V v_c = item77[0u];
                return ([&](V t)->V{return bool(t) ? t : regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_c});})(([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_c});})(root[L"isKanji"_k]({v_c})));
            })});
            V v_pool = (v_kan[L"length"_k] ? v_kan : v_cs);
            V v_pick = (v_pool[L"length"_k] ? v_pool[v_rng.invoke(L"int"_k, {V(0), (v_pool[L"length"_k] - V(1))})][V(1)] : V(0));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"wrong"_k, v_pick}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(28), V(90), V(180), (-V(90)), (-V(35))})})}, {L"red"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"nums"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"sink"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.2)})}});
        })},
        {L"render"_k, formula([=](Arguments args78) mutable -> V {
            V v_env = args78[0];
            V item79 = v_env;
            V v_W = item79[L"W"_k];
            V v_H = item79[L"H"_k];
            V v_sc = item79[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_port ? V(5) : V(9))});
            V v_o = record({{L"track"_k, V(0.22)}, {L"lead"_k, V(1.5)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * V(0.46)), v_o}), (v_H * V(0.2))});
            V v_all = v_slots({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}}), v_o})});
            V v_flatArr = flatten({v_flat({v_cut[L"text"_k]})});
            V v_wi = V(0);
            for(V v_i = V(0), v_k = V(0); V(v_i < v_flatArr[L"length"_k]); (v_i++)){
                verifyBudget();
                if(V(v_flatArr[v_i] == L" "_v)){
                    continue;
                }
                if(V(v_i == v_Pm[L"wrong"_k])){
                    (v_wi = v_k);
                    break;
                }
                (v_k++);
            }
            (v_wi = minimum({v_wi, (v_all[L"length"_k] - V(1))}));
            V v_d = v_cut[L"dur"_k];
            V v_turnAt = (v_d * V(0.35));
            V v_bb = V(nullptr);
            v_all.invoke(L"forEach"_k, {formula([&](Arguments args80) mutable -> V {
                V v_g = args80[0];
                V v_i = args80[1];
                V v_it = record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_g[L"y"_k]}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}});
                if(V(v_i == v_wi)){
                    V v_q = v_E[L"inOutSine"_k]({root[L"clamp"_k]({((v_lt - v_turnAt) / maximum({V(0.5), (v_d * V(0.45))}))})});
                    V v_twitch = (([&](V t)->V{return bool(t) ? V(v_lt > v_turnAt) : t;})(V(root[L"r"_k]({v_s, (v_env[L"step"_k] >> V(1)), V(71)}) < V(0.07))) ? (root[L"rs"_k]({v_s, v_env[L"step"_k], V(72)}) * V(14)) : V(0));
                    (v_it.at(L"rot"_k) = ((v_Pm[L"ang"_k] * v_q) + v_twitch));
                    (v_it.at(L"y"_k) += ((v_size * v_Pm[L"sink"_k]) * v_q));
                    (v_it.at(L"x"_k) += (((root[L"rs"_k]({v_s, (v_env[L"step"_k] >> V(2)), V(73)}) * v_size) * V(0.015)) * v_q));
                    if(v_Pm[L"red"_k]){
                        (v_it.at(L"color"_k) = root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"accent"_k], v_q}));
                    }
                    (v_it.at(L"noHold"_k) = V(true));
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                return {};
            })});
            if(([&](V t)->V{return bool(t) ? v_all[L"length"_k] : t;})(v_Pm[L"nums"_k])){
                V v_e = (v_tin({v_env, (v_cut[L"inDur"_k] * V(0.8)), V(0.3)}) * v_tout({v_env}));
                V v_fs = root[L"clamp"_k]({(v_size * V(0.14)), V(9), V(22)});
                V v_mono = v_monoF({v_env});
                if(V(v_e > V(0))){
                    v_all.invoke(L"forEach"_k, {formula([&](Arguments args81) mutable -> V {
                        V v_g = args81[0];
                        V v_i = args81[1];
                        V v_wrong = ([&](V t)->V{return bool(t) ? V(v_lt > (v_turnAt + V(0.3))) : t;})(V(v_i == v_wi));
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, (v_wrong ? L"??"_v : v_pad2({(v_i + V(1))}))}, {L"font"_k, v_mono}, {L"size"_k, v_fs}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, (v_g[L"y"_k] + (v_size * V(0.72)))}, {L"color"_k, (v_wrong ? v_sc[L"accent"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, (v_e * (v_wrong ? V(1) : V(0.7)))}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.1)}})});
                        return {};
                    })});
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"hrRisingDark"_v, record({
        {L"name"_k, L"闇から這い出る"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wave"_v},
        {L"fits"_k, formula([=](Arguments args82) mutable -> V {
            V v_n = args82[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args83) mutable -> V {
            V v_rng = args83[0];
            V v_cut = args83[1];
            V v_st = args83[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"pulls"_k, v_rng.invoke(L"int"_k, {V(3), V(5)})}, {L"span"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.6)})}, {L"rim"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V item85 = v_env;
            V v_W = item85[L"W"_k];
            V v_H = item85[L"H"_k];
            V v_sc = item85[L"sc"_k];
            V v_ctx = item85[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_port ? V(5) : V(9))});
            V v_o = record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.2)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * V(0.34)), v_o}), (v_H * V(0.2))});
            V v_cy = (v_H * V(0.44));
            V v_all = v_slots({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_cy}}), v_o})});
            V v_nl = v_text.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_bottom = (v_cy + (((v_nl * v_size) * V(1.2)) / V(2)));
            V v_surf = (v_bottom + (v_size * V(0.3)));
            V v_T = (v_cut[L"dur"_k] * v_Pm[L"span"_k]);
            V v_bb = V(nullptr);
            v_all.invoke(L"forEach"_k, {formula([&](Arguments args86) mutable -> V {
                V v_g = args86[0];
                V v_i = args86[1];
                V v_prog = V(0);
                for(V v_k = V(0); V(v_k < v_Pm[L"pulls"_k]); (v_k++)){
                    verifyBudget();
                    V v_tk = (((root[L"clamp"_k]({((root[L"r"_k]({v_s, v_i, v_k, V(81)}) * V(0.8)) + (((v_k * V(0.2)) / v_Pm[L"pulls"_k]) * V(1)))}) * v_T) * (v_k + V(1))) / v_Pm[L"pulls"_k]);
                    (v_prog += (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"ltb"_k] - v_tk) / V(0.14))})}) / v_Pm[L"pulls"_k]));
                }
                V v_rest = ((v_surf - v_g[L"y"_k]) + (v_size * V(0.62)));
                V v_dy = ((V(1) - v_prog) * v_rest);
                V v_shake = (V(v_prog < V(1)) ? ((root[L"rs"_k]({v_s, v_i, v_env[L"step"_k], V(82)}) * v_size) * V(0.02)) : V(0));
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_g[L"x"_k] + v_shake)}, {L"y"_k, (v_g[L"y"_k] + v_dy)}, {L"rot"_k, (((V(1) - v_prog) * root[L"rs"_k]({v_s, v_i, V(83)})) * V(16))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}})})}));
                return {};
            })});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_pc = v_nightC({v_sc});
                V v_pts = list({});
                V v_n = V(48);
                V v_a = v_tout({v_env});
                V v_t = v_env[L"ltb"_k];
                for(V v_j = V(0); V(v_j <= v_n); (v_j++)){
                    verifyBudget();
                    V v_x = (((-v_W) * V(0.1)) + (((v_W * V(1.2)) * v_j) / v_n));
                    v_pts.invoke(L"push"_k, {list({v_x, (v_surf + ((((root[L"noise1"_k]({((v_j * V(0.35)) + (v_t * V(0.6))), v_s}) * V(0.6)) + (V(std::sin((((v_j * V(0.9)) + (v_t * V(1.4)))).number())) * V(0.15))) * v_size) * V(0.12)))})});
                }
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_surf - (v_size * V(0.1))), V(0), v_H});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_pc, V(0.96)})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({root[L"mix"_k]({v_pc, L"#000000"_v, V(0.5)}), V(1)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {((-v_W) * V(0.2)), (v_H * V(1.2))});
                V sourceentry87 = v_pts;
                for(V entry87 : sourceentry87.each()){
                    verifyBudget();
                    V v_p = entry87;
                    v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]});
                }
                v_ctx.invoke(L"lineTo"_k, {(v_W * V(1.2)), (v_H * V(1.2))});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
                if(v_Pm[L"rim"_k]){
                    v_env.invoke(L"line"_k, {v_pts, v_sc[L"sub"_k], maximum({V(1), (v_size * V(0.012))}), (V(0.35) * v_a), V(false)});
                }
            }
            return (v_bb ? assign({v_bb, record({{L"y1"_k, minimum({v_bb[L"y1"_k], v_surf})}})}) : V(nullptr));
        })}
    })});
    v_reg({L"hrRedacted"_v, record({
        {L"name"_k, L"黒塗り文書"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v})})},
        {L"w"_k, V(0.8)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"type"_v},
        {L"fits"_k, formula([=](Arguments args88) mutable -> V {
            V v_n = args88[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(20)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args89) mutable -> V {
            V v_rng = args89[0];
            V v_cut = args89[1];
            V v_st = args89[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"mono"_v})})})}, {L"row"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.58)})}, {L"stamp"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"stampAng"_k, v_rng.invoke(L"range"_k, {(-V(14)), (-V(6))})}, {L"leak"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.25)})}});
        })},
        {L"render"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V item91 = v_env;
            V v_W = item91[L"W"_k];
            V v_H = item91[L"H"_k];
            V v_sc = item91[L"sc"_k];
            V v_ctx = item91[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_out = v_tout({v_env});
            V v_inA = v_tin({v_env, V(0), V(0.25)});
            V v_mx = (v_W * (v_port ? V(0.08) : V(0.12)));
            V v_mw = (v_W - (v_mx * V(2)));
            V v_mono = v_monoF({v_env});
            V v_fs = root[L"clamp"_k]({(v_u * V(0.028)), V(12), V(34)});
            V v_rh = (v_fs * V(2.1));
            V v_barC = root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.08)});
            V v_txtC = v_sc[L"sub"_k];
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (((L"FILE No. "_v + ((root[L"h"_k]({v_s, V(1)}) % V(9000)) + V(1000))) + L"   "_v) + v_fakeDate({v_s, L"."_v}))}, {L"font"_k, v_mono}, {L"size"_k, (v_fs * V(0.8))}, {L"align"_k, L"left"_v}, {L"x"_k, v_mx}, {L"y"_k, (v_H * V(0.08))}, {L"color"_k, v_txtC}, {L"alpha"_k, (v_inA * v_out)}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.08)}})});
            v_env.invoke(L"line"_k, {list({list({v_mx, ((v_H * V(0.08)) + v_fs)}), list({(v_mx + (v_mw * v_inA)), ((v_H * V(0.08)) + v_fs)})}), v_txtC, maximum({V(1), (v_u * V(0.0012))}), (V(0.6) * v_out), V(false)});
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_port ? V(7) : V(16))});
            V v_nl = v_text.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], v_mw, (v_H * V(0.24)), record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.3)}})}), (v_H * V(0.1)), (v_fs * V(3.4))});
            V v_ly = (v_H * v_Pm[L"row"_k]);
            V v_lh = ((v_nl * v_size) * V(1.3));
            V v_body = (v_flat({([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])}) + L"　"_v);
            V v_rowsN = V(std::floor(((((v_H * V(0.84)) - (v_H * V(0.14))) / v_rh)).number()));
            for(V v_r = V(0); V(v_r < v_rowsN); (v_r++)){
                verifyBudget();
                V v_y = ((v_H * V(0.15)) + (v_r * v_rh));
                if(V(V(std::abs(((v_y - v_ly)).number())) < ((v_lh / V(2)) + (v_rh * V(0.7))))){
                    continue;
                }
                V v_e = (root[L"clamp"_k]({((v_env[L"ltb"_k] - (v_r * V(0.025))) / V(0.2))}) * v_out);
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_len = (V((v_r % V(5)) == V(4)) ? root[L"rr"_k]({V(0.3), V(0.6), v_s, v_r, V(2)}) : root[L"rr"_k]({V(0.85), V(1), v_s, v_r, V(2)}));
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {v_mx, (v_y - (v_rh / V(2))), (v_mw * v_len), v_rh});
                    v_ctx.invoke(L"clip"_k);
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_body.invoke(L"repeat"_k, {V(6)})}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_fs}, {L"align"_k, L"left"_v}, {L"x"_k, v_mx}, {L"y"_k, v_y}, {L"color"_k, v_txtC}, {L"alpha"_k, (V(0.6) * v_e)}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.05)}})});
                    v_ctx.invoke(L"restore"_k);
                }
                V v_x = v_mx;
                while(V(v_x < (v_mx + (v_mw * v_len)))){
                    verifyBudget();
                    V v_w = (v_mw * root[L"rr"_k]({V(0.08), V(0.35), v_s, v_r, round(v_x), V(3)}));
                    V v_gap = (v_fs * root[L"rr"_k]({V(0.4), V(2.4), v_s, v_r, round(v_x), V(4)}));
                    if(V(root[L"r"_k]({v_s, v_r, round(v_x), V(5)}) > v_Pm[L"leak"_k])){
                        v_env.invoke(L"rect"_k, {v_x, (v_y - (v_fs * V(0.62))), (minimum({v_w, ((v_mx + (v_mw * v_len)) - v_x)}) * v_e), (v_fs * V(1.24)), v_barC, v_out, V(false)});
                    }
                    (v_x += (v_w + v_gap));
                }
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_mx}, {L"y"_k, v_ly}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.06)}, {L"lead"_k, V(1.3)}, {L"color"_k, v_sc[L"fg"_k]}})});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_m = root[L"measure"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.06)}, {L"lead"_k, V(1.3)}})});
                V v_d0 = (v_cut[L"inDur"_k] * V(0.3));
                V v_k1 = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - v_d0) / V(0.25))})}) * V(0.35));
                V v_k2 = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((((v_lt - v_d0) - V(0.25)) - (v_cut[L"dur"_k] * V(0.08))) / V(0.3))})}) * V(0.65));
                V v_k = (v_k1 + v_k2);
                V v_bw = ((v_m[L"w"_k] + (v_size * V(0.4))) * (V(1) - v_k));
                if(V(v_bw > V(0.5))){
                    v_env.invoke(L"rect"_k, {((v_mx - (v_size * V(0.2))) + ((v_m[L"w"_k] + (v_size * V(0.4))) * v_k)), ((v_ly - (v_m[L"h"_k] / V(2))) - (v_size * V(0.12))), v_bw, (v_m[L"h"_k] + (v_size * V(0.24))), v_barC, v_inA, V(false)});
                }
            }
            if(v_Pm[L"stamp"_k]){
                V v_at = (v_cut[L"dur"_k] * V(0.45));
                V v_q = root[L"clamp"_k]({((v_lt - v_at) / V(0.12))});
                if(V(v_q > V(0))){
                    V v_sc2 = (V(1.6) - (V(0.6) * v_E[L"outCubic"_k]({v_q})));
                    V v_a = ((minimum({V(1), (v_q * V(2))}) * v_out) * V(0.85));
                    V v_ss = (v_fs * V(1.6));
                    V v_word = L"CLASSIFIED"_v;
                    V v_tw = root[L"measure"_k]({record({{L"text"_k, v_word}, {L"font"_k, v_mono}, {L"size"_k, v_ss}, {L"track"_k, V(0.2)}})})[L"w"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {((v_W - v_mx) - (v_tw * V(0.55))), (v_H * V(0.8))});
                    v_ctx.invoke(L"rotate"_k, {(v_Pm[L"stampAng"_k] * root[L"DEG"_k])});
                    v_ctx.invoke(L"scale"_k, {v_sc2, v_sc2});
                    v_env.invoke(L"rrect"_k, {(((-v_tw) / V(2)) - (v_ss * V(0.5))), ((-v_ss) * V(0.9)), (v_tw + v_ss), (v_ss * V(1.8)), (v_ss * V(0.2)), V(nullptr), v_a, V(false), v_sc[L"accent"_k], maximum({V(2), (v_ss * V(0.1))})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_word}, {L"font"_k, v_mono}, {L"size"_k, v_ss}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.2)}})});
                    v_ctx.invoke(L"restore"_k);
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"hrStaticTv"_v, record({
        {L"name"_k, L"砂嵐のテレビ"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"circle"_v},
        {L"fits"_k, formula([=](Arguments args92) mutable -> V {
            V v_n = args92[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args93) mutable -> V {
            V v_rng = args93[0];
            V v_cut = args93[1];
            V v_st = args93[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"off"_k, v_rng.invoke(L"range"_k, {(-V(0.06)), V(0.06)})}, {L"tune"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.5)})}, {L"ant"_k, v_rng.invoke(L"range"_k, {V(18), V(34)})}});
        })},
        {L"render"_k, formula([=](Arguments args94) mutable -> V {
            V v_env = args94[0];
            V item95 = v_env;
            V v_W = item95[L"W"_k];
            V v_H = item95[L"H"_k];
            V v_sc = item95[L"sc"_k];
            V v_ctx = item95[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_out = v_tout({v_env});
            V v_inA = v_tin({v_env, V(0), V(0.3)});
            V v_tw = minimum({(v_W * (v_port ? V(0.86) : V(0.62))), ((v_H * (v_port ? V(0.5) : V(0.8))) * V(1.3))});
            V v_th = (v_tw / V(1.3));
            V v_cx = ((v_W / V(2)) + (v_Pm[L"off"_k] * v_W));
            V v_cy = ((v_H / V(2)) + (v_th * V(0.06)));
            V v_body = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], (v_isDark({v_sc[L"bg"_k]}) ? V(0.13) : V(0.22))});
            V v_edge = root[L"mix"_k]({v_body, v_sc[L"fg"_k], V(0.3)});
            V v_lw = maximum({V(1), (v_u * V(0.0018))});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, (v_th * V(0.3)), v_cx, v_cy, (maximum({v_W, v_H}) * V(0.7))});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_lightOf({v_sc}), ((V(0.1) * v_inA) * v_out).invoke(L"toFixed"_k, {V(3)})})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_lightOf({v_sc}), V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            }
            V v_top = (v_cy - (v_th / V(2)));
            V sourceentry96 = list({(-V(1)), V(1)});
            for(V entry96 : sourceentry96.each()){
                verifyBudget();
                V v_sg = entry96;
                V v_a = (((V(90) + (v_sg * v_Pm[L"ant"_k])) + (V(std::sin((((v_env[L"ltb"_k] * V(0.7)) + v_sg)).number())) * V(1.5))) * root[L"DEG"_k]);
                v_env.invoke(L"line"_k, {list({list({v_cx, v_top}), list({(v_cx - ((V(std::cos((v_a).number())) * v_th) * V(0.45))), (v_top - ((V(std::sin((v_a).number())) * v_th) * V(0.45)))})}), v_edge, (v_lw * V(2)), (v_inA * v_out), V(false)});
            }
            v_env.invoke(L"rrect"_k, {(v_cx - (v_tw / V(2))), v_top, v_tw, v_th, (v_th * V(0.08)), v_body, (v_inA * v_out), V(false), v_edge, (v_lw * V(1.5))});
            V v_sw = (v_tw * V(0.72));
            V v_sh = (v_th * V(0.78));
            V v_sx0 = ((v_cx - (v_tw / V(2))) + (v_tw * V(0.05)));
            V v_sy0 = (v_top + (v_th * V(0.11)));
            V v_kx = ((v_sx0 + v_sw) + (((v_tw - v_sw) - (v_tw * V(0.05))) / V(2)));
            for(V v_k = V(0); V(v_k < V(2)); (v_k++)){
                verifyBudget();
                v_env.invoke(L"circle"_k, {v_kx, (v_top + (v_th * (V(0.25) + (v_k * V(0.2))))), (v_tw * V(0.035)), root[L"mix"_k]({v_body, v_sc[L"bg"_k], V(0.4)}), v_edge, v_lw, (v_inA * v_out), V(false)});
            }
            for(V v_k = V(0); V(v_k < V(5)); (v_k++)){
                verifyBudget();
                v_env.invoke(L"line"_k, {list({list({(v_kx - (v_tw * V(0.04))), (v_top + (v_th * (V(0.62) + (v_k * V(0.05)))))}), list({(v_kx + (v_tw * V(0.04))), (v_top + (v_th * (V(0.62) + (v_k * V(0.05)))))})}), v_edge, v_lw, ((v_inA * v_out) * V(0.8)), V(false)});
            }
            v_env.invoke(L"rect"_k, {(v_cx - (v_tw * V(0.36))), (v_top + v_th), (v_tw * V(0.05)), (v_th * V(0.06)), v_body, (v_inA * v_out), V(false)});
            v_env.invoke(L"rect"_k, {(v_cx + (v_tw * V(0.31))), (v_top + v_th), (v_tw * V(0.05)), (v_th * V(0.06)), v_body, (v_inA * v_out), V(false)});
            V v_scr = root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.6)});
            v_env.invoke(L"rrect"_k, {v_sx0, v_sy0, v_sw, v_sh, (v_sh * V(0.1)), v_scr, v_inA, V(false)});
            V v_tune = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.15)) / (v_cut[L"dur"_k] * v_Pm[L"tune"_k]))})});
            V v_burst = (V(root[L"r"_k]({v_s, v_env[L"step"_k], V(91)}) < V(0.06)) ? V(0.35) : V(0));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(v_sx0 + (v_sh * V(0.03))), (v_sy0 + (v_sh * V(0.03))), (v_sw - (v_sh * V(0.06))), (v_sh - (v_sh * V(0.06)))});
                v_ctx.invoke(L"clip"_k);
                v_drawNoise({v_env, v_sx0, v_sy0, v_sw, v_sh, (((V(0.85) - (V(0.6) * v_tune)) + v_burst) * v_inA), v_env[L"step"_k], v_s});
                v_ctx.invoke(L"restore"_k);
            }
            V v_tc = (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > V(0.5)) ? v_sc[L"fg"_k] : L"#FFFFFF"_v);
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_port ? V(5) : V(7))});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_sw * V(0.82)), (v_sh * V(0.6)), record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}})}), (v_sh * V(0.36))});
            V v_roll = ((((V(1) - v_tune) * v_sh) * V(0.08)) * V(std::sin(((v_env[L"ltb"_k] * V(23))).number())));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_sx0, v_sy0, v_sw, v_sh});
            v_ctx.invoke(L"clip"_k);
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_sx0 + (v_sw / V(2)))}, {L"y"_k, ((v_sy0 + (v_sh / V(2))) + v_roll)}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_tc}, {L"alpha"_k, (V(0.55) + (V(0.45) * v_tune))}})});
            v_ctx.invoke(L"restore"_k);
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_sp = maximum({V(3), (v_sh / V(70))});
                for(V v_y = v_sy0; V(v_y < (v_sy0 + v_sh)); (v_y += (v_sp * V(2)))){
                    verifyBudget();
                    v_env.invoke(L"rect"_k, {v_sx0, v_y, v_sw, (v_sp * V(0.5)), L"#000000"_v, (V(0.18) * v_inA), V(false)});
                }
                v_env.invoke(L"rrect"_k, {(v_sx0 + (v_sw * V(0.06))), (v_sy0 + (v_sh * V(0.05))), (v_sw * V(0.4)), (v_sh * V(0.12)), (v_sh * V(0.06)), root[L"rgba"_k]({L"#FFFFFF"_v, V(0.05)}), (v_inA * v_out), V(false)});
            }
            return (v_bb ? v_bb : v_box({v_sx0, v_sy0, (v_sx0 + v_sw), (v_sy0 + v_sh)}));
        })}
    })});
    v_reg({L"hrSpiritPhoto"_v, record({
        {L"name"_k, L"心霊写真"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"gloss"_v},
        {L"fits"_k, formula([=](Arguments args97) mutable -> V {
            V v_n = args97[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args98) mutable -> V {
            V v_rng = args98[0];
            V v_cut = args98[1];
            V v_st = args98[2];
            return record({{L"hand"_k, v_handOf({v_rng, v_st})}, {L"ang"_k, v_rng.invoke(L"range"_k, {(-V(5)), V(5)})}, {L"spot"_k, list({v_rng.invoke(L"range"_k, {V(0.25), V(0.75)}), v_rng.invoke(L"range"_k, {V(0.3), V(0.6)})})}, {L"win"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args99) mutable -> V {
            V v_env = args99[0];
            V item100 = v_env;
            V v_W = item100[L"W"_k];
            V v_H = item100[L"H"_k];
            V v_sc = item100[L"sc"_k];
            V v_ctx = item100[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_out = v_tout({v_env});
            V v_inA = v_tin({v_env, V(0), V(0.3)});
            V v_pw = (v_port ? (v_W * V(0.78)) : minimum({(v_W * V(0.46)), ((v_H * V(0.86)) * V(1.25))}));
            V v_ph = (v_pw / V(1.25));
            V v_pcx = (v_port ? (v_W / V(2)) : (V(v_Pm[L"side"_k] > V(0)) ? (v_W * V(0.3)) : (v_W * V(0.7))));
            V v_pcy = (v_port ? (v_H * V(0.33)) : (v_H * V(0.5)));
            V v_rad = (v_Pm[L"ang"_k] * root[L"DEG"_k]);
            V v_cs = V(std::cos((v_rad).number()));
            V v_sn = V(std::sin((v_rad).number()));
            V v_T = formula([=](Arguments args101) mutable -> V {
                V v_lx = args101[0];
                V v_ly = args101[1];
                return list({((v_pcx + (v_lx * v_cs)) - (v_ly * v_sn)), ((v_pcy + (v_lx * v_sn)) + (v_ly * v_cs))});
            });
            V v_border = root[L"mix"_k]({v_lightOf({v_sc}), v_sc[L"sub"_k], V(0.1)});
            V v_dark = root[L"mix"_k]({v_darkOf({v_sc}), L"#000000"_v, V(0.35)});
            V v_develop = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_lt / maximum({V(0.6), (v_cut[L"dur"_k] * V(0.35))}))})});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_pcx, v_pcy});
            v_ctx.invoke(L"rotate"_k, {v_rad});
            V v_bw = (v_u * V(0.018));
            v_env.invoke(L"rect"_k, {((((-v_pw) / V(2)) - v_bw) + (v_u * V(0.01))), ((((-v_ph) / V(2)) - v_bw) + (v_u * V(0.012))), (v_pw + (v_bw * V(2))), (v_ph + (v_bw * V(3))), L"#000000"_v, ((V(0.25) * v_inA) * v_out), V(false)});
            v_env.invoke(L"rect"_k, {(((-v_pw) / V(2)) - v_bw), (((-v_ph) / V(2)) - v_bw), (v_pw + (v_bw * V(2))), (v_ph + (v_bw * V(3.2))), v_border, (v_inA * v_out), V(false)});
            v_env.invoke(L"rect"_k, {((-v_pw) / V(2)), ((-v_ph) / V(2)), v_pw, v_ph, v_dark, (v_inA * v_out), V(false)});
            V v_mid = root[L"mix"_k]({v_dark, v_border, (V(0.22) * v_develop)});
            if(v_Pm[L"win"_k]){
                V v_wx = ((-v_pw) * V(0.3));
                V v_wy = ((-v_ph) * V(0.32));
                V v_ww = (v_pw * V(0.3));
                V v_wh = (v_ph * V(0.45));
                V v_lw = maximum({V(1), (v_u * V(0.004))});
                v_env.invoke(L"rect"_k, {v_wx, v_wy, v_ww, v_wh, root[L"mix"_k]({v_dark, v_border, (V(0.12) * v_develop)}), (v_inA * v_out), V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_wx + (v_ww / V(2))), v_wy}), list({(v_wx + (v_ww / V(2))), (v_wy + v_wh)})}), v_dark, v_lw, (v_inA * v_out), V(false)});
                v_env.invoke(L"line"_k, {list({list({v_wx, (v_wy + (v_wh / V(2)))}), list({(v_wx + v_ww), (v_wy + (v_wh / V(2)))})}), v_dark, v_lw, (v_inA * v_out), V(false)});
            }
            v_env.invoke(L"rect"_k, {((-v_pw) / V(2)), (v_ph * V(0.18)), v_pw, (v_ph * V(0.32)), v_mid, ((V(0.6) * v_inA) * v_out), V(false)});
            V v_spx = (((-v_pw) / V(2)) + (v_pw * v_Pm[L"spot"_k][V(0)]));
            V v_spy = (((-v_ph) / V(2)) + (v_ph * v_Pm[L"spot"_k][V(1)]));
            V v_sr = (v_pw * V(0.09));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_spx, v_spy, V(0), v_spx, v_spy, (v_sr * V(1.6))});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_border, (V(0.55) * v_develop).invoke(L"toFixed"_k, {V(3)})})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_border, V(0)})});
                (v_ctx.at(L"globalAlpha"_k) = (v_inA * v_out));
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_spx, v_spy});
                v_ctx.invoke(L"scale"_k, {V(0.75), V(1.25)});
                v_ctx.invoke(L"translate"_k, {(-v_spx), (-v_spy)});
                v_ctx.invoke(L"fillRect"_k, {(v_spx - (v_sr * V(2))), (v_spy - (v_sr * V(2))), (v_sr * V(4)), (v_sr * V(4))});
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"'"_v + v_fakeDate({v_s, L" "_v}).invoke(L"slice"_k, {V(2)}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ph * V(0.055))}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_pw / V(2)) - (v_ph * V(0.05)))}, {L"y"_k, ((v_ph / V(2)) - (v_ph * V(0.06)))}, {L"color"_k, root[L"fitContrast"_k]({v_sc[L"accent"_k], v_dark, V(3)})}, {L"alpha"_k, ((V(0.9) * v_develop) * v_out)}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.1)}})});
            V v_ringE = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - (v_cut[L"dur"_k] * V(0.3))) / V(0.5))})}) * v_out);
            if(V(v_ringE > V(0))){
                V v_pts = list({});
                V v_n = V(40);
                V v_rr = (v_sr * V(1.5));
                for(V v_i = V(0); V(v_i <= (v_n * V(1.15))); (v_i++)){
                    verifyBudget();
                    V v_a = (((v_i / v_n) * root[L"TAU"_k]) - V(1.2));
                    V v_w = ((V(1) + (V(0.12) * root[L"noise1"_k]({(v_i * V(0.3)), v_s}))) + ((v_i / v_n) * V(0.08)));
                    v_pts.invoke(L"push"_k, {list({(v_spx + (((V(std::cos((v_a).number())) * v_rr) * v_w) * V(0.8))), (v_spy + ((V(std::sin((v_a).number())) * v_rr) * v_w))})});
                }
                v_env.invoke(L"polyPartial"_k, {v_pts, v_ringE, v_sc[L"accent"_k], maximum({V(2), (v_u * V(0.005))}), V(0.95), V(false)});
            }
            v_ctx.invoke(L"restore"_k);
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_port ? V(7) : V(6))});
            V v_nx = (v_port ? (v_W / V(2)) : (V(v_Pm[L"side"_k] > V(0)) ? (v_W * V(0.76)) : (v_W * V(0.24))));
            V v_ny = (v_port ? (v_H * V(0.75)) : (v_H * V(0.5)));
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"hand"_k], (v_port ? (v_W * V(0.84)) : (v_W * V(0.38))), (v_H * (v_port ? V(0.26) : V(0.46))), record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.2)}})}), (v_H * V(0.14))});
            V item102 = v_T({(v_spx + ((v_sr * V(1.4)) * (v_port ? V(0.3) : v_Pm[L"side"_k]))), (v_spy + (v_sr * (v_port ? V(1.6) : V(0.3))))});
            V v_ax = item102[0u];
            V v_ay = item102[1u];
            V v_nm = root[L"measure"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"hand"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.02)}, {L"lead"_k, V(1.2)}})});
            V v_tx = (v_port ? v_nx : (v_nx - (v_Pm[L"side"_k] * ((v_nm[L"w"_k] / V(2)) + (v_size * V(0.35))))));
            V v_ty = (v_port ? ((v_ny - (v_nm[L"h"_k] / V(2))) - (v_size * V(0.35))) : v_ny);
            V v_ae = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(((v_lt - (v_cut[L"dur"_k] * V(0.3))) - V(0.35)) / V(0.35))})}) * v_out);
            if(V(v_ae > V(0))){
                V v_mx = (((v_ax + v_tx) / V(2)) + (v_port ? (v_W * V(0.1)) : V(0)));
                V v_my = (((v_ay + v_ty) / V(2)) - (v_port ? V(0) : (v_H * V(0.1))));
                V v_pts = list({});
                for(V v_i = V(0); V(v_i <= V(16)); (v_i++)){
                    verifyBudget();
                    V v_k = (v_i / V(16));
                    v_pts.invoke(L"push"_k, {list({(((((V(1) - v_k) * (V(1) - v_k)) * v_ax) + (((V(2) * v_k) * (V(1) - v_k)) * v_mx)) + ((v_k * v_k) * v_tx)), (((((V(1) - v_k) * (V(1) - v_k)) * v_ay) + (((V(2) * v_k) * (V(1) - v_k)) * v_my)) + ((v_k * v_k) * v_ty))})});
                }
                v_env.invoke(L"polyPartial"_k, {v_pts.invoke(L"slice"_k).invoke(L"reverse"_k), v_ae, v_sc[L"accent"_k], maximum({V(2), (v_u * V(0.004))}), V(0.9), V(false)});
                if(V(v_ae > V(0.95))){
                    V item103 = v_pts[V(0)];
                    V v_x1 = item103[0u];
                    V v_y1 = item103[1u];
                    V item104 = v_pts[V(2)];
                    V v_x2 = item104[0u];
                    V v_y2 = item104[1u];
                    V v_an = V(std::atan2(((v_y1 - v_y2)).number(), ((v_x1 - v_x2)).number()));
                    V v_L = (v_u * V(0.03));
                    v_env.invoke(L"line"_k, {list({list({(v_x1 + (V(std::cos(((v_an + V(2.6))).number())) * v_L)), (v_y1 + (V(std::sin(((v_an + V(2.6))).number())) * v_L))}), list({v_x1, v_y1}), list({(v_x1 + (V(std::cos(((v_an - V(2.6))).number())) * v_L)), (v_y1 + (V(std::sin(((v_an - V(2.6))).number())) * v_L))})}), v_sc[L"accent"_k], maximum({V(2), (v_u * V(0.004))}), V(0.9), V(false)});
                }
            }
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"hand"_k]}, {L"size"_k, v_size}, {L"x"_k, v_nx}, {L"y"_k, v_ny}, {L"track"_k, V(0.02)}, {L"lead"_k, V(1.2)}, {L"rot"_k, ((-v_Pm[L"ang"_k]) * V(0.4))}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    })});
    v_reg({L"hrWrongShadow"_v, record({
        {L"name"_k, L"影が違う"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stack"_v},
        {L"fits"_k, formula([=](Arguments args105) mutable -> V {
            V v_n = args105[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args106) mutable -> V {
            V v_rng = args106[0];
            V v_cut = args106[1];
            V v_st = args106[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(1.5), V(1.9)})}, {L"turn"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.65)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"lean"_k, v_rng.invoke(L"range"_k, {V(4), V(9)})}});
        })},
        {L"render"_k, formula([=](Arguments args107) mutable -> V {
            V v_env = args107[0];
            V item108 = v_env;
            V v_W = item108[L"W"_k];
            V v_H = item108[L"H"_k];
            V v_sc = item108[L"sc"_k];
            V v_ctx = item108[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_port ? V(4) : V(7))});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.1)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.66)), (v_H * V(0.26)), v_o}), (v_H * V(0.16))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_cy = ((v_H * V(0.66)) - (v_m[L"h"_k] * V(0.2)));
            V v_out = v_tout({v_env});
            V v_on = (V(v_lt < V(0.08)) ? V(0) : (V(v_lt < V(0.16)) ? V(1) : (V(v_lt < V(0.24)) ? V(0.25) : V(1))));
            V v_flick = (V(root[L"r"_k]({v_s, v_env[L"step"_k], V(101)}) < V(0.04)) ? V(0.5) : V(1));
            V v_L = ((v_on * v_flick) * v_out);
            V v_shS = minimum({(v_size * v_Pm[L"k"_k]), root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.92)), (v_H * V(0.42)), v_o})});
            V v_shM = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_shS}}), v_o})});
            V v_sy = maximum({((v_H * V(0.06)) + (v_shM[L"h"_k] / V(2))), ((v_cy - (v_m[L"h"_k] * V(0.5))) - (v_shM[L"h"_k] * V(0.42)))});
            if(([&](V t)->V{return bool(t) ? V(v_L > V(0)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                V v_pool = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.16)}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.5)}));
                V v_R = (maximum({v_shM[L"w"_k], (v_shS * V(2.2))}) * V(0.75));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_W / V(2)), v_sy});
                v_ctx.invoke(L"scale"_k, {V(1), V(0.72)});
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {V(0), V(0), V(0), V(0), V(0), v_R});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_pool, v_L})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_pool, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {(-v_R), (-v_R), (v_R * V(2)), (v_R * V(2))});
                v_ctx.invoke(L"restore"_k);
                V v_t = v_env[L"ltb"_k];
                V v_d = v_cut[L"dur"_k];
                V v_turn = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - (v_d * v_Pm[L"turn"_k])) / V(0.5))})});
                V v_sxk = (V(1) - (V(2) * v_turn));
                V v_twitch = (V(root[L"r"_k]({v_s, (v_env[L"step"_k] >> V(1)), V(102)}) < V(0.05)) ? (root[L"rs"_k]({v_s, v_env[L"step"_k], V(103)}) * V(8)) : V(0));
                V v_shC = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.55)}) : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.28)}));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_shS}, {L"x"_k, ((v_W / V(2)) + ((root[L"noise1"_k]({(v_t * V(0.35)), v_s}) * v_size) * V(0.5)))}, {L"y"_k, (v_sy + ((root[L"noise1"_k]({(v_t * V(0.3)), (v_s + V(2))}) * v_size) * V(0.1)))}, {L"track"_k, V(0.05)}, {L"lead"_k, V(1.1)}, {L"sx"_k, (V(V(std::abs((v_sxk).number())) < V(0.04)) ? V(0.04) : v_sxk)}, {L"rot"_k, (((v_Pm[L"dir"_k] * v_Pm[L"lean"_k]) * root[L"noise1"_k]({((v_t * V(0.25)) + V(3)), (v_s + V(4))})) + v_twitch)}, {L"skew"_k, (root[L"noise1"_k]({(v_t * V(0.2)), (v_s + V(5))}) * V(10))}, {L"color"_k, v_shC}, {L"alpha"_k, (V(0.85) * v_L)}, {L"blur"_k, (v_env[L"allowFilter"_k] ? (v_shS * V(0.03)) : V(0))}, {L"ghost"_k, V(false)}})});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_cy}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
            V v_fe = (v_tin({v_env, V(0.1), V(0.5)}) * v_out);
            if(V(v_fe > V(0))){
                v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - ((v_m[L"w"_k] * V(0.8)) * v_fe)), ((v_cy + (v_m[L"h"_k] / V(2))) + (v_size * V(0.2)))}), list({((v_W / V(2)) + ((v_m[L"w"_k] * V(0.8)) * v_fe)), ((v_cy + (v_m[L"h"_k] / V(2))) + (v_size * V(0.2)))})}), v_sc[L"sub"_k], maximum({V(1), (v_size * V(0.012))}), V(0.5), V(false)});
            }
            return v_bb;
        })}
    })});
}
}
