// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_horrorA
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_horrorA(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2horrorA"_v;
    V v_TAGS = list({L"horror"_v});
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_TAU = root[L"TAU"_k];
    V v_DEG = root[L"DEG"_k];
    V v_regL = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, v_def, v_P});
    });
    V v_regD = formula([=](Arguments args2) mutable -> V {
        V v_key = args2[0];
        V v_def = args2[1];
        return root[L"register"_k]({L"decor"_v, v_key, v_def, v_P});
    });
    V v_U = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_isPort = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return V(v_env[L"H"_k] > (v_env[L"W"_k] * V(1.08)));
    });
    V v_strip = formula([=](Arguments args5) mutable -> V {
        V v_t = args5[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_hasLatin = formula([=](Arguments args6) mutable -> V {
        V v_t = args6[0];
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_t});
    });
    V v_flat = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        return (v_hasLatin({v_t}) ? string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}) : v_strip({v_t}));
    });
    V v_fontsOf = formula([=](Arguments args8) mutable -> V {
        V v_st = args8[0];
        V v_roles = args8[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_monoF = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_handOf = formula([=](Arguments args10) mutable -> V {
        V v_rng = args10[0];
        V v_st = args10[1];
        return (([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.7)}) : t;})(([&](V t)->V{return bool(t) ? root[L"FONTS"_k][L"klee"_k] : t;})(root[L"FONTS"_k])) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v})})}));
    });
    V v_tin = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_d = fallback(args11[1], V(0));
        V v_len = fallback(args11[2], V(0.4));
        V v_ease = fallback(args11[3], v_E[L"outCubic"_k]);
        return v_ease({v_clamp({((v_env[L"lt"_k] - v_d) / maximum({V(0.01), v_len}))})});
    });
    V v_tout = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_UB = root[L"unionBB"_k];
    V v_pad2 = formula([=](Arguments args13) mutable -> V {
        V v_n = args13[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_wrap = formula([=](Arguments args14) mutable -> V {
        V v_v = args14[0];
        V v_m = args14[1];
        return (((v_v % v_m) + v_m) % v_m);
    });
    V v_isDark = formula([=](Arguments args15) mutable -> V {
        V v_c = args15[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_lightOf = formula([=](Arguments args16) mutable -> V {
        V v_sc = args16[0];
        return (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > root[L"lum"_k]({v_sc[L"bg"_k]})) ? v_sc[L"fg"_k] : v_sc[L"bg"_k]);
    });
    V v_darkOf = formula([=](Arguments args17) mutable -> V {
        V v_sc = args17[0];
        return (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > root[L"lum"_k]({v_sc[L"bg"_k]})) ? v_sc[L"bg"_k] : v_sc[L"fg"_k]);
    });
    V v_nightC = formula([=](Arguments args18) mutable -> V {
        V v_sc = args18[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_isDark({v_sc[L"bg"_k]}) ? V(0.72) : V(0.9))});
    });
    V v_dimC = formula([=](Arguments args19) mutable -> V {
        V v_sc = args19[0];
        V v_k = args19[1];
        return (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], v_k}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_k * V(1.1))}));
    });
    V v_glowC = formula([=](Arguments args20) mutable -> V {
        V v_sc = args20[0];
        return (v_isDark({v_sc[L"bg"_k]}) ? v_lightOf({v_sc}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.85)}));
    });
    V v_onCol = formula([=](Arguments args21) mutable -> V {
        V v_sc = args21[0];
        V v_fill = args21[1];
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry22 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"sub"_k]});
        for(V entry22 : sourceentry22.each()){
            verifyBudget();
            V v_c = entry22;
            if(([&](V t)->V{return bool(t) ? t : V(v_c == v_fill);})(V(!v_c))){
                continue;
            }
            V v_k = root[L"contrast"_k]({v_c, v_fill});
            if(V(v_k > v_bv)){
                (v_bv = v_k);
                (v_best = v_c);
            }
        }
        return (V(v_bv >= V(3)) ? v_best : (V(root[L"lum"_k]({v_fill}) > V(0.5)) ? L"#111111"_v : L"#FFFFFF"_v));
    });
    V v_lamp = formula([=](Arguments args23) mutable -> V {
        V v_t = args23[0];
        V v_seed = args23[1];
        V v_rate = fallback(args23[2], V(1));
        V v_st = V(std::floor(((v_t * V(24))).number()));
        V v_run = (v_st >> V(2));
        if(V(root[L"r"_k]({v_seed, v_run, V(7)}) < (V(0.1) * v_rate))){
            return (V(root[L"r"_k]({v_seed, v_st, V(8)}) < V(0.5)) ? V(0.15) : V(0.55));
        }
        return (V(0.88) + (V(0.12) * root[L"r"_k]({v_seed, v_st, V(9)})));
    });
    V v_slots = formula([=](Arguments args24) mutable -> V {
        V v_it = args24[0];
        V v_lay = root[L"layoutText"_k]({assign({record(), v_it, record({{L"charFns"_k, V(nullptr)}, {L"charFn"_k, V(nullptr)}, {L"_lay"_k, V(nullptr)}})})});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry25 = v_lay;
        for(V entry25 : sourceentry25.each()){
            verifyBudget();
            V v_g = entry25;
            if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                continue;
            }
            v_out.invoke(L"push"_k, {record({{L"ch"_k, v_g[L"ch"_k]}, {L"x"_k, (v_it[L"x"_k] + (v_g[L"x"_k] * v_sx))}, {L"y"_k, (v_it[L"y"_k] + (v_g[L"y"_k] * v_sy))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}})});
        }
        return v_out;
    });
    V v_center = formula([=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        V v_bb = args26[1];
        return ([&](V t)->V{return bool(t) ? t : record({{L"x0"_k, (v_env[L"W"_k] * V(0.35))}, {L"x1"_k, (v_env[L"W"_k] * V(0.65))}, {L"y0"_k, (v_env[L"H"_k] * V(0.4))}, {L"y1"_k, (v_env[L"H"_k] * V(0.6))}, {L"cx"_k, (v_env[L"W"_k] / V(2))}, {L"cy"_k, (v_env[L"H"_k] / V(2))}});})(v_bb);
    });
    V v_overlaps = formula([=](Arguments args27) mutable -> V {
        V v_bb = args27[0];
        V v_x0 = args27[1];
        V v_y0 = args27[2];
        V v_x1 = args27[3];
        V v_y1 = args27[4];
        V v_pad = fallback(args27[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    V v_distBB = formula([=](Arguments args28) mutable -> V {
        V v_bb = args28[0];
        V v_x = args28[1];
        V v_y = args28[2];
        return V(std::hypot((maximum({(v_bb[L"x0"_k] - v_x), V(0), (v_x - v_bb[L"x1"_k])})).number(), (maximum({(v_bb[L"y0"_k] - v_y), V(0), (v_y - v_bb[L"y1"_k])})).number()));
    });
    V v_farSpot = formula([=](Arguments args29) mutable -> V {
        V v_env = args29[0];
        V v_bb = args29[1];
        V v_s = args29[2];
        V v_k = args29[3];
        V v_mx = fallback(args29[4], V(0.08));
        V v_my = fallback(args29[5], V(0.1));
        V item30 = v_env;
        V v_W = item30[L"W"_k];
        V v_H = item30[L"H"_k];
        V v_best = list({(v_W * v_mx), (v_H * v_my)});
        V v_bd = (-V(1));
        for(V v_i = V(0); V(v_i < V(9)); (v_i++)){
            verifyBudget();
            V v_x = (v_W * (v_mx + ((V(1) - (V(2) * v_mx)) * root[L"r"_k]({v_s, v_k, v_i, V(1)}))));
            V v_y = (v_H * (v_my + ((V(1) - (V(2) * v_my)) * root[L"r"_k]({v_s, v_k, v_i, V(2)}))));
            V v_d = v_distBB({v_bb, v_x, v_y});
            if(V(v_d > v_bd)){
                (v_bd = v_d);
                (v_best = list({v_x, v_y}));
            }
        }
        return record({{L"x"_k, v_best[V(0)]}, {L"y"_k, v_best[V(1)]}, {L"d"_k, v_bd}});
    });
    V v_linesOf = formula([=](Arguments args31) mutable -> V {
        V v_env = args31[0];
        V v_raw = args31[1];
        V v_perL = args31[2];
        V v_perP = args31[3];
        return root[L"splitLines"_k]({v_raw, (v_isPort({v_env}) ? v_perP : v_perL)});
    });
    v_regL({L"hzKeyhole"_v, record({
        {L"name"_k, L"鍵穴"_v},
        {L"en"_k, L"Keyhole"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"circle"_v},
        {L"fits"_k, formula([=](Arguments args32) mutable -> V {
            V v_n = args32[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args33) mutable -> V {
            V v_rng = args33[0];
            V v_cut = args33[1];
            V v_st = args33[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"sh"_k, v_rng.invoke(L"range"_k, {V(0.36), V(0.6)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"dr"_k, v_rng.invoke(L"range"_k, {V(0.5), V(1)})}, {L"pass"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}});
        })},
        {L"render"_k, formula([=](Arguments args34) mutable -> V {
            V v_env = args34[0];
            V item35 = v_env;
            V v_W = item35[L"W"_k];
            V v_H = item35[L"H"_k];
            V v_sc = item35[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_ctx = v_env[L"ctx"_k];
            V v_lt = v_env[L"lt"_k];
            V v_R = minimum({(v_W * V(0.42)), (v_H * V(0.32))});
            V v_cx = (v_W / V(2));
            V v_cy = ((v_H / V(2)) - (v_R * V(0.4)));
            V v_raw = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_raw});
            V v_text = root[L"splitLines"_k]({v_raw, (v_hasLatin({v_raw}) ? V(8) : (V(v_n <= V(3)) ? V(3) : (V(v_n <= V(8)) ? V(4) : (V(v_n <= V(12)) ? V(5) : V(6)))))});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_R * V(1.36)), (v_R * V(1.12)), v_o}), (v_R * V(0.85))});
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return v_bb;
            }
            V v_dk = v_nightC({v_sc});
            V v_k = (v_tin({v_env, V(0), V(0.55)}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            V v_ox = (((root[L"noise1"_k]({(v_env[L"ltb"_k] * V(0.45)), (v_s + V(1))}) * v_R) * V(0.07)) * v_Pm[L"dr"_k]);
            V v_oy = (((root[L"noise1"_k]({(v_env[L"ltb"_k] * V(0.4)), (v_s + V(2))}) * v_R) * V(0.05)) * v_Pm[L"dr"_k]);
            if(v_Pm[L"pass"_k]){
                V v_p = ((v_lt - (v_cut[L"dur"_k] * v_Pm[L"sh"_k])) / V(0.9));
                if(([&](V t)->V{return bool(t) ? V(v_p < V(1)) : t;})(V(v_p > V(0)))){
                    V v_x = (v_cx + (v_Pm[L"dir"_k] * v_lerp({((-v_R) * V(1.7)), (v_R * V(1.7)), v_p})));
                    v_env.invoke(L"rect"_k, {(v_x - (v_R * V(0.55))), (v_cy - (v_R * V(1.2))), (v_R * V(1.1)), (v_R * V(3.4)), v_dk, V(0.4), V(false)});
                    v_env.invoke(L"rect"_k, {(v_x - (v_R * V(0.36))), (v_cy - (v_R * V(1.2))), (v_R * V(0.72)), (v_R * V(3.4)), v_dk, V(0.5), V(false)});
                }
            }
            V v_phi = V(24);
            V v_hx = (v_cx + v_ox);
            V v_hy = (v_cy + v_oy);
            V v_path = formula([=](Arguments args36) mutable -> V {
                V v_q = args36[0];
                v_ctx.invoke(L"moveTo"_k, {(v_hx + ((V(std::sin(((v_phi * v_DEG)).number())) * v_R) * v_q)), (v_hy + ((V(std::cos(((v_phi * v_DEG)).number())) * v_R) * v_q))});
                v_ctx.invoke(L"arc"_k, {v_hx, v_hy, (v_R * v_q), ((V(90) - v_phi) * v_DEG), ((V(90) + v_phi) * v_DEG), V(true)});
                v_ctx.invoke(L"lineTo"_k, {(v_hx - ((v_R * V(0.62)) * v_q)), (v_hy + ((v_R * V(1.86)) * v_q))});
                v_ctx.invoke(L"lineTo"_k, {(v_hx + ((v_R * V(0.62)) * v_q)), (v_hy + ((v_R * V(1.86)) * v_q))});
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"fillStyle"_k) = v_dk);
            (v_ctx.at(L"globalAlpha"_k) = V(0.965));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(-v_W), (-v_H), (v_W * V(3)), (v_H * V(3))});
            v_path({v_k});
            v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
            if(V(v_k > V(0.02))){
                (v_ctx.at(L"globalAlpha"_k) = (V(0.8) * v_k));
                (v_ctx.at(L"strokeStyle"_k) = root[L"mix"_k]({v_dk, v_lightOf({v_sc}), V(0.42)}));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), (v_U({v_env}) * V(0.004))}));
                v_ctx.invoke(L"beginPath"_k);
                v_path({v_k});
                v_ctx.invoke(L"stroke"_k);
                (v_ctx.at(L"globalAlpha"_k) = (V(0.3) * v_k));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U({v_env}) * V(0.002))}));
                v_ctx.invoke(L"beginPath"_k);
                v_path({(v_k * V(1.07))});
                v_ctx.invoke(L"stroke"_k);
            }
            v_ctx.invoke(L"restore"_k);
            return v_bb;
        })}
    })});
    v_regL({L"hzEmptyRoom"_v, record({
        {L"name"_k, L"広すぎる部屋"_v},
        {L"en"_k, L"Empty Room"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"editorial"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args37) mutable -> V {
            V v_n = args37[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args38) mutable -> V {
            V v_rng = args38[0];
            V v_cut = args38[1];
            V v_st = args38[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"vy"_k, v_rng.invoke(L"range"_k, {(-V(1)), V(1)})}, {L"door"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"open"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args39) mutable -> V {
            V v_env = args39[0];
            V item40 = v_env;
            V v_W = item40[L"W"_k];
            V v_H = item40[L"H"_k];
            V v_sc = item40[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_side = v_Pm[L"side"_k];
            V v_bx = (v_W * (V(0.5) - (v_side * (v_port ? V(0.14) : V(0.17)))));
            V v_by = (v_H * V(0.47));
            V v_bw = (v_W * (v_port ? V(0.13) : V(0.12)));
            V v_bh = (v_H * (v_port ? V(0.075) : V(0.14)));
            V v_edge = (V(v_side > V(0)) ? (v_W * V(0.94)) : (v_W * V(0.06)));
            V v_tw = (v_W * (V(v_W > (v_H * V(1.3))) ? V(0.32) : V(0.42)));
            V v_xin = (v_edge - (v_side * v_tw));
            V v_wallX = (v_bx + (v_side * v_bw));
            V v_cornerX = (V(v_side > V(0)) ? v_W : V(0));
            V v_f = v_clamp({((v_cornerX - v_xin) / (v_cornerX - v_wallX))});
            V v_yTop = ((v_by - v_bh) * v_f);
            V v_yBot = (v_H - ((v_H - (v_by + v_bh)) * v_f));
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(6), V(4)});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.2)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], v_tw, minimum({(v_H * V(0.24)), ((v_yBot - v_yTop) * V(0.8))}), v_o}), (v_H * V(0.15))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_slack = (maximum({V(0), (((v_yBot - v_yTop) * V(0.9)) - v_m[L"h"_k])}) / V(2));
            V v_ty = (((v_yTop + v_yBot) / V(2)) + ((v_Pm[L"vy"_k] * v_slack) * V(0.6)));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_col = v_dimC({v_sc, V(0.24)});
                V v_lw = maximum({V(1.2), (v_U({v_env}) * V(0.0022))});
                V v_e = v_tin({v_env, V(0), V(1), v_E[L"inOutCubic"_k]});
                V v_out = v_tout({v_env});
                V v_back = list({list({(v_bx - v_bw), (v_by - v_bh)}), list({(v_bx + v_bw), (v_by - v_bh)}), list({(v_bx + v_bw), (v_by + v_bh)}), list({(v_bx - v_bw), (v_by + v_bh)})});
                V v_cor = list({list({V(0), V(0)}), list({v_W, V(0)}), list({v_W, v_H}), list({V(0), v_H})});
                v_env.invoke(L"polyPartial"_k, {v_back.invoke(L"concat"_k, {list({v_back[V(0)]})}), v_e, v_col, v_lw, v_out, V(false)});
                for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                    verifyBudget();
                    v_env.invoke(L"polyPartial"_k, {list({v_back[v_i], v_cor[v_i]}), v_clamp({((v_e * V(1.3)) - V(0.3))}), v_col, v_lw, (v_out * V(0.85)), V(false)});
                }
                if(v_Pm[L"door"_k]){
                    V v_dw = (v_bw * V(0.36));
                    V v_dh = (v_bh * V(1.3));
                    V v_dx = ((v_bx - ((v_side * v_bw) * V(0.4))) - (v_dw / V(2)));
                    V v_dy = ((v_by + v_bh) - v_dh);
                    V v_op = (V(0.1) + (V(0.5) * v_E[L"inOutSine"_k]({v_clamp({((v_lt - (v_cut[L"dur"_k] * v_Pm[L"open"_k])) / V(1.6))})})));
                    V v_lv = ((v_lamp({v_env[L"t"_k], v_s, V(0.8)}) * v_e) * v_out);
                    v_env.invoke(L"line"_k, {list({list({v_dx, (v_by + v_bh)}), list({v_dx, v_dy}), list({(v_dx + v_dw), v_dy}), list({(v_dx + v_dw), (v_by + v_bh)})}), v_col, v_lw, (v_e * v_out), V(false)});
                    V v_L = v_glowC({v_sc});
                    V v_sx0 = (V(v_side > V(0)) ? v_dx : (v_dx + (v_dw * (V(1) - v_op))));
                    v_env.invoke(L"rect"_k, {v_sx0, (v_dy + v_lw), (v_dw * v_op), (v_dh - v_lw), v_L, (V(0.8) * v_lv), V(false)});
                    v_env.invoke(L"poly"_k, {list({list({v_sx0, (v_by + v_bh)}), list({(v_sx0 + (v_dw * v_op)), (v_by + v_bh)}), list({(((v_sx0 + (v_dw * v_op)) + ((v_side * v_bw) * V(0.5))) + (v_dw * v_op)), ((v_by + v_bh) + (((v_H - v_by) - v_bh) * V(0.3)))}), list({((v_sx0 + ((v_side * v_bw) * V(0.5))) - (v_dw * v_op)), ((v_by + v_bh) + (((v_H - v_by) - v_bh) * V(0.3)))})}), v_L, (V(0.07) * v_lv), V(false)});
                }
            }
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_edge - ((v_side * v_m[L"w"_k]) / V(2)))}, {L"y"_k, v_ty}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    v_regL({L"hzWrongCopy"_v, record({
        {L"name"_k, L"一行だけ違う"_v},
        {L"en"_k, L"Wrong Copy"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"graphic"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stack"_v},
        {L"fits"_k, formula([=](Arguments args41) mutable -> V {
            V v_n = args41[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args42) mutable -> V {
            V v_rng = args42[0];
            V v_cut = args42[1];
            V v_st = args42[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"k"_k, v_rng.invoke(L"int"_k, {V(3), V(5)})}, {L"wr"_k, v_rng({})}, {L"kind"_k, v_rng.invoke(L"pick"_k, {list({L"mirror"_v, L"reverse"_v, L"drop"_v, L"flip"_v})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.55)})}, {L"gi"_k, v_rng({})}});
        })},
        {L"render"_k, formula([=](Arguments args43) mutable -> V {
            V v_env = args43[0];
            V item44 = v_env;
            V v_W = item44[L"W"_k];
            V v_H = item44[L"H"_k];
            V v_sc = item44[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_port = v_isPort({v_env});
            V v_raw = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_raw});
            V v_unit = root[L"splitLines"_k]({v_raw, (v_port ? V(6) : V(14))});
            V v_L = v_unit.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_K = maximum({V(2), minimum({(v_Pm[L"k"_k] + (([&](V t)->V{return bool(t) ? V(v_L == V(1)) : t;})(v_port) ? V(1) : V(0))), (V(v_L == V(1)) ? V(6) : (V(v_L == V(2)) ? V(3) : V(2)))})});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.1)}});
            V v_size = minimum({root[L"fitSize"_k]({v_unit, v_Pm[L"font"_k], (v_W * V(0.84)), (((v_H * V(0.84)) / v_K) * V(0.8)), v_o}), (v_H * V(0.24))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_unit}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_rowH = minimum({((v_H * V(0.84)) / v_K), (v_m[L"h"_k] + (v_size * V(0.42)))});
            V v_y0 = ((v_H / V(2)) - ((v_rowH * (v_K - V(1))) / V(2)));
            V v_wr = (V(1) + minimum({(v_K - V(2)), V(std::floor(((v_Pm[L"wr"_k] * (v_K - V(1)))).number()))}));
            V v_kind = v_Pm[L"kind"_k];
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_kind == L"drop"_v);})(V(v_kind == L"reverse"_v)) : t;})(V(v_n < V(2)))){
                (v_kind = L"mirror"_v);
            }
            V v_ok = V(root[L"r"_k]({v_s, (v_env[L"step"_k] >> V(1)), V(5)}) < V(0.06));
            V v_bb = V(nullptr);
            for(V v_r = V(0); V(v_r < v_K); (v_r++)){
                verifyBudget();
                V v_it = assign({record({{L"text"_k, v_unit}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_y0 + (v_r * v_rowH))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_r}}), v_o});
                if(V(v_r == v_wr)){
                    if(v_Pm[L"acc"_k]){
                        (v_it.at(L"color"_k) = root[L"fitContrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k], V(3)}));
                    }
                    if(V(!v_ok)){
                        if(V(v_kind == L"mirror"_v)){
                            (v_it.at(L"sx"_k) = (-V(1)));
                        }else{
                            if(V(v_kind == L"flip"_v)){
                                (v_it.at(L"rot"_k) = V(180));
                            }else{
                                if(V(v_kind == L"reverse"_v)){
                                    (v_it.at(L"text"_k) = v_unit.invoke(L"split"_k, {L"\n"_v}).invoke(L"map"_k, {formula([&](Arguments args45) mutable -> V {
                                        V v_l = args45[0];
                                        return flatten({v_l}).invoke(L"reverse"_k).invoke(L"join"_k, {L""_v});
                                    })}).invoke(L"join"_k, {L"\n"_v}));
                                }else{
                                    V v_a = flatten({v_unit});
                                    V v_idx = list({});
                                    v_a.invoke(L"forEach"_k, {formula([&](Arguments args46) mutable -> V {
                                        V v_c = args46[0];
                                        V v_i = args46[1];
                                        if(([&](V t)->V{return bool(t) ? V(v_c != L" "_v) : t;})(V(v_c != L"\n"_v))){
                                            v_idx.invoke(L"push"_k, {v_i});
                                        }
                                        return {};
                                    })});
                                    V v_gi = v_idx[minimum({(v_idx[L"length"_k] - V(1)), V(std::floor(((v_Pm[L"gi"_k] * v_idx[L"length"_k])).number()))})];
                                    (v_a.at(v_gi) = (v_hasLatin({v_a[v_gi]}) ? L"_"_v : L"　"_v));
                                    (v_it.at(L"text"_k) = v_a.invoke(L"join"_k, {L""_v}));
                                }
                            }
                        }
                    }
                    if(V(root[L"r"_k]({v_s, (v_env[L"step"_k] >> V(2)), V(8)}) < V(0.22))){
                        (v_it.at(L"x"_k) += ((root[L"rs"_k]({v_s, (v_env[L"step"_k] >> V(2)), V(7)}) * v_size) * V(0.05)));
                    }
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            return v_bb;
        })}
    })});
    v_regL({L"hzHangSign"_v, record({
        {L"name"_k, L"傾いた吊り看板"_v},
        {L"en"_k, L"Crooked Sign"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v, L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args47) mutable -> V {
            V v_n = args47[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args48) mutable -> V {
            V v_rng = args48[0];
            V v_cut = args48[1];
            V v_st = args48[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"v"_k, v_rng.invoke(L"pick"_k, {list({L"snap"_v, L"snap"_v, L"two"_v})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1.2)})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {V(5), V(8.5)})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}});
        })},
        {L"render"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V item50 = v_env;
            V v_W = item50[L"W"_k];
            V v_H = item50[L"H"_k];
            V v_sc = item50[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_lt = v_env[L"lt"_k];
            V v_side = v_Pm[L"side"_k];
            V v_snap = V(v_Pm[L"v"_k] == L"snap"_v);
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(9), V(5)});
            V v_o = record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.15)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.6)), (v_H * V(0.3)), v_o}), (v_H * V(0.2))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            if(V((v_m[L"w"_k] + (v_size * V(1.3))) > (v_W * V(0.74)))){
                (v_size *= ((v_W * V(0.74)) / (v_m[L"w"_k] + (v_size * V(1.3)))));
                (v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})}));
            }
            V v_pw = (v_m[L"w"_k] + (v_size * V(1.3)));
            V v_ph = (v_m[L"h"_k] + (v_size * V(0.9)));
            V v_C0x = (v_W / V(2));
            V v_C0y = (v_H * V(0.55));
            V v_plate = ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"ink"_k]);
            V v_tc = v_onCol({v_sc, v_plate});
            V v_drop = (((-(v_H * V(0.95))) * (V(1) - v_E[L"outCubic"_k]({v_clamp({(v_lt / V(0.55))})}))) + ((v_H * V(1.15)) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_tr = v_env[L"ltb"_k];
            V v_dmp = (V(0.45) + (V(0.55) * V(std::exp((((-maximum({V(0), v_tr})) * V(0.5))).number()))));
            V v_phi = ((((v_Pm[L"amp"_k] * (v_snap ? V(2.4) : V(3.2))) * v_dmp) * V(std::sin((((v_tr * V(1.5)) + v_Pm[L"ph"_k])).number()))) * v_DEG);
            V v_a1x = ((v_side * v_pw) * V(0.32));
            V v_ay = ((-v_ph) / V(2));
            V v_Lw = ((v_C0y - (v_ph / V(2))) + V(12));
            V v_A1 = list({(v_C0x + v_a1x), (-V(12))});
            V v_A2 = list({(v_C0x - v_a1x), (-V(12))});
            V v_th;
            V v_cx;
            V v_cy;
            if(v_snap){
                (v_th = ((((((-v_side) * v_Pm[L"tilt"_k]) + ((v_phi / v_DEG) * V(1.6))) + ((V(std::sin((((v_tr * V(2.3)) + v_Pm[L"ph"_k])).number())) * V(0.7)) * v_dmp)) * v_DEG) + ((v_side * V(0.5)) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
                V v_qx = (v_A1[V(0)] + (V(std::sin((v_phi).number())) * v_Lw));
                V v_qy = (v_A1[V(1)] + (V(std::cos((v_phi).number())) * v_Lw));
                (v_cx = (v_qx - ((V(std::cos((v_th).number())) * v_a1x) - (V(std::sin((v_th).number())) * v_ay))));
                (v_cy = (v_qy - ((V(std::sin((v_th).number())) * v_a1x) + (V(std::cos((v_th).number())) * v_ay))));
            }else{
                (v_th = V(0));
                (v_cx = (v_C0x + (V(std::sin((v_phi).number())) * v_Lw)));
                (v_cy = (v_C0y + ((V(std::cos((v_phi).number())) - V(1)) * v_Lw)));
            }
            (v_cy += v_drop);
            V v_wp = formula([=](Arguments args51) mutable -> V {
                V v_lx = args51[0];
                V v_ly = args51[1];
                return list({((v_cx + (V(std::cos((v_th).number())) * v_lx)) - (V(std::sin((v_th).number())) * v_ly)), ((v_cy + (V(std::sin((v_th).number())) * v_lx)) + (V(std::cos((v_th).number())) * v_ly))});
            });
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_out = v_tout({v_env});
                V v_wc = v_dimC({v_sc, V(0.5)});
                V v_lw = maximum({V(1.2), (v_U({v_env}) * V(0.0028))});
                V v_q1 = v_wp({v_a1x, v_ay});
                V v_q2 = v_wp({(-v_a1x), v_ay});
                v_env.invoke(L"line"_k, {list({list({v_A1[V(0)], v_A1[V(1)]}), v_q1}), v_wc, v_lw, v_out, V(false)});
                if(v_snap){
                    V v_sw = ((V(std::sin((((v_tr * V(2.6)) + V(1))).number())) * V(9)) * v_DEG);
                    V v_sl = minimum({(v_H * V(0.13)), (v_Lw * V(0.3))});
                    v_env.invoke(L"line"_k, {list({list({v_A2[V(0)], v_A2[V(1)]}), list({(v_A2[V(0)] + (V(std::sin((v_sw).number())) * v_sl)), (v_A2[V(1)] + (V(std::cos((v_sw).number())) * v_sl))})}), v_wc, v_lw, (v_out * v_clamp({(v_lt / V(0.3))})), V(false)});
                    v_env.invoke(L"line"_k, {list({v_q2, list({(v_q2[V(0)] - ((v_side * v_size) * V(0.12))), (v_q2[V(1)] + (v_size * V(0.5)))})}), v_wc, v_lw, v_out, V(false)});
                }else{
                    v_env.invoke(L"line"_k, {list({list({v_A2[V(0)], v_A2[V(1)]}), v_q2}), v_wc, v_lw, v_out, V(false)});
                }
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
                v_ctx.invoke(L"rotate"_k, {v_th});
                (v_ctx.at(L"globalAlpha"_k) = v_out);
                (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({L"#000000"_v, V(0.25)}));
                v_ctx.invoke(L"fillRect"_k, {(((-v_pw) / V(2)) + (v_size * V(0.06))), (((-v_ph) / V(2)) + (v_size * V(0.08))), v_pw, v_ph});
                (v_ctx.at(L"fillStyle"_k) = v_plate);
                v_ctx.invoke(L"fillRect"_k, {((-v_pw) / V(2)), ((-v_ph) / V(2)), v_pw, v_ph});
                (v_ctx.at(L"strokeStyle"_k) = root[L"rgba"_k]({v_tc, V(0.45)}));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), (v_size * V(0.025))}));
                v_ctx.invoke(L"strokeRect"_k, {(((-v_pw) / V(2)) + (v_size * V(0.14))), (((-v_ph) / V(2)) + (v_size * V(0.14))), (v_pw - (v_size * V(0.28))), (v_ph - (v_size * V(0.28)))});
                (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_tc, V(0.7)}));
                V sourceentry52 = list({V(1), (-V(1))});
                for(V entry52 : sourceentry52.each()){
                    verifyBudget();
                    V v_sg = entry52;
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"arc"_k, {(v_sg * v_a1x), (v_ay + (v_size * V(0.07))), (v_size * V(0.035)), V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                }
                v_ctx.invoke(L"restore"_k);
            }
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"rot"_k, (v_th / v_DEG)}, {L"color"_k, v_tc}}), v_o})});
        })}
    })});
    v_regL({L"hzElevator"_v, record({
        {L"name"_k, L"存在しない階"_v},
        {L"en"_k, L"Wrong Floor"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v, L"editorial"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args53) mutable -> V {
            V v_n = args53[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args54) mutable -> V {
            V v_rng = args54[0];
            V v_cut = args54[1];
            V v_st = args54[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"v"_k, v_rng.invoke(L"pick"_k, {list({L"gap"_v, L"beyond"_v, L"below"_v})})}, {L"n0"_k, v_rng.invoke(L"int"_k, {V(5), V(7)})}, {L"stop"_k, v_rng.invoke(L"range"_k, {V(0.4), V(0.55)})}});
        })},
        {L"render"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V item56 = v_env;
            V v_W = item56[L"W"_k];
            V v_H = item56[L"H"_k];
            V v_sc = item56[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_mono = v_monoF({v_env});
            V v_labels = list({});
            V v_from;
            V v_to;
            if(V(v_Pm[L"v"_k] == L"gap"_v)){
                V v_g = (v_Pm[L"n0"_k] - V(2));
                for(V v_i = V(1); V(v_i <= v_Pm[L"n0"_k]); (v_i++)){
                    verifyBudget();
                    if(V(v_labels[L"length"_k] == v_g)){
                        v_labels.invoke(L"push"_k, {L""_v});
                    }
                    v_labels.invoke(L"push"_k, {string(v_i)});
                }
                (v_from = V(0));
                (v_to = v_g);
            }else{
                if(V(v_Pm[L"v"_k] == L"beyond"_v)){
                    for(V v_i = V(1); V(v_i <= v_Pm[L"n0"_k]); (v_i++)){
                        verifyBudget();
                        v_labels.invoke(L"push"_k, {string(v_i)});
                    }
                    v_labels.invoke(L"push"_k, {L""_v});
                    (v_from = maximum({V(0), (v_Pm[L"n0"_k] - V(4))}));
                    (v_to = v_Pm[L"n0"_k]);
                }else{
                    v_labels.invoke(L"push"_k, {L""_v, L"B1"_v});
                    for(V v_i = V(1); V(v_i < v_Pm[L"n0"_k]); (v_i++)){
                        verifyBudget();
                        v_labels.invoke(L"push"_k, {string(v_i)});
                    }
                    (v_from = minimum({(v_labels[L"length"_k] - V(1)), V(4)}));
                    (v_to = V(0));
                }
            }
            V v_N = v_labels[L"length"_k];
            V v_Ts = maximum({V(0.5), (v_cut[L"dur"_k] * v_Pm[L"stop"_k])});
            V v_arrived = V(v_lt >= v_Ts);
            V v_cur = round(v_lerp({v_from, v_to, v_E[L"inOutSine"_k]({v_clamp({(v_lt / v_Ts)})})}));
            V v_pitch = minimum({((v_W * V(0.84)) / v_N), (v_u * V(0.115))});
            V v_r = (v_pitch * V(0.34));
            V v_ry = (v_H * (v_port ? V(0.2) : V(0.17)));
            V v_x0 = ((v_W / V(2)) - ((v_pitch * (v_N - V(1))) / V(2)));
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(10), V(5)});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.18)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.76)), (v_H * V(0.4)), v_o}), (v_H * V(0.22))});
            V v_it = assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H * V(0.58))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_m = root[L"measure"_k]({v_it});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_out = v_tout({v_env});
                V v_col = v_dimC({v_sc, V(0.38)});
                V v_lw = maximum({V(1.2), (v_u * V(0.0024))});
                V v_L = v_lightOf({v_sc});
                V v_acc = root[L"fitContrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k], V(3)});
                V v_gap = (((v_m[L"w"_k] + (v_size * V(1.1))) * v_E[L"inOutCubic"_k]({v_clamp({(((v_lt - v_Ts) - V(0.15)) / V(0.8))})})) * v_out);
                V v_e0 = v_tin({v_env, V(0), V(0.5)});
                V v_yA = (v_ry + (v_pitch * V(0.9)));
                V v_yB = (v_H * V(0.95));
                V v_tY0 = ((v_it[L"y"_k] - (v_m[L"h"_k] / V(2))) - (v_size * V(0.25)));
                V v_tY1 = ((v_it[L"y"_k] + (v_m[L"h"_k] / V(2))) + (v_size * V(0.25)));
                V v_yE = (v_yA + ((v_yB - v_yA) * v_e0));
                V sourceentry57 = list({(-V(1)), V(1)});
                for(V entry57 : sourceentry57.each()){
                    verifyBudget();
                    V v_sg = entry57;
                    V v_x = ((v_W / V(2)) + ((v_sg * v_gap) / V(2)));
                    if(V(v_gap > (v_m[L"w"_k] + (v_size * V(0.4))))){
                        v_env.invoke(L"line"_k, {list({list({v_x, v_yA}), list({v_x, v_yE})}), v_col, v_lw, (V(0.8) * v_out), V(false)});
                    }else{
                        v_env.invoke(L"line"_k, {list({list({v_x, v_yA}), list({v_x, minimum({v_yE, v_tY0})})}), v_col, v_lw, (V(0.8) * v_out), V(false)});
                        if(V(v_yE > v_tY1)){
                            v_env.invoke(L"line"_k, {list({list({v_x, v_tY1}), list({v_x, v_yE})}), v_col, v_lw, (V(0.8) * v_out), V(false)});
                        }
                    }
                }
                v_env.invoke(L"line"_k, {list({list({(v_x0 - (v_pitch * V(0.7))), (v_ry + (v_pitch * V(0.62)))}), list({(v_x0 + (v_pitch * (v_N - V(0.3)))), (v_ry + (v_pitch * V(0.62)))})}), v_col, v_lw, (v_e0 * v_out), V(false)});
                for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                    verifyBudget();
                    V v_e = (v_tin({v_env, (v_i * V(0.04)), V(0.3)}) * v_out);
                    V v_x = (v_x0 + (v_i * v_pitch));
                    V v_lit = V(v_i == v_cur);
                    if(V(v_e <= V(0))){
                        continue;
                    }
                    if(v_labels[v_i]){
                        v_env.invoke(L"circle"_k, {v_x, v_ry, (v_r * (V(0.6) + (V(0.4) * v_e))), (v_lit ? v_L : V(nullptr)), v_col, v_lw, v_e, V(false)});
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_labels[v_i]}, {L"font"_k, v_mono}, {L"size"_k, (v_r * (V(v_labels[v_i][L"length"_k] > V(1)) ? V(0.8) : V(1)))}, {L"x"_k, v_x}, {L"y"_k, v_ry}, {L"color"_k, (v_lit ? v_darkOf({v_sc}) : v_col)}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})});
                    }else{
                        if(v_lit){
                            V v_fl = (v_arrived ? (V(root[L"r"_k]({v_s, v_env[L"step"_k], V(3)}) < V(0.14)) ? V(0.3) : V(1)) : V(1));
                            v_env.invoke(L"circle"_k, {v_x, v_ry, v_r, v_acc, V(nullptr), V(0), (v_e * v_fl), V(false)});
                            v_env.invoke(L"circle"_k, {v_x, v_ry, (v_r * V(1.5)), V(nullptr), v_acc, v_lw, (((v_e * v_fl) * V(0.35)) * (V(0.5) + (V(0.5) * V(std::sin(((v_env[L"ltb"_k] * V(5))).number()))))), V(false)});
                        }
                    }
                }
                V v_up = V(v_to > v_from);
                V v_ax = (v_x0 + (v_pitch * (v_N - V(0.05))));
                V v_ar = (v_r * V(0.7));
                V v_blink = (v_arrived ? V(0.25) : (V((v_env[L"step"_k] % V(8)) < V(5)) ? V(1) : V(0.2)));
                v_env.invoke(L"poly"_k, {(v_up ? list({list({v_ax, (v_ry - v_ar)}), list({(v_ax + v_ar), (v_ry + (v_ar * V(0.7)))}), list({(v_ax - v_ar), (v_ry + (v_ar * V(0.7)))})}) : list({list({v_ax, (v_ry + v_ar)}), list({(v_ax + v_ar), (v_ry - (v_ar * V(0.7)))}), list({(v_ax - v_ar), (v_ry - (v_ar * V(0.7)))})})), (v_arrived ? v_col : v_L), ((v_e0 * v_out) * v_blink), V(false)});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_regL({L"hzReflection"_v, record({
        {L"name"_k, L"遅れる水鏡"_v},
        {L"en"_k, L"Late Reflection"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stack"_v},
        {L"fits"_k, formula([=](Arguments args58) mutable -> V {
            V v_n = args58[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args59) mutable -> V {
            V v_rng = args59[0];
            V v_cut = args59[1];
            V v_st = args59[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"lag"_k, v_rng.invoke(L"range"_k, {V(0.4), V(0.8)})}, {L"rip"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1.3)})}, {L"odd"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.7)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}});
        })},
        {L"render"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V item61 = v_env;
            V v_W = item61[L"W"_k];
            V v_H = item61[L"H"_k];
            V v_sc = item61[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(10), V(5)});
            V v_o = record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.12)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * V(0.3)), v_o}), (v_H * V(0.2))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_y0 = (v_H * V(0.52));
            V v_out = v_tout({v_env});
            V v_gapY = (v_size * V(0.1));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_e = v_tin({v_env, V(0), V(0.6)});
                V v_dk = v_nightC({v_sc});
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_y0, V(0), v_H});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_dk, ((V(0.18) * v_e) * v_out).invoke(L"toFixed"_k, {V(3)})})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_dk, ((V(0.7) * v_e) * v_out).invoke(L"toFixed"_k, {V(3)})})});
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {V(0), v_y0, v_W, (v_H - v_y0)});
                v_ctx.invoke(L"restore"_k);
                V v_col = v_dimC({v_sc, V(0.35)});
                V v_lw = maximum({V(1), (v_U({v_env}) * V(0.002))});
                v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - ((v_W * V(0.5)) * v_e)), v_y0}), list({((v_W / V(2)) + ((v_W * V(0.5)) * v_e)), v_y0})}), v_col, v_lw, (V(0.7) * v_out), V(false)});
                for(V v_k = V(0); V(v_k < V(5)); (v_k++)){
                    verifyBudget();
                    V v_yy = (v_y0 + ((v_H - v_y0) * (V(0.2) + (V(0.16) * v_k))));
                    V v_ww = (v_W * root[L"rr"_k]({V(0.05), V(0.16), v_s, v_k, V(1)}));
                    V v_xx = v_wrap({((v_W * root[L"r"_k]({v_s, v_k, V(2)})) + (((v_env[L"ltb"_k] * v_W) * V(0.012)) * ((v_k % V(2)) ? V(1) : (-V(1))))), v_W});
                    v_env.invoke(L"line"_k, {list({list({(v_xx - (v_ww / V(2))), v_yy}), list({(v_xx + (v_ww / V(2))), v_yy})}), v_col, v_lw, ((V(0.35) * v_e) * v_out), V(false)});
                }
            }
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_y0 - (v_m[L"h"_k] / V(2))) - v_gapY)}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_k = V(0.82);
                V v_rh = (v_m[L"h"_k] * v_k);
                V v_NB = V(9);
                V v_top = (v_y0 + (v_gapY * V(0.8)));
                V v_N = maximum({V(1), root[L"glyphCount"_k]({v_text})});
                V v_aR = ((V(0.42) * v_out) * (V(1) - v_clamp({(v_env[L"pOut"_k] * V(2.2))})));
                V v_t0 = ((v_cut[L"inDur"_k] * V(0.5)) + v_Pm[L"lag"_k]);
                V v_dxAll = V(0);
                if(v_Pm[L"odd"_k]){
                    V v_q = ((v_lt - (v_cut[L"dur"_k] * v_Pm[L"at"_k])) / V(0.9));
                    if(([&](V t)->V{return bool(t) ? V(v_q < V(1)) : t;})(V(v_q > V(0)))){
                        (v_dxAll = ((((v_Pm[L"dir"_k] * v_size) * V(0.42)) * V(std::sin(((V(3.141592653589793) * v_q)).number()))) * (V(root[L"r"_k]({v_s, (v_env[L"step"_k] >> V(1)), V(9)}) < V(0.8)) ? V(1) : V(0.6))));
                    }
                }
                V v_refC = root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.15)});
                V v_cf = formula([=](Arguments args62) mutable -> V {
                    V v_i = args62[0];
                    V v_a = v_clamp({(((v_lt - v_t0) - (((v_i / v_N) * v_Pm[L"lag"_k]) * V(1.6))) / V(0.55))});
                    return (V(v_a <= V(0)) ? record({{L"hide"_k, V(true)}}) : record({{L"a"_k, v_a}}));
                });
                if(V(v_aR > V(0.004))){
                    for(V v_i = V(0); V(v_i < v_NB); (v_i++)){
                        verifyBudget();
                        V v_ya = (v_top + ((v_rh * v_i) / v_NB));
                        V v_dx = (((V(std::sin(((((v_env[L"ltb"_k] * V(1.7)) * v_Pm[L"rip"_k]) + (v_i * V(0.85)))).number())) * v_size) * V(0.05)) * (V(0.35) + (v_i / v_NB)));
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"rect"_k, {V(0), v_ya, v_W, ((v_rh / v_NB) + V(0.6))});
                        v_ctx.invoke(L"clip"_k);
                        v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (((v_W / V(2)) + v_dx) + v_dxAll)}, {L"y"_k, (v_top + (v_rh / V(2)))}, {L"sy"_k, (-v_k)}, {L"color"_k, v_refC}, {L"alpha"_k, (v_aR * (V(1) - ((V(0.7) * v_i) / v_NB)))}, {L"ghost"_k, V(false)}, {L"charFn"_k, v_cf}}), v_o})});
                        v_ctx.invoke(L"restore"_k);
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_regL({L"hzFogWindow"_v, record({
        {L"name"_k, L"曇り窓の指文字"_v},
        {L"en"_k, L"Fogged Window"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"busy"_k, V(true)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args63) mutable -> V {
            V v_n = args63[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args64) mutable -> V {
            V v_rng = args64[0];
            V v_cut = args64[1];
            V v_st = args64[2];
            return record({{L"font"_k, v_handOf({v_rng, v_st})}, {L"bar"_k, v_rng.invoke(L"range"_k, {V(0.22), V(0.3)})}, {L"drip"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.9)})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(2.5)), V(2.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V item66 = v_env;
            V v_W = item66[L"W"_k];
            V v_H = item66[L"H"_k];
            V v_sc = item66[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_mg = (v_u * V(0.07));
            V v_fx0 = v_mg;
            V v_fx1 = (v_W - v_mg);
            V v_fy0 = v_mg;
            V v_fy1 = (v_H - v_mg);
            V v_barY = (v_fy0 + ((v_fy1 - v_fy0) * v_Pm[L"bar"_k]));
            V v_barH = (v_u * V(0.022));
            V v_dk = v_darkOf({v_sc});
            V v_fogC = root[L"mix"_k]({v_dk, v_lightOf({v_sc}), V(0.46)});
            V v_inkC = root[L"mix"_k]({v_dk, L"#000000"_v, V(0.6)});
            V v_wallC = root[L"mix"_k]({v_dk, L"#000000"_v, V(0.4)});
            V v_inA = v_tin({v_env, V(0), V(0.3)});
            V v_out = v_tout({v_env});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_env.invoke(L"rect"_k, {V(0), V(0), v_W, v_H, v_wallC, v_inA, V(false)});
                v_env.invoke(L"rect"_k, {v_fx0, v_fy0, (v_fx1 - v_fx0), (v_fy1 - v_fy0), v_fogC, v_inA, V(false)});
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = v_inA);
                V sourceentry67 = list({list({V(0), v_fy0, V(0), (v_fy0 + (v_u * V(0.16)))}), list({V(0), v_fy1, V(0), (v_fy1 - (v_u * V(0.16)))}), list({v_fx0, V(0), (v_fx0 + (v_u * V(0.16))), V(0)}), list({v_fx1, V(0), (v_fx1 - (v_u * V(0.16))), V(0)})});
                for(V entry67 : sourceentry67.each()){
                    verifyBudget();
                    V item68 = entry67;
                    V v_xa = item68[0u];
                    V v_ya = item68[1u];
                    V v_xb = item68[2u];
                    V v_yb = item68[3u];
                    V v_g = v_ctx.invoke(L"createLinearGradient"_k, {v_xa, v_ya, v_xb, v_yb});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_inkC, V(0.4)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_inkC, V(0)})});
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {v_fx0, v_fy0, (v_fx1 - v_fx0), (v_fy1 - v_fy0)});
                }
                v_ctx.invoke(L"restore"_k);
                v_env.invoke(L"rect"_k, {v_fx0, (v_barY - (v_barH / V(2))), (v_fx1 - v_fx0), v_barH, v_wallC, v_inA, V(false)});
                v_env.invoke(L"rrect"_k, {v_fx0, v_fy0, (v_fx1 - v_fx0), (v_fy1 - v_fy0), V(2), V(nullptr), v_inA, V(false), root[L"mix"_k]({v_wallC, v_lightOf({v_sc}), V(0.18)}), maximum({V(2), (v_u * V(0.006))})});
            }
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(9), V(5)});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.2)}});
            V v_ah = ((v_fy1 - v_barY) - v_barH);
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], ((v_fx1 - v_fx0) * V(0.8)), (v_ah * V(0.56)), v_o}), (v_H * V(0.2))});
            V v_it = assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_barY + (v_barH / V(2))) + (v_ah * V(0.44)))}, {L"rot"_k, v_Pm[L"tilt"_k]}, {L"color"_k, v_inkC}}), v_o});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            if(([&](V t)->V{return bool(t) ? V(v_lt > (v_cut[L"inDur"_k] * V(0.7))) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                V v_sl = v_slots({v_it});
                V v_lim = (v_fy1 - (v_u * V(0.02)));
                V v_lw = maximum({V(1.5), (v_size * V(0.035))});
                for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(24)) : t;})(V(v_i < v_sl[L"length"_k])); (v_i++)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_s, v_i, V(11)}) > v_Pm[L"drip"_k])){
                        continue;
                    }
                    V v_g = v_sl[v_i];
                    V v_x = (v_g[L"x"_k] + ((root[L"rs"_k]({v_s, v_i, V(12)}) * v_g[L"w"_k]) * V(0.22)));
                    V v_yb = (v_g[L"y"_k] + (v_g[L"h"_k] * V(0.2)));
                    V v_gr = v_E[L"outCubic"_k]({v_clamp({(((v_lt - (v_cut[L"inDur"_k] * V(0.7))) - (root[L"r"_k]({v_s, v_i, V(13)}) * V(1.4))) / (V(2.2) + (root[L"r"_k]({v_s, v_i, V(14)}) * V(3))))})});
                    V v_Ld = minimum({((v_size * root[L"rr"_k]({V(0.5), V(1.7), v_s, v_i, V(15)})) * v_gr), (v_lim - v_yb)});
                    if(V(v_Ld < V(2))){
                        continue;
                    }
                    v_env.invoke(L"line"_k, {list({list({v_x, v_yb}), list({(v_x + (root[L"rs"_k]({v_s, v_i, V(16)}) * v_lw)), (v_yb + v_Ld)})}), v_inkC, (v_lw * root[L"rr"_k]({V(0.6), V(1), v_s, v_i, V(17)})), (V(0.85) * v_out), V(false)});
                    v_env.invoke(L"circle"_k, {(v_x + (root[L"rs"_k]({v_s, v_i, V(16)}) * v_lw)), (v_yb + v_Ld), (v_lw * V(0.75)), v_inkC, V(nullptr), V(0), (V(0.85) * v_out), V(false)});
                }
            }
            return v_bb;
        })}
    })});
    v_regL({L"hzVoicemail"_v, record({
        {L"name"_k, L"非通知の留守電"_v},
        {L"en"_k, L"Unknown Voicemail"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v, L"glitch"_v})})},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"pill"_v},
        {L"fits"_k, formula([=](Arguments args69) mutable -> V {
            V v_n = args69[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args70) mutable -> V {
            V v_rng = args70[0];
            V v_cut = args70[1];
            V v_st = args70[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v, L"display"_v})})})}, {L"hh"_k, v_rng.invoke(L"int"_k, {V(2), V(4)})}, {L"mm"_k, v_rng.invoke(L"int"_k, {V(0), V(59)})}, {L"z0"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.55)})}, {L"zw"_k, v_rng.invoke(L"range"_k, {V(0.12), V(0.22)})}, {L"gl"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args71) mutable -> V {
            V v_env = args71[0];
            V item72 = v_env;
            V v_W = item72[L"W"_k];
            V v_H = item72[L"H"_k];
            V v_sc = item72[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_mono = v_monoF({v_env});
            V v_cw = (v_port ? (v_W * V(0.86)) : minimum({(v_W * V(0.72)), (v_H * V(1.3))}));
            V v_ch = (v_port ? minimum({(v_H * V(0.62)), (v_cw * V(1.2))}) : (v_H * V(0.74)));
            V v_fs = v_clamp({(v_u * V(0.032)), V(12), V(40)});
            V v_e = v_tin({v_env, V(0), V(0.45), v_E[L"outExpo"_k]});
            V v_out = v_tout({v_env});
            V v_a = (v_e * v_out);
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = (((v_H - v_ch) / V(2)) + (((V(1) - v_e) * v_u) * V(0.05)));
            V v_x1 = (v_x0 + v_cw);
            V v_plate = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.08)});
            V v_lc = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.32)});
            V v_LC = v_sc[L"fg"_k];
            V v_pd = (v_fs * V(1.5));
            V v_yw = (v_y0 + (v_fs * V(6.4)));
            V v_yL0 = (v_yw + (v_fs * V(3.2)));
            V v_yL1 = ((v_y0 + v_ch) - (v_fs * V(1.1)));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_lw = maximum({V(1.2), (v_u * V(0.002))});
                v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_cw, v_ch, (v_u * V(0.028)), v_plate, v_a, V(false), v_lc, v_lw});
                V v_ax = ((v_x0 + v_pd) + (v_fs * V(1.25)));
                V v_ay = (v_y0 + (v_fs * V(2.5)));
                v_env.invoke(L"circle"_k, {v_ax, v_ay, (v_fs * V(1.25)), V(nullptr), v_lc, v_lw, v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"?"_v}, {L"font"_k, v_mono}, {L"size"_k, (v_fs * V(1.3))}, {L"x"_k, v_ax}, {L"y"_k, v_ay}, {L"color"_k, v_lc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"UNKNOWN"_v}, {L"font"_k, v_mono}, {L"size"_k, (v_fs * V(1.2))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_ax + (v_fs * V(2.1)))}, {L"y"_k, (v_y0 + (v_fs * V(1.9)))}, {L"color"_k, v_LC}, {L"alpha"_k, v_a}, {L"track"_k, V(0.14)}, {L"ghost"_k, V(false)}})});
                V v_gq = (v_lt - (v_cut[L"dur"_k] * v_Pm[L"gl"_k]));
                V v_gl = ([&](V t)->V{return bool(t) ? V(v_gq < V(0.35)) : t;})(V(v_gq > V(0)));
                V v_num = L""_v;
                for(V v_i = V(0); V(v_i < V(11)); (v_i++)){
                    verifyBudget();
                    if(([&](V t)->V{return bool(t) ? t : V(v_i == V(7));})(V(v_i == V(3)))){
                        (v_num += L"-"_v);
                    }
                    V v_live = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_i, v_env[L"step"_k], V(2)}) < V(0.6)) : t;})(v_gl);})(V(v_lt < (V(0.25) + (v_i * V(0.07)))));
                    (v_num += (v_live ? string((root[L"h"_k]({v_s, v_i, v_env[L"step"_k]}) % V(10))) : L"0"_v));
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_num}, {L"font"_k, v_mono}, {L"size"_k, (v_fs * V(0.92))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_ax + (v_fs * V(2.1)))}, {L"y"_k, (v_y0 + (v_fs * V(3.35)))}, {L"color"_k, (v_gl ? root[L"fitContrast"_k]({v_sc[L"accent"_k], v_plate, V(3)}) : v_lc)}, {L"alpha"_k, v_a}, {L"track"_k, V(0.08)}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_pad2({v_Pm[L"hh"_k]}) + L":"_v) + v_pad2({v_Pm[L"mm"_k]}))}, {L"font"_k, v_mono}, {L"size"_k, (v_fs * V(0.92))}, {L"align"_k, L"right"_v}, {L"x"_k, (v_x1 - v_pd)}, {L"y"_k, (v_y0 + (v_fs * V(1.9)))}, {L"color"_k, v_lc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"line"_k, {list({list({(v_x0 + v_pd), (v_y0 + (v_fs * V(4.7)))}), list({((v_x0 + v_pd) + ((v_cw - (v_pd * V(2))) * v_e)), (v_y0 + (v_fs * V(4.7)))})}), v_lc, v_lw, (v_a * V(0.7)), V(false)});
                V v_NB = (v_port ? V(34) : V(48));
                V v_wx0 = (v_x0 + v_pd);
                V v_ww = (v_cw - (v_pd * V(2)));
                V v_p = v_clamp({(v_lt / maximum({V(0.2), v_cut[L"dur"_k]}))});
                V v_bw = (v_ww / v_NB);
                for(V v_i = V(0); V(v_i < v_NB); (v_i++)){
                    verifyBudget();
                    V v_f = ((v_i + V(0.5)) / v_NB);
                    V v_dead = ([&](V t)->V{return bool(t) ? V(v_f < (v_Pm[L"z0"_k] + v_Pm[L"zw"_k])) : t;})(V(v_f > v_Pm[L"z0"_k]));
                    V v_hgt = ((v_fs * V(1.25)) * (v_dead ? V(0.05) : (V(0.14) + ((V(0.86) * V(std::abs((root[L"noise1"_k]({(v_i * V(0.7)), (v_s + V(3))})).number()))) * (V(0.6) + (V(0.4) * root[L"r"_k]({v_s, v_i, V(4)})))))));
                    if(([&](V t)->V{return bool(t) ? V(!v_dead) : t;})(([&](V t)->V{return bool(t) ? V(v_f > (v_p - V(0.04))) : t;})(V(v_f < v_p)))){
                        (v_hgt *= (V(1) + (V(0.25) * root[L"rs"_k]({v_s, v_i, v_env[L"step"_k], V(5)}))));
                    }
                    (v_hgt *= v_tin({v_env, (V(0.1) + (v_f * V(0.3))), V(0.25)}));
                    v_env.invoke(L"rect"_k, {((v_wx0 + (v_i * v_bw)) + (v_bw * V(0.22))), (v_yw - v_hgt), (v_bw * V(0.56)), (v_hgt * V(2)), (V(v_f <= v_p) ? v_LC : v_lc), (v_a * (V(v_f <= v_p) ? V(0.9) : V(0.7))), V(false)});
                }
                v_env.invoke(L"rect"_k, {((v_wx0 + (v_ww * v_p)) - v_lw), (v_yw - (v_fs * V(1.5))), (v_lw * V(2)), (v_fs * V(3)), root[L"fitContrast"_k]({v_sc[L"accent"_k], v_plate, V(3)}), v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"0:"_v + v_pad2({(V(std::floor((maximum({V(0), v_lt})).number())) % V(60))}))}, {L"font"_k, v_mono}, {L"size"_k, (v_fs * V(0.8))}, {L"align"_k, L"left"_v}, {L"x"_k, v_wx0}, {L"y"_k, (v_yw + (v_fs * V(2.1)))}, {L"color"_k, v_lc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"--:--"_v}, {L"font"_k, v_mono}, {L"size"_k, (v_fs * V(0.8))}, {L"align"_k, L"right"_v}, {L"x"_k, (v_x1 - v_pd)}, {L"y"_k, (v_yw + (v_fs * V(2.1)))}, {L"color"_k, v_lc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(9), V(5)});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.2)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_cw * V(0.84)), ((v_yL1 - v_yL0) * V(0.88)), v_o}), (v_H * V(0.18))});
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_yL0 + v_yL1) / V(2))}, {L"color"_k, v_LC}}), v_o})});
        })}
    })});
    v_regL({L"hzStreetLamp"_v, record({
        {L"name"_k, L"街灯の下"_v},
        {L"en"_k, L"Street Lamp"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(1)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args73) mutable -> V {
            V v_n = args73[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args74) mutable -> V {
            V v_rng = args74[0];
            V v_cut = args74[1];
            V v_st = args74[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"rate"_k, v_rng.invoke(L"range"_k, {V(0.4), V(0.9)})}, {L"moths"_k, v_rng.invoke(L"int"_k, {V(3), V(6)})}});
        })},
        {L"render"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V item76 = v_env;
            V v_W = item76[L"W"_k];
            V v_H = item76[L"H"_k];
            V v_sc = item76[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_side = v_Pm[L"side"_k];
            V v_wg = minimum({(v_W * V(0.46)), (v_u * V(0.64))});
            V v_hx = (v_W * (V(0.5) + (v_port ? V(0) : (v_side * V(0.05)))));
            V v_hy = (v_H * V(0.12));
            V v_gy = (v_H * V(0.88));
            V v_cH = (v_gy - v_hy);
            V v_ap = (v_u * V(0.022));
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(7), V(5)});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.16)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_wg * V(0.92)), (v_cH * V(0.42)), v_o}), (v_H * V(0.17))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            for(V v_k = V(0); V(v_k < V(2)); (v_k++)){
                verifyBudget();
                V v_f = v_clamp({((V(1) - V(0.07)) - (v_m[L"h"_k] / v_cH)), V(0.5), V(0.9)});
                (v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], minimum({(((v_wg * V(2)) * v_f) * V(0.9)), (v_W * V(0.84))}), (v_cH * V(0.42)), v_o}), (v_H * V(0.17))}));
                (v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})}));
            }
            V v_lv = (V(v_lt < V(0.4)) ? ((V(root[L"r"_k]({v_s, v_env[L"step"_k], V(3)}) < V(0.45)) ? V(0.12) : V(1)) * v_clamp({(v_lt / V(0.1))})) : v_lamp({(v_lt + (v_s % V(97))), v_s, v_Pm[L"rate"_k]}));
            if(V(v_env[L"pOut"_k] > V(0))){
                (v_lv *= ((V(root[L"r"_k]({v_s, v_env[L"step"_k], V(4)}) < V(0.4)) ? V(0.3) : V(1)) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            }
            V v_L = v_glowC({v_sc});
            V v_dk = v_nightC({v_sc});
            V v_cone = formula([=](Arguments ) mutable -> V {
                v_ctx.invoke(L"moveTo"_k, {(v_hx - v_ap), v_hy});
                v_ctx.invoke(L"lineTo"_k, {(v_hx + v_ap), v_hy});
                v_ctx.invoke(L"lineTo"_k, {(v_hx + v_wg), v_gy});
                v_ctx.invoke(L"lineTo"_k, {(v_hx - v_wg), v_gy});
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_ctx.invoke(L"save"_k);
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_hy, V(0), v_gy});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_L, (V(0.3) * v_lv).invoke(L"toFixed"_k, {V(3)})})});
                v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_L, (V(0.1) * v_lv).invoke(L"toFixed"_k, {V(3)})})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_L, (V(0.05) * v_lv).invoke(L"toFixed"_k, {V(3)})})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_cone({});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"translate"_k, {v_hx, v_gy});
                v_ctx.invoke(L"scale"_k, {V(1), V(0.12)});
                V v_g2 = v_ctx.invoke(L"createRadialGradient"_k, {V(0), V(0), V(0), V(0), V(0), v_wg});
                v_g2.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_L, (V(0.2) * v_lv).invoke(L"toFixed"_k, {V(3)})})});
                v_g2.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_L, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g2);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {V(0), V(0), v_wg, V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
            }
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_hx}, {L"y"_k, ((v_gy - (v_cH * V(0.07))) - (v_m[L"h"_k] / V(2)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return v_bb;
            }
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"fillStyle"_k) = v_dk);
            (v_ctx.at(L"globalAlpha"_k) = V(0.93));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(-v_W), (-v_H), (v_W * V(3)), (v_H * V(3))});
            v_cone({});
            v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({((V(1) - v_lv) * V(0.85))}));
            v_ctx.invoke(L"beginPath"_k);
            v_cone({});
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"restore"_k);
            V v_pc = root[L"mix"_k]({v_dk, v_lightOf({v_sc}), V(0.3)});
            V v_lw = maximum({V(2), (v_u * V(0.006))});
            V v_px = (v_hx - ((v_side * v_wg) * V(0.94)));
            V v_e = v_tin({v_env, V(0), V(0.3)});
            v_env.invoke(L"line"_k, {list({list({v_px, v_gy}), list({v_px, (v_hy - (v_u * V(0.02)))}), list({(v_hx - (v_side * v_ap)), (v_hy - (v_u * V(0.02)))})}), v_pc, v_lw, v_e, V(false)});
            v_env.invoke(L"poly"_k, {list({list({(v_hx - (v_ap * V(1.8))), v_hy}), list({(v_hx + (v_ap * V(1.8))), v_hy}), list({(v_hx + v_ap), (v_hy - (v_u * V(0.03)))}), list({(v_hx - v_ap), (v_hy - (v_u * V(0.03)))})}), v_pc, v_e, V(false)});
            v_env.invoke(L"rect"_k, {(v_hx - (v_ap * V(1.3))), v_hy, (v_ap * V(2.6)), maximum({V(2), (v_u * V(0.005))}), v_L, (v_clamp({v_lv}) * V(0.9)), V(false)});
            v_env.invoke(L"line"_k, {list({list({V(0), v_gy}), list({v_W, v_gy})}), v_pc, maximum({V(1), (v_u * V(0.002))}), (V(0.5) * v_e), V(false)});
            for(V v_k = V(0); V(v_k < v_Pm[L"moths"_k]); (v_k++)){
                verifyBudget();
                V v_ph = (root[L"r"_k]({v_s, v_k, V(21)}) * v_TAU);
                V v_rr = (v_u * root[L"rr"_k]({V(0.02), V(0.06), v_s, v_k, V(22)}));
                V v_sp = (root[L"rr"_k]({V(3), V(6), v_s, v_k, V(23)}) * ((v_k % V(2)) ? V(1) : (-V(1))));
                V v_mx = ((v_hx + ((V(std::cos((((v_env[L"ltb"_k] * v_sp) + v_ph)).number())) * v_rr) * V(1.3))) + (root[L"noise1"_k]({(v_env[L"ltb"_k] * V(2)), (v_s + v_k)}) * v_rr));
                V v_my = ((v_hy + (v_u * V(0.05))) + (V(std::sin(((((v_env[L"ltb"_k] * v_sp) * V(1.3)) + v_ph)).number())) * v_rr));
                v_env.invoke(L"circle"_k, {v_mx, v_my, maximum({V(1.2), (v_u * V(0.003))}), v_L, V(nullptr), V(0), ((V(0.7) * v_clamp({v_lv})) * v_e), V(false)});
            }
            return v_bb;
        })}
    })});
    v_regL({L"hzTornNote"_v, record({
        {L"name"_k, L"破れた書き置き"_v},
        {L"en"_k, L"Torn Note"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"editorial"_v})})},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args78) mutable -> V {
            V v_n = args78[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args79) mutable -> V {
            V v_rng = args79[0];
            V v_cut = args79[1];
            V v_st = args79[2];
            return record({{L"font"_k, v_handOf({v_rng, v_st})}, {L"rotA"_k, v_rng.invoke(L"range"_k, {(-V(4.5)), (-V(1.5))})}, {L"rotB"_k, v_rng.invoke(L"range"_k, {V(2), V(5.5)})}, {L"dx"_k, v_rng.invoke(L"range"_k, {V(0.02), V(0.045)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args80) mutable -> V {
            V v_env = args80[0];
            V item81 = v_env;
            V v_W = item81[L"W"_k];
            V v_H = item81[L"H"_k];
            V v_sc = item81[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_port = v_isPort({v_env});
            V v_raw = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_raw});
            V v_whole = root[L"splitLines"_k]({v_raw, (v_port ? V(5) : V(8))}).invoke(L"split"_k, {L"\n"_v});
            V v_tA;
            V v_tB = L""_v;
            if(V(v_whole[L"length"_k] >= V(2))){
                V v_h = V(std::ceil(((v_whole[L"length"_k] / V(2))).number()));
                (v_tA = v_whole.invoke(L"slice"_k, {V(0), v_h}).invoke(L"join"_k, {L"\n"_v}));
                (v_tB = v_whole.invoke(L"slice"_k, {v_h}).invoke(L"join"_k, {L"\n"_v}));
            }else{
                if(([&](V t)->V{return bool(t) ? v_raw.invoke(L"includes"_k, {L" "_v}) : t;})(v_hasLatin({v_raw}))){
                    V v_ws = v_raw.invoke(L"split"_k, {L" "_v});
                    V v_h = V(std::ceil(((v_ws[L"length"_k] / V(2))).number()));
                    (v_tA = v_ws.invoke(L"slice"_k, {V(0), v_h}).invoke(L"join"_k, {L" "_v}));
                    (v_tB = v_ws.invoke(L"slice"_k, {v_h}).invoke(L"join"_k, {L" "_v}));
                }else{
                    if(([&](V t)->V{return bool(t) ? V(v_n >= V(4)) : t;})(V(!v_hasLatin({v_raw})))){
                        V v_a = flatten({v_raw});
                        V v_h = V(std::ceil(((v_a[L"length"_k] / V(2))).number()));
                        while(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_a[v_h] == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isSmallKana"_k]({v_a[v_h]});})(root[L"isPunct"_k]({v_a[v_h]}))) : t;})(V(v_h < (v_a[L"length"_k] - V(1))))){
                            verifyBudget();
                            (v_h++);
                        }
                        (v_tA = v_a.invoke(L"slice"_k, {V(0), v_h}).invoke(L"join"_k, {L""_v}));
                        (v_tB = v_a.invoke(L"slice"_k, {v_h}).invoke(L"join"_k, {L""_v}));
                    }else{
                        (v_tA = v_raw);
                    }
                }
            }
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.2)}});
            V v_mw = (v_W * V(0.56));
            V v_mh = (v_H * (v_tB ? V(0.21) : V(0.34)));
            V v_size = minimum({root[L"fitSize"_k]({v_tA, v_Pm[L"font"_k], v_mw, v_mh, v_o}), (v_tB ? root[L"fitSize"_k]({v_tB, v_Pm[L"font"_k], v_mw, v_mh, v_o}) : V(1000000000)), (v_H * V(0.19))});
            V v_mA = root[L"measure"_k]({assign({record({{L"text"_k, v_tA}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_mB = (v_tB ? root[L"measure"_k]({assign({record({{L"text"_k, v_tB}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})}) : record({{L"w"_k, V(0)}, {L"h"_k, V(0)}}));
            V v_pw = (maximum({v_mA[L"w"_k], v_mB[L"w"_k]}) + (v_size * V(1.3)));
            V v_hA = (v_mA[L"h"_k] + (v_size * V(0.95)));
            V v_hB = (v_tB ? (v_mB[L"h"_k] + (v_size * V(0.95))) : (v_size * V(1.1)));
            V v_yA0 = (((v_H / V(2)) - ((v_hA + v_hB) / V(2))) + (v_hA / V(2)));
            V v_yB0 = ((v_yA0 + (v_hA / V(2))) + (v_hB / V(2)));
            V v_q = v_E[L"inOutCubic"_k]({v_clamp({((v_lt - V(0.12)) / V(0.6))})});
            V v_side = v_Pm[L"side"_k];
            V v_A = record({{L"x"_k, ((v_W / V(2)) - (((v_side * v_W) * v_Pm[L"dx"_k]) * v_q))}, {L"y"_k, (v_yA0 - ((v_H * V(0.02)) * v_q))}, {L"rot"_k, (v_Pm[L"rotA"_k] * v_q)}});
            V v_B = record({{L"x"_k, ((v_W / V(2)) + (((v_side * v_W) * v_Pm[L"dx"_k]) * v_q))}, {L"y"_k, (v_yB0 + ((v_H * V(0.03)) * v_q))}, {L"rot"_k, (v_Pm[L"rotB"_k] * v_q)}});
            V v_paperC = root[L"mix"_k]({v_lightOf({v_sc}), v_darkOf({v_sc}), V(0.1)});
            V v_inkC = root[L"mix"_k]({v_darkOf({v_sc}), L"#000000"_v, V(0.25)});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_a = (v_tin({v_env, V(0), V(0.2)}) * v_tout({v_env}));
                V v_NJ = V(18);
                V v_jag = formula([=](Arguments args82) mutable -> V {
                    V v_i = args82[0];
                    return (((root[L"rs"_k]({v_s, v_i, V(31)}) * v_size) * V(0.13)) + ((((v_i % V(2)) ? V(1) : (-V(1))) * v_size) * V(0.03)));
                });
                V v_piece = formula([=](Arguments args83) mutable -> V {
                    V v_C = args83[0];
                    V v_h = args83[1];
                    V v_top = args83[2];
                    V v_path = formula([=](Arguments args84) mutable -> V {
                        V v_dx = args84[0];
                        V v_dy = args84[1];
                        v_ctx.invoke(L"beginPath"_k);
                        if(v_top){
                            for(V v_i = V(0); V(v_i <= v_NJ); (v_i++)){
                                verifyBudget();
                                V v_x = (((-v_pw) / V(2)) + ((v_pw * v_i) / v_NJ));
                                V v_y = (((-v_h) / V(2)) + v_jag({v_i}));
                                if(v_i){
                                    v_ctx.invoke(L"lineTo"_k, {(v_x + v_dx), (v_y + v_dy)});
                                }else{
                                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_dx), (v_y + v_dy)});
                                }
                            }
                            v_ctx.invoke(L"lineTo"_k, {((v_pw / V(2)) + v_dx), ((v_h / V(2)) + v_dy)});
                            v_ctx.invoke(L"lineTo"_k, {(((-v_pw) / V(2)) + v_dx), ((v_h / V(2)) + v_dy)});
                        }else{
                            v_ctx.invoke(L"moveTo"_k, {(((-v_pw) / V(2)) + v_dx), (((-v_h) / V(2)) + v_dy)});
                            v_ctx.invoke(L"lineTo"_k, {((v_pw / V(2)) + v_dx), (((-v_h) / V(2)) + v_dy)});
                            for(V v_i = v_NJ; V(v_i >= V(0)); (v_i--)){
                                verifyBudget();
                                v_ctx.invoke(L"lineTo"_k, {((((-v_pw) / V(2)) + ((v_pw * v_i) / v_NJ)) + v_dx), (((v_h / V(2)) + v_jag({v_i})) + v_dy)});
                            }
                        }
                        v_ctx.invoke(L"closePath"_k);
                        return {};
                    });
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_C[L"x"_k], v_C[L"y"_k]});
                    v_ctx.invoke(L"rotate"_k, {(v_C[L"rot"_k] * v_DEG)});
                    (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.28)));
                    (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
                    v_path({(v_size * V(0.05)), (v_size * V(0.07))});
                    v_ctx.invoke(L"fill"_k);
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    (v_ctx.at(L"fillStyle"_k) = v_paperC);
                    v_path({V(0), V(0)});
                    v_ctx.invoke(L"fill"_k);
                    if(v_Pm[L"rule"_k]){
                        v_ctx.invoke(L"save"_k);
                        v_path({V(0), V(0)});
                        v_ctx.invoke(L"clip"_k);
                        (v_ctx.at(L"strokeStyle"_k) = root[L"rgba"_k]({v_inkC, V(0.14)}));
                        (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_size * V(0.012))}));
                        v_ctx.invoke(L"beginPath"_k);
                        V v_st2 = (v_size * V(0.6));
                        for(V v_y = (((-v_h) / V(2)) + (v_st2 * V(0.7))); V(v_y < ((v_h / V(2)) + (v_size * V(0.2)))); (v_y += v_st2)){
                            verifyBudget();
                            v_ctx.invoke(L"moveTo"_k, {((-v_pw) / V(2)), v_y});
                            v_ctx.invoke(L"lineTo"_k, {(v_pw / V(2)), v_y});
                        }
                        v_ctx.invoke(L"stroke"_k);
                        v_ctx.invoke(L"restore"_k);
                    }
                    v_ctx.invoke(L"restore"_k);
                    return {};
                });
                v_piece({v_A, v_hA, V(false)});
                v_piece({v_B, v_hB, V(true)});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_tA}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_A[L"x"_k]}, {L"y"_k, v_A[L"y"_k]}, {L"rot"_k, v_A[L"rot"_k]}, {L"color"_k, v_inkC}, {L"mi"_k, V(0)}}), v_o})});
            if(v_tB){
                V v_r = (v_B[L"rot"_k] * v_DEG);
                V v_off = (v_size * V(0.06));
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_tB}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_B[L"x"_k] - (V(std::sin((v_r).number())) * v_off))}, {L"y"_k, (v_B[L"y"_k] + (V(std::cos((v_r).number())) * v_off))}, {L"rot"_k, v_B[L"rot"_k]}, {L"color"_k, v_inkC}, {L"mi"_k, V(1)}}), v_o})})}));
            }
            return v_bb;
        })}
    })});
    v_regL({L"hzUnderDoor"_v, record({
        {L"name"_k, L"扉の下の影"_v},
        {L"en"_k, L"Under the Door"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args85) mutable -> V {
            V v_n = args85[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args86) mutable -> V {
            V v_rng = args86[0];
            V v_cut = args86[1];
            V v_st = args86[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"from"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.28), V(0.42)})}, {L"knob"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"fx"_k, v_rng.invoke(L"range"_k, {(-V(0.18)), V(0.18)})}});
        })},
        {L"render"_k, formula([=](Arguments args87) mutable -> V {
            V v_env = args87[0];
            V item88 = v_env;
            V v_W = item88[L"W"_k];
            V v_H = item88[L"H"_k];
            V v_sc = item88[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(9), V(5)});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.18)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.72)), (v_H * V(0.4)), v_o}), (v_H * V(0.2))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_dw = v_clamp({(v_m[L"w"_k] + (v_size * V(1.7))), minimum({(v_W * V(0.5)), (v_H * V(0.46))}), (v_W * V(0.88))});
            V v_top = (v_H * V(0.07));
            V v_gy = (v_H * V(0.855));
            V v_gh = (v_u * V(0.02));
            V v_x0 = ((v_W / V(2)) - (v_dw / V(2)));
            V v_x1 = ((v_W / V(2)) + (v_dw / V(2)));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_out = v_tout({v_env});
                V v_e = v_tin({v_env, V(0), V(0.8), v_E[L"inOutCubic"_k]});
                V v_col = v_dimC({v_sc, V(0.26)});
                V v_lw = maximum({V(1.2), (v_u * V(0.0024))});
                V v_L = v_glowC({v_sc});
                v_env.invoke(L"polyPartial"_k, {list({list({v_x0, v_gy}), list({v_x0, v_top}), list({v_x1, v_top}), list({v_x1, v_gy})}), v_e, v_col, v_lw, v_out, V(false)});
                v_env.invoke(L"line"_k, {list({list({V(0), (v_gy + v_gh)}), list({v_x0, (v_gy + v_gh)})}), v_col, v_lw, ((V(0.6) * v_e) * v_out), V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x1, (v_gy + v_gh)}), list({v_W, (v_gy + v_gh)})}), v_col, v_lw, ((V(0.6) * v_e) * v_out), V(false)});
                V v_fw = v_clamp({(v_dw * V(0.075)), (v_u * V(0.045)), (v_u * V(0.085))});
                V v_tx = ((v_W / V(2)) + (v_Pm[L"fx"_k] * v_dw));
                V v_sx = (V(v_Pm[L"from"_k] > V(0)) ? (v_x1 + (v_fw * V(2))) : (v_x0 - (v_fw * V(2))));
                V v_walk = formula([=](Arguments args89) mutable -> V {
                    V v_uu = args89[0];
                    V v_v = (v_clamp({v_uu}) * V(4));
                    V v_k = V(std::floor((v_v).number()));
                    return minimum({V(1), ((v_k + v_E[L"inOutCubic"_k]({(v_v - v_k)})) / V(4))});
                });
                V v_t0 = ((v_cut[L"dur"_k] * v_Pm[L"at"_k]) * V(0.5));
                V v_T = maximum({V(0.8), (v_cut[L"dur"_k] * v_Pm[L"at"_k])});
                V v_feet = list({v_lerp({v_sx, (v_tx - ((v_Pm[L"from"_k] * v_fw) * V(0.75))), v_walk({((v_lt - v_t0) / v_T)})}), v_lerp({v_sx, (v_tx + ((v_Pm[L"from"_k] * v_fw) * V(0.75))), v_walk({(((v_lt - v_t0) - (v_T * V(0.11))) / v_T)})})});
                V v_arrived = V(v_lt > (v_t0 + (v_T * V(1.15))));
                V v_lv = (((V(v_lt < V(0.3)) ? (V(root[L"r"_k]({v_s, v_env[L"step"_k], V(2)}) < V(0.4)) ? V(0.2) : V(1)) : (V(0.9) + (V(0.1) * root[L"r"_k]({v_s, v_env[L"step"_k], V(3)})))) * v_clamp({(v_lt / V(0.12))})) * (V(1) - v_clamp({(v_env[L"pOut"_k] * V(3))})));
                v_ctx.invoke(L"save"_k);
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_gy + v_gh), V(0), v_H});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_L, (V(0.2) * v_lv).invoke(L"toFixed"_k, {V(3)})})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_L, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {v_x0, (v_gy + v_gh)});
                v_ctx.invoke(L"lineTo"_k, {v_x1, (v_gy + v_gh)});
                v_ctx.invoke(L"lineTo"_k, {(v_x1 + (v_dw * V(0.12))), v_H});
                v_ctx.invoke(L"lineTo"_k, {(v_x0 - (v_dw * V(0.12))), v_H});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
                v_env.invoke(L"rect"_k, {v_x0, v_gy, v_dw, v_gh, v_L, (V(0.9) * v_lv), V(false)});
                V sourceentry90 = v_feet;
                for(V entry90 : sourceentry90.each()){
                    verifyBudget();
                    V v_fxp = entry90;
                    V v_a0 = maximum({v_x0, (v_fxp - (v_fw / V(2)))});
                    V v_a1 = minimum({v_x1, (v_fxp + (v_fw / V(2)))});
                    if(V((v_a1 - v_a0) < V(1))){
                        continue;
                    }
                    v_env.invoke(L"rect"_k, {v_a0, (v_gy - V(1)), (v_a1 - v_a0), (v_gh + V(2)), v_sc[L"bg"_k], V(1), V(false)});
                    v_env.invoke(L"poly"_k, {list({list({v_a0, (v_gy + v_gh)}), list({v_a1, (v_gy + v_gh)}), list({(v_a1 + (v_fw * V(0.5))), v_H}), list({(v_a0 - (v_fw * V(0.5))), v_H})}), v_sc[L"bg"_k], (V(0.8) * v_clamp({v_lv})), V(false)});
                }
                V v_kx = (V(v_Pm[L"knob"_k] > V(0)) ? (v_x1 - (v_size * V(0.42))) : (v_x0 + (v_size * V(0.42))));
                V v_ky = (v_H * V(0.5));
                V v_kr = maximum({V(4), (v_u * V(0.013))});
                V v_rat = (([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, V(std::floor(((v_lt * V(1.3))).number())), V(6)}) < V(0.55)) : t;})(v_arrived) ? (V(std::sin(((v_env[L"ltb"_k] * V(22))).number())) * V(24)) : V(0));
                V v_ka = (((V(10) + v_rat) * v_DEG) * v_Pm[L"knob"_k]);
                v_env.invoke(L"circle"_k, {v_kx, v_ky, v_kr, V(nullptr), v_col, v_lw, (v_e * v_out), V(false)});
                v_env.invoke(L"line"_k, {list({list({v_kx, v_ky}), list({(v_kx - (((v_Pm[L"knob"_k] * V(std::cos((v_ka).number()))) * v_kr) * V(3.2))), (v_ky + ((V(std::sin((v_ka).number())) * v_kr) * V(3.2)))})}), v_col, (v_lw * V(1.6)), (v_e * v_out), V(false)});
            }
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (((v_top + v_gy) / V(2)) - (v_H * V(0.02)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    v_regL({L"hzSlats"_v, record({
        {L"name"_k, L"鎧戸の隙間"_v},
        {L"en"_k, L"Through Slats"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v, L"glitch"_v})})},
        {L"w"_k, V(0.9)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args91) mutable -> V {
            V v_n = args91[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args92) mutable -> V {
            V v_rng = args92[0];
            V v_cut = args92[1];
            V v_st = args92[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"duty"_k, v_rng.invoke(L"range"_k, {V(0.26), V(0.33)})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.35), V(0.6)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"pass"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}});
        })},
        {L"render"_k, formula([=](Arguments args93) mutable -> V {
            V v_env = args93[0];
            V item94 = v_env;
            V v_W = item94[L"W"_k];
            V v_H = item94[L"H"_k];
            V v_sc = item94[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(8), V(4)});
            V v_o = record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.12)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.5)), v_o}), (v_H * V(0.3))});
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return v_bb;
            }
            V v_dk = v_nightC({v_sc});
            V v_slat = root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_isDark({v_sc[L"bg"_k]}) ? V(0.55) : V(0.84))});
            V v_edge = root[L"mix"_k]({v_slat, v_lightOf({v_sc}), V(0.22)});
            V v_ph = v_clamp({(v_size * V(0.2)), (v_u * V(0.028)), (v_u * V(0.06))});
            V v_open = (v_tin({v_env, V(0.03), V(0.5), v_E[L"inOutCubic"_k]}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_px = V(nullptr);
            if(v_Pm[L"pass"_k]){
                V v_p = ((v_lt - (v_cut[L"dur"_k] * v_Pm[L"at"_k])) / V(1.3));
                if(([&](V t)->V{return bool(t) ? V(v_p < V(1)) : t;})(V(v_p > V(0)))){
                    (v_px = v_lerp({((-v_u) * V(0.2)), (v_W + (v_u * V(0.2))), (V(v_Pm[L"dir"_k] > V(0)) ? v_p : (V(1) - v_p))}));
                    v_env.invoke(L"rect"_k, {(v_px - (v_u * V(0.13))), V(0), (v_u * V(0.26)), v_H, v_dk, V(0.3), V(false)});
                    v_env.invoke(L"rect"_k, {(v_px - (v_u * V(0.08))), V(0), (v_u * V(0.16)), v_H, v_dk, V(0.45), V(false)});
                }
            }
            V v_lh = maximum({V(1), (v_u * V(0.0016))});
            for(V v_y = ((-v_ph) * V(0.4)), v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(80)) : t;})(V(v_y < v_H)); ((v_y += v_ph), (v_i++))){
                verifyBudget();
                V v_tw = (V(root[L"r"_k]({v_s, v_i, (v_env[L"step"_k] >> V(3)), V(4)}) < V(0.04)) ? V(0.25) : V(0));
                V v_d = v_clamp({v_lerp({V(1), ((v_Pm[L"duty"_k] + (root[L"rs"_k]({v_s, v_i, V(3)}) * V(0.035))) + v_tw), v_open}), V(0), V(1)});
                v_env.invoke(L"rect"_k, {V(0), v_y, v_W, ((v_ph * v_d) + V(0.5)), v_slat, V(1), V(false)});
                if(V(v_d < V(0.98))){
                    v_env.invoke(L"rect"_k, {V(0), ((v_y + (v_ph * v_d)) - v_lh), v_W, v_lh, v_edge, V(0.8), V(false)});
                }
            }
            return v_bb;
        })}
    })});
    v_regL({L"hzStoppedClock"_v, record({
        {L"name"_k, L"止まった時計"_v},
        {L"en"_k, L"Stopped Clock"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v, L"calm"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"mixed"_v},
        {L"fits"_k, formula([=](Arguments args95) mutable -> V {
            V v_n = args95[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args96) mutable -> V {
            V v_rng = args96[0];
            V v_cut = args96[1];
            V v_st = args96[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"hh"_k, v_rng.invoke(L"int"_k, {V(1), V(11)})}, {L"mm"_k, v_rng.invoke(L"int"_k, {V(3), V(57)})}, {L"ss"_k, v_rng.invoke(L"int"_k, {V(5), V(50)})}, {L"stick"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.45)})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"roman"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args97) mutable -> V {
            V v_env = args97[0];
            V item98 = v_env;
            V v_W = item98[L"W"_k];
            V v_H = item98[L"H"_k];
            V v_sc = item98[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_mono = v_monoF({v_env});
            V v_R = (v_port ? (v_W * V(0.3)) : minimum({(v_H * V(0.33)), (v_W * V(0.2))}));
            V v_cx = (v_port ? (v_W / V(2)) : (v_Pm[L"flip"_k] ? ((v_W * V(0.94)) - v_R) : ((v_W * V(0.06)) + v_R)));
            V v_cy = (v_port ? (v_H * V(0.28)) : (v_H * V(0.48)));
            V v_tw = ((v_W * V(0.83)) - (v_R * V(2)));
            V v_tcx = (v_Pm[L"flip"_k] ? ((v_W * V(0.06)) + (v_tw / V(2))) : ((v_W * V(0.94)) - (v_tw / V(2))));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_out = v_tout({v_env});
                V v_e = v_tin({v_env, V(0), V(0.9), v_E[L"inOutCubic"_k]});
                V v_col = v_dimC({v_sc, V(0.34)});
                V v_lw = maximum({V(1.2), (v_u * V(0.0026))});
                v_env.invoke(L"arc"_k, {v_cx, v_cy, v_R, (-V(90)), ((-V(90)) + (V(360) * v_e)), v_col, (v_lw * V(1.5)), v_out, V(false)});
                for(V v_i = V(0); V(v_i < (V(60) * v_e)); (v_i++)){
                    verifyBudget();
                    V v_an = (((v_i / V(60)) * v_TAU) - (V(3.141592653589793) / V(2)));
                    V v_big = V((v_i % V(5)) == V(0));
                    V v_r0 = (v_R * (v_big ? V(0.88) : V(0.94)));
                    V v_c = V(std::cos((v_an).number()));
                    V v_sn = V(std::sin((v_an).number()));
                    v_env.invoke(L"line"_k, {list({list({(v_cx + (v_c * v_r0)), (v_cy + (v_sn * v_r0))}), list({(v_cx + ((v_c * v_R) * V(0.975))), (v_cy + ((v_sn * v_R) * V(0.975)))})}), v_col, (v_big ? (v_lw * V(1.6)) : v_lw), (v_out * (v_big ? V(1) : V(0.7))), V(false)});
                }
                V v_hand = formula([=](Arguments args99) mutable -> V {
                    V v_deg = args99[0];
                    V v_len = args99[1];
                    V v_w = args99[2];
                    V v_c2 = args99[3];
                    V v_a = args99[4];
                    V v_back = fallback(args99[5], V(0));
                    V v_an = ((v_deg - V(90)) * v_DEG);
                    v_env.invoke(L"line"_k, {list({list({(v_cx - (V(std::cos((v_an).number())) * v_back)), (v_cy - (V(std::sin((v_an).number())) * v_back))}), list({(v_cx + (V(std::cos((v_an).number())) * v_len)), (v_cy + (V(std::sin((v_an).number())) * v_len))})}), v_c2, v_w, v_a, V(false)});
                    return {};
                });
                V v_hc = v_dimC({v_sc, V(0.55)});
                V v_h2 = (v_tin({v_env, V(0.25), V(0.5)}) * v_out);
                v_hand({(((v_Pm[L"hh"_k] % V(12)) + (v_Pm[L"mm"_k] / V(60))) * V(30)), ((v_R * V(0.5)) * v_h2), (v_lw * V(3)), v_hc, v_out});
                v_hand({(v_Pm[L"mm"_k] * V(6)), ((v_R * V(0.76)) * v_h2), (v_lw * V(2)), v_hc, v_out});
                V v_Ts = maximum({V(0.6), (v_cut[L"dur"_k] * v_Pm[L"stick"_k])});
                V v_sec = (v_Pm[L"ss"_k] + V(std::floor((minimum({v_lt, v_Ts})).number())));
                V v_tr = V(0);
                if(V(v_lt >= v_Ts)){
                    V v_f = ((v_lt - v_Ts) % V(1));
                    if(V(v_f < V(0.13))){
                        (v_sec += V(1));
                    }
                    (v_tr = (root[L"rs"_k]({v_s, v_env[L"step"_k], V(5)}) * V(0.7)));
                }
                v_hand({((v_sec * V(6)) + v_tr), ((v_R * V(0.84)) * v_h2), (v_lw * V(1.2)), root[L"fitContrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k], V(3)}), v_out, ((v_R * V(0.14)) * v_h2)});
                v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_lw * V(3)), v_hc, V(nullptr), V(0), (v_out * v_e), V(false)});
                V v_fs = v_clamp({(v_u * V(0.026)), V(11), V(32)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((((v_pad2({v_Pm[L"hh"_k]}) + L":"_v) + v_pad2({v_Pm[L"mm"_k]})) + L":"_v) + v_pad2({(v_sec % V(60))}))}, {L"font"_k, v_mono}, {L"size"_k, v_fs}, {L"x"_k, v_cx}, {L"y"_k, ((v_cy + v_R) + (v_fs * V(1.7)))}, {L"color"_k, v_col}, {L"alpha"_k, (v_e * v_out)}, {L"track"_k, V(0.12)}, {L"ghost"_k, V(false)}})});
            }
            V v_text = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), V(5)});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.18)}});
            V v_size = (v_port ? minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.32)), v_o}), (v_H * V(0.13))}) : minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], v_tw, (v_H * V(0.62)), v_o}), (v_H * V(0.22))}));
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_port ? (v_W / V(2)) : v_tcx)}, {L"y"_k, (v_port ? (v_H * V(0.72)) : (v_H / V(2)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    v_regL({L"hzCloser"_v, record({
        {L"name"_k, L"近づく人影"_v},
        {L"en"_k, L"Closer Each Blink"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args100) mutable -> V {
            V v_n = args100[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args101) mutable -> V {
            V v_rng = args101[0];
            V v_cut = args101[1];
            V v_st = args101[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"k"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"vx"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.58)})}});
        })},
        {L"render"_k, formula([=](Arguments args102) mutable -> V {
            V v_env = args102[0];
            V item103 = v_env;
            V v_W = item103[L"W"_k];
            V v_H = item103[L"H"_k];
            V v_sc = item103[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_text = v_linesOf({v_env, v_flat({v_cut[L"text"_k]}), V(10), V(5)});
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.16)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * (v_port ? V(0.26) : V(0.29))), v_o}), (v_H * V(0.19))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_ty = maximum({(v_port ? (v_H * V(0.24)) : (v_H * V(0.26))), ((v_H * V(0.07)) + (v_m[L"h"_k] / V(2)))});
            V v_hy = (v_H * (v_port ? V(0.56) : V(0.6)));
            V v_vx = (v_W * v_Pm[L"vx"_k]);
            V v_K = v_Pm[L"k"_k];
            V v_tk = formula([=](Arguments args104) mutable -> V {
                V v_k = args104[0];
                return (v_cut[L"dur"_k] * (V(0.18) + ((V(0.6) * v_k) / v_K)));
            });
            V v_stage = V(0);
            V v_dark = V(0);
            for(V v_k = V(1); V(v_k <= v_K); (v_k++)){
                verifyBudget();
                V v_d = (v_lt - v_tk({v_k}));
                if(V(v_d >= V(0))){
                    (v_stage = v_k);
                }
                if(([&](V t)->V{return bool(t) ? V(v_d < V(0.1)) : t;})(V(v_d > (-V(0.045))))){
                    (v_dark = V(1));
                }
            }
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_out = v_tout({v_env});
                V v_e = v_tin({v_env, V(0), V(0.7)});
                V v_L = v_glowC({v_sc});
                V v_col = v_dimC({v_sc, V(0.22)});
                V v_lw = maximum({V(1.2), (v_u * V(0.0022))});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_vx, v_hy});
                v_ctx.invoke(L"scale"_k, {V(1), V(0.45)});
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {V(0), V(0), V(0), V(0), V(0), (v_u * V(0.6))});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_L, ((V(0.24) * v_e) * v_out).invoke(L"toFixed"_k, {V(3)})})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_L, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {V(0), V(0), (v_u * V(0.6)), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
                v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - ((v_W * V(0.5)) * v_e)), v_hy}), list({((v_W / V(2)) + ((v_W * V(0.5)) * v_e)), v_hy})}), v_col, v_lw, v_out, V(false)});
                V sourceentry105 = list({(-V(0.25)), V(0.2), V(0.8), V(1.25)});
                for(V entry105 : sourceentry105.each()){
                    verifyBudget();
                    V v_bx = entry105;
                    v_env.invoke(L"polyPartial"_k, {list({list({v_vx, v_hy}), list({(v_W * v_bx), v_H})}), v_e, v_col, v_lw, (v_out * V(0.7)), V(false)});
                }
                V v_f = V(std::pow(((v_stage / v_K)).number(), (V(1.6)).number()));
                V v_hF = v_lerp({(v_H * V(0.05)), (v_H * (v_port ? V(0.3) : V(0.38))), v_f});
                V v_by = v_lerp({(v_hy + (v_hF * V(0.03))), (v_H * V(1.03)), v_f});
                V v_x = v_lerp({v_vx, (v_W * (V(0.5) + (v_Pm[L"side"_k] * V(0.28)))), v_f});
                V v_r = (v_hF * V(0.1));
                V v_fc = root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_isDark({v_sc[L"bg"_k]}) ? V(0.75) : V(0.82))});
                V v_rim = v_dimC({v_sc, V(0.3)});
                V v_top = (v_by - v_hF);
                V v_a = (v_clamp({((v_lt - V(0.25)) / V(0.5))}) * v_out);
                if(V(v_a > V(0))){
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    (v_ctx.at(L"fillStyle"_k) = v_fc);
                    (v_ctx.at(L"strokeStyle"_k) = v_rim);
                    (v_ctx.at(L"lineWidth"_k) = v_lw);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {(v_x - (v_hF * V(0.065))), (v_top + (v_r * V(2.1)))});
                    v_ctx.invoke(L"quadraticCurveTo"_k, {(v_x - (v_hF * V(0.16))), (v_top + (v_r * V(2.5))), (v_x - (v_hF * V(0.15))), (v_top + (v_r * V(4.4)))});
                    v_ctx.invoke(L"lineTo"_k, {(v_x - (v_hF * V(0.115))), v_by});
                    v_ctx.invoke(L"lineTo"_k, {(v_x + (v_hF * V(0.115))), v_by});
                    v_ctx.invoke(L"lineTo"_k, {(v_x + (v_hF * V(0.15))), (v_top + (v_r * V(4.4)))});
                    v_ctx.invoke(L"quadraticCurveTo"_k, {(v_x + (v_hF * V(0.16))), (v_top + (v_r * V(2.5))), (v_x + (v_hF * V(0.065))), (v_top + (v_r * V(2.1)))});
                    v_ctx.invoke(L"closePath"_k);
                    v_ctx.invoke(L"fill"_k);
                    v_ctx.invoke(L"stroke"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"arc"_k, {v_x, (v_top + (v_r * V(1.05))), v_r, V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                    v_ctx.invoke(L"stroke"_k);
                    v_ctx.invoke(L"restore"_k);
                }
            }
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_ty}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
            if(([&](V t)->V{return bool(t) ? v_dark : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                v_env.invoke(L"rect"_k, {V(0), V(0), v_W, v_H, v_nightC({v_sc}), V(0.86), V(false)});
            }
            return v_bb;
        })}
    })});
    v_regL({L"hzStairs"_v, record({
        {L"name"_k, L"下りていく階段"_v},
        {L"en"_k, L"Stairs Down"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v, L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stack"_v},
        {L"fits"_k, formula([=](Arguments args106) mutable -> V {
            V v_n = args106[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args107) mutable -> V {
            V v_rng = args107[0];
            V v_cut = args107[1];
            V v_st = args107[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"q"_k, v_rng.invoke(L"range"_k, {V(0.82), V(0.87)})}, {L"climb"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.4)})}, {L"vx"_k, v_rng.invoke(L"range"_k, {(-V(0.04)), V(0.04)})}});
        })},
        {L"render"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V item109 = v_env;
            V v_W = item109[L"W"_k];
            V v_H = item109[L"H"_k];
            V v_sc = item109[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = (v_cut[L"seed"_k] | V(0));
            V v_lt = v_env[L"lt"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_port = v_isPort({v_env});
            V v_u = v_U({v_env});
            V v_N = V(8);
            V v_q = v_Pm[L"q"_k];
            V v_lines = root[L"splitLines"_k]({v_flat({v_cut[L"text"_k]}), (v_port ? V(5) : V(8))}).invoke(L"split"_k, {L"\n"_v}).invoke(L"slice"_k, {V(0), V(5)});
            V v_Ln = v_lines[L"length"_k];
            V v_h0 = (((v_H * V(0.86)) * (V(1) - v_q)) / (V(1) - V(std::pow((v_q).number(), (v_N).number()))));
            V v_cx0 = (v_W / V(2));
            V v_drift = (v_W * v_Pm[L"vx"_k]);
            V v_ys = list({(v_H * V(0.07))});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                v_ys.invoke(L"push"_k, {(v_ys[v_i] + (v_h0 * V(std::pow((v_q).number(), (v_i).number()))))});
            }
            V v_hw = formula([=](Arguments args110) mutable -> V {
                V v_i = args110[0];
                return ((v_W * V(0.45)) * V(std::pow((v_q).number(), (v_i).number())));
            });
            V v_cxi = formula([=](Arguments args111) mutable -> V {
                V v_i = args111[0];
                return (v_cx0 + (v_drift * v_i));
            });
            V v_o = record({{L"track"_k, V(0.05)}});
            V v_base = V(1000000000);
            for(V v_i = V(0); V(v_i < v_Ln); (v_i++)){
                verifyBudget();
                (v_base = minimum({v_base, (root[L"fitSize"_k]({v_lines[v_i], v_Pm[L"font"_k], ((v_hw({(v_i + V(1))}) * V(2)) * V(0.88)), ((v_ys[(v_i + V(1))] - v_ys[v_i]) * V(0.68)), v_o}) / V(std::pow((v_q).number(), (v_i).number())))}));
            }
            (v_base = minimum({v_base, (v_H * V(0.2))}));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_out = v_tout({v_env});
                V v_col = v_dimC({v_sc, V(0.36)});
                V v_lw = maximum({V(1.2), (v_u * V(0.0024))});
                V v_L = v_glowC({v_sc});
                if(v_Pm[L"climb"_k]){
                    V v_t0 = (v_cut[L"dur"_k] * v_Pm[L"at"_k]);
                    V v_dt = maximum({V(0.22), minimum({V(0.5), ((v_cut[L"dur"_k] * V(0.45)) / maximum({V(1), (v_N - v_Ln)}))})});
                    V v_pos = ((v_N - V(1)) - V(std::floor((((v_lt - v_t0) / v_dt)).number())));
                    if(V(v_lt >= v_t0)){
                        for(V v_i = v_Ln; V(v_i < v_N); (v_i++)){
                            verifyBudget();
                            V v_cur = maximum({v_Ln, v_pos});
                            V v_a = (V(v_i == v_cur) ? (V(0.2) * (V(0.75) + (V(0.25) * root[L"r"_k]({v_s, v_env[L"step"_k], V(6)})))) : (V(v_i > v_cur) ? V(0.05) : V(0)));
                            if(V(v_a > V(0))){
                                v_env.invoke(L"poly"_k, {list({list({(v_cxi({v_i}) - v_hw({v_i})), v_ys[v_i]}), list({(v_cxi({v_i}) + v_hw({v_i})), v_ys[v_i]}), list({(v_cxi({(v_i + V(1))}) + v_hw({(v_i + V(1))})), v_ys[(v_i + V(1))]}), list({(v_cxi({(v_i + V(1))}) - v_hw({(v_i + V(1))})), v_ys[(v_i + V(1))]})}), v_L, (v_a * v_out), V(false)});
                            }
                        }
                    }
                }
                for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
                    verifyBudget();
                    V v_e = v_tin({v_env, (v_i * V(0.07)), V(0.4), v_E[L"outCubic"_k]});
                    V v_a = (v_out * (V(1) - ((V(0.62) * v_i) / v_N)));
                    if(V(v_e <= V(0))){
                        continue;
                    }
                    v_env.invoke(L"line"_k, {list({list({(v_cxi({v_i}) - (v_hw({v_i}) * v_e)), v_ys[v_i]}), list({(v_cxi({v_i}) + (v_hw({v_i}) * v_e)), v_ys[v_i]})}), v_col, v_lw, v_a, V(false)});
                    if(V(v_i < v_N)){
                        V sourceentry112 = list({(-V(1)), V(1)});
                        for(V entry112 : sourceentry112.each()){
                            verifyBudget();
                            V v_sg = entry112;
                            v_env.invoke(L"polyPartial"_k, {list({list({(v_cxi({v_i}) + (v_sg * v_hw({v_i}))), v_ys[v_i]}), list({(v_cxi({(v_i + V(1))}) + (v_sg * v_hw({(v_i + V(1))}))), v_ys[(v_i + V(1))]})}), v_tin({v_env, ((v_i * V(0.07)) + V(0.2)), V(0.3)}), v_col, v_lw, (v_a * V(0.8)), V(false)});
                        }
                    }
                }
                V v_yd = v_ys[minimum({v_N, v_Ln})];
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_yd, V(0), v_H});
                V v_dk = v_nightC({v_sc});
                V v_e = (v_tin({v_env, V(0), V(0.6)}) * v_out);
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_dk, V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_dk, (V(0.78) * v_e).invoke(L"toFixed"_k, {V(3)})})});
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {V(0), v_yd, v_W, (v_H - v_yd)});
                v_ctx.invoke(L"restore"_k);
            }
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < v_Ln); (v_i++)){
                verifyBudget();
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_lines[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_base * V(std::pow((v_q).number(), (v_i).number())))}, {L"x"_k, (v_cxi({v_i}) + (v_drift * V(0.5)))}, {L"y"_k, ((v_ys[v_i] + v_ys[(v_i + V(1))]) / V(2))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}}), v_o})})}));
            }
            return v_bb;
        })}
    })});
    v_regD({L"hzPairEyes"_v, record({
        {L"name"_k, L"闇の中の目"_v},
        {L"en"_k, L"Eyes in the Dark"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"dots"_v},
        {L"draw"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V v_bb0 = args113[1];
            V v_Pd = args113[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item114 = v_env;
            V v_sc = item114[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_n = (V(1) + (v_Pd[L"n"_k] | V(0)));
            V v_col = (v_isDark({v_sc[L"bg"_k]}) ? v_sc[L"fg"_k] : v_sc[L"fg"_k]);
            for(V v_k = V(0); ([&](V t)->V{return bool(t) ? V(v_k < V(4)) : t;})(V(v_k < v_n)); (v_k++)){
                verifyBudget();
                V v_sp = v_farSpot({v_env, v_bb, v_s, v_k, V(0.07), V(0.09)});
                if(V(v_sp[L"d"_k] < (v_u * V(0.1)))){
                    continue;
                }
                V v_t0 = ((V(0.45) + (v_k * V(0.6))) + (root[L"r"_k]({v_s, v_k, V(3)}) * V(0.5)));
                V v_tr = v_env[L"ltb"_k];
                V v_open = (v_E[L"outCubic"_k]({v_clamp({((v_env[L"lt"_k] - v_t0) / V(0.18))})}) * (V(1) - v_clamp({(v_env[L"pOut"_k] * (V(1.6) + (v_k * V(0.5))))})));
                for(V v_b = V(0); V(v_b < V(4)); (v_b++)){
                    verifyBudget();
                    V v_at = (((v_t0 + V(0.7)) + (v_b * V(1.25))) + (root[L"r"_k]({v_s, v_k, v_b, V(4)}) * V(0.9)));
                    V v_d = V(std::abs(((v_tr - v_at)).number()));
                    if(V(v_d < V(0.07))){
                        (v_open *= (v_d / V(0.07)));
                    }
                }
                if(V(v_open <= V(0.02))){
                    continue;
                }
                V v_r = ((v_u * (v_Pd[L"big"_k] ? V(0.011) : V(0.0085))) * (V(1) - (v_k * V(0.12))));
                V v_gap = (v_r * V(4.4));
                V v_tilt = (root[L"rs"_k]({v_s, v_k, V(5)}) * V(0.2));
                V v_gx = ((root[L"rs"_k]({v_s, v_k, V(std::floor(((v_tr * V(0.7))).number())), V(6)}) * v_r) * V(0.8));
                V v_gy = ((root[L"rs"_k]({v_s, v_k, V(std::floor(((v_tr * V(0.7))).number())), V(7)}) * v_r) * V(0.4));
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_sp[L"x"_k] + v_gx), (v_sp[L"y"_k] + v_gy)});
                v_ctx.invoke(L"rotate"_k, {v_tilt});
                (v_ctx.at(L"fillStyle"_k) = v_col);
                (v_ctx.at(L"globalAlpha"_k) = V(0.9));
                V sourceentry115 = list({(-V(1)), V(1)});
                for(V entry115 : sourceentry115.each()){
                    verifyBudget();
                    V v_sg = entry115;
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"ellipse"_k, {((v_sg * v_gap) / V(2)), V(0), v_r, maximum({V(0.4), ((v_r * V(0.82)) * v_open)}), V(0), V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                }
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })});
    v_regD({L"hzPeeker"_v, record({
        {L"name"_k, L"覗き込む影"_v},
        {L"en"_k, L"Peeking Shape"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args116) mutable -> V {
            V v_env = args116[0];
            V v_bb0 = args116[1];
            V v_Pd = args116[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item117 = v_env;
            V v_W = item117[L"W"_k];
            V v_H = item117[L"H"_k];
            V v_sc = item117[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_ctx = v_env[L"ctx"_k];
            V v_dir = (v_Pd[L"right"_k] ? (-V(1)) : V(1));
            V v_r = (v_u * (v_Pd[L"big"_k] ? V(0.085) : V(0.065)));
            V v_ex = (v_Pd[L"right"_k] ? v_W : V(0));
            V v_y = ((v_H * (v_Pd[L"low"_k] ? V(0.68) : V(0.3))) + ((root[L"rs"_k]({v_s, V(1)}) * v_H) * V(0.06)));
            V v_near = (v_Pd[L"right"_k] ? V(v_bb[L"x1"_k] > (v_W - (v_r * V(2.4)))) : V(v_bb[L"x0"_k] < (v_r * V(2.4))));
            if(([&](V t)->V{return bool(t) ? V(v_y < (v_bb[L"y1"_k] + (v_r * V(1.6)))) : t;})(([&](V t)->V{return bool(t) ? V(v_y > (v_bb[L"y0"_k] - (v_r * V(1.6)))) : t;})(v_near))){
                (v_y = (V(((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2)) > (v_H / V(2))) ? maximum({(v_r * V(1.2)), (v_bb[L"y0"_k] - (v_r * V(2)))}) : minimum({(v_H - (v_r * V(1.2))), (v_bb[L"y1"_k] + (v_r * V(2)))})));
            }
            V v_lean = v_E[L"inOutSine"_k]({v_clamp({((v_env[L"lt"_k] - V(0.3)) / V(1.4))})});
            V v_fl = (v_env[L"lt"_k] - (V(2.2) + (root[L"r"_k]({v_s, V(2)}) * V(1.5))));
            if(([&](V t)->V{return bool(t) ? V(v_fl < V(0.9)) : t;})(V(v_fl > V(0)))){
                (v_lean *= (V(0.25) + (V(0.75) * v_E[L"inOutSine"_k]({v_clamp({(V(std::abs(((v_fl - V(0.3))).number())) / V(0.6))})}))));
            }
            (v_lean *= (V(1) - v_E[L"outCubic"_k]({v_clamp({(v_env[L"pOut"_k] * V(3))})})));
            if(V(v_lean <= V(0.01))){
                return V{};
            }
            V v_cx = (v_ex + (v_dir * (((-v_r) * V(1.1)) + ((v_lean * v_r) * V(1.75)))));
            V v_cy = (v_y + ((V(std::sin(((v_env[L"ltb"_k] * V(0.8))).number())) * v_r) * V(0.05)));
            V v_fc = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.13)}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.72)}));
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"fillStyle"_k) = v_fc);
            (v_ctx.at(L"globalAlpha"_k) = V(0.95));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"ellipse"_k, {(v_cx - ((v_dir * v_r) * V(1.5))), (v_cy + (v_r * V(2.3))), (v_r * V(1.7)), (v_r * V(1.5)), V(0), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"ellipse"_k, {v_cx, v_cy, (v_r * V(0.82)), v_r, (v_dir * V(0.12)), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"restore"_k);
            V v_blink = (V(V(std::abs((((v_env[L"ltb"_k] - V(1.9)) - root[L"r"_k]({v_s, V(3)}))).number())) < V(0.07)) ? V(0.15) : V(1));
            v_env.invoke(L"circle"_k, {(v_cx + ((v_dir * v_r) * V(0.38))), (v_cy - (v_r * V(0.12))), ((v_r * V(0.075)) * v_blink), (v_isDark({v_sc[L"bg"_k]}) ? v_sc[L"fg"_k] : v_sc[L"bg"_k]), V(nullptr), V(0), (V(0.9) * v_clamp({((v_lean * V(1.4)) - V(0.4))})), V(false)});
            return {};
        })}
    })});
    v_regD({L"hzFootprints"_v, record({
        {L"name"_k, L"近づく足跡"_v},
        {L"en"_k, L"Footprints"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"dots"_v},
        {L"draw"_k, formula([=](Arguments args118) mutable -> V {
            V v_env = args118[0];
            V v_bb0 = args118[1];
            V v_Pd = args118[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item119 = v_env;
            V v_W = item119[L"W"_k];
            V v_H = item119[L"H"_k];
            V v_sc = item119[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_ctx = v_env[L"ctx"_k];
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            if(V(v_out <= V(0))){
                return V{};
            }
            V v_below = V((v_H - v_bb[L"y1"_k]) > v_bb[L"y0"_k]);
            V v_sx = (v_W * (v_Pd[L"right"_k] ? V(0.95) : V(0.05)));
            V v_sy = (v_below ? (v_H * V(0.95)) : (v_H * V(0.05)));
            V v_tx = v_clamp({(((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)) + ((root[L"rs"_k]({v_s, V(1)}) * v_u) * V(0.1))), (v_W * V(0.2)), (v_W * V(0.8))});
            V v_ty = (v_below ? minimum({(v_H * V(0.93)), (v_bb[L"y1"_k] + (v_u * V(0.1)))}) : maximum({(v_H * V(0.07)), (v_bb[L"y0"_k] - (v_u * V(0.1)))}));
            V v_D = V(std::hypot(((v_tx - v_sx)).number(), ((v_ty - v_sy)).number()));
            V v_ang = V(std::atan2(((v_ty - v_sy)).number(), ((v_tx - v_sx)).number()));
            V v_st = (v_u * V(0.1));
            V v_N = minimum({V(14), maximum({V(3), V(std::floor(((v_D / v_st)).number()))})});
            V v_col = v_dimC({v_sc, V(0.34)});
            V v_fl = (v_u * V(0.042));
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_t0 = (V(0.2) + (v_i * V(0.24)));
                V v_a = v_clamp({((v_env[L"lt"_k] - v_t0) / V(0.1))});
                if(V(v_a <= V(0))){
                    break;
                }
                V v_age = (v_env[L"lt"_k] - v_t0);
                V v_f = ((v_i + V(0.5)) / v_N);
                V v_sd = ((v_i % V(2)) ? V(1) : (-V(1)));
                V v_px = (v_lerp({v_sx, v_tx, v_f}) - (((V(std::sin((v_ang).number())) * v_sd) * v_fl) * V(0.55)));
                V v_py = (v_lerp({v_sy, v_ty, v_f}) + (((V(std::cos((v_ang).number())) * v_sd) * v_fl) * V(0.55)));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_px, v_py});
                v_ctx.invoke(L"rotate"_k, {((v_ang + (v_sd * V(0.12))) + (root[L"rs"_k]({v_s, v_i, V(2)}) * V(0.1)))});
                (v_ctx.at(L"fillStyle"_k) = v_col);
                (v_ctx.at(L"globalAlpha"_k) = ((v_a * v_out) * (V(0.32) + (V(0.5) * V(std::exp((((-v_age) * V(0.5))).number()))))));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {(v_fl * V(0.2)), V(0), (v_fl * V(0.5)), (v_fl * V(0.26)), V(0), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {((-v_fl) * V(0.48)), V(0), (v_fl * V(0.2)), (v_fl * V(0.18)), V(0), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })});
    v_regD({L"hzStrayGlyph"_v, record({
        {L"name"_k, L"はぐれた一字"_v},
        {L"en"_k, L"Stray Glyph"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args120) mutable -> V {
            V v_env = args120[0];
            V v_bb0 = args120[1];
            V v_Pd = args120[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item121 = v_env;
            V v_sc = item121[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_gl = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k]))}).invoke(L"filter"_k, {formula([&](Arguments args122) mutable -> V {
                V v_c = args122[0];
                return ([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(V(!regex(L"\\s", L"").invoke(L"test"_k, {v_c})));
            })});
            if(V(!v_gl[L"length"_k])){
                return V{};
            }
            V v_font = ([&](V t)->V{return bool(t) ? t : L"mincho"_v;})(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]);})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"serif"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"serif"_k])));
            V v_n = minimum({V(2), (V(1) + ((v_Pd[L"n"_k] | V(0)) >> V(1)))});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_sp = v_farSpot({v_env, v_bb, v_s, (v_k + V(5)), V(0.1), V(0.13)});
                V v_size = ((v_u * (v_Pd[L"big"_k] ? V(0.15) : V(0.11))) * (V(1) - (v_k * V(0.2))));
                if(V(v_sp[L"d"_k] < (v_size * V(0.9)))){
                    continue;
                }
                V v_t0 = (V(0.5) + (v_k * V(0.7)));
                V v_st = v_env[L"step"_k];
                V v_a = (v_clamp({((v_env[L"lt"_k] - v_t0) / V(0.08))}) * (V(1) - v_clamp({(v_env[L"pOut"_k] * V(2.5))})));
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_k, v_st, V(1)}) < V(0.45)) : t;})(V((v_env[L"lt"_k] - v_t0) < V(0.5)))){
                    (v_a *= V(0.2));
                }
                if(V(root[L"r"_k]({v_s, v_k, (v_st >> V(1)), V(2)}) < V(0.07))){
                    (v_a *= V(0.3));
                }
                if(V(v_a <= V(0.01))){
                    continue;
                }
                V v_tw = V(root[L"r"_k]({v_s, v_k, (v_st >> V(2)), V(3)}) < V(0.18));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_gl[(root[L"h"_k]({v_s, v_k, V(4)}) % v_gl[L"length"_k])]}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"x"_k, (v_sp[L"x"_k] + (v_tw ? ((root[L"rs"_k]({v_s, v_k, v_st, V(5)}) * v_size) * V(0.08)) : V(0)))}, {L"y"_k, v_sp[L"y"_k]}, {L"sx"_k, (-V(1))}, {L"rot"_k, ((root[L"rs"_k]({v_s, v_k, V(6)}) * V(14)) + (v_k ? V(180) : V(0)))}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"sub"_k])}, {L"alpha"_k, (V(0.5) * v_a)}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}})});
            }
            return {};
        })}
    })});
    v_regD({L"hzFingers"_v, record({
        {L"name"_k, L"忍び寄る指"_v},
        {L"en"_k, L"Creeping Fingers"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"bars"_v},
        {L"draw"_k, formula([=](Arguments args123) mutable -> V {
            V v_env = args123[0];
            V v_bb0 = args123[1];
            V v_Pd = args123[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item124 = v_env;
            V v_W = item124[L"W"_k];
            V v_H = item124[L"H"_k];
            V v_sc = item124[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_ox = (v_Pd[L"right"_k] ? v_W : V(0));
            V v_oy = (v_Pd[L"low"_k] ? v_H : V(0));
            V v_base = V(std::atan2(((V((v_bb[L"cy"_k]).present()) ? (v_bb[L"cy"_k] - v_oy) : ((v_H / V(2)) - v_oy))).number(), ((((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)) - v_ox)).number()));
            V v_col = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.15)}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.7)}));
            V v_nF = (V(4) + (v_Pd[L"big"_k] ? V(1) : V(0)));
            V v_reach = maximum({(v_u * V(0.12)), (v_distBB({v_bb, v_ox, v_oy}) - (v_u * V(0.05)))});
            for(V v_k = V(0); V(v_k < v_nF); (v_k++)){
                verifyBudget();
                V v_grow = (v_E[L"outCubic"_k]({v_clamp({(((v_env[L"lt"_k] - V(0.1)) - (v_k * V(0.12))) / (V(1.5) + (root[L"r"_k]({v_s, v_k, V(1)}) * V(1.5))))})}) * (V(1) - v_E[L"inCubic"_k]({v_clamp({(v_env[L"pOut"_k] * V(1.4))})})));
                if(V(v_grow <= V(0.01))){
                    continue;
                }
                V v_an0 = ((v_base + ((v_k - ((v_nF - V(1)) / V(2))) * V(0.2))) + (root[L"rs"_k]({v_s, v_k, V(2)}) * V(0.05)));
                V v_Lf = ((minimum({v_reach, (v_u * root[L"rr"_k]({V(0.3), V(0.6), v_s, v_k, V(3)}))}) * root[L"rr"_k]({V(0.72), V(1), v_s, v_k, V(4)})) * v_grow);
                V v_w0 = (v_u * root[L"rr"_k]({V(0.026), V(0.04), v_s, v_k, V(5)}));
                V v_m = V(12);
                V v_Lp = list({});
                V v_Rp = list({});
                V v_x = v_ox;
                V v_y = v_oy;
                V v_an = v_an0;
                for(V v_i = V(0); V(v_i <= v_m); (v_i++)){
                    verifyBudget();
                    V v_f = (v_i / v_m);
                    V v_w = (((v_w0 * (V(1) - (v_f * V(0.8)))) * (V(v_i == v_m) ? V(0.25) : V(1))) * (V(1) + (V(0.18) * V(std::sin(((v_f * V(9.4))).number())))));
                    v_Lp.invoke(L"push"_k, {list({(v_x - (V(std::sin((v_an).number())) * v_w)), (v_y + (V(std::cos((v_an).number())) * v_w))})});
                    v_Rp.invoke(L"push"_k, {list({(v_x + (V(std::sin((v_an).number())) * v_w)), (v_y - (V(std::cos((v_an).number())) * v_w))})});
                    (v_an = (v_an0 + ((root[L"noise1"_k]({((v_f * V(2.2)) + (v_env[L"ltb"_k] * V(0.12))), (v_s + (v_k * V(7)))}) * V(0.5)) * v_f)));
                    (v_x += ((V(std::cos((v_an).number())) * v_Lf) / v_m));
                    (v_y += ((V(std::sin((v_an).number())) * v_Lf) / v_m));
                    if(v_overlaps({v_bb, v_x, v_y, v_x, v_y, (v_u * V(0.03))})){
                        v_Lp.invoke(L"push"_k, {list({v_x, v_y})});
                        break;
                    }
                }
                v_env.invoke(L"blob"_k, {v_Lp.invoke(L"concat"_k, {v_Rp.invoke(L"reverse"_k)}), v_col, V(0.92), V(false)});
            }
            return {};
        })}
    })});
    v_regD({L"hzHandprints"_v, record({
        {L"name"_k, L"窓の手形"_v},
        {L"en"_k, L"Handprints"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"blobs"_v},
        {L"draw"_k, formula([=](Arguments args125) mutable -> V {
            V v_env = args125[0];
            V v_bb0 = args125[1];
            V v_Pd = args125[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item126 = v_env;
            V v_sc = item126[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_ctx = v_env[L"ctx"_k];
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            if(V(v_out <= V(0))){
                return V{};
            }
            V v_col = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.42)}) : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.3)}));
            V v_n = (V(2) + (v_Pd[L"n"_k] | V(0)));
            for(V v_k = V(0); ([&](V t)->V{return bool(t) ? V(v_k < V(5)) : t;})(V(v_k < v_n)); (v_k++)){
                verifyBudget();
                V v_sp = v_farSpot({v_env, v_bb, v_s, (v_k + V(11)), V(0.09), V(0.12)});
                V v_R = ((v_u * (v_Pd[L"big"_k] ? V(0.07) : V(0.055))) * root[L"rr"_k]({V(0.85), V(1.15), v_s, v_k, V(1)}));
                if(V(v_sp[L"d"_k] < (v_R * V(2.6)))){
                    continue;
                }
                V v_t0 = ((V(0.25) + (v_k * V(0.5))) + (root[L"r"_k]({v_s, v_k, V(2)}) * V(0.3)));
                V v_pr = v_clamp({((v_env[L"lt"_k] - v_t0) / V(0.12))});
                if(V(v_pr <= V(0))){
                    continue;
                }
                V v_age = (v_env[L"lt"_k] - v_t0);
                V v_a = ((v_out * v_pr) * (V(0.2) + (V(0.2) * V(std::exp((((-v_age) * V(0.6))).number())))));
                V v_run = v_E[L"outCubic"_k]({v_clamp({(v_age / V(4))})});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_sp[L"x"_k], v_sp[L"y"_k]});
                v_ctx.invoke(L"rotate"_k, {(root[L"rs"_k]({v_s, v_k, V(3)}) * V(0.6))});
                v_ctx.invoke(L"scale"_k, {(V(root[L"r"_k]({v_s, v_k, V(4)}) < V(0.5)) ? (-V(1)) : V(1)), V(1)});
                V v_sc0 = (V(0.93) + (V(0.07) * v_E[L"outCubic"_k]({v_pr})));
                v_ctx.invoke(L"scale"_k, {v_sc0, v_sc0});
                (v_ctx.at(L"fillStyle"_k) = v_col);
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {V(0), (v_R * V(0.25)), (v_R * V(0.62)), (v_R * V(0.7)), V(0), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                for(V v_f = V(0); V(v_f < V(4)); (v_f++)){
                    verifyBudget();
                    V v_fa = ((-V(0.42)) + (v_f * V(0.28)));
                    V v_len = (v_R * list({V(0.95), V(1.12), V(1.05), V(0.82)})[v_f]);
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"rotate"_k, {v_fa});
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"ellipse"_k, {V(0), (((-v_R) * V(0.55)) - (v_len * V(0.5))), (v_R * V(0.14)), (v_len * V(0.5)), V(0), V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                    v_ctx.invoke(L"restore"_k);
                }
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"rotate"_k, {(-V(1.15))});
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {V(0), ((-v_R) * V(0.8)), (v_R * V(0.15)), (v_R * V(0.42)), V(0), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
                v_ctx.invoke(L"restore"_k);
                for(V v_f = V(0); V(v_f < V(3)); (v_f++)){
                    verifyBudget();
                    V v_x = ((v_sp[L"x"_k] + (((v_f - V(1)) * v_R) * V(0.42))) + ((root[L"rs"_k]({v_s, v_k, v_f, V(5)}) * v_R) * V(0.1)));
                    V v_Ld = ((v_R * root[L"rr"_k]({V(0.8), V(2.2), v_s, v_k, v_f, V(6)})) * v_run);
                    if(([&](V t)->V{return bool(t) ? V(!v_overlaps({v_bb, v_x, ((v_sp[L"y"_k] + (v_R * V(0.9))) + v_Ld), v_x, ((v_sp[L"y"_k] + (v_R * V(0.9))) + v_Ld), (v_u * V(0.02))})) : t;})(V(v_Ld > V(2)))){
                        v_env.invoke(L"line"_k, {list({list({v_x, (v_sp[L"y"_k] + (v_R * V(0.9)))}), list({v_x, ((v_sp[L"y"_k] + (v_R * V(0.9))) + v_Ld)})}), v_col, maximum({V(1.2), (v_R * V(0.07))}), (v_a * V(0.8)), V(false)});
                    }
                }
            }
            return {};
        })}
    })});
    v_regD({L"hzBareBulb"_v, record({
        {L"name"_k, L"揺れる裸電球"_v},
        {L"en"_k, L"Bare Bulb"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args127) mutable -> V {
            V v_env = args127[0];
            V v_bb0 = args127[1];
            V v_Pd = args127[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item128 = v_env;
            V v_W = item128[L"W"_k];
            V v_sc = item128[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_ctx = v_env[L"ctx"_k];
            V v_x = ((v_W * (v_Pd[L"right"_k] ? V(0.84) : V(0.16))) + ((root[L"rs"_k]({v_s, V(1)}) * v_W) * V(0.04)));
            V v_Lc = (v_u * (v_Pd[L"big"_k] ? V(0.2) : V(0.14)));
            if(([&](V t)->V{return bool(t) ? V(v_x < (v_bb[L"x1"_k] + (v_u * V(0.1)))) : t;})(([&](V t)->V{return bool(t) ? V(v_x > (v_bb[L"x0"_k] - (v_u * V(0.1)))) : t;})(V(v_bb[L"y0"_k] < (v_Lc + (v_u * V(0.12))))))){
                V v_nx = (v_Pd[L"right"_k] ? (v_bb[L"x1"_k] + (v_u * V(0.12))) : (v_bb[L"x0"_k] - (v_u * V(0.12))));
                if(([&](V t)->V{return bool(t) ? V(v_nx < (v_W - (v_u * V(0.06)))) : t;})(V(v_nx > (v_u * V(0.06))))){
                    (v_x = v_nx);
                }else{
                    (v_Lc = maximum({(v_u * V(0.02)), (v_bb[L"y0"_k] - (v_u * V(0.11)))}));
                }
            }
            V v_L = ((v_Lc * v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(0.5))})})) * (V(1) - v_E[L"inCubic"_k]({v_clamp({((v_env[L"pOut"_k] * V(1.2)) - V(0.2))})})));
            if(V(v_L <= V(1))){
                return V{};
            }
            V v_ang = (((V(std::sin((((v_env[L"ltb"_k] * V(1.9)) + (root[L"r"_k]({v_s, V(2)}) * V(6)))).number())) * (V(5) + (V(8) * V(std::exp((((-maximum({V(0), v_env[L"ltb"_k]})) * V(0.35))).number()))))) * v_DEG) * (V(0.4) + (V(0.6) * ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]))));
            V v_bx = (v_x + (V(std::sin((v_ang).number())) * v_L));
            V v_by = (V(std::cos((v_ang).number())) * v_L);
            V v_r = (v_u * V(0.018));
            V v_lv = (V(v_env[L"lt"_k] < V(0.75)) ? (([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_env[L"step"_k], V(3)}) < V(0.55)) : t;})(V(v_env[L"lt"_k] > V(0.3))) ? V(1) : V(0.08)) : v_lamp({v_env[L"t"_k], v_s, V(1.3)}));
            if(V(v_env[L"pOut"_k] > V(0))){
                (v_lv *= ((V(root[L"r"_k]({v_s, v_env[L"step"_k], V(4)}) < V(0.5)) ? V(0.15) : V(1)) * (V(1) - v_clamp({(v_env[L"pOut"_k] * V(2))}))));
            }
            V v_col = v_dimC({v_sc, V(0.5)});
            V v_Lg = v_glowC({v_sc});
            v_env.invoke(L"line"_k, {list({list({v_x, (-V(2))}), list({v_bx, v_by})}), v_col, maximum({V(1.2), (v_u * V(0.0022))}), V(1), V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_bx - ((V(std::sin((v_ang).number())) * v_r) * V(1.5))), (v_by - ((V(std::cos((v_ang).number())) * v_r) * V(1.5)))}), list({v_bx, v_by})}), v_col, (v_r * V(0.8)), V(1), V(false)});
            V v_cx = (v_bx + ((V(std::sin((v_ang).number())) * v_r) * V(0.9)));
            V v_cy = (v_by + ((V(std::cos((v_ang).number())) * v_r) * V(0.9)));
            if(V(v_lv > V(0.02))){
                v_ctx.invoke(L"save"_k);
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, (v_u * V(0.12))});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_Lg, (V(0.3) * v_lv).invoke(L"toFixed"_k, {V(3)})})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_Lg, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_u * V(0.12)), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
            }
            v_env.invoke(L"circle"_k, {v_cx, v_cy, v_r, v_Lg, v_col, maximum({V(1), (v_u * V(0.002))}), V(1), V(false)});
            if(V(v_lv < V(0.9))){
                v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_r * V(0.93)), v_sc[L"bg"_k], V(nullptr), V(0), (v_clamp({(V(1) - v_lv)}) * V(0.85)), V(false)});
            }
            return {};
        })}
    })});
    v_regD({L"hzDoorAjar"_v, record({
        {L"name"_k, L"開きかけの扉"_v},
        {L"en"_k, L"Door Ajar"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args129) mutable -> V {
            V v_env = args129[0];
            V v_bb0 = args129[1];
            V v_Pd = args129[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item130 = v_env;
            V v_W = item130[L"W"_k];
            V v_H = item130[L"H"_k];
            V v_sc = item130[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_dw = (v_u * (v_Pd[L"big"_k] ? V(0.12) : V(0.095)));
            V v_dh = (v_dw * V(2.15));
            V v_right = V(!V(!v_Pd[L"right"_k]));
            V v_xOf = formula([=](Arguments args131) mutable -> V {
                V v_r = args131[0];
                return (v_r ? ((v_W - (v_u * V(0.06))) - v_dw) : (v_u * V(0.06)));
            });
            V v_gy = (v_H - (v_u * V(0.05)));
            if(v_overlaps({v_bb, v_xOf({v_right}), (v_gy - v_dh), (v_xOf({v_right}) + v_dw), v_gy, (v_u * V(0.03))})){
                (v_right = V(!v_right));
                if(v_overlaps({v_bb, v_xOf({v_right}), (v_gy - v_dh), (v_xOf({v_right}) + v_dw), v_gy, (v_u * V(0.03))})){
                    V v_k = v_clamp({(((v_gy - v_bb[L"y1"_k]) - (v_u * V(0.04))) / v_dh), V(0), V(1)});
                    if(V(v_k < V(0.35))){
                        return V{};
                    }
                    (v_dw *= v_k);
                    (v_dh *= v_k);
                }
            }
            V v_x = v_xOf({v_right});
            V v_y = (v_gy - v_dh);
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(0.5))})});
            V v_col = v_dimC({v_sc, V(0.4)});
            V v_lw = maximum({V(1.2), (v_u * V(0.0024))});
            V v_Lg = v_glowC({v_sc});
            v_env.invoke(L"polyPartial"_k, {list({list({v_x, v_gy}), list({v_x, v_y}), list({(v_x + v_dw), v_y}), list({(v_x + v_dw), v_gy})}), v_e, v_col, v_lw, v_out, V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_x - (v_dw * V(0.5))), v_gy}), list({(v_x + (v_dw * V(1.5))), v_gy})}), v_col, v_lw, ((V(0.6) * v_e) * v_out), V(false)});
            V v_op = (((V(0.07) * v_E[L"outCubic"_k]({v_clamp({((v_env[L"lt"_k] - V(0.5)) / V(0.5))})})) + (V(0.24) * v_E[L"inOutSine"_k]({v_clamp({(((v_env[L"lt"_k] - V(1.5)) - root[L"r"_k]({v_s, V(1)})) / V(1.8))})}))) * (V(1) - v_E[L"outExpo"_k]({v_clamp({(v_env[L"pOut"_k] * V(2.5))})})));
            if(V(v_op <= V(0.003))){
                return V{};
            }
            V v_hinge = (v_right ? (v_x + v_dw) : v_x);
            V v_dir = (v_right ? (-V(1)) : V(1));
            V v_lv = (V(0.85) + (V(0.15) * root[L"r"_k]({v_s, v_env[L"step"_k], V(2)})));
            V v_sw = (v_dw * v_op);
            v_env.invoke(L"rect"_k, {(v_right ? (v_hinge - v_sw) : v_hinge), (v_y + v_lw), v_sw, (v_dh - v_lw), v_Lg, (V(0.85) * v_lv), V(false)});
            v_env.invoke(L"poly"_k, {list({list({v_hinge, v_gy}), list({(v_hinge + (v_dir * v_sw)), v_gy}), list({(v_hinge + (v_dir * ((v_sw * V(2.4)) + (v_dw * V(0.5))))), (v_gy + (v_u * V(0.045)))}), list({(v_hinge + ((v_dir * v_dw) * V(0.2))), (v_gy + (v_u * V(0.045)))})}), v_Lg, (V(0.14) * v_lv), V(false)});
            v_env.invoke(L"circle"_k, {(v_hinge + (v_dir * (v_sw + (v_dw * V(0.1))))), (v_y + (v_dh * V(0.55))), maximum({V(1.5), (v_dw * V(0.035))}), v_col, V(nullptr), V(0), v_out, V(false)});
            return {};
        })}
    })});
    v_regD({L"hzCobweb"_v, record({
        {L"name"_k, L"隅の蜘蛛の巣"_v},
        {L"en"_k, L"Cobweb"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"leaders"_v},
        {L"draw"_k, formula([=](Arguments args132) mutable -> V {
            V v_env = args132[0];
            V v_bb0 = args132[1];
            V v_Pd = args132[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item133 = v_env;
            V v_W = item133[L"W"_k];
            V v_H = item133[L"H"_k];
            V v_sc = item133[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            if(V(v_out <= V(0))){
                return V{};
            }
            V v_right = V(!V(!v_Pd[L"right"_k]));
            V v_low = ([&](V t)->V{return bool(t) ? V(v_bb[L"y1"_k] < (v_H - (v_u * V(0.2)))) : t;})(V(v_bb[L"y0"_k] < (v_u * V(0.2))));
            V v_ox = (v_right ? v_W : V(0));
            V v_oy = (v_low ? v_H : V(0));
            V v_dx = (v_right ? (-V(1)) : V(1));
            V v_dy = (v_low ? (-V(1)) : V(1));
            V v_R = (v_u * (v_Pd[L"big"_k] ? V(0.36) : V(0.27)));
            (v_R = minimum({v_R, maximum({(v_u * V(0.1)), (v_distBB({v_bb, v_ox, v_oy}) - (v_u * V(0.03)))})}));
            V v_col = v_dimC({v_sc, V(0.42)});
            V v_lw = maximum({V(1), (v_u * V(0.0016))});
            V v_nR = V(6);
            V v_sway = (V(std::sin(((v_env[L"ltb"_k] * V(0.9))).number())) * V(0.012));
            V v_ends = list({});
            for(V v_i = V(0); V(v_i < v_nR); (v_i++)){
                verifyBudget();
                V v_an = (((((v_i / (v_nR - V(1))) * V(3.141592653589793)) / V(2)) + (([&](V t)->V{return bool(t) ? V(v_i < (v_nR - V(1))) : t;})(V(v_i > V(0))) ? (root[L"rs"_k]({v_s, v_i, V(1)}) * V(0.07)) : V(0))) + (v_sway * (v_i - V(2.5))));
                V v_len = (v_R * (([&](V t)->V{return bool(t) ? t : V(v_i == (v_nR - V(1)));})(V(v_i == V(0))) ? V(1.12) : root[L"rr"_k]({V(0.8), V(1.05), v_s, v_i, V(2)})));
                v_ends.invoke(L"push"_k, {list({(V(std::cos((v_an).number())) * v_dx), (V(std::sin((v_an).number())) * v_dy), v_len})});
                v_env.invoke(L"polyPartial"_k, {list({list({v_ox, v_oy}), list({(v_ox + (v_ends[v_i][V(0)] * v_len)), (v_oy + (v_ends[v_i][V(1)] * v_len))})}), v_E[L"outCubic"_k]({v_clamp({((v_env[L"lt"_k] - (v_i * V(0.05))) / V(0.45))})}), v_col, v_lw, v_out, V(false)});
            }
            V v_rings = V(5);
            for(V v_q = V(0); V(v_q < v_rings); (v_q++)){
                verifyBudget();
                V v_f = (V(0.24) + (V(0.17) * v_q));
                V v_pts = list({});
                for(V v_i = V(0); V(v_i < v_nR); (v_i++)){
                    verifyBudget();
                    V v_a = v_ends[v_i];
                    V v_r1 = minimum({v_a[V(2)], ((v_R * v_f) * (V(1) + (root[L"rs"_k]({v_s, v_q, v_i, V(3)}) * V(0.05))))});
                    v_pts.invoke(L"push"_k, {list({(v_ox + (v_a[V(0)] * v_r1)), (v_oy + (v_a[V(1)] * v_r1))})});
                    if(V(v_i < (v_nR - V(1)))){
                        V v_b = v_ends[(v_i + V(1))];
                        V v_r2 = minimum({v_b[V(2)], (v_R * v_f)});
                        V v_mx = (((v_a[V(0)] * v_r1) + (v_b[V(0)] * v_r2)) / V(2));
                        V v_my = (((v_a[V(1)] * v_r1) + (v_b[V(1)] * v_r2)) / V(2));
                        v_pts.invoke(L"push"_k, {list({(v_ox + (v_mx * V(0.9))), (v_oy + (v_my * V(0.9)))})});
                    }
                }
                v_env.invoke(L"polyPartial"_k, {v_pts, v_clamp({(((v_env[L"lt"_k] - V(0.4)) - (v_q * V(0.22))) / V(0.5))}), v_col, v_lw, (v_out * V(0.85)), V(false)});
            }
            if(V(!v_low)){
                V v_a = v_ends[V(2)];
                V v_hx = (v_ox + ((v_a[V(0)] * v_a[V(2)]) * V(0.7)));
                V v_hy = (v_oy + ((v_a[V(1)] * v_a[V(2)]) * V(0.7)));
                V v_tl = (((v_u * V(0.16)) * v_E[L"inOutSine"_k]({v_clamp({((v_env[L"lt"_k] - V(1.4)) / V(2.6))})})) * v_out);
                if(([&](V t)->V{return bool(t) ? V(!v_overlaps({v_bb, v_hx, v_hy, v_hx, (v_hy + v_tl), (v_u * V(0.03))})) : t;})(V(v_tl > V(2)))){
                    V v_wob = ((V(std::sin(((v_env[L"ltb"_k] * V(1.4))).number())) * v_u) * V(0.004));
                    v_env.invoke(L"line"_k, {list({list({v_hx, v_hy}), list({(v_hx + v_wob), (v_hy + v_tl)})}), v_col, v_lw, v_out, V(false)});
                    v_env.invoke(L"circle"_k, {(v_hx + v_wob), (v_hy + v_tl), (v_u * V(0.005)), v_col, V(nullptr), V(0), v_out, V(false)});
                }
            }
            return {};
        })}
    })});
    v_regD({L"hzFilmDirt"_v, record({
        {L"name"_k, L"古いフィルムの傷"_v},
        {L"en"_k, L"Film Dirt"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"editorial"_v})})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"slash"_v},
        {L"draw"_k, formula([=](Arguments args134) mutable -> V {
            V v_env = args134[0];
            V v_bb0 = args134[1];
            V v_Pd = args134[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item135 = v_env;
            V v_W = item135[L"W"_k];
            V v_H = item135[L"H"_k];
            V v_sc = item135[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_st = v_env[L"step"_k];
            V v_k = (v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(0.3))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_k <= V(0))){
                return V{};
            }
            V v_col = v_sc[L"fg"_k];
            V v_lw = maximum({V(1), (v_u * V(0.0014))});
            V v_pd = (v_u * V(0.02));
            for(V v_i = V(0); V(v_i < (V(2) + (v_Pd[L"n"_k] | V(0)))); (v_i++)){
                verifyBudget();
                V v_run = ((v_st + (v_i * V(5))) >> V(3));
                if(V(root[L"r"_k]({v_s, v_i, v_run, V(1)}) < V(0.35))){
                    continue;
                }
                V v_x = ((v_W * root[L"r"_k]({v_s, v_i, v_run, V(2)})) + ((root[L"rs"_k]({v_s, v_i, v_st, V(3)}) * v_u) * V(0.003)));
                V v_a = ((V(0.3) * v_k) * (V(0.5) + (V(0.5) * root[L"r"_k]({v_s, v_i, v_st, V(4)}))));
                V v_y0 = ((v_H * root[L"r"_k]({v_s, v_i, v_run, V(5)})) * V(0.3));
                V v_y1 = (v_H * (V(0.7) + (V(0.3) * root[L"r"_k]({v_s, v_i, v_run, V(6)}))));
                if(([&](V t)->V{return bool(t) ? V(v_x < (v_bb[L"x1"_k] + v_pd)) : t;})(V(v_x > (v_bb[L"x0"_k] - v_pd)))){
                    if(V((v_bb[L"y0"_k] - v_pd) > v_y0)){
                        v_env.invoke(L"line"_k, {list({list({v_x, v_y0}), list({v_x, (v_bb[L"y0"_k] - v_pd)})}), v_col, v_lw, v_a, V(false)});
                    }
                    if(V(v_y1 > (v_bb[L"y1"_k] + v_pd))){
                        v_env.invoke(L"line"_k, {list({list({v_x, (v_bb[L"y1"_k] + v_pd)}), list({v_x, v_y1})}), v_col, v_lw, v_a, V(false)});
                    }
                }else{
                    v_env.invoke(L"line"_k, {list({list({v_x, v_y0}), list({v_x, v_y1})}), v_col, v_lw, v_a, V(false)});
                }
            }
            V v_n = (V(6) + ((v_Pd[L"n"_k] | V(0)) * V(3)));
            V v_q = (v_st >> V(1));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x = (v_W * root[L"r"_k]({v_s, v_i, v_q, V(7)}));
                V v_y = (v_H * root[L"r"_k]({v_s, v_i, v_q, V(8)}));
                if(v_overlaps({v_bb, v_x, v_y, v_x, v_y, (v_u * V(0.035))})){
                    continue;
                }
                V v_r = (v_u * root[L"rr"_k]({V(0.0015), V(0.006), v_s, v_i, v_q, V(9)}));
                V v_a = (V(0.55) * v_k);
                if(V((v_i % V(3)) == V(0))){
                    V v_an = (root[L"r"_k]({v_s, v_i, v_q, V(10)}) * v_TAU);
                    V v_l = (v_r * V(5));
                    v_env.invoke(L"line"_k, {list({list({v_x, v_y}), list({(v_x + (V(std::cos((v_an).number())) * v_l)), (v_y + (V(std::sin((v_an).number())) * v_l))}), list({(v_x + ((V(std::cos(((v_an + V(0.7))).number())) * v_l) * V(1.6))), (v_y + ((V(std::sin(((v_an + V(0.7))).number())) * v_l) * V(1.6)))})}), v_col, v_lw, v_a, V(false)});
                }else{
                    v_env.invoke(L"circle"_k, {v_x, v_y, v_r, v_col, V(nullptr), V(0), v_a, V(false)});
                }
            }
            return {};
        })}
    })});
    V v_bgRun = cache();
    V v_bgT = formula([=](Arguments args136) mutable -> V {
        V v_env = args136[0];
        V v_c = v_env[L"cut"_k];
        if(V(!v_c)){
            return v_env[L"t"_k];
        }
        V v_s = v_bgRun.invoke(L"get"_k, {v_c});
        if(V(!(v_s).present())){
            (v_s = v_c[L"start"_k]);
            V v_cs = ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"cuts"_k] : t;})(v_env[L"plan"_k]));
            V v_P0 = ([&](V t)->V{return bool(t) ? t : record();})(v_c[L"bgP"_k]);
            for(V v_i = ((v_c[L"index"_k] | V(0)) - V(1)); ([&](V t)->V{return bool(t) ? V(v_i < v_cs[L"length"_k]) : t;})(V(v_i >= V(0))); (v_i--)){
                verifyBudget();
                V v_p = v_cs[v_i];
                if(([&](V t)->V{return bool(t) ? V(V(std::abs(((v_p[L"end"_k] - v_s)).number())) < V(0.06)) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return bool(t) ? t : record();})(v_p[L"bgP"_k])[L"seed"_k] == v_P0[L"seed"_k]) : t;})(V(v_p[L"bg"_k] == v_c[L"bg"_k])))){
                    (v_s = v_p[L"start"_k]);
                }else{
                    break;
                }
            }
            v_bgRun.invoke(L"set"_k, {v_c, v_s});
        }
        return (v_env[L"t"_k] - v_s);
    });
    V v_glowK = formula([=](Arguments args137) mutable -> V {
        V v_sc = args137[0];
        return (v_isDark({v_sc[L"bg"_k]}) ? V(1) : V(2.3));
    });
    V v_regB = formula([=](Arguments args138) mutable -> V {
        V v_k = args138[0];
        V v_d = args138[1];
        return root[L"register"_k]({L"bg"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args139) mutable -> V {
                V v_env = args139[0];
                V v_Pm = args139[1];
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup140{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_env, ([&](V t)->V{return bool(t) ? t : record();})(v_Pm), v_ctx});
                }}
                return {};
            })}
        })}), v_P});
    });
    V v_vign = formula([=](Arguments args141) mutable -> V {
        V v_env = args141[0];
        V v_ctx = args141[1];
        V v_a = args141[2];
        V v_r0 = fallback(args141[3], V(0.3));
        V item142 = v_env;
        V v_W = item142[L"W"_k];
        V v_H = item142[L"H"_k];
        V v_sc = item142[L"sc"_k];
        V v_dk = v_nightC({v_sc});
        V v_v = v_ctx.invoke(L"createRadialGradient"_k, {(v_W / V(2)), (v_H / V(2)), (minimum({v_W, v_H}) * v_r0), (v_W / V(2)), (v_H / V(2)), (V(std::hypot((v_W).number(), (v_H).number())) * V(0.62))});
        v_v.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_dk, V(0)})});
        v_v.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_dk, v_a.invoke(L"toFixed"_k, {V(3)})})});
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        (v_ctx.at(L"fillStyle"_k) = v_v);
        v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
        return {};
    });
    v_regB({L"hzFogBanks"_v, record({
        {L"name"_k, L"流れる霧"_v},
        {L"en"_k, L"Drifting Fog"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args143) mutable -> V {
            V v_rng = args143[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"sp"_k, v_rng.invoke(L"range"_k, {V(0.6), V(1.3)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.15)})}});
        })},
        {L"draw"_k, formula([=](Arguments args144) mutable -> V {
            V v_env = args144[0];
            V v_Pm = args144[1];
            V v_ctx = args144[2];
            V item145 = v_env;
            V v_W = item145[L"W"_k];
            V v_H = item145[L"H"_k];
            V v_sc = item145[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_u = v_U({v_env});
            V v_s = (v_Pm[L"seed"_k] | V(0));
            V v_fi = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(1))})});
            V v_fog = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.65)}) : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.6)}));
            V v_a0 = ((([&](V t)->V{return bool(t) ? t : V(0.12);})(v_Pm[L"a"_k]) * v_fi) * (v_isDark({v_sc[L"bg"_k]}) ? V(1) : V(1.5)));
            for(V v_i = V(0); V(v_i < ([&](V t)->V{return bool(t) ? t : V(5);})(v_Pm[L"n"_k])); (v_i++)){
                verifyBudget();
                for(V v_j = V(0); V(v_j < V(2)); (v_j++)){
                    verifyBudget();
                    V v_rx = (v_W * root[L"rr"_k]({V(0.4), V(0.75), v_s, v_i, v_j, V(2)}));
                    V v_ry = (v_u * root[L"rr"_k]({V(0.06), V(0.15), v_s, v_i, V(3)}));
                    V v_y = ((v_H * (V(0.1) + (V(0.85) * root[L"r"_k]({v_s, v_i, V(1)})))) + ((V(std::sin((((v_t * V(0.13)) + (v_i * V(2)))).number())) * v_u) * V(0.02)));
                    V v_v = ((root[L"rr"_k]({V(0.01), V(0.028), v_s, v_i, V(4)}) * ((v_i % V(2)) ? (-V(1)) : V(1))) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"sp"_k]));
                    V v_span = (v_W + (v_rx * V(2)));
                    V v_x = (v_wrap({((((v_W * root[L"r"_k]({v_s, v_i, v_j, V(5)})) * V(2)) + ((v_t * v_v) * v_W)) + ((v_j * v_span) / V(2))), v_span}) - v_rx);
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_x, v_y});
                    v_ctx.invoke(L"scale"_k, {V(1), (v_ry / v_rx)});
                    V v_g = v_ctx.invoke(L"createRadialGradient"_k, {V(0), V(0), V(0), V(0), V(0), v_rx});
                    V v_br = (V(0.75) + (V(0.25) * V(std::sin(((((v_t * V(0.21)) + v_i) + v_j)).number()))));
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_fog, (v_a0 * v_br).invoke(L"toFixed"_k, {V(3)})})});
                    v_g.invoke(L"addColorStop"_k, {V(0.6), root[L"rgba"_k]({v_fog, ((v_a0 * v_br) * V(0.42)).invoke(L"toFixed"_k, {V(3)})})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_fog, V(0)})});
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {(-v_rx), (-v_rx), (v_rx * V(2)), (v_rx * V(2))});
                    v_ctx.invoke(L"restore"_k);
                }
            }
            V v_g2 = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_H * V(0.6)), V(0), v_H});
            v_g2.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_fog, V(0)})});
            v_g2.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_fog, (v_a0 * V(0.9)).invoke(L"toFixed"_k, {V(3)})})});
            (v_ctx.at(L"fillStyle"_k) = v_g2);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_H * V(0.6)), v_W, (v_H * V(0.4))});
            v_vign({v_env, v_ctx, (V(0.4) * v_fi)});
            return {};
        })}
    })});
    v_regB({L"hzSwingLight"_v, record({
        {L"name"_k, L"揺れる灯り"_v},
        {L"en"_k, L"Swinging Light"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args146) mutable -> V {
            V v_rng = args146[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"x"_k, v_rng.invoke(L"range"_k, {V(0.38), V(0.62)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(11), V(18)})}, {L"w"_k, v_rng.invoke(L"range"_k, {V(0.55), V(0.85)})}, {L"half"_k, v_rng.invoke(L"range"_k, {V(13), V(18)})}});
        })},
        {L"draw"_k, formula([=](Arguments args147) mutable -> V {
            V v_env = args147[0];
            V v_Pm = args147[1];
            V v_ctx = args147[2];
            V item148 = v_env;
            V v_W = item148[L"W"_k];
            V v_H = item148[L"H"_k];
            V v_sc = item148[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_u = v_U({v_env});
            V v_s = (v_Pm[L"seed"_k] | V(0));
            V v_fi = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.8))})});
            V v_th = (((([&](V t)->V{return bool(t) ? t : V(14);})(v_Pm[L"amp"_k]) * v_DEG) * V(std::sin((((v_t * ([&](V t)->V{return bool(t) ? t : V(0.7);})(v_Pm[L"w"_k])) + (root[L"r"_k]({v_s, V(1)}) * V(6)))).number()))) * (V(0.35) + (V(0.65) * ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]))));
            V v_px = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Pm[L"x"_k]));
            V v_py = ((-v_u) * V(0.04));
            V v_Ll = (V(std::hypot((v_W).number(), (v_H).number())) * V(1.1));
            V v_hw = (V(std::tan(((([&](V t)->V{return bool(t) ? t : V(15);})(v_Pm[L"half"_k]) * v_DEG)).number())) * v_Ll);
            V v_lv = (v_lamp({v_t, v_s, V(0.5)}) * v_fi);
            V v_L = v_glowC({v_sc});
            V v_dk = (v_isDark({v_sc[L"bg"_k]}) ? v_nightC({v_sc}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.55)}));
            V v_cone = formula([=](Arguments ) mutable -> V {
                v_ctx.invoke(L"moveTo"_k, {((-v_u) * V(0.02)), V(0)});
                v_ctx.invoke(L"lineTo"_k, {(v_u * V(0.02)), V(0)});
                v_ctx.invoke(L"lineTo"_k, {v_hw, v_Ll});
                v_ctx.invoke(L"lineTo"_k, {(-v_hw), v_Ll});
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_px, v_py});
            v_ctx.invoke(L"rotate"_k, {(-v_th)});
            (v_ctx.at(L"fillStyle"_k) = v_dk);
            (v_ctx.at(L"globalAlpha"_k) = ((v_isDark({v_sc[L"bg"_k]}) ? V(0.5) : V(0.2)) * v_fi));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {((-v_Ll) * V(2)), (-v_Ll), (v_Ll * V(4)), (v_Ll * V(3))});
            v_cone({});
            v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), V(0), V(0), v_Ll});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_L, (V(0.17) * v_lv).invoke(L"toFixed"_k, {V(3)})})});
            v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_L, (V(0.06) * v_lv).invoke(L"toFixed"_k, {V(3)})})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_L, V(0)})});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"beginPath"_k);
            v_cone({});
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"fillStyle"_k) = v_dimC({v_sc, V(0.4)}));
            (v_ctx.at(L"globalAlpha"_k) = v_fi);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {((-v_u) * V(0.012)), (v_u * V(0.075))});
            v_ctx.invoke(L"lineTo"_k, {(v_u * V(0.012)), (v_u * V(0.075))});
            v_ctx.invoke(L"lineTo"_k, {(v_u * V(0.04)), (v_u * V(0.105))});
            v_ctx.invoke(L"lineTo"_k, {((-v_u) * V(0.04)), (v_u * V(0.105))});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"fillRect"_k, {((-v_u) * V(0.0015)), V(0), (v_u * V(0.003)), (v_u * V(0.075))});
            v_ctx.invoke(L"restore"_k);
            V v_fx = (v_px + (V(std::tan((v_th).number())) * ((v_H * V(0.94)) - v_py)));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_fx, (v_H * V(0.94))});
            v_ctx.invoke(L"scale"_k, {V(1), V(0.14)});
            V v_g2 = v_ctx.invoke(L"createRadialGradient"_k, {V(0), V(0), V(0), V(0), V(0), (v_u * V(0.5))});
            v_g2.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_L, (V(0.14) * v_lv).invoke(L"toFixed"_k, {V(3)})})});
            v_g2.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_L, V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g2);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {V(0), V(0), (v_u * V(0.5)), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    v_regB({L"hzFarWindows"_v, record({
        {L"name"_k, L"消える窓明かり"_v},
        {L"en"_k, L"Windows Going Out"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args150) mutable -> V {
            V v_rng = args150[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(6), V(9)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(20), V(28)})}, {L"keep"_k, v_rng.invoke(L"int"_k, {V(0), V(8)})}});
        })},
        {L"draw"_k, formula([=](Arguments args151) mutable -> V {
            V v_env = args151[0];
            V v_Pm = args151[1];
            V v_ctx = args151[2];
            V item152 = v_env;
            V v_W = item152[L"W"_k];
            V v_H = item152[L"H"_k];
            V v_sc = item152[L"sc"_k];
            V v_u = v_U({v_env});
            V v_s = (v_Pm[L"seed"_k] | V(0));
            V v_t = v_bgT({v_env});
            V v_fi = v_E[L"outCubic"_k]({v_clamp({(v_t / V(0.8))})});
            V v_per = ([&](V t)->V{return bool(t) ? t : V(24);})(v_Pm[L"per"_k]);
            V v_cyc = v_wrap({v_t, v_per});
            V v_st = V(std::floor(((v_env[L"t"_k] * V(24))).number()));
            V v_n = ([&](V t)->V{return bool(t) ? t : V(7);})(v_Pm[L"n"_k]);
            V v_hc = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.075)}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.16)}));
            V v_wc = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"accent"_k], V(0.2)}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.7)}));
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_H * V(0.55)), V(0), v_H});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_hc, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_hc, (V(0.5) * v_fi).invoke(L"toFixed"_k, {V(3)})})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_H * V(0.55)), v_W, (v_H * V(0.45))});
            V v_keep = ((v_Pm[L"keep"_k] | V(0)) % v_n);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_w = ((v_W / v_n) * root[L"rr"_k]({V(0.72), V(1.02), v_s, v_i, V(1)}));
                V v_x = ((v_W * (v_i / v_n)) + ((root[L"rs"_k]({v_s, v_i, V(2)}) * v_W) * V(0.012)));
                V v_h = (v_u * root[L"rr"_k]({V(0.11), V(0.27), v_s, v_i, V(3)}));
                V v_y = (v_H - (v_h * v_fi));
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                (v_ctx.at(L"fillStyle"_k) = v_hc);
                v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_w, (v_h + V(2))});
                if(V(root[L"r"_k]({v_s, v_i, V(4)}) < V(0.6))){
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {(v_x - (v_w * V(0.04))), (v_y + V(1))});
                    v_ctx.invoke(L"lineTo"_k, {(v_x + (v_w / V(2))), (v_y - (v_h * root[L"rr"_k]({V(0.18), V(0.34), v_s, v_i, V(5)})))});
                    v_ctx.invoke(L"lineTo"_k, {(v_x + (v_w * V(1.04))), (v_y + V(1))});
                    v_ctx.invoke(L"closePath"_k);
                    v_ctx.invoke(L"fill"_k);
                }
                V v_nw = (V(1) + (root[L"h"_k]({v_s, v_i, V(6)}) % V(3)));
                V v_ww = minimum({(v_w * V(0.14)), (v_u * V(0.022))});
                V v_wh = (v_ww * V(1.3));
                for(V v_j = V(0); V(v_j < v_nw); (v_j++)){
                    verifyBudget();
                    V v_last = ([&](V t)->V{return bool(t) ? V(v_j == V(0)) : t;})(V(v_i == v_keep));
                    V v_off = (v_last ? (v_per * V(0.9)) : (v_per * (V(0.1) + (V(0.68) * root[L"r"_k]({v_s, v_i, v_j, V(7)})))));
                    V v_a = v_clamp({((v_cyc - (root[L"r"_k]({v_s, v_i, v_j, V(8)}) * V(0.8))) / V(0.4))});
                    if(V(v_cyc > v_off)){
                        (v_a = V(0));
                    }else{
                        if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_i, v_j, v_st, V(9)}) < V(0.5)) : t;})(V(v_cyc > (v_off - V(0.4))))){
                            (v_a *= V(0.25));
                        }
                    }
                    if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, (v_st >> V(1)), V(10)}) < V(0.3)) : t;})(([&](V t)->V{return bool(t) ? V(v_cyc > (v_per * V(0.74))) : t;})(v_last))){
                        (v_a *= V(0.3));
                    }
                    if(V(v_a <= V(0.01))){
                        continue;
                    }
                    V v_wx = ((v_x + (v_w * (V(0.18) + (V(0.64) * (V(v_nw == V(1)) ? V(0.5) : (v_j / (v_nw - V(1)))))))) - (v_ww / V(2)));
                    V v_wy = (v_y + (v_h * root[L"rr"_k]({V(0.22), V(0.55), v_s, v_i, v_j, V(11)})));
                    (v_ctx.at(L"globalAlpha"_k) = ((V(0.62) * v_a) * v_fi));
                    (v_ctx.at(L"fillStyle"_k) = v_wc);
                    v_ctx.invoke(L"fillRect"_k, {v_wx, v_wy, v_ww, v_wh});
                }
            }
            v_vign({v_env, v_ctx, (V(0.3) * v_fi), V(0.36)});
            return {};
        })}
    })});
    v_regB({L"hzHeadlights"_v, record({
        {L"name"_k, L"通り過ぎる光"_v},
        {L"en"_k, L"Passing Headlights"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args153) mutable -> V {
            V v_rng = args153[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(6.5), V(9.5)})}, {L"y"_k, v_rng.invoke(L"range"_k, {V(0.34), V(0.5)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.15)})}, {L"cols"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args154) mutable -> V {
            V v_env = args154[0];
            V v_Pm = args154[1];
            V v_ctx = args154[2];
            V item155 = v_env;
            V v_W = item155[L"W"_k];
            V v_H = item155[L"H"_k];
            V v_sc = item155[L"sc"_k];
            V v_u = v_U({v_env});
            V v_t = v_bgT({v_env});
            V v_fi = v_E[L"outCubic"_k]({v_clamp({(v_t / V(0.6))})});
            V v_per = ([&](V t)->V{return bool(t) ? t : V(8);})(v_Pm[L"per"_k]);
            V v_D = V(3.3);
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"dir"_k]);
            V v_L = v_glowC({v_sc});
            V v_cols = ([&](V t)->V{return bool(t) ? t : V(2);})(v_Pm[L"cols"_k]);
            V v_yc = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.42);})(v_Pm[L"y"_k]));
            if(V(!v_isDark({v_sc[L"bg"_k]}))){
                (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.5)}));
                (v_ctx.at(L"globalAlpha"_k) = (V(0.2) * v_fi));
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            }
            for(V v_q = V(0); V(v_q < V(2)); (v_q++)){
                verifyBudget();
                V v_p = ((v_wrap({(v_t + V(0.3)), v_per}) - (v_q * V(0.42))) / v_D);
                if(([&](V t)->V{return bool(t) ? t : V(v_p >= V(1));})(V(v_p <= V(0)))){
                    continue;
                }
                V v_pe = (V(v_dir > V(0)) ? v_p : (V(1) - v_p));
                V v_xc = v_lerp({((-v_u) * V(0.55)), (v_W + (v_u * V(0.55))), v_pe});
                V v_sk = v_lerp({(-V(0.85)), V(0.85), v_pe});
                V v_wv = ((v_u * V(0.46)) * (V(0.8) + (V(0.45) * V(std::sin(((V(3.141592653589793) * v_p)).number())))));
                V v_hv = (v_u * V(0.4));
                V v_gp = (v_u * V(0.014));
                (v_ctx.at(L"fillStyle"_k) = v_L);
                (v_ctx.at(L"globalAlpha"_k) = minimum({V(0.5), ((((V(std::pow((V(std::sin(((V(3.141592653589793) * v_p)).number()))).number(), (V(0.7)).number())) * ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_Pm[L"a"_k])) * (v_q ? V(0.45) : V(1))) * v_fi) * v_glowK({v_sc}))}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_c = V(0); V(v_c < v_cols); (v_c++)){
                    verifyBudget();
                    for(V v_r = V(0); V(v_r < V(2)); (v_r++)){
                        verifyBudget();
                        V v_lx0 = ((((-v_wv) / V(2)) + ((v_wv / v_cols) * v_c)) + (v_gp / V(2)));
                        V v_lx1 = ((((-v_wv) / V(2)) + ((v_wv / v_cols) * (v_c + V(1)))) - (v_gp / V(2)));
                        V v_ly0 = ((((-v_hv) / V(2)) + ((v_hv / V(2)) * v_r)) + (v_gp / V(2)));
                        V v_ly1 = ((((-v_hv) / V(2)) + ((v_hv / V(2)) * (v_r + V(1)))) - (v_gp / V(2)));
                        v_ctx.invoke(L"moveTo"_k, {((v_xc + v_lx0) + (v_sk * v_ly0)), (v_yc + v_ly0)});
                        v_ctx.invoke(L"lineTo"_k, {((v_xc + v_lx1) + (v_sk * v_ly0)), (v_yc + v_ly0)});
                        v_ctx.invoke(L"lineTo"_k, {((v_xc + v_lx1) + (v_sk * v_ly1)), (v_yc + v_ly1)});
                        v_ctx.invoke(L"lineTo"_k, {((v_xc + v_lx0) + (v_sk * v_ly1)), (v_yc + v_ly1)});
                        v_ctx.invoke(L"closePath"_k);
                    }
                }
                v_ctx.invoke(L"fill"_k);
            }
            v_vign({v_env, v_ctx, (V(0.42) * v_fi)});
            return {};
        })}
    })});
    v_regB({L"hzHallLights"_v, record({
        {L"name"_k, L"消えていく照明"_v},
        {L"en"_k, L"Lights Going Out"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v, L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args156) mutable -> V {
            V v_rng = args156[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"vx"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.58)})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(7), V(9)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(12), V(16)})}});
        })},
        {L"draw"_k, formula([=](Arguments args157) mutable -> V {
            V v_env = args157[0];
            V v_Pm = args157[1];
            V v_ctx = args157[2];
            V item158 = v_env;
            V v_W = item158[L"W"_k];
            V v_H = item158[L"H"_k];
            V v_sc = item158[L"sc"_k];
            V v_u = v_U({v_env});
            V v_s = (v_Pm[L"seed"_k] | V(0));
            V v_t = v_bgT({v_env});
            V v_fi = v_E[L"outCubic"_k]({v_clamp({(v_t / V(0.7))})});
            V v_per = ([&](V t)->V{return bool(t) ? t : V(14);})(v_Pm[L"per"_k]);
            V v_cyc = v_wrap({v_t, v_per});
            V v_st = V(std::floor(((v_env[L"t"_k] * V(24))).number()));
            V v_vx = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Pm[L"vx"_k]));
            V v_vy = (v_H * V(0.47));
            V v_n = ([&](V t)->V{return bool(t) ? t : V(8);})(v_Pm[L"n"_k]);
            V v_L = v_glowC({v_sc});
            V v_col = v_dimC({v_sc, V(0.2)});
            V v_sK = formula([=](Arguments args159) mutable -> V {
                V v_k = args159[0];
                return (V(1) / (V(1) + (v_k * V(0.62))));
            });
            V v_far = v_sK({v_n});
            if(V(!v_isDark({v_sc[L"bg"_k]}))){
                (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.5)}));
                (v_ctx.at(L"globalAlpha"_k) = (V(0.2) * v_fi));
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            }
            (v_ctx.at(L"strokeStyle"_k) = v_col);
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1.2), (v_u * V(0.0024))}));
            (v_ctx.at(L"globalAlpha"_k) = (V(0.8) * v_fi));
            v_ctx.invoke(L"beginPath"_k);
            V sourceentry160 = list({list({V(0), V(0)}), list({v_W, V(0)}), list({v_W, v_H}), list({V(0), v_H})});
            for(V entry160 : sourceentry160.each()){
                verifyBudget();
                V item161 = entry160;
                V v_cx = item161[0u];
                V v_cy = item161[1u];
                v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
                v_ctx.invoke(L"lineTo"_k, {(v_vx + ((v_cx - v_vx) * v_far)), (v_vy + ((v_cy - v_vy) * v_far))});
            }
            v_ctx.invoke(L"rect"_k, {(v_vx - (v_vx * v_far)), (v_vy - (v_vy * v_far)), (v_W * v_far), (v_H * v_far)});
            v_ctx.invoke(L"stroke"_k);
            V v_dtt = ((v_per * V(0.55)) / v_n);
            for(V v_k = (v_n - V(1)); V(v_k >= V(0)); (v_k--)){
                verifyBudget();
                V v_z = v_sK({v_k});
                V v_y = (v_vy - ((v_vy - (v_H * V(0.035))) * v_z));
                V v_fy = (v_vy + (((v_H * V(0.985)) - v_vy) * v_z));
                V v_hw = ((v_W * V(0.15)) * v_z);
                V v_hh = maximum({V(1.5), ((v_u * V(0.014)) * v_z)});
                V v_off = ((v_per * V(0.14)) + (((v_n - V(1)) - v_k) * v_dtt));
                V v_on = V(1);
                if(V(v_cyc > (v_per * V(0.9)))){
                    (v_on = (V(root[L"r"_k]({v_s, v_k, v_st, V(1)}) < (V(0.25) + ((V(0.75) * (v_cyc - (v_per * V(0.9)))) / (v_per * V(0.1))))) ? V(1) : V(0.1)));
                }else{
                    if(V(v_cyc > v_off)){
                        (v_on = V(0));
                    }else{
                        if(V(v_cyc > (v_off - V(0.45)))){
                            (v_on = (V(root[L"r"_k]({v_s, v_k, v_st, V(2)}) < V(0.5)) ? V(1) : V(0.15)));
                        }
                    }
                }
                (v_ctx.at(L"globalAlpha"_k) = v_fi);
                (v_ctx.at(L"strokeStyle"_k) = v_col);
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1), ((v_u * V(0.002)) * V(std::sqrt((v_z).number())))}));
                v_ctx.invoke(L"strokeRect"_k, {(v_vx - v_hw), (v_y - v_hh), (v_hw * V(2)), (v_hh * V(2))});
                if(V(v_on <= V(0.01))){
                    continue;
                }
                V v_za = (((V(std::pow((v_z).number(), (V(0.35)).number())) * v_on) * v_fi) * (v_isDark({v_sc[L"bg"_k]}) ? V(1) : V(1.7)));
                (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_za));
                (v_ctx.at(L"fillStyle"_k) = v_L);
                v_ctx.invoke(L"fillRect"_k, {(v_vx - v_hw), (v_y - v_hh), (v_hw * V(2)), (v_hh * V(2))});
                V sourceentry162 = list({list({(v_y + v_hh), V(0.16), V(0.5)}), list({v_fy, V(0.09), V(0.22)})});
                for(V entry162 : sourceentry162.each()){
                    verifyBudget();
                    V item163 = entry162;
                    V v_yy = item163[0u];
                    V v_a = item163[1u];
                    V v_ry = item163[2u];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_vx, v_yy});
                    v_ctx.invoke(L"scale"_k, {V(1), v_ry});
                    V v_g = v_ctx.invoke(L"createRadialGradient"_k, {V(0), V(0), V(0), V(0), V(0), (v_hw * V(1.9))});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_L, (v_a * v_za).invoke(L"toFixed"_k, {V(3)})})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_L, V(0)})});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"arc"_k, {V(0), V(0), (v_hw * V(1.9)), V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                    v_ctx.invoke(L"restore"_k);
                }
            }
            v_vign({v_env, v_ctx, (V(0.5) * v_fi), V(0.25)});
            return {};
        })}
    })});
    v_regB({L"hzWires"_v, record({
        {L"name"_k, L"たるんだ電線"_v},
        {L"en"_k, L"Sagging Wires"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args164) mutable -> V {
            V v_rng = args164[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"birds"_k, v_rng.invoke(L"int"_k, {V(5), V(8)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(20), V(28)})}, {L"x1"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.2)})}, {L"x2"_k, v_rng.invoke(L"range"_k, {V(0.74), V(0.86)})}, {L"y"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.26)})}});
        })},
        {L"draw"_k, formula([=](Arguments args165) mutable -> V {
            V v_env = args165[0];
            V v_Pm = args165[1];
            V v_ctx = args165[2];
            V item166 = v_env;
            V v_W = item166[L"W"_k];
            V v_H = item166[L"H"_k];
            V v_sc = item166[L"sc"_k];
            V v_u = v_U({v_env});
            V v_s = (v_Pm[L"seed"_k] | V(0));
            V v_tt = v_env[L"t"_k];
            V v_t = v_bgT({v_env});
            V v_fi = v_E[L"outCubic"_k]({v_clamp({(v_t / V(0.8))})});
            V v_per = ([&](V t)->V{return bool(t) ? t : V(24);})(v_Pm[L"per"_k]);
            V v_cyc = v_wrap({v_t, v_per});
            V v_col = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.2)}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.3)}));
            V v_lw = maximum({V(1.2), (v_u * V(0.0022))});
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_H * V(0.5)), V(0), v_H});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_sc[L"accent"_k], V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sc[L"accent"_k], (V(0.07) * v_fi).invoke(L"toFixed"_k, {V(3)})})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_H * V(0.5)), v_W, (v_H * V(0.5))});
            V v_xa = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.15);})(v_Pm[L"x1"_k]));
            V v_xb = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.8);})(v_Pm[L"x2"_k]));
            V v_ya = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.2);})(v_Pm[L"y"_k]));
            V v_yb = (v_ya + (v_H * V(0.05)));
            V v_n = ([&](V t)->V{return bool(t) ? t : V(3);})(v_Pm[L"n"_k]);
            V v_gapW = (v_u * V(0.034));
            (v_ctx.at(L"strokeStyle"_k) = v_col);
            (v_ctx.at(L"fillStyle"_k) = v_col);
            (v_ctx.at(L"globalAlpha"_k) = v_fi);
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            V sourceentry167 = list({list({v_xa, v_ya, V(1)}), list({v_xb, v_yb, V(0.82)})});
            for(V entry167 : sourceentry167.each()){
                verifyBudget();
                V item168 = entry167;
                V v_x = item168[0u];
                V v_y = item168[1u];
                V v_k = item168[2u];
                (v_ctx.at(L"lineWidth"_k) = ((v_u * V(0.009)) * v_k));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {v_x, (v_H + V(4))});
                v_ctx.invoke(L"lineTo"_k, {v_x, (v_y - ((v_u * V(0.04)) * v_k))});
                v_ctx.invoke(L"stroke"_k);
                (v_ctx.at(L"lineWidth"_k) = ((v_u * V(0.005)) * v_k));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(v_x - ((v_u * V(0.07)) * v_k)), v_y});
                v_ctx.invoke(L"lineTo"_k, {(v_x + ((v_u * V(0.07)) * v_k)), v_y});
                v_ctx.invoke(L"moveTo"_k, {(v_x - ((v_u * V(0.05)) * v_k)), (v_y + ((v_gapW * V(1.6)) * v_k))});
                v_ctx.invoke(L"lineTo"_k, {(v_x + ((v_u * V(0.05)) * v_k)), (v_y + ((v_gapW * V(1.6)) * v_k))});
                v_ctx.invoke(L"stroke"_k);
            }
            V v_wires = list({});
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_ox = (((v_k - ((v_n - V(1)) / V(2))) * v_gapW) * V(1.3));
                V v_oy = (((v_k % V(2)) * v_gapW) * V(1.6));
                V v_sag = ((v_u * (V(0.07) + (V(0.025) * v_k))) * (V(1) + (V(0.07) * V(std::sin((((v_tt * V(0.5)) + (v_k * V(1.7)))).number())))));
                V v_sw = ((V(std::sin((((v_tt * V(0.37)) + v_k)).number())) * v_u) * V(0.006));
                V v_p0 = list({(v_xa + v_ox), (v_ya + v_oy)});
                V v_p1 = list({(v_xb + (v_ox * V(0.82))), (v_yb + (v_oy * V(0.82)))});
                V v_c = list({(((v_p0[V(0)] + v_p1[V(0)]) / V(2)) + v_sw), (((v_p0[V(1)] + v_p1[V(1)]) / V(2)) + (v_sag * V(2)))});
                v_wires.invoke(L"push"_k, {list({v_p0, v_c, v_p1})});
                v_ctx.invoke(L"moveTo"_k, {((-v_W) * V(0.25)), (v_p0[V(1)] - (v_H * V(0.02)))});
                v_ctx.invoke(L"quadraticCurveTo"_k, {((v_p0[V(0)] - (v_W * V(0.25))) / V(2)), (v_p0[V(1)] + (v_sag * V(1.2))), v_p0[V(0)], v_p0[V(1)]});
                v_ctx.invoke(L"quadraticCurveTo"_k, {v_c[V(0)], v_c[V(1)], v_p1[V(0)], v_p1[V(1)]});
                v_ctx.invoke(L"quadraticCurveTo"_k, {((v_p1[V(0)] + (v_W * V(1.3))) / V(2)), (v_p1[V(1)] + (v_sag * V(1.4))), (v_W * V(1.3)), (v_p1[V(1)] + (v_H * V(0.03)))});
            }
            v_ctx.invoke(L"stroke"_k);
            V v_nb = ([&](V t)->V{return bool(t) ? t : V(6);})(v_Pm[L"birds"_k]);
            for(V v_b = V(0); V(v_b < v_nb); (v_b++)){
                verifyBudget();
                V v_last = V(v_b == V(0));
                V v_off = (v_last ? (v_per * V(0.92)) : (v_per * (V(0.12) + (V(0.66) * root[L"r"_k]({v_s, v_b, V(1)})))));
                V v_a = (v_clamp({((v_cyc - (root[L"r"_k]({v_s, v_b, V(2)}) * V(0.6))) / V(0.3))}) * (V(v_cyc > v_off) ? V(0) : V(1)));
                if(V(v_a <= V(0))){
                    continue;
                }
                V v_w = v_wires[(root[L"h"_k]({v_s, v_b, V(3)}) % minimum({V(2), v_wires[L"length"_k]}))];
                V v_f = (v_last ? (V(0.5) + (root[L"rs"_k]({v_s, V(9)}) * V(0.1))) : (V(0.12) + (V(0.76) * root[L"r"_k]({v_s, v_b, V(4)}))));
                V v_q = (V(1) - v_f);
                V v_x = ((((v_q * v_q) * v_w[V(0)][V(0)]) + (((V(2) * v_q) * v_f) * v_w[V(1)][V(0)])) + ((v_f * v_f) * v_w[V(2)][V(0)]));
                V v_y = ((((v_q * v_q) * v_w[V(0)][V(1)]) + (((V(2) * v_q) * v_f) * v_w[V(1)][V(1)])) + ((v_f * v_f) * v_w[V(2)][V(1)]));
                V v_r = (v_u * V(0.009));
                (v_ctx.at(L"globalAlpha"_k) = (v_a * v_fi));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {v_x, (v_y - (v_r * V(1.05))), (v_r * V(0.75)), (v_r * V(1.15)), V(0), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {(v_x + ((((v_b % V(2)) ? V(1) : (-V(1))) * v_r) * V(0.3))), (v_y - (v_r * V(2.3))), (v_r * V(0.5)), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
            }
            v_vign({v_env, v_ctx, (V(0.3) * v_fi), V(0.38)});
            return {};
        })}
    })});
}
}
