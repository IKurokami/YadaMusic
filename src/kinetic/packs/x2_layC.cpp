// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_layC
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_layC(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2layC"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, v_def, v_P});
    });
    V v_isSp = formula([=](Arguments args2) mutable -> V {
        V v_c = args2[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
    });
    V v_fontsOf = formula([=](Arguments args3) mutable -> V {
        V v_st = args3[0];
        V v_roles = args3[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_monoF = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_bodyF = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_inE = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        V v_d = fallback(args6[1], V(0.35));
        V v_delay = fallback(args6[2], V(0));
        return v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_inC = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        V v_d = fallback(args7[1], V(0.35));
        V v_delay = fallback(args7[2], V(0));
        return v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_inB = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        V v_d = fallback(args8[1], V(0.4));
        V v_delay = fallback(args8[2], V(0));
        V v_s = fallback(args8[3], V(1.4));
        V v_k = root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)});
        return (V(v_k <= V(0)) ? V(0) : (V(v_k >= V(1)) ? V(1) : v_E[L"outBack"_k]({v_k, v_s})));
    });
    V v_outK = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_pad2 = formula([=](Arguments args10) mutable -> V {
        V v_n = args10[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_mmss = formula([=](Arguments args11) mutable -> V {
        V v_t = args11[0];
        return (L""_v + string(V(std::floor(((maximum({V(0), v_t}) / V(60))).number()))) + L":"_v + string(v_pad2({V(std::floor(((maximum({V(0), v_t}) % V(60))).number()))})));
    });
    V v_hair = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        return maximum({V(1), (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.0016))});
    });
    V v_isLatinT = formula([=](Arguments args13) mutable -> V {
        V v_t = args13[0];
        return root[L"isLatinText"_k]({v_t});
    });
    V v_short = formula([=](Arguments args14) mutable -> V {
        V v_t = args14[0];
        V v_k = args14[1];
        V v_a = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k)});
        return (V(v_a[L"length"_k] > v_k) ? (v_a.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v}) + L"…"_v) : v_a.invoke(L"join"_k, {L""_v}));
    });
    V v_splitL = formula([=](Arguments args15) mutable -> V {
        V v_t = args15[0];
        V v_per = args15[1];
        V v_ls = root[L"splitLines"_k]({string(v_t), maximum({V(1), v_per})}).invoke(L"split"_k, {L"\n"_v});
        V v_out = list({});
        V sourceentry16 = v_ls;
        for(V entry16 : sourceentry16.each()){
            verifyBudget();
            V v_l = entry16;
            if(([&](V t)->V{return bool(t) ? flatten({v_l}).invoke(L"every"_k, {formula([&](Arguments args17) mutable -> V {
                V v_c = args17[0];
                return ([&](V t)->V{return bool(t) ? t : V(v_c == L" "_v);})(root[L"isPunct"_k]({v_c}));
            })}) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_l);
            }else{
                v_out.invoke(L"push"_k, {v_l});
            }
        }
        return v_out.invoke(L"join"_k, {L"\n"_v});
    });
    V v_linesOf = formula([=](Arguments args18) mutable -> V {
        V v_t = args18[0];
        V v_L = args18[1];
        V v_s = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k);
        V v_n = flatten({v_s})[L"length"_k];
        return (V(v_L <= V(1)) ? v_s : v_splitL({v_s, V(std::ceil(((v_n / v_L)).number()))}));
    });
    V v_fitBox = formula([=](Arguments args19) mutable -> V {
        V v_text = args19[0];
        V v_font = args19[1];
        V v_bw = args19[2];
        V v_bh = args19[3];
        V v_o = fallback(args19[4], record());
        V v_maxL = fallback(args19[5], V(4));
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        V v_n = flatten({v_t})[L"length"_k];
        V v_best = V(nullptr);
        for(V v_L = V(1); V(v_L <= minimum({v_maxL, maximum({V(1), v_n})})); (v_L++)){
            verifyBudget();
            V v_tt = v_linesOf({v_t, v_L});
            if(([&](V t)->V{return bool(t) ? v_best : t;})(V(v_tt.invoke(L"split"_k, {L"\n"_v})[L"length"_k] < v_L))){
                continue;
            }
            V v_s = root[L"fitSize"_k]({v_tt, v_font, v_bw, v_bh, v_o});
            if(([&](V t)->V{return bool(t) ? t : V(v_s > (v_best[L"size"_k] * V(1.04)));})(V(!v_best))){
                (v_best = record({{L"text"_k, v_tt}, {L"size"_k, v_s}}));
            }
        }
        return ([&](V t)->V{return bool(t) ? t : record({{L"text"_k, v_t}, {L"size"_k, V(10)}});})(v_best);
    });
    V v_fitMain = formula([=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        V v_text = args20[1];
        V v_font = args20[2];
        V v_x = args20[3];
        V v_y = args20[4];
        V v_bw = args20[5];
        V v_bh = args20[6];
        V v_color = args20[7];
        V v_o = args20[8];
        V v_maxL = fallback(args20[9], V(3));
        V v_cap = fallback(args20[10], V(1000000000));
        V v_extra = args20[11];
        V v_oo = assign({record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_o)});
        V v_f = v_fitBox({v_text, v_font, v_bw, v_bh, v_oo, v_maxL});
        return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_font}, {L"size"_k, minimum({v_f[L"size"_k], v_cap})}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_color}}), v_oo, ([&](V t)->V{return bool(t) ? t : record();})(v_extra)})});
    });
    V v_toLines = formula([=](Arguments args21) mutable -> V {
        V v_t = args21[0];
        V v_L = args21[1];
        return v_linesOf({v_t, v_L}).invoke(L"split"_k, {L"\n"_v}).invoke(L"filter"_k, {formula([&](Arguments args22) mutable -> V {
            V v_s = args22[0];
            return v_s.invoke(L"trim"_k)[L"length"_k];
        })});
    });
    V v_onCol = formula([=](Arguments args23) mutable -> V {
        V v_sc = args23[0];
        V v_fill = args23[1];
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry24 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"sub"_k]});
        for(V entry24 : sourceentry24.each()){
            verifyBudget();
            V v_c = entry24;
            if(([&](V t)->V{return bool(t) ? t : V(v_c == v_fill);})(V(!v_c))){
                continue;
            }
            V v_k = root[L"contrast"_k]({v_c, v_fill});
            if(V(v_k > v_bv)){
                (v_bv = v_k);
                (v_best = v_c);
            }
        }
        return (V(v_bv >= V(3)) ? v_best : (V(root[L"lum"_k]({v_fill}) > V(0.45)) ? L"#000"_v : L"#fff"_v));
    });
    V v_plateCol = formula([=](Arguments args25) mutable -> V {
        V v_sc = args25[0];
        V v_pref = args25[1];
        V sourceentry26 = v_pref;
        for(V entry26 : sourceentry26.each()){
            verifyBudget();
            V v_c = entry26;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.7)) : t;})(v_c)){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_paperOf = formula([=](Arguments args27) mutable -> V {
        V v_sc = args27[0];
        return v_plateCol({v_sc, list({v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"accent"_k]})});
    });
    V v_accOn = formula([=](Arguments args28) mutable -> V {
        V v_sc = args28[0];
        V v_fill = args28[1];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_fill}) >= V(2)) ? v_sc[L"accent"_k] : (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_fill}) >= V(2)) : t;})(v_sc[L"accent2"_k]) ? v_sc[L"accent2"_k] : v_onCol({v_sc, v_fill})));
    });
    V v_acc2On = formula([=](Arguments args29) mutable -> V {
        V v_sc = args29[0];
        V v_fill = args29[1];
        return (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_fill}) >= V(2)) : t;})(v_sc[L"accent2"_k]) ? v_sc[L"accent2"_k] : v_accOn({v_sc, v_fill}));
    });
    V v_dimOf = formula([=](Arguments args30) mutable -> V {
        V v_sc = args30[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.17)});
    });
    V v_pickPlate = formula([=](Arguments args31) mutable -> V {
        V v_sc = args31[0];
        V v_k = args31[1];
        return v_plateCol({v_sc, (V(v_k == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}) : (V(v_k == L"ink"_v) ? list({v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}) : list({v_sc[L"fg"_k], v_sc[L"ink"_k]})))});
    });
    V v_lsz = formula([=](Arguments args32) mutable -> V {
        V v_env = args32[0];
        return root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.019)), V(11), V(24)});
    });
    V v_label = formula([=](Arguments args33) mutable -> V {
        V v_env = args33[0];
        V v_text = args33[1];
        V v_x = args33[2];
        V v_y = args33[3];
        V v_o = fallback(args33[4], record());
        if(V(([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k]) <= V(0.003))){
            return V{};
        }
        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_o[L"font"_k])}, {L"size"_k, ([&](V t)->V{return bool(t) ? t : v_lsz({v_env});})(v_o[L"size"_k])}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"left"_v;})(v_o[L"align"_k])}, {L"track"_k, ([&](V t)->V{return t.present() ? t : V(0.1);})(v_o[L"track"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"sub"_k];})(v_o[L"color"_k])}, {L"alpha"_k, ([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k])}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"rot"_k])}, {L"vertical"_k, V(!V(!v_o[L"vertical"_k]))}, {L"ghost"_k, V(false)}})});
        return {};
    });
    V v_R = formula([=](Arguments args34) mutable -> V {
        V v_env = args34[0];
        V v_x = args34[1];
        V v_y = args34[2];
        V v_w = args34[3];
        V v_h = args34[4];
        V v_c = args34[5];
        V v_a = fallback(args34[6], V(1));
        if(([&](V t)->V{return bool(t) ? V(v_h > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_w > V(0)) : t;})(V(v_a > V(0.003))))){
            v_env.invoke(L"rect"_k, {v_x, v_y, v_w, v_h, v_c, v_a, V(false)});
        }
        return {};
    });
    V v_Ln = formula([=](Arguments args35) mutable -> V {
        V v_env = args35[0];
        V v_x0 = args35[1];
        V v_y0 = args35[2];
        V v_x1 = args35[3];
        V v_y1 = args35[4];
        V v_c = args35[5];
        V v_lw = args35[6];
        V v_a = fallback(args35[7], V(1));
        if(V(v_a > V(0.003))){
            v_env.invoke(L"line"_k, {list({list({v_x0, v_y0}), list({v_x1, v_y1})}), v_c, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v_G = formula([=](Arguments args36) mutable -> V {
        V v_env = args36[0];
        V v_a = args36[1];
        return record({
            {L"a"_k, v_a},
            {L"r"_k, formula([=](Arguments args37) mutable -> V {
                V v_x = args37[0];
                V v_y = args37[1];
                V v_w = args37[2];
                V v_h = args37[3];
                V v_c = args37[4];
                V v_k = fallback(args37[5], V(1));
                return v_R({v_env, v_x, v_y, v_w, v_h, v_c, (v_a * v_k)});
            })},
            {L"rr"_k, formula([=](Arguments args38) mutable -> V {
                V v_x = args38[0];
                V v_y = args38[1];
                V v_w = args38[2];
                V v_h = args38[3];
                V v_rad = args38[4];
                V v_c = args38[5];
                V v_k = fallback(args38[6], V(1));
                return v_env.invoke(L"rrect"_k, {v_x, v_y, v_w, v_h, v_rad, v_c, (v_a * v_k), V(false)});
            })},
            {L"rs"_k, formula([=](Arguments args39) mutable -> V {
                V v_x = args39[0];
                V v_y = args39[1];
                V v_w = args39[2];
                V v_h = args39[3];
                V v_rad = args39[4];
                V v_c = args39[5];
                V v_lw = args39[6];
                V v_k = fallback(args39[7], V(1));
                return v_env.invoke(L"rrect"_k, {v_x, v_y, v_w, v_h, v_rad, V(nullptr), (v_a * v_k), V(false), v_c, v_lw});
            })},
            {L"c"_k, formula([=](Arguments args40) mutable -> V {
                V v_x = args40[0];
                V v_y = args40[1];
                V v_r = args40[2];
                V v_c = args40[3];
                V v_k = fallback(args40[4], V(1));
                return v_env.invoke(L"circle"_k, {v_x, v_y, v_r, v_c, V(nullptr), V(1), (v_a * v_k), V(false)});
            })},
            {L"cs"_k, formula([=](Arguments args41) mutable -> V {
                V v_x = args41[0];
                V v_y = args41[1];
                V v_r = args41[2];
                V v_c = args41[3];
                V v_lw = args41[4];
                V v_k = fallback(args41[5], V(1));
                return v_env.invoke(L"circle"_k, {v_x, v_y, v_r, V(nullptr), v_c, v_lw, (v_a * v_k), V(false)});
            })},
            {L"l"_k, formula([=](Arguments args42) mutable -> V {
                V v_x0 = args42[0];
                V v_y0 = args42[1];
                V v_x1 = args42[2];
                V v_y1 = args42[3];
                V v_c = args42[4];
                V v_lw = args42[5];
                V v_k = fallback(args42[6], V(1));
                return v_Ln({v_env, v_x0, v_y0, v_x1, v_y1, v_c, v_lw, (v_a * v_k)});
            })},
            {L"pl"_k, formula([=](Arguments args43) mutable -> V {
                V v_pts = args43[0];
                V v_c = args43[1];
                V v_lw = args43[2];
                V v_k = fallback(args43[3], V(1));
                if(V((v_a * v_k) > V(0.003))){
                    v_env.invoke(L"line"_k, {v_pts, v_c, v_lw, (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"p"_k, formula([=](Arguments args44) mutable -> V {
                V v_pts = args44[0];
                V v_c = args44[1];
                V v_k = fallback(args44[2], V(1));
                if(V((v_a * v_k) > V(0.003))){
                    v_env.invoke(L"poly"_k, {v_pts, v_c, (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"arc"_k, formula([=](Arguments args45) mutable -> V {
                V v_x = args45[0];
                V v_y = args45[1];
                V v_r = args45[2];
                V v_a0 = args45[3];
                V v_a1 = args45[4];
                V v_c = args45[5];
                V v_lw = args45[6];
                V v_k = fallback(args45[7], V(1));
                if(([&](V t)->V{return bool(t) ? V(v_a1 > v_a0) : t;})(V((v_a * v_k) > V(0.003)))){
                    v_env.invoke(L"arc"_k, {v_x, v_y, v_r, v_a0, v_a1, v_c, v_lw, (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"t"_k, formula([=](Arguments args46) mutable -> V {
                V v_text = args46[0];
                V v_x = args46[1];
                V v_y = args46[2];
                V v_o = fallback(args46[3], record());
                return v_label({v_env, v_text, v_x, v_y, assign({record(), v_o, record({{L"alpha"_k, (v_a * ([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k]))}})})});
            })}
        });
    });
    V v_greek = formula([=](Arguments args47) mutable -> V {
        V v_g = args47[0];
        V v_x = args47[1];
        V v_y = args47[2];
        V v_w = args47[3];
        V v_rows = args47[4];
        V v_pitch = args47[5];
        V v_c = args47[6];
        V v_seed = args47[7];
        V v_e = fallback(args47[8], V(1));
        V v_th = fallback(args47[9], V(0.36));
        V v_k0 = fallback(args47[10], V(1));
        for(V v_r = V(0); V(v_r < minimum({v_rows, V(40)})); (v_r++)){
            verifyBudget();
            V v_k = (([&](V t)->V{return bool(t) ? V(v_rows > V(1)) : t;})(V(v_r == (v_rows - V(1)))) ? (V(0.35) + (V(0.3) * root[L"r"_k]({v_seed, v_r, V(3)}))) : (V(0.8) + (V(0.2) * root[L"r"_k]({v_seed, v_r, V(5)}))));
            v_g.invoke(L"r"_k, {v_x, (v_y + (v_r * v_pitch)), ((v_w * v_k) * v_e), (v_pitch * v_th), v_c, v_k0});
        }
        return {};
    });
    V v_pose = formula([=](Arguments args48) mutable -> V {
        V v_env = args48[0];
        V v_cx = args48[1];
        V v_cy = args48[2];
        V v_t = args48[3];
        V v_fn = args48[4];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {(v_cx + ([&](V t)->V{return bool(t) ? t : V(0);})(v_t[L"dx"_k])), (v_cy + ([&](V t)->V{return bool(t) ? t : V(0);})(v_t[L"dy"_k]))});
        if(v_t[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_t[L"rot"_k] * root[L"DEG"_k])});
        }
        if(([&](V t)->V{return bool(t) ? t : V((v_t[L"sy"_k]).present());})(([&](V t)->V{return bool(t) ? t : V((v_t[L"sx"_k]).present());})(V((v_t[L"s"_k]).present())))){
            V v_kx = (([&](V t)->V{return t.present() ? t : V(1);})(v_t[L"s"_k]) * ([&](V t)->V{return t.present() ? t : V(1);})(v_t[L"sx"_k]));
            V v_ky = (([&](V t)->V{return t.present() ? t : V(1);})(v_t[L"s"_k]) * ([&](V t)->V{return t.present() ? t : V(1);})(v_t[L"sy"_k]));
            v_ctx.invoke(L"scale"_k, {(V(V(std::abs((v_kx).number())) < V(0.001)) ? V(0.001) : v_kx), (V(V(std::abs((v_ky).number())) < V(0.001)) ? V(0.001) : v_ky)});
        }
        v_ctx.invoke(L"translate"_k, {(-v_cx), (-v_cy)});
        V v_r;
        {OnExit cleanup49{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            (v_r = v_fn({}));
        }}
        return v_r;
    });
    V v_boxIn = formula([=](Arguments args50) mutable -> V {
        V v_W = args50[0];
        V v_H = args50[1];
        V v_ar = args50[2];
        V v_fw = args50[3];
        V v_fh = args50[4];
        V v_w = minimum({(v_W * v_fw), ((v_H * v_fh) * v_ar)});
        return list({v_w, (v_w / v_ar)});
    });
    V v_base = formula([=](Arguments args51) mutable -> V {
        V v_env = args51[0];
        V v_cut = v_env[L"cut"_k];
        return record({{L"W"_k, v_env[L"W"_k]}, {L"H"_k, v_env[L"H"_k]}, {L"sc"_k, v_env[L"sc"_k]}, {L"cut"_k, v_cut}, {L"Pm"_k, ([&](V t)->V{return bool(t) ? t : record();})(v_cut[L"params"_k])}, {L"lt"_k, v_env[L"lt"_k]}, {L"M"_k, minimum({v_env[L"W"_k], v_env[L"H"_k]})}, {L"port"_k, V(v_env[L"W"_k] < v_env[L"H"_k])}, {L"txt"_k, string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k])).invoke(L"trim"_k)}, {L"out"_k, v_outK({v_env})}, {L"lw"_k, v_hair({v_env})}, {L"ls"_k, v_lsz({v_env})}, {L"no"_k, ((v_cut[L"line"_k] | V(0)) + V(1))}});
    });
    V v_FIT = formula([=](Arguments args52) mutable -> V {
        V v_n = args52[0];
        return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
    });
    V v_chunkRows = formula([=](Arguments args53) mutable -> V {
        V v_t = args53[0];
        V v_maxPer = args53[1];
        V v_s = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s　]+", L"g"), L" "_v});
        if(([&](V t)->V{return bool(t) ? v_s.invoke(L"includes"_k, {L" "_v}) : t;})(v_isLatinT({v_s}))){
            V v_out = list({});
            V v_cur = list({});
            V sourceentry54 = v_s.invoke(L"split"_k, {L" "_v});
            for(V entry54 : sourceentry54.each()){
                verifyBudget();
                V v_w = entry54;
                V v_a = flatten({v_w});
                while(V(v_a[L"length"_k] > v_maxPer)){
                    verifyBudget();
                    if(v_cur[L"length"_k]){
                        v_out.invoke(L"push"_k, {v_cur});
                        (v_cur = list({}));
                    }
                    v_out.invoke(L"push"_k, {v_a.invoke(L"slice"_k, {V(0), v_maxPer})});
                    (v_a = v_a.invoke(L"slice"_k, {v_maxPer}));
                }
                if(([&](V t)->V{return bool(t) ? V(((v_cur[L"length"_k] + V(1)) + v_a[L"length"_k]) > v_maxPer) : t;})(v_cur[L"length"_k])){
                    v_out.invoke(L"push"_k, {v_cur});
                    (v_cur = list({}));
                }
                (v_cur = (v_cur[L"length"_k] ? v_cur.invoke(L"concat"_k, {list({L" "_v}), v_a}) : v_a));
            }
            if(v_cur[L"length"_k]){
                v_out.invoke(L"push"_k, {v_cur});
            }
            return v_out;
        }
        V v_a = flatten({v_s.invoke(L"replace"_k, {regex(L" ", L"g"), L""_v})});
        V v_n = v_a[L"length"_k];
        V v_rows = maximum({V(1), V(std::ceil(((v_n / v_maxPer)).number()))});
        V v_out = list({});
        V v_st = V(0);
        for(V v_i = V(1); V(v_i <= v_rows); (v_i++)){
            verifyBudget();
            V v_c = (V(v_i == v_rows) ? v_n : round(((v_i * v_n) / v_rows)));
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_a[v_c] == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isSmallKana"_k]({v_a[v_c]});})(root[L"isPunct"_k]({v_a[v_c]}))) : t;})(([&](V t)->V{return bool(t) ? V(v_c > v_st) : t;})(V(v_c < v_n)))){
                (v_c++);
            }
            if(V(v_c > v_st)){
                v_out.invoke(L"push"_k, {v_a.invoke(L"slice"_k, {v_st, v_c})});
            }
            (v_st = v_c);
        }
        return v_out;
    });
    v_reg({L"xcBrowser"_v, record({
        {L"name"_k, L"ブラウザ窓"_v},
        {L"en"_k, L"Browser Window"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1.1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args55) mutable -> V {
            V v_rng = args55[0];
            V v_cut = args55[1];
            V v_st = args55[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"tabs"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"page"_k, v_rng.invoke(L"pick"_k, {list({L"hero"_v, L"article"_v, L"hero"_v})})}, {L"ctl"_k, v_rng.invoke(L"pick"_k, {list({L"mac"_v, L"win"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args56) mutable -> V {
            V v_env = args56[0];
            V item57 = v_base({v_env});
            V v_W = item57[L"W"_k];
            V v_H = item57[L"H"_k];
            V v_sc = item57[L"sc"_k];
            V v_cut = item57[L"cut"_k];
            V v_Pm = item57[L"Pm"_k];
            V v_lt = item57[L"lt"_k];
            V v_M = item57[L"M"_k];
            V v_port = item57[L"port"_k];
            V v_txt = item57[L"txt"_k];
            V v_out = item57[L"out"_k];
            V v_lw = item57[L"lw"_k];
            V v_ls = item57[L"ls"_k];
            V v_no = item57[L"no"_k];
            V v_ww = (v_W * (v_port ? V(0.9) : V(0.84)));
            V v_wh = (v_H * (v_port ? V(0.62) : V(0.8)));
            V v_x0 = ((v_W - v_ww) / V(2));
            V v_y0 = ((v_H - v_wh) / V(2));
            V v_win = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_win});
            V v_chrome = root[L"mix"_k]({v_win, v_ink, V(0.16)});
            V v_faint = root[L"mix"_k]({v_win, v_ink, V(0.2)});
            V v_ac = v_accOn({v_sc, v_win});
            V v_e = v_inE({v_env, V(0.45)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_r = (v_M * V(0.018));
            V v_th = (v_M * V(0.058));
            V v_uh = (v_M * V(0.064));
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"s"_k, (V(0.94) + (V(0.06) * v_e))}, {L"dy"_k, (((V(1) - v_e) * v_M) * V(0.03))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"rr"_k, {(v_x0 + (v_M * V(0.014))), (v_y0 + (v_M * V(0.018))), v_ww, v_wh, v_r, v_sc[L"dim"_k], V(0.6)});
                v_g.invoke(L"rr"_k, {v_x0, v_y0, v_ww, v_wh, v_r, v_chrome});
                v_g.invoke(L"rr"_k, {v_x0, (v_y0 + v_th), v_ww, (v_wh - v_th), v_r, v_win});
                v_g.invoke(L"r"_k, {v_x0, (v_y0 + v_th), v_ww, v_r, v_win});
                V v_mac = V(v_Pm[L"ctl"_k] == L"mac"_v);
                V v_tw = minimum({(v_ww * V(0.26)), (v_M * V(0.3))});
                V v_tx0 = (v_x0 + (v_mac ? (v_M * V(0.15)) : (v_M * V(0.02))));
                for(V v_i = V(0); V(v_i < v_Pm[L"tabs"_k]); (v_i++)){
                    verifyBudget();
                    V v_tx = (v_tx0 + (v_i * (v_tw + (v_M * V(0.008)))));
                    V v_te = v_inE({v_env, V(0.35), (V(0.08) + (v_i * V(0.07)))});
                    if(V((v_tx + v_tw) > ((v_x0 + v_ww) - (v_mac ? V(0) : (v_M * V(0.16)))))){
                        break;
                    }
                    if(V(v_i == V(0))){
                        v_g.invoke(L"rr"_k, {v_tx, (v_y0 + (v_th * V(0.2))), (v_tw * v_te), v_th, (v_r * V(0.7)), v_win});
                        v_g.invoke(L"t"_k, {v_short({([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k]), V(7)}), (v_tx + (v_tw * V(0.1))), (v_y0 + (v_th * V(0.62))), record({{L"font"_k, v_bodyF({v_env})}, {L"color"_k, v_ink}, {L"size"_k, (v_ls * V(0.95))}, {L"track"_k, V(0.02)}, {L"alpha"_k, v_inC({v_env, V(0.3), V(0.25)})}})});
                    }else{
                        v_g.invoke(L"r"_k, {(v_tx + (v_tw * V(0.1))), (v_y0 + (v_th * V(0.52))), ((v_tw * V(0.5)) * v_te), (v_th * V(0.14)), v_faint, V(1.6)});
                    }
                }
                if(v_mac){
                    list({v_ac, v_acc2On({v_sc, v_chrome}), root[L"mix"_k]({v_chrome, v_ink, V(0.4)})}).invoke(L"forEach"_k, {formula([&](Arguments args59) mutable -> V {
                        V v_c = args59[0];
                        V v_i = args59[1];
                        return v_g.invoke(L"c"_k, {((v_x0 + (v_M * V(0.035))) + ((v_i * v_M) * V(0.032))), (v_y0 + (v_th * V(0.52))), (v_M * V(0.01)), v_c});
                    })});
                }else{
                    V v_cx = ((v_x0 + v_ww) - (v_M * V(0.03)));
                    V v_cy = (v_y0 + (v_th * V(0.5)));
                    V v_u = (v_M * V(0.008));
                    v_g.invoke(L"l"_k, {(v_cx - v_u), (v_cy - v_u), (v_cx + v_u), (v_cy + v_u), v_ink, (v_lw * V(1.6))});
                    v_g.invoke(L"l"_k, {(v_cx - v_u), (v_cy + v_u), (v_cx + v_u), (v_cy - v_u), v_ink, (v_lw * V(1.6))});
                    v_g.invoke(L"rs"_k, {((v_cx - (v_M * V(0.045))) - v_u), (v_cy - v_u), (v_u * V(2)), (v_u * V(2)), V(0), v_ink, (v_lw * V(1.4))});
                    v_g.invoke(L"l"_k, {((v_cx - (v_M * V(0.09))) - v_u), (v_cy + v_u), ((v_cx - (v_M * V(0.09))) + v_u), (v_cy + v_u), v_ink, (v_lw * V(1.6))});
                }
                V v_uy = ((v_y0 + v_th) + (v_uh / V(2)));
                V v_ux = (v_x0 + (v_ww * V(0.13)));
                V v_uw = (v_ww * V(0.74));
                v_g.invoke(L"rr"_k, {v_ux, (v_uy - (v_uh * V(0.3))), v_uw, (v_uh * V(0.6)), (v_uh * V(0.3)), v_chrome});
                V sourceentry60 = list({V(0), V(1)});
                for(V entry60 : sourceentry60.each()){
                    verifyBudget();
                    V v_s = entry60;
                    V v_ax = (v_x0 + (v_ww * (V(0.035) + (v_s * V(0.045)))));
                    V v_d = (((v_s ? V(1) : (-V(1))) * v_M) * V(0.007));
                    v_g.invoke(L"pl"_k, {list({list({(v_ax - v_d), (v_uy - (v_M * V(0.009)))}), list({(v_ax + v_d), v_uy}), list({(v_ax - v_d), (v_uy + (v_M * V(0.009)))})}), v_ink, (v_lw * V(1.6)), (v_s ? V(0.4) : V(1))});
                }
                V v_url = (L"https://lyrics/line-"_v + string(v_pad2({v_no})));
                V v_nu = V(std::floor(((root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.5))}) * v_url[L"length"_k])).number()));
                v_g.invoke(L"t"_k, {(v_url.invoke(L"slice"_k, {V(0), v_nu}) + (V(v_nu < v_url[L"length"_k]) ? L"|"_v : L""_v)), (v_ux + (v_uh * V(0.35))), v_uy, record({{L"color"_k, v_ink}, {L"size"_k, (v_ls * V(0.95))}, {L"track"_k, V(0.04)}})});
                v_g.invoke(L"c"_k, {((v_x0 + v_ww) - (v_ww * V(0.06))), v_uy, (v_M * V(0.012)), v_faint, V(1.6)});
                V v_pl = root[L"clamp"_k]({(v_lt / V(0.9))});
                v_g.invoke(L"r"_k, {v_x0, (((v_y0 + v_th) + v_uh) - (v_lw * V(1.5))), (v_ww * v_E[L"outCubic"_k]({v_pl})), (v_lw * V(3)), v_ac, (V(1) - root[L"smooth"_k]({V(1), V(1.3), v_lt}))});
                v_g.invoke(L"l"_k, {v_x0, ((v_y0 + v_th) + v_uh), (v_x0 + v_ww), ((v_y0 + v_th) + v_uh), v_faint, v_lw});
                V v_py = ((v_y0 + v_th) + v_uh);
                V v_ph = ((v_wh - v_th) - v_uh);
                V v_article = ([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_Pm[L"page"_k] == L"article"_v));
                V v_ge = v_inE({v_env, V(0.5), V(0.2)});
                if(v_article){
                    V v_ix = (v_x0 + (v_ww * V(0.68)));
                    V v_iy = (v_py + (v_ph * V(0.1)));
                    V v_iw = (v_ww * V(0.27));
                    V v_ih = (v_ph * V(0.8));
                    v_g.invoke(L"rr"_k, {v_ix, v_iy, v_iw, (v_ih * v_ge), (v_r * V(0.6)), v_faint});
                    v_g.invoke(L"c"_k, {(v_ix + (v_iw * V(0.7))), (v_iy + ((v_ih * V(0.22)) * v_ge)), (v_iw * V(0.09)), v_win, V(0.8)});
                    v_g.invoke(L"p"_k, {list({list({v_ix, (v_iy + (v_ih * v_ge))}), list({(v_ix + (v_iw * V(0.4))), (v_iy + ((v_ih * V(0.5)) * v_ge))}), list({(v_ix + (v_iw * V(0.62))), (v_iy + ((v_ih * V(0.74)) * v_ge))}), list({(v_ix + (v_iw * V(0.8))), (v_iy + ((v_ih * V(0.6)) * v_ge))}), list({(v_ix + v_iw), (v_iy + ((v_ih * V(0.8)) * v_ge))}), list({(v_ix + v_iw), (v_iy + (v_ih * v_ge))})}), root[L"mix"_k]({v_win, v_ink, V(0.34)})});
                    v_g.invoke(L"r"_k, {(v_x0 + (v_ww * V(0.05))), (v_py + (v_ph * V(0.1))), ((v_ww * V(0.1)) * v_ge), (v_ph * V(0.035)), v_ac});
                    v_greek({v_g, (v_x0 + (v_ww * V(0.05))), (v_py + (v_ph * V(0.76))), (v_ww * V(0.56)), V(3), (v_ph * V(0.055)), v_faint, v_cut[L"seed"_k], v_ge});
                    return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_x0 + (v_ww * V(0.05))), (v_py + (v_ph * V(0.44))), (v_ww * V(0.58)), (v_ph * V(0.5)), v_ink, V(nullptr), V(3), (v_ph * V(0.3)), record({{L"align"_k, L"left"_v}})});
                }
                v_g.invoke(L"r"_k, {(v_x0 + (v_ww * V(0.05))), (v_py + (v_ph * V(0.07))), (v_M * V(0.03)), (v_M * V(0.03)), v_ac});
                for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                    verifyBudget();
                    v_g.invoke(L"r"_k, {((v_x0 + (v_ww * V(0.95))) - (((v_i + V(1)) * v_ww) * V(0.09))), ((v_py + (v_ph * V(0.07))) + (v_M * V(0.01))), ((v_ww * V(0.06)) * v_ge), (v_M * V(0.01)), v_faint, V(1.5)});
                }
                for(V v_i = V(0); V(v_i < V(2)); (v_i++)){
                    verifyBudget();
                    V v_bw = ((v_ww * (v_i ? V(0.3) : V(0.44))) * v_ge);
                    v_g.invoke(L"r"_k, {((v_W / V(2)) - (v_bw / V(2))), (v_py + (v_ph * (V(0.75) + (v_i * V(0.045))))), v_bw, (v_ph * V(0.016)), v_faint, V(1.5)});
                }
                v_g.invoke(L"rr"_k, {((v_W / V(2)) - ((v_ww * V(0.09)) * v_ge)), (v_py + (v_ph * V(0.86))), ((v_ww * V(0.18)) * v_ge), (v_ph * V(0.075)), (v_ph * V(0.04)), v_ac});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_py + (v_ph * V(0.44))), (v_ww * V(0.86)), (v_ph * V(0.5)), v_ink, V(nullptr), (v_port ? V(4) : V(2)), (v_ph * V(0.34))});
            })});
        })}
    })});
    v_reg({L"xcPlayer"_v, record({
        {L"name"_k, L"再生画面"_v},
        {L"en"_k, L"Music Player"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1.2)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args61) mutable -> V {
            V v_rng = args61[0];
            V v_cut = args61[1];
            V v_st = args61[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v, L"serif"_v})})})}, {L"art"_k, v_rng.invoke(L"pick"_k, {list({L"disc"_v, L"sun"_v, L"bars"_v})})}, {L"card"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.15), V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V item63 = v_base({v_env});
            V v_W = item63[L"W"_k];
            V v_H = item63[L"H"_k];
            V v_sc = item63[L"sc"_k];
            V v_cut = item63[L"cut"_k];
            V v_Pm = item63[L"Pm"_k];
            V v_lt = item63[L"lt"_k];
            V v_M = item63[L"M"_k];
            V v_txt = item63[L"txt"_k];
            V v_out = item63[L"out"_k];
            V v_lw = item63[L"lw"_k];
            V v_ls = item63[L"ls"_k];
            V v_port = V(v_W < (v_H * V(1.2)));
            V v_cw = (v_W * V(0.86));
            V v_ch = (v_H * (V(v_W < v_H) ? V(0.76) : (v_port ? V(0.8) : V(0.62))));
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_win = (v_Pm[L"card"_k] ? v_paperOf({v_sc}) : v_sc[L"bg"_k]);
            V v_ink = (v_Pm[L"card"_k] ? v_onCol({v_sc, v_win}) : v_sc[L"fg"_k]);
            V v_faint = root[L"mix"_k]({v_win, v_ink, V(0.22)});
            V v_ac = v_accOn({v_sc, v_win});
            V v_e = v_inE({v_env, V(0.45)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_pd = (v_M * V(0.045));
            if(v_Pm[L"card"_k]){
                v_g.invoke(L"rr"_k, {v_x0, (v_y0 + (((V(1) - v_e) * v_M) * V(0.04))), v_cw, v_ch, (v_M * V(0.03)), v_win});
            }
            V v_as = (v_port ? minimum({(v_cw * V(0.66)), (v_ch * V(0.4))}) : minimum({(v_ch - (v_pd * V(2))), (v_cw * V(0.36))}));
            V v_ax = (v_port ? ((v_W / V(2)) - (v_as / V(2))) : (v_Pm[L"flip"_k] ? (((v_x0 + v_cw) - v_pd) - v_as) : (v_x0 + v_pd)));
            V v_ay = (v_port ? (v_y0 + v_pd) : (v_y0 + ((v_ch - v_as) / V(2))));
            V v_rx0 = (v_port ? (v_x0 + v_pd) : (v_Pm[L"flip"_k] ? (v_x0 + v_pd) : ((v_ax + v_as) + v_pd)));
            V v_rx1 = (v_port ? ((v_x0 + v_cw) - v_pd) : (v_Pm[L"flip"_k] ? (v_ax - v_pd) : ((v_x0 + v_cw) - v_pd)));
            V v_rw = (v_rx1 - v_rx0);
            V v_ae = v_inB({v_env, V(0.5), V(0.05), V(1.2)});
            V v_acx = (v_ax + (v_as / V(2)));
            V v_acy = (v_ay + (v_as / V(2)));
            V v_hs = ((v_as * v_ae) / V(2));
            V v_dk = root[L"mix"_k]({v_ac, v_onCol({v_sc, v_ac}), V(0.75)});
            if(V(v_ae > V(0))){
                v_g.invoke(L"rr"_k, {(v_acx - v_hs), (v_acy - v_hs), (v_hs * V(2)), (v_hs * V(2)), (v_as * V(0.05)), v_ac});
                if(V(v_Pm[L"art"_k] == L"disc"_v)){
                    for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                        verifyBudget();
                        v_g.invoke(L"cs"_k, {v_acx, v_acy, (v_hs * (V(0.82) - (v_i * V(0.16)))), v_dk, (v_lw * V(1.5)), V(0.8)});
                    }
                    v_g.invoke(L"c"_k, {v_acx, v_acy, (v_hs * V(0.2)), v_dk});
                    v_g.invoke(L"c"_k, {v_acx, v_acy, (v_hs * V(0.05)), v_ac});
                    V v_ra = (v_env[L"ltb"_k] * V(1.6));
                    v_g.invoke(L"l"_k, {(v_acx + ((V(std::cos((v_ra).number())) * v_hs) * V(0.26))), (v_acy + ((V(std::sin((v_ra).number())) * v_hs) * V(0.26))), (v_acx + ((V(std::cos((v_ra).number())) * v_hs) * V(0.8))), (v_acy + ((V(std::sin((v_ra).number())) * v_hs) * V(0.8))), v_dk, (v_lw * V(2)), V(0.7)});
                }else{
                    if(V(v_Pm[L"art"_k] == L"sun"_v)){
                        v_g.invoke(L"c"_k, {v_acx, (v_acy - (v_hs * V(0.08))), (v_hs * V(0.5)), v_dk});
                        for(V v_i = V(0); V(v_i < V(5)); (v_i++)){
                            verifyBudget();
                            v_g.invoke(L"r"_k, {(v_acx - (v_hs * V(0.6))), (v_acy + (v_hs * (V(0.02) + (v_i * V(0.105))))), (v_hs * V(1.2)), (v_hs * (V(0.028) + (v_i * V(0.012)))), v_ac});
                        }
                        v_g.invoke(L"r"_k, {(v_acx - (v_hs * V(0.8))), (v_acy + (v_hs * V(0.62))), (v_hs * V(1.6)), (v_hs * V(0.03)), v_dk});
                    }else{
                        for(V v_i = V(0); V(v_i < V(9)); (v_i++)){
                            verifyBudget();
                            V v_bh = (v_hs * (V(0.3) + (V(1.1) * root[L"noise1"_k]({((v_env[L"ltb"_k] * V(2.2)) + (v_i * V(3.1))), (v_cut[L"seed"_k] + v_i)}))));
                            v_g.invoke(L"r"_k, {((v_acx - (v_hs * V(0.72))) + ((v_i * v_hs) * V(0.165))), ((v_acy + (v_hs * V(0.7))) - v_bh), (v_hs * V(0.1)), v_bh, v_dk});
                        }
                    }
                }
            }
            V v_py = (v_port ? (v_y0 + (v_ch * V(0.76))) : (v_y0 + (v_ch * V(0.66))));
            V v_total = maximum({(v_cut[L"dur"_k] / maximum({V(0.2), (V(1) - v_Pm[L"at"_k])})), (v_cut[L"dur"_k] + V(1))});
            V v_t0 = ((v_total * v_Pm[L"at"_k]) * V(0.6));
            V v_p = root[L"clamp"_k]({((v_t0 + v_lt) / v_total)});
            V v_pe = v_inE({v_env, V(0.5), V(0.15)});
            v_g.invoke(L"rr"_k, {v_rx0, (v_py - (v_lw * V(2))), (v_rw * v_pe), (v_lw * V(4)), (v_lw * V(2)), v_faint, V(1.6)});
            v_g.invoke(L"rr"_k, {v_rx0, (v_py - (v_lw * V(2))), ((v_rw * v_p) * v_pe), (v_lw * V(4)), (v_lw * V(2)), v_ac});
            v_g.invoke(L"c"_k, {(v_rx0 + ((v_rw * v_p) * v_pe)), v_py, (v_M * V(0.011)), v_ink});
            V v_la = v_inC({v_env, V(0.3), V(0.3)});
            v_g.invoke(L"t"_k, {v_mmss({(v_t0 + v_lt)}), v_rx0, (v_py + (v_ls * V(1.5))), record({{L"color"_k, v_ink}, {L"alpha"_k, (v_la * V(0.8))}, {L"size"_k, (v_ls * V(0.9))}})});
            v_g.invoke(L"t"_k, {v_mmss({v_total}), v_rx1, (v_py + (v_ls * V(1.5))), record({{L"color"_k, v_ink}, {L"alpha"_k, (v_la * V(0.8))}, {L"align"_k, L"right"_v}, {L"size"_k, (v_ls * V(0.9))}})});
            V v_cy = (v_port ? (v_y0 + (v_ch * V(0.89))) : (v_y0 + (v_ch * V(0.85))));
            V v_cx = ((v_rx0 + v_rx1) / V(2));
            V v_u = (v_M * V(0.022));
            V v_be = v_inB({v_env, V(0.4), V(0.25)});
            v_g.invoke(L"c"_k, {v_cx, v_cy, ((v_u * V(2)) * v_be), v_ink});
            V v_pc = v_onCol({v_sc, v_ink});
            if(V(v_env[L"pOut"_k] > V(0))){
                v_g.invoke(L"p"_k, {list({list({(v_cx - (v_u * V(0.5))), (v_cy - (v_u * V(0.8)))}), list({(v_cx + (v_u * V(0.9))), v_cy}), list({(v_cx - (v_u * V(0.5))), (v_cy + (v_u * V(0.8)))})}), v_pc, v_be});
            }else{
                v_g.invoke(L"r"_k, {(v_cx - (v_u * V(0.6))), (v_cy - (v_u * V(0.75))), (v_u * V(0.42)), (v_u * V(1.5)), v_pc, v_be});
                v_g.invoke(L"r"_k, {(v_cx + (v_u * V(0.18))), (v_cy - (v_u * V(0.75))), (v_u * V(0.42)), (v_u * V(1.5)), v_pc, v_be});
            }
            V sourceentry64 = list({(-V(1)), V(1)});
            for(V entry64 : sourceentry64.each()){
                verifyBudget();
                V v_s = entry64;
                V v_bx = (v_cx + (v_s * minimum({(v_rw * V(0.3)), (v_u * V(6))})));
                v_g.invoke(L"p"_k, {list({list({(v_bx - ((v_s * v_u) * V(0.9))), (v_cy - (v_u * V(0.7)))}), list({(v_bx + ((v_s * v_u) * V(0.2))), v_cy}), list({(v_bx - ((v_s * v_u) * V(0.9))), (v_cy + (v_u * V(0.7)))})}), v_ink, v_be});
                v_g.invoke(L"r"_k, {((v_bx + ((v_s * v_u) * V(0.35))) - (v_u * V(0.13))), (v_cy - (v_u * V(0.7))), (v_u * V(0.26)), (v_u * V(1.4)), v_ink, v_be});
            }
            v_g.invoke(L"t"_k, {L"♪"_v, v_rx0, (v_port ? ((v_ay + v_as) + (v_pd * V(0.75))) : ((v_y0 + v_pd) + (v_ls * V(0.4)))), record({{L"color"_k, v_ac}, {L"alpha"_k, v_la}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_ls * V(1.2))}})});
            v_g.invoke(L"r"_k, {(v_rx0 + (v_ls * V(1.6))), ((v_port ? ((v_ay + v_as) + (v_pd * V(0.75))) : ((v_y0 + v_pd) + (v_ls * V(0.4)))) - (v_ls * V(0.18))), (minimum({(v_rw * V(0.3)), (v_M * V(0.2))}) * v_pe), (v_ls * V(0.36)), v_faint, V(1.6)});
            if(v_port){
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (((((v_ay + v_as) + (v_pd * V(1.2))) + v_py) - (v_pd * V(0.5))) / V(2)), v_rw, ((v_py - (v_pd * V(0.5))) - ((v_ay + v_as) + (v_pd * V(1.2)))), v_ink, V(nullptr), V(3), (v_as * V(0.4))});
            }
            V v_ty0 = ((v_y0 + v_pd) + (v_ls * V(1.6)));
            V v_ty1 = (v_py - (v_pd * V(0.6)));
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_rx0, ((v_ty0 + v_ty1) / V(2)), v_rw, (v_ty1 - v_ty0), v_ink, V(nullptr), V(3), (v_ch * V(0.3)), record({{L"align"_k, L"left"_v}})});
        })}
    })});
    v_reg({L"xcLoading"_v, record({
        {L"name"_k, L"読み込み中"_v},
        {L"en"_k, L"Loading Dialog"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args65) mutable -> V {
            V v_rng = args65[0];
            V v_cut = args65[1];
            V v_st = args65[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"bar"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"blocks"_v, L"ring"_v})})}, {L"bw"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1)})})}, {L"end"_k, v_rng.invoke(L"pick"_k, {list({V(0.87), V(0.99), V(1), V(1)})})}});
        })},
        {L"render"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V item67 = v_base({v_env});
            V v_W = item67[L"W"_k];
            V v_H = item67[L"H"_k];
            V v_sc = item67[L"sc"_k];
            V v_cut = item67[L"cut"_k];
            V v_Pm = item67[L"Pm"_k];
            V v_lt = item67[L"lt"_k];
            V v_M = item67[L"M"_k];
            V v_port = item67[L"port"_k];
            V v_txt = item67[L"txt"_k];
            V v_out = item67[L"out"_k];
            V v_lw = item67[L"lw"_k];
            V v_ls = item67[L"ls"_k];
            V v_dw = (v_W * (v_port ? V(0.88) : V(0.62)));
            V v_dh = (v_port ? (v_H * V(0.44)) : (v_H * V(0.66)));
            V v_x0 = ((v_W - v_dw) / V(2));
            V v_y0 = ((v_H - v_dh) / V(2));
            V v_win = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_win});
            V v_tb = (v_Pm[L"bw"_k] ? v_ink : v_accOn({v_sc, v_win}));
            V v_ton = v_onCol({v_sc, v_tb});
            V v_faint = root[L"mix"_k]({v_win, v_ink, V(0.22)});
            V v_ac = v_accOn({v_sc, v_win});
            V v_e = v_inB({v_env, V(0.4), V(0), V(1.3)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.15)}) * v_out)});
            V v_th = (v_M * V(0.062));
            V v_sh = (v_M * V(0.016));
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"s"_k, (V(0.8) + (V(0.2) * v_e))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"r"_k, {(v_x0 + v_sh), (v_y0 + v_sh), v_dw, v_dh, v_sc[L"dim"_k], V(0.8)});
                v_g.invoke(L"r"_k, {v_x0, v_y0, v_dw, v_dh, v_win});
                v_g.invoke(L"rs"_k, {v_x0, v_y0, v_dw, v_dh, V(0), v_ink, (v_lw * V(2))});
                v_g.invoke(L"r"_k, {v_x0, v_y0, v_dw, v_th, v_tb});
                v_g.invoke(L"t"_k, {L"NOW LOADING"_v, (v_x0 + (v_th * V(0.4))), (v_y0 + (v_th / V(2))), record({{L"color"_k, v_ton}, {L"size"_k, v_ls}, {L"track"_k, V(0.25)}})});
                V v_bx = ((v_x0 + v_dw) - (v_th * V(0.5)));
                V v_by = (v_y0 + (v_th / V(2)));
                V v_u = (v_th * V(0.16));
                v_g.invoke(L"l"_k, {(v_bx - v_u), (v_by - v_u), (v_bx + v_u), (v_by + v_u), v_ton, (v_lw * V(2))});
                v_g.invoke(L"l"_k, {(v_bx - v_u), (v_by + v_u), (v_bx + v_u), (v_by - v_u), v_ton, (v_lw * V(2))});
                V v_bh = (v_dh - v_th);
                V v_p = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_lt / maximum({V(0.5), (v_cut[L"dur"_k] * V(0.8))}))})}) * v_Pm[L"end"_k]);
                V v_pct = (L""_v + string(round((v_p * V(100)))) + L"%"_v);
                V v_px = (v_x0 + (v_dw * V(0.08)));
                V v_pw = (v_dw * V(0.84));
                V v_py = ((v_y0 + v_th) + (v_bh * V(0.68)));
                V v_phh = (v_bh * V(0.1));
                if(V(v_Pm[L"bar"_k] == L"bar"_v)){
                    v_g.invoke(L"rs"_k, {v_px, v_py, v_pw, v_phh, V(0), v_ink, (v_lw * V(1.6))});
                    v_g.invoke(L"r"_k, {(v_px + (v_lw * V(3))), (v_py + (v_lw * V(3))), ((v_pw - (v_lw * V(6))) * v_p), (v_phh - (v_lw * V(6))), v_ac});
                }else{
                    if(V(v_Pm[L"bar"_k] == L"blocks"_v)){
                        V v_nb = (v_port ? V(12) : V(18));
                        V v_cw = (v_pw / v_nb);
                        v_g.invoke(L"rs"_k, {v_px, v_py, v_pw, v_phh, V(0), v_ink, (v_lw * V(1.6))});
                        for(V v_i = V(0); V(v_i < V(std::floor((((v_p * v_nb) + V(0.001))).number()))); (v_i++)){
                            verifyBudget();
                            v_g.invoke(L"r"_k, {((v_px + (v_i * v_cw)) + (v_lw * V(3))), (v_py + (v_lw * V(3))), (v_cw - (v_lw * V(4))), (v_phh - (v_lw * V(6))), v_ac});
                        }
                    }else{
                        V v_rr = (v_phh * V(0.62));
                        V v_cx = ((v_px + v_rr) + (v_lw * V(2)));
                        V v_cy = (v_py + (v_phh / V(2)));
                        v_g.invoke(L"cs"_k, {v_cx, v_cy, v_rr, v_faint, (v_lw * V(5))});
                        v_g.invoke(L"arc"_k, {v_cx, v_cy, v_rr, (-V(90)), ((-V(90)) + (V(360) * v_p)), v_ac, (v_lw * V(5))});
                        V v_sa = (v_env[L"ltb"_k] * V(300));
                        v_g.invoke(L"arc"_k, {v_cx, v_cy, (v_rr * V(0.5)), v_sa, (v_sa + V(100)), v_ink, (v_lw * V(2))});
                        v_greek({v_g, (v_cx + (v_rr * V(1.8))), (v_cy - (v_phh * V(0.24))), (v_pw * V(0.4)), V(2), (v_phh * V(0.44)), v_faint, v_cut[L"seed"_k], v_inE({v_env, V(0.4), V(0.2)}), V(0.36), V(1.5)});
                    }
                }
                v_g.invoke(L"t"_k, {v_pct, (v_px + v_pw), (v_py - (v_ls * V(0.9))), record({{L"color"_k, v_ink}, {L"align"_k, L"right"_v}, {L"size"_k, (v_ls * V(1.1))}})});
                v_g.invoke(L"t"_k, {(V(v_p >= V(1)) ? L"DONE"_v : (L"PLEASE WAIT"_v + L"."_v.invoke(L"repeat"_k, {(v_env[L"step"_k] % V(4))}))), v_px, (v_py - (v_ls * V(0.9))), record({{L"color"_k, v_ink}, {L"size"_k, (v_ls * V(0.9))}, {L"alpha"_k, V(0.75)}})});
                V v_bw2 = minimum({(v_dw * V(0.26)), (v_M * V(0.24))});
                V v_bh2 = (v_bh * V(0.11));
                v_g.invoke(L"rs"_k, {((v_x0 + (v_dw * V(0.92))) - v_bw2), (((v_y0 + v_dh) - v_bh2) - (v_bh * V(0.05))), v_bw2, v_bh2, (v_bh2 * V(0.15)), v_ink, (v_lw * V(1.6))});
                v_g.invoke(L"t"_k, {(V(v_p >= V(1)) ? L"OK"_v : L"CANCEL"_v), ((v_x0 + (v_dw * V(0.92))) - (v_bw2 / V(2))), (((v_y0 + v_dh) - (v_bh2 / V(2))) - (v_bh * V(0.05))), record({{L"color"_k, v_ink}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ls * V(0.95))}})});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), ((v_y0 + v_th) + (v_bh * V(0.3))), (v_dw * V(0.86)), (v_bh * V(0.44)), v_ink, V(nullptr), V(3), (v_bh * V(0.3))});
            })});
        })}
    })});
    v_reg({L"xcMapPin"_v, record({
        {L"name"_k, L"地図ピン"_v},
        {L"en"_k, L"Map Pin"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args69) mutable -> V {
            V v_rng = args69[0];
            V v_cut = args69[1];
            V v_st = args69[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"px"_k, v_rng.invoke(L"pick"_k, {list({V(0.26), V(0.5), V(0.74)})})}, {L"tone"_k, v_rng.invoke(L"pick"_k, {list({L"paper"_v, L"accent"_v, L"paper"_v})})}, {L"la"_k, v_rng.invoke(L"int"_k, {V(10), V(59)})}, {L"lo"_k, v_rng.invoke(L"int"_k, {V(100), V(159)})}});
        })},
        {L"render"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V item71 = v_base({v_env});
            V v_W = item71[L"W"_k];
            V v_H = item71[L"H"_k];
            V v_sc = item71[L"sc"_k];
            V v_cut = item71[L"cut"_k];
            V v_Pm = item71[L"Pm"_k];
            V v_lt = item71[L"lt"_k];
            V v_M = item71[L"M"_k];
            V v_port = item71[L"port"_k];
            V v_txt = item71[L"txt"_k];
            V v_out = item71[L"out"_k];
            V v_lw = item71[L"lw"_k];
            V v_ls = item71[L"ls"_k];
            V v_seed = v_cut[L"seed"_k];
            V v_road = v_dimOf({v_sc});
            V v_g0 = v_G({v_env, v_out});
            v_g0.invoke(L"rr"_k, {(v_W * (V(0.08) + (V(0.5) * root[L"r"_k]({v_seed, V(1)})))), (v_H * (V(0.1) + (V(0.3) * root[L"r"_k]({v_seed, V(2)})))), (v_W * V(0.26)), (v_H * V(0.24)), (v_M * V(0.03)), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], V(0.13)}), v_inC({v_env, V(0.5), V(0.1)})});
            for(V v_i = V(0); V(v_i < V(7)); (v_i++)){
                verifyBudget();
                V v_re = v_inE({v_env, V(0.7), (v_i * V(0.05))});
                V v_hz = V((v_i % V(2)) == V(0));
                V v_k = (((V(std::floor(((v_i / V(2))).number())) + V(0.2)) + (V(0.6) * root[L"r"_k]({v_seed, v_i, V(9)}))) / V(4));
                V v_rw = (v_M * (V(v_i < V(2)) ? V(0.03) : V(0.014)));
                V v_sl = (root[L"rs"_k]({v_seed, v_i, V(4)}) * V(0.08));
                if(v_hz){
                    v_g0.invoke(L"l"_k, {V(0), (v_H * (v_k + v_sl)), (v_W * v_re), (v_H * (v_k - v_sl)), v_road, v_rw});
                }else{
                    v_g0.invoke(L"l"_k, {(v_W * (v_k + v_sl)), v_H, (v_W * (v_k - v_sl)), (v_H * (V(1) - v_re)), v_road, v_rw});
                }
            }
            v_g0.invoke(L"l"_k, {V(0), (v_H * V(0.2)), (v_W * v_inE({v_env, V(0.9), V(0.1)})), (v_H * (V(0.9) - (V(0.4) * root[L"r"_k]({v_seed, V(7)})))), v_road, (v_M * V(0.02))});
            V v_pr = (v_M * V(0.042));
            V v_px = (v_W * (v_port ? (V(0.5) + ((v_Pm[L"px"_k] - V(0.5)) * V(0.7))) : v_Pm[L"px"_k]));
            V v_py = (v_H * (v_port ? V(0.8) : V(0.88)));
            V v_pe = root[L"clamp"_k]({((v_lt - V(0.05)) / V(0.4))});
            V v_drop = (V(v_pe >= V(1)) ? V(0) : (((V(1) - v_E[L"outBack"_k]({v_pe, V(1.6)})) * v_H) * V(0.5)));
            V v_pa = (root[L"clamp"_k]({(v_pe * V(4))}) * v_out);
            V v_gp = v_G({v_env, v_pa});
            V v_pc = v_accOn({v_sc, v_sc[L"bg"_k]});
            V v_hy = ((v_py - (v_pr * V(2.5))) - v_drop);
            for(V v_i = V(0); V(v_i < V(2)); (v_i++)){
                verifyBudget();
                V v_k = (((((v_env[L"ltb"_k] * V(0.6)) + (v_i * V(0.5))) % V(1)) + V(1)) % V(1));
                if(V(v_lt > V(0.4))){
                    v_g0.invoke(L"cs"_k, {v_px, v_py, (v_pr * (V(0.3) + (v_k * V(1.6)))), v_pc, (v_lw * V(2)), ((V(1) - v_k) * V(0.7))});
                }
            }
            v_gp.invoke(L"p"_k, {list({list({(v_px - (v_pr * V(0.82))), (v_hy + (v_pr * V(0.58)))}), list({(v_px + (v_pr * V(0.82))), (v_hy + (v_pr * V(0.58)))}), list({v_px, (v_py - v_drop)})}), v_pc});
            v_gp.invoke(L"c"_k, {v_px, v_hy, v_pr, v_pc});
            v_gp.invoke(L"c"_k, {v_px, v_hy, (v_pr * V(0.4)), v_sc[L"bg"_k]});
            V v_cw = (v_W * (v_port ? V(0.88) : V(0.7)));
            V v_chh = (v_H * (v_port ? V(0.36) : V(0.48)));
            V v_cx = ((v_W / V(2)) + ((v_px - (v_W / V(2))) * V(0.3)));
            V v_by = (v_py - (v_pr * V(4.6)));
            V v_cy0 = (v_by - v_chh);
            V v_win = (V(v_Pm[L"tone"_k] == L"accent"_v) ? v_pickPlate({v_sc, L"accent"_v}) : v_paperOf({v_sc}));
            V v_ink = v_onCol({v_sc, v_win});
            V v_faint = root[L"mix"_k]({v_win, v_ink, V(0.3)});
            V v_ce = v_inB({v_env, V(0.42), V(0.22), V(1.25)});
            V v_g = v_G({v_env, (root[L"clamp"_k]({((v_lt - V(0.22)) / V(0.12))}) * v_out)});
            return v_pose({v_env, v_px, (v_by + (v_pr * V(0.9))), record({{L"s"_k, maximum({V(0.01), v_ce})}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"rr"_k, {(v_cx - (v_cw / V(2))), v_cy0, v_cw, v_chh, (v_M * V(0.03)), v_win});
                v_g.invoke(L"p"_k, {list({list({(v_px - (v_pr * V(0.9))), (v_by - V(1))}), list({(v_px + (v_pr * V(0.9))), (v_by - V(1))}), list({v_px, (v_by + (v_pr * V(0.95)))})}), v_win});
                V v_fy = (v_cy0 + (v_chh * V(0.87)));
                v_g.invoke(L"l"_k, {(v_cx - (v_cw * V(0.44))), (v_cy0 + (v_chh * V(0.76))), (v_cx + (v_cw * V(0.44))), (v_cy0 + (v_chh * V(0.76))), v_faint, v_lw});
                v_g.invoke(L"t"_k, {(L"N 35."_v + string(v_Pm[L"la"_k]) + L"°  E 139."_v + string(v_Pm[L"lo"_k]) + L"°"_v), (v_cx - (v_cw * V(0.44))), v_fy, record({{L"color"_k, v_ink}, {L"size"_k, (v_ls * V(0.95))}, {L"alpha"_k, V(0.8)}})});
                v_g.invoke(L"t"_k, {(L""_v + string((V(1) + (root[L"r"_k]({v_seed, V(5)}) * V(8))).invoke(L"toFixed"_k, {V(1)})) + L" km"_v), (v_cx + (v_cw * V(0.44))), v_fy, record({{L"color"_k, v_ink}, {L"size"_k, (v_ls * V(0.95))}, {L"align"_k, L"right"_v}, {L"alpha"_k, V(0.8)}})});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, (v_cy0 + (v_chh * V(0.4))), (v_cw * V(0.86)), (v_chh * V(0.58)), v_ink, V(nullptr), V(3), (v_chh * V(0.4))});
            })});
        })}
    })});
    v_reg({L"xcSignpost"_v, record({
        {L"name"_k, L"道しるべ"_v},
        {L"en"_k, L"Signpost"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1.1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args73) mutable -> V {
            V v_rng = args73[0];
            V v_cut = args73[1];
            V v_st = args73[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"first"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}, {L"tilt"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args74) mutable -> V {
            V v_env = args74[0];
            V item75 = v_base({v_env});
            V v_W = item75[L"W"_k];
            V v_H = item75[L"H"_k];
            V v_sc = item75[L"sc"_k];
            V v_cut = item75[L"cut"_k];
            V v_Pm = item75[L"Pm"_k];
            V v_lt = item75[L"lt"_k];
            V v_M = item75[L"M"_k];
            V v_port = item75[L"port"_k];
            V v_txt = item75[L"txt"_k];
            V v_out = item75[L"out"_k];
            V v_lw = item75[L"lw"_k];
            V v_ls = item75[L"ls"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_L = (v_port ? (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(7)) ? V(2) : (V(v_n <= V(12)) ? V(3) : V(4)))) : (V(v_n <= V(5)) ? V(1) : (V(v_n <= V(10)) ? V(2) : V(3))));
            V v_lines = v_toLines({v_txt, v_L});
            V v_k = v_lines[L"length"_k];
            V v_o = record({{L"track"_k, V(0.03)}});
            V v_bh = minimum({(v_M * (v_port ? V(0.23) : V(0.25))), (((v_H * V(0.7)) / v_k) / V(1.16))});
            V v_gap = (v_bh * V(0.16));
            V v_maxT = (v_W * (v_port ? V(0.52) : V(0.5)));
            V v_size = minimum(flatten({v_lines.invoke(L"map"_k, {formula([&](Arguments args76) mutable -> V {
                V v_s = args76[0];
                return root[L"fitSize"_k]({v_s, v_Pm[L"font"_k], v_maxT, (v_bh * V(0.62)), v_o});
            })})}).items());
            V v_tot = ((v_k * v_bh) + ((v_k - V(1)) * v_gap));
            V v_sy0 = ((v_H * V(0.45)) - (v_tot / V(2)));
            V v_off = (v_W * (v_port ? V(0.025) : V(0.06)));
            V v_tl = (v_bh * V(0.42));
            V v_plates = list({v_paperOf({v_sc}), v_pickPlate({v_sc, L"accent"_v}), v_pickPlate({v_sc, L"ink"_v})});
            V v_pw = (v_M * V(0.022));
            V v_pe = v_inE({v_env, V(0.5)});
            V v_g0 = v_G({v_env, v_out});
            V v_pole = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.45)});
            v_g0.invoke(L"r"_k, {((v_W / V(2)) - (v_pw / V(2))), ((v_H * V(0.97)) - ((((v_H * V(0.97)) - v_sy0) + (v_bh * V(0.25))) * v_pe)), v_pw, ((((v_H * V(0.97)) - v_sy0) + (v_bh * V(0.25))) * v_pe), v_pole});
            v_g0.invoke(L"c"_k, {(v_W / V(2)), (v_sy0 - (v_bh * V(0.25))), ((v_pw * V(0.9)) * v_pe), v_pole});
            v_g0.invoke(L"l"_k, {((v_W / V(2)) - ((v_M * V(0.16)) * v_pe)), (v_H * V(0.97)), ((v_W / V(2)) + ((v_M * V(0.16)) * v_pe)), (v_H * V(0.97)), v_pole, (v_lw * V(3))});
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args77) mutable -> V {
                V v_s = args77[0];
                V v_i = args77[1];
                V v_dir = (((v_i + v_Pm[L"first"_k]) % V(2)) ? V(1) : (-V(1)));
                V v_plate = v_plates[((v_i + v_Pm[L"c"_k]) % V(3))];
                V v_ink = v_onCol({v_sc, v_plate});
                V v_tw = root[L"measure"_k]({assign({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})})[L"w"_k];
                V v_bw = (v_tw + (v_bh * V(0.7)));
                V v_cx = ((v_W / V(2)) + (v_dir * v_off));
                V v_yc = ((v_sy0 + (v_i * (v_bh + v_gap))) + (v_bh / V(2)));
                V v_xa = (v_cx - (v_bw / V(2)));
                V v_xb = (v_cx + (v_bw / V(2)));
                V v_e = v_inE({v_env, V(0.5), (V(0.06) + (v_i * V(0.09)))});
                V v_g = v_G({v_env, (root[L"clamp"_k]({(((v_lt - V(0.06)) - (v_i * V(0.09))) / V(0.15))}) * v_out)});
                V v_b = v_pose({v_env, (v_W / V(2)), v_yc, record({{L"dx"_k, ((((-v_dir) * (V(1) - v_e)) * v_W) * V(0.3))}, {L"rot"_k, (v_Pm[L"tilt"_k] ? (v_dir * (V(1.2) + ((V(1) - v_e) * V(6)))) : V(0))}}), formula([=](Arguments ) mutable -> V {
                    V v_pts = (V(v_dir > V(0)) ? list({list({v_xa, (v_yc - (v_bh / V(2)))}), list({v_xb, (v_yc - (v_bh / V(2)))}), list({(v_xb + v_tl), v_yc}), list({v_xb, (v_yc + (v_bh / V(2)))}), list({v_xa, (v_yc + (v_bh / V(2)))})}) : list({list({v_xb, (v_yc - (v_bh / V(2)))}), list({v_xa, (v_yc - (v_bh / V(2)))}), list({(v_xa - v_tl), v_yc}), list({v_xa, (v_yc + (v_bh / V(2)))}), list({v_xb, (v_yc + (v_bh / V(2)))})}));
                    v_g.invoke(L"p"_k, {v_pts, v_plate});
                    V v_ins = (v_bh * V(0.09));
                    V v_q = (V(v_dir > V(0)) ? list({list({(v_xa + v_ins), ((v_yc - (v_bh / V(2))) + v_ins)}), list({(v_xb - (v_ins * V(0.4))), ((v_yc - (v_bh / V(2))) + v_ins)}), list({((v_xb + v_tl) - (v_ins * V(1.4))), v_yc}), list({(v_xb - (v_ins * V(0.4))), ((v_yc + (v_bh / V(2))) - v_ins)}), list({(v_xa + v_ins), ((v_yc + (v_bh / V(2))) - v_ins)}), list({(v_xa + v_ins), ((v_yc - (v_bh / V(2))) + v_ins)})}) : list({list({(v_xb - v_ins), ((v_yc - (v_bh / V(2))) + v_ins)}), list({(v_xa + (v_ins * V(0.4))), ((v_yc - (v_bh / V(2))) + v_ins)}), list({((v_xa - v_tl) + (v_ins * V(1.4))), v_yc}), list({(v_xa + (v_ins * V(0.4))), ((v_yc + (v_bh / V(2))) - v_ins)}), list({(v_xb - v_ins), ((v_yc + (v_bh / V(2))) - v_ins)}), list({(v_xb - v_ins), ((v_yc - (v_bh / V(2))) + v_ins)})}));
                    v_g.invoke(L"pl"_k, {v_q, v_ink, (v_lw * V(1.5)), V(0.5)});
                    V sourceentry79 = list({(-V(0.3)), V(0.3)});
                    for(V entry79 : sourceentry79.each()){
                        verifyBudget();
                        V v_dy = entry79;
                        v_g.invoke(L"c"_k, {(v_W / V(2)), (v_yc + (v_dy * v_bh)), (v_bh * V(0.028)), v_ink, V(0.55)});
                    }
                    return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_yc}, {L"color"_k, v_ink}, {L"mi"_k, v_i}}), v_o})});
                })});
                (v_bb = root[L"unionBB"_k]({v_bb, v_b}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xcVending"_v, record({
        {L"name"_k, L"自販機"_v},
        {L"en"_k, L"Vending Machine"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args80) mutable -> V {
            V v_rng = args80[0];
            V v_cut = args80[1];
            V v_st = args80[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"paper"_v, L"accent"_v, L"ink"_v})})}, {L"nb"_k, v_rng.invoke(L"int"_k, {V(5), V(8)})}, {L"round"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"price"_k, v_rng.invoke(L"pick"_k, {list({V(100), V(120), V(150)})})}});
        })},
        {L"render"_k, formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V item82 = v_base({v_env});
            V v_W = item82[L"W"_k];
            V v_H = item82[L"H"_k];
            V v_sc = item82[L"sc"_k];
            V v_cut = item82[L"cut"_k];
            V v_Pm = item82[L"Pm"_k];
            V v_lt = item82[L"lt"_k];
            V v_M = item82[L"M"_k];
            V v_port = item82[L"port"_k];
            V v_txt = item82[L"txt"_k];
            V v_out = item82[L"out"_k];
            V v_lw = item82[L"lw"_k];
            V v_ls = item82[L"ls"_k];
            V v_bw = (v_W * (v_port ? V(0.86) : V(0.8)));
            V v_bh = (v_H * (v_port ? V(0.74) : V(0.86)));
            V v_x0 = ((v_W - v_bw) / V(2));
            V v_y0 = ((v_H - v_bh) / V(2));
            V v_body = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_on = v_onCol({v_sc, v_body});
            V v_mid = root[L"mix"_k]({v_body, v_on, V(0.28)});
            V v_dk = root[L"mix"_k]({v_body, v_on, V(0.8)});
            V v_ac = v_accOn({v_sc, v_body});
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_m = (v_M * V(0.035));
            V v_wh = (v_bh * (v_port ? V(0.52) : V(0.56)));
            V v_nb = (v_port ? minimum({V(5), v_Pm[L"nb"_k]}) : v_Pm[L"nb"_k]);
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"dy"_k, (((V(1) - v_e) * v_H) * V(0.08))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"rr"_k, {v_x0, v_y0, v_bw, v_bh, (v_M * V(0.025)), v_body});
                V v_lit = (root[L"clamp"_k]({((v_lt - V(0.2)) / V(0.25))}) * (([&](V t)->V{return bool(t) ? (v_env[L"step"_k] % V(2)) : t;})(V(v_lt < V(0.55))) ? V(0.6) : V(1)));
                v_g.invoke(L"r"_k, {(v_x0 + v_m), (v_y0 + v_m), (v_bw - (v_m * V(2))), v_wh, v_dk});
                v_g.invoke(L"r"_k, {((v_x0 + v_m) + (v_lw * V(3))), ((v_y0 + v_m) + (v_lw * V(3))), ((v_bw - (v_m * V(2))) - (v_lw * V(6))), (v_wh - (v_lw * V(6))), v_sc[L"bg"_k], v_lit});
                V v_ry = (((v_y0 + v_m) + v_wh) + (v_bh * V(0.035)));
                V v_rh = (v_bh * (v_port ? V(0.15) : V(0.16)));
                V v_cw = ((v_bw - (v_m * V(2))) / v_nb);
                V v_hot = (V(std::floor((((v_env[L"ltb"_k] * V(2.2)) + (v_cut[L"seed"_k] % V(7)))).number())) % v_nb);
                for(V v_i = V(0); V(v_i < v_nb); (v_i++)){
                    verifyBudget();
                    V v_cx = ((v_x0 + v_m) + (v_cw * (v_i + V(0.5))));
                    V v_be = v_inB({v_env, V(0.3), (V(0.2) + (v_i * V(0.04)))});
                    v_g.invoke(L"rr"_k, {(v_cx - (v_cw * V(0.36))), v_ry, (v_cw * V(0.72)), (v_rh * V(0.36)), (v_rh * V(0.05)), v_mid, v_be});
                    v_g.invoke(L"t"_k, {string((v_Pm[L"price"_k] + ((root[L"h"_k]({v_cut[L"seed"_k], v_i, V(3)}) % V(4)) * V(10)))), v_cx, (v_ry + (v_rh * V(0.18))), record({{L"color"_k, v_on}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({v_ls, (v_cw * V(0.22))})}, {L"track"_k, V(0.02)}, {L"alpha"_k, v_be}})});
                    V v_lc = (V(v_i == v_hot) ? v_ac : v_dk);
                    V v_br = (minimum({(v_cw * V(0.3)), (v_rh * V(0.22))}) * v_be);
                    if(v_Pm[L"round"_k]){
                        v_g.invoke(L"c"_k, {v_cx, (v_ry + (v_rh * V(0.72))), v_br, v_lc});
                    }else{
                        v_g.invoke(L"rr"_k, {(v_cx - (v_br * V(1.2))), ((v_ry + (v_rh * V(0.72))) - (v_br * V(0.7))), (v_br * V(2.4)), (v_br * V(1.4)), (v_br * V(0.3)), v_lc});
                    }
                }
                V v_ty = ((v_ry + v_rh) + (v_bh * V(0.03)));
                V v_th = (((v_y0 + v_bh) - v_m) - v_ty);
                v_g.invoke(L"rr"_k, {(v_x0 + v_m), v_ty, (v_bw * V(0.56)), v_th, (v_th * V(0.12)), v_dk});
                v_g.invoke(L"r"_k, {((v_x0 + v_m) + (v_bw * V(0.03))), (v_ty + (v_th * V(0.22))), (v_bw * V(0.5)), (v_th * V(0.5)), root[L"mix"_k]({v_dk, v_body, V(0.25)})});
                v_g.invoke(L"t"_k, {L"PUSH"_v, ((v_x0 + v_m) + (v_bw * V(0.28))), (v_ty + (v_th * V(0.47))), record({{L"color"_k, v_body}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({v_ls, (v_th * V(0.3))})}, {L"track"_k, V(0.4)}, {L"alpha"_k, V(0.9)}})});
                V v_sx = (((v_x0 + v_bw) - v_m) - (v_bw * V(0.1)));
                v_g.invoke(L"rr"_k, {(v_sx - (v_bw * V(0.02))), (v_ty + (v_th * V(0.08))), (v_bw * V(0.014)), (v_th * V(0.5)), (v_bw * V(0.005)), v_dk});
                v_g.invoke(L"c"_k, {(v_sx - (v_bw * V(0.1))), (v_ty + (v_th * V(0.33))), minimum({(v_th * V(0.24)), (v_bw * V(0.03))}), v_mid});
                v_g.invoke(L"rr"_k, {(v_sx - (v_bw * V(0.16))), (v_ty + (v_th * V(0.72))), (v_bw * V(0.2)), (v_th * V(0.2)), (v_th * V(0.05)), v_mid});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), ((v_y0 + v_m) + (v_wh / V(2))), ((v_bw - (v_m * V(2))) * V(0.88)), (v_wh * V(0.78)), v_sc[L"fg"_k], V(nullptr), (v_port ? V(4) : V(3)), (v_wh * V(0.5))});
            })});
        })}
    })});
    v_reg({L"xcFolder"_v, record({
        {L"name"_k, L"フォルダ"_v},
        {L"en"_k, L"File Folder"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args84) mutable -> V {
            V v_rng = args84[0];
            V v_cut = args84[1];
            V v_st = args84[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"paper"_v})})}, {L"right"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"sheets"_k, v_rng.invoke(L"int"_k, {V(1), V(3)})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({V(0), (-V(2)), V(2)})})}});
        })},
        {L"render"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V item86 = v_base({v_env});
            V v_W = item86[L"W"_k];
            V v_H = item86[L"H"_k];
            V v_sc = item86[L"sc"_k];
            V v_cut = item86[L"cut"_k];
            V v_Pm = item86[L"Pm"_k];
            V v_lt = item86[L"lt"_k];
            V v_M = item86[L"M"_k];
            V v_port = item86[L"port"_k];
            V v_txt = item86[L"txt"_k];
            V v_out = item86[L"out"_k];
            V v_lw = item86[L"lw"_k];
            V v_ls = item86[L"ls"_k];
            V v_no = item86[L"no"_k];
            V item87 = v_boxIn({v_W, v_H, (v_port ? V(1.05) : V(1.55)), V(0.86), V(0.68)});
            V v_fw = item87[0u];
            V v_fh = item87[1u];
            V v_x0 = ((v_W - v_fw) / V(2));
            V v_y0 = (((v_H - v_fh) / V(2)) + (v_fh * V(0.07)));
            V v_front = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_ink = v_onCol({v_sc, v_front});
            V v_back = root[L"mix"_k]({v_front, v_ink, V(0.3)});
            V v_paper = root[L"mix"_k]({v_ink, v_front, V(0.12)});
            V v_pfaint = root[L"mix"_k]({v_paper, v_front, V(0.5)});
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_th = (v_fh * V(0.1));
            V v_tw = (v_fw * V(0.36));
            V v_r = (v_M * V(0.02));
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"dy"_k, (((V(1) - v_e) * v_H) * V(0.06))}, {L"rot"_k, (v_Pm[L"tilt"_k] * v_e)}}), formula([=](Arguments ) mutable -> V {
                V v_ta = (v_Pm[L"right"_k] ? ((v_x0 + v_fw) - v_tw) : v_x0);
                V v_sgn = (v_Pm[L"right"_k] ? (-V(1)) : V(1));
                V v_tA = (v_Pm[L"right"_k] ? (v_x0 + v_fw) : v_x0);
                v_g.invoke(L"p"_k, {list({list({v_tA, (v_y0 + v_r)}), list({v_tA, (v_y0 - v_th)}), list({(v_tA + (v_sgn * (v_tw - (v_th * V(0.7))))), (v_y0 - v_th)}), list({(v_tA + (v_sgn * v_tw)), v_y0}), list({(v_tA + (v_sgn * v_tw)), (v_y0 + v_r)})}), v_back});
                v_g.invoke(L"rr"_k, {v_x0, v_y0, v_fw, v_fh, v_r, v_back});
                v_g.invoke(L"t"_k, {(L"FILE_"_v + string(v_pad2({v_no}))), (v_ta + (v_tw * V(0.45))), (v_y0 - (v_th * V(0.45))), record({{L"color"_k, v_onCol({v_sc, v_back})}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({v_ls, (v_th * V(0.42))})}})});
                for(V v_i = (v_Pm[L"sheets"_k] - V(1)); V(v_i >= V(0)); (v_i--)){
                    verifyBudget();
                    V v_se = v_inE({v_env, V(0.55), (V(0.18) + (v_i * V(0.1)))});
                    V v_sw = (v_fw * (V(0.8) - (v_i * V(0.05))));
                    V v_sx = ((v_x0 + (v_fw * V(0.08))) + ((v_i * v_fw) * V(0.05)));
                    V v_rise = ((v_fh * (V(0.09) + (v_i * V(0.05)))) * v_se);
                    v_pose({v_env, (v_sx + (v_sw / V(2))), (v_y0 + (v_fh * V(0.4))), record({{L"rot"_k, ((((v_i % V(2)) ? V(1) : (-V(1))) * (V(1.5) + v_i)) * v_se)}}), formula([=](Arguments ) mutable -> V {
                        v_g.invoke(L"r"_k, {v_sx, ((v_y0 - v_rise) + (v_fh * V(0.03))), v_sw, (v_fh * V(0.5)), (v_i ? root[L"mix"_k]({v_paper, v_front, V(0.25)}) : v_paper)});
                        v_greek({v_g, (v_sx + (v_sw * V(0.07))), ((v_y0 - v_rise) + (v_fh * V(0.065))), (v_sw * V(0.6)), V(2), (v_fh * V(0.035)), v_pfaint, (v_cut[L"seed"_k] + v_i), v_se});
                        return {};
                    })});
                }
                V v_fy = (v_y0 + (v_fh * V(0.15)));
                v_g.invoke(L"rr"_k, {v_x0, v_fy, v_fw, (v_fh - (v_fy - v_y0)), v_r, v_front});
                v_g.invoke(L"l"_k, {(v_x0 + (v_fw * V(0.05))), (v_fy + (v_fh * V(0.07))), (v_x0 + (v_fw * V(0.95))), (v_fy + (v_fh * V(0.07))), v_ink, v_lw, V(0.3)});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_fy + ((v_fh - (v_fy - v_y0)) * V(0.54))), (v_fw * V(0.84)), ((v_fh - (v_fy - v_y0)) * V(0.66)), v_ink, V(nullptr), V(3), (v_fh * V(0.36))});
            })});
        })}
    })});
    v_reg({L"xcScoreboard"_v, record({
        {L"name"_k, L"得点板"_v},
        {L"en"_k, L"Scoreboard"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args90) mutable -> V {
            V v_rng = args90[0];
            V v_cut = args90[1];
            V v_st = args90[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"ink"_v, L"paper"_v})})}, {L"s1"_k, v_rng.invoke(L"int"_k, {V(0), V(9)})}, {L"s2"_k, v_rng.invoke(L"int"_k, {V(0), V(9)})}, {L"legs"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args91) mutable -> V {
            V v_env = args91[0];
            V item92 = v_base({v_env});
            V v_W = item92[L"W"_k];
            V v_H = item92[L"H"_k];
            V v_sc = item92[L"sc"_k];
            V v_cut = item92[L"cut"_k];
            V v_Pm = item92[L"Pm"_k];
            V v_lt = item92[L"lt"_k];
            V v_M = item92[L"M"_k];
            V v_port = item92[L"port"_k];
            V v_txt = item92[L"txt"_k];
            V v_out = item92[L"out"_k];
            V v_lw = item92[L"lw"_k];
            V v_ls = item92[L"ls"_k];
            V v_bw = (v_W * V(0.88));
            V v_bh = (v_H * (v_port ? V(0.62) : V(0.7)));
            V v_x0 = ((v_W - v_bw) / V(2));
            V v_y0 = (((v_H - v_bh) / V(2)) - (v_Pm[L"legs"_k] ? (v_H * V(0.03)) : V(0)));
            V v_board = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_on = v_onCol({v_sc, v_board});
            V v_rec = root[L"mix"_k]({v_board, v_on, V(0.14)});
            V v_ac = v_accOn({v_sc, v_board});
            V v_mono = v_monoF({v_env});
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"dy"_k, (((-(V(1) - v_e)) * v_H) * V(0.07))}}), formula([=](Arguments ) mutable -> V {
                if(v_Pm[L"legs"_k]){
                    V sourceentry94 = list({V(0.22), V(0.78)});
                    for(V entry94 : sourceentry94.each()){
                        verifyBudget();
                        V v_fx = entry94;
                        v_g.invoke(L"r"_k, {((v_x0 + (v_bw * v_fx)) - (v_M * V(0.012))), (v_y0 + v_bh), (v_M * V(0.024)), ((v_H - v_y0) - v_bh), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.4)})});
                    }
                }
                v_g.invoke(L"r"_k, {v_x0, v_y0, v_bw, v_bh, v_board});
                v_g.invoke(L"rs"_k, {(v_x0 + (v_M * V(0.012))), (v_y0 + (v_M * V(0.012))), (v_bw - (v_M * V(0.024))), (v_bh - (v_M * V(0.024))), V(0), v_on, (v_lw * V(1.5)), V(0.5)});
                V v_cnt = formula([=](Arguments args95) mutable -> V {
                    V v_v = args95[0];
                    return string(round((v_v * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.2)) / V(0.8))})}))));
                });
                V v_score = formula([=](Arguments args96) mutable -> V {
                    V v_x = args96[0];
                    V v_y = args96[1];
                    V v_w = args96[2];
                    V v_h = args96[3];
                    V v_lab = args96[4];
                    V v_v = args96[5];
                    v_g.invoke(L"t"_k, {v_lab, (v_x + (v_w / V(2))), (v_y + (v_h * V(0.1))), record({{L"color"_k, v_on}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({(v_ls * V(1.1)), (v_h * V(0.12))})}, {L"track"_k, V(0.3)}})});
                    v_g.invoke(L"r"_k, {v_x, (v_y + (v_h * V(0.22))), v_w, (v_h * V(0.78)), v_rec});
                    v_g.invoke(L"t"_k, {v_cnt({v_v}), (v_x + (v_w / V(2))), (v_y + (v_h * V(0.62))), record({{L"color"_k, v_ac}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({(v_h * V(0.6)), (v_w * V(0.9))})}, {L"track"_k, V(0)}, {L"font"_k, v_mono}})});
                    return {};
                });
                V v_nI = (v_port ? V(7) : V(9));
                V v_iy = (v_y0 + (v_bh * (v_port ? V(0.8) : V(0.76))));
                V v_ih = (v_bh * (v_port ? V(0.13) : V(0.17)));
                V v_ix = (v_x0 + (v_bw * V(0.05)));
                V v_iw = ((v_bw * V(0.9)) / v_nI);
                for(V v_i = V(0); V(v_i < v_nI); (v_i++)){
                    verifyBudget();
                    v_g.invoke(L"rs"_k, {(v_ix + (v_i * v_iw)), v_iy, v_iw, v_ih, V(0), v_on, v_lw, V(0.5)});
                    v_g.invoke(L"t"_k, {string((v_i + V(1))), ((v_ix + (v_i * v_iw)) + (v_iw * V(0.14))), (v_iy + (v_ih * V(0.2))), record({{L"color"_k, v_on}, {L"size"_k, minimum({(v_ls * V(0.7)), (v_ih * V(0.22))})}, {L"alpha"_k, V(0.6)}})});
                    if(V(v_lt > (V(0.35) + (v_i * V(0.16))))){
                        v_g.invoke(L"t"_k, {string((root[L"h"_k]({v_cut[L"seed"_k], v_i, V(8)}) % V(4))), (v_ix + ((v_i + V(0.5)) * v_iw)), (v_iy + (v_ih * V(0.58))), record({{L"color"_k, v_on}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ih * V(0.5))}, {L"track"_k, V(0)}})});
                    }
                }
                if(v_port){
                    v_score({(v_x0 + (v_bw * V(0.06))), (v_y0 + (v_bh * V(0.05))), (v_bw * V(0.4)), (v_bh * V(0.2)), L"HOME"_v, v_Pm[L"s1"_k]});
                    v_score({(v_x0 + (v_bw * V(0.54))), (v_y0 + (v_bh * V(0.05))), (v_bw * V(0.4)), (v_bh * V(0.2)), L"GUEST"_v, v_Pm[L"s2"_k]});
                    return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_y0 + (v_bh * V(0.535))), (v_bw * V(0.86)), (v_bh * V(0.4)), v_on, V(nullptr), V(4), (v_bh * V(0.2))});
                }
                v_score({(v_x0 + (v_bw * V(0.05))), (v_y0 + (v_bh * V(0.1))), (v_bw * V(0.14)), (v_bh * V(0.56)), L"HOME"_v, v_Pm[L"s1"_k]});
                v_score({(v_x0 + (v_bw * V(0.81))), (v_y0 + (v_bh * V(0.1))), (v_bw * V(0.14)), (v_bh * V(0.56)), L"GUEST"_v, v_Pm[L"s2"_k]});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_y0 + (v_bh * V(0.4))), (v_bw * V(0.5)), (v_bh * V(0.52)), v_on, V(nullptr), V(3), (v_bh * V(0.34))});
            })});
        })}
    })});
    V v_skyIcon = formula([=](Arguments args97) mutable -> V {
        V v_env = args97[0];
        V v_g = args97[1];
        V v_type = args97[2];
        V v_x = args97[3];
        V v_y = args97[4];
        V v_u = args97[5];
        V v_c1 = args97[6];
        V v_c2 = args97[7];
        V v_back = args97[8];
        if(V(v_type == L"sun"_v)){
            v_g.invoke(L"c"_k, {v_x, v_y, (v_u * V(0.5)), v_c1});
            for(V v_i = V(0); V(v_i < V(8)); (v_i++)){
                verifyBudget();
                V v_a = ((v_env[L"ltb"_k] * V(0.5)) + ((v_i * root[L"TAU"_k]) / V(8)));
                v_g.invoke(L"l"_k, {(v_x + ((V(std::cos((v_a).number())) * v_u) * V(0.68))), (v_y + ((V(std::sin((v_a).number())) * v_u) * V(0.68))), (v_x + ((V(std::cos((v_a).number())) * v_u) * V(0.98))), (v_y + ((V(std::sin((v_a).number())) * v_u) * V(0.98))), v_c1, (v_u * V(0.09))});
            }
            return V{};
        }
        if(V(v_type == L"moon"_v)){
            v_g.invoke(L"c"_k, {v_x, v_y, (v_u * V(0.72)), v_c1});
            v_g.invoke(L"c"_k, {(v_x + (v_u * V(0.34))), (v_y - (v_u * V(0.2))), (v_u * V(0.62)), v_back});
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                v_g.invoke(L"c"_k, {(v_x + (v_u * (V(0.5) + (V(0.3) * root[L"rs"_k]({v_i, V(5)}))))), (v_y + (v_u * (V(0.5) * root[L"rs"_k]({v_i, V(7)})))), ((v_u * V(0.05)) * (V(1) + ((v_env[L"step"_k] + v_i) % V(2)))), v_c2});
            }
            return V{};
        }
        V v_dx = ((V(std::sin(((v_env[L"ltb"_k] * V(0.8))).number())) * v_u) * V(0.06));
        if(V(v_type == L"cloudsun"_v)){
            v_g.invoke(L"c"_k, {(v_x + (v_u * V(0.4))), (v_y - (v_u * V(0.36))), (v_u * V(0.36)), v_c1});
        }
        v_g.invoke(L"c"_k, {((v_x - (v_u * V(0.38))) + v_dx), (v_y + (v_u * V(0.12))), (v_u * V(0.36)), v_c2});
        v_g.invoke(L"c"_k, {((v_x + (v_u * V(0.05))) + v_dx), (v_y - (v_u * V(0.12))), (v_u * V(0.48)), v_c2});
        v_g.invoke(L"c"_k, {((v_x + (v_u * V(0.48))) + v_dx), (v_y + (v_u * V(0.16))), (v_u * V(0.32)), v_c2});
        v_g.invoke(L"r"_k, {((v_x - (v_u * V(0.38))) + v_dx), (v_y + (v_u * V(0.12))), (v_u * V(0.86)), (v_u * V(0.36)), v_c2});
        if(V(v_type == L"rain"_v)){
            for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                verifyBudget();
                V v_k = (((((v_env[L"ltb"_k] * V(1.3)) + (v_i * V(0.27))) % V(1)) + V(1)) % V(1));
                V v_rx = ((v_x - (v_u * V(0.45))) + ((v_i * v_u) * V(0.3)));
                V v_ry = (v_y + (v_u * (V(0.6) + (v_k * V(0.45)))));
                v_g.invoke(L"l"_k, {v_rx, v_ry, (v_rx - (v_u * V(0.08))), (v_ry + (v_u * V(0.2))), v_c1, (v_u * V(0.07)), (V(1) - v_k)});
            }
        }
        return {};
    });
    v_reg({L"xcWeather"_v, record({
        {L"name"_k, L"天気予報"_v},
        {L"en"_k, L"Weather Widget"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"emotional"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args98) mutable -> V {
            V v_rng = args98[0];
            V v_cut = args98[1];
            V v_st = args98[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v, L"serif"_v})})})}, {L"sky"_k, v_rng.invoke(L"pick"_k, {list({L"sun"_v, L"moon"_v, L"rain"_v, L"cloudsun"_v})})}, {L"t"_k, v_rng.invoke(L"int"_k, {(-V(3)), V(34)})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"paper"_v, L"paper"_v, L"ink"_v})})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"render"_k, formula([=](Arguments args99) mutable -> V {
            V v_env = args99[0];
            V item100 = v_base({v_env});
            V v_W = item100[L"W"_k];
            V v_H = item100[L"H"_k];
            V v_sc = item100[L"sc"_k];
            V v_cut = item100[L"cut"_k];
            V v_Pm = item100[L"Pm"_k];
            V v_lt = item100[L"lt"_k];
            V v_M = item100[L"M"_k];
            V v_txt = item100[L"txt"_k];
            V v_out = item100[L"out"_k];
            V v_lw = item100[L"lw"_k];
            V v_ls = item100[L"ls"_k];
            V v_port = V(v_W < (v_H * V(1.2)));
            V v_cw = (v_W * (v_port ? V(0.86) : V(0.84)));
            V v_ch = (v_H * (V(v_W < v_H) ? V(0.72) : (v_port ? V(0.8) : V(0.74))));
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_win = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_ink = v_onCol({v_sc, v_win});
            V v_faint = root[L"mix"_k]({v_win, v_ink, V(0.25)});
            V v_ac = v_accOn({v_sc, v_win});
            V v_cl = root[L"mix"_k]({v_win, v_ink, V(0.45)});
            V v_e = v_inE({v_env, V(0.45)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_mono = v_monoF({v_env});
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"s"_k, (V(0.92) + (V(0.08) * v_e))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"rr"_k, {v_x0, v_y0, v_cw, v_ch, (v_M * V(0.05)), v_win});
                V v_ie = v_inB({v_env, V(0.5), V(0.1), V(1.3)});
                V v_gi = v_G({v_env, (v_g[L"a"_k] * root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.15))}))});
                V v_days = (v_isLatinT({v_txt}) ? list({L"MON"_v, L"TUE"_v, L"WED"_v, L"THU"_v, L"FRI"_v, L"SAT"_v, L"SUN"_v}) : list({L"月"_v, L"火"_v, L"水"_v, L"木"_v, L"金"_v, L"土"_v, L"日"_v}));
                V v_d0 = (root[L"h"_k]({v_cut[L"seed"_k], V(6)}) % V(7));
                V v_kinds = list({L"sun"_v, L"cloud"_v, L"rain"_v, L"cloudsun"_v});
                V v_week = formula([=](Arguments args102) mutable -> V {
                    V v_wx = args102[0];
                    V v_wy = args102[1];
                    V v_ww = args102[2];
                    V v_wh = args102[3];
                    V v_nd = args102[4];
                    v_g.invoke(L"l"_k, {v_wx, v_wy, (v_wx + (v_ww * v_inE({v_env, V(0.5), V(0.2)}))), v_wy, v_faint, v_lw});
                    for(V v_i = V(0); V(v_i < v_nd); (v_i++)){
                        verifyBudget();
                        V v_cx = (v_wx + ((v_ww / v_nd) * (v_i + V(0.5))));
                        V v_a = v_inC({v_env, V(0.3), (V(0.3) + (v_i * V(0.06)))});
                        V v_g2 = v_G({v_env, (v_g[L"a"_k] * v_a)});
                        v_g2.invoke(L"t"_k, {v_days[((v_d0 + v_i) % V(7))], v_cx, (v_wy + (v_wh * V(0.2))), record({{L"color"_k, v_ink}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({v_ls, (v_wh * V(0.16))})}, {L"font"_k, (v_isLatinT({v_txt}) ? v_mono : v_bodyF({v_env}))}, {L"track"_k, V(0.05)}, {L"alpha"_k, V(0.8)}})});
                        v_skyIcon({v_env, v_g2, v_kinds[(root[L"h"_k]({v_cut[L"seed"_k], v_i, V(2)}) % V(4))], v_cx, (v_wy + (v_wh * V(0.5))), minimum({(v_wh * V(0.16)), ((v_ww / v_nd) * V(0.26))}), v_ac, v_cl, v_win});
                        v_g2.invoke(L"t"_k, {(L""_v + string(((v_Pm[L"t"_k] - V(2)) + (root[L"h"_k]({v_cut[L"seed"_k], v_i, V(4)}) % V(6)))) + L"°"_v), v_cx, (v_wy + (v_wh * V(0.84))), record({{L"color"_k, v_ink}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({v_ls, (v_wh * V(0.16))})}, {L"alpha"_k, V(0.8)}})});
                    }
                    return {};
                });
                if(v_port){
                    V v_u = (v_ch * V(0.085));
                    v_pose({v_env, (v_x0 + (v_cw * V(0.24))), (v_y0 + (v_ch * V(0.14))), record({{L"s"_k, v_ie}}), formula([=](Arguments ) mutable -> V {
                        return v_skyIcon({v_env, v_gi, v_Pm[L"sky"_k], (v_x0 + (v_cw * V(0.24))), (v_y0 + (v_ch * V(0.14))), v_u, v_ac, v_cl, v_win});
                    })});
                    v_g.invoke(L"t"_k, {(L""_v + string(v_Pm[L"t"_k]) + L"°"_v), (v_x0 + (v_cw * V(0.9))), (v_y0 + (v_ch * V(0.13))), record({{L"color"_k, v_ink}, {L"align"_k, L"right"_v}, {L"size"_k, (v_ch * V(0.11))}, {L"track"_k, V(0)}, {L"font"_k, v_mono}})});
                    v_week({(v_x0 + (v_cw * V(0.06))), (v_y0 + (v_ch * V(0.74))), (v_cw * V(0.88)), (v_ch * V(0.22)), V(5)});
                    return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_y0 + (v_ch * V(0.49))), (v_cw * V(0.86)), (v_ch * V(0.4)), v_ink, V(nullptr), V(4), (v_ch * V(0.2))});
                }
                V v_lx = (v_Pm[L"flip"_k] ? (v_x0 + (v_cw * V(0.7))) : v_x0);
                V v_lw2 = (v_cw * V(0.3));
                V v_rx = (v_Pm[L"flip"_k] ? (v_x0 + (v_cw * V(0.06))) : (v_x0 + (v_cw * V(0.32))));
                V v_rw = (v_cw * V(0.62));
                V v_u = (v_ch * V(0.15));
                v_pose({v_env, (v_lx + (v_lw2 / V(2))), (v_y0 + (v_ch * V(0.3))), record({{L"s"_k, v_ie}}), formula([=](Arguments ) mutable -> V {
                    return v_skyIcon({v_env, v_gi, v_Pm[L"sky"_k], (v_lx + (v_lw2 / V(2))), (v_y0 + (v_ch * V(0.3))), v_u, v_ac, v_cl, v_win});
                })});
                v_g.invoke(L"t"_k, {(L""_v + string(v_Pm[L"t"_k]) + L"°"_v), ((v_lx + (v_lw2 / V(2))) + (v_ch * V(0.02))), (v_y0 + (v_ch * V(0.66))), record({{L"color"_k, v_ink}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ch * V(0.2))}, {L"track"_k, V(0)}, {L"font"_k, v_mono}})});
                v_g.invoke(L"t"_k, {(L"H "_v + string((v_Pm[L"t"_k] + V(3))) + L"°  L "_v + string((v_Pm[L"t"_k] - V(5))) + L"°"_v), (v_lx + (v_lw2 / V(2))), (v_y0 + (v_ch * V(0.85))), record({{L"color"_k, v_ink}, {L"align"_k, L"center"_v}, {L"size"_k, v_ls}, {L"alpha"_k, V(0.7)}})});
                v_week({v_rx, (v_y0 + (v_ch * V(0.68))), v_rw, (v_ch * V(0.27)), V(5)});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_rx + (v_rw / V(2))), (v_y0 + (v_ch * V(0.36))), v_rw, (v_ch * V(0.5)), v_ink, V(nullptr), V(3), (v_ch * V(0.32))});
            })});
        })}
    })});
    v_reg({L"xcBattery"_v, record({
        {L"name"_k, L"電池残量"_v},
        {L"en"_k, L"Battery Level"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"ae"_k, L"pill"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args105) mutable -> V {
            V v_rng = args105[0];
            V v_cut = args105[1];
            V v_st = args105[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"cells"_k, v_rng.invoke(L"pick"_k, {list({V(4), V(5), V(1), V(8)})})}, {L"level"_k, v_rng.invoke(L"pick"_k, {list({V(0.25), V(0.5), V(0.75), V(1), V(1)})})}, {L"bolt"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args106) mutable -> V {
            V v_env = args106[0];
            V item107 = v_base({v_env});
            V v_W = item107[L"W"_k];
            V v_H = item107[L"H"_k];
            V v_sc = item107[L"sc"_k];
            V v_cut = item107[L"cut"_k];
            V v_Pm = item107[L"Pm"_k];
            V v_lt = item107[L"lt"_k];
            V v_M = item107[L"M"_k];
            V v_port = item107[L"port"_k];
            V v_txt = item107[L"txt"_k];
            V v_out = item107[L"out"_k];
            V v_lw = item107[L"lw"_k];
            V v_ls = item107[L"ls"_k];
            V v_bw = (v_W * (v_port ? V(0.72) : V(0.76)));
            V v_bh = (v_H * (v_port ? V(0.66) : V(0.6)));
            V v_nub = (v_M * V(0.035));
            V v_x0 = (((v_W - v_bw) / V(2)) - (v_port ? V(0) : (v_nub / V(2))));
            V v_y0 = ((((v_H - v_bh) / V(2)) + (v_port ? (v_nub / V(2)) : V(0))) - (v_H * V(0.02)));
            V v_st2 = (v_M * V(0.014));
            V v_ac = v_accOn({v_sc, v_sc[L"bg"_k]});
            V v_low = V(v_Pm[L"level"_k] <= V(0.25));
            V v_fc = (v_low ? v_acc2On({v_sc, v_sc[L"bg"_k]}) : v_ac);
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_r = (v_M * V(0.04));
            V v_pd = (v_st2 * V(2.2));
            V v_ix = (v_x0 + v_pd);
            V v_iy = (v_y0 + v_pd);
            V v_iw = (v_bw - (v_pd * V(2)));
            V v_ih = (v_bh - (v_pd * V(2)));
            V v_nc = v_Pm[L"cells"_k];
            V v_gp = (V(v_nc > V(1)) ? (v_st2 * V(0.9)) : V(0));
            V v_litN = maximum({V(1), round((v_Pm[L"level"_k] * v_nc))});
            V v_long = (v_port ? v_ih : v_iw);
            V v_cl = ((v_long - (v_gp * (v_nc - V(1)))) / v_nc);
            for(V v_k = V(0); V(v_k < (V(v_nc > V(1)) ? v_litN : V(1))); (v_k++)){
                verifyBudget();
                V v_ce = (V(v_nc > V(1)) ? v_inE({v_env, V(0.3), (V(0.2) + (v_k * V(0.13)))}) : (v_inE({v_env, V(0.9), V(0.2)}) * v_Pm[L"level"_k]));
                V v_blink = (([&](V t)->V{return bool(t) ? V(v_lt > V(0.6)) : t;})(([&](V t)->V{return bool(t) ? V(v_Pm[L"level"_k] < V(1)) : t;})(([&](V t)->V{return bool(t) ? V(v_k == (v_litN - V(1))) : t;})(V(v_nc > V(1))))) ? (V((v_env[L"step"_k] % V(4)) < V(2)) ? V(1) : V(0.35)) : V(1));
                if(v_port){
                    V v_hh = (v_cl * v_ce);
                    v_g.invoke(L"rr"_k, {v_ix, (((v_iy + v_ih) - (v_k * (v_cl + v_gp))) - v_hh), v_iw, v_hh, (v_r * V(0.4)), v_fc, (V(0.3) * v_blink)});
                }else{
                    v_g.invoke(L"rr"_k, {(v_ix + (v_k * (v_cl + v_gp))), v_iy, (v_cl * v_ce), v_ih, (v_r * V(0.4)), v_fc, (V(0.3) * v_blink)});
                }
            }
            v_g.invoke(L"rs"_k, {v_x0, v_y0, v_bw, v_bh, v_r, v_sc[L"fg"_k], v_st2, v_e});
            if(v_port){
                v_g.invoke(L"rr"_k, {((v_W / V(2)) - (v_bw * V(0.16))), ((v_y0 - v_nub) - (v_st2 * V(0.2))), (v_bw * V(0.32)), v_nub, (v_nub * V(0.3)), v_sc[L"fg"_k], v_e});
            }else{
                v_g.invoke(L"rr"_k, {((v_x0 + v_bw) + (v_st2 * V(0.2))), (v_y0 + (v_bh * V(0.33))), v_nub, (v_bh * V(0.34)), (v_nub * V(0.3)), v_sc[L"fg"_k], v_e});
            }
            V v_pct = round(((v_Pm[L"level"_k] * V(100)) * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.2)) / (V(0.3) + (V(0.13) * v_litN)))})})));
            V v_ly = ((v_y0 + v_bh) + (v_ls * V(2.2)));
            v_g.invoke(L"t"_k, {(L""_v + string(v_pct) + L"%"_v), (v_x0 + v_bw), v_ly, record({{L"color"_k, v_sc[L"fg"_k]}, {L"align"_k, L"right"_v}, {L"size"_k, (v_ls * V(1.5))}, {L"track"_k, V(0.05)}})});
            v_g.invoke(L"t"_k, {(v_low ? L"LOW BATTERY"_v : (v_Pm[L"bolt"_k] ? L"CHARGING"_v : L"BATTERY"_v)), v_x0, v_ly, record({{L"color"_k, (v_low ? v_fc : v_sc[L"sub"_k])}, {L"size"_k, v_ls}, {L"track"_k, V(0.25)}, {L"alpha"_k, (([&](V t)->V{return bool(t) ? V((v_env[L"step"_k] % V(4)) < V(1)) : t;})(v_low) ? V(0.3) : V(1))}})});
            if(([&](V t)->V{return bool(t) ? V(!v_low) : t;})(v_Pm[L"bolt"_k])){
                V v_bx = ((v_x0 + v_bw) - (v_ls * V(5.2)));
                V v_u = (v_ls * V(0.9));
                v_g.invoke(L"p"_k, {list({list({(v_bx + (v_u * V(0.2))), (v_ly - v_u)}), list({(v_bx - (v_u * V(0.5))), (v_ly + (v_u * V(0.15)))}), list({(v_bx - (v_u * V(0.02))), (v_ly + (v_u * V(0.15)))}), list({(v_bx - (v_u * V(0.25))), (v_ly + v_u)}), list({(v_bx + (v_u * V(0.5))), (v_ly - (v_u * V(0.2)))}), list({(v_bx + (v_u * V(0.02))), (v_ly - (v_u * V(0.2)))})}), v_ac});
            }
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_x0 + (v_bw / V(2))), (v_y0 + (v_bh / V(2))), (v_iw * V(0.9)), (v_ih * V(0.8)), v_sc[L"fg"_k], V(nullptr), (v_port ? V(5) : V(3)), ((v_port ? v_iw : v_ih) * V(0.5))});
        })}
    })});
    v_reg({L"xcPopups"_v, record({
        {L"name"_k, L"重なる窓"_v},
        {L"en"_k, L"Popup Cascade"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"graphic"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args108) mutable -> V {
            V v_rng = args108[0];
            V v_cut = args108[1];
            V v_st = args108[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"k"_k, v_rng.invoke(L"int"_k, {V(3), V(6)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), (-V(1))}), list({(-V(1)), (-V(1))})})})}, {L"icon"_k, v_rng.invoke(L"pick"_k, {list({L"warn"_v, L"info"_v, L"stop"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args109) mutable -> V {
            V v_env = args109[0];
            V item110 = v_base({v_env});
            V v_W = item110[L"W"_k];
            V v_H = item110[L"H"_k];
            V v_sc = item110[L"sc"_k];
            V v_cut = item110[L"cut"_k];
            V v_Pm = item110[L"Pm"_k];
            V v_lt = item110[L"lt"_k];
            V v_M = item110[L"M"_k];
            V v_port = item110[L"port"_k];
            V v_txt = item110[L"txt"_k];
            V v_out = item110[L"out"_k];
            V v_lw = item110[L"lw"_k];
            V v_ls = item110[L"ls"_k];
            V v_k = v_Pm[L"k"_k];
            V v_dw = (v_W * (v_port ? V(0.74) : V(0.56)));
            V v_dh = (v_H * (v_port ? V(0.3) : V(0.52)));
            V v_stx = ((v_M * V(0.042)) * v_Pm[L"dir"_k][V(0)]);
            V v_sty = ((v_M * V(0.036)) * v_Pm[L"dir"_k][V(1)]);
            V v_win = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_win});
            V v_ac = v_accOn({v_sc, v_win});
            V v_tb0 = root[L"mix"_k]({v_win, v_ink, V(0.55)});
            V v_faint = root[L"mix"_k]({v_win, v_ink, V(0.22)});
            V v_th = (v_M * V(0.05));
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < v_k); (v_i++)){
                verifyBudget();
                V v_top = V(v_i == (v_k - V(1)));
                V v_d = (v_i * V(0.085));
                V v_e = v_inB({v_env, V(0.3), v_d, V(1.5)});
                V v_a = (root[L"clamp"_k]({((v_lt - v_d) / V(0.08))}) * v_out);
                if(V(v_a <= V(0))){
                    continue;
                }
                V v_cx = ((v_W / V(2)) + ((v_i - ((v_k - V(1)) / V(2))) * v_stx));
                V v_cy = ((v_H / V(2)) + ((v_i - ((v_k - V(1)) / V(2))) * v_sty));
                V v_x0 = (v_cx - (v_dw / V(2)));
                V v_y0 = (v_cy - (v_dh / V(2)));
                V v_g = v_G({v_env, v_a});
                V v_b = v_pose({v_env, v_cx, v_cy, record({{L"s"_k, (V(0.7) + (V(0.3) * v_e))}}), formula([=](Arguments ) mutable -> V {
                    v_g.invoke(L"r"_k, {v_x0, v_y0, v_dw, v_dh, v_win});
                    v_g.invoke(L"r"_k, {v_x0, v_y0, v_dw, v_th, (v_top ? v_ac : v_tb0)});
                    v_g.invoke(L"rs"_k, {v_x0, v_y0, v_dw, v_dh, V(0), v_ink, (v_lw * V(2))});
                    V v_on = v_onCol({v_sc, (v_top ? v_ac : v_tb0)});
                    V v_bx = ((v_x0 + v_dw) - (v_th * V(0.5)));
                    V v_u = (v_th * V(0.17));
                    v_g.invoke(L"l"_k, {(v_bx - v_u), ((v_y0 + (v_th / V(2))) - v_u), (v_bx + v_u), ((v_y0 + (v_th / V(2))) + v_u), v_on, (v_lw * V(2))});
                    v_g.invoke(L"l"_k, {(v_bx - v_u), ((v_y0 + (v_th / V(2))) + v_u), (v_bx + v_u), ((v_y0 + (v_th / V(2))) - v_u), v_on, (v_lw * V(2))});
                    v_g.invoke(L"t"_k, {(v_top ? L"ERROR"_v : (L"ERROR ("_v + string((v_i + V(1))) + L")"_v)), (v_x0 + (v_th * V(0.4))), (v_y0 + (v_th / V(2))), record({{L"color"_k, v_on}, {L"size"_k, (v_ls * V(0.95))}, {L"track"_k, V(0.2)}})});
                    if(V(!v_top)){
                        v_greek({v_g, (v_x0 + (v_dw * V(0.08))), ((v_y0 + v_th) + (v_dh * V(0.1))), (v_dw * V(0.5)), V(2), (v_dh * V(0.07)), v_faint, (v_cut[L"seed"_k] + v_i), V(1), V(0.36), V(1.5)});
                        return V(nullptr);
                    }
                    V v_bh = (v_dh - v_th);
                    V v_ix = (v_x0 + (v_dw * V(0.1)));
                    V v_iy = ((v_y0 + v_th) + (v_bh * V(0.82)));
                    V v_ir = minimum({(v_bh * V(0.085)), (v_M * V(0.03))});
                    if(V(v_Pm[L"icon"_k] == L"warn"_v)){
                        v_g.invoke(L"p"_k, {list({list({v_ix, (v_iy - (v_ir * V(1.1)))}), list({(v_ix + (v_ir * V(1.2))), (v_iy + (v_ir * V(0.9)))}), list({(v_ix - (v_ir * V(1.2))), (v_iy + (v_ir * V(0.9)))})}), v_ac});
                    }else{
                        if(V(v_Pm[L"icon"_k] == L"stop"_v)){
                            v_g.invoke(L"rr"_k, {(v_ix - v_ir), (v_iy - v_ir), (v_ir * V(2)), (v_ir * V(2)), (v_ir * V(0.5)), v_ac});
                        }else{
                            v_g.invoke(L"c"_k, {v_ix, v_iy, v_ir, v_ac});
                        }
                    }
                    v_g.invoke(L"t"_k, {(V(v_Pm[L"icon"_k] == L"info"_v) ? L"i"_v : L"!"_v), v_ix, (v_iy + (V(v_Pm[L"icon"_k] == L"warn"_v) ? (v_ir * V(0.25)) : V(0))), record({{L"color"_k, v_onCol({v_sc, v_ac})}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ir * V(1.2))}, {L"track"_k, V(0)}})});
                    V v_bw2 = minimum({(v_dw * V(0.24)), (v_M * V(0.22))});
                    V v_bh2 = (v_bh * V(0.14));
                    v_g.invoke(L"r"_k, {((v_x0 + (v_dw * V(0.93))) - v_bw2), (v_iy - (v_bh2 / V(2))), v_bw2, v_bh2, v_ink});
                    v_g.invoke(L"t"_k, {L"OK"_v, ((v_x0 + (v_dw * V(0.93))) - (v_bw2 / V(2))), v_iy, record({{L"color"_k, v_win}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({v_ls, (v_bh2 * V(0.5))})}})});
                    v_g.invoke(L"rs"_k, {((v_x0 + (v_dw * V(0.9))) - (v_bw2 * V(2))), (v_iy - (v_bh2 / V(2))), (v_bw2 * V(0.9)), v_bh2, V(0), v_ink, (v_lw * V(1.5))});
                    return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, ((v_y0 + v_th) + (v_bh * V(0.36))), (v_dw * V(0.86)), (v_bh * V(0.56)), v_ink, V(nullptr), V(3), (v_bh * V(0.36))});
                })});
                (v_bb = root[L"unionBB"_k]({v_bb, v_b}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xcIncoming"_v, record({
        {L"name"_k, L"着信画面"_v},
        {L"en"_k, L"Incoming Call"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args112) mutable -> V {
            V v_rng = args112[0];
            V v_cut = args112[1];
            V v_st = args112[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v, L"serif"_v})})})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"ring"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(3)})})}, {L"who"_k, v_rng.invoke(L"pick"_k, {list({L"person"_v, L"heart"_v, L"q"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V item114 = v_base({v_env});
            V v_W = item114[L"W"_k];
            V v_H = item114[L"H"_k];
            V v_sc = item114[L"sc"_k];
            V v_cut = item114[L"cut"_k];
            V v_Pm = item114[L"Pm"_k];
            V v_lt = item114[L"lt"_k];
            V v_M = item114[L"M"_k];
            V v_port = item114[L"port"_k];
            V v_txt = item114[L"txt"_k];
            V v_out = item114[L"out"_k];
            V v_lw = item114[L"lw"_k];
            V v_ls = item114[L"ls"_k];
            V v_ac = v_accOn({v_sc, v_sc[L"bg"_k]});
            V v_ac2 = v_acc2On({v_sc, v_sc[L"bg"_k]});
            V v_plate = v_paperOf({v_sc});
            V v_pin = v_onCol({v_sc, v_plate});
            V v_ar = (v_M * (v_port ? V(0.12) : V(0.13)));
            V v_ax = (v_port ? (v_W / V(2)) : (v_W * (v_Pm[L"flip"_k] ? V(0.79) : V(0.21))));
            V v_ay = (v_port ? (v_H * V(0.2)) : (v_H * V(0.44)));
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_ae = v_inB({v_env, V(0.45), V(0), V(1.4)});
            for(V v_i = V(0); V(v_i < v_Pm[L"ring"_k]); (v_i++)){
                verifyBudget();
                V v_k = (((((v_env[L"ltb"_k] * V(0.7)) + (v_i / v_Pm[L"ring"_k])) % V(1)) + V(1)) % V(1));
                v_g.invoke(L"cs"_k, {v_ax, v_ay, (v_ar * (V(1) + (v_k * V(0.75)))), v_ac, (v_lw * V(2.5)), (((V(1) - v_k) * V(0.8)) * root[L"clamp"_k]({(v_lt / V(0.3))}))});
            }
            v_g.invoke(L"c"_k, {v_ax, v_ay, (v_ar * v_ae), v_plate});
            if(V(v_ae > V(0.5))){
                if(V(v_Pm[L"who"_k] == L"person"_v)){
                    v_g.invoke(L"c"_k, {v_ax, (v_ay - (v_ar * V(0.2))), (v_ar * V(0.3)), v_pin, V(0.85)});
                    v_g.invoke(L"rr"_k, {(v_ax - (v_ar * V(0.52))), (v_ay + (v_ar * V(0.24))), (v_ar * V(1.04)), (v_ar * V(0.56)), (v_ar * V(0.3)), v_pin, V(0.85)});
                }else{
                    if(V(v_Pm[L"who"_k] == L"heart"_v)){
                        V v_u = (v_ar * V(0.3));
                        v_g.invoke(L"c"_k, {(v_ax - (v_u * V(0.62))), (v_ay - (v_u * V(0.3))), (v_u * V(0.75)), v_ac});
                        v_g.invoke(L"c"_k, {(v_ax + (v_u * V(0.62))), (v_ay - (v_u * V(0.3))), (v_u * V(0.75)), v_ac});
                        v_g.invoke(L"p"_k, {list({list({(v_ax - (v_u * V(1.3))), (v_ay + (v_u * V(0.08)))}), list({(v_ax + (v_u * V(1.3))), (v_ay + (v_u * V(0.08)))}), list({v_ax, (v_ay + (v_u * V(1.5)))})}), v_ac});
                    }else{
                        v_g.invoke(L"t"_k, {L"?"_v, v_ax, v_ay, record({{L"color"_k, v_pin}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ar * V(1.1))}, {L"track"_k, V(0)}, {L"font"_k, v_bodyF({v_env})}})});
                    }
                }
            }
            V v_tx = (v_port ? (v_W / V(2)) : (v_W * (v_Pm[L"flip"_k] ? V(0.35) : V(0.65))));
            V v_tw = (v_port ? (v_W * V(0.86)) : (v_W * V(0.52)));
            V v_ty = (v_port ? (v_H * V(0.5)) : (v_H * V(0.42)));
            V v_thh = (v_port ? (v_H * V(0.28)) : (v_H * V(0.36)));
            v_g.invoke(L"t"_k, {(L"INCOMING CALL"_v + L"."_v.invoke(L"repeat"_k, {(V(((v_env[L"step"_k] % V(4)) >> V(0)) > V(2)) ? V(3) : (v_env[L"step"_k] % V(4)))})), v_tx, ((v_ty - (v_thh / V(2))) - (v_ls * V(2))), record({{L"color"_k, v_ac}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ls * V(1.1))}, {L"track"_k, V(0.3)}, {L"alpha"_k, v_inC({v_env, V(0.3), V(0.2)})}})});
            V v_br = (v_M * V(0.058));
            V v_by = (v_port ? (v_H * V(0.84)) : (v_H * V(0.8)));
            V v_bdx = (v_port ? (v_W * V(0.24)) : minimum({(v_tw * V(0.3)), (v_M * V(0.24))}));
            list({list({(-V(1)), v_ac2, V(0)}), list({V(1), v_ac, V(1)})}).invoke(L"forEach"_k, {formula([&](Arguments args115) mutable -> V {
                V item116 = args115[0];
                V v_s = item116[0u];
                V v_c = item116[1u];
                V v_ok = item116[2u];
                V v_be = v_inB({v_env, V(0.4), (V(0.25) + (v_ok * V(0.08))), V(1.6)});
                V v_bx = (v_tx + (v_s * v_bdx));
                V v_wob = (v_ok ? (V(1) + (V(0.05) * V(std::sin(((v_env[L"ltb"_k] * V(9))).number())))) : V(1));
                V v_on = v_onCol({v_sc, v_c});
                if(V(v_be <= V(0))){
                    return V{};
                }
                v_pose({v_env, v_bx, v_by, record({{L"s"_k, (v_be * v_wob)}, {L"rot"_k, (v_ok ? ((V(std::sin(((v_env[L"ltb"_k] * V(18))).number())) * V(5)) * root[L"smooth"_k]({V(0.2), V(0), (((((v_env[L"ltb"_k] * V(0.9)) % V(1)) + V(1)) % V(1)) - V(0.5))})) : V(0))}}), formula([=](Arguments ) mutable -> V {
                    v_g.invoke(L"c"_k, {v_bx, v_by, v_br, v_c});
                    if(v_ok){
                        v_g.invoke(L"arc"_k, {v_bx, (v_by - (v_br * V(0.3))), (v_br * V(0.52)), V(35), V(145), v_on, (v_br * V(0.24))});
                        v_g.invoke(L"c"_k, {(v_bx - (v_br * V(0.44))), v_by, (v_br * V(0.15)), v_on});
                        v_g.invoke(L"c"_k, {(v_bx + (v_br * V(0.44))), v_by, (v_br * V(0.15)), v_on});
                    }else{
                        v_g.invoke(L"l"_k, {(v_bx - (v_br * V(0.32))), (v_by - (v_br * V(0.32))), (v_bx + (v_br * V(0.32))), (v_by + (v_br * V(0.32))), v_on, (v_br * V(0.16))});
                        v_g.invoke(L"l"_k, {(v_bx - (v_br * V(0.32))), (v_by + (v_br * V(0.32))), (v_bx + (v_br * V(0.32))), (v_by - (v_br * V(0.32))), v_on, (v_br * V(0.16))});
                    }
                    return {};
                })});
                return {};
            })});
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                V v_k = (V(((v_env[L"step"_k] + v_i) % V(3)) == V(0)) ? V(1) : V(0.35));
                v_g.invoke(L"pl"_k, {list({list({((v_tx - (v_br * V(0.5))) + ((v_i * v_br) * V(0.4))), (v_by - (v_br * V(0.22)))}), list({((v_tx - (v_br * V(0.3))) + ((v_i * v_br) * V(0.4))), v_by}), list({((v_tx - (v_br * V(0.5))) + ((v_i * v_br) * V(0.4))), (v_by + (v_br * V(0.22)))})}), v_sc[L"sub"_k], (v_lw * V(2)), (v_k * root[L"clamp"_k]({((v_lt - V(0.4)) / V(0.2))}))});
            }
            v_g.invoke(L"t"_k, {v_mmss({([&](V t)->V{return bool(t) ? t : V(0);})(v_cut[L"start"_k])}), v_tx, ((v_ty + (v_thh / V(2))) + (v_ls * V(1.6))), record({{L"color"_k, v_sc[L"sub"_k]}, {L"align"_k, L"center"_v}, {L"size"_k, v_ls}, {L"alpha"_k, v_inC({v_env, V(0.3), V(0.3)})}})});
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_tx, v_ty, v_tw, v_thh, v_sc[L"fg"_k], V(nullptr), (v_port ? V(4) : V(3)), (v_M * V(0.24))});
        })}
    })});
    v_reg({L"xcGauge"_v, record({
        {L"name"_k, L"速度計"_v},
        {L"en"_k, L"Speed Gauge"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"ae"_k, L"circle"_v},
        {L"w"_k, V(1)},
        {L"emph"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args118) mutable -> V {
            V v_n = args118[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args119) mutable -> V {
            V v_rng = args119[0];
            V v_cut = args119[1];
            V v_st = args119[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"v"_k, v_rng.invoke(L"range"_k, {V(0.55), V(0.98)})}, {L"unit"_k, v_rng.invoke(L"pick"_k, {list({L"km/h"_v, L"rpm"_v, L"bpm"_v})})}, {L"max"_k, v_rng.invoke(L"pick"_k, {list({V(180), V(240), V(320)})})}, {L"seg"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"render"_k, formula([=](Arguments args120) mutable -> V {
            V v_env = args120[0];
            V item121 = v_base({v_env});
            V v_W = item121[L"W"_k];
            V v_H = item121[L"H"_k];
            V v_sc = item121[L"sc"_k];
            V v_cut = item121[L"cut"_k];
            V v_Pm = item121[L"Pm"_k];
            V v_lt = item121[L"lt"_k];
            V v_M = item121[L"M"_k];
            V v_port = item121[L"port"_k];
            V v_txt = item121[L"txt"_k];
            V v_out = item121[L"out"_k];
            V v_lw = item121[L"lw"_k];
            V v_ls = item121[L"ls"_k];
            V v_cx = (v_W / V(2));
            V v_cy = (v_H * V(0.5));
            V v_Rr = (v_M * V(0.39));
            V v_A0 = V(135);
            V v_SW = V(270);
            V v_ac = v_accOn({v_sc, v_sc[L"bg"_k]});
            V v_ac2 = v_acc2On({v_sc, v_sc[L"bg"_k]});
            V v_faint = v_dimOf({v_sc});
            V v_e = v_inE({v_env, V(0.6)});
            V v_g = v_G({v_env, v_out});
            V v_th = (v_M * V(0.03));
            V v_wind = root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.75))});
            V v_v = root[L"clamp"_k]({((v_Pm[L"v"_k] * (V(v_wind >= V(1)) ? V(1) : v_E[L"outBack"_k]({v_wind, V(1.2)}))) + (V(v_wind >= V(1)) ? ((root[L"noise1"_k]({(v_env[L"ltb"_k] * V(3)), v_cut[L"seed"_k]}) * V(0.025)) * v_env[L"fx"_k][L"motion"_k]) : V(0))), V(0), V(1)});
            v_g.invoke(L"arc"_k, {v_cx, v_cy, v_Rr, v_A0, (v_A0 + (v_SW * v_e)), v_faint, v_th});
            v_g.invoke(L"arc"_k, {v_cx, v_cy, (v_Rr + (v_th * V(0.95))), (v_A0 + (v_SW * V(0.8))), (v_A0 + (v_SW * maximum({V(0.8), v_e}))), v_ac2, (v_th * V(0.25))});
            V v_nT = V(36);
            for(V v_i = V(0); V(v_i <= v_nT); (v_i++)){
                verifyBudget();
                if(V((v_i / v_nT) > v_e)){
                    break;
                }
                V v_a = ((v_A0 + ((v_SW * v_i) / v_nT)) * root[L"DEG"_k]);
                V v_major = V((v_i % V(4)) == V(0));
                V v_r0 = (v_Rr + (v_th * V(0.75)));
                V v_r1 = (v_r0 + (v_th * (v_major ? V(0.9) : V(0.45))));
                v_g.invoke(L"l"_k, {(v_cx + (V(std::cos((v_a).number())) * v_r0)), (v_cy + (V(std::sin((v_a).number())) * v_r0)), (v_cx + (V(std::cos((v_a).number())) * v_r1)), (v_cy + (V(std::sin((v_a).number())) * v_r1)), (V((v_i / v_nT) >= V(0.8)) ? v_ac2 : v_sc[L"sub"_k]), (v_lw * (v_major ? V(2.5) : V(1.3))), (v_major ? V(1) : V(0.7))});
            }
            if(v_Pm[L"seg"_k]){
                V v_ns = V(27);
                for(V v_i = V(0); V(v_i < round((v_v * v_ns))); (v_i++)){
                    verifyBudget();
                    v_g.invoke(L"arc"_k, {v_cx, v_cy, v_Rr, ((v_A0 + ((v_SW * v_i) / v_ns)) + V(0.8)), ((v_A0 + ((v_SW * (v_i + V(1))) / v_ns)) - V(0.8)), (V((v_i / v_ns) >= V(0.8)) ? v_ac2 : v_ac), v_th});
                }
            }else{
                v_g.invoke(L"arc"_k, {v_cx, v_cy, v_Rr, v_A0, (v_A0 + (v_SW * v_v)), v_ac, v_th});
            }
            V v_ma = ((v_A0 + (v_SW * v_v)) * root[L"DEG"_k]);
            V v_mr = (v_Rr - (v_th * V(0.75)));
            V v_ux = V(std::cos((v_ma).number()));
            V v_uy = V(std::sin((v_ma).number()));
            if(V(v_lt > V(0.1))){
                v_g.invoke(L"p"_k, {list({list({(v_cx + (v_ux * (v_mr + (v_th * V(0.2))))), (v_cy + (v_uy * (v_mr + (v_th * V(0.2)))))}), list({((v_cx + (v_ux * (v_mr - (v_th * V(0.9))))) - ((v_uy * v_th) * V(0.5))), ((v_cy + (v_uy * (v_mr - (v_th * V(0.9))))) + ((v_ux * v_th) * V(0.5)))}), list({((v_cx + (v_ux * (v_mr - (v_th * V(0.9))))) + ((v_uy * v_th) * V(0.5))), ((v_cy + (v_uy * (v_mr - (v_th * V(0.9))))) - ((v_ux * v_th) * V(0.5)))})}), v_sc[L"fg"_k]});
            }
            V v_la = v_inC({v_env, V(0.3), V(0.2)});
            v_g.invoke(L"t"_k, {string(round((v_v * v_Pm[L"max"_k]))).invoke(L"padStart"_k, {V(3), L"0"_v}), v_cx, (v_cy + (v_Rr * V(0.74))), record({{L"color"_k, v_sc[L"fg"_k]}, {L"align"_k, L"center"_v}, {L"size"_k, (v_Rr * V(0.17))}, {L"track"_k, V(0.08)}, {L"alpha"_k, v_la}})});
            v_g.invoke(L"t"_k, {v_Pm[L"unit"_k], v_cx, (v_cy + (v_Rr * V(0.93))), record({{L"color"_k, v_sc[L"sub"_k]}, {L"align"_k, L"center"_v}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}, {L"alpha"_k, v_la}})});
            v_g.invoke(L"t"_k, {L"0"_v, (v_cx - (v_Rr * V(0.52))), (v_cy + (v_Rr * V(0.62))), record({{L"color"_k, v_sc[L"sub"_k]}, {L"align"_k, L"center"_v}, {L"size"_k, v_ls}, {L"alpha"_k, v_la}})});
            v_g.invoke(L"t"_k, {string(v_Pm[L"max"_k]), (v_cx + (v_Rr * V(0.52))), (v_cy + (v_Rr * V(0.62))), record({{L"color"_k, v_ac2}, {L"align"_k, L"center"_v}, {L"size"_k, v_ls}, {L"alpha"_k, v_la}})});
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, (v_cy - (v_Rr * V(0.08))), (v_Rr * V(1.42)), (v_Rr * V(0.86)), v_sc[L"fg"_k], V(nullptr), V(3), (v_Rr * V(0.5))});
        })}
    })});
    v_reg({L"xcSheet"_v, record({
        {L"name"_k, L"表計算"_v},
        {L"en"_k, L"Spreadsheet Cell"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(0.9)},
        {L"busy"_k, V(true)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args122) mutable -> V {
            V v_rng = args122[0];
            V v_cut = args122[1];
            V v_st = args122[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"sh"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}, {L"sv"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}, {L"fill"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"data"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.45)})}});
        })},
        {L"render"_k, formula([=](Arguments args123) mutable -> V {
            V v_env = args123[0];
            V item124 = v_base({v_env});
            V v_W = item124[L"W"_k];
            V v_H = item124[L"H"_k];
            V v_sc = item124[L"sc"_k];
            V v_cut = item124[L"cut"_k];
            V v_Pm = item124[L"Pm"_k];
            V v_lt = item124[L"lt"_k];
            V v_M = item124[L"M"_k];
            V v_port = item124[L"port"_k];
            V v_txt = item124[L"txt"_k];
            V v_out = item124[L"out"_k];
            V v_lw = item124[L"lw"_k];
            V v_ls = item124[L"ls"_k];
            V v_hw = (v_M * V(0.06));
            V v_hh = (v_M * V(0.048));
            V v_fbh = (v_M * V(0.075));
            V v_nC = (v_port ? V(4) : V(6));
            V v_nR = (v_port ? V(11) : V(7));
            V v_cw = ((v_W - v_hw) / v_nC);
            V v_rh = (((v_H - v_fbh) - v_hh) / v_nR);
            V v_gy = (v_fbh + v_hh);
            V v_grid = v_dimOf({v_sc});
            V v_head = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.09)});
            V v_ac = v_accOn({v_sc, v_sc[L"bg"_k]});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.25)}) * v_out)});
            V v_mono = v_monoF({v_env});
            V v_e = v_inE({v_env, V(0.6)});
            V v_c0 = (v_port ? V(0) : V(1));
            V v_c1 = (v_port ? (v_nC - V(1)) : V(4));
            V v_r0 = (v_port ? (V(3) + v_Pm[L"sv"_k]) : (V(1) + v_Pm[L"sv"_k]));
            V v_r1 = (v_port ? (v_r0 + V(4)) : (v_r0 + V(3)));
            v_g.invoke(L"r"_k, {V(0), v_fbh, v_W, v_hh, v_head});
            v_g.invoke(L"r"_k, {V(0), v_gy, v_hw, (v_H - v_gy), v_head});
            v_g.invoke(L"r"_k, {(v_hw + (v_c0 * v_cw)), v_fbh, (((v_c1 - v_c0) + V(1)) * v_cw), v_hh, v_ac, V(0.3)});
            v_g.invoke(L"r"_k, {V(0), (v_gy + (v_r0 * v_rh)), v_hw, (((v_r1 - v_r0) + V(1)) * v_rh), v_ac, V(0.3)});
            for(V v_c = V(0); V(v_c <= v_nC); (v_c++)){
                verifyBudget();
                V v_x = (v_hw + (v_c * v_cw));
                v_g.invoke(L"l"_k, {v_x, v_fbh, v_x, (v_fbh + ((v_H - v_fbh) * v_inE({v_env, V(0.6), (v_c * V(0.03))}))), v_grid, v_lw});
                if(V(v_c < v_nC)){
                    v_g.invoke(L"t"_k, {fromCode((V(65) + v_c)), (v_x + (v_cw / V(2))), (v_fbh + (v_hh / V(2))), record({{L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"sub"_k]}, {L"size"_k, v_ls}})});
                }
            }
            for(V v_r = V(0); V(v_r <= v_nR); (v_r++)){
                verifyBudget();
                V v_y = (v_gy + (v_r * v_rh));
                v_g.invoke(L"l"_k, {V(0), v_y, (v_W * v_inE({v_env, V(0.6), (v_r * V(0.03))})), v_y, v_grid, v_lw});
                if(V(v_r < v_nR)){
                    v_g.invoke(L"t"_k, {string((v_r + V(1))), (v_hw / V(2)), (v_y + (v_rh / V(2))), record({{L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"sub"_k]}, {L"size"_k, (v_ls * V(0.9))}, {L"track"_k, V(0)}})});
                }
            }
            for(V v_c = V(0); V(v_c < v_nC); (v_c++)){
                verifyBudget();
                for(V v_r = V(0); V(v_r < v_nR); (v_r++)){
                    verifyBudget();
                    if(([&](V t)->V{return bool(t) ? V(v_r <= v_r1) : t;})(([&](V t)->V{return bool(t) ? V(v_r >= v_r0) : t;})(([&](V t)->V{return bool(t) ? V(v_c <= v_c1) : t;})(V(v_c >= v_c0))))){
                        continue;
                    }
                    if(V(root[L"r"_k]({v_cut[L"seed"_k], v_c, v_r, V(5)}) > v_Pm[L"data"_k])){
                        continue;
                    }
                    V v_a = v_inC({v_env, V(0.3), (V(0.15) + ((v_c + v_r) * V(0.03)))});
                    V v_num = V(root[L"r"_k]({v_cut[L"seed"_k], v_c, v_r, V(6)}) < V(0.5));
                    if(v_num){
                        v_g.invoke(L"t"_k, {string(((root[L"h"_k]({v_cut[L"seed"_k], v_c, v_r, V(8)}) % V(9000)) + V(100))), (v_hw + ((v_c + V(0.92)) * v_cw)), (v_gy + ((v_r + V(0.5)) * v_rh)), record({{L"align"_k, L"right"_v}, {L"color"_k, v_sc[L"sub"_k]}, {L"size"_k, minimum({v_ls, (v_rh * V(0.3))})}, {L"alpha"_k, (v_a * V(0.8))}, {L"track"_k, V(0.02)}})});
                    }else{
                        v_g.invoke(L"r"_k, {(v_hw + ((v_c + V(0.08)) * v_cw)), ((v_gy + ((v_r + V(0.5)) * v_rh)) - (v_rh * V(0.07))), ((v_cw * (V(0.3) + (V(0.5) * root[L"r"_k]({v_cut[L"seed"_k], v_c, v_r, V(7)})))) * v_a), (v_rh * V(0.14)), v_grid, V(1.5)});
                    }
                }
            }
            v_g.invoke(L"l"_k, {V(0), v_fbh, v_W, v_fbh, v_grid, (v_lw * V(1.5))});
            v_g.invoke(L"rs"_k, {(v_M * V(0.015)), (v_fbh * V(0.2)), (v_M * V(0.1)), (v_fbh * V(0.6)), V(0), v_grid, (v_lw * V(1.5))});
            v_g.invoke(L"t"_k, {(L""_v + string(fromCode((V(65) + v_c0))) + string((v_r0 + V(1)))), (v_M * V(0.065)), (v_fbh / V(2)), record({{L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"size"_k, v_ls}})});
            v_g.invoke(L"t"_k, {L"fx"_v, (v_M * V(0.145)), (v_fbh / V(2)), record({{L"color"_k, v_sc[L"sub"_k]}, {L"size"_k, (v_ls * V(1.1))}, {L"track"_k, V(0)}})});
            V v_ft = flatten({v_short({v_txt.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}), (v_port ? V(12) : V(30))})});
            V v_nf = V(std::floor(((root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.5))}) * v_ft[L"length"_k])).number()));
            v_g.invoke(L"t"_k, {(L"="_v + v_ft.invoke(L"slice"_k, {V(0), v_nf}).invoke(L"join"_k, {L""_v})), (v_M * V(0.2)), (v_fbh / V(2)), record({{L"color"_k, v_sc[L"fg"_k]}, {L"size"_k, (v_ls * V(1.15))}, {L"font"_k, v_bodyF({v_env})}, {L"track"_k, V(0.04)}})});
            V v_sx = (v_hw + (v_c0 * v_cw));
            V v_sy = (v_gy + (v_r0 * v_rh));
            V v_sw = (((v_c1 - v_c0) + V(1)) * v_cw);
            V v_shh = (((v_r1 - v_r0) + V(1)) * v_rh);
            V v_bl = (v_M * V(0.006));
            V v_ins = (v_port ? v_bl : V(0));
            v_g.invoke(L"r"_k, {(v_sx + v_lw), (v_sy + v_lw), (v_sw - (v_lw * V(2))), (v_shh - (v_lw * V(2))), (v_Pm[L"fill"_k] ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], V(0.14)}) : v_sc[L"bg"_k])});
            if(V(v_out > V(0))){
                v_env.invoke(L"polyPartial"_k, {list({list({(v_sx + v_ins), v_sy}), list({((v_sx + v_sw) - v_ins), v_sy}), list({((v_sx + v_sw) - v_ins), (v_sy + v_shh)}), list({(v_sx + v_ins), (v_sy + v_shh)}), list({(v_sx + v_ins), (v_sy - (v_bl / V(2)))})}), v_inE({v_env, V(0.6), V(0.1)}), v_ac, v_bl, v_out, V(false)});
            }
            V v_he = v_inB({v_env, V(0.3), V(0.55), V(1.6)});
            v_g.invoke(L"r"_k, {(((v_sx + v_sw) - v_ins) - ((v_bl * V(2)) * v_he)), ((v_sy + v_shh) - ((v_bl * V(2)) * v_he)), ((v_bl * V(4)) * v_he), ((v_bl * V(4)) * v_he), v_ac});
            v_g.invoke(L"rs"_k, {(((v_sx + v_sw) - v_ins) - ((v_bl * V(2)) * v_he)), ((v_sy + v_shh) - ((v_bl * V(2)) * v_he)), ((v_bl * V(4)) * v_he), ((v_bl * V(4)) * v_he), V(0), v_sc[L"bg"_k], (v_lw * V(1.5))});
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_sx + (v_sw / V(2))), (v_sy + (v_shh / V(2))), minimum({(v_sw * V(0.88)), (v_W * V(0.86))}), (v_shh * V(0.8)), v_sc[L"fg"_k], V(nullptr), (v_port ? V(4) : V(3)), (v_shh * V(0.5))});
        })}
    })});
    v_reg({L"xcChipCard"_v, record({
        {L"name"_k, L"ICカード"_v},
        {L"en"_k, L"Chip Card"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"pill"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args125) mutable -> V {
            V v_rng = args125[0];
            V v_cut = args125[1];
            V v_st = args125[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"paper"_v})})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({(-V(4)), V(0), V(3), V(0)})})}, {L"band"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"last"_k, v_rng.invoke(L"int"_k, {V(1000), V(9999)})}});
        })},
        {L"render"_k, formula([=](Arguments args126) mutable -> V {
            V v_env = args126[0];
            V item127 = v_base({v_env});
            V v_W = item127[L"W"_k];
            V v_H = item127[L"H"_k];
            V v_sc = item127[L"sc"_k];
            V v_cut = item127[L"cut"_k];
            V v_Pm = item127[L"Pm"_k];
            V v_lt = item127[L"lt"_k];
            V v_M = item127[L"M"_k];
            V v_port = item127[L"port"_k];
            V v_txt = item127[L"txt"_k];
            V v_out = item127[L"out"_k];
            V v_lw = item127[L"lw"_k];
            V v_ls = item127[L"ls"_k];
            V item128 = (v_port ? v_boxIn({v_W, v_H, V(0.66), V(0.82), V(0.8)}) : v_boxIn({v_W, v_H, V(1.586), V(0.84), V(0.8)}));
            V v_cw = item128[0u];
            V v_ch = item128[1u];
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_m = minimum({v_cw, v_ch});
            V v_card = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_ink = v_onCol({v_sc, v_card});
            V v_ac = v_accOn({v_sc, v_card});
            V v_faint = root[L"mix"_k]({v_card, v_ink, V(0.18)});
            V v_e = v_inB({v_env, V(0.5), V(0), V(1.2)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.15)}) * v_out)});
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"sx"_k, maximum({V(0.02), v_e})}, {L"rot"_k, v_Pm[L"tilt"_k]}, {L"dy"_k, (((V(1) - root[L"clamp"_k]({v_e})) * v_M) * V(0.03))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"rr"_k, {(v_x0 + (v_M * V(0.012))), (v_y0 + (v_M * V(0.016))), v_cw, v_ch, (v_m * V(0.06)), v_sc[L"dim"_k], V(0.6)});
                v_g.invoke(L"rr"_k, {v_x0, v_y0, v_cw, v_ch, (v_m * V(0.06)), v_card});
                if(v_Pm[L"band"_k]){
                    v_g.invoke(L"r"_k, {v_x0, (v_y0 + (v_ch * (v_port ? V(0.26) : V(0.3)))), (v_cw * v_inE({v_env, V(0.6), V(0.15)})), (v_ch * (v_port ? V(0.48) : V(0.44))), v_faint});
                }
                V v_cs = (v_m * V(0.17));
                V v_cxp = (v_x0 + (v_cw * V(0.08)));
                V v_cyp = (v_y0 + (v_ch * (v_port ? V(0.08) : V(0.1))));
                V v_chh = (v_cs * V(0.76));
                v_g.invoke(L"rr"_k, {v_cxp, v_cyp, v_cs, v_chh, (v_cs * V(0.14)), v_ac});
                V v_cl = root[L"mix"_k]({v_ac, v_onCol({v_sc, v_ac}), V(0.6)});
                v_g.invoke(L"l"_k, {(v_cxp + (v_cs * V(0.34))), v_cyp, (v_cxp + (v_cs * V(0.34))), (v_cyp + v_chh), v_cl, (v_lw * V(1.3))});
                v_g.invoke(L"l"_k, {(v_cxp + (v_cs * V(0.66))), v_cyp, (v_cxp + (v_cs * V(0.66))), (v_cyp + v_chh), v_cl, (v_lw * V(1.3))});
                v_g.invoke(L"l"_k, {v_cxp, (v_cyp + (v_chh * V(0.5))), (v_cxp + (v_cs * V(0.34))), (v_cyp + (v_chh * V(0.5))), v_cl, (v_lw * V(1.3))});
                v_g.invoke(L"l"_k, {(v_cxp + (v_cs * V(0.66))), (v_cyp + (v_chh * V(0.5))), (v_cxp + v_cs), (v_cyp + (v_chh * V(0.5))), v_cl, (v_lw * V(1.3))});
                for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                    verifyBudget();
                    v_g.invoke(L"arc"_k, {(v_cxp + (v_cs * V(1.25))), (v_cyp + (v_chh / V(2))), (v_cs * (V(0.16) + (v_i * V(0.13)))), (-V(42)), V(42), v_ink, (v_lw * V(2.4)), (V((((v_env[L"step"_k] + V(3)) - v_i) % V(4)) < V(3)) ? V(0.9) : V(0.3))});
                }
                v_g.invoke(L"t"_k, {(L"VALID "_v + string(v_pad2({(V(1) + (root[L"h"_k]({v_cut[L"seed"_k], V(3)}) % V(12)))})) + L"/"_v + string((V(26) + (root[L"h"_k]({v_cut[L"seed"_k], V(4)}) % V(5))))), (v_x0 + (v_cw * V(0.92))), (v_cyp + (v_chh / V(2))), record({{L"color"_k, v_ink}, {L"align"_k, L"right"_v}, {L"size"_k, (v_ls * V(0.95))}, {L"alpha"_k, V(0.8)}})});
                V v_ny = (v_y0 + (v_ch * (v_port ? V(0.86) : V(0.83))));
                V v_nx = (v_x0 + (v_cw * V(0.08)));
                V v_nw = (v_cw * (v_port ? V(0.84) : V(0.6)));
                V v_dr = minimum({(v_nw * V(0.016)), (v_m * V(0.014))});
                for(V v_k = V(0); V(v_k < V(12)); (v_k++)){
                    verifyBudget();
                    if(V(v_lt < (V(0.25) + (v_k * V(0.03))))){
                        break;
                    }
                    v_g.invoke(L"c"_k, {((v_nx + (((V(std::floor(((v_k / V(4))).number())) * V(0.26)) + ((v_k % V(4)) * V(0.05))) * v_nw)) + v_dr), v_ny, v_dr, v_ink});
                }
                v_g.invoke(L"t"_k, {string(v_Pm[L"last"_k]), (v_nx + (v_nw * V(0.78))), v_ny, record({{L"color"_k, v_ink}, {L"size"_k, (v_dr * V(3.4))}, {L"track"_k, V(0.14)}, {L"alpha"_k, root[L"clamp"_k]({((v_lt - V(0.6)) / V(0.15))})}})});
                V v_lr = (v_m * V(0.055));
                V v_lx = ((v_x0 + (v_cw * V(0.92))) - (v_lr * V(1.6)));
                if(V(!v_port)){
                    v_g.invoke(L"c"_k, {v_lx, (v_ny - (v_lr * V(0.1))), v_lr, v_ac, V(0.9)});
                    v_g.invoke(L"c"_k, {(v_lx + (v_lr * V(1.1))), (v_ny - (v_lr * V(0.1))), v_lr, v_ink, V(0.55)});
                }
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_y0 + (v_ch * (v_port ? V(0.5) : V(0.52)))), (v_cw * V(0.84)), (v_ch * (v_port ? V(0.42) : V(0.36))), v_ink, V(nullptr), (v_port ? V(4) : V(2)), (v_ch * (v_port ? V(0.2) : V(0.3)))});
            })});
        })}
    })});
    v_reg({L"xcPaperCup"_v, record({
        {L"name"_k, L"紙コップ"_v},
        {L"en"_k, L"Paper Cup"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"emotional"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args130) mutable -> V {
            V v_n = args130[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args131) mutable -> V {
            V v_rng = args131[0];
            V v_cut = args131[1];
            V v_st = args131[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v, L"serif"_v})})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v})})}, {L"steam"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"ring"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args132) mutable -> V {
            V v_env = args132[0];
            V item133 = v_base({v_env});
            V v_W = item133[L"W"_k];
            V v_H = item133[L"H"_k];
            V v_sc = item133[L"sc"_k];
            V v_cut = item133[L"cut"_k];
            V v_Pm = item133[L"Pm"_k];
            V v_lt = item133[L"lt"_k];
            V v_M = item133[L"M"_k];
            V v_port = item133[L"port"_k];
            V v_txt = item133[L"txt"_k];
            V v_out = item133[L"out"_k];
            V v_lw = item133[L"lw"_k];
            V v_ls = item133[L"ls"_k];
            V v_chh = (v_H * (v_port ? V(0.56) : V(0.7)));
            V v_tw = minimum({(v_W * V(0.8)), (v_chh * (v_port ? V(1.1) : V(1.02)))});
            V v_bwd = (v_tw * V(0.74));
            V v_cx = (v_W / V(2));
            V v_y0 = (v_H * (v_port ? V(0.26) : V(0.2)));
            V v_y1 = (v_y0 + v_chh);
            V v_paper = v_paperOf({v_sc});
            V v_pin = v_onCol({v_sc, v_paper});
            V v_sl = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            if(V(root[L"contrast"_k]({v_sl, v_paper}) < V(1.5))){
                (v_sl = root[L"mix"_k]({v_paper, v_pin, V(0.85)}));
            }
            V v_ink = v_onCol({v_sc, v_sl});
            V v_lid = root[L"mix"_k]({v_paper, v_pin, V(0.2)});
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_wAt = formula([=](Arguments args134) mutable -> V {
                V v_f = args134[0];
                return (v_tw + ((v_bwd - v_tw) * v_f));
            });
            return v_pose({v_env, v_cx, v_y1, record({{L"dy"_k, (((V(1) - v_e) * v_H) * V(0.07))}, {L"sy"_k, (V(0.9) + (V(0.1) * v_e))}}), formula([=](Arguments ) mutable -> V {
                for(V v_i = V(0); V(v_i < v_Pm[L"steam"_k]); (v_i++)){
                    verifyBudget();
                    V v_sx = (v_cx + (((v_i - ((v_Pm[L"steam"_k] - V(1)) / V(2))) * v_tw) * V(0.2)));
                    V v_pts = list({});
                    V v_se = v_inE({v_env, V(0.8), (V(0.3) + (v_i * V(0.1)))});
                    for(V v_k = V(0); V(v_k <= V(12)); (v_k++)){
                        verifyBudget();
                        V v_f = (v_k / V(12));
                        v_pts.invoke(L"push"_k, {list({(v_sx + (((V(std::sin(((((v_f * V(5)) - (v_env[L"ltb"_k] * V(2.2))) + (v_i * V(1.7)))).number())) * v_tw) * V(0.025)) * (V(0.3) + v_f))), ((v_y0 - (v_chh * V(0.1))) - (((v_f * v_chh) * V(0.2)) * v_se))})});
                    }
                    v_g.invoke(L"pl"_k, {v_pts, v_sc[L"sub"_k], (v_lw * V(3)), (V(0.6) * v_se)});
                }
                v_g.invoke(L"p"_k, {list({list({(v_cx - (v_tw / V(2))), v_y0}), list({(v_cx + (v_tw / V(2))), v_y0}), list({(v_cx + (v_bwd / V(2))), v_y1}), list({(v_cx - (v_bwd / V(2))), v_y1})}), v_paper});
                V v_f0 = V(0.2);
                V v_f1 = V(0.82);
                V v_ys0 = (v_y0 + (v_chh * v_f0));
                V v_ys1 = (v_y0 + (v_chh * v_f1));
                V v_w0 = (v_wAt({v_f0}) * V(1.03));
                V v_w1 = (v_wAt({v_f1}) * V(1.03));
                V v_se2 = v_inE({v_env, V(0.5), V(0.12)});
                v_g.invoke(L"p"_k, {list({list({(v_cx - (v_w0 / V(2))), v_ys0}), list({((v_cx - (v_w0 / V(2))) + (v_w0 * v_se2)), v_ys0}), list({((v_cx - (v_w1 / V(2))) + (v_w1 * v_se2)), v_ys1}), list({(v_cx - (v_w1 / V(2))), v_ys1})}), v_sl});
                if(v_Pm[L"ring"_k]){
                    V sourceentry136 = list({V(0.06), V(0.94)});
                    for(V entry136 : sourceentry136.each()){
                        verifyBudget();
                        V v_f = entry136;
                        V v_yy = (v_ys0 + ((v_ys1 - v_ys0) * v_f));
                        V v_ww = ((v_w0 + ((v_w1 - v_w0) * v_f)) * v_se2);
                        v_g.invoke(L"l"_k, {(v_cx - (v_ww / V(2))), v_yy, (v_cx + (v_ww / V(2))), v_yy, v_ink, (v_lw * V(1.5)), V(0.5)});
                    }
                }
                v_g.invoke(L"rr"_k, {(v_cx - (v_tw * V(0.54))), (v_y0 - (v_chh * V(0.055))), (v_tw * V(1.08)), (v_chh * V(0.075)), (v_chh * V(0.025)), v_lid});
                v_g.invoke(L"rr"_k, {(v_cx - (v_tw * V(0.45))), (v_y0 - (v_chh * V(0.095))), (v_tw * V(0.9)), (v_chh * V(0.055)), (v_chh * V(0.02)), v_lid});
                v_g.invoke(L"rr"_k, {(v_cx + (v_tw * V(0.2))), (v_y0 - (v_chh * V(0.082))), (v_tw * V(0.1)), (v_chh * V(0.018)), (v_chh * V(0.009)), v_pin, V(0.6)});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, ((v_ys0 + v_ys1) / V(2)), (v_w1 * V(0.84)), ((v_ys1 - v_ys0) * (v_Pm[L"ring"_k] ? V(0.72) : V(0.8))), v_ink, V(nullptr), V(4), (v_chh * V(0.3))});
            })});
        })}
    })});
    v_reg({L"xcTshirt"_v, record({
        {L"name"_k, L"Tシャツ"_v},
        {L"en"_k, L"T-Shirt Print"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args137) mutable -> V {
            V v_rng = args137[0];
            V v_cut = args137[1];
            V v_st = args137[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"paper"_v, L"ink"_v, L"accent"_v})})}, {L"neck"_k, v_rng.invoke(L"pick"_k, {list({L"round"_v, L"v"_v})})}, {L"stripe"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"hang"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args138) mutable -> V {
            V v_env = args138[0];
            V item139 = v_base({v_env});
            V v_W = item139[L"W"_k];
            V v_H = item139[L"H"_k];
            V v_sc = item139[L"sc"_k];
            V v_cut = item139[L"cut"_k];
            V v_Pm = item139[L"Pm"_k];
            V v_lt = item139[L"lt"_k];
            V v_M = item139[L"M"_k];
            V v_port = item139[L"port"_k];
            V v_txt = item139[L"txt"_k];
            V v_out = item139[L"out"_k];
            V v_lw = item139[L"lw"_k];
            V v_ls = item139[L"ls"_k];
            V item140 = v_boxIn({v_W, v_H, V(1.18), V(0.92), V(0.8)});
            V v_sw = item140[0u];
            V v_sh = item140[1u];
            V v_cx = (v_W / V(2));
            V v_y0 = (((v_H - v_sh) / V(2)) + (v_Pm[L"hang"_k] ? (v_sh * V(0.03)) : V(0)));
            V v_shirt = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_ink = v_onCol({v_sc, v_shirt});
            V v_ac = v_accOn({v_sc, v_shirt});
            V v_rib = root[L"mix"_k]({v_shirt, v_ink, V(0.25)});
            V v_k = root[L"clamp"_k]({(v_lt / V(0.9))});
            V v_e = v_inE({v_env, V(0.45)});
            V v_swing = (((V(std::sin(((v_k * V(9))).number())) * (V(1) - v_k)) * (V(1) - v_k)) * V(9));
            V v_g = v_G({v_env, (v_inC({v_env, V(0.15)}) * v_out)});
            V v_X = formula([=](Arguments args141) mutable -> V {
                V v_f = args141[0];
                return (v_cx + (v_f * v_sw));
            });
            V v_Y = formula([=](Arguments args142) mutable -> V {
                V v_f = args142[0];
                return (v_y0 + (v_f * v_sh));
            });
            return v_pose({v_env, v_cx, (v_y0 - (v_sh * V(0.08))), record({{L"rot"_k, v_swing}, {L"dy"_k, (((-(V(1) - v_e)) * v_H) * V(0.2))}}), formula([=](Arguments ) mutable -> V {
                if(v_Pm[L"hang"_k]){
                    V v_hc = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.5)});
                    v_g.invoke(L"arc"_k, {v_cx, v_Y({(-V(0.07))}), (v_sh * V(0.025)), V(180), V(450), v_hc, (v_lw * V(3))});
                    v_g.invoke(L"l"_k, {v_cx, v_Y({(-V(0.045))}), v_cx, v_Y({(-V(0.01))}), v_hc, (v_lw * V(3))});
                    v_g.invoke(L"pl"_k, {list({list({v_X({(-V(0.3))}), v_Y({V(0.09)})}), list({v_cx, v_Y({(-V(0.01))})}), list({v_X({V(0.3)}), v_Y({V(0.09)})})}), v_hc, (v_lw * V(3))});
                }
                V v_neck = list({});
                if(V(v_Pm[L"neck"_k] == L"round"_v)){
                    for(V v_q = V(0); V(v_q <= V(10)); (v_q++)){
                        verifyBudget();
                        V v_a = (V(3.141592653589793) * (V(1) - (v_q / V(10))));
                        v_neck.invoke(L"push"_k, {list({(v_cx + ((V(std::cos((v_a).number())) * v_sw) * V(0.13))), (v_Y({V(0)}) + ((V(std::sin((v_a).number())) * v_sw) * V(0.085)))})});
                    }
                }else{
                    v_neck.invoke(L"push"_k, {list({v_X({(-V(0.13))}), v_Y({V(0)})}), list({v_cx, v_Y({V(0.15)})}), list({v_X({V(0.13)}), v_Y({V(0)})})});
                }
                v_g.invoke(L"p"_k, {v_neck.invoke(L"concat"_k, {list({list({v_X({V(0.5)}), v_Y({V(0.2)})}), list({v_X({V(0.42)}), v_Y({V(0.4)})}), list({v_X({V(0.31)}), v_Y({V(0.31)})}), list({v_X({V(0.31)}), v_Y({V(1)})}), list({v_X({(-V(0.31))}), v_Y({V(1)})}), list({v_X({(-V(0.31))}), v_Y({V(0.31)})}), list({v_X({(-V(0.42))}), v_Y({V(0.4)})}), list({v_X({(-V(0.5))}), v_Y({V(0.2)})})})}), v_shirt});
                v_g.invoke(L"pl"_k, {v_neck.invoke(L"map"_k, {formula([&](Arguments args144) mutable -> V {
                    V item145 = args144[0];
                    V v_px = item145[0u];
                    V v_py = item145[1u];
                    return list({v_px, (v_py + (v_sh * V(0.014)))});
                })}), v_rib, (v_sh * V(0.028))});
                if(v_Pm[L"stripe"_k]){
                    V sourceentry146 = list({(-V(1)), V(1)});
                    for(V entry146 : sourceentry146.each()){
                        verifyBudget();
                        V v_s = entry146;
                        v_g.invoke(L"pl"_k, {list({list({v_X({(v_s * V(0.455))}), v_Y({V(0.24)})}), list({v_X({(v_s * V(0.385))}), v_Y({V(0.345)})})}), v_ac, (v_sh * V(0.03))});
                    }
                }
                v_g.invoke(L"r"_k, {(v_X({(-V(0.31))}) + (v_sw * V(0.03))), v_Y({V(0.93)}), (v_sw * V(0.07)), (v_sh * V(0.03)), v_ac, v_inC({v_env, V(0.3), V(0.4)})});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, v_Y({V(0.6)}), (v_sw * V(0.53)), (v_sh * V(0.5)), v_ink, V(nullptr), V(4), (v_sh * V(0.3))});
            })});
        })}
    })});
    v_reg({L"xcHandheld"_v, record({
        {L"name"_k, L"携帯ゲーム機"_v},
        {L"en"_k, L"Handheld Console"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args147) mutable -> V {
            V v_rng = args147[0];
            V v_cut = args147[1];
            V v_st = args147[2];
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.5)}) ? L"dot"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})}))}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"paper"_v, L"accent"_v, L"ink"_v})})}, {L"lines"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args148) mutable -> V {
            V v_env = args148[0];
            V item149 = v_base({v_env});
            V v_W = item149[L"W"_k];
            V v_H = item149[L"H"_k];
            V v_sc = item149[L"sc"_k];
            V v_cut = item149[L"cut"_k];
            V v_Pm = item149[L"Pm"_k];
            V v_lt = item149[L"lt"_k];
            V v_M = item149[L"M"_k];
            V v_port = item149[L"port"_k];
            V v_txt = item149[L"txt"_k];
            V v_out = item149[L"out"_k];
            V v_lw = item149[L"lw"_k];
            V v_ls = item149[L"ls"_k];
            V v_bw = (v_W * (v_port ? V(0.86) : V(0.9)));
            V v_bh = (v_H * (v_port ? V(0.8) : V(0.76)));
            V v_x0 = ((v_W - v_bw) / V(2));
            V v_y0 = ((v_H - v_bh) / V(2));
            V v_m = minimum({v_bw, v_bh});
            V v_body = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_on = v_onCol({v_sc, v_body});
            V v_dk = root[L"mix"_k]({v_body, v_on, V(0.78)});
            V v_mid = root[L"mix"_k]({v_body, v_on, V(0.3)});
            V v_ac = v_accOn({v_sc, v_body});
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_hot = ((v_env[L"step"_k] >> V(1)) % V(4));
            V v_sw = (v_port ? (v_bw * V(0.84)) : (v_bw * V(0.5)));
            V v_shh = (v_port ? (v_bh * V(0.44)) : (v_bh * V(0.72)));
            V v_sx = ((v_W / V(2)) - (v_sw / V(2)));
            V v_sy = (v_port ? (v_y0 + (v_bh * V(0.07))) : ((v_H / V(2)) - (v_shh / V(2))));
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"dy"_k, (((V(1) - v_e) * v_H) * V(0.06))}, {L"s"_k, (V(0.95) + (V(0.05) * v_e))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"rr"_k, {v_x0, v_y0, v_bw, v_bh, (v_m * (v_port ? V(0.08) : V(0.16))), v_body});
                v_g.invoke(L"rr"_k, {(v_sx - (v_m * V(0.03))), (v_sy - (v_m * V(0.03))), (v_sw + (v_m * V(0.06))), (v_shh + (v_m * V(0.06))), (v_m * V(0.03)), v_dk});
                V v_on2 = (root[L"clamp"_k]({((v_lt - V(0.15)) / V(0.2))}) * (([&](V t)->V{return bool(t) ? (v_env[L"step"_k] % V(2)) : t;})(V(v_lt < V(0.5))) ? V(0.5) : V(1)));
                v_g.invoke(L"r"_k, {v_sx, v_sy, v_sw, v_shh, v_sc[L"bg"_k], v_on2});
                if(v_Pm[L"lines"_k]){
                    for(V v_i = V(1); V(v_i < V(14)); (v_i++)){
                        verifyBudget();
                        v_g.invoke(L"l"_k, {v_sx, (v_sy + ((v_shh * v_i) / V(14))), (v_sx + v_sw), (v_sy + ((v_shh * v_i) / V(14))), v_sc[L"fg"_k], v_lw, (V(0.06) * v_on2)});
                    }
                }
                V v_dx = (v_port ? (v_x0 + (v_bw * V(0.25))) : (v_x0 + (v_bw * V(0.125))));
                V v_dy = (v_port ? (v_y0 + (v_bh * V(0.74))) : (v_H / V(2)));
                V v_al = (v_m * (v_port ? V(0.26) : V(0.3)));
                V v_aw = (v_al * V(0.34));
                v_g.invoke(L"rr"_k, {(v_dx - (v_al / V(2))), (v_dy - (v_aw / V(2))), v_al, v_aw, (v_aw * V(0.2)), v_dk});
                v_g.invoke(L"rr"_k, {(v_dx - (v_aw / V(2))), (v_dy - (v_al / V(2))), v_aw, v_al, (v_aw * V(0.2)), v_dk});
                V v_dirs = list({list({V(1), V(0)}), list({V(0), V(1)}), list({(-V(1)), V(0)}), list({V(0), (-V(1))})})[v_hot];
                v_g.invoke(L"c"_k, {(v_dx + ((v_dirs[V(0)] * v_al) * V(0.33))), (v_dy + ((v_dirs[V(1)] * v_al) * V(0.33))), (v_aw * V(0.26)), v_ac, root[L"clamp"_k]({((v_lt - V(0.4)) / V(0.1))})});
                V v_br = (v_m * (v_port ? V(0.065) : V(0.075)));
                V v_ax = (v_port ? (v_x0 + (v_bw * V(0.82))) : (v_x0 + (v_bw * V(0.915))));
                V v_ay = (v_port ? (v_y0 + (v_bh * V(0.7))) : ((v_H / V(2)) - (v_br * V(0.9))));
                V v_bx = (v_port ? (v_x0 + (v_bw * V(0.64))) : (v_x0 + (v_bw * V(0.815))));
                V v_by = (v_port ? (v_y0 + (v_bh * V(0.76))) : ((v_H / V(2)) + (v_br * V(0.9))));
                v_g.invoke(L"c"_k, {v_ax, v_ay, (v_br * v_inB({v_env, V(0.3), V(0.2)})), (V(v_hot == V(1)) ? v_ac : v_dk)});
                v_g.invoke(L"c"_k, {v_bx, v_by, (v_br * v_inB({v_env, V(0.3), V(0.27)})), (V(v_hot == V(3)) ? v_ac : v_dk)});
                v_g.invoke(L"t"_k, {L"A"_v, v_ax, v_ay, record({{L"color"_k, v_body}, {L"align"_k, L"center"_v}, {L"size"_k, (v_br * V(0.8))}, {L"track"_k, V(0)}})});
                v_g.invoke(L"t"_k, {L"B"_v, v_bx, v_by, record({{L"color"_k, v_body}, {L"align"_k, L"center"_v}, {L"size"_k, (v_br * V(0.8))}, {L"track"_k, V(0)}})});
                V v_py = (v_port ? (v_y0 + (v_bh * V(0.9))) : (v_y0 + (v_bh * V(0.9))));
                V v_px = (v_port ? (v_W / V(2)) : (v_x0 + (v_bw * V(0.125))));
                V sourceentry151 = list({(-V(1)), V(1)});
                for(V entry151 : sourceentry151.each()){
                    verifyBudget();
                    V v_s = entry151;
                    v_pose({v_env, (v_px + ((v_s * v_m) * V(0.07))), v_py, record({{L"rot"_k, (-V(25))}}), formula([=](Arguments ) mutable -> V {
                        return v_g.invoke(L"rr"_k, {((v_px + ((v_s * v_m) * V(0.07))) - (v_m * V(0.045))), (v_py - (v_m * V(0.012))), (v_m * V(0.09)), (v_m * V(0.024)), (v_m * V(0.012)), v_mid});
                    })});
                }
                V v_spx = (v_port ? (v_x0 + (v_bw * V(0.8))) : (v_x0 + (v_bw * V(0.865))));
                V v_spy = (v_port ? (v_y0 + (v_bh * V(0.9))) : (v_y0 + (v_bh * V(0.84))));
                for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                    verifyBudget();
                    v_pose({v_env, v_spx, v_spy, record({{L"rot"_k, (-V(25))}}), formula([=](Arguments ) mutable -> V {
                        return v_g.invoke(L"rr"_k, {((v_spx - (v_m * V(0.05))) + ((v_i * v_m) * V(0.03))), (v_spy - (v_m * V(0.04))), (v_m * V(0.012)), (v_m * V(0.08)), (v_m * V(0.006)), v_mid});
                    })});
                }
                v_g.invoke(L"c"_k, {(v_sx - (v_m * V(0.012))), ((v_sy + v_shh) + (v_m * V(0.05))), (v_m * V(0.008)), v_ac, (V((v_env[L"step"_k] % V(6)) < V(5)) ? V(1) : V(0.3))});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_sy + (v_shh / V(2))), (v_sw * V(0.88)), (v_shh * V(0.8)), v_sc[L"fg"_k], V(nullptr), (v_port ? V(4) : V(3)), (v_shh * V(0.46))});
            })});
        })}
    })});
    v_reg({L"xcBlackboard"_v, record({
        {L"name"_k, L"黒板"_v},
        {L"en"_k, L"Chalkboard"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args154) mutable -> V {
            V v_rng = args154[0];
            V v_cut = args154[1];
            V v_st = args154[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"ul"_k, v_rng.invoke(L"pick"_k, {list({L"wave"_v, L"double"_v, L"circle"_v})})}, {L"doodle"_k, v_rng.invoke(L"pick"_k, {list({L"star"_v, L"arrow"_v, L"none"_v})})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), (-V(1.5))})})}});
        })},
        {L"render"_k, formula([=](Arguments args155) mutable -> V {
            V v_env = args155[0];
            V item156 = v_base({v_env});
            V v_W = item156[L"W"_k];
            V v_H = item156[L"H"_k];
            V v_sc = item156[L"sc"_k];
            V v_cut = item156[L"cut"_k];
            V v_Pm = item156[L"Pm"_k];
            V v_lt = item156[L"lt"_k];
            V v_M = item156[L"M"_k];
            V v_port = item156[L"port"_k];
            V v_txt = item156[L"txt"_k];
            V v_out = item156[L"out"_k];
            V v_lw = item156[L"lw"_k];
            V v_ls = item156[L"ls"_k];
            V v_no = item156[L"no"_k];
            V v_bw = (v_W * V(0.86));
            V v_bh = (v_H * (v_port ? V(0.56) : V(0.7)));
            V v_x0 = ((v_W - v_bw) / V(2));
            V v_y0 = (((v_H - v_bh) / V(2)) - (v_H * V(0.025)));
            V v_board = v_pickPlate({v_sc, L"ink"_v});
            V v_ink = v_onCol({v_sc, v_board});
            V v_ac = v_accOn({v_sc, v_board});
            V v_ac2 = v_acc2On({v_sc, v_board});
            V v_wood = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.5)});
            V v_fr = (v_M * V(0.014));
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_o = record({{L"lead"_k, V(1.25)}, {L"track"_k, V(0.03)}});
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"dy"_k, (((V(1) - v_e) * v_H) * V(0.05))}, {L"rot"_k, v_Pm[L"tilt"_k]}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"r"_k, {v_x0, v_y0, v_bw, v_bh, v_board});
                v_g.invoke(L"rs"_k, {(v_x0 - (v_fr / V(2))), (v_y0 - (v_fr / V(2))), (v_bw + v_fr), (v_bh + v_fr), V(0), v_wood, v_fr});
                v_g.invoke(L"r"_k, {(v_x0 - v_fr), ((v_y0 + v_bh) + (v_fr * V(0.9))), (v_bw + (v_fr * V(2))), (v_fr * V(1.2)), v_wood});
                V v_ty = ((v_y0 + v_bh) + (v_fr * V(0.9)));
                list({list({V(0.1), v_ink, V(0.07)}), list({V(0.19), v_ac, V(0.05)}), list({V(0.26), v_ac2, V(0.04)})}).invoke(L"forEach"_k, {formula([&](Arguments args158) mutable -> V {
                    V item159 = args158[0];
                    V v_fx = item159[0u];
                    V v_c = item159[1u];
                    V v_wl = item159[2u];
                    V v_i = args158[1];
                    return v_g.invoke(L"rr"_k, {(v_x0 + (v_bw * v_fx)), (v_ty - (v_fr * V(0.7))), ((v_bw * v_wl) * v_inE({v_env, V(0.4), (V(0.2) + (v_i * V(0.06)))})), (v_fr * V(0.7)), (v_fr * V(0.2)), v_c});
                })});
                v_g.invoke(L"r"_k, {(v_x0 + (v_bw * V(0.8))), (v_ty - (v_fr * V(1.9))), (v_bw * V(0.11)), (v_fr * V(1.9)), v_wood});
                v_g.invoke(L"r"_k, {(v_x0 + (v_bw * V(0.8))), (v_ty - (v_fr * V(0.8))), (v_bw * V(0.11)), (v_fr * V(0.8)), root[L"mix"_k]({v_wood, v_ink, V(0.5)})});
                v_g.invoke(L"t"_k, {(L"No."_v + string(v_pad2({v_no}))), (v_x0 + (v_bw * V(0.04))), (v_y0 + (v_bh * V(0.09))), record({{L"color"_k, v_ink}, {L"size"_k, (v_ls * V(1.2))}, {L"alpha"_k, (V(0.7) * v_inC({v_env, V(0.3), V(0.25)}))}})});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_bw * V(0.8)), (v_bh * V(0.52)), v_o, (v_port ? V(4) : V(3))});
                V v_size = minimum({v_f[L"size"_k], (v_bh * V(0.3))});
                V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_y0 + (v_bh * V(0.47)))}, {L"color"_k, v_ink}}), v_o});
                V v_m = root[L"measure"_k]({v_it});
                V v_ue = v_inC({v_env, V(0.5), V(0.35)});
                V v_uy = ((v_it[L"y"_k] + (v_m[L"h"_k] / V(2))) + (v_size * V(0.2)));
                V v_ux = ((v_W / V(2)) - (v_m[L"w"_k] / V(2)));
                V v_cw2 = maximum({V(3), (v_size * V(0.045))});
                if(([&](V t)->V{return bool(t) ? V(v_ue > V(0)) : t;})(V(v_out > V(0)))){
                    V v_wav = formula([=](Arguments args160) mutable -> V {
                        V v_yy = args160[0];
                        V v_amp = args160[1];
                        V v_sd = args160[2];
                        V v_pts = list({});
                        for(V v_k = V(0); V(v_k <= V(24)); (v_k++)){
                            verifyBudget();
                            v_pts.invoke(L"push"_k, {list({(v_ux + ((v_m[L"w"_k] * v_k) / V(24))), ((v_yy + (V(v_Pm[L"ul"_k] == L"wave"_v) ? (V(std::sin(((v_k * V(0.9))).number())) * v_amp) : V(0))) + ((root[L"rs"_k]({v_cut[L"seed"_k], v_k, v_sd}) * v_cw2) * V(0.4)))})});
                        }
                        return v_pts;
                    });
                    if(V(v_Pm[L"ul"_k] == L"circle"_v)){
                        V v_pts = list({});
                        for(V v_k = V(0); V(v_k <= V(40)); (v_k++)){
                            verifyBudget();
                            V v_a = ((-V(1.9)) + (((v_k / V(40)) * root[L"TAU"_k]) * V(1.06)));
                            v_pts.invoke(L"push"_k, {list({((v_W / V(2)) + ((V(std::cos((v_a).number())) * ((v_m[L"w"_k] / V(2)) + (v_size * V(0.45)))) * (V(1) + (V(0.02) * root[L"rs"_k]({v_cut[L"seed"_k], v_k, V(2)}))))), (v_it[L"y"_k] + (V(std::sin((v_a).number())) * ((v_m[L"h"_k] / V(2)) + (v_size * V(0.3)))))})});
                        }
                        v_env.invoke(L"polyPartial"_k, {v_pts, v_ue, v_ac, v_cw2, (v_out * V(0.9)), V(false)});
                    }else{
                        v_env.invoke(L"polyPartial"_k, {v_wav({v_uy, (v_size * V(0.05)), V(1)}), v_ue, v_ac, v_cw2, (v_out * V(0.9)), V(false)});
                        if(V(v_Pm[L"ul"_k] == L"double"_v)){
                            v_env.invoke(L"polyPartial"_k, {v_wav({(v_uy + (v_cw2 * V(2.4))), V(0), V(3)}), v_inC({v_env, V(0.5), V(0.55)}), v_ac, (v_cw2 * V(0.7)), (v_out * V(0.9)), V(false)});
                        }
                    }
                }
                V v_de = v_inC({v_env, V(0.5), V(0.5)});
                V v_qx = (v_x0 + (v_bw * V(0.9)));
                V v_qy = (v_y0 + (v_bh * V(0.87)));
                V v_u = (v_bh * V(0.05));
                if(([&](V t)->V{return bool(t) ? V(v_Pm[L"doodle"_k] == L"star"_v) : t;})(([&](V t)->V{return bool(t) ? V(v_de > V(0)) : t;})(V(v_out > V(0))))){
                    V v_pts = list({});
                    for(V v_k = V(0); V(v_k <= V(5)); (v_k++)){
                        verifyBudget();
                        V v_a = (((-V(3.141592653589793)) / V(2)) + (((v_k * root[L"TAU"_k]) * V(2)) / V(5)));
                        v_pts.invoke(L"push"_k, {list({(v_qx + (V(std::cos((v_a).number())) * v_u)), (v_qy + (V(std::sin((v_a).number())) * v_u))})});
                    }
                    v_env.invoke(L"polyPartial"_k, {v_pts, v_de, v_ac2, (v_cw2 * V(0.7)), (v_out * V(0.9)), V(false)});
                }else{
                    if(([&](V t)->V{return bool(t) ? V(v_Pm[L"doodle"_k] == L"arrow"_v) : t;})(([&](V t)->V{return bool(t) ? V(v_de > V(0)) : t;})(V(v_out > V(0))))){
                        v_env.invoke(L"polyPartial"_k, {list({list({(v_qx - (v_u * V(2.4))), (v_qy + (v_u * V(0.4)))}), list({(v_qx - v_u), (v_qy - (v_u * V(0.3)))}), list({(v_qx + (v_u * V(0.6))), v_qy}), list({(v_qx + (v_u * V(0.1))), (v_qy - (v_u * V(0.6)))}), list({(v_qx + (v_u * V(0.6))), v_qy}), list({v_qx, (v_qy + (v_u * V(0.55)))})}), v_de, v_ac2, (v_cw2 * V(0.7)), (v_out * V(0.9)), V(false)});
                    }
                }
                return root[L"mainDraw"_k]({v_env, v_it});
            })});
        })}
    })});
    v_reg({L"xcTruck"_v, record({
        {L"name"_k, L"トラック"_v},
        {L"en"_k, L"Delivery Truck"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"ae"_k, L"marquee"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args161) mutable -> V {
            V v_rng = args161[0];
            V v_cut = args161[1];
            V v_st = args161[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}, {L"band"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"paper"_v, L"paper"_v, L"ink"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args162) mutable -> V {
            V v_env = args162[0];
            V item163 = v_base({v_env});
            V v_W = item163[L"W"_k];
            V v_H = item163[L"H"_k];
            V v_sc = item163[L"sc"_k];
            V v_cut = item163[L"cut"_k];
            V v_Pm = item163[L"Pm"_k];
            V v_lt = item163[L"lt"_k];
            V v_M = item163[L"M"_k];
            V v_port = item163[L"port"_k];
            V v_txt = item163[L"txt"_k];
            V v_out = item163[L"out"_k];
            V v_lw = item163[L"lw"_k];
            V v_ls = item163[L"ls"_k];
            V v_dir = v_Pm[L"dir"_k];
            V v_cw = (v_W * (v_port ? V(0.66) : V(0.6)));
            V v_chh = (v_port ? (v_W * V(0.52)) : (v_H * V(0.52)));
            V v_cabW = (v_W * (v_port ? V(0.2) : V(0.15)));
            V v_cabH = (v_chh * V(0.66));
            V v_r = (v_M * (v_port ? V(0.062) : V(0.075)));
            V v_gap = (v_W * V(0.012));
            V v_total = ((v_cw + v_gap) + v_cabW);
            V v_xl = ((v_W - v_total) / V(2));
            V v_yt = (v_port ? ((v_H / V(2)) - ((v_chh + (v_r * V(1.9))) / V(2))) : (v_H * V(0.14)));
            V v_yb = (v_yt + v_chh);
            V v_gy = (v_yb + (v_r * V(1.9)));
            V v_box = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_ink = v_onCol({v_sc, v_box});
            V v_cab = v_pickPlate({v_sc, L"accent"_v});
            V v_dk = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.55)});
            V v_ac = v_accOn({v_sc, v_box});
            V v_road = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.3)});
            V v_k = root[L"clamp"_k]({(v_lt / V(0.8))});
            V v_e = v_E[L"outExpo"_k]({v_k});
            V v_g = v_G({v_env, (root[L"clamp"_k]({(v_lt / V(0.1))}) * v_out)});
            V v_g0 = v_G({v_env, (v_inC({v_env, V(0.3)}) * v_out)});
            V v_mx = formula([=](Arguments args164) mutable -> V {
                V v_x = args164[0];
                V v_w = fallback(args164[1], V(0));
                return (V(v_dir > V(0)) ? v_x : ((v_W - v_x) - v_w));
            });
            V v_roll = (((v_env[L"ltb"_k] * V(3.2)) + ((V(1) - v_e) * V(12))) * v_dir);
            v_g0.invoke(L"l"_k, {V(0), v_gy, v_W, v_gy, v_road, (v_lw * V(2))});
            for(V v_i = V(0); V(v_i < V(9)); (v_i++)){
                verifyBudget();
                V v_dxp = ((((((v_i / V(9)) - ((v_env[L"ltb"_k] * V(0.35)) * v_dir)) - (((V(1) - v_e) * V(2)) * v_dir)) % V(1)) + V(1)) % V(1));
                v_g0.invoke(L"r"_k, {(((v_dxp * v_W) * V(1.1)) - (v_W * V(0.05))), (v_gy + (v_r * V(0.35))), (v_W * V(0.045)), (v_lw * V(3)), v_road});
            }
            return v_pose({v_env, (v_W / V(2)), v_gy, record({{L"dx"_k, ((((-v_dir) * (V(1) - v_e)) * v_W) * V(1.05))}, {L"dy"_k, (((V(std::sin(((v_env[L"ltb"_k] * V(11))).number())) * v_M) * V(0.0015)) * v_env[L"fx"_k][L"motion"_k])}, {L"rot"_k, (((((-v_dir) * (V(1) - v_k)) * (V(1) - v_k)) * V(2.5)) * V(std::sin(((v_k * V(14))).number())))}}), formula([=](Arguments ) mutable -> V {
                for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                    verifyBudget();
                    if(((v_env[L"step"_k] + v_i) % V(3))){
                        v_g.invoke(L"r"_k, {v_mx({(v_xl - (v_W * (V(0.05) + (V(0.02) * v_i)))), (v_W * V(0.04))}), (v_yt + (v_chh * (V(0.25) + (v_i * V(0.25))))), (v_W * V(0.04)), (v_lw * V(2.5)), v_sc[L"sub"_k], V(0.7)});
                    }
                }
                v_g.invoke(L"r"_k, {v_mx({(v_xl + (v_cw * V(0.04))), (v_total - (v_cw * V(0.06)))}), v_yb, (v_total - (v_cw * V(0.06))), (v_r * V(0.5)), v_dk});
                v_g.invoke(L"rr"_k, {v_mx({v_xl, v_cw}), v_yt, v_cw, v_chh, (v_M * V(0.012)), v_box});
                if(v_Pm[L"band"_k]){
                    v_g.invoke(L"r"_k, {v_mx({v_xl, v_cw}), (v_yb - (v_chh * V(0.1))), v_cw, (v_chh * V(0.05)), v_ac});
                }
                V v_cx0 = ((v_xl + v_cw) + v_gap);
                V v_cy0 = (v_yb - v_cabH);
                v_g.invoke(L"rr"_k, {v_mx({v_cx0, v_cabW}), v_cy0, v_cabW, v_cabH, (v_M * V(0.02)), v_cab});
                v_g.invoke(L"rr"_k, {v_mx({(v_cx0 + (v_cabW * V(0.36))), (v_cabW * V(0.52))}), (v_cy0 + (v_cabH * V(0.12))), (v_cabW * V(0.52)), (v_cabH * V(0.38)), (v_M * V(0.01)), v_sc[L"bg"_k]});
                v_g.invoke(L"r"_k, {v_mx({(v_cx0 + (v_cabW * V(0.9))), (v_cabW * V(0.14))}), (v_yb - (v_cabH * V(0.12))), (v_cabW * V(0.14)), (v_cabH * V(0.1)), v_dk});
                v_g.invoke(L"c"_k, {v_mx({(v_cx0 + (v_cabW * V(0.93)))}), (v_yb - (v_cabH * V(0.26))), (v_cabH * V(0.045)), v_onCol({v_sc, v_cab})});
                V sourceentry166 = list({(v_xl + (v_cw * V(0.2))), (v_xl + (v_cw * V(0.38))), (v_cx0 + (v_cabW * V(0.5)))});
                for(V entry166 : sourceentry166.each()){
                    verifyBudget();
                    V v_wx = entry166;
                    V v_x = v_mx({v_wx});
                    V v_y = (v_gy - v_r);
                    v_g.invoke(L"c"_k, {v_x, v_y, v_r, v_dk});
                    v_g.invoke(L"c"_k, {v_x, v_y, (v_r * V(0.5)), v_sc[L"bg"_k]});
                    v_g.invoke(L"c"_k, {v_x, v_y, (v_r * V(0.16)), v_dk});
                    for(V v_s = V(0); V(v_s < V(3)); (v_s++)){
                        verifyBudget();
                        V v_a = (v_roll + ((v_s * root[L"TAU"_k]) / V(3)));
                        v_g.invoke(L"l"_k, {v_x, v_y, (v_x + ((V(std::cos((v_a).number())) * v_r) * V(0.48))), (v_y + ((V(std::sin((v_a).number())) * v_r) * V(0.48))), v_dk, (v_lw * V(3))});
                    }
                }
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_mx({(v_xl + (v_cw / V(2)))}), (v_yt + (v_chh * (v_Pm[L"band"_k] ? V(0.44) : V(0.5)))), (v_cw * V(0.86)), (v_chh * (v_Pm[L"band"_k] ? V(0.66) : V(0.76))), v_ink, V(nullptr), (v_port ? V(4) : V(3)), (v_chh * V(0.42))});
            })});
        })}
    })});
    v_reg({L"xcPlate"_v, record({
        {L"name"_k, L"ナンバー"_v},
        {L"en"_k, L"Number Plate"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"pill"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args167) mutable -> V {
            V v_n = args167[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args168) mutable -> V {
            V v_rng = args168[0];
            V v_cut = args168[1];
            V v_st = args168[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"eu"_v, L"us"_v, L"two"_v})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"paper"_v, L"paper"_v, L"accent"_v, L"ink"_v})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}});
        })},
        {L"render"_k, formula([=](Arguments args169) mutable -> V {
            V v_env = args169[0];
            V item170 = v_base({v_env});
            V v_W = item170[L"W"_k];
            V v_H = item170[L"H"_k];
            V v_sc = item170[L"sc"_k];
            V v_cut = item170[L"cut"_k];
            V v_Pm = item170[L"Pm"_k];
            V v_lt = item170[L"lt"_k];
            V v_M = item170[L"M"_k];
            V v_port = item170[L"port"_k];
            V v_txt = item170[L"txt"_k];
            V v_out = item170[L"out"_k];
            V v_lw = item170[L"lw"_k];
            V v_ls = item170[L"ls"_k];
            V v_no = item170[L"no"_k];
            V item171 = v_boxIn({v_W, v_H, (v_port ? V(1.3) : V(2.15)), V(0.88), V(0.7)});
            V v_pw = item171[0u];
            V v_ph = item171[1u];
            V v_x0 = ((v_W - v_pw) / V(2));
            V v_y0 = ((v_H - v_ph) / V(2));
            V v_r = (v_ph * V(0.07));
            V v_plate = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_ink = v_onCol({v_sc, v_plate});
            V v_ac = v_accOn({v_sc, v_plate});
            V v_bolt = root[L"mix"_k]({v_plate, v_ink, V(0.45)});
            V v_k = root[L"clamp"_k]({(v_lt / V(0.75))});
            V v_sw = (V(v_k >= V(1)) ? V(0) : ((((V(std::cos(((v_k * V(10))).number())) * (V(1) - v_k)) * (V(1) - v_k)) * V(16)) * v_Pm[L"side"_k]));
            V v_g = v_G({v_env, (root[L"clamp"_k]({(v_lt / V(0.12))}) * v_out)});
            V v_bxs = list({(v_x0 + (v_pw * V(0.14))), (v_x0 + (v_pw * V(0.86)))});
            V v_byb = (v_y0 + (v_ph * V(0.1)));
            V v_pv = (V(v_Pm[L"side"_k] < V(0)) ? v_bxs[V(0)] : v_bxs[V(1)]);
            return v_pose({v_env, v_pv, v_byb, record({{L"rot"_k, v_sw}, {L"dy"_k, (((-(V(1) - v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_lt / V(0.3))})}))) * v_H) * V(0.12))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"rr"_k, {v_x0, v_y0, v_pw, v_ph, v_r, v_plate});
                v_g.invoke(L"rs"_k, {(v_x0 + (v_ph * V(0.035))), (v_y0 + (v_ph * V(0.035))), (v_pw - (v_ph * V(0.07))), (v_ph - (v_ph * V(0.07))), (v_r * V(0.7)), v_ink, maximum({(v_lw * V(2)), (v_ph * V(0.012))})});
                V v_two = V(v_Pm[L"style"_k] == L"two"_v);
                V v_us = V(v_Pm[L"style"_k] == L"us"_v);
                V v_eu = V(v_Pm[L"style"_k] == L"eu"_v);
                if(V(!v_eu)){
                    V sourceentry173 = v_bxs;
                    for(V entry173 : sourceentry173.each()){
                        verifyBudget();
                        V v_bx = entry173;
                        v_g.invoke(L"c"_k, {v_bx, v_byb, (v_ph * V(0.028)), v_bolt});
                        v_g.invoke(L"l"_k, {(v_bx - (v_ph * V(0.016))), v_byb, (v_bx + (v_ph * V(0.016))), v_byb, v_plate, (v_lw * V(1.5))});
                    }
                }
                V v_bx0 = (v_x0 + (v_pw * V(0.06)));
                V v_bx1 = (v_x0 + (v_pw * V(0.94)));
                V v_by0 = (v_y0 + (v_ph * V(0.1)));
                V v_by1 = (v_y0 + (v_ph * V(0.9)));
                if(v_eu){
                    V v_bwd = (v_pw * (v_port ? V(0.13) : V(0.09)));
                    V v_on = v_onCol({v_sc, v_ac});
                    v_g.invoke(L"rr"_k, {(v_x0 + (v_ph * V(0.07))), (v_y0 + (v_ph * V(0.07))), v_bwd, (v_ph * V(0.86)), (v_r * V(0.5)), v_ac});
                    for(V v_i = V(0); V(v_i < V(10)); (v_i++)){
                        verifyBudget();
                        V v_a = (((v_i * root[L"TAU"_k]) / V(10)) + (v_env[L"ltb"_k] * V(0.3)));
                        v_g.invoke(L"c"_k, {(((v_x0 + (v_ph * V(0.07))) + (v_bwd / V(2))) + ((V(std::cos((v_a).number())) * v_bwd) * V(0.26))), ((v_y0 + (v_ph * V(0.32))) + ((V(std::sin((v_a).number())) * v_bwd) * V(0.26))), (v_bwd * V(0.035)), v_on});
                    }
                    v_g.invoke(L"t"_k, {L"JZ"_v, ((v_x0 + (v_ph * V(0.07))) + (v_bwd / V(2))), (v_y0 + (v_ph * V(0.74))), record({{L"color"_k, v_on}, {L"align"_k, L"center"_v}, {L"size"_k, (v_bwd * V(0.36))}, {L"track"_k, V(0.05)}})});
                    (v_bx0 = (((v_x0 + (v_ph * V(0.07))) + v_bwd) + (v_pw * V(0.03))));
                }else{
                    if(v_us){
                        v_g.invoke(L"t"_k, {v_short({([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k]).invoke(L"toUpperCase"_k), (v_port ? V(10) : V(18))}), (v_W / V(2)), (v_y0 + (v_ph * V(0.13))), record({{L"color"_k, v_ac}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ph * V(0.07))}, {L"font"_k, v_bodyF({v_env})}, {L"track"_k, V(0.2)}})});
                        v_g.invoke(L"t"_k, {(L"· LINE "_v + string(v_pad2({v_no})) + L" ·"_v), (v_W / V(2)), (v_y0 + (v_ph * V(0.88))), record({{L"color"_k, v_ink}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ph * V(0.055))}, {L"track"_k, V(0.3)}, {L"alpha"_k, V(0.8)}})});
                        v_g.invoke(L"rr"_k, {((v_x0 + (v_pw * V(0.9))) - (v_ph * V(0.05))), (v_y0 + (v_ph * V(0.8))), (v_ph * V(0.1)), (v_ph * V(0.1)), (v_ph * V(0.02)), v_ac, v_inB({v_env, V(0.3), V(0.5)})});
                        (v_by0 = (v_y0 + (v_ph * V(0.2))));
                        (v_by1 = (v_y0 + (v_ph * V(0.8))));
                    }else{
                        v_g.invoke(L"t"_k, {(L""_v + string(v_short({([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k]), V(4)})) + L"  "_v + string((V(300) + (root[L"h"_k]({v_cut[L"seed"_k], V(3)}) % V(500))))), (v_W / V(2)), (v_y0 + (v_ph * V(0.17))), record({{L"color"_k, v_ink}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ph * V(0.1))}, {L"font"_k, v_bodyF({v_env})}, {L"track"_k, V(0.1)}})});
                        v_g.invoke(L"t"_k, {v_pad2({v_no}), (v_x0 + (v_pw * V(0.1))), (v_y0 + (v_ph * V(0.6))), record({{L"color"_k, v_ink}, {L"align"_k, L"center"_v}, {L"size"_k, (v_ph * V(0.11))}, {L"track"_k, V(0)}})});
                        v_g.invoke(L"c"_k, {(v_x0 + (v_pw * V(0.9))), (v_y0 + (v_ph * V(0.6))), (v_ph * V(0.02)), v_ink});
                        (v_bx0 = (v_x0 + (v_pw * V(0.16))));
                        (v_bx1 = (v_x0 + (v_pw * V(0.86))));
                        (v_by0 = (v_y0 + (v_ph * V(0.28))));
                    }
                }
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], ((v_bx0 + v_bx1) / V(2)), ((v_by0 + v_by1) / V(2)), ((v_bx1 - v_bx0) * V(0.94)), ((v_by1 - v_by0) * V(0.86)), v_ink, record({{L"lead"_k, V(1.12)}, {L"track"_k, V(0.04)}}), (v_port ? V(3) : V(2)), (v_ph * V(0.6))});
            })});
        })}
    })});
    v_reg({L"xcDropdown"_v, record({
        {L"name"_k, L"プルダウン"_v},
        {L"en"_k, L"Dropdown Menu"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args174) mutable -> V {
            V v_rng = args174[0];
            V v_cut = args174[1];
            V v_st = args174[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"rows"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"hi"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"check"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args175) mutable -> V {
            V v_env = args175[0];
            V item176 = v_base({v_env});
            V v_W = item176[L"W"_k];
            V v_H = item176[L"H"_k];
            V v_sc = item176[L"sc"_k];
            V v_cut = item176[L"cut"_k];
            V v_Pm = item176[L"Pm"_k];
            V v_lt = item176[L"lt"_k];
            V v_M = item176[L"M"_k];
            V v_port = item176[L"port"_k];
            V v_txt = item176[L"txt"_k];
            V v_out = item176[L"out"_k];
            V v_lw = item176[L"lw"_k];
            V v_ls = item176[L"ls"_k];
            V v_mw = (v_W * (v_port ? V(0.88) : V(0.72)));
            V v_x0 = ((v_W - v_mw) / V(2));
            V v_nr = v_Pm[L"rows"_k];
            V v_hi = minimum({v_Pm[L"hi"_k], (v_nr - V(1))});
            V v_u = (v_M * V(0.082));
            V v_sbh = (v_M * V(0.095));
            V v_gap = (v_M * V(0.016));
            V v_hh = minimum({(v_H * (v_port ? V(0.3) : V(0.42))), ((((v_H * V(0.84)) - v_sbh) - v_gap) - ((v_nr - V(1)) * v_u))});
            V v_toth = (((v_sbh + v_gap) + ((v_nr - V(1)) * v_u)) + v_hh);
            V v_y0 = ((v_H - v_toth) / V(2));
            V v_win = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_win});
            V v_faint = root[L"mix"_k]({v_win, v_ink, V(0.22)});
            V v_ac = v_accOn({v_sc, v_win});
            V v_on = v_onCol({v_sc, v_ac});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_e = v_inE({v_env, V(0.32), V(0.04)});
            V v_my = ((v_y0 + v_sbh) + v_gap);
            V v_mh = ((v_toth - v_sbh) - v_gap);
            v_g.invoke(L"rr"_k, {v_x0, v_y0, v_mw, v_sbh, (v_M * V(0.014)), v_win});
            v_g.invoke(L"rs"_k, {v_x0, v_y0, v_mw, v_sbh, (v_M * V(0.014)), v_ac, (v_lw * V(3))});
            v_g.invoke(L"t"_k, {v_short({([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k]), (v_port ? V(12) : V(26))}), (v_x0 + (v_sbh * V(0.4))), (v_y0 + (v_sbh / V(2))), record({{L"color"_k, v_ink}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_sbh * V(0.34))}, {L"track"_k, V(0.04)}, {L"alpha"_k, V(0.75)}})});
            V v_cx = ((v_x0 + v_mw) - (v_sbh * V(0.5)));
            V v_cu = (v_sbh * V(0.13));
            V v_fl = (V(v_e > V(0.5)) ? (-V(1)) : V(1));
            v_g.invoke(L"pl"_k, {list({list({(v_cx - v_cu), ((v_y0 + (v_sbh / V(2))) - ((v_cu * V(0.5)) * v_fl))}), list({v_cx, ((v_y0 + (v_sbh / V(2))) + ((v_cu * V(0.5)) * v_fl))}), list({(v_cx + v_cu), ((v_y0 + (v_sbh / V(2))) - ((v_cu * V(0.5)) * v_fl))})}), v_ink, (v_lw * V(3))});
            v_g.invoke(L"rr"_k, {(v_x0 + (v_M * V(0.01))), (v_my + (v_M * V(0.012))), v_mw, (v_mh * v_e), (v_M * V(0.014)), v_sc[L"dim"_k], V(0.6)});
            v_g.invoke(L"rr"_k, {v_x0, v_my, v_mw, (v_mh * v_e), (v_M * V(0.014)), v_win});
            V v_rowY = formula([=](Arguments args177) mutable -> V {
                V v_i = args177[0];
                return ((v_my + (v_i * v_u)) + (V(v_i > v_hi) ? (v_hh - v_u) : V(0)));
            });
            V v_sl = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.22)) / V(0.25))})});
            V v_hy = v_rowY({v_hi});
            V v_hhh = v_hh;
            for(V v_i = V(0); V(v_i < v_nr); (v_i++)){
                verifyBudget();
                V v_ry = v_rowY({v_i});
                V v_rh = (V(v_i == v_hi) ? v_hh : v_u);
                if(V((v_ry + v_rh) > ((v_my + (v_mh * v_e)) + V(1)))){
                    break;
                }
                if(V(v_i == v_hi)){
                    continue;
                }
                v_g.invoke(L"r"_k, {(v_x0 + (v_mw * V(0.08))), ((v_ry + (v_rh / V(2))) - (v_u * V(0.1))), (v_mw * (V(0.22) + (V(0.3) * root[L"r"_k]({v_cut[L"seed"_k], v_i, V(4)})))), (v_u * V(0.2)), v_faint, V(1.6)});
                if(([&](V t)->V{return bool(t) ? V((v_i + V(1)) != v_hi) : t;})(V(v_i < (v_nr - V(1))))){
                    v_g.invoke(L"l"_k, {(v_x0 + (v_mw * V(0.03))), (v_ry + v_rh), (v_x0 + (v_mw * V(0.97))), (v_ry + v_rh), v_faint, v_lw});
                }
            }
            if(V((v_hy + (v_M * V(0.03))) < (v_my + (v_mh * v_e)))){
                v_g.invoke(L"rr"_k, {(v_x0 + (v_M * V(0.008))), (v_hy + (v_M * V(0.006))), ((v_mw - (v_M * V(0.016))) * (V(0.3) + (V(0.7) * v_sl))), (minimum({v_hhh, ((v_my + (v_mh * v_e)) - v_hy)}) - (v_M * V(0.012))), (v_M * V(0.01)), v_ac, v_sl});
                if(([&](V t)->V{return bool(t) ? V(v_sl >= V(1)) : t;})(v_Pm[L"check"_k])){
                    V v_kx = (v_x0 + (v_mw * V(0.045)));
                    V v_ky = (v_hy + (v_hhh / V(2)));
                    V v_ku = (v_M * V(0.014));
                    v_g.invoke(L"pl"_k, {list({list({(v_kx - v_ku), v_ky}), list({(v_kx - (v_ku * V(0.2))), (v_ky + (v_ku * V(0.8)))}), list({(v_kx + (v_ku * V(1.1))), (v_ky - (v_ku * V(0.9)))})}), v_on, (v_lw * V(3.5))});
                }
            }
            V v_pe = v_inE({v_env, V(0.6), V(0.35)});
            V v_pk = root[L"clamp"_k]({((v_lt - V(0.95)) / V(0.12))});
            V v_click = (([&](V t)->V{return bool(t) ? V(v_pk < V(1)) : t;})(V(v_pk > V(0))) ? V(0.85) : V(1));
            V v_pu = ((v_M * V(0.07)) * v_click);
            V v_px = ((v_x0 + (v_mw * V(0.9))) + (((V(1) - v_pe) * v_W) * V(0.12)));
            V v_py = ((v_rowY({v_hi}) + (v_hh * V(0.7))) + (((V(1) - v_pe) * v_H) * V(0.2)));
            V v_arrow = formula([=](Arguments args178) mutable -> V {
                V v_s = args178[0];
                return list({list({V(0), V(0)}), list({V(0), V(1)}), list({V(0.27), V(0.77)}), list({V(0.45), V(1.17)}), list({V(0.6), V(1.1)}), list({V(0.42), V(0.71)}), list({V(0.72), V(0.71)})}).invoke(L"map"_k, {formula([&](Arguments args179) mutable -> V {
                    V item180 = args179[0];
                    V v_a = item180[0u];
                    V v_b = item180[1u];
                    return list({((v_px + ((v_a * v_pu) * v_s)) - (((v_s - V(1)) * v_pu) * V(0.12))), ((v_py + ((v_b * v_pu) * v_s)) - (((v_s - V(1)) * v_pu) * V(0.2)))});
                })});
            });
            if(V(v_lt > V(0.35))){
                v_g.invoke(L"p"_k, {v_arrow({V(1.28)}), v_win});
                v_g.invoke(L"p"_k, {v_arrow({V(1)}), v_ink});
            }
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], ((v_W / V(2)) - (v_mw * V(0.02))), (v_rowY({v_hi}) + (v_hh / V(2))), (v_mw * V(0.74)), (v_hh * V(0.76)), root[L"mix"_k]({v_ink, v_on, v_sl}), V(nullptr), (v_port ? V(4) : V(3)), (v_hh * V(0.5))});
        })}
    })});
    v_reg({L"xcSelect"_v, record({
        {L"name"_k, L"範囲選択"_v},
        {L"en"_k, L"Text Selection"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args181) mutable -> V {
            V v_n = args181[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args182) mutable -> V {
            V v_rng = args182[0];
            V v_cut = args182[1];
            V v_st = args182[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v, L"display"_v})})})}, {L"ui"_k, v_rng.invoke(L"pick"_k, {list({L"mobile"_v, L"mobile"_v, L"desktop"_v})})}, {L"align"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"center"_v, L"left"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args183) mutable -> V {
            V v_env = args183[0];
            V item184 = v_base({v_env});
            V v_W = item184[L"W"_k];
            V v_H = item184[L"H"_k];
            V v_sc = item184[L"sc"_k];
            V v_cut = item184[L"cut"_k];
            V v_Pm = item184[L"Pm"_k];
            V v_lt = item184[L"lt"_k];
            V v_M = item184[L"M"_k];
            V v_port = item184[L"port"_k];
            V v_txt = item184[L"txt"_k];
            V v_out = item184[L"out"_k];
            V v_lw = item184[L"lw"_k];
            V v_ls = item184[L"ls"_k];
            V v_o = record({{L"lead"_k, V(1.34)}, {L"track"_k, V(0.03)}});
            V v_mob = V(v_Pm[L"ui"_k] == L"mobile"_v);
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * (v_port ? V(0.4) : V(0.46))), v_o, (v_port ? V(4) : V(3))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.22))});
            V v_lines = v_f[L"text"_k].invoke(L"split"_k, {L"\n"_v});
            V v_L = v_lines[L"length"_k];
            V v_ws = v_lines.invoke(L"map"_k, {formula([&](Arguments args185) mutable -> V {
                V v_s = args185[0];
                return root[L"measure"_k]({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_o[L"track"_k]}})})[L"w"_k];
            })});
            V v_mwid = maximum(flatten({v_ws}).items());
            V v_cy = (v_H * (v_mob ? V(0.55) : V(0.45)));
            V v_pitch = (v_size * v_o[L"lead"_k]);
            V v_left = V(v_Pm[L"align"_k] == L"left"_v);
            V v_xl = ((v_W / V(2)) - (v_mwid / V(2)));
            V v_ac = v_accOn({v_sc, v_sc[L"bg"_k]});
            V v_g = v_G({v_env, v_out});
            V v_lx0 = formula([=](Arguments args186) mutable -> V {
                V v_i = args186[0];
                return (v_left ? v_xl : ((v_W / V(2)) - (v_ws[v_i] / V(2))));
            });
            V v_ly = formula([=](Arguments args187) mutable -> V {
                V v_i = args187[0];
                return (v_cy + ((v_i - ((v_L - V(1)) / V(2))) * v_pitch));
            });
            V v_pdx = (v_size * V(0.08));
            V v_sp = (v_inC({v_env, (V(0.3) + (V(0.18) * v_L)), V(0.2)}) * v_L);
            V v_ex = (v_lx0({V(0)}) - v_pdx);
            V v_ey = v_ly({V(0)});
            for(V v_i = V(0); V(v_i < v_L); (v_i++)){
                verifyBudget();
                V v_k = root[L"clamp"_k]({(v_sp - v_i)});
                if(V(v_k <= V(0))){
                    break;
                }
                v_g.invoke(L"r"_k, {(v_lx0({v_i}) - v_pdx), (v_ly({v_i}) - (v_pitch / V(2))), ((v_ws[v_i] + (v_pdx * V(2))) * v_k), v_pitch, v_ac, V(0.36)});
                (v_ex = ((v_lx0({v_i}) - v_pdx) + ((v_ws[v_i] + (v_pdx * V(2))) * v_k)));
                (v_ey = v_ly({v_i}));
            }
            V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_left ? v_xl : (v_W / V(2)))}, {L"y"_k, v_cy}, {L"color"_k, v_sc[L"fg"_k]}, {L"align"_k, (v_left ? L"left"_v : L"center"_v)}}), v_o});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_ha = root[L"clamp"_k]({((v_lt - V(0.15)) / V(0.1))});
            V v_hr = (v_size * V(0.1));
            V v_hw = maximum({(v_lw * V(2)), (v_size * V(0.035))});
            if(v_mob){
                V v_sx = (v_lx0({V(0)}) - v_pdx);
                V v_sy = v_ly({V(0)});
                v_g.invoke(L"r"_k, {(v_sx - (v_hw / V(2))), (v_sy - (v_pitch / V(2))), v_hw, (v_pitch + v_hr), v_ac, v_ha});
                v_g.invoke(L"c"_k, {v_sx, ((v_sy + (v_pitch / V(2))) + (v_hr * V(1.5))), v_hr, v_ac, v_ha});
                v_g.invoke(L"r"_k, {(v_ex - (v_hw / V(2))), (v_ey - (v_pitch / V(2))), v_hw, (v_pitch + v_hr), v_ac, v_ha});
                v_g.invoke(L"c"_k, {v_ex, ((v_ey + (v_pitch / V(2))) + (v_hr * V(1.5))), v_hr, v_ac, v_ha});
                V v_bar = v_paperOf({v_sc});
                V v_bin = v_onCol({v_sc, v_bar});
                V v_be = v_inB({v_env, V(0.35), (V(0.5) + (V(0.12) * v_L)), V(1.5)});
                V v_bw = minimum({(v_W * V(0.8)), (v_M * V(0.62))});
                V v_bh = (v_M * V(0.08));
                V v_by = (((v_ly({V(0)}) - (v_pitch / V(2))) - v_bh) - (v_M * V(0.035)));
                V v_gb = v_G({v_env, (root[L"clamp"_k]({(((v_lt - V(0.5)) - (V(0.12) * v_L)) / V(0.1))}) * v_out)});
                if(V(v_be > V(0))){
                    v_pose({v_env, (v_W / V(2)), (v_by + v_bh), record({{L"s"_k, v_be}}), formula([=](Arguments ) mutable -> V {
                        v_gb.invoke(L"rr"_k, {((v_W / V(2)) - (v_bw / V(2))), v_by, v_bw, v_bh, (v_bh * V(0.25)), v_bar});
                        v_gb.invoke(L"p"_k, {list({list({((v_W / V(2)) - (v_bh * V(0.22))), ((v_by + v_bh) - V(1))}), list({((v_W / V(2)) + (v_bh * V(0.22))), ((v_by + v_bh) - V(1))}), list({(v_W / V(2)), (v_by + (v_bh * V(1.26)))})}), v_bar});
                        V v_labs = (v_isLatinT({v_txt}) ? list({L"Copy"_v, L"Share"_v, L"Search"_v}) : list({L"コピー"_v, L"共有"_v, L"検索"_v}));
                        v_labs.invoke(L"forEach"_k, {formula([&](Arguments args189) mutable -> V {
                            V v_s = args189[0];
                            V v_i = args189[1];
                            v_gb.invoke(L"t"_k, {v_s, ((v_W / V(2)) + (((v_i - V(1)) * v_bw) / V(3))), (v_by + (v_bh / V(2))), record({{L"color"_k, v_bin}, {L"align"_k, L"center"_v}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_bh * V(0.36))}, {L"track"_k, V(0.04)}})});
                            if(v_i){
                                v_gb.invoke(L"l"_k, {((v_W / V(2)) + (((v_i - V(1.5)) * v_bw) / V(3))), (v_by + (v_bh * V(0.25))), ((v_W / V(2)) + (((v_i - V(1.5)) * v_bw) / V(3))), (v_by + (v_bh * V(0.75))), v_bin, v_lw, V(0.35)});
                            }
                            return {};
                        })});
                        return {};
                    })});
                }
            }else{
                if(([&](V t)->V{return bool(t) ? t : V(v_sp < v_L);})(V((v_env[L"step"_k] % V(4)) < V(3)))){
                    v_g.invoke(L"r"_k, {(v_ex - (v_hw / V(2))), (v_ey - (v_pitch * V(0.46))), v_hw, (v_pitch * V(0.92)), v_sc[L"fg"_k], v_ha});
                    v_g.invoke(L"r"_k, {(v_ex - (v_hw * V(2))), (v_ey - (v_pitch * V(0.46))), (v_hw * V(4)), (v_hw * V(0.8)), v_sc[L"fg"_k], v_ha});
                    v_g.invoke(L"r"_k, {(v_ex - (v_hw * V(2))), ((v_ey + (v_pitch * V(0.46))) - (v_hw * V(0.8))), (v_hw * V(4)), (v_hw * V(0.8)), v_sc[L"fg"_k], v_ha});
                }
                V v_menu = v_paperOf({v_sc});
                V v_min = v_onCol({v_sc, v_menu});
                V v_me = v_inB({v_env, V(0.3), (V(0.55) + (V(0.12) * v_L)), V(1.4)});
                V v_mw2 = (v_M * V(0.34));
                V v_rh = (v_M * V(0.058));
                V v_mh = ((v_rh * V(3)) + (v_M * V(0.016)));
                V v_mx = minimum({maximum({(v_ex + (v_M * V(0.02))), (v_W * V(0.08))}), ((v_W * V(0.94)) - v_mw2)});
                V v_my = minimum({((v_ly({(v_L - V(1))}) + (v_pitch / V(2))) + (v_M * V(0.03))), ((v_H * V(0.95)) - v_mh)});
                V v_gm = v_G({v_env, (root[L"clamp"_k]({(((v_lt - V(0.55)) - (V(0.12) * v_L)) / V(0.1))}) * v_out)});
                if(V(v_me > V(0))){
                    v_pose({v_env, v_mx, v_my, record({{L"s"_k, v_me}}), formula([=](Arguments ) mutable -> V {
                        v_gm.invoke(L"r"_k, {(v_mx + (v_M * V(0.008))), (v_my + (v_M * V(0.01))), v_mw2, v_mh, v_sc[L"dim"_k], V(0.7)});
                        v_gm.invoke(L"r"_k, {v_mx, v_my, v_mw2, v_mh, v_menu});
                        v_gm.invoke(L"rs"_k, {v_mx, v_my, v_mw2, v_mh, V(0), v_min, (v_lw * V(1.5))});
                        V v_hot = minimum({V(2), V(std::floor(((maximum({V(0), ((v_lt - V(0.8)) - (V(0.12) * v_L))}) / V(0.35))).number()))});
                        V v_labs = (v_isLatinT({v_txt}) ? list({L"Copy"_v, L"Cut"_v, L"Search…"_v}) : list({L"コピー"_v, L"切り取り"_v, L"検索…"_v}));
                        V v_keys = list({L"Ctrl+C"_v, L"Ctrl+X"_v, L""_v});
                        v_labs.invoke(L"forEach"_k, {formula([&](Arguments args191) mutable -> V {
                            V v_s = args191[0];
                            V v_i = args191[1];
                            V v_ry = ((v_my + (v_M * V(0.008))) + (v_i * v_rh));
                            if(V(v_i == v_hot)){
                                v_gm.invoke(L"r"_k, {(v_mx + (v_lw * V(2))), v_ry, (v_mw2 - (v_lw * V(4))), v_rh, v_accOn({v_sc, v_menu})});
                            }
                            V v_c = (V(v_i == v_hot) ? v_onCol({v_sc, v_accOn({v_sc, v_menu})}) : v_min);
                            v_gm.invoke(L"t"_k, {v_s, (v_mx + (v_rh * V(0.5))), (v_ry + (v_rh / V(2))), record({{L"color"_k, v_c}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_rh * V(0.44))}, {L"track"_k, V(0.04)}})});
                            v_gm.invoke(L"t"_k, {v_keys[v_i], ((v_mx + v_mw2) - (v_rh * V(0.4))), (v_ry + (v_rh / V(2))), record({{L"color"_k, v_c}, {L"align"_k, L"right"_v}, {L"size"_k, (v_rh * V(0.34))}, {L"alpha"_k, V(0.7)}})});
                            return {};
                        })});
                        return {};
                    })});
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"xcRadio"_v, record({
        {L"name"_k, L"ラジオ"_v},
        {L"en"_k, L"Transistor Radio"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args192) mutable -> V {
            V v_rng = args192[0];
            V v_cut = args192[1];
            V v_st = args192[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v, L"display"_v})})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"paper"_v, L"accent"_v, L"ink"_v})})}, {L"f"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.85)})}, {L"ant"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"render"_k, formula([=](Arguments args193) mutable -> V {
            V v_env = args193[0];
            V item194 = v_base({v_env});
            V v_W = item194[L"W"_k];
            V v_H = item194[L"H"_k];
            V v_sc = item194[L"sc"_k];
            V v_cut = item194[L"cut"_k];
            V v_Pm = item194[L"Pm"_k];
            V v_lt = item194[L"lt"_k];
            V v_M = item194[L"M"_k];
            V v_port = item194[L"port"_k];
            V v_txt = item194[L"txt"_k];
            V v_out = item194[L"out"_k];
            V v_lw = item194[L"lw"_k];
            V v_ls = item194[L"ls"_k];
            V v_bw = (v_W * V(0.88));
            V v_bh = (v_H * (v_port ? V(0.66) : V(0.72)));
            V v_x0 = ((v_W - v_bw) / V(2));
            V v_y0 = (((v_H - v_bh) / V(2)) + (v_H * V(0.035)));
            V v_m = minimum({v_bw, v_bh});
            V v_body = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_on = v_onCol({v_sc, v_body});
            V v_dk = root[L"mix"_k]({v_body, v_on, V(0.8)});
            V v_mid = root[L"mix"_k]({v_body, v_on, V(0.3)});
            V v_ac = v_accOn({v_sc, v_dk});
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_fl = ([&](V t)->V{return bool(t) ? V(!v_port) : t;})(v_Pm[L"flip"_k]);
            V v_spw = (v_bw * V(0.27));
            V v_rx0 = (v_port ? (v_x0 + (v_bw * V(0.06))) : (v_fl ? (v_x0 + (v_bw * V(0.04))) : (v_x0 + (v_bw * V(0.3)))));
            V v_rw = (v_port ? (v_bw * V(0.88)) : (v_bw * V(0.66)));
            V v_ty = (v_y0 + (v_bh * (v_port ? V(0.06) : V(0.09))));
            V v_thh = (v_bh * (v_port ? V(0.09) : V(0.15)));
            V v_wy = ((v_ty + v_thh) + (v_bh * V(0.04)));
            V v_wh = (v_port ? (v_bh * V(0.42)) : (v_bh * V(0.5)));
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"dy"_k, (((V(1) - v_e) * v_H) * V(0.06))}}), formula([=](Arguments ) mutable -> V {
                V v_ae = v_inE({v_env, V(0.6), V(0.25)});
                V v_axp = (v_x0 + (v_bw * (V(v_Pm[L"ant"_k] > V(0)) ? V(0.88) : V(0.12))));
                v_g.invoke(L"l"_k, {v_axp, (v_y0 + V(2)), (v_axp + (((v_Pm[L"ant"_k] * v_bw) * V(0.06)) * v_ae)), (v_y0 - ((v_H * V(0.085)) * v_ae)), v_mid, (v_lw * V(3))});
                v_g.invoke(L"c"_k, {(v_axp + (((v_Pm[L"ant"_k] * v_bw) * V(0.06)) * v_ae)), (v_y0 - ((v_H * V(0.085)) * v_ae)), (v_lw * V(4)), v_mid});
                v_g.invoke(L"rr"_k, {v_x0, v_y0, v_bw, v_bh, (v_m * V(0.06)), v_body});
                v_g.invoke(L"rr"_k, {v_rx0, v_ty, v_rw, v_thh, (v_thh * V(0.12)), v_dk});
                V v_don = v_onCol({v_sc, v_dk});
                for(V v_i = V(0); V(v_i <= V(32)); (v_i++)){
                    verifyBudget();
                    V v_x = (v_rx0 + (v_rw * (V(0.04) + ((V(0.92) * v_i) / V(32)))));
                    V v_mj = V((v_i % V(4)) == V(0));
                    v_g.invoke(L"l"_k, {v_x, (v_ty + (v_thh * (v_mj ? V(0.42) : V(0.56)))), v_x, (v_ty + (v_thh * V(0.8))), v_don, (v_lw * (v_mj ? V(1.6) : V(1))), (v_mj ? V(0.9) : V(0.5))});
                    if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V((v_i % V(8)) == V(0));})(V(!v_port)) : t;})(v_mj)){
                        v_g.invoke(L"t"_k, {string((V(76) + v_i)), v_x, (v_ty + (v_thh * V(0.24))), record({{L"color"_k, v_don}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({(v_ls * V(0.85)), (v_thh * V(0.24))})}, {L"track"_k, V(0)}, {L"alpha"_k, V(0.8)}})});
                    }
                }
                V v_tk = root[L"clamp"_k]({((v_lt - V(0.15)) / V(0.9))});
                V v_nf = (root[L"lerp"_k]({V(0.02), v_Pm[L"f"_k], v_E[L"inOutCubic"_k]({v_tk})}) + (V(v_tk < V(1)) ? ((V(std::sin(((v_tk * V(30))).number())) * V(0.03)) * (V(1) - v_tk)) : (root[L"noise1"_k]({(v_env[L"ltb"_k] * V(1.5)), v_cut[L"seed"_k]}) * V(0.004))));
                V v_nx = (v_rx0 + (v_rw * (V(0.04) + (V(0.92) * root[L"clamp"_k]({v_nf})))));
                v_g.invoke(L"r"_k, {(v_nx - (v_lw * V(1.5))), (v_ty + (v_thh * V(0.06))), (v_lw * V(3)), (v_thh * V(0.88)), v_ac});
                v_g.invoke(L"rr"_k, {v_rx0, v_wy, v_rw, v_wh, (v_m * V(0.02)), v_dk});
                v_g.invoke(L"r"_k, {(v_rx0 + (v_lw * V(4))), (v_wy + (v_lw * V(4))), (v_rw - (v_lw * V(8))), (v_wh - (v_lw * V(8))), v_sc[L"bg"_k], root[L"clamp"_k]({((v_lt - V(0.15)) / V(0.2))})});
                V v_scx = (v_port ? (v_x0 + (v_bw * V(0.27))) : (v_fl ? (v_x0 + (v_bw * V(0.84))) : (v_x0 + (v_bw * V(0.16)))));
                V v_scy = (v_port ? (v_y0 + (v_bh * V(0.8))) : (v_y0 + (v_bh * V(0.5))));
                V v_sr = (v_port ? minimum({(v_bh * V(0.14)), (v_bw * V(0.2))}) : minimum({(v_spw * V(0.42)), (v_bh * V(0.36))}));
                V v_nd = V(9);
                V v_dp = ((v_sr * V(2)) / v_nd);
                for(V v_i = V(0); V(v_i < v_nd); (v_i++)){
                    verifyBudget();
                    for(V v_j = V(0); V(v_j < v_nd); (v_j++)){
                        verifyBudget();
                        V v_dx = ((v_i - ((v_nd - V(1)) / V(2))) * v_dp);
                        V v_dy = ((v_j - ((v_nd - V(1)) / V(2))) * v_dp);
                        V v_d = V(std::hypot((v_dx).number(), (v_dy).number()));
                        if(V(v_d > v_sr)){
                            continue;
                        }
                        if(V(v_lt < (V(0.15) + ((v_d / v_sr) * V(0.25))))){
                            continue;
                        }
                        v_g.invoke(L"c"_k, {(v_scx + v_dx), (v_scy + v_dy), ((v_dp * V(0.26)) * (V(1) + (([&](V t)->V{return bool(t) ? t : V(0);})(v_env[L"energy"_k]) * V(0.3)))), v_dk});
                    }
                }
                V v_ky = (v_port ? (v_y0 + (v_bh * V(0.8))) : ((v_wy + v_wh) + ((((v_y0 + v_bh) - v_wy) - v_wh) / V(2))));
                V v_kr = (v_port ? (v_bh * V(0.055)) : minimum({((((v_y0 + v_bh) - v_wy) - v_wh) * V(0.3)), (v_bh * V(0.07))}));
                list({list({(v_port ? (v_x0 + (v_bw * V(0.62))) : (v_rx0 + (v_rw * V(0.72)))), (v_nf * V(5)), L"TUNE"_v}), list({(v_port ? (v_x0 + (v_bw * V(0.84))) : (v_rx0 + (v_rw * V(0.92)))), (V(0.8) + (V(std::sin(((v_env[L"ltb"_k] * V(0.7))).number())) * V(0.2))), L"VOL"_v})}).invoke(L"forEach"_k, {formula([&](Arguments args196) mutable -> V {
                    V item197 = args196[0];
                    V v_kx = item197[0u];
                    V v_a = item197[1u];
                    V v_lab = item197[2u];
                    V v_i = args196[1];
                    v_g.invoke(L"c"_k, {v_kx, v_ky, (v_kr * v_inB({v_env, V(0.3), (V(0.2) + (v_i * V(0.08)))})), v_dk});
                    v_g.invoke(L"l"_k, {v_kx, v_ky, (v_kx + ((V(std::cos((v_a).number())) * v_kr) * V(0.85))), (v_ky + ((V(std::sin((v_a).number())) * v_kr) * V(0.85))), v_don, (v_lw * V(2.5))});
                    v_g.invoke(L"t"_k, {v_lab, (v_kx - (v_kr * V(1.4))), v_ky, record({{L"color"_k, v_on}, {L"align"_k, L"right"_v}, {L"size"_k, minimum({(v_ls * V(0.85)), (v_kr * V(0.5))})}, {L"alpha"_k, V(0.75)}})});
                    return {};
                })});
                if(V(!v_port)){
                    V v_sx = (v_rx0 + (v_rw * V(0.02)));
                    V v_swd = (v_rw * V(0.16));
                    v_g.invoke(L"rr"_k, {v_sx, (v_ky - (v_kr * V(0.42))), v_swd, (v_kr * V(0.84)), (v_kr * V(0.42)), v_mid});
                    v_g.invoke(L"rr"_k, {(v_sx + (V(v_env[L"pOut"_k] > V(0)) ? V(0) : (v_swd * V(0.5)))), (v_ky - (v_kr * V(0.42))), (v_swd * V(0.5)), (v_kr * V(0.84)), (v_kr * V(0.42)), v_dk});
                    v_g.invoke(L"t"_k, {L"AM  FM"_v, ((v_sx + v_swd) + (v_kr * V(0.4))), v_ky, record({{L"color"_k, v_on}, {L"size"_k, minimum({(v_ls * V(0.85)), (v_kr * V(0.5))})}, {L"alpha"_k, V(0.75)}})});
                }
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_rx0 + (v_rw / V(2))), (v_wy + (v_wh / V(2))), (v_rw * V(0.88)), (v_wh * V(0.76)), v_sc[L"fg"_k], V(nullptr), (v_port ? V(4) : V(3)), (v_wh * V(0.5))});
            })});
        })}
    })});
    v_reg({L"xcFloppy"_v, record({
        {L"name"_k, L"フロッピー"_v},
        {L"en"_k, L"Floppy Disk"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args198) mutable -> V {
            V v_rng = args198[0];
            V v_cut = args198[1];
            V v_st = args198[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"ink"_v})})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({V(0), (-V(3)), V(3), V(0)})})}, {L"from"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"ruled"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args199) mutable -> V {
            V v_env = args199[0];
            V item200 = v_base({v_env});
            V v_W = item200[L"W"_k];
            V v_H = item200[L"H"_k];
            V v_sc = item200[L"sc"_k];
            V v_cut = item200[L"cut"_k];
            V v_Pm = item200[L"Pm"_k];
            V v_lt = item200[L"lt"_k];
            V v_M = item200[L"M"_k];
            V v_port = item200[L"port"_k];
            V v_txt = item200[L"txt"_k];
            V v_out = item200[L"out"_k];
            V v_lw = item200[L"lw"_k];
            V v_ls = item200[L"ls"_k];
            V v_no = item200[L"no"_k];
            V v_s = minimum({(v_W * V(0.86)), (v_H * V(0.84))});
            V v_x0 = ((v_W - v_s) / V(2));
            V v_y0 = ((v_H - v_s) / V(2));
            V v_cc = (v_s * V(0.07));
            V v_body = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_on = v_onCol({v_sc, v_body});
            V v_dk = root[L"mix"_k]({v_body, v_on, V(0.22)});
            V v_metal = root[L"mix"_k]({v_body, v_on, V(0.62)});
            V v_lab = root[L"mix"_k]({v_on, v_body, V(0.06)});
            V v_ink = v_onCol({v_sc, v_lab});
            V v_ac = v_accOn({v_sc, v_lab});
            V v_faint = root[L"mix"_k]({v_lab, v_ink, V(0.2)});
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (root[L"clamp"_k]({(v_lt / V(0.12))}) * v_out)});
            return v_pose({v_env, (v_W / V(2)), (v_H / V(2)), record({{L"dx"_k, (((v_Pm[L"from"_k] * (V(1) - v_e)) * v_W) * V(0.7))}, {L"rot"_k, (v_Pm[L"tilt"_k] + ((v_Pm[L"from"_k] * (V(1) - v_e)) * V(8)))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"p"_k, {list({list({v_x0, v_y0}), list({((v_x0 + v_s) - v_cc), v_y0}), list({(v_x0 + v_s), (v_y0 + v_cc)}), list({(v_x0 + v_s), (v_y0 + v_s)}), list({v_x0, (v_y0 + v_s)})}), v_body});
                V v_sh = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.4)) / V(0.3))})});
                V v_shx = (v_x0 + (v_s * (V(0.2) + (V(0.1) * v_sh))));
                V v_shw = (v_s * V(0.5));
                V v_shh = (v_s * V(0.3));
                v_g.invoke(L"r"_k, {(v_x0 + (v_s * V(0.18))), v_y0, (v_s * V(0.64)), (v_shh * V(1.02)), v_dk});
                v_g.invoke(L"r"_k, {v_shx, v_y0, v_shw, v_shh, v_metal});
                v_g.invoke(L"r"_k, {(v_shx + (v_shw * V(0.62))), (v_y0 + (v_shh * V(0.14))), (v_shw * V(0.2)), (v_shh * V(0.7)), (V(v_sh < V(1)) ? v_body : v_dk)});
                v_g.invoke(L"r"_k, {(v_x0 + (v_s * V(0.04))), (v_y0 + (v_s * V(0.9))), (v_s * V(0.045)), (v_s * V(0.055)), v_dk});
                v_g.invoke(L"r"_k, {(v_x0 + (v_s * V(0.915))), (v_y0 + (v_s * V(0.9))), (v_s * V(0.045)), (v_s * V(0.055)), v_sc[L"bg"_k], V(0.9)});
                V v_lx = (v_x0 + (v_s * V(0.1)));
                V v_ly0 = (v_y0 + (v_s * V(0.4)));
                V v_lw2 = (v_s * V(0.8));
                V v_lh = (v_s * V(0.6));
                v_g.invoke(L"rr"_k, {v_lx, v_ly0, v_lw2, v_lh, (v_s * V(0.015)), v_lab});
                v_g.invoke(L"r"_k, {v_lx, v_ly0, v_lw2, (v_lh * V(0.12)), v_ac});
                v_g.invoke(L"t"_k, {(L"DISK "_v + string(v_pad2({v_no}))), (v_lx + (v_lw2 * V(0.04))), (v_ly0 + (v_lh * V(0.06))), record({{L"color"_k, v_onCol({v_sc, v_ac})}, {L"size"_k, (v_lh * V(0.05))}, {L"track"_k, V(0.2)}})});
                v_g.invoke(L"t"_k, {L"1.44MB"_v, (v_lx + (v_lw2 * V(0.96))), (v_ly0 + (v_lh * V(0.06))), record({{L"color"_k, v_onCol({v_sc, v_ac})}, {L"align"_k, L"right"_v}, {L"size"_k, (v_lh * V(0.05))}})});
                if(v_Pm[L"ruled"_k]){
                    for(V v_i = V(1); V(v_i <= V(4)); (v_i++)){
                        verifyBudget();
                        v_g.invoke(L"l"_k, {(v_lx + (v_lw2 * V(0.04))), (v_ly0 + (v_lh * (V(0.12) + (v_i * V(0.2))))), (v_lx + (v_lw2 * (V(0.04) + (V(0.92) * v_inE({v_env, V(0.5), (V(0.2) + (v_i * V(0.05)))}))))), (v_ly0 + (v_lh * (V(0.12) + (v_i * V(0.2))))), v_faint, v_lw});
                    }
                }
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_ly0 + (v_lh * V(0.55))), (v_lw2 * V(0.88)), (v_lh * V(0.72)), v_ink, V(nullptr), V(3), (v_lh * V(0.42))});
            })});
        })}
    })});
    v_reg({L"xcMegaphone"_v, record({
        {L"name"_k, L"拡声器"_v},
        {L"en"_k, L"Megaphone"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.2)},
        {L"emph"_k, V(1.5)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args202) mutable -> V {
            V v_rng = args202[0];
            V v_cut = args202[1];
            V v_st = args202[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"body"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"rot"_k, v_rng.invoke(L"pick"_k, {list({V(0), (-V(3)), (-V(5))})})}, {L"arcs"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"marks"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args203) mutable -> V {
            V v_env = args203[0];
            V item204 = v_base({v_env});
            V v_W = item204[L"W"_k];
            V v_H = item204[L"H"_k];
            V v_sc = item204[L"sc"_k];
            V v_cut = item204[L"cut"_k];
            V v_Pm = item204[L"Pm"_k];
            V v_lt = item204[L"lt"_k];
            V v_M = item204[L"M"_k];
            V v_port = item204[L"port"_k];
            V v_txt = item204[L"txt"_k];
            V v_out = item204[L"out"_k];
            V v_lw = item204[L"lw"_k];
            V v_ls = item204[L"ls"_k];
            V v_sd = v_Pm[L"side"_k];
            V v_u = (v_M * V(0.135));
            V v_mx = ((v_W / V(2)) - ((v_sd * v_W) * (v_port ? V(0.3) : V(0.37))));
            V v_my = (v_H * (v_port ? V(0.82) : V(0.8)));
            V v_ang = (V(v_sd > V(0)) ? (-V(32)) : (-V(148)));
            V v_ca = V(std::cos(((v_ang * root[L"DEG"_k])).number()));
            V v_sa = V(std::sin(((v_ang * root[L"DEG"_k])).number()));
            V v_cone = v_paperOf({v_sc});
            V v_ac = v_accOn({v_sc, v_sc[L"bg"_k]});
            V v_dk = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.5)});
            V v_e = v_inB({v_env, V(0.4), V(0), V(1.6)});
            V v_g = v_G({v_env, (root[L"clamp"_k]({(v_lt / V(0.1))}) * v_out)});
            V v_shake = (((V(std::sin(((v_env[L"ltb"_k] * V(26))).number())) * V(2.2)) * v_env[L"fx"_k][L"motion"_k]) * (v_env[L"beat"_k] ? maximum({V(0), (V(1) - (v_env[L"beat"_k][L"since"_k] * V(4)))}) : (V((v_env[L"step"_k] % V(6)) < V(2)) ? V(1) : V(0.2))));
            if(V(v_e > V(0))){
                v_pose({v_env, v_mx, v_my, record({{L"rot"_k, ((V(v_sd > V(0)) ? (-V(32)) : V(32)) + v_shake)}, {L"s"_k, v_e}, {L"sx"_k, v_sd}}), formula([=](Arguments ) mutable -> V {
                    v_g.invoke(L"r"_k, {(v_mx - (v_u * V(0.32))), (v_my + (v_u * V(0.1))), (v_u * V(0.2)), (v_u * V(0.62)), v_dk});
                    v_g.invoke(L"rr"_k, {(v_mx - (v_u * V(0.84))), (v_my - (v_u * V(0.27))), (v_u * V(0.4)), (v_u * V(0.54)), (v_u * V(0.08)), v_ac});
                    v_g.invoke(L"p"_k, {list({list({(v_mx - (v_u * V(0.5))), (v_my - (v_u * V(0.22)))}), list({(v_mx + (v_u * V(0.72))), (v_my - (v_u * V(0.62)))}), list({(v_mx + (v_u * V(0.72))), (v_my + (v_u * V(0.62)))}), list({(v_mx - (v_u * V(0.5))), (v_my + (v_u * V(0.22)))})}), v_cone});
                    v_g.invoke(L"rr"_k, {(v_mx + (v_u * V(0.68))), (v_my - (v_u * V(0.72))), (v_u * V(0.16)), (v_u * V(1.44)), (v_u * V(0.06)), v_ac});
                    return {};
                })});
            }
            V v_ox = (v_mx + ((v_ca * v_u) * V(0.95)));
            V v_oy = (v_my + ((v_sa * v_u) * V(0.95)));
            for(V v_i = V(0); V(v_i < v_Pm[L"arcs"_k]); (v_i++)){
                verifyBudget();
                V v_k = (((((v_env[L"ltb"_k] * V(0.9)) + (v_i / v_Pm[L"arcs"_k])) % V(1)) + V(1)) % V(1));
                v_g.invoke(L"arc"_k, {v_ox, v_oy, (v_u * (V(0.5) + (v_k * V(1.9)))), (v_ang - V(30)), (v_ang + V(30)), v_ac, ((v_u * V(0.09)) * (V(1) - (v_k * V(0.5)))), (V(std::sin(((v_k * V(3.141592653589793))).number())) * root[L"clamp"_k]({((v_lt - V(0.2)) / V(0.2))}))});
            }
            V v_tcx = ((v_W / V(2)) + ((v_sd * v_W) * (v_port ? V(0) : V(0.045))));
            V v_tcy = (v_H * (v_port ? V(0.4) : V(0.37)));
            V v_tw = (v_W * (v_port ? V(0.86) : V(0.78)));
            V v_thh = (v_H * (v_port ? V(0.46) : (V(v_W < (v_H * V(1.5))) ? V(0.4) : V(0.46))));
            V v_o = record({{L"lead"_k, V(1.16)}, {L"track"_k, V(0.02)}});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], v_tw, v_thh, v_o, (v_port ? V(4) : V(3))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.34))});
            V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_tcx}, {L"y"_k, v_tcy}, {L"color"_k, v_sc[L"fg"_k]}, {L"rot"_k, (v_Pm[L"rot"_k] * v_sd)}}), v_o});
            if(v_Pm[L"marks"_k]){
                V v_m = root[L"measure"_k]({v_it});
                V v_qx = (v_tcx + (v_sd * ((v_m[L"w"_k] / V(2)) + (v_size * V(0.12)))));
                V v_qy = ((v_tcy - (v_m[L"h"_k] / V(2))) - (v_size * V(0.02)));
                for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                    verifyBudget();
                    V v_a = (((-V(90)) + (v_sd * (V(10) + (v_i * V(28))))) * root[L"DEG"_k]);
                    V v_ke = v_inE({v_env, V(0.3), (V(0.3) + (v_i * V(0.05)))});
                    V v_r0 = (v_size * V(0.1));
                    V v_r1 = (v_size * (V(0.1) + (V(0.22) * v_ke)));
                    if(([&](V t)->V{return bool(t) ? V((v_qy + (V(std::sin((v_a).number())) * v_r1)) > (v_H * V(0.03))) : t;})(V(V(std::abs((((v_qx + (V(std::cos((v_a).number())) * v_r1)) - (v_W / V(2)))).number())) < (v_W * V(0.48))))){
                        v_g.invoke(L"l"_k, {(v_qx + (V(std::cos((v_a).number())) * v_r0)), (v_qy + (V(std::sin((v_a).number())) * v_r0)), (v_qx + (V(std::cos((v_a).number())) * v_r1)), (v_qy + (V(std::sin((v_a).number())) * v_r1)), v_ac, maximum({(v_lw * V(3)), (v_size * V(0.035))})});
                    }
                }
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xcBunting"_v, record({
        {L"name"_k, L"ガーランド"_v},
        {L"en"_k, L"Party Bunting"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args206) mutable -> V {
            V v_n = args206[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args207) mutable -> V {
            V v_rng = args207[0];
            V v_cut = args207[1];
            V v_st = args207[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"tri"_v, L"tri"_v, L"tail"_v, L"sq"_v})})}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}, {L"mono"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"render"_k, formula([=](Arguments args208) mutable -> V {
            V v_env = args208[0];
            V item209 = v_base({v_env});
            V v_W = item209[L"W"_k];
            V v_H = item209[L"H"_k];
            V v_sc = item209[L"sc"_k];
            V v_cut = item209[L"cut"_k];
            V v_Pm = item209[L"Pm"_k];
            V v_lt = item209[L"lt"_k];
            V v_M = item209[L"M"_k];
            V v_port = item209[L"port"_k];
            V v_txt = item209[L"txt"_k];
            V v_out = item209[L"out"_k];
            V v_lw = item209[L"lw"_k];
            V v_ls = item209[L"ls"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_maxPer = (v_port ? V(5) : V(8));
            V v_rows = maximum({V(1), V(std::ceil(((v_n / v_maxPer)).number()))});
            V v_lines = v_toLines({v_txt, v_rows}).invoke(L"map"_k, {formula([&](Arguments args210) mutable -> V {
                V v_s = args210[0];
                return flatten({v_s.invoke(L"trim"_k)});
            })});
            if(v_lines.invoke(L"some"_k, {formula([&](Arguments args211) mutable -> V {
                V v_a = args211[0];
                return V(v_a[L"length"_k] > (v_maxPer + V(1)));
            })})){
                (v_lines = v_chunkRows({v_txt, v_maxPer}));
            }
            V v_R2 = v_lines[L"length"_k];
            V v_maxC = maximum(flatten({v_lines.invoke(L"map"_k, {formula([&](Arguments args212) mutable -> V {
                V v_a = args212[0];
                return v_a[L"length"_k];
            })})}).items());
            V v_rowH = ((v_H * V(0.84)) / v_R2);
            V v_pitch = minimum({((v_W * V(0.88)) / (v_maxC + V(0.4))), ((v_rowH * V(0.8)) / V(1.55)), (v_M * V(0.3))});
            V v_fw = (v_pitch * V(0.88));
            V v_tri = V(v_Pm[L"shape"_k] == L"tri"_v);
            V v_fh = (v_pitch * (v_tri ? V(1.25) : V(1.12)));
            V v_sag = (v_pitch * V(0.3));
            V v_plates = list({v_paperOf({v_sc}), v_pickPlate({v_sc, L"accent"_v}), v_pickPlate({v_sc, L"ink"_v})});
            V v_strc = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.55)});
            V v_g0 = v_G({v_env, v_out});
            V v_bb = V(nullptr);
            V v_gi = V(0);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args213) mutable -> V {
                V v_chs = args213[0];
                V v_r = args213[1];
                V v_c = v_chs[L"length"_k];
                V v_half = (((v_c * v_pitch) / V(2)) + (v_pitch * V(0.45)));
                V v_yT = (((v_H * V(0.08)) + (v_r * v_rowH)) + ((v_rowH - (v_sag + v_fh)) / V(2)));
                V v_ys = formula([=](Arguments args214) mutable -> V {
                    V v_x = args214[0];
                    return (v_yT + (v_sag * (V(1) - V(std::pow((((v_x - (v_W / V(2))) / v_half)).number(), (V(2)).number())))));
                });
                V v_pts = list({});
                for(V v_k = V(0); V(v_k <= V(24)); (v_k++)){
                    verifyBudget();
                    V v_x = (((v_W / V(2)) - v_half) + (((V(2) * v_half) * v_k) / V(24)));
                    v_pts.invoke(L"push"_k, {list({v_x, v_ys({v_x})})});
                }
                if(V(v_out > V(0))){
                    v_env.invoke(L"polyPartial"_k, {v_pts, v_inE({v_env, V(0.5), (v_r * V(0.08))}), v_strc, (v_lw * V(2.5)), v_out, V(false)});
                }
                v_chs.invoke(L"forEach"_k, {formula([&](Arguments args215) mutable -> V {
                    V v_ch = args215[0];
                    V v_i = args215[1];
                    if(v_isSp({v_ch})){
                        return V{};
                    }
                    V v_x = ((v_W / V(2)) + ((v_i - ((v_c - V(1)) / V(2))) * v_pitch));
                    V v_ya = v_ys({v_x});
                    V v_d = ((V(0.1) + (v_r * V(0.08))) + (v_i * V(0.035)));
                    V v_fe = v_inB({v_env, V(0.4), v_d, V(1.6)});
                    V v_plate = v_plates[(v_Pm[L"mono"_k] ? v_Pm[L"c"_k] : ((v_gi + v_Pm[L"c"_k]) % V(3)))];
                    V v_ink = v_onCol({v_sc, v_plate});
                    V v_g = v_G({v_env, (root[L"clamp"_k]({((v_lt - v_d) / V(0.08))}) * v_out)});
                    V v_my = (v_gi++);
                    V v_slope = (V(std::atan2(((v_ys({(v_x + V(1))}) - v_ys({(v_x - V(1))}))).number(), (V(2)).number())) / root[L"DEG"_k]);
                    V v_b = v_pose({v_env, v_x, v_ya, record({{L"rot"_k, ((v_slope * V(0.6)) + ((V(std::sin(((((v_env[L"ltb"_k] * V(1.7)) + (v_i * V(0.8))) + v_r)).number())) * V(3.5)) * v_env[L"fx"_k][L"motion"_k]))}, {L"sy"_k, maximum({V(0.02), v_fe})}}), formula([=](Arguments ) mutable -> V {
                        if(v_tri){
                            v_g.invoke(L"p"_k, {list({list({(v_x - (v_fw / V(2))), v_ya}), list({(v_x + (v_fw / V(2))), v_ya}), list({v_x, (v_ya + v_fh)})}), v_plate});
                        }else{
                            if(V(v_Pm[L"shape"_k] == L"tail"_v)){
                                v_g.invoke(L"p"_k, {list({list({(v_x - (v_fw / V(2))), v_ya}), list({(v_x + (v_fw / V(2))), v_ya}), list({(v_x + (v_fw / V(2))), (v_ya + v_fh)}), list({v_x, (v_ya + (v_fh * V(0.8)))}), list({(v_x - (v_fw / V(2))), (v_ya + v_fh)})}), v_plate});
                            }else{
                                v_g.invoke(L"r"_k, {(v_x - (v_fw / V(2))), v_ya, v_fw, (v_fh * V(0.92)), v_plate});
                            }
                        }
                        return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_fw * (v_tri ? V(0.5) : V(0.66)))}, {L"x"_k, v_x}, {L"y"_k, (v_ya + (v_fh * (v_tri ? V(0.31) : V(0.42))))}, {L"color"_k, v_ink}, {L"mi"_k, v_my}})});
                    })});
                    (v_bb = root[L"unionBB"_k]({v_bb, v_b}));
                    return {};
                })});
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xcDrawers"_v, record({
        {L"name"_k, L"引き出し"_v},
        {L"en"_k, L"Filing Drawers"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args217) mutable -> V {
            V v_rng = args217[0];
            V v_cut = args217[1];
            V v_st = args217[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v, L"display"_v})})})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"paper"_v})})}, {L"handle"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"cup"_v})})}, {L"pull"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}});
        })},
        {L"render"_k, formula([=](Arguments args218) mutable -> V {
            V v_env = args218[0];
            V item219 = v_base({v_env});
            V v_W = item219[L"W"_k];
            V v_H = item219[L"H"_k];
            V v_sc = item219[L"sc"_k];
            V v_cut = item219[L"cut"_k];
            V v_Pm = item219[L"Pm"_k];
            V v_lt = item219[L"lt"_k];
            V v_M = item219[L"M"_k];
            V v_port = item219[L"port"_k];
            V v_txt = item219[L"txt"_k];
            V v_out = item219[L"out"_k];
            V v_lw = item219[L"lw"_k];
            V v_ls = item219[L"ls"_k];
            V v_no = item219[L"no"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_L = (v_port ? (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(8)) ? V(2) : (V(v_n <= V(12)) ? V(3) : V(4)))) : (V(v_n <= V(6)) ? V(1) : (V(v_n <= V(11)) ? V(2) : V(3))));
            V v_lines = v_toLines({v_txt, v_L});
            V v_k = v_lines[L"length"_k];
            V v_T = maximum({V(3), v_k});
            V v_first = V(std::floor((((v_T - v_k) / V(2))).number()));
            V v_o = record({{L"track"_k, V(0.03)}});
            V v_cw = (v_W * (v_port ? V(0.86) : V(0.72)));
            V v_ch = (v_H * V(0.86));
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_pd = (v_M * V(0.022));
            V v_dh = ((v_ch - (v_pd * (v_T + V(1)))) / v_T);
            V v_dwd = (v_cw - (v_pd * V(2)));
            V v_body = v_pickPlate({v_sc, v_Pm[L"c"_k]});
            V v_on = v_onCol({v_sc, v_body});
            V v_front = root[L"mix"_k]({v_body, v_on, V(0.1)});
            V v_metal = root[L"mix"_k]({v_body, v_on, V(0.55)});
            V v_lab = root[L"mix"_k]({v_on, v_body, V(0.05)});
            V v_ink = v_onCol({v_sc, v_lab});
            V v_faint = root[L"mix"_k]({v_lab, v_ink, V(0.25)});
            V v_size = minimum(flatten({v_lines.invoke(L"map"_k, {formula([&](Arguments args220) mutable -> V {
                V v_s = args220[0];
                return root[L"fitSize"_k]({v_s, v_Pm[L"font"_k], (v_dwd * V(0.78)), (v_dh * V(0.5)), v_o});
            })}), list({(v_dh * V(0.5))})}).items());
            V v_g0 = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            v_g0.invoke(L"rr"_k, {v_x0, v_y0, v_cw, v_ch, (v_M * V(0.015)), v_body});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < v_T); (v_i++)){
                verifyBudget();
                V v_li = (v_i - v_first);
                V v_has = ([&](V t)->V{return bool(t) ? V(v_li < v_k) : t;})(V(v_li >= V(0)));
                V v_d = (V(0.08) + (v_i * V(0.09)));
                V v_e = v_inE({v_env, V(0.45), v_d});
                V v_g = v_G({v_env, (root[L"clamp"_k]({((v_lt - v_d) / V(0.1))}) * v_out)});
                V v_dy0 = ((v_y0 + v_pd) + (v_i * (v_dh + v_pd)));
                V v_cx = (v_W / V(2));
                V v_cy = (v_dy0 + (v_dh / V(2)));
                V v_pulled = ([&](V t)->V{return bool(t) ? V(v_li == (v_Pm[L"pull"_k] % v_k)) : t;})(v_has);
                V v_sc2 = ((V(1) + ((V(1) - v_e) * V(0.12))) + (v_pulled ? V(0.025) : V(0)));
                V v_b = v_pose({v_env, v_cx, v_cy, record({{L"s"_k, v_sc2}}), formula([=](Arguments ) mutable -> V {
                    if(([&](V t)->V{return bool(t) ? t : V(v_e < V(1));})(v_pulled)){
                        v_g.invoke(L"r"_k, {((v_x0 + v_pd) + (v_M * V(0.006))), (v_dy0 + (v_M * V(0.01))), v_dwd, v_dh, v_sc[L"dim"_k], V(0.7)});
                    }
                    v_g.invoke(L"r"_k, {(v_x0 + v_pd), v_dy0, v_dwd, v_dh, v_front});
                    v_g.invoke(L"rs"_k, {(v_x0 + v_pd), v_dy0, v_dwd, v_dh, V(0), v_on, v_lw, V(0.35)});
                    V v_tw = (v_has ? root[L"measure"_k]({assign({record({{L"text"_k, v_lines[v_li]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})})[L"w"_k] : (v_dwd * V(0.2)));
                    V v_hw = maximum({(v_tw + (v_size * V(1.1))), (v_dwd * V(0.24))});
                    V v_hh = maximum({(v_size * V(1.5)), (v_dh * V(0.3))});
                    V v_hy = ((v_dy0 + (v_dh * V(0.42))) - (v_hh / V(2)));
                    v_g.invoke(L"r"_k, {(v_cx - (v_hw / V(2))), v_hy, v_hw, v_hh, v_lab});
                    v_g.invoke(L"rs"_k, {(v_cx - (v_hw / V(2))), v_hy, v_hw, v_hh, V(0), v_metal, maximum({(v_lw * V(2)), (v_dh * V(0.02))})});
                    V v_ky = (v_dy0 + (v_dh * V(0.86)));
                    V v_kw = minimum({(v_dwd * V(0.16)), (v_dh * V(0.9))});
                    if(V(v_Pm[L"handle"_k] == L"bar"_v)){
                        v_g.invoke(L"rr"_k, {(v_cx - (v_kw / V(2))), (v_ky - (v_dh * V(0.03))), v_kw, (v_dh * V(0.06)), (v_dh * V(0.03)), v_metal});
                    }else{
                        v_g.invoke(L"arc"_k, {v_cx, (v_ky - (v_dh * V(0.05))), (v_kw * V(0.3)), V(10), V(170), v_metal, (v_dh * V(0.05))});
                    }
                    if(V(!v_has)){
                        v_g.invoke(L"r"_k, {(v_cx - (v_hw * V(0.3))), ((v_hy + (v_hh / V(2))) - (v_hh * V(0.08))), (v_hw * V(0.6)), (v_hh * V(0.16)), v_faint, V(1.5)});
                        return V(nullptr);
                    }
                    return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_lines[v_li]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, (v_hy + (v_hh / V(2)))}, {L"color"_k, v_ink}, {L"mi"_k, v_li}}), v_o})});
                })});
                (v_bb = root[L"unionBB"_k]({v_bb, v_b}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xcPoll"_v, record({
        {L"name"_k, L"アンケート"_v},
        {L"en"_k, L"Poll Card"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"graphic"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args222) mutable -> V {
            V v_rng = args222[0];
            V v_cut = args222[1];
            V v_st = args222[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"card"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"p"_k, list({v_rng.invoke(L"range"_k, {V(0.2), V(1)}), v_rng.invoke(L"range"_k, {V(0.2), V(1)}), v_rng.invoke(L"range"_k, {V(0.2), V(1)})})}, {L"votes"_k, v_rng.invoke(L"int"_k, {V(120), V(9800)})}});
        })},
        {L"render"_k, formula([=](Arguments args223) mutable -> V {
            V v_env = args223[0];
            V item224 = v_base({v_env});
            V v_W = item224[L"W"_k];
            V v_H = item224[L"H"_k];
            V v_sc = item224[L"sc"_k];
            V v_cut = item224[L"cut"_k];
            V v_Pm = item224[L"Pm"_k];
            V v_lt = item224[L"lt"_k];
            V v_M = item224[L"M"_k];
            V v_port = item224[L"port"_k];
            V v_txt = item224[L"txt"_k];
            V v_out = item224[L"out"_k];
            V v_lw = item224[L"lw"_k];
            V v_ls = item224[L"ls"_k];
            V v_cw = (v_W * V(0.86));
            V v_ch = (v_H * (v_port ? V(0.76) : V(0.84)));
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_win = (v_Pm[L"card"_k] ? v_paperOf({v_sc}) : v_sc[L"bg"_k]);
            V v_ink = (v_Pm[L"card"_k] ? v_onCol({v_sc, v_win}) : v_sc[L"fg"_k]);
            V v_faint = root[L"mix"_k]({v_win, v_ink, V(0.14)});
            V v_ac = v_accOn({v_sc, v_win});
            V v_mid = root[L"mix"_k]({v_win, v_ink, V(0.4)});
            V v_e = v_inE({v_env, V(0.45)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_no = v_Pm[L"n"_k];
            V v_ps = v_Pm[L"p"_k].invoke(L"slice"_k, {V(0), v_no});
            V v_tot = v_ps.invoke(L"reduce"_k, {formula([&](Arguments args225) mutable -> V {
                V v_a = args225[0];
                V v_b = args225[1];
                return (v_a + v_b);
            }), V(0)});
            V v_win2 = v_ps.invoke(L"indexOf"_k, {maximum(flatten({v_ps}).items())});
            if(v_Pm[L"card"_k]){
                v_g.invoke(L"rr"_k, {v_x0, (v_y0 + (((V(1) - v_e) * v_M) * V(0.04))), v_cw, v_ch, (v_M * V(0.035)), v_win});
            }
            V v_oy0 = (v_y0 + (v_ch * (v_port ? V(0.48) : V(0.5))));
            V v_oh = ((v_ch * (v_port ? V(0.4) : V(0.38))) / v_no);
            V v_bx = (v_x0 + (v_cw * V(0.07)));
            V v_bw = (v_cw * V(0.86));
            V v_bh = minimum({(v_oh * V(0.7)), (v_M * V(0.11))});
            for(V v_i = V(0); V(v_i < v_no); (v_i++)){
                verifyBudget();
                V v_by = (v_oy0 + (v_i * v_oh));
                V v_d = (V(0.3) + (v_i * V(0.1)));
                V v_fe = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - v_d) / V(0.7))})});
                V v_pct = (v_ps[v_i] / v_tot);
                V v_isW = V(v_i == v_win2);
                V v_fc = (v_isW ? v_ac : v_mid);
                V v_be = v_inE({v_env, V(0.4), (V(0.15) + (v_i * V(0.07)))});
                v_g.invoke(L"rr"_k, {v_bx, v_by, (v_bw * v_be), v_bh, (v_bh * V(0.22)), v_faint});
                v_g.invoke(L"rr"_k, {v_bx, v_by, (maximum({(v_bh * V(0.44)), ((v_bw * v_pct) * v_fe)}) * (V(v_be > V(0)) ? V(1) : V(0))), v_bh, (v_bh * V(0.22)), v_fc, root[L"clamp"_k]({((v_lt - v_d) / V(0.1))})});
                V v_on = (V(((v_pct * v_fe) * v_bw) > (v_bw * V(0.3))) ? v_onCol({v_sc, v_fc}) : v_ink);
                v_g.invoke(L"r"_k, {(v_bx + (v_bh * V(0.4))), ((v_by + (v_bh / V(2))) - (v_bh * V(0.09))), ((v_bw * (V(0.12) + (V(0.1) * root[L"r"_k]({v_cut[L"seed"_k], v_i, V(3)})))) * v_be), (v_bh * V(0.18)), v_on, V(0.85)});
                v_g.invoke(L"t"_k, {(L""_v + string(round(((v_pct * v_fe) * V(100)))) + L"%"_v), ((v_bx + v_bw) - (v_bh * V(0.35))), (v_by + (v_bh / V(2))), record({{L"color"_k, v_ink}, {L"align"_k, L"right"_v}, {L"size"_k, (v_bh * V(0.36))}, {L"track"_k, V(0.02)}, {L"alpha"_k, root[L"clamp"_k]({((v_lt - v_d) / V(0.15))})}})});
                if(([&](V t)->V{return bool(t) ? V(v_fe >= V(1)) : t;})(v_isW)){
                    V v_kx = ((v_bx + (v_bw * v_pct)) - (v_bh * V(0.5)));
                    V v_ku = (v_bh * V(0.15));
                    V v_kc = v_onCol({v_sc, v_fc});
                    if(V(v_pct > V(0.34))){
                        v_g.invoke(L"pl"_k, {list({list({(v_kx - v_ku), (v_by + (v_bh / V(2)))}), list({(v_kx - (v_ku * V(0.2))), ((v_by + (v_bh / V(2))) + (v_ku * V(0.8)))}), list({(v_kx + (v_ku * V(1.1))), ((v_by + (v_bh / V(2))) - (v_ku * V(0.9)))})}), v_kc, (v_lw * V(3))});
                    }
                }
            }
            v_g.invoke(L"t"_k, {(L""_v + string(round((v_Pm[L"votes"_k] * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.3)) / V(0.9))})}))).invoke(L"toLocaleString"_k, {L"en-US"_v})) + L" VOTES"_v), v_bx, (v_y0 + (v_ch * V(0.94))), record({{L"color"_k, v_ink}, {L"size"_k, v_ls}, {L"alpha"_k, (V(0.7) * v_inC({v_env, V(0.3), V(0.3)}))}})});
            v_g.invoke(L"t"_k, {(L""_v + string((V(1) + (root[L"h"_k]({v_cut[L"seed"_k], V(2)}) % V(23)))) + L"H LEFT"_v), (v_bx + v_bw), (v_y0 + (v_ch * V(0.94))), record({{L"color"_k, v_ink}, {L"align"_k, L"right"_v}, {L"size"_k, v_ls}, {L"alpha"_k, (V(0.7) * v_inC({v_env, V(0.3), V(0.3)}))}})});
            v_g.invoke(L"t"_k, {L"Q."_v, v_bx, (v_y0 + (v_ch * V(0.075))), record({{L"color"_k, v_ac}, {L"size"_k, (v_ls * V(1.5))}, {L"track"_k, V(0)}, {L"alpha"_k, v_inC({v_env, V(0.3), V(0.2)})}})});
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_y0 + (v_ch * (v_port ? V(0.27) : V(0.28)))), v_bw, (v_ch * (v_port ? V(0.3) : V(0.32))), v_ink, V(nullptr), (v_port ? V(4) : V(2)), (v_ch * V(0.2))});
        })}
    })});
    v_reg({L"xcAwning"_v, record({
        {L"name"_k, L"店先テント"_v},
        {L"en"_k, L"Shop Awning"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args226) mutable -> V {
            V v_rng = args226[0];
            V v_cut = args226[1];
            V v_st = args226[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"body"_v})})})}, {L"ns"_k, v_rng.invoke(L"pick"_k, {list({V(7), V(9), V(11)})})}, {L"sign"_k, v_rng.invoke(L"pick"_k, {list({L"OPEN"_v, L"OPEN"_v, L"CLOSED"_v})})}, {L"glass"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}});
        })},
        {L"render"_k, formula([=](Arguments args227) mutable -> V {
            V v_env = args227[0];
            V item228 = v_base({v_env});
            V v_W = item228[L"W"_k];
            V v_H = item228[L"H"_k];
            V v_sc = item228[L"sc"_k];
            V v_cut = item228[L"cut"_k];
            V v_Pm = item228[L"Pm"_k];
            V v_lt = item228[L"lt"_k];
            V v_M = item228[L"M"_k];
            V v_port = item228[L"port"_k];
            V v_txt = item228[L"txt"_k];
            V v_out = item228[L"out"_k];
            V v_lw = item228[L"lw"_k];
            V v_ls = item228[L"ls"_k];
            V v_sw = (v_W * (v_port ? V(0.9) : V(0.84)));
            V v_x0 = ((v_W - v_sw) / V(2));
            V v_y0 = (v_H * (v_port ? V(0.12) : V(0.08)));
            V v_ah = (v_H * (v_port ? V(0.1) : V(0.17)));
            V v_ns = (v_port ? minimum({V(7), v_Pm[L"ns"_k]}) : v_Pm[L"ns"_k]);
            V v_a = v_pickPlate({v_sc, L"accent"_v});
            V v_b = v_paperOf({v_sc});
            V v_cols = (v_Pm[L"c"_k] ? list({v_a, (V(root[L"contrast"_k]({v_a, v_b}) < V(1.4)) ? root[L"mix"_k]({v_b, v_onCol({v_sc, v_b}), V(0.8)}) : v_b)}) : list({(V(root[L"contrast"_k]({v_a, v_b}) < V(1.4)) ? root[L"mix"_k]({v_b, v_onCol({v_sc, v_b}), V(0.8)}) : v_b), v_a}));
            V v_wood = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_ae = v_inE({v_env, V(0.6), V(0.05)});
            V v_wx = (v_x0 + (v_sw * V(0.04)));
            V v_ww = (v_sw * V(0.92));
            V v_wy = (v_y0 + (v_ah * V(0.55)));
            V v_wb = (v_H * (v_port ? V(0.88) : V(0.92)));
            V v_wh = (v_wb - v_wy);
            V v_fr = (v_M * V(0.012));
            V v_we = v_inE({v_env, V(0.5)});
            v_g.invoke(L"rs"_k, {v_wx, v_wy, v_ww, (v_wh * v_we), V(0), v_wood, v_fr});
            v_g.invoke(L"r"_k, {(v_wx - (v_fr * V(1.5))), (v_wy + (v_wh * v_we)), (v_ww + (v_fr * V(3))), (v_fr * V(1.6)), v_wood});
            if(v_Pm[L"glass"_k]){
                for(V v_i = V(0); V(v_i < V(2)); (v_i++)){
                    verifyBudget();
                    V v_gx = (v_wx + (v_ww * (V(0.06) + (v_i * V(0.035)))));
                    V v_gy = ((v_wy + (v_ah * V(0.75))) + (v_wh * V(0.05)));
                    v_g.invoke(L"l"_k, {(v_gx + (v_wh * V(0.1))), v_gy, v_gx, (v_gy + (v_wh * V(0.1))), v_sc[L"sub"_k], (v_lw * V(2)), (V(0.5) * v_inC({v_env, V(0.4), V(0.4)}))});
                }
            }
            V v_fy = (v_wy + (v_wh * V(0.9)));
            V v_la = v_inC({v_env, V(0.3), V(0.45)});
            v_g.invoke(L"l"_k, {(v_wx + (v_ww * V(0.04))), (v_wy + (v_wh * V(0.82))), (v_wx + (v_ww * (V(0.04) + (V(0.92) * v_inE({v_env, V(0.5), V(0.3)}))))), (v_wy + (v_wh * V(0.82))), v_sc[L"sub"_k], v_lw, V(0.6)});
            V v_tg = v_accOn({v_sc, v_sc[L"bg"_k]});
            V v_tw2 = minimum({(v_ww * V(0.2)), (v_M * V(0.2))});
            V v_th2 = (v_wh * V(0.085));
            v_g.invoke(L"rr"_k, {(v_wx + (v_ww * V(0.04))), (v_fy - (v_th2 / V(2))), v_tw2, v_th2, (v_th2 * V(0.2)), v_tg, v_la});
            v_g.invoke(L"t"_k, {v_Pm[L"sign"_k], ((v_wx + (v_ww * V(0.04))) + (v_tw2 / V(2))), v_fy, record({{L"color"_k, v_onCol({v_sc, v_tg})}, {L"align"_k, L"center"_v}, {L"size"_k, minimum({(v_th2 * V(0.5)), (v_tw2 * V(0.16))})}, {L"track"_k, V(0.2)}, {L"alpha"_k, v_la}})});
            v_g.invoke(L"t"_k, {(L""_v + string((V(10) + (root[L"h"_k]({v_cut[L"seed"_k], V(2)}) % V(3)))) + L":00 - "_v + string((V(19) + (root[L"h"_k]({v_cut[L"seed"_k], V(3)}) % V(4)))) + L":00"_v), (v_wx + (v_ww * V(0.96))), v_fy, record({{L"color"_k, v_sc[L"sub"_k]}, {L"align"_k, L"right"_v}, {L"size"_k, v_ls}, {L"alpha"_k, v_la}})});
            V v_tw = (v_sw * V(0.9));
            V v_st = (v_sw / v_ns);
            V v_hh = (v_ah * v_ae);
            for(V v_i = V(0); V(v_i < v_ns); (v_i++)){
                verifyBudget();
                V v_c = v_cols[(v_i % V(2))];
                V v_xt0 = ((v_x0 + ((v_sw - v_tw) / V(2))) + ((v_tw / v_ns) * v_i));
                V v_xt1 = (v_xt0 + (v_tw / v_ns));
                V v_xb0 = (v_x0 + (v_st * v_i));
                V v_xb1 = (v_xb0 + v_st);
                v_g.invoke(L"p"_k, {list({list({v_xt0, v_y0}), list({(v_xt1 + V(0.5)), v_y0}), list({(v_xb1 + V(0.5)), (v_y0 + v_hh)}), list({v_xb0, (v_y0 + v_hh)})}), v_c});
                v_g.invoke(L"c"_k, {((v_xb0 + v_xb1) / V(2)), ((v_y0 + v_hh) - V(0.5)), ((v_st / V(2)) * minimum({V(1), (v_ae * V(1.5))})), v_c});
            }
            v_g.invoke(L"r"_k, {((v_x0 + ((v_sw - v_tw) / V(2))) - v_fr), (v_y0 - (v_fr * V(1.2))), (v_tw + (v_fr * V(2))), (v_fr * V(1.4)), v_wood});
            V v_ty0 = (((v_y0 + v_ah) + (v_st / V(2))) + (v_wh * V(0.02)));
            V v_ty1 = (v_wy + (v_wh * V(0.8)));
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), ((v_ty0 + v_ty1) / V(2)), (v_ww * V(0.86)), ((v_ty1 - v_ty0) * V(0.86)), v_sc[L"fg"_k], V(nullptr), (v_port ? V(4) : V(3)), (v_wh * V(0.36))});
        })}
    })});
}
}
