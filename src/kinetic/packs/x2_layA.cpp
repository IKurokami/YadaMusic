// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_layA
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_layA(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2layA"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, v_def, v_P});
    });
    V v_slotsOf = formula([=](Arguments args2) mutable -> V {
        V v_t = args2[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s　]+", L"g"), L" "_v})});
    });
    V v_isSp = formula([=](Arguments args3) mutable -> V {
        V v_c = args3[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
    });
    V v_fontsOf = formula([=](Arguments args4) mutable -> V {
        V v_st = args4[0];
        V v_roles = args4[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_monoF = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_bodyF = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_inE = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        V v_d = fallback(args7[1], V(0.35));
        V v_delay = fallback(args7[2], V(0));
        return v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_inC = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        V v_d = fallback(args8[1], V(0.35));
        V v_delay = fallback(args8[2], V(0));
        return v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_outK = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_pad2 = formula([=](Arguments args10) mutable -> V {
        V v_n = args10[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_hair = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        return maximum({V(1), (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.0016))});
    });
    V v_U = root[L"unionBB"_k];
    V v_isLatinT = formula([=](Arguments args12) mutable -> V {
        V v_t = args12[0];
        return root[L"isLatinText"_k]({v_t});
    });
    V v_short = formula([=](Arguments args13) mutable -> V {
        V v_t = args13[0];
        V v_k = args13[1];
        V v_a = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k)});
        return (V(v_a[L"length"_k] > v_k) ? (v_a.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v}) + L"…"_v) : v_a.invoke(L"join"_k, {L""_v}));
    });
    V v_splitL = formula([=](Arguments args14) mutable -> V {
        V v_t = args14[0];
        V v_per = args14[1];
        V v_ls = root[L"splitLines"_k]({string(v_t), maximum({V(1), v_per})}).invoke(L"split"_k, {L"\n"_v});
        V v_out = list({});
        V sourceentry15 = v_ls;
        for(V entry15 : sourceentry15.each()){
            verifyBudget();
            V v_l = entry15;
            if(([&](V t)->V{return bool(t) ? flatten({v_l}).invoke(L"every"_k, {formula([&](Arguments args16) mutable -> V {
                V v_c = args16[0];
                return ([&](V t)->V{return bool(t) ? t : V(v_c == L" "_v);})(root[L"isPunct"_k]({v_c}));
            })}) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_l);
            }else{
                v_out.invoke(L"push"_k, {v_l});
            }
        }
        return v_out.invoke(L"join"_k, {L"\n"_v});
    });
    V v_evenSplit = formula([=](Arguments args17) mutable -> V {
        V v_t = args17[0];
        V v_C = args17[1];
        V v_s = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k);
        if(([&](V t)->V{return bool(t) ? t : V(v_C <= V(1));})(v_isLatinT({v_s}))){
            return v_splitL({v_s, V(std::ceil(((flatten({v_s})[L"length"_k] / maximum({V(1), v_C}))).number()))}).invoke(L"split"_k, {L"\n"_v});
        }
        V v_a = flatten({v_s.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})});
        V v_n = v_a[L"length"_k];
        V v_out = list({});
        V v_st = V(0);
        for(V v_i = V(1); V(v_i <= v_C); (v_i++)){
            verifyBudget();
            V v_c = (V(v_i == v_C) ? v_n : round(((v_i * v_n) / v_C)));
            while(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_a[v_c] == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isSmallKana"_k]({v_a[v_c]});})(root[L"isPunct"_k]({v_a[v_c]}))) : t;})(([&](V t)->V{return bool(t) ? V(v_c > v_st) : t;})(V(v_c < v_n)))){
                verifyBudget();
                (v_c++);
            }
            if(V(v_c > v_st)){
                v_out.invoke(L"push"_k, {v_a.invoke(L"slice"_k, {v_st, v_c}).invoke(L"join"_k, {L""_v})});
            }
            (v_st = v_c);
        }
        return v_out;
    });
    V v_smartSplit = formula([=](Arguments args18) mutable -> V {
        V v_t = args18[0];
        V v_C = args18[1];
        V v_strict = args18[2];
        V v_s = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k);
        V v_n = flatten({v_s})[L"length"_k];
        if(([&](V t)->V{return bool(t) ? t : V(v_n <= V(1));})(V(v_C <= V(1)))){
            return list({v_s});
        }
        V sourceentry19 = (v_strict ? list({v_C}) : list({v_C, (v_C - V(1))}));
        for(V entry19 : sourceentry19.each()){
            verifyBudget();
            V v_c = entry19;
            if(V(v_c < V(2))){
                break;
            }
            V v_segs = v_splitL({v_s, V(std::ceil(((v_n / v_c)).number()))}).invoke(L"split"_k, {L"\n"_v});
            V v_mx = maximum(flatten({v_segs.invoke(L"map"_k, {formula([&](Arguments args20) mutable -> V {
                V v_x = args20[0];
                return flatten({v_x})[L"length"_k];
            })})}).items());
            if(([&](V t)->V{return bool(t) ? V(v_mx <= ((V(std::ceil(((v_n / v_c)).number())) * V(1.45)) + V(0.5))) : t;})(V(v_segs[L"length"_k] <= v_C))){
                return v_segs;
            }
        }
        return v_evenSplit({v_s, v_C});
    });
    V v_linesOf = formula([=](Arguments args21) mutable -> V {
        V v_t = args21[0];
        V v_L = args21[1];
        V v_s = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k);
        V v_n = flatten({v_s})[L"length"_k];
        return (V(v_L <= V(1)) ? v_s : v_splitL({v_s, V(std::ceil(((v_n / v_L)).number()))}));
    });
    V v_fitBox = formula([=](Arguments args22) mutable -> V {
        V v_text = args22[0];
        V v_font = args22[1];
        V v_bw = args22[2];
        V v_bh = args22[3];
        V v_o = fallback(args22[4], record());
        V v_maxL = fallback(args22[5], V(4));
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
    V v_mainLines = formula([=](Arguments args23) mutable -> V {
        V v_text = args23[0];
        V v_W = args23[1];
        V v_H = args23[2];
        V v_perL = fallback(args23[3], V(11));
        V v_perP = fallback(args23[4], V(5));
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        V v_n = root[L"glyphCount"_k]({v_t});
        V v_per = (V(v_W < v_H) ? v_perP : v_perL);
        return (V(v_n <= v_per) ? v_t : v_splitL({v_t, V(std::ceil(((v_n / V(std::ceil(((v_n / v_per)).number())))).number()))}));
    });
    V v_glyphPts = formula([=](Arguments args24) mutable -> V {
        V v_it = args24[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry25 = v_lay;
        for(V entry25 : sourceentry25.each()){
            verifyBudget();
            V v_g = entry25;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            v_out.invoke(L"push"_k, {record({{L"ch"_k, v_g[L"ch"_k]}, {L"x"_k, (v_it[L"x"_k] + (v_g[L"x"_k] * v_sx))}, {L"y"_k, (v_it[L"y"_k] + (v_g[L"y"_k] * v_sy))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}, {L"li"_k, v_g[L"li"_k]}})});
        }
        return v_out;
    });
    V v_onCol = formula([=](Arguments args26) mutable -> V {
        V v_sc = args26[0];
        V v_fill = args26[1];
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry27 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"sub"_k]});
        for(V entry27 : sourceentry27.each()){
            verifyBudget();
            V v_c = entry27;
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
    V v_plateCol = formula([=](Arguments args28) mutable -> V {
        V v_sc = args28[0];
        V v_pref = args28[1];
        V sourceentry29 = v_pref;
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V v_c = entry29;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.7)) : t;})(v_c)){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_paperOf = formula([=](Arguments args30) mutable -> V {
        V v_sc = args30[0];
        return v_plateCol({v_sc, list({v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"accent"_k]})});
    });
    V v_accOn = formula([=](Arguments args31) mutable -> V {
        V v_sc = args31[0];
        V v_fill = args31[1];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_fill}) >= V(2)) ? v_sc[L"accent"_k] : (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_fill}) >= V(2)) : t;})(v_sc[L"accent2"_k]) ? v_sc[L"accent2"_k] : v_onCol({v_sc, v_fill})));
    });
    V v_accentOn = formula([=](Arguments args32) mutable -> V {
        V v_sc = args32[0];
        return v_accOn({v_sc, v_sc[L"bg"_k]});
    });
    V v_dimOf = formula([=](Arguments args33) mutable -> V {
        V v_sc = args33[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.17)});
    });
    V v_pickPlate = formula([=](Arguments args34) mutable -> V {
        V v_sc = args34[0];
        V v_k = args34[1];
        return v_plateCol({v_sc, (V(v_k == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}) : (V(v_k == L"ink"_v) ? list({v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}) : list({v_sc[L"fg"_k], v_sc[L"ink"_k]})))});
    });
    V v_lsz = formula([=](Arguments args35) mutable -> V {
        V v_env = args35[0];
        return root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.019)), V(11), V(24)});
    });
    V v_label = formula([=](Arguments args36) mutable -> V {
        V v_env = args36[0];
        V v_text = args36[1];
        V v_x = args36[2];
        V v_y = args36[3];
        V v_o = fallback(args36[4], record());
        if(V(([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k]) <= V(0.003))){
            return V{};
        }
        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_o[L"font"_k])}, {L"size"_k, ([&](V t)->V{return bool(t) ? t : v_lsz({v_env});})(v_o[L"size"_k])}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"left"_v;})(v_o[L"align"_k])}, {L"track"_k, ([&](V t)->V{return t.present() ? t : V(0.1);})(v_o[L"track"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"sub"_k];})(v_o[L"color"_k])}, {L"alpha"_k, ([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k])}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"rot"_k])}, {L"vertical"_k, V(!V(!v_o[L"vertical"_k]))}, {L"ghost"_k, V(false)}})});
        return {};
    });
    V v_R = formula([=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_x = args37[1];
        V v_y = args37[2];
        V v_w = args37[3];
        V v_h = args37[4];
        V v_c = args37[5];
        V v_a = fallback(args37[6], V(1));
        if(([&](V t)->V{return bool(t) ? V(v_h > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_w > V(0)) : t;})(V(v_a > V(0.003))))){
            v_env.invoke(L"rect"_k, {v_x, v_y, v_w, v_h, v_c, v_a, V(false)});
        }
        return {};
    });
    V v_Ln = formula([=](Arguments args38) mutable -> V {
        V v_env = args38[0];
        V v_x0 = args38[1];
        V v_y0 = args38[2];
        V v_x1 = args38[3];
        V v_y1 = args38[4];
        V v_c = args38[5];
        V v_lw = args38[6];
        V v_a = fallback(args38[7], V(1));
        if(V(v_a > V(0.003))){
            v_env.invoke(L"line"_k, {list({list({v_x0, v_y0}), list({v_x1, v_y1})}), v_c, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v_dashL = formula([=](Arguments args39) mutable -> V {
        V v_env = args39[0];
        V v_x0 = args39[1];
        V v_y0 = args39[2];
        V v_x1 = args39[3];
        V v_y1 = args39[4];
        V v_c = args39[5];
        V v_lw = args39[6];
        V v_a = args39[7];
        V v_d = args39[8];
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        v_ctx.invoke(L"setLineDash"_k, {v_d});
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {v_x0, v_y0});
        v_ctx.invoke(L"lineTo"_k, {v_x1, v_y1});
        v_ctx.invoke(L"stroke"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    V v_frame = formula([=](Arguments args40) mutable -> V {
        V v_env = args40[0];
        V v_x = args40[1];
        V v_y = args40[2];
        V v_w = args40[3];
        V v_h = args40[4];
        V v_c = args40[5];
        V v_lw = args40[6];
        V v_a = fallback(args40[7], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        v_ctx.invoke(L"strokeRect"_k, {v_x, v_y, v_w, v_h});
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    V v_greek = formula([=](Arguments args41) mutable -> V {
        V v_env = args41[0];
        V v_x = args41[1];
        V v_y = args41[2];
        V v_w = args41[3];
        V v_rows = args41[4];
        V v_pitch = args41[5];
        V v_c = args41[6];
        V v_a = args41[7];
        V v_seed = args41[8];
        V v_e = fallback(args41[9], V(1));
        V v_th = fallback(args41[10], V(0.36));
        for(V v_r = V(0); V(v_r < minimum({v_rows, V(60)})); (v_r++)){
            verifyBudget();
            V v_k = (V(v_r == (v_rows - V(1))) ? (V(0.35) + (V(0.3) * root[L"r"_k]({v_seed, v_r, V(3)}))) : (V(0.82) + (V(0.18) * root[L"r"_k]({v_seed, v_r, V(5)}))));
            v_R({v_env, v_x, (v_y + (v_r * v_pitch)), ((v_w * v_k) * v_e), (v_pitch * v_th), v_c, v_a});
        }
        return {};
    });
    V v_barcode = formula([=](Arguments args42) mutable -> V {
        V v_env = args42[0];
        V v_x = args42[1];
        V v_y = args42[2];
        V v_w = args42[3];
        V v_h = args42[4];
        V v_c = args42[5];
        V v_a = args42[6];
        V v_seed = args42[7];
        V v_e = fallback(args42[8], V(1));
        V v_px = V(0);
        V v_u = (v_w / V(96));
        for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_px < (V(96) * v_e)) : t;})(V(v_i < V(48))); (v_i++)){
            verifyBudget();
            V v_bw = (V(1) + (root[L"h"_k]({v_seed, v_i, V(41)}) % V(3)));
            V v_gp = (V(1) + (root[L"h"_k]({v_seed, v_i, V(43)}) % V(2)));
            if(V((v_px + v_bw) > V(96))){
                break;
            }
            v_R({v_env, (v_x + (v_px * v_u)), v_y, ((v_bw * v_u) * V(0.8)), v_h, v_c, v_a});
            (v_px += (v_bw + v_gp));
        }
        return {};
    });
    V v_tilted = formula([=](Arguments args43) mutable -> V {
        V v_env = args43[0];
        V v_cx = args43[1];
        V v_cy = args43[2];
        V v_deg = args43[3];
        V v_fn = args43[4];
        if(V(!v_deg)){
            return v_fn({});
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
        v_ctx.invoke(L"rotate"_k, {(v_deg * root[L"DEG"_k])});
        v_ctx.invoke(L"translate"_k, {(-v_cx), (-v_cy)});
        V v_r;
        {OnExit cleanup44{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            (v_r = v_fn({}));
        }}
        return v_r;
    });
    V v_base = formula([=](Arguments args45) mutable -> V {
        V v_env = args45[0];
        V v_cut = v_env[L"cut"_k];
        return record({{L"W"_k, v_env[L"W"_k]}, {L"H"_k, v_env[L"H"_k]}, {L"sc"_k, v_env[L"sc"_k]}, {L"cut"_k, v_cut}, {L"Pm"_k, ([&](V t)->V{return bool(t) ? t : record();})(v_cut[L"params"_k])}, {L"lt"_k, v_env[L"lt"_k]}, {L"M"_k, minimum({v_env[L"W"_k], v_env[L"H"_k]})}, {L"port"_k, V(v_env[L"W"_k] < v_env[L"H"_k])}, {L"txt"_k, string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k])).invoke(L"trim"_k)}, {L"out"_k, v_outK({v_env})}, {L"lw"_k, v_hair({v_env})}, {L"ls"_k, v_lsz({v_env})}, {L"no"_k, ((v_cut[L"line"_k] | V(0)) + V(1))}});
    });
    v_reg({L"xaPullQuote"_v, record({
        {L"name"_k, L"抜き書き"_v},
        {L"en"_k, L"Pull Quote"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1.2)},
        {L"fits"_k, formula([=](Arguments args46) mutable -> V {
            V v_n = args46[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(20)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args47) mutable -> V {
            V v_rng = args47[0];
            V v_cut = args47[1];
            V v_st = args47[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"c"_v, L"c"_v, L"l"_v, L"r"_v})})}, {L"rule"_k, v_rng.invoke(L"pick"_k, {list({L"thick"_v, L"double"_v, L"thinthick"_v})})}, {L"cols"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(4)})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args48) mutable -> V {
            V v_env = args48[0];
            V item49 = v_base({v_env});
            V v_W = item49[L"W"_k];
            V v_H = item49[L"H"_k];
            V v_sc = item49[L"sc"_k];
            V v_cut = item49[L"cut"_k];
            V v_Pm = item49[L"Pm"_k];
            V v_lt = item49[L"lt"_k];
            V v_M = item49[L"M"_k];
            V v_port = item49[L"port"_k];
            V v_txt = item49[L"txt"_k];
            V v_out = item49[L"out"_k];
            V v_lw = item49[L"lw"_k];
            V v_ls = item49[L"ls"_k];
            V v_no = item49[L"no"_k];
            V v_cols = (v_port ? V(2) : v_Pm[L"cols"_k]);
            V v_mx = (v_W * V(0.07));
            V v_my = (v_H * V(0.08));
            V v_gut = (v_W * V(0.035));
            V v_colW = (((v_W - (v_mx * V(2))) - (v_gut * (v_cols - V(1)))) / v_cols);
            V v_bw = (v_port ? (v_W - (v_mx * V(2))) : (v_W * V(0.56)));
            V v_o = record({{L"lead"_k, V(1.25)}, {L"track"_k, V(0.03)}});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_bw * V(0.9)), (v_H * (v_port ? V(0.3) : V(0.4))), v_o, V(3)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.2))});
            V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_m = root[L"measure"_k]({v_it});
            V v_bh = (v_m[L"h"_k] + (v_size * V(1.15)));
            V v_bx0 = (([&](V t)->V{return bool(t) ? t : V(v_Pm[L"side"_k] == L"c"_v);})(v_port) ? ((v_W - v_bw) / V(2)) : (V(v_Pm[L"side"_k] == L"l"_v) ? v_mx : ((v_W - v_mx) - v_bw)));
            V v_by0 = ((v_H / V(2)) - (v_bh / V(2)));
            V v_bx1 = (v_bx0 + v_bw);
            V v_by1 = (v_by0 + v_bh);
            V v_pitch = (v_M * V(0.032));
            V v_rows = V(std::floor((((v_H - (v_my * V(2))) / v_pitch)).number()));
            V v_dim = v_dimOf({v_sc});
            V v_padX = (v_gut * V(0.7));
            for(V v_c = V(0); V(v_c < v_cols); (v_c++)){
                verifyBudget();
                V v_x = (v_mx + (v_c * (v_colW + v_gut)));
                for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                    verifyBudget();
                    V v_e = (v_inC({v_env, V(0.4), ((V(0.012) * v_r) + (V(0.05) * v_c))}) * v_out);
                    if(V(v_e <= V(0))){
                        continue;
                    }
                    V v_y = (v_my + (v_r * v_pitch));
                    V v_k = (V(root[L"r"_k]({v_cut[L"seed"_k], v_c, v_r, V(7)}) < V(0.1)) ? (V(0.3) + (V(0.4) * root[L"r"_k]({v_cut[L"seed"_k], v_c, v_r, V(8)}))) : V(1));
                    V v_segs = list({list({v_x, (v_x + (v_colW * v_k))})});
                    if(([&](V t)->V{return bool(t) ? V(v_y < (v_by1 + (v_pitch * V(0.6)))) : t;})(V((v_y + v_pitch) > (v_by0 - (v_pitch * V(0.6)))))){
                        (v_segs = list({list({v_x, minimum({(v_x + (v_colW * v_k)), (v_bx0 - v_padX)})}), list({maximum({v_x, (v_bx1 + v_padX)}), (v_x + (v_colW * v_k))})}));
                    }
                    V sourceentry50 = v_segs;
                    for(V entry50 : sourceentry50.each()){
                        verifyBudget();
                        V item51 = entry50;
                        V v_a = item51[0u];
                        V v_b = item51[1u];
                        if(V((v_b - v_a) > (v_colW * V(0.14)))){
                            v_R({v_env, v_a, v_y, ((v_b - v_a) * v_e), (v_pitch * V(0.36)), v_dim, V(0.9)});
                        }
                    }
                }
            }
            V v_rc = (v_Pm[L"acc"_k] ? v_accentOn({v_sc}) : v_sc[L"fg"_k]);
            V v_e2 = (v_inE({v_env, V(0.55), V(0.05)}) * v_out);
            V v_th = maximum({V(3), (v_size * V(0.05))});
            if(V(v_e2 > V(0))){
                V v_xa = v_bx0;
                V v_xb = (v_bx0 + (v_bw * v_e2));
                if(V(v_Pm[L"rule"_k] == L"thick"_v)){
                    v_R({v_env, v_xa, v_by0, (v_xb - v_xa), v_th, v_rc});
                    v_R({v_env, (v_bx1 - (v_xb - v_xa)), (v_by1 - v_th), (v_xb - v_xa), v_th, v_rc});
                }else{
                    if(V(v_Pm[L"rule"_k] == L"double"_v)){
                        V sourceentry52 = list({v_by0, (v_by0 + (v_th * V(0.9))), (v_by1 - (v_th * V(0.9))), v_by1});
                        for(V entry52 : sourceentry52.each()){
                            verifyBudget();
                            V v_y = entry52;
                            v_Ln({v_env, v_xa, v_y, v_xb, v_y, v_rc, maximum({v_lw, (v_th * V(0.3))})});
                        }
                    }else{
                        v_Ln({v_env, v_xa, v_by0, v_xb, v_by0, v_rc, v_lw});
                        v_R({v_env, v_xa, (v_by0 + (v_th * V(0.7))), (v_xb - v_xa), v_th, v_rc});
                        v_R({v_env, (v_bx1 - (v_xb - v_xa)), (v_by1 - (v_th * V(1.7))), (v_xb - v_xa), v_th, v_rc});
                        v_Ln({v_env, (v_bx1 - (v_xb - v_xa)), v_by1, v_bx1, v_by1, v_rc, v_lw});
                    }
                }
            }
            V v_bb = root[L"mainDraw"_k]({v_env, assign({v_it, record({{L"x"_k, (v_bx0 + (v_bw / V(2)))}, {L"y"_k, (v_H / V(2))}})})});
            v_label({v_env, (L"Q."_v + string(v_pad2({v_no}))), v_bx0, (v_by0 - (v_ls * V(1.1))), record({{L"alpha"_k, (v_inC({v_env, V(0.3), V(0.3)}) * v_out)}, {L"color"_k, v_rc}})});
            return v_bb;
        })}
    })});
    v_reg({L"xaReceipt"_v, record({
        {L"name"_k, L"レシート"_v},
        {L"en"_k, L"Receipt"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args53) mutable -> V {
            V v_n = args53[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args54) mutable -> V {
            V v_rng = args54[0];
            V v_cut = args54[1];
            V v_st = args54[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v, L"mono"_v})})})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), (-V(2)), V(2.5)})})}, {L"bar"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"rows"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}});
        })},
        {L"render"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V item56 = v_base({v_env});
            V v_W = item56[L"W"_k];
            V v_H = item56[L"H"_k];
            V v_sc = item56[L"sc"_k];
            V v_cut = item56[L"cut"_k];
            V v_Pm = item56[L"Pm"_k];
            V v_M = item56[L"M"_k];
            V v_port = item56[L"port"_k];
            V v_txt = item56[L"txt"_k];
            V v_out = item56[L"out"_k];
            V v_lw = item56[L"lw"_k];
            V v_ls = item56[L"ls"_k];
            V v_no = item56[L"no"_k];
            V v_pw = (v_port ? (v_W * V(0.8)) : minimum({(v_W * V(0.46)), (v_H * V(0.84))}));
            V v_ph = (v_H * V(0.86));
            V v_x0 = ((v_W - v_pw) / V(2));
            V v_y0 = ((v_H - v_ph) / V(2));
            V v_paper = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_paper});
            V v_faint = root[L"mix"_k]({v_paper, v_ink, V(0.45)});
            V v_mono = v_monoF({v_env});
            return v_tilted({v_env, (v_W / V(2)), (v_H / V(2)), v_Pm[L"tilt"_k], formula([=](Arguments ) mutable -> V {
                V v_e = v_inE({v_env, V(0.5)});
                V v_hh = (v_ph * v_e);
                V v_yb = (v_y0 + v_hh);
                V v_nT = V(22);
                V v_d = (v_pw * V(0.014));
                V v_pts = list({list({v_x0, v_y0}), list({(v_x0 + v_pw), v_y0})});
                for(V v_i = V(0); V(v_i <= (v_nT * V(2))); (v_i++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({((v_x0 + v_pw) - ((v_pw * v_i) / (v_nT * V(2)))), (v_yb + ((v_i % V(2)) ? v_d : V(0)))})});
                }
                if(V(v_out > V(0))){
                    v_env.invoke(L"poly"_k, {v_pts, v_paper, v_out, V(false)});
                }
                V v_vis = formula([=](Arguments args58) mutable -> V {
                    V v_fy = args58[0];
                    return (root[L"clamp"_k]({((v_hh - (v_ph * v_fy)) / (v_ph * V(0.05)))}) * v_out);
                });
                V v_Y = formula([=](Arguments args59) mutable -> V {
                    V v_fy = args59[0];
                    return (v_y0 + (v_ph * v_fy));
                });
                V v_xl = (v_x0 + (v_pw * V(0.08)));
                V v_xr = (v_x0 + (v_pw * V(0.92)));
                v_label({v_env, L"RECEIPT"_v, (v_W / V(2)), v_Y({V(0.065)}), record({{L"align"_k, L"center"_v}, {L"size"_k, (v_ls * V(1.35))}, {L"track"_k, V(0.5)}, {L"color"_k, v_ink}, {L"alpha"_k, v_vis({V(0.065)})}, {L"font"_k, v_mono}})});
                v_label({v_env, (L"No."_v + string(string((V(1000) + (root[L"h"_k]({v_cut[L"seed"_k], V(3)}) % V(9000)))))), v_xl, v_Y({V(0.115)}), record({{L"color"_k, v_faint}, {L"alpha"_k, v_vis({V(0.115)})}, {L"size"_k, (v_ls * V(0.9))}})});
                v_label({v_env, (root[L"fmtTime"_k] ? root[L"fmtTime"_k]({([&](V t)->V{return bool(t) ? t : V(0);})(v_cut[L"start"_k])}) : L"00:00"_v), v_xr, v_Y({V(0.115)}), record({{L"align"_k, L"right"_v}, {L"color"_k, v_faint}, {L"alpha"_k, v_vis({V(0.115)})}, {L"size"_k, (v_ls * V(0.9))}})});
                v_dashL({v_env, v_xl, v_Y({V(0.15)}), v_xr, v_Y({V(0.15)}), v_ink, (v_lw * V(1.3)), v_vis({V(0.15)}), list({(v_lw * V(5)), (v_lw * V(4))})});
                for(V v_k = V(0); V(v_k < v_Pm[L"rows"_k]); (v_k++)){
                    verifyBudget();
                    V v_fy = (V(0.195) + (v_k * V(0.045)));
                    V v_a = v_vis({v_fy});
                    v_R({v_env, v_xl, (v_Y({v_fy}) - (v_ls * V(0.2))), (v_pw * (V(0.26) + (V(0.2) * root[L"r"_k]({v_cut[L"seed"_k], v_k, V(9)})))), (v_ls * V(0.4)), v_faint, v_a});
                    v_label({v_env, (L"x"_v + string((V(1) + (root[L"h"_k]({v_cut[L"seed"_k], v_k, V(5)}) % V(3))))), v_xr, v_Y({v_fy}), record({{L"align"_k, L"right"_v}, {L"color"_k, v_faint}, {L"alpha"_k, v_a}})});
                }
                v_dashL({v_env, v_xl, v_Y({V(0.35)}), v_xr, v_Y({V(0.35)}), v_ink, (v_lw * V(1.3)), v_vis({V(0.35)}), list({(v_lw * V(5)), (v_lw * V(4))})});
                v_dashL({v_env, v_xl, v_Y({V(0.73)}), v_xr, v_Y({V(0.73)}), v_ink, (v_lw * V(1.3)), v_vis({V(0.73)}), list({(v_lw * V(5)), (v_lw * V(4))})});
                v_label({v_env, L"TOTAL"_v, v_xl, v_Y({V(0.785)}), record({{L"color"_k, v_ink}, {L"alpha"_k, v_vis({V(0.785)})}, {L"size"_k, (v_ls * V(1.3))}, {L"track"_k, V(0.2)}})});
                v_label({v_env, (L""_v + string(root[L"glyphCount"_k]({v_txt})) + L" GLYPHS"_v), v_xr, v_Y({V(0.785)}), record({{L"align"_k, L"right"_v}, {L"color"_k, v_ink}, {L"alpha"_k, v_vis({V(0.785)})}, {L"size"_k, (v_ls * V(1.3))}})});
                if(v_Pm[L"bar"_k]){
                    v_barcode({v_env, (v_x0 + (v_pw * V(0.2))), v_Y({V(0.85)}), (v_pw * V(0.6)), (v_ph * V(0.075)), v_ink, v_vis({V(0.9)}), v_cut[L"seed"_k]});
                }else{
                    v_label({v_env, L"* THANK YOU *"_v, (v_W / V(2)), v_Y({V(0.89)}), record({{L"align"_k, L"center"_v}, {L"color"_k, v_ink}, {L"alpha"_k, v_vis({V(0.9)})}, {L"track"_k, V(0.3)}})});
                }
                V v_o = record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_pw * V(0.82)), (v_ph * V(0.31)), v_o, V(4)});
                V v_size = minimum({v_f[L"size"_k], (v_pw * V(0.36))});
                return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_Y({V(0.54)})}, {L"color"_k, v_ink}}), v_o})});
            })});
        })}
    })});
    v_reg({L"xaCatalogCard"_v, record({
        {L"name"_k, L"図書カード"_v},
        {L"en"_k, L"Catalogue Card"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args60) mutable -> V {
            V v_n = args60[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args61) mutable -> V {
            V v_rng = args61[0];
            V v_cut = args61[1];
            V v_st = args61[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v})})})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({(-V(2)), V(0), V(1.5)})})}, {L"back"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"cls"_k, v_rng.invoke(L"int"_k, {V(100), V(899)})}});
        })},
        {L"render"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V item63 = v_base({v_env});
            V v_W = item63[L"W"_k];
            V v_H = item63[L"H"_k];
            V v_sc = item63[L"sc"_k];
            V v_cut = item63[L"cut"_k];
            V v_Pm = item63[L"Pm"_k];
            V v_M = item63[L"M"_k];
            V v_port = item63[L"port"_k];
            V v_txt = item63[L"txt"_k];
            V v_out = item63[L"out"_k];
            V v_lw = item63[L"lw"_k];
            V v_ls = item63[L"ls"_k];
            V v_no = item63[L"no"_k];
            V v_cw = (v_port ? (v_W * V(0.88)) : minimum({(v_W * V(0.8)), ((v_H * V(0.8)) * V(1.62))}));
            V v_ch = (v_port ? minimum({(v_cw * V(1.25)), (v_H * V(0.62))}) : (v_cw * V(0.6)));
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_paper = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_paper});
            V v_faint = root[L"mix"_k]({v_paper, v_ink, V(0.28)});
            V v_red = v_accOn({v_sc, v_paper});
            V v_mono = v_monoF({v_env});
            return v_tilted({v_env, (v_W / V(2)), (v_H / V(2)), v_Pm[L"tilt"_k], formula([=](Arguments ) mutable -> V {
                V v_e = v_inE({v_env, V(0.4)});
                V v_a = (v_e * v_out);
                V v_r = (v_M * V(0.012));
                V v_nR = (v_port ? V(9) : V(6));
                V v_g = ((v_ch * V(0.69)) / v_nR);
                V v_yr = (v_y0 + (v_ch * (v_port ? V(0.15) : V(0.2))));
                V v_xm = (v_x0 + (v_cw * V(0.17)));
                if(v_Pm[L"back"_k]){
                    v_env.invoke(L"rrect"_k, {(v_x0 - ((v_M * V(0.022)) * v_e)), (v_y0 - ((v_M * V(0.026)) * v_e)), v_cw, v_ch, v_r, root[L"mix"_k]({v_paper, v_sc[L"bg"_k], V(0.45)}), v_a, V(false)});
                }
                v_env.invoke(L"rrect"_k, {v_x0, (v_y0 + (((V(1) - v_e) * v_M) * V(0.03))), v_cw, v_ch, v_r, v_paper, v_a, V(false)});
                V v_e2 = v_inE({v_env, V(0.6), V(0.12)});
                v_R({v_env, v_x0, (v_yr - v_lw), (v_cw * v_e2), (v_lw * V(2.4)), v_red, v_out});
                for(V v_k = V(1); V(v_k <= v_nR); (v_k++)){
                    verifyBudget();
                    v_Ln({v_env, v_x0, (v_yr + (v_g * v_k)), (v_x0 + (v_cw * v_inE({v_env, V(0.6), (V(0.12) + (v_k * V(0.04)))}))), (v_yr + (v_g * v_k)), v_faint, v_lw, v_out});
                }
                V sourceentry65 = list({V(0), (v_lw * V(4))});
                for(V entry65 : sourceentry65.each()){
                    verifyBudget();
                    V v_dx = entry65;
                    v_Ln({v_env, (v_xm + v_dx), v_y0, (v_xm + v_dx), (v_y0 + (v_ch * v_e2)), v_red, v_lw, (V(0.6) * v_out)});
                }
                V v_la = (v_inC({v_env, V(0.3), V(0.3)}) * v_out);
                list({((string(v_Pm[L"cls"_k]) + L"."_v) + (root[L"h"_k]({v_cut[L"seed"_k], V(2)}) % V(10))), (v_isLatinT({v_txt}) ? L"Ly"_v : L"Ji"_v), v_pad2({v_no})}).invoke(L"forEach"_k, {formula([&](Arguments args66) mutable -> V {
                    V v_s = args66[0];
                    V v_i = args66[1];
                    return v_label({v_env, v_s, (v_x0 + (v_cw * V(0.085))), (v_yr + (v_g * (v_i + V(0.5)))), record({{L"align"_k, L"center"_v}, {L"color"_k, v_ink}, {L"alpha"_k, v_la}, {L"font"_k, v_mono}})});
                })});
                v_label({v_env, (L"CARD No. "_v + string(string(v_no).invoke(L"padStart"_k, {V(4), L"0"_v}))), (v_xm + (v_cw * V(0.03))), (v_y0 + (v_ch * (v_port ? V(0.08) : V(0.11)))), record({{L"color"_k, v_faint}, {L"alpha"_k, v_la}, {L"font"_k, v_mono}})});
                v_label({v_env, v_short({([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k]), (v_port ? V(16) : V(26))}), (v_xm + (v_cw * V(0.03))), (v_yr + (v_g * (v_nR - V(0.5)))), record({{L"color"_k, v_faint}, {L"alpha"_k, v_la}, {L"font"_k, v_bodyF({v_env})}, {L"track"_k, V(0.04)}})});
                v_label({v_env, (L""_v + string(root[L"glyphCount"_k]({v_txt})) + L" p. ; 21 cm."_v), (v_xm + (v_cw * V(0.03))), (v_yr + (v_g * (v_nR + V(0.5)))), record({{L"color"_k, v_faint}, {L"alpha"_k, v_la}, {L"font"_k, v_mono}})});
                v_env.invoke(L"circle"_k, {(v_W / V(2)), (v_y0 + (v_ch * V(0.925))), (v_ch * V(0.032)), v_sc[L"bg"_k], V(nullptr), V(1), v_a, V(false)});
                V v_o = record({{L"lead"_k, V(1.22)}, {L"track"_k, V(0.03)}});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_cw * V(0.74)), (v_g * (v_nR - V(2.5))), v_o, (v_port ? V(4) : V(3))});
                V v_size = minimum({v_f[L"size"_k], (v_ch * V(0.3))});
                return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_xm + (v_cw * V(0.03)))}, {L"y"_k, ((v_yr + ((v_g * (v_nR - V(1))) / V(2))) + (v_g * V(0.05)))}, {L"color"_k, v_ink}}), v_o})});
            })});
        })}
    })});
    v_reg({L"xaTimetable"_v, record({
        {L"name"_k, L"時刻表"_v},
        {L"en"_k, L"Timetable"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args67) mutable -> V {
            V v_n = args67[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args68) mutable -> V {
            V v_rng = args68[0];
            V v_cut = args68[1];
            V v_st = args68[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"hl"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"tri"_v, L"band"_v})})}, {L"pre"_k, v_rng.invoke(L"int"_k, {V(1), V(2)})}, {L"post"_k, v_rng.invoke(L"int"_k, {V(1), V(2)})}, {L"h0"_k, v_rng.invoke(L"int"_k, {V(5), V(22)})}, {L"m0"_k, v_rng.invoke(L"int"_k, {V(0), V(20)})}});
        })},
        {L"render"_k, formula([=](Arguments args69) mutable -> V {
            V v_env = args69[0];
            V item70 = v_base({v_env});
            V v_W = item70[L"W"_k];
            V v_H = item70[L"H"_k];
            V v_sc = item70[L"sc"_k];
            V v_cut = item70[L"cut"_k];
            V v_Pm = item70[L"Pm"_k];
            V v_M = item70[L"M"_k];
            V v_port = item70[L"port"_k];
            V v_txt = item70[L"txt"_k];
            V v_out = item70[L"out"_k];
            V v_lw = item70[L"lw"_k];
            V v_ls = item70[L"ls"_k];
            V v_no = item70[L"no"_k];
            V v_n = flatten({v_txt})[L"length"_k];
            V v_per = (v_port ? V(5) : V(10));
            V v_lines = (V(v_n <= v_per) ? list({v_txt}) : v_smartSplit({v_txt, minimum({(v_port ? V(4) : V(3)), V(std::ceil(((v_n / v_per)).number()))}), v_port}));
            V v_pre = v_Pm[L"pre"_k];
            V v_post = (([&](V t)->V{return bool(t) ? V(v_lines[L"length"_k] < V(3)) : t;})(v_port) ? (v_Pm[L"post"_k] + V(1)) : v_Pm[L"post"_k]);
            V v_rows = ((v_pre + v_lines[L"length"_k]) + v_post);
            V v_tw = (v_W * V(0.86));
            V v_x0 = (v_W * V(0.07));
            V v_rh = minimum({((v_H * V(0.82)) / (v_rows + V(0.6))), (v_M * V(0.24))});
            V v_hh = (v_rh * V(0.6));
            V v_y0 = (((v_H - (v_rh * v_rows)) - v_hh) / V(2));
            V v_c1 = (v_tw * (v_port ? V(0.22) : V(0.19)));
            V v_c3 = (v_tw * (v_port ? V(0.11) : V(0.09)));
            V v_mono = v_monoF({v_env});
            V v_dim = v_dimOf({v_sc});
            V v_acc = v_accentOn({v_sc});
            V v_head = v_pickPlate({v_sc, L"ink"_v});
            V v_hon = v_onCol({v_sc, v_head});
            V v_e0 = (v_inE({v_env, V(0.45)}) * v_out);
            v_R({v_env, v_x0, v_y0, (v_tw * v_e0), v_hh, v_head, V(1)});
            V v_la = (v_inC({v_env, V(0.3), V(0.2)}) * v_out);
            v_label({v_env, L"TIME"_v, (v_x0 + (v_tw * V(0.015))), (v_y0 + (v_hh / V(2))), record({{L"color"_k, v_hon}, {L"alpha"_k, v_la}, {L"size"_k, (v_hh * V(0.42))}})});
            v_label({v_env, (L"LINE "_v + string(v_pad2({v_no}))), ((v_x0 + v_c1) + (v_tw * V(0.02))), (v_y0 + (v_hh / V(2))), record({{L"color"_k, v_hon}, {L"alpha"_k, v_la}, {L"size"_k, (v_hh * V(0.42))}})});
            v_label({v_env, L"PF"_v, ((v_x0 + v_tw) - (v_tw * V(0.015))), (v_y0 + (v_hh / V(2))), record({{L"color"_k, v_hon}, {L"alpha"_k, v_la}, {L"size"_k, (v_hh * V(0.42))}, {L"align"_k, L"right"_v}})});
            V v_lyW = (((v_tw - v_c1) - v_c3) - (v_tw * V(0.04)));
            V v_size = minimum(flatten({v_lines.invoke(L"map"_k, {formula([&](Arguments args71) mutable -> V {
                V v_l = args71[0];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], v_lyW, (v_rh * V(0.62)), record({{L"track"_k, V(0.03)}})});
            })})}).items());
            V v_bb = V(nullptr);
            V v_mins = v_Pm[L"m0"_k];
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                V v_y = ((v_y0 + v_hh) + (v_rh * v_r));
                V v_cy = (v_y + (v_rh / V(2)));
                V v_li = (v_r - v_pre);
                V v_isL = ([&](V t)->V{return bool(t) ? V(v_li < v_lines[L"length"_k]) : t;})(V(v_li >= V(0)));
                V v_a = (v_inC({v_env, V(0.3), (V(0.08) + (v_r * V(0.05)))}) * v_out);
                (v_mins += (V(3) + (root[L"h"_k]({v_cut[L"seed"_k], v_r, V(11)}) % V(9))));
                V v_tm = (L""_v + string(v_pad2({((v_Pm[L"h0"_k] + V(std::floor(((v_mins / V(60))).number()))) % V(24))})) + L":"_v + string(v_pad2({(v_mins % V(60))})));
                v_Ln({v_env, v_x0, (v_y + v_rh), (v_x0 + (v_tw * v_inE({v_env, V(0.5), (V(0.08) + (v_r * V(0.05)))}))), (v_y + v_rh), v_sc[L"sub"_k], v_lw, (V(0.6) * v_out)});
                if(([&](V t)->V{return bool(t) ? V(v_Pm[L"hl"_k] == L"band"_v) : t;})(v_isL)){
                    v_R({v_env, v_x0, (v_y + v_lw), (v_tw * v_inE({v_env, V(0.5), (V(0.1) + (v_r * V(0.05)))})), (v_rh - (v_lw * V(2))), v_dim, (V(0.7) * v_out)});
                }
                v_label({v_env, v_tm, (v_x0 + (v_tw * V(0.015))), v_cy, record({{L"color"_k, (v_isL ? v_sc[L"fg"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, (v_a * (v_isL ? V(1) : V(0.7)))}, {L"size"_k, minimum({(v_rh * V(0.34)), (v_c1 * V(0.2))})}, {L"font"_k, v_mono}, {L"track"_k, V(0.02)}})});
                if(v_isL){
                    if(V(v_Pm[L"hl"_k] == L"bar"_v)){
                        v_R({v_env, (v_x0 - (v_tw * V(0.012))), (v_y + (v_rh * V(0.14))), (v_tw * V(0.008)), ((v_rh * V(0.72)) * v_inE({v_env, V(0.4), (V(0.15) + (v_r * V(0.05)))})), v_acc, v_out});
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_a > V(0)) : t;})(V(v_Pm[L"hl"_k] == L"tri"_v))){
                        V v_s = (v_rh * V(0.13));
                        V v_tx = ((v_x0 + v_c1) - (v_s * V(1.2)));
                        v_env.invoke(L"poly"_k, {list({list({v_tx, (v_cy - v_s)}), list({(v_tx + (v_s * V(1.4))), v_cy}), list({v_tx, (v_cy + v_s)})}), v_acc, v_a, V(false)});
                    }
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_lines[v_li]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_x0 + v_c1) + (v_tw * V(0.02)))}, {L"y"_k, v_cy}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_li}})})}));
                }else{
                    v_R({v_env, ((v_x0 + v_c1) + (v_tw * V(0.02))), (v_cy - (v_rh * V(0.07))), ((v_lyW * (V(0.3) + (V(0.4) * root[L"r"_k]({v_cut[L"seed"_k], v_r, V(13)})))) * v_inE({v_env, V(0.5), (V(0.1) + (v_r * V(0.05)))})), (v_rh * V(0.14)), v_dim, v_out});
                }
                V v_bs = minimum({(v_rh * V(0.44)), (v_c3 * V(0.7))});
                v_env.invoke(L"rrect"_k, {(((v_x0 + v_tw) - (v_tw * V(0.015))) - v_bs), (v_cy - (v_bs / V(2))), v_bs, v_bs, (v_bs * V(0.2)), V(nullptr), (v_a * (v_isL ? V(1) : V(0.5))), V(false), (v_isL ? v_acc : v_sc[L"sub"_k]), (v_lw * V(1.4))});
                v_label({v_env, string((V(1) + (root[L"h"_k]({v_cut[L"seed"_k], v_r, V(17)}) % V(8)))), (((v_x0 + v_tw) - (v_tw * V(0.015))) - (v_bs / V(2))), v_cy, record({{L"align"_k, L"center"_v}, {L"color"_k, (v_isL ? v_acc : v_sc[L"sub"_k])}, {L"alpha"_k, (v_a * (v_isL ? V(1) : V(0.6)))}, {L"size"_k, (v_bs * V(0.6))}, {L"track"_k, V(0)}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xaThumbIndex"_v, record({
        {L"name"_k, L"爪見出し"_v},
        {L"en"_k, L"Thumb Index"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args72) mutable -> V {
            V v_n = args72[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args73) mutable -> V {
            V v_rng = args73[0];
            V v_cut = args73[1];
            V v_st = args73[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"r"_v, L"r"_v, L"l"_v})})}, {L"nT"_k, v_rng.invoke(L"pick"_k, {list({V(6), V(7), V(8)})})}, {L"act"_k, v_rng.invoke(L"int"_k, {V(0), V(7)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"ink"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args74) mutable -> V {
            V v_env = args74[0];
            V item75 = v_base({v_env});
            V v_W = item75[L"W"_k];
            V v_H = item75[L"H"_k];
            V v_sc = item75[L"sc"_k];
            V v_cut = item75[L"cut"_k];
            V v_Pm = item75[L"Pm"_k];
            V v_M = item75[L"M"_k];
            V v_port = item75[L"port"_k];
            V v_txt = item75[L"txt"_k];
            V v_out = item75[L"out"_k];
            V v_lw = item75[L"lw"_k];
            V v_ls = item75[L"ls"_k];
            V v_no = item75[L"no"_k];
            V v_nT = v_Pm[L"nT"_k];
            V v_act = (v_Pm[L"act"_k] % v_nT);
            V v_right = V(v_Pm[L"side"_k] == L"r"_v);
            V v_th = ((v_H * V(0.84)) / v_nT);
            V v_tw = (v_M * V(0.1));
            V v_y0 = (v_H * V(0.08));
            V v_set = (v_isLatinT({v_txt}) ? L"ABCDEFGH"_v : L"あかさたなはまや"_v);
            V v_dim = v_dimOf({v_sc});
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_pon = v_onCol({v_sc, v_plate});
            V v_first = ([&](V t)->V{return bool(t) ? t : L"・"_v;})(v_slotsOf({v_txt}).invoke(L"find"_k, {formula([&](Arguments args76) mutable -> V {
                V v_c = args76[0];
                return ([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(V(!v_isSp({v_c})));
            })}));
            V v_ay = V(0);
            V v_aw = V(0);
            for(V v_i = V(0); V(v_i < v_nT); (v_i++)){
                verifyBudget();
                V v_e = (v_inE({v_env, V(0.45), (V(0.04) * v_i)}) * v_out);
                V v_on = V(v_i == v_act);
                V v_w = ((v_tw * (v_on ? V(1.55) : V(1))) * v_e);
                V v_y = ((v_y0 + (v_th * v_i)) + (v_th * V(0.08)));
                V v_h = (v_th * V(0.84));
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_x = (v_right ? (v_W - v_w) : (-v_th));
                v_env.invoke(L"rrect"_k, {v_x, v_y, (v_w + v_th), v_h, (v_h * V(0.28)), (v_on ? v_plate : v_dim), V(1), V(false)});
                v_label({v_env, (v_on ? v_first : v_set[(v_i % v_set[L"length"_k])]), (v_right ? ((v_W - (v_w / V(2))) - ((V(1) - v_e) * v_tw)) : (v_w / V(2))), (v_y + (v_h / V(2))), record({{L"align"_k, L"center"_v}, {L"font"_k, (v_on ? v_Pm[L"font"_k] : v_bodyF({v_env}))}, {L"size"_k, (v_h * (v_on ? V(0.6) : V(0.36)))}, {L"color"_k, (v_on ? v_pon : v_sc[L"sub"_k])}, {L"alpha"_k, v_e}, {L"track"_k, V(0)}})});
                if(v_on){
                    (v_ay = (v_y + (v_h / V(2))));
                    (v_aw = v_w);
                }
            }
            V v_availW = ((v_W * V(0.9)) - (v_tw * V(1.75)));
            V v_o = record({{L"lead"_k, V(1.22)}, {L"track"_k, V(0.03)}});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], v_availW, (v_H * (v_port ? V(0.5) : V(0.56))), v_o, (v_port ? V(4) : V(3))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.26))});
            V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, (v_right ? L"left"_v : L"right"_v)}, {L"x"_k, (v_right ? (v_W * V(0.07)) : (v_W * V(0.93)))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_m = root[L"measure"_k]({v_it});
            V v_hy = maximum({(v_H * V(0.07)), (((v_H / V(2)) - (v_m[L"h"_k] / V(2))) - (v_size * V(0.45)))});
            V v_e2 = (v_inE({v_env, V(0.6), V(0.1)}) * v_out);
            V v_hx0 = (v_right ? (v_W * V(0.07)) : ((v_W * V(0.93)) - v_availW));
            v_Ln({v_env, v_hx0, v_hy, (v_hx0 + (v_availW * v_e2)), v_hy, v_sc[L"sub"_k], v_lw, V(0.8)});
            v_label({v_env, (L"INDEX — "_v + string(v_pad2({v_no}))), (v_right ? v_hx0 : (v_hx0 + v_availW)), (v_hy - (v_ls * V(0.9))), record({{L"align"_k, (v_right ? L"left"_v : L"right"_v)}, {L"alpha"_k, (v_inC({v_env, V(0.3), V(0.25)}) * v_out)}})});
            V v_tx = (v_right ? (((v_W * V(0.07)) + v_m[L"w"_k]) + (v_size * V(0.2))) : (((v_W * V(0.93)) - v_m[L"w"_k]) - (v_size * V(0.2))));
            V v_ex = (v_right ? ((v_W - v_aw) - (v_M * V(0.012))) : (v_aw + (v_M * V(0.012))));
            if(([&](V t)->V{return bool(t) ? V(v_e2 > V(0)) : t;})(V((v_right ? (v_ex - v_tx) : (v_tx - v_ex)) > (v_M * V(0.03))))){
                v_Ln({v_env, v_ex, v_ay, root[L"lerp"_k]({v_ex, v_tx, v_e2}), v_ay, v_plate, (v_lw * V(1.5)), V(0.9)});
                v_env.invoke(L"circle"_k, {root[L"lerp"_k]({v_ex, v_tx, v_e2}), v_ay, (v_lw * V(3)), v_plate, V(nullptr), V(1), v_e2, V(false)});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xaColumns"_v, record({
        {L"name"_k, L"段組"_v},
        {L"en"_k, L"Column Setting"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"vcols"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args77) mutable -> V {
            V v_n = args77[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(4)));
        })},
        {L"plan"_k, formula([=](Arguments args78) mutable -> V {
            V v_rng = args78[0];
            V v_cut = args78[1];
            V v_st = args78[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"foot"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"num"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args79) mutable -> V {
            V v_env = args79[0];
            V item80 = v_base({v_env});
            V v_W = item80[L"W"_k];
            V v_H = item80[L"H"_k];
            V v_sc = item80[L"sc"_k];
            V v_cut = item80[L"cut"_k];
            V v_Pm = item80[L"Pm"_k];
            V v_M = item80[L"M"_k];
            V v_port = item80[L"port"_k];
            V v_txt = item80[L"txt"_k];
            V v_out = item80[L"out"_k];
            V v_lw = item80[L"lw"_k];
            V v_ls = item80[L"ls"_k];
            V v_no = item80[L"no"_k];
            V v_n = flatten({v_txt})[L"length"_k];
            V v_latin = v_isLatinT({v_txt});
            V v_C = (V(v_n <= V(7)) ? V(2) : (v_port ? V(2) : V(3)));
            V v_segs = v_smartSplit({v_txt, v_C});
            while(V(v_segs[L"length"_k] > V(3))){
                verifyBudget();
                V v_t = v_segs.invoke(L"pop"_k);
                (v_segs.at((v_segs[L"length"_k] - V(1))) += ((v_latin ? L" "_v : L""_v) + v_t));
            }
            (v_C = v_segs[L"length"_k]);
            V v_o = record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}});
            V v_narrow = formula([=](Arguments args81) mutable -> V {
                V v_s = args81[0];
                V v_k = flatten({v_s})[L"length"_k];
                if(v_latin){
                    return v_splitL({v_s, V(7)});
                }
                return (V(v_k <= V(3)) ? v_s : v_evenSplit({v_s, V(std::ceil(((v_k / V(3))).number()))}).invoke(L"join"_k, {L"\n"_v}));
            });
            (v_segs = v_segs.invoke(L"map"_k, {v_narrow}));
            V v_x0 = (v_W * V(0.07));
            V v_aw = (v_W * V(0.86));
            V v_gut = (v_W * (v_port ? V(0.06) : V(0.045)));
            V v_colW = ((v_aw - (v_gut * (v_C - V(1)))) / v_C);
            V v_headY = (v_H * V(0.13));
            V v_footY = (v_H * V(0.9));
            V v_size = minimum(flatten({list({(v_M * V(0.24))}), v_segs.invoke(L"map"_k, {formula([&](Arguments args82) mutable -> V {
                V v_s = args82[0];
                return root[L"fitSize"_k]({v_s, v_Pm[L"font"_k], (v_colW * V(0.94)), (v_H * V(0.5)), v_o});
            })})}).items());
            V v_e0 = (v_inE({v_env, V(0.5)}) * v_out);
            V v_dim = v_dimOf({v_sc});
            V v_pitch = (v_M * V(0.034));
            v_R({v_env, v_x0, (v_headY - (v_M * V(0.006))), (v_aw * v_e0), (v_M * V(0.006)), v_sc[L"fg"_k], V(1)});
            v_Ln({v_env, v_x0, (v_headY + (v_M * V(0.007))), (v_x0 + (v_aw * v_e0)), (v_headY + (v_M * V(0.007))), v_sc[L"fg"_k], v_lw, V(1)});
            v_label({v_env, (L"P."_v + string(v_pad2({v_no}))), (v_x0 + v_aw), ((v_headY - (v_M * V(0.006))) - v_ls), record({{L"align"_k, L"right"_v}, {L"alpha"_k, (v_inC({v_env, V(0.3), V(0.2)}) * v_out)}})});
            V v_bb = V(nullptr);
            v_segs.invoke(L"forEach"_k, {formula([&](Arguments args83) mutable -> V {
                V v_s = args83[0];
                V v_i = args83[1];
                V v_cx = (v_x0 + (v_i * (v_colW + v_gut)));
                V v_it = assign({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, v_cx}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(2))}}), v_o});
                V v_m = root[L"measure"_k]({v_it});
                V v_top = (v_headY + (v_M * V(0.05)));
                V v_gy0 = (v_Pm[L"foot"_k] ? v_top : ((v_top + v_m[L"h"_k]) + (v_pitch * V(1.3))));
                V v_gy1 = (v_Pm[L"foot"_k] ? ((v_footY - v_m[L"h"_k]) - (v_pitch * V(1.3))) : v_footY);
                (v_it.at(L"y"_k) = (v_Pm[L"foot"_k] ? (v_footY - (v_m[L"h"_k] / V(2))) : (v_top + (v_m[L"h"_k] / V(2)))));
                V v_rows = maximum({V(0), V(std::floor((((v_gy1 - v_gy0) / v_pitch)).number()))});
                v_greek({v_env, v_cx, v_gy0, v_colW, v_rows, v_pitch, v_dim, (V(0.9) * v_out), root[L"h"_k]({v_cut[L"seed"_k], v_i, V(21)}), v_inE({v_env, V(0.6), (V(0.15) + (v_i * V(0.1)))})});
                if(v_Pm[L"num"_k]){
                    v_label({v_env, v_pad2({(v_i + V(1))}), v_cx, ((v_headY - (v_M * V(0.006))) - v_ls), record({{L"alpha"_k, (v_inC({v_env, V(0.3), (V(0.15) + (v_i * V(0.08)))}) * v_out)}, {L"color"_k, v_accentOn({v_sc})}})});
                }
                if(([&](V t)->V{return bool(t) ? V(v_i > V(0)) : t;})(v_Pm[L"rule"_k])){
                    v_Ln({v_env, (v_cx - (v_gut / V(2))), (v_headY + (v_M * V(0.03))), (v_cx - (v_gut / V(2))), root[L"lerp"_k]({(v_headY + (v_M * V(0.03))), v_footY, v_inE({v_env, V(0.7), (V(0.1) + (v_i * V(0.08)))})}), v_sc[L"sub"_k], v_lw, (V(0.7) * v_out)});
                }
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xaInitialPlate"_v, record({
        {L"name"_k, L"白抜き頭文字"_v},
        {L"en"_k, L"Reversed Initial"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"mixed"_v},
        {L"w"_k, V(1.2)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args84) mutable -> V {
            V v_n = args84[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args85) mutable -> V {
            V v_rng = args85[0];
            V v_cut = args85[1];
            V v_st = args85[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"fs"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"body"_v})})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"fg"_v})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"sq"_v, L"sq"_v, L"circle"_v, L"tall"_v})})}, {L"al"_k, v_rng.invoke(L"pick"_k, {list({L"top"_v, L"base"_v, L"mid"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args86) mutable -> V {
            V v_env = args86[0];
            V item87 = v_base({v_env});
            V v_W = item87[L"W"_k];
            V v_H = item87[L"H"_k];
            V v_sc = item87[L"sc"_k];
            V v_cut = item87[L"cut"_k];
            V v_Pm = item87[L"Pm"_k];
            V v_M = item87[L"M"_k];
            V v_port = item87[L"port"_k];
            V v_txt = item87[L"txt"_k];
            V v_out = item87[L"out"_k];
            V v_lw = item87[L"lw"_k];
            V v_ls = item87[L"ls"_k];
            V v_no = item87[L"no"_k];
            V v_arr = v_slotsOf({v_txt});
            V v_init = ([&](V t)->V{return bool(t) ? t : L"?"_v;})(v_arr[V(0)]);
            V v_rest = ([&](V t)->V{return bool(t) ? t : L"…"_v;})(v_arr.invoke(L"slice"_k, {V(1)}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k));
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_pon = v_onCol({v_sc, v_plate});
            V v_o = record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.03)}});
            V v_kx = (V(v_Pm[L"shape"_k] == L"tall"_v) ? V(0.74) : V(1));
            V v_S;
            V v_f;
            V v_size;
            V v_px;
            V v_py;
            V v_it;
            if(V(!v_port)){
                (v_S = minimum({(v_H * V(0.48)), (v_W * V(0.3))}));
                V v_gap = (v_S * V(0.14));
                V v_Sw = (v_S * v_kx);
                (v_f = v_fitBox({v_rest, v_Pm[L"fs"_k], (((v_W * V(0.88)) - v_Sw) - v_gap), v_S, v_o, V(3)}));
                (v_size = minimum({v_f[L"size"_k], (v_S * V(0.5))}));
                (v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(2)}}), v_o}));
                V v_m = root[L"measure"_k]({v_it});
                V v_tot = ((v_Sw + v_gap) + v_m[L"w"_k]);
                (v_px = (((v_W - v_tot) / V(2)) + (v_Sw / V(2))));
                (v_py = (v_H / V(2)));
                (v_it.at(L"x"_k) = ((v_px + (v_Sw / V(2))) + v_gap));
                (v_it.at(L"y"_k) = (V(v_Pm[L"al"_k] == L"top"_v) ? ((v_py - (v_S / V(2))) + (v_m[L"h"_k] / V(2))) : (V(v_Pm[L"al"_k] == L"base"_v) ? ((v_py + (v_S / V(2))) - (v_m[L"h"_k] / V(2))) : v_py)));
            }else{
                (v_S = minimum({(v_W * V(0.46)), (v_H * V(0.26))}));
                V v_gap = (v_S * V(0.16));
                V v_Sw = (v_S * v_kx);
                (v_f = v_fitBox({v_rest, v_Pm[L"fs"_k], (v_W * V(0.84)), (v_H * V(0.36)), v_o, V(4)}));
                (v_size = minimum({v_f[L"size"_k], (v_S * V(0.5))}));
                (v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(2)}}), v_o}));
                V v_m = root[L"measure"_k]({v_it});
                V v_tot = ((v_S + v_gap) + v_m[L"h"_k]);
                V v_bx = maximum({(v_W * V(0.08)), ((v_W - maximum({v_m[L"w"_k], v_Sw})) / V(2))});
                (v_px = (v_bx + (v_Sw / V(2))));
                (v_py = (((v_H - v_tot) / V(2)) + (v_S / V(2))));
                (v_it.at(L"x"_k) = v_bx);
                (v_it.at(L"y"_k) = (((v_py + (v_S / V(2))) + v_gap) + (v_m[L"h"_k] / V(2))));
            }
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.42))}), V(1.4)});
            V v_Sw = (v_S * v_kx);
            if(([&](V t)->V{return bool(t) ? V(v_out > V(0)) : t;})(V(v_e > V(0)))){
                if(V(v_Pm[L"shape"_k] == L"circle"_v)){
                    v_env.invoke(L"circle"_k, {v_px, v_py, ((v_S / V(2)) * v_e), v_plate, V(nullptr), V(1), v_out, V(false)});
                }else{
                    v_R({v_env, (v_px - ((v_Sw / V(2)) * v_e)), (v_py - ((v_S / V(2)) * v_e)), (v_Sw * v_e), (v_S * v_e), v_plate, v_out});
                }
            }
            V v_gs = minimum({(v_S * (V(v_Pm[L"shape"_k] == L"circle"_v) ? V(0.6) : V(0.76))), root[L"fitSize"_k]({v_init, v_Pm[L"font"_k], (v_Sw * V(0.84)), (v_S * V(0.84))})});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_init}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_gs}, {L"x"_k, v_px}, {L"y"_k, v_py}, {L"color"_k, v_pon}, {L"mi"_k, V(0)}})});
            V v_e2 = (v_inE({v_env, V(0.6), V(0.2)}) * v_out);
            if(([&](V t)->V{return bool(t) ? V(v_e2 > V(0)) : t;})(V(!v_port))){
                V v_y = (V(v_Pm[L"al"_k] == L"base"_v) ? (v_py - (v_S / V(2))) : (v_py + (v_S / V(2))));
                v_Ln({v_env, (v_px + (v_Sw / V(2))), v_y, ((v_px + (v_Sw / V(2))) + ((((v_it[L"x"_k] - v_px) - (v_Sw / V(2))) + root[L"measure"_k]({v_it})[L"w"_k]) * v_e2)), v_y, v_plate, (v_lw * V(1.5)), V(1)});
            }
            (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            return (v_bb ? v_U({v_bb, record({{L"x0"_k, (v_px - (v_Sw / V(2)))}, {L"y0"_k, (v_py - (v_S / V(2)))}, {L"x1"_k, (v_px + (v_Sw / V(2)))}, {L"y1"_k, (v_py + (v_S / V(2)))}})}) : v_bb);
        })}
    })});
    v_reg({L"xaSplitBaseline"_v, record({
        {L"name"_k, L"段違い基線"_v},
        {L"en"_k, L"Split Baseline"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"emotional"_v})},
        {L"ae"_k, L"mixed"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args88) mutable -> V {
            V v_n = args88[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args89) mutable -> V {
            V v_rng = args89[0];
            V v_cut = args89[1];
            V v_st = args89[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"tick"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V item91 = v_base({v_env});
            V v_W = item91[L"W"_k];
            V v_H = item91[L"H"_k];
            V v_sc = item91[L"sc"_k];
            V v_cut = item91[L"cut"_k];
            V v_Pm = item91[L"Pm"_k];
            V v_M = item91[L"M"_k];
            V v_port = item91[L"port"_k];
            V v_txt = item91[L"txt"_k];
            V v_out = item91[L"out"_k];
            V v_lw = item91[L"lw"_k];
            V v_ls = item91[L"ls"_k];
            V v_no = item91[L"no"_k];
            V v_n = flatten({v_txt})[L"length"_k];
            V v_latin = v_isLatinT({v_txt});
            V v_parts = v_splitL({v_txt, V(std::ceil(((v_n / V(2))).number()))}).invoke(L"split"_k, {L"\n"_v});
            if(V(v_parts[L"length"_k] < V(2))){
                V v_a = flatten({v_txt});
                V v_h = V(std::ceil(((v_a[L"length"_k] / V(2))).number()));
                (v_parts = list({v_a.invoke(L"slice"_k, {V(0), v_h}).invoke(L"join"_k, {L""_v}), v_a.invoke(L"slice"_k, {v_h}).invoke(L"join"_k, {L""_v})}));
            }
            V v_A = v_parts[V(0)];
            V v_B = v_parts.invoke(L"slice"_k, {V(1)}).invoke(L"join"_k, {(v_latin ? L" "_v : L""_v)});
            V v_aw = (v_port ? (v_W * V(0.76)) : (v_W * V(0.56)));
            V v_mh = (v_port ? (v_H * V(0.2)) : (v_H * V(0.3)));
            V v_size = minimum({root[L"fitSize"_k]({v_A, v_Pm[L"font"_k], v_aw, v_mh, record({{L"track"_k, V(0.03)}})}), root[L"fitSize"_k]({v_B, v_Pm[L"font"_k], v_aw, v_mh, record({{L"track"_k, V(0.03)}})}), (v_M * V(0.26))});
            V v_dy = ((v_size * (v_port ? V(0.95) : V(0.6))) * v_Pm[L"dir"_k]);
            V v_yA = ((v_H / V(2)) - v_dy);
            V v_yB = ((v_H / V(2)) + v_dy);
            V v_iA = record({{L"text"_k, v_A}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.07))}, {L"y"_k, v_yA}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}});
            V v_iB = record({{L"text"_k, v_B}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"right"_v}, {L"x"_k, (v_W * V(0.93))}, {L"y"_k, v_yB}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(3)}});
            V v_mA = root[L"measure"_k]({v_iA});
            V v_mB = root[L"measure"_k]({v_iB});
            V v_bA = (v_yA + (v_size * V(0.6)));
            V v_bB = (v_yB + (v_size * V(0.6)));
            V v_xa = (((v_W * V(0.07)) + v_mA[L"w"_k]) + (v_size * V(0.18)));
            V v_xb = (((v_W * V(0.93)) - v_mB[L"w"_k]) - (v_size * V(0.18)));
            V v_rc = (v_Pm[L"acc"_k] ? v_accentOn({v_sc}) : v_sc[L"fg"_k]);
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.7))})});
            if(V(v_out > V(0))){
                if(V(v_env[L"pOut"_k] > V(0))){
                    v_env.invoke(L"polyPartial"_k, {list({list({(v_W + V(10)), v_bB}), list({v_xb, v_bB}), list({v_xa, v_bA}), list({(-V(10)), v_bA})}), v_out, v_rc, maximum({V(2), (v_size * V(0.022))}), V(1), V(false)});
                }else{
                    v_env.invoke(L"polyPartial"_k, {list({list({(-V(10)), v_bA}), list({v_xa, v_bA}), list({v_xb, v_bB}), list({(v_W + V(10)), v_bB})}), v_e, v_rc, maximum({V(2), (v_size * V(0.022))}), V(1), V(false)});
                }
            }
            if(v_Pm[L"tick"_k]){
                V v_a = (v_inC({v_env, V(0.3), V(0.45)}) * v_out);
                for(V v_k = V(0); V(v_k < V(5)); (v_k++)){
                    verifyBudget();
                    v_Ln({v_env, ((v_W * V(0.07)) + ((v_k * v_size) * V(0.5))), v_bA, ((v_W * V(0.07)) + ((v_k * v_size) * V(0.5))), (v_bA + (v_size * V(0.07))), v_rc, v_lw, v_a});
                    v_Ln({v_env, ((v_W * V(0.93)) - ((v_k * v_size) * V(0.5))), v_bB, ((v_W * V(0.93)) - ((v_k * v_size) * V(0.5))), (v_bB + (v_size * V(0.07))), v_rc, v_lw, v_a});
                }
                v_label({v_env, (L"BL "_v + string((V(v_Pm[L"dir"_k] > V(0)) ? L"+"_v : L"−"_v)) + string(round((V(std::abs((v_dy).number())) * V(2))))), (((v_xa + v_xb) / V(2)) + (v_size * V(0.12))), (((v_bA + v_bB) / V(2)) + (v_ls * V(0.9))), record({{L"alpha"_k, v_a}})});
            }
            return v_U({root[L"mainDraw"_k]({v_env, v_iA}), root[L"mainDraw"_k]({v_env, v_iB})});
        })}
    })});
    v_reg({L"xaHalfKnock"_v, record({
        {L"name"_k, L"版またぎ"_v},
        {L"en"_k, L"Plate Straddle"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.2)},
        {L"treat"_k, L"safe"_v},
        {L"emph"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args92) mutable -> V {
            V v_n = args92[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(20)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args93) mutable -> V {
            V v_rng = args93[0];
            V v_cut = args93[1];
            V v_st = args93[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"edge"_k, v_rng.invoke(L"pick"_k, {list({L"h"_v, L"h"_v, L"v"_v})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1)})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"fg"_v, L"accent"_v, L"ink"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args94) mutable -> V {
            V v_env = args94[0];
            V item95 = v_base({v_env});
            V v_W = item95[L"W"_k];
            V v_H = item95[L"H"_k];
            V v_sc = item95[L"sc"_k];
            V v_cut = item95[L"cut"_k];
            V v_Pm = item95[L"Pm"_k];
            V v_M = item95[L"M"_k];
            V v_port = item95[L"port"_k];
            V v_txt = item95[L"txt"_k];
            V v_out = item95[L"out"_k];
            V v_lw = item95[L"lw"_k];
            V v_ls = item95[L"ls"_k];
            V v_no = item95[L"no"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(10), V(5)});
            V v_lead = V(1.2);
            V v_L = v_mt.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.6)), record({{L"lead"_k, v_lead}, {L"track"_k, V(0.02)}})}), (v_M * V(0.34))});
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_pon = v_onCol({v_sc, v_plate});
            V v_q = (v_inE({v_env, V(0.5)}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            V v_horiz = V(v_Pm[L"edge"_k] == L"h"_v);
            V v_edge = (v_horiz ? (((v_H / V(2)) + (((V(std::floor((((v_L - V(1)) / V(2))).number())) - ((v_L - V(1)) / V(2))) * v_size) * v_lead)) + (v_size * V(0.03))) : (v_W / V(2)));
            V v_pr;
            V v_cr;
            if(v_horiz){
                V v_y = (v_Pm[L"side"_k] ? (v_H - ((v_H - v_edge) * v_q)) : (v_edge * v_q));
                (v_pr = (v_Pm[L"side"_k] ? list({(-v_W), v_y, (v_W * V(3)), (v_H * V(2))}) : list({(-v_W), (-v_H), (v_W * V(3)), (v_H + v_y)})));
                (v_cr = (v_Pm[L"side"_k] ? list({(-v_W), (-v_H), (v_W * V(3)), (v_H + v_y)}) : list({(-v_W), v_y, (v_W * V(3)), (v_H * V(2))})));
            }else{
                V v_x = (v_Pm[L"side"_k] ? (v_W - ((v_W - v_edge) * v_q)) : (v_edge * v_q));
                (v_pr = (v_Pm[L"side"_k] ? list({v_x, (-v_H), (v_W * V(2)), (v_H * V(3))}) : list({(-v_W), (-v_H), (v_W + v_x), (v_H * V(3))})));
                (v_cr = (v_Pm[L"side"_k] ? list({(-v_W), (-v_H), (v_W + v_x), (v_H * V(3))}) : list({v_x, (-v_H), (v_W * V(2)), (v_H * V(3))})));
            }
            if(V(v_q > V(0))){
                v_R({v_env, v_pr[V(0)], v_pr[V(1)], v_pr[V(2)], v_pr[V(3)], v_plate, V(1)});
            }
            V v_mk = formula([=](Arguments args96) mutable -> V {
                V v_color = args96[0];
                return record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, v_lead}, {L"track"_k, V(0.02)}, {L"color"_k, v_color}});
            });
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_cr[V(0)], v_cr[V(1)], v_cr[V(2)], v_cr[V(3)]});
            v_ctx.invoke(L"clip"_k);
            V v_bb = root[L"mainDraw"_k]({v_env, v_mk({v_sc[L"fg"_k]})});
            v_ctx.invoke(L"restore"_k);
            if(V(v_q > V(0))){
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_pr[V(0)], v_pr[V(1)], v_pr[V(2)], v_pr[V(3)]});
                v_ctx.invoke(L"clip"_k);
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_mk({v_pon})})}));
                v_ctx.invoke(L"restore"_k);
            }
            V v_a = (v_inC({v_env, V(0.3), V(0.35)}) * v_out);
            if(v_horiz){
                V v_s = (v_Pm[L"side"_k] ? V(1) : (-V(1)));
                v_label({v_env, L"NEGA"_v, (v_W * V(0.05)), (v_edge + (v_s * v_ls)), record({{L"color"_k, v_pon}, {L"alpha"_k, (v_a * (V(v_q > V(0.98)) ? V(1) : V(0)))}})});
                v_label({v_env, L"POSI"_v, (v_W * V(0.05)), (v_edge - (v_s * v_ls)), record({{L"alpha"_k, v_a}})});
            }else{
                V v_s = (v_Pm[L"side"_k] ? V(1) : (-V(1)));
                v_label({v_env, L"NEGA"_v, (v_edge + ((v_s * v_ls) * V(0.8))), (v_H * V(0.95)), record({{L"color"_k, v_pon}, {L"alpha"_k, (v_a * (V(v_q > V(0.98)) ? V(1) : V(0)))}, {L"align"_k, (V(v_s > V(0)) ? L"left"_v : L"right"_v)}})});
                v_label({v_env, L"POSI"_v, (v_edge - ((v_s * v_ls) * V(0.8))), (v_H * V(0.95)), record({{L"alpha"_k, v_a}, {L"align"_k, (V(v_s > V(0)) ? L"right"_v : L"left"_v)}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xaFormCombs"_v, record({
        {L"name"_k, L"記入欄"_v},
        {L"en"_k, L"Form Field"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args97) mutable -> V {
            V v_n = args97[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args98) mutable -> V {
            V v_rng = args98[0];
            V v_cut = args98[1];
            V v_st = args98[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v, L"display"_v})})})}, {L"hd"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v})})}, {L"full"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"chk"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args99) mutable -> V {
            V v_env = args99[0];
            V item100 = v_base({v_env});
            V v_W = item100[L"W"_k];
            V v_H = item100[L"H"_k];
            V v_sc = item100[L"sc"_k];
            V v_cut = item100[L"cut"_k];
            V v_Pm = item100[L"Pm"_k];
            V v_M = item100[L"M"_k];
            V v_port = item100[L"port"_k];
            V v_txt = item100[L"txt"_k];
            V v_out = item100[L"out"_k];
            V v_lw = item100[L"lw"_k];
            V v_ls = item100[L"ls"_k];
            V v_no = item100[L"no"_k];
            V v_slots = v_slotsOf({v_txt});
            V v_per = (v_port ? V(5) : V(8));
            V v_rowsA = (V(v_slots[L"length"_k] <= v_per) ? list({v_slots.invoke(L"join"_k, {L""_v})}) : v_evenSplit({v_slots.invoke(L"join"_k, {L""_v}), V(std::ceil(((v_slots[L"length"_k] / v_per)).number()))})).invoke(L"map"_k, {formula([&](Arguments args101) mutable -> V {
                V v_l = args101[0];
                return flatten({v_l});
            })});
            V v_rows = v_rowsA[L"length"_k];
            V v_mxn = maximum(flatten({v_rowsA.invoke(L"map"_k, {formula([&](Arguments args102) mutable -> V {
                V v_r = args102[0];
                return v_r[L"length"_k];
            })})}).items());
            V v_cell = minimum({((v_W * V(0.8)) / v_mxn), ((v_H * V(0.56)) / (v_rows * V(1.5))), (v_M * V(0.26))});
            V v_pitch = (v_cell * V(1.5));
            V v_bw = (v_cell * v_mxn);
            V v_x0 = ((v_W - v_bw) / V(2));
            V v_y0 = (((v_H / V(2)) - ((v_rows * v_pitch) / V(2))) + (v_cell * V(0.1)));
            V v_padF = (v_cell * V(0.4));
            V v_fx0 = (v_x0 - v_padF);
            V v_fy0 = ((v_y0 - v_padF) - (v_ls * V(2.2)));
            V v_fw = (v_bw + (v_padF * V(2)));
            V v_fh = ((((v_rows * v_pitch) + (v_padF * V(1.4))) + (v_ls * V(2.2))) + (v_Pm[L"chk"_k] ? (v_ls * V(2.6)) : V(0)));
            V v_e0 = (v_inE({v_env, V(0.5)}) * v_out);
            V v_head = v_pickPlate({v_sc, v_Pm[L"hd"_k]});
            V v_hon = v_onCol({v_sc, v_head});
            V v_la = (v_inC({v_env, V(0.3), V(0.25)}) * v_out);
            if(V(v_e0 > V(0))){
                v_env.invoke(L"polyPartial"_k, {list({list({v_fx0, v_fy0}), list({(v_fx0 + v_fw), v_fy0}), list({(v_fx0 + v_fw), (v_fy0 + v_fh)}), list({v_fx0, (v_fy0 + v_fh)}), list({v_fx0, v_fy0})}), v_e0, v_sc[L"sub"_k], (v_lw * V(1.4)), V(0.9), V(false)});
            }
            v_R({v_env, v_fx0, v_fy0, ((v_fw * V(0.36)) * v_e0), (v_ls * V(1.9)), v_head, V(1)});
            v_label({v_env, (L"FORM "_v + string(v_pad2({v_no})) + L"-A"_v), (v_fx0 + (v_ls * V(0.6))), (v_fy0 + (v_ls * V(0.95))), record({{L"color"_k, v_hon}, {L"alpha"_k, v_la}})});
            v_label({v_env, (L""_v + string(root[L"glyphCount"_k]({v_txt})) + L" / "_v + string((v_mxn * v_rows))), ((v_fx0 + v_fw) - (v_ls * V(0.6))), (v_fy0 + (v_ls * V(0.95))), record({{L"align"_k, L"right"_v}, {L"alpha"_k, v_la}})});
            V v_bb = V(nullptr);
            V v_gi = V(0);
            v_rowsA.invoke(L"forEach"_k, {formula([&](Arguments args103) mutable -> V {
                V v_row = args103[0];
                V v_r = args103[1];
                V v_yb = ((v_y0 + (v_r * v_pitch)) + (v_cell * V(1.12)));
                V v_e = (v_inE({v_env, V(0.5), (V(0.1) + (v_r * V(0.08)))}) * v_out);
                v_Ln({v_env, v_x0, v_yb, (v_x0 + (v_bw * v_e)), v_yb, v_sc[L"fg"_k], (v_lw * V(1.6)), V(1)});
                for(V v_k = V(0); V(v_k <= v_mxn); (v_k++)){
                    verifyBudget();
                    V v_end = ([&](V t)->V{return bool(t) ? t : V(v_k == v_mxn);})(V(v_k == V(0)));
                    V v_hh = ((v_cell * (([&](V t)->V{return bool(t) ? t : v_Pm[L"full"_k];})(v_end) ? V(1) : V(0.3))) * v_e);
                    v_Ln({v_env, (v_x0 + (v_k * v_cell)), v_yb, (v_x0 + (v_k * v_cell)), (v_yb - v_hh), (v_end ? v_sc[L"fg"_k] : v_sc[L"sub"_k]), (v_end ? (v_lw * V(1.6)) : v_lw), V(1)});
                }
                v_row.invoke(L"forEach"_k, {formula([&](Arguments args104) mutable -> V {
                    V v_ch = args104[0];
                    V v_k = args104[1];
                    if(V(!v_isSp({v_ch}))){
                        (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_cell * V(0.72))}, {L"x"_k, (v_x0 + ((v_k + V(0.5)) * v_cell))}, {L"y"_k, (v_yb - (v_cell * V(0.52)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_gi}})})}));
                    }
                    (v_gi++);
                    return {};
                })});
                return {};
            })});
            if(v_Pm[L"chk"_k]){
                V v_cy = ((v_fy0 + v_fh) - (v_ls * V(1.5)));
                V v_bs = (v_ls * V(1.2));
                V v_cx = (v_fx0 + v_padF);
                v_frame({v_env, v_cx, (v_cy - (v_bs / V(2))), v_bs, v_bs, v_sc[L"fg"_k], (v_lw * V(1.4)), v_la});
                V v_ec = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.55)) / V(0.25))})}) * v_out);
                if(V(v_ec > V(0))){
                    v_env.invoke(L"polyPartial"_k, {list({list({(v_cx + (v_bs * V(0.15))), v_cy}), list({(v_cx + (v_bs * V(0.42))), (v_cy + (v_bs * V(0.3)))}), list({(v_cx + (v_bs * V(1.05))), (v_cy - (v_bs * V(0.55)))})}), v_ec, v_accentOn({v_sc}), (v_lw * V(3)), V(1), V(false)});
                }
                v_label({v_env, L"CONFIRMED"_v, (v_cx + (v_bs * V(1.5))), v_cy, record({{L"alpha"_k, v_la}})});
                v_frame({v_env, (v_cx + (v_fw * V(0.5))), (v_cy - (v_bs / V(2))), v_bs, v_bs, v_sc[L"sub"_k], (v_lw * V(1.4)), v_la});
                v_label({v_env, L"VOID"_v, ((v_cx + (v_fw * V(0.5))) + (v_bs * V(1.5))), v_cy, record({{L"alpha"_k, v_la}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xaWaybill"_v, record({
        {L"name"_k, L"送り状"_v},
        {L"en"_k, L"Shipping Label"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args105) mutable -> V {
            V v_n = args105[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args106) mutable -> V {
            V v_rng = args106[0];
            V v_cut = args106[1];
            V v_st = args106[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"code"_k, v_rng.invoke(L"pick"_k, {list({L"KX"_v, L"JZ"_v, L"TY"_v, L"OS"_v, L"NR"_v, L"HK"_v})})}, {L"num"_k, v_rng.invoke(L"int"_k, {V(1), V(99)})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), (-V(1.5)), V(1.5)})})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args107) mutable -> V {
            V v_env = args107[0];
            V item108 = v_base({v_env});
            V v_W = item108[L"W"_k];
            V v_H = item108[L"H"_k];
            V v_sc = item108[L"sc"_k];
            V v_cut = item108[L"cut"_k];
            V v_Pm = item108[L"Pm"_k];
            V v_M = item108[L"M"_k];
            V v_port = item108[L"port"_k];
            V v_txt = item108[L"txt"_k];
            V v_out = item108[L"out"_k];
            V v_lw = item108[L"lw"_k];
            V v_ls = item108[L"ls"_k];
            V v_no = item108[L"no"_k];
            V v_cw = (v_port ? (v_W * V(0.86)) : minimum({(v_W * V(0.8)), ((v_H * V(0.8)) * V(1.5))}));
            V v_ch = (v_port ? minimum({(v_H * V(0.66)), (v_cw * V(1.3))}) : (v_H * V(0.8)));
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_paper = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_paper});
            V v_faint = root[L"mix"_k]({v_paper, v_ink, V(0.35)});
            V v_mono = v_monoF({v_env});
            return v_tilted({v_env, (v_W / V(2)), (v_H / V(2)), v_Pm[L"tilt"_k], formula([=](Arguments ) mutable -> V {
                V v_e = v_inE({v_env, V(0.4)});
                V v_la = (v_inC({v_env, V(0.3), V(0.22)}) * v_out);
                V v_bl = maximum({V(3), (v_M * V(0.006))});
                V v_e2 = v_inE({v_env, V(0.55), V(0.12)});
                v_R({v_env, v_x0, v_y0, v_cw, (v_ch * v_e), v_paper, v_out});
                V v_fx = (v_x0 + (v_bl * V(2.5)));
                V v_fy = (v_y0 + (v_bl * V(2.5)));
                V v_fw = (v_cw - (v_bl * V(5)));
                V v_fh = (v_ch - (v_bl * V(5)));
                V v_y1 = (v_fy + (v_fh * V(0.24)));
                V v_y2 = (v_fy + (v_fh * V(0.76)));
                if(([&](V t)->V{return bool(t) ? V(v_out > V(0)) : t;})(V(v_e2 > V(0)))){
                    v_env.invoke(L"polyPartial"_k, {list({list({v_fx, v_fy}), list({(v_fx + v_fw), v_fy}), list({(v_fx + v_fw), (v_fy + v_fh)}), list({v_fx, (v_fy + v_fh)}), list({v_fx, v_fy})}), v_e2, v_ink, v_bl, v_out, V(false)});
                }
                v_Ln({v_env, v_fx, v_y1, (v_fx + (v_fw * v_e2)), v_y1, v_ink, (v_bl * V(0.7)), v_out});
                v_Ln({v_env, (v_fx + v_fw), v_y2, ((v_fx + v_fw) - (v_fw * v_e2)), v_y2, v_ink, (v_bl * V(0.7)), v_out});
                V v_xv = (v_fx + (v_fw * (v_Pm[L"flip"_k] ? V(0.36) : V(0.64))));
                v_Ln({v_env, v_xv, v_fy, v_xv, (v_fy + ((v_y1 - v_fy) * v_e2)), v_ink, (v_bl * V(0.7)), v_out});
                V v_fromX = (v_Pm[L"flip"_k] ? v_xv : v_fx);
                V v_fromW = (v_Pm[L"flip"_k] ? ((v_fx + v_fw) - v_xv) : (v_xv - v_fx));
                V v_codeX = (v_Pm[L"flip"_k] ? v_fx : v_xv);
                V v_codeW = (v_fw - v_fromW);
                v_label({v_env, L"FROM"_v, (v_fromX + (v_ls * V(0.8))), (v_fy + (v_ls * V(1.3))), record({{L"color"_k, v_ink}, {L"alpha"_k, v_la}, {L"size"_k, (v_ls * V(0.9))}})});
                v_greek({v_env, (v_fromX + (v_ls * V(0.8))), (v_fy + (v_ls * V(2.6))), (v_fromW * V(0.6)), V(2), (v_ls * V(1.1)), v_faint, v_la, v_cut[L"seed"_k], v_inE({v_env, V(0.5), V(0.25)})});
                v_R({v_env, v_codeX, v_fy, v_codeW, ((v_y1 - v_fy) * v_e2), v_ink, v_out});
                V v_code = (L""_v + string(v_Pm[L"code"_k]) + L"-"_v + string(v_pad2({v_Pm[L"num"_k]})));
                v_label({v_env, v_code, (v_codeX + (v_codeW / V(2))), ((v_fy + v_y1) / V(2)), record({{L"align"_k, L"center"_v}, {L"color"_k, v_paper}, {L"alpha"_k, v_la}, {L"font"_k, v_mono}, {L"size"_k, minimum({((v_y1 - v_fy) * V(0.5)), root[L"fitSize"_k]({v_code, v_mono, (v_codeW * V(0.8)), V(1000000), record({{L"track"_k, V(0.06)}})})})}, {L"track"_k, V(0.06)}})});
                v_label({v_env, L"TO"_v, (v_fx + (v_ls * V(0.8))), (v_y1 + (v_ls * V(1.3))), record({{L"color"_k, v_ink}, {L"alpha"_k, v_la}, {L"size"_k, (v_ls * V(0.9))}})});
                v_barcode({v_env, (v_fx + (v_ls * V(0.8))), (v_y2 + (((v_fy + v_fh) - v_y2) * V(0.22))), (v_fw * V(0.5)), (((v_fy + v_fh) - v_y2) * V(0.56)), v_ink, v_la, v_cut[L"seed"_k], v_inE({v_env, V(0.6), V(0.3)})});
                v_label({v_env, (L"PCS 1/1"_v), ((v_fx + v_fw) - (v_ls * V(0.8))), (v_y2 + (((v_fy + v_fh) - v_y2) * V(0.33))), record({{L"align"_k, L"right"_v}, {L"color"_k, v_ink}, {L"alpha"_k, v_la}})});
                v_label({v_env, (L"No."_v + string(string((V(100000) + (root[L"h"_k]({v_cut[L"seed"_k], V(9)}) % V(899999)))))), ((v_fx + v_fw) - (v_ls * V(0.8))), (v_y2 + (((v_fy + v_fh) - v_y2) * V(0.68))), record({{L"align"_k, L"right"_v}, {L"color"_k, v_faint}, {L"alpha"_k, v_la}})});
                V v_o = record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_fw * V(0.88)), ((v_y2 - v_y1) * V(0.7)), v_o, (v_port ? V(4) : V(3))});
                V v_size = minimum({v_f[L"size"_k], (v_M * V(0.26))});
                return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (((v_y1 + v_y2) / V(2)) + (v_ls * V(0.5)))}, {L"color"_k, v_ink}}), v_o})});
            })});
        })}
    })});
    v_reg({L"xaErrata"_v, record({
        {L"name"_k, L"正誤表"_v},
        {L"en"_k, L"Errata Slip"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args110) mutable -> V {
            V v_n = args110[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(20)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args111) mutable -> V {
            V v_rng = args111[0];
            V v_cut = args111[1];
            V v_st = args111[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"strike"_k, v_rng.invoke(L"pick"_k, {list({L"line"_v, L"double"_v, L"wave"_v})})}, {L"pg"_k, v_rng.invoke(L"int"_k, {V(3), V(240)})}, {L"ln"_k, v_rng.invoke(L"int"_k, {V(1), V(24)})}});
        })},
        {L"render"_k, formula([=](Arguments args112) mutable -> V {
            V v_env = args112[0];
            V item113 = v_base({v_env});
            V v_W = item113[L"W"_k];
            V v_H = item113[L"H"_k];
            V v_sc = item113[L"sc"_k];
            V v_cut = item113[L"cut"_k];
            V v_Pm = item113[L"Pm"_k];
            V v_M = item113[L"M"_k];
            V v_port = item113[L"port"_k];
            V v_txt = item113[L"txt"_k];
            V v_out = item113[L"out"_k];
            V v_lw = item113[L"lw"_k];
            V v_ls = item113[L"ls"_k];
            V v_no = item113[L"no"_k];
            V v_latin = v_isLatinT({v_txt});
            V v_labs = (v_latin ? list({L"FOR"_v, L"READ"_v}) : list({L"誤"_v, L"正"_v}));
            V v_tw = (v_W * V(0.86));
            V v_x0 = (v_W * V(0.07));
            V v_lc = (v_M * (v_latin ? V(0.15) : V(0.12)));
            V v_hh = (v_ls * V(2.4));
            V v_h1 = (v_H * (v_port ? V(0.2) : V(0.25)));
            V v_h2 = (v_H * (v_port ? V(0.38) : V(0.44)));
            V v_th = ((v_hh + v_h1) + v_h2);
            V v_y0 = ((v_H - v_th) / V(2));
            V v_acc = v_accentOn({v_sc});
            V v_pad = (v_M * V(0.035));
            V v_o = record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.03)}});
            V v_e = (v_inE({v_env, V(0.6)}) * v_out);
            V v_la = (v_inC({v_env, V(0.3), V(0.2)}) * v_out);
            v_R({v_env, v_x0, ((v_y0 + v_hh) - (v_M * V(0.005))), (v_tw * v_e), (v_M * V(0.005)), v_sc[L"fg"_k], V(1)});
            v_Ln({v_env, v_x0, ((v_y0 + v_hh) + v_h1), (v_x0 + (v_tw * v_e)), ((v_y0 + v_hh) + v_h1), v_sc[L"sub"_k], v_lw, V(0.8)});
            v_R({v_env, (v_x0 + (v_tw * (V(1) - v_e))), (v_y0 + v_th), (v_tw * v_e), (v_M * V(0.005)), v_sc[L"fg"_k], V(1)});
            v_Ln({v_env, (v_x0 + v_lc), (v_y0 + v_hh), (v_x0 + v_lc), ((v_y0 + v_hh) + ((v_h1 + v_h2) * v_e)), v_sc[L"sub"_k], v_lw, V(0.8)});
            v_label({v_env, (v_latin ? L"ERRATA"_v : L"正誤表"_v), v_x0, (v_y0 + (v_hh * V(0.42))), record({{L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_ls * V(1.25))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_la}, {L"track"_k, V(0.3)}})});
            v_label({v_env, (L"p."_v + string(v_Pm[L"pg"_k]) + L"  l."_v + string(v_Pm[L"ln"_k])), (v_x0 + v_tw), (v_y0 + (v_hh * V(0.42))), record({{L"align"_k, L"right"_v}, {L"alpha"_k, v_la}})});
            V v_lsz2 = (v_latin ? (v_lc * V(0.24)) : (v_lc * V(0.44)));
            v_label({v_env, v_labs[V(0)], (v_x0 + (v_lc / V(2))), ((v_y0 + v_hh) + (v_h1 / V(2))), record({{L"align"_k, L"center"_v}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_lsz2}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_la}, {L"track"_k, V(0.05)}})});
            v_label({v_env, v_labs[V(1)], (v_x0 + (v_lc / V(2))), (((v_y0 + v_hh) + v_h1) + (v_h2 / V(2))), record({{L"align"_k, L"center"_v}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_lsz2}, {L"color"_k, v_acc}, {L"alpha"_k, v_la}, {L"track"_k, V(0.05)}})});
            V v_fw = v_fitBox({v_txt, v_Pm[L"font"_k], ((v_tw - v_lc) - (v_pad * V(2))), (v_h1 * V(0.68)), v_o, V(2)});
            V v_wi = assign({record({{L"text"_k, v_fw[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_fw[L"size"_k]}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_x0 + v_lc) + v_pad)}, {L"y"_k, ((v_y0 + v_hh) + (v_h1 / V(2)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (V(0.8) * v_la)}, {L"ghost"_k, V(false)}}), v_o});
            v_env.invoke(L"draw"_k, {v_wi});
            V v_gl = v_glyphPts({v_wi});
            V v_rowsX = record();
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args114) mutable -> V {
                V v_g = args114[0];
                V v_r = ([&](V t)->V{return bool(t) ? t : (v_rowsX.at(v_g[L"li"_k]) = record({{L"a"_k, V(1000000000)}, {L"b"_k, (-V(1000000000))}, {L"y"_k, v_g[L"y"_k]}}));})(v_rowsX[v_g[L"li"_k]]);
                (v_r.at(L"a"_k) = minimum({v_r[L"a"_k], (v_g[L"x"_k] - (v_g[L"w"_k] / V(2)))}));
                (v_r.at(L"b"_k) = maximum({v_r[L"b"_k], (v_g[L"x"_k] + (v_g[L"w"_k] / V(2)))}));
                return {};
            })});
            V v_es = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.35)) / V(0.4))})}) * v_out);
            if(V(v_es > V(0))){
                keys(v_rowsX).invoke(L"forEach"_k, {formula([&](Arguments args115) mutable -> V {
                    V v_k = args115[0];
                    V v_r = v_rowsX[v_k];
                    V v_xa = (v_r[L"a"_k] - (v_fw[L"size"_k] * V(0.1)));
                    V v_xb = root[L"lerp"_k]({v_xa, (v_r[L"b"_k] + (v_fw[L"size"_k] * V(0.1))), v_es});
                    V v_sw = maximum({V(2), (v_fw[L"size"_k] * V(0.045))});
                    if(V(v_Pm[L"strike"_k] == L"wave"_v)){
                        V v_pts = list({});
                        for(V v_x = v_xa; V(v_x <= v_xb); (v_x += (v_fw[L"size"_k] * V(0.08)))){
                            verifyBudget();
                            v_pts.invoke(L"push"_k, {list({v_x, (v_r[L"y"_k] + ((V(std::sin((((v_x - v_xa) / (v_fw[L"size"_k] * V(0.16)))).number())) * v_fw[L"size"_k]) * V(0.07)))})});
                        }
                        if(V(v_pts[L"length"_k] > V(1))){
                            v_env.invoke(L"line"_k, {v_pts, v_acc, v_sw, V(1), V(false)});
                        }
                    }else{
                        if(V(v_Pm[L"strike"_k] == L"double"_v)){
                            v_Ln({v_env, v_xa, (v_r[L"y"_k] - (v_fw[L"size"_k] * V(0.08))), v_xb, (v_r[L"y"_k] - (v_fw[L"size"_k] * V(0.08))), v_acc, (v_sw * V(0.7))});
                            v_Ln({v_env, v_xa, (v_r[L"y"_k] + (v_fw[L"size"_k] * V(0.08))), v_xb, (v_r[L"y"_k] + (v_fw[L"size"_k] * V(0.08))), v_acc, (v_sw * V(0.7))});
                        }else{
                            v_Ln({v_env, v_xa, v_r[L"y"_k], v_xb, v_r[L"y"_k], v_acc, v_sw});
                        }
                    }
                    return {};
                })});
            }
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], ((v_tw - v_lc) - (v_pad * V(2))), (v_h2 * V(0.78)), v_o, (v_port ? V(4) : V(3))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_x0 + v_lc) + v_pad)}, {L"y"_k, (((v_y0 + v_hh) + v_h1) + (v_h2 / V(2)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    v_reg({L"xaTabStops"_v, record({
        {L"name"_k, L"タブ揃え"_v},
        {L"en"_k, L"Tab Stops"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args116) mutable -> V {
            V v_n = args116[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args117) mutable -> V {
            V v_rng = args117[0];
            V v_cut = args117[1];
            V v_st = args117[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"body"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}, {L"guide"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"arrow"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args118) mutable -> V {
            V v_env = args118[0];
            V item119 = v_base({v_env});
            V v_W = item119[L"W"_k];
            V v_H = item119[L"H"_k];
            V v_sc = item119[L"sc"_k];
            V v_cut = item119[L"cut"_k];
            V v_Pm = item119[L"Pm"_k];
            V v_M = item119[L"M"_k];
            V v_port = item119[L"port"_k];
            V v_txt = item119[L"txt"_k];
            V v_out = item119[L"out"_k];
            V v_lw = item119[L"lw"_k];
            V v_ls = item119[L"ls"_k];
            V v_no = item119[L"no"_k];
            V v_n = flatten({v_txt})[L"length"_k];
            V v_lines = v_smartSplit({v_txt, (v_port ? (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(7)) ? V(2) : (V(v_n <= V(11)) ? V(3) : V(4)))) : (V(v_n <= V(4)) ? V(1) : (V(v_n <= V(10)) ? V(2) : V(3)))), v_port});
            V v_L = v_lines[L"length"_k];
            V v_x0 = (v_W * V(0.07));
            V v_tw = (v_W * V(0.86));
            V v_ry = (v_H * V(0.1));
            V v_stp = (v_W * (v_port ? V(0.075) : V(0.09)));
            V v_acc = v_accentOn({v_sc});
            V v_ind = formula([=](Arguments args120) mutable -> V {
                V v_k = args120[0];
                return (v_stp * ((V(v_Pm[L"dir"_k] > V(0)) ? v_k : ((v_L - V(1)) - v_k)) + (V(v_L == V(1)) ? V(1) : V(0.5))));
            });
            V v_areaH = (v_H * V(0.66));
            V v_size = minimum(flatten({list({(v_M * V(0.24))}), list({((v_areaH / v_L) * V(0.78))}), v_lines.invoke(L"map"_k, {formula([&](Arguments args121) mutable -> V {
                V v_l = args121[0];
                V v_k = args121[1];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_tw - v_ind({v_k})), V(1000000), record({{L"track"_k, V(0.03)}})});
            })})}).items());
            V v_pitch = minimum({(v_size * V(1.4)), (v_areaH / v_L)});
            V v_cy = (v_H * V(0.56));
            V v_e = (v_inE({v_env, V(0.6)}) * v_out);
            V v_nt = V(40);
            v_Ln({v_env, v_x0, v_ry, (v_x0 + (v_tw * v_e)), v_ry, v_sc[L"sub"_k], (v_lw * V(1.4)), V(1)});
            for(V v_k = V(0); V(v_k <= (v_nt * v_e)); (v_k++)){
                verifyBudget();
                V v_mj = V((v_k % V(5)) == V(0));
                v_Ln({v_env, (v_x0 + ((v_tw * v_k) / v_nt)), v_ry, (v_x0 + ((v_tw * v_k) / v_nt)), (v_ry - (v_M * (v_mj ? V(0.016) : V(0.008)))), v_sc[L"sub"_k], v_lw, V(1)});
                if(V((v_k % V(10)) == V(0))){
                    v_label({v_env, string(v_k), (v_x0 + ((v_tw * v_k) / v_nt)), (v_ry - (v_M * V(0.03))), record({{L"align"_k, L"center"_v}, {L"size"_k, (v_ls * V(0.8))}, {L"alpha"_k, v_out}, {L"track"_k, V(0)}})});
                }
            }
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args122) mutable -> V {
                V v_l = args122[0];
                V v_k = args122[1];
                V v_x = (v_x0 + v_ind({v_k}));
                V v_y = (v_cy + ((v_k - ((v_L - V(1)) / V(2))) * v_pitch));
                V v_a = (v_inE({v_env, V(0.45), (V(0.15) + (v_k * V(0.1)))}) * v_out);
                V v_s = (v_M * V(0.012));
                if(V(v_a > V(0))){
                    v_env.invoke(L"line"_k, {list({list({v_x, (v_ry + (v_s * V(0.4)))}), list({v_x, (v_ry + (v_s * V(1.9)))}), list({(v_x + (v_s * V(1.3))), (v_ry + (v_s * V(1.9)))})}), v_acc, (v_lw * V(2.5)), v_a, V(false)});
                }
                if(v_Pm[L"guide"_k]){
                    v_dashL({v_env, v_x, (v_ry + (v_s * V(2.6))), v_x, root[L"lerp"_k]({(v_ry + (v_s * V(2.6))), (v_y + (v_size * V(0.55))), v_a}), v_sc[L"sub"_k], v_lw, (V(0.7) * v_out), list({(v_lw * V(3)), (v_lw * V(4))})});
                }
                if(([&](V t)->V{return bool(t) ? V(v_a > V(0)) : t;})(([&](V t)->V{return bool(t) ? V((v_x - v_x0) > (v_size * V(0.5))) : t;})(v_Pm[L"arrow"_k]))){
                    V v_ax = root[L"lerp"_k]({v_x0, (v_x - (v_size * V(0.14))), v_a});
                    V v_h = (v_size * V(0.07));
                    v_Ln({v_env, v_x0, v_y, v_ax, v_y, v_sc[L"sub"_k], (v_lw * V(1.3)), (V(0.8) * v_a)});
                    v_env.invoke(L"line"_k, {list({list({(v_ax - v_h), (v_y - v_h)}), list({v_ax, v_y}), list({(v_ax - v_h), (v_y + v_h)})}), v_sc[L"sub"_k], (v_lw * V(1.3)), (V(0.8) * v_a), V(false)});
                }
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_k * V(2))}})})}));
                return {};
            })});
            v_label({v_env, (L"TAB ×"_v + string(v_L)), (v_x0 + v_tw), (v_ry + (v_ls * V(1.2))), record({{L"align"_k, L"right"_v}, {L"alpha"_k, (v_inC({v_env, V(0.3), V(0.3)}) * v_out)}})});
            return v_bb;
        })}
    })});
    v_reg({L"xaTriBand"_v, record({
        {L"name"_k, L"三段表紙"_v},
        {L"en"_k, L"Banded Cover"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(1.2)},
        {L"fits"_k, formula([=](Arguments args123) mutable -> V {
            V v_n = args123[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args124) mutable -> V {
            V v_rng = args124[0];
            V v_cut = args124[1];
            V v_st = args124[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"ink"_v})})}, {L"k"_k, v_rng.invoke(L"pick"_k, {list({V(0.26), V(0.3), V(0.33)})})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"circle"_v, L"sq"_v, L"dia"_v})})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), (-V(1.5)), V(1.5)})})}});
        })},
        {L"render"_k, formula([=](Arguments args125) mutable -> V {
            V v_env = args125[0];
            V item126 = v_base({v_env});
            V v_W = item126[L"W"_k];
            V v_H = item126[L"H"_k];
            V v_sc = item126[L"sc"_k];
            V v_cut = item126[L"cut"_k];
            V v_Pm = item126[L"Pm"_k];
            V v_M = item126[L"M"_k];
            V v_port = item126[L"port"_k];
            V v_txt = item126[L"txt"_k];
            V v_out = item126[L"out"_k];
            V v_lw = item126[L"lw"_k];
            V v_ls = item126[L"ls"_k];
            V v_no = item126[L"no"_k];
            V v_ch = (v_port ? minimum({(v_H * V(0.8)), ((v_W * V(0.82)) * V(1.5))}) : (v_H * V(0.86)));
            V v_cw = (v_port ? (v_W * V(0.82)) : minimum({(v_ch * V(0.72)), (v_W * V(0.8))}));
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_paper = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_paper});
            V v_band = root[L"mix"_k]({v_paper, v_ink, V(0.8)});
            V sourceentry127 = (V(v_Pm[L"col"_k] == L"ink"_v) ? list({v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"accent2"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k]}));
            for(V entry127 : sourceentry127.each()){
                verifyBudget();
                V v_c = entry127;
                if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.25)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_paper}) >= V(1.5)) : t;})(v_c))){
                    (v_band = v_c);
                    break;
                }
            }
            V v_bon = v_onCol({v_sc, v_band});
            V v_bh = (v_ch * v_Pm[L"k"_k]);
            return v_tilted({v_env, (v_W / V(2)), (v_H / V(2)), v_Pm[L"tilt"_k], formula([=](Arguments ) mutable -> V {
                V v_e1 = v_inE({v_env, V(0.45)});
                V v_e2 = v_inE({v_env, V(0.45), V(0.07)});
                V v_e3 = v_inE({v_env, V(0.45), V(0.14)});
                V v_la = (v_inC({v_env, V(0.3), V(0.3)}) * v_out);
                v_R({v_env, (v_x0 + ((v_cw / V(2)) * (V(1) - v_e2))), ((v_y0 + v_bh) - V(1)), (v_cw * v_e2), ((v_ch - (v_bh * V(2))) + V(2)), v_paper, v_out});
                v_R({v_env, v_x0, (v_y0 - (((V(1) - v_e1) * v_H) * V(0.2))), v_cw, v_bh, v_band, (v_out * v_e1)});
                v_R({v_env, v_x0, (((v_y0 + v_ch) - v_bh) + (((V(1) - v_e3) * v_H) * V(0.2))), v_cw, v_bh, v_band, (v_out * v_e3)});
                V v_kw = (v_cw * V(0.56));
                V v_kh = (v_bh * V(0.44));
                V v_ky = (v_y0 + (v_bh / V(2)));
                v_env.invoke(L"rrect"_k, {((v_W / V(2)) - (v_kw / V(2))), (v_ky - (v_kh / V(2))), v_kw, v_kh, (v_kh / V(2)), V(nullptr), v_la, V(false), v_bon, (v_lw * V(2))});
                v_label({v_env, L"LYRIC  BOOKS"_v, (v_W / V(2)), v_ky, record({{L"align"_k, L"center"_v}, {L"color"_k, v_bon}, {L"alpha"_k, v_la}, {L"size"_k, minimum({(v_kh * V(0.36)), (v_ls * V(1.3))})}, {L"track"_k, V(0.25)}})});
                V v_my = ((v_y0 + v_ch) - (v_bh / V(2)));
                V v_r = (v_bh * V(0.22));
                if(V(v_la > V(0))){
                    if(V(v_Pm[L"mark"_k] == L"circle"_v)){
                        v_env.invoke(L"circle"_k, {(v_W / V(2)), v_my, v_r, V(nullptr), v_bon, (v_lw * V(2)), v_la, V(false)});
                        v_env.invoke(L"circle"_k, {(v_W / V(2)), v_my, (v_r * V(0.35)), v_bon, V(nullptr), V(1), v_la, V(false)});
                    }else{
                        if(V(v_Pm[L"mark"_k] == L"sq"_v)){
                            v_frame({v_env, ((v_W / V(2)) - v_r), (v_my - v_r), (v_r * V(2)), (v_r * V(2)), v_bon, (v_lw * V(2)), v_la});
                            v_R({v_env, ((v_W / V(2)) - (v_r * V(0.4))), (v_my - (v_r * V(0.4))), (v_r * V(0.8)), (v_r * V(0.8)), v_bon, v_la});
                        }else{
                            v_env.invoke(L"line"_k, {list({list({(v_W / V(2)), (v_my - (v_r * V(1.2)))}), list({((v_W / V(2)) + (v_r * V(1.2))), v_my}), list({(v_W / V(2)), (v_my + (v_r * V(1.2)))}), list({((v_W / V(2)) - (v_r * V(1.2))), v_my}), list({(v_W / V(2)), (v_my - (v_r * V(1.2)))})}), v_bon, (v_lw * V(2)), v_la, V(false)});
                            v_env.invoke(L"circle"_k, {(v_W / V(2)), v_my, (v_r * V(0.3)), v_bon, V(nullptr), V(1), v_la, V(false)});
                        }
                    }
                }
                v_label({v_env, (L"No."_v + string(v_pad2({v_no}))), ((v_x0 + v_cw) - v_ls), ((v_y0 + v_ch) - (v_ls * V(1.2))), record({{L"align"_k, L"right"_v}, {L"color"_k, v_bon}, {L"alpha"_k, v_la}, {L"size"_k, (v_ls * V(0.9))}})});
                V v_mh = (v_ch - (v_bh * V(2)));
                V v_o = record({{L"lead"_k, V(1.22)}, {L"track"_k, V(0.03)}});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_cw * V(0.84)), (v_mh * V(0.62)), v_o, V(4)});
                V v_size = minimum({v_f[L"size"_k], (v_cw * V(0.3))});
                V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_y0 + (v_ch / V(2))) - (v_mh * V(0.05)))}, {L"color"_k, v_ink}}), v_o});
                V v_m = root[L"measure"_k]({v_it});
                V v_ry = minimum({(((v_y0 + v_ch) - v_bh) - (v_mh * V(0.09))), ((v_it[L"y"_k] + (v_m[L"h"_k] / V(2))) + (v_mh * V(0.09)))});
                v_Ln({v_env, ((v_W / V(2)) - ((v_cw * V(0.12)) * v_e3)), v_ry, ((v_W / V(2)) + ((v_cw * V(0.12)) * v_e3)), v_ry, v_ink, (v_lw * V(1.5)), v_out});
                return root[L"mainDraw"_k]({v_env, v_it});
            })});
        })}
    })});
    v_reg({L"xaAirmail"_v, record({
        {L"name"_k, L"エアメール"_v},
        {L"en"_k, L"Airmail"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args129) mutable -> V {
            V v_n = args129[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(20)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args130) mutable -> V {
            V v_rng = args130[0];
            V v_cut = args130[1];
            V v_st = args130[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"stamp"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({(-V(2)), V(0), V(2)})})}, {L"tag"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args131) mutable -> V {
            V v_env = args131[0];
            V item132 = v_base({v_env});
            V v_W = item132[L"W"_k];
            V v_H = item132[L"H"_k];
            V v_sc = item132[L"sc"_k];
            V v_cut = item132[L"cut"_k];
            V v_Pm = item132[L"Pm"_k];
            V v_M = item132[L"M"_k];
            V v_port = item132[L"port"_k];
            V v_txt = item132[L"txt"_k];
            V v_out = item132[L"out"_k];
            V v_lw = item132[L"lw"_k];
            V v_ls = item132[L"ls"_k];
            V v_no = item132[L"no"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_ew = (v_port ? (v_W * V(0.88)) : minimum({(v_W * V(0.84)), ((v_H * V(0.82)) * V(1.5))}));
            V v_eh = (v_port ? minimum({(v_H * V(0.6)), (v_ew * V(1.15))}) : (v_ew / V(1.5)));
            V v_x0 = ((v_W - v_ew) / V(2));
            V v_y0 = ((v_H - v_eh) / V(2));
            V v_paper = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_paper});
            V v_c1 = v_accOn({v_sc, v_paper});
            V v_c2 = (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_paper}) >= V(1.6)) : t;})(([&](V t)->V{return bool(t) ? V(v_sc[L"accent2"_k] != v_c1) : t;})(v_sc[L"accent2"_k])) ? v_sc[L"accent2"_k] : v_ink);
            return v_tilted({v_env, (v_W / V(2)), (v_H / V(2)), v_Pm[L"tilt"_k], formula([=](Arguments ) mutable -> V {
                V v_e = v_inE({v_env, V(0.45)});
                V v_a = (v_e * v_out);
                V v_b = (v_M * V(0.03));
                V v_la = (v_inC({v_env, V(0.3), V(0.3)}) * v_out);
                v_R({v_env, v_x0, (v_y0 + (((V(1) - v_e) * v_M) * V(0.04))), v_ew, v_eh, v_paper, v_a});
                if(([&](V t)->V{return bool(t) ? V(v_a > V(0)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {v_x0, v_y0, v_ew, v_eh});
                    v_ctx.invoke(L"rect"_k, {(v_x0 + v_b), (v_y0 + v_b), (v_ew - (v_b * V(2))), (v_eh - (v_b * V(2)))});
                    v_ctx.invoke(L"clip"_k, {L"evenodd"_v});
                    V v_p = (v_b * V(2.6));
                    V v_sh = (((v_env[L"ltb"_k] * v_b) * V(0.5)) % v_p);
                    list({v_c1, v_c2}).invoke(L"forEach"_k, {formula([&](Arguments args134) mutable -> V {
                        V v_c = args134[0];
                        V v_k = args134[1];
                        (v_ctx.at(L"fillStyle"_k) = v_c);
                        v_ctx.invoke(L"beginPath"_k);
                        for(V v_x = ((((v_x0 - v_eh) - v_p) + v_sh) + ((v_k * v_p) * V(0.5))), v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(200)) : t;})(V(v_x < ((v_x0 + v_ew) + v_p))); ((v_x += v_p), (v_i++))){
                            verifyBudget();
                            v_ctx.invoke(L"moveTo"_k, {v_x, (v_y0 + v_eh)});
                            v_ctx.invoke(L"lineTo"_k, {(v_x + (v_p * V(0.27))), (v_y0 + v_eh)});
                            v_ctx.invoke(L"lineTo"_k, {((v_x + (v_p * V(0.27))) + v_eh), v_y0});
                            v_ctx.invoke(L"lineTo"_k, {(v_x + v_eh), v_y0});
                            v_ctx.invoke(L"closePath"_k);
                        }
                        v_ctx.invoke(L"fill"_k);
                        return {};
                    })});
                    v_ctx.invoke(L"restore"_k);
                }
                if(v_Pm[L"stamp"_k]){
                    V v_sw = minimum({(v_eh * V(0.2)), (v_ew * V(0.14))});
                    V v_sh2 = (v_sw * V(1.2));
                    V v_sx = (((v_x0 + v_ew) - (v_b * V(2))) - v_sw);
                    V v_sy = (v_y0 + (v_b * V(2)));
                    v_dashL({v_env, v_sx, v_sy, (v_sx + v_sw), v_sy, v_ink, (v_lw * V(2)), v_la, list({(v_lw * V(2)), (v_lw * V(3))})});
                    v_dashL({v_env, v_sx, (v_sy + v_sh2), (v_sx + v_sw), (v_sy + v_sh2), v_ink, (v_lw * V(2)), v_la, list({(v_lw * V(2)), (v_lw * V(3))})});
                    v_dashL({v_env, v_sx, v_sy, v_sx, (v_sy + v_sh2), v_ink, (v_lw * V(2)), v_la, list({(v_lw * V(2)), (v_lw * V(3))})});
                    v_dashL({v_env, (v_sx + v_sw), v_sy, (v_sx + v_sw), (v_sy + v_sh2), v_ink, (v_lw * V(2)), v_la, list({(v_lw * V(2)), (v_lw * V(3))})});
                    v_R({v_env, (v_sx + (v_sw * V(0.14))), (v_sy + (v_sw * V(0.14))), (v_sw * V(0.72)), (v_sh2 - (v_sw * V(0.28))), v_c1, (v_la * V(0.85))});
                    v_label({v_env, v_pad2({v_no}), (v_sx + (v_sw / V(2))), (v_sy + (v_sh2 / V(2))), record({{L"align"_k, L"center"_v}, {L"color"_k, v_onCol({v_sc, v_c1})}, {L"alpha"_k, v_la}, {L"size"_k, (v_sw * V(0.34))}, {L"track"_k, V(0)}})});
                    V v_pe = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.45)) / V(0.3))})}) * v_out);
                    V v_px = (v_sx - (v_sw * V(0.1)));
                    V v_py = (v_sy + (v_sh2 * V(0.62)));
                    V v_pr = (v_sw * V(0.46));
                    if(V(v_pe > V(0))){
                        v_env.invoke(L"circle"_k, {v_px, v_py, (v_pr * (V(1.25) - (V(0.25) * v_pe))), V(nullptr), v_ink, (v_lw * V(1.5)), (V(0.7) * v_pe), V(false)});
                        v_env.invoke(L"circle"_k, {v_px, v_py, (v_pr * V(0.66)), V(nullptr), v_ink, v_lw, (V(0.7) * v_pe), V(false)});
                        for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                            verifyBudget();
                            V v_pts = list({});
                            for(V v_i = V(0); V(v_i <= V(16)); (v_i++)){
                                verifyBudget();
                                v_pts.invoke(L"push"_k, {list({((v_px - (v_pr * V(1.2))) - ((((v_i / V(16)) * v_sw) * V(1.5)) * v_pe)), ((v_py + (((v_k - V(1.5)) * v_pr) * V(0.42))) + ((V(std::sin(((v_i * V(1.1))).number())) * v_pr) * V(0.09)))})});
                            }
                            v_env.invoke(L"line"_k, {v_pts, v_ink, (v_lw * V(1.3)), (V(0.6) * v_pe), V(false)});
                        }
                    }
                }
                if(v_Pm[L"tag"_k]){
                    V v_tw = minimum({(v_ew * V(0.26)), (v_ls * V(11))});
                    V v_th = (v_ls * V(1.9));
                    V v_tx = (v_x0 + (v_b * V(2)));
                    V v_ty = (((v_y0 + v_eh) - (v_b * V(2))) - v_th);
                    v_R({v_env, v_tx, v_ty, (v_tw * v_inE({v_env, V(0.4), V(0.25)})), v_th, v_c1, v_out});
                    v_label({v_env, L"PAR AVION"_v, (v_tx + (v_tw / V(2))), (v_ty + (v_th / V(2))), record({{L"align"_k, L"center"_v}, {L"color"_k, v_onCol({v_sc, v_c1})}, {L"alpha"_k, v_la}, {L"size"_k, minimum({v_ls, (v_tw * V(0.1))})}, {L"track"_k, V(0.2)}})});
                }
                V v_o = record({{L"lead"_k, V(1.25)}, {L"track"_k, V(0.03)}});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_ew * V(0.74)), (v_eh * V(0.4)), v_o, (v_port ? V(4) : V(3))});
                V v_size = minimum({v_f[L"size"_k], (v_M * V(0.22))});
                V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_y0 + (v_eh * V(0.55)))}, {L"color"_k, v_ink}}), v_o});
                V v_m = root[L"measure"_k]({v_it});
                V v_uy = ((v_it[L"y"_k] + (v_m[L"h"_k] / V(2))) + (v_size * V(0.22)));
                V v_ue = (v_inE({v_env, V(0.6), V(0.2)}) * v_out);
                v_Ln({v_env, ((v_W / V(2)) - ((v_m[L"w"_k] / V(2)) * v_ue)), v_uy, ((v_W / V(2)) + ((v_m[L"w"_k] / V(2)) * v_ue)), v_uy, v_ink, v_lw, V(0.6)});
                return root[L"mainDraw"_k]({v_env, v_it});
            })});
        })}
    })});
    v_reg({L"xaFigure"_v, record({
        {L"name"_k, L"図版"_v},
        {L"en"_k, L"Figure Caption"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args135) mutable -> V {
            V v_n = args135[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(20)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args136) mutable -> V {
            V v_rng = args136[0];
            V v_cut = args136[1];
            V v_st = args136[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"body"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"l"_v, L"r"_v})})}, {L"pic"_k, v_rng.invoke(L"pick"_k, {list({L"x"_v, L"scene"_v, L"target"_v})})}, {L"top"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args137) mutable -> V {
            V v_env = args137[0];
            V item138 = v_base({v_env});
            V v_W = item138[L"W"_k];
            V v_H = item138[L"H"_k];
            V v_sc = item138[L"sc"_k];
            V v_cut = item138[L"cut"_k];
            V v_Pm = item138[L"Pm"_k];
            V v_M = item138[L"M"_k];
            V v_port = item138[L"port"_k];
            V v_txt = item138[L"txt"_k];
            V v_out = item138[L"out"_k];
            V v_lw = item138[L"lw"_k];
            V v_ls = item138[L"ls"_k];
            V v_no = item138[L"no"_k];
            V v_o = record({{L"lead"_k, V(1.22)}, {L"track"_k, V(0.03)}});
            V v_dim = v_dimOf({v_sc});
            V v_acc = v_accentOn({v_sc});
            V v_bx;
            V v_by;
            V v_bw;
            V v_bh;
            V v_it;
            if(V(!v_port)){
                (v_bw = (v_W * V(0.3)));
                (v_bh = (v_H * V(0.58)));
                (v_by = ((v_H - v_bh) / V(2)));
                (v_bx = (V(v_Pm[L"side"_k] == L"l"_v) ? (v_W * V(0.07)) : ((v_W * V(0.93)) - v_bw)));
                V v_gap = (v_W * V(0.04));
                V v_aw = (((v_W * V(0.86)) - v_bw) - v_gap);
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], v_aw, (v_bh * V(0.7)), v_o, V(3)});
                V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
                (v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (V(v_Pm[L"side"_k] == L"l"_v) ? ((v_bx + v_bw) + v_gap) : (v_W * V(0.07)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
                V v_m = root[L"measure"_k]({v_it});
                (v_it.at(L"y"_k) = (((v_by + v_bh) - (v_m[L"h"_k] / V(2))) - (v_size * V(0.05))));
                (v_it.at(L"_cx"_k) = v_it[L"x"_k]);
                (v_it.at(L"_cy"_k) = ((v_it[L"y"_k] - (v_m[L"h"_k] / V(2))) - (v_size * V(0.45))));
                (v_it.at(L"_w"_k) = v_aw);
            }else{
                (v_bw = (v_W * V(0.86)));
                (v_bh = (v_H * V(0.3)));
                (v_bx = (v_W * V(0.07)));
                (v_by = (v_Pm[L"top"_k] ? (v_H * V(0.1)) : (v_H * V(0.6))));
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], v_bw, (v_H * V(0.34)), v_o, V(4)});
                V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
                (v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, v_bx}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
                V v_m = root[L"measure"_k]({v_it});
                (v_it.at(L"y"_k) = (v_Pm[L"top"_k] ? (((v_by + v_bh) + (v_ls * V(4))) + (v_m[L"h"_k] / V(2))) : ((v_by - (v_ls * V(2))) - (v_m[L"h"_k] / V(2)))));
                (v_it.at(L"_cx"_k) = v_bx);
                (v_it.at(L"_cy"_k) = ((v_it[L"y"_k] - (v_m[L"h"_k] / V(2))) - (v_ls * V(1.6))));
                (v_it.at(L"_w"_k) = v_bw);
            }
            V v_e = (v_inE({v_env, V(0.6)}) * v_out);
            V v_e2 = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.15)) / V(0.6))})}) * v_out);
            v_R({v_env, v_bx, v_by, v_bw, (v_bh * v_e), v_dim, V(0.7)});
            if(V(v_e2 > V(0))){
                v_env.invoke(L"polyPartial"_k, {list({list({v_bx, v_by}), list({(v_bx + v_bw), v_by}), list({(v_bx + v_bw), (v_by + v_bh)}), list({v_bx, (v_by + v_bh)}), list({v_bx, v_by})}), v_e2, v_sc[L"sub"_k], (v_lw * V(1.5)), V(1), V(false)});
                if(V(v_Pm[L"pic"_k] == L"x"_v)){
                    v_Ln({v_env, v_bx, v_by, (v_bx + (v_bw * v_e2)), (v_by + (v_bh * v_e2)), v_sc[L"sub"_k], v_lw, V(0.9)});
                    v_Ln({v_env, (v_bx + v_bw), v_by, ((v_bx + v_bw) - (v_bw * v_e2)), (v_by + (v_bh * v_e2)), v_sc[L"sub"_k], v_lw, V(0.9)});
                }else{
                    if(V(v_Pm[L"pic"_k] == L"scene"_v)){
                        v_env.invoke(L"polyPartial"_k, {list({list({v_bx, (v_by + (v_bh * V(0.8)))}), list({(v_bx + (v_bw * V(0.3))), (v_by + (v_bh * V(0.45)))}), list({(v_bx + (v_bw * V(0.5))), (v_by + (v_bh * V(0.68)))}), list({(v_bx + (v_bw * V(0.7))), (v_by + (v_bh * V(0.38)))}), list({(v_bx + v_bw), (v_by + (v_bh * V(0.75)))})}), v_e2, v_sc[L"sub"_k], (v_lw * V(1.5)), V(0.9), V(false)});
                        v_env.invoke(L"circle"_k, {(v_bx + (v_bw * V(0.24))), (v_by + (v_bh * V(0.24))), ((minimum({v_bw, v_bh}) * V(0.08)) * v_e2), V(nullptr), v_sc[L"sub"_k], (v_lw * V(1.5)), V(0.9), V(false)});
                    }else{
                        V v_r = (minimum({v_bw, v_bh}) * V(0.22));
                        v_env.invoke(L"circle"_k, {(v_bx + (v_bw / V(2))), (v_by + (v_bh / V(2))), (v_r * v_e2), V(nullptr), v_sc[L"sub"_k], (v_lw * V(1.5)), V(0.9), V(false)});
                        v_Ln({v_env, ((v_bx + (v_bw / V(2))) - ((v_r * V(1.5)) * v_e2)), (v_by + (v_bh / V(2))), ((v_bx + (v_bw / V(2))) + ((v_r * V(1.5)) * v_e2)), (v_by + (v_bh / V(2))), v_sc[L"sub"_k], v_lw, V(0.9)});
                        v_Ln({v_env, (v_bx + (v_bw / V(2))), ((v_by + (v_bh / V(2))) - ((v_r * V(1.5)) * v_e2)), (v_bx + (v_bw / V(2))), ((v_by + (v_bh / V(2))) + ((v_r * V(1.5)) * v_e2)), v_sc[L"sub"_k], v_lw, V(0.9)});
                    }
                }
            }
            V v_la = (v_inC({v_env, V(0.3), V(0.3)}) * v_out);
            v_label({v_env, L"FPO"_v, (v_bx + (v_ls * V(0.7))), ((v_by + v_bh) - v_ls), record({{L"alpha"_k, (v_la * V(0.8))}, {L"size"_k, (v_ls * V(0.85))}})});
            v_label({v_env, (L""_v + string(round(v_bw)) + L" × "_v + string(round(v_bh))), ((v_bx + v_bw) - (v_ls * V(0.7))), ((v_by + v_bh) - v_ls), record({{L"align"_k, L"right"_v}, {L"alpha"_k, (v_la * V(0.8))}, {L"size"_k, (v_ls * V(0.85))}})});
            v_label({v_env, (L"FIG. "_v + string(v_pad2({v_no}))), v_it[L"_cx"_k], v_it[L"_cy"_k], record({{L"alpha"_k, v_la}, {L"color"_k, v_acc}, {L"size"_k, (v_ls * V(1.1))}})});
            v_Ln({v_env, (v_it[L"_cx"_k] + (v_ls * V(6.2))), v_it[L"_cy"_k], ((v_it[L"_cx"_k] + (v_ls * V(6.2))) + (maximum({V(0), (v_it[L"_w"_k] - (v_ls * V(6.2)))}) * v_inE({v_env, V(0.6), V(0.25)}))), v_it[L"_cy"_k], v_sc[L"sub"_k], v_lw, (V(0.8) * v_out)});
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xaLineNumbers"_v, record({
        {L"name"_k, L"行番号"_v},
        {L"en"_k, L"Line Numbers"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"glitch"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args139) mutable -> V {
            V v_n = args139[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(22)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args140) mutable -> V {
            V v_rng = args140[0];
            V v_cut = args140[1];
            V v_st = args140[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"hl"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"start"_k, v_rng.invoke(L"int"_k, {V(1), V(90)})}, {L"every"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), V(5)})})}});
        })},
        {L"render"_k, formula([=](Arguments args141) mutable -> V {
            V v_env = args141[0];
            V item142 = v_base({v_env});
            V v_W = item142[L"W"_k];
            V v_H = item142[L"H"_k];
            V v_sc = item142[L"sc"_k];
            V v_cut = item142[L"cut"_k];
            V v_Pm = item142[L"Pm"_k];
            V v_M = item142[L"M"_k];
            V v_port = item142[L"port"_k];
            V v_txt = item142[L"txt"_k];
            V v_out = item142[L"out"_k];
            V v_lw = item142[L"lw"_k];
            V v_ls = item142[L"ls"_k];
            V v_no = item142[L"no"_k];
            V v_lead = V(1.5);
            V v_o = record({{L"lead"_k, v_lead}, {L"track"_k, V(0.03)}});
            V v_gw = (v_M * V(0.12));
            V v_tx = ((v_W * V(0.07)) + v_gw);
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], ((v_W * V(0.86)) - v_gw), (v_H * V(0.5)), v_o, (v_port ? V(4) : V(3))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.2))});
            V v_L = v_f[L"text"_k].invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_pitch = (v_size * v_lead);
            V v_yOf = formula([=](Arguments args143) mutable -> V {
                V v_i = args143[0];
                return ((v_H / V(2)) + ((v_i - ((v_L - V(1)) / V(2))) * v_pitch));
            });
            V v_dim = v_dimOf({v_sc});
            V v_acc = v_accentOn({v_sc});
            V v_before = minimum({V(3), V(std::floor((((v_yOf({V(0)}) - (v_H * V(0.08))) / v_pitch)).number()))});
            V v_after = minimum({V(3), V(std::floor(((((v_H * V(0.92)) - v_yOf({(v_L - V(1))})) / v_pitch)).number()))});
            V v_rx = (v_tx - (v_gw * V(0.22)));
            V v_e = (v_inE({v_env, V(0.7)}) * v_out);
            v_Ln({v_env, v_rx, (v_H * V(0.06)), v_rx, ((v_H * V(0.06)) + ((v_H * V(0.88)) * v_e)), v_sc[L"sub"_k], v_lw, V(0.8)});
            if(v_Pm[L"hl"_k]){
                v_R({v_env, v_rx, (v_yOf({V(0)}) - (v_pitch / V(2))), ((v_W - v_rx) * v_inE({v_env, V(0.5), V(0.05)})), (v_L * v_pitch), v_dim, (V(0.55) * v_out)});
            }
            V v_ns = minimum({(v_size * V(0.3)), (v_gw * V(0.3))});
            for(V v_i = (-v_before); V(v_i < (v_L + v_after)); (v_i++)){
                verifyBudget();
                V v_live = ([&](V t)->V{return bool(t) ? V(v_i < v_L) : t;})(V(v_i >= V(0)));
                V v_num = ((v_Pm[L"start"_k] + v_before) + v_i);
                V v_a = (v_inC({v_env, V(0.3), (V(0.05) + ((v_i + v_before) * V(0.04)))}) * v_out);
                if(([&](V t)->V{return bool(t) ? t : V((v_num % V(5)) == V(0));})(([&](V t)->V{return bool(t) ? t : V(v_Pm[L"every"_k] == V(1));})(v_live))){
                    v_label({v_env, string(v_num).invoke(L"padStart"_k, {V(3), L" "_v}), (v_rx - (v_gw * V(0.14))), v_yOf({v_i}), record({{L"align"_k, L"right"_v}, {L"size"_k, v_ns}, {L"color"_k, (v_live ? v_acc : v_sc[L"sub"_k])}, {L"alpha"_k, (v_a * (v_live ? V(1) : V(0.7)))}, {L"track"_k, V(0)}})});
                }
                if(V(!v_live)){
                    v_R({v_env, v_tx, (v_yOf({v_i}) - (v_size * V(0.09))), ((((v_W * V(0.86)) - v_gw) * (V(0.35) + (V(0.55) * root[L"r"_k]({v_cut[L"seed"_k], (v_i + V(9)), V(31)})))) * v_inE({v_env, V(0.6), (V(0.05) + ((v_i + v_before) * V(0.04)))})), (v_size * V(0.18)), v_dim, v_out});
                }
            }
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, v_tx}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    v_reg({L"xaPunchCard"_v, record({
        {L"name"_k, L"パンチカード"_v},
        {L"en"_k, L"Punch Card"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.7)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args144) mutable -> V {
            V v_n = args144[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args145) mutable -> V {
            V v_rng = args145[0];
            V v_cut = args145[1];
            V v_st = args145[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v, L"mono"_v})})})}, {L"cols"_k, v_rng.invoke(L"pick"_k, {list({V(28), V(32), V(36)})})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({V(0), (-V(1.5)), V(1.5)})})}});
        })},
        {L"render"_k, formula([=](Arguments args146) mutable -> V {
            V v_env = args146[0];
            V item147 = v_base({v_env});
            V v_W = item147[L"W"_k];
            V v_H = item147[L"H"_k];
            V v_sc = item147[L"sc"_k];
            V v_cut = item147[L"cut"_k];
            V v_Pm = item147[L"Pm"_k];
            V v_M = item147[L"M"_k];
            V v_port = item147[L"port"_k];
            V v_txt = item147[L"txt"_k];
            V v_out = item147[L"out"_k];
            V v_lw = item147[L"lw"_k];
            V v_ls = item147[L"ls"_k];
            V v_no = item147[L"no"_k];
            V v_cw = (v_port ? (v_W * V(0.9)) : minimum({(v_W * V(0.88)), ((v_H * V(0.82)) * V(1.9))}));
            V v_ch = (v_port ? minimum({(v_H * V(0.7)), (v_cw * V(1.35))}) : (v_cw / V(1.9)));
            V v_x0 = ((v_W - v_cw) / V(2));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_paper = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_paper});
            V v_faint = root[L"mix"_k]({v_paper, v_ink, V(0.3)});
            return v_tilted({v_env, (v_W / V(2)), (v_H / V(2)), v_Pm[L"tilt"_k], formula([=](Arguments ) mutable -> V {
                V v_e = v_inE({v_env, V(0.45)});
                V v_a = (v_e * v_out);
                V v_c = (v_ch * V(0.09));
                V v_dx = (((V(1) - v_e) * v_W) * V(0.08));
                V v_la = (v_inC({v_env, V(0.3), V(0.25)}) * v_out);
                if(V(v_a > V(0))){
                    v_env.invoke(L"poly"_k, {list({list({((v_x0 + v_c) - v_dx), v_y0}), list({((v_x0 + v_cw) - v_dx), v_y0}), list({((v_x0 + v_cw) - v_dx), (v_y0 + v_ch)}), list({(v_x0 - v_dx), (v_y0 + v_ch)}), list({(v_x0 - v_dx), (v_y0 + v_c)})}), v_paper, v_a, V(false)});
                }
                V v_zy = (v_y0 + (v_ch * (v_port ? V(0.34) : V(0.4))));
                V v_nR = (v_port ? V(12) : V(9));
                V v_nC = (v_port ? V(18) : v_Pm[L"cols"_k]);
                V v_gx = (v_x0 + (v_cw * V(0.05)));
                V v_gw = (v_cw * V(0.9));
                V v_gy = (v_zy + (v_ch * V(0.045)));
                V v_gh = ((v_y0 + (v_ch * V(0.95))) - v_gy);
                V v_cx = (v_gw / v_nC);
                V v_cy = (v_gh / v_nR);
                v_Ln({v_env, (v_x0 + (v_cw * V(0.05))), v_zy, ((v_x0 + (v_cw * V(0.05))) + ((v_cw * V(0.9)) * v_inE({v_env, V(0.6), V(0.15)}))), v_zy, v_ink, (v_lw * V(1.5)), v_out});
                v_label({v_env, (L"JZ "_v + string((V(5000) + (root[L"h"_k]({v_cut[L"seed"_k], V(4)}) % V(999))))), (v_x0 + (v_cw * V(0.95))), (v_y0 + (v_ls * V(1.3))), record({{L"align"_k, L"right"_v}, {L"color"_k, v_faint}, {L"alpha"_k, v_la}, {L"size"_k, (v_ls * V(0.85))}})});
                V v_prog = (root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.2)) / V(0.9))}) * v_nC);
                for(V v_k = V(0); V(v_k < v_nC); (v_k++)){
                    verifyBudget();
                    V v_ea = (v_inC({v_env, V(0.3), (V(0.1) + (v_k * V(0.012)))}) * v_out);
                    if(V(v_ea <= V(0))){
                        continue;
                    }
                    V v_h1 = (root[L"h"_k]({v_cut[L"seed"_k], v_k, V(51)}) % v_nR);
                    V v_h2 = (root[L"h"_k]({v_cut[L"seed"_k], v_k, V(53)}) % (v_nR * V(3)));
                    for(V v_r = V(0); V(v_r < v_nR); (v_r++)){
                        verifyBudget();
                        V v_hole = ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_r == v_h2);})(V(v_r == v_h1)) : t;})(V(v_k < v_prog));
                        if(v_hole){
                            v_R({v_env, ((v_gx + (v_k * v_cx)) + (v_cx * V(0.2))), ((v_gy + (v_r * v_cy)) + (v_cy * V(0.08))), (v_cx * V(0.6)), (v_cy * V(0.84)), v_sc[L"bg"_k], v_out});
                        }else{
                            v_R({v_env, ((v_gx + (v_k * v_cx)) + (v_cx * V(0.36))), ((v_gy + (v_r * v_cy)) + (v_cy * V(0.34))), (v_cx * V(0.28)), (v_cy * V(0.32)), v_faint, v_ea});
                        }
                    }
                }
                V v_zh = (v_zy - v_y0);
                V v_o = record({{L"lead"_k, V(1.18)}, {L"track"_k, V(0.03)}});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_cw * V(0.84)), (v_zh * V(0.74)), v_o, (v_port ? V(4) : V(2))});
                V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
                return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + (v_c * V(0.2)))}, {L"y"_k, (v_y0 + (v_zh * V(0.53)))}, {L"color"_k, v_ink}}), v_o})});
            })});
        })}
    })});
    v_reg({L"xaSpacers"_v, record({
        {L"name"_k, L"込め物"_v},
        {L"en"_k, L"Spacing Quads"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args149) mutable -> V {
            V v_n = args149[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args150) mutable -> V {
            V v_rng = args150[0];
            V v_cut = args150[1];
            V v_st = args150[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"lab"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"x"_v, L"fill"_v, L"hatch"_v})})}, {L"tr"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.62), V(0.75)})})}});
        })},
        {L"render"_k, formula([=](Arguments args151) mutable -> V {
            V v_env = args151[0];
            V item152 = v_base({v_env});
            V v_W = item152[L"W"_k];
            V v_H = item152[L"H"_k];
            V v_sc = item152[L"sc"_k];
            V v_cut = item152[L"cut"_k];
            V v_Pm = item152[L"Pm"_k];
            V v_M = item152[L"M"_k];
            V v_port = item152[L"port"_k];
            V v_txt = item152[L"txt"_k];
            V v_out = item152[L"out"_k];
            V v_lw = item152[L"lw"_k];
            V v_ls = item152[L"ls"_k];
            V v_no = item152[L"no"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_L = (v_port ? V(std::ceil(((v_n / V(4))).number())) : V(std::ceil(((v_n / V(5))).number())));
            V v_lead = V(1.75);
            V v_mt = v_evenSplit({v_txt, v_L}).invoke(L"join"_k, {L"\n"_v});
            V v_o = record({{L"lead"_k, v_lead}, {L"track"_k, v_Pm[L"tr"_k]}});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.76)), (v_H * V(0.66)), v_o}), (v_M * V(0.26))});
            V v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_gl = v_glyphPts({v_it});
            V v_dim = v_dimOf({v_sc});
            V v_acc = v_accentOn({v_sc});
            V v_q = V(0);
            for(V v_i = V(0); V(v_i < v_gl[L"length"_k]); (v_i++)){
                verifyBudget();
                V v_a = v_gl[v_i];
                V v_b = v_gl[(v_i + V(1))];
                V v_first = ([&](V t)->V{return bool(t) ? t : V(v_gl[(v_i - V(1))][L"li"_k] != v_a[L"li"_k]);})(V(v_i == V(0)));
                V v_last = ([&](V t)->V{return bool(t) ? t : V(v_b[L"li"_k] != v_a[L"li"_k]);})(V(!v_b));
                V v_quads = list({});
                if(v_first){
                    v_quads.invoke(L"push"_k, {list({((v_a[L"x"_k] - (v_a[L"w"_k] / V(2))) - (v_size * V(0.42))), ((v_a[L"x"_k] - (v_a[L"w"_k] / V(2))) - (v_size * V(0.06)))})});
                }
                v_quads.invoke(L"push"_k, {(v_last ? list({((v_a[L"x"_k] + (v_a[L"w"_k] / V(2))) + (v_size * V(0.06))), ((v_a[L"x"_k] + (v_a[L"w"_k] / V(2))) + (v_size * V(0.42)))}) : list({((v_a[L"x"_k] + (v_a[L"w"_k] / V(2))) + (v_size * V(0.05))), ((v_b[L"x"_k] - (v_b[L"w"_k] / V(2))) - (v_size * V(0.05)))}))});
                V sourceentry153 = v_quads;
                for(V entry153 : sourceentry153.each()){
                    verifyBudget();
                    V item154 = entry153;
                    V v_xa = item154[0u];
                    V v_xb = item154[1u];
                    V v_e = (v_inE({v_env, V(0.45), (V(0.1) + (v_q * V(0.03)))}) * v_out);
                    (v_q++);
                    if(([&](V t)->V{return bool(t) ? t : V((v_xb - v_xa) < (v_size * V(0.08)));})(V(v_e <= V(0)))){
                        continue;
                    }
                    V v_h = ((v_size * V(0.9)) * v_e);
                    V v_ya = (v_a[L"y"_k] - (v_h / V(2)));
                    V v_wq = (v_xb - v_xa);
                    if(V(v_Pm[L"style"_k] == L"fill"_v)){
                        v_R({v_env, v_xa, v_ya, v_wq, v_h, v_dim, V(1)});
                    }else{
                        v_frame({v_env, v_xa, v_ya, v_wq, v_h, v_sc[L"sub"_k], v_lw, V(0.9)});
                        if(V(v_Pm[L"style"_k] == L"x"_v)){
                            v_Ln({v_env, v_xa, v_ya, v_xb, (v_ya + v_h), v_sc[L"sub"_k], v_lw, V(0.7)});
                            v_Ln({v_env, v_xb, v_ya, v_xa, (v_ya + v_h), v_sc[L"sub"_k], v_lw, V(0.7)});
                        }else{
                            for(V v_k = V(1); V(v_k <= V(3)); (v_k++)){
                                verifyBudget();
                                v_Ln({v_env, v_xa, (v_ya + ((v_h * v_k) / V(4))), v_xb, ((v_ya + ((v_h * v_k) / V(4))) - minimum({(v_h / V(4)), (v_wq * V(0.6))})), v_sc[L"sub"_k], v_lw, V(0.7)});
                            }
                        }
                    }
                    if(v_Pm[L"lab"_k]){
                        v_label({v_env, (v_wq / v_size).invoke(L"toFixed"_k, {V(2)}).invoke(L"replace"_k, {regex(L"^0", L""), L""_v}), ((v_xa + v_xb) / V(2)), (v_a[L"y"_k] + (v_size * V(0.66))), record({{L"align"_k, L"center"_v}, {L"size"_k, maximum({V(9), (v_size * V(0.12))})}, {L"alpha"_k, v_e}, {L"track"_k, V(0)}, {L"color"_k, (([&](V t)->V{return bool(t) ? (v_q % V(2)) : t;})(([&](V t)->V{return bool(t) ? V(v_xa < v_a[L"x"_k]) : t;})(([&](V t)->V{return bool(t) ? V(v_quads[L"length"_k] > V(1)) : t;})(v_first))) ? v_sc[L"sub"_k] : v_acc)}})});
                    }
                }
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xaCutLine"_v, record({
        {L"name"_k, L"切り取り線"_v},
        {L"en"_k, L"Cut Line"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args155) mutable -> V {
            V v_n = args155[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(20)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args156) mutable -> V {
            V v_rng = args156[0];
            V v_cut = args156[1];
            V v_st = args156[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"body"_v})})})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({L"low"_v, L"low"_v, L"high"_v})})}, {L"stub"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"form"_v})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args157) mutable -> V {
            V v_env = args157[0];
            V item158 = v_base({v_env});
            V v_W = item158[L"W"_k];
            V v_H = item158[L"H"_k];
            V v_sc = item158[L"sc"_k];
            V v_cut = item158[L"cut"_k];
            V v_Pm = item158[L"Pm"_k];
            V v_M = item158[L"M"_k];
            V v_port = item158[L"port"_k];
            V v_txt = item158[L"txt"_k];
            V v_out = item158[L"out"_k];
            V v_lw = item158[L"lw"_k];
            V v_ls = item158[L"ls"_k];
            V v_no = item158[L"no"_k];
            V v_low = V(v_Pm[L"pos"_k] == L"low"_v);
            V v_yl = (v_H * (v_low ? (v_port ? V(0.72) : V(0.68)) : (v_port ? V(0.28) : V(0.32))));
            V v_zy0 = (v_low ? (v_H * V(0.06)) : v_yl);
            V v_zy1 = (v_low ? v_yl : (v_H * V(0.94)));
            V v_sy0 = (v_low ? v_yl : (v_H * V(0.06)));
            V v_sy1 = (v_low ? (v_H * V(0.94)) : v_yl);
            V v_scy = ((v_sy0 + v_sy1) / V(2));
            V v_sh = (v_sy1 - v_sy0);
            V v_o = record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.03)}});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), ((v_zy1 - v_zy0) * V(0.72)), v_o, (v_port ? V(4) : V(2))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.3))});
            V v_e = v_inE({v_env, V(0.6)});
            V v_u = root[L"clamp"_k]({(v_env[L"lt"_k] / maximum({V(0.6), (v_env[L"cut"_k][L"dur"_k] - v_env[L"cut"_k][L"outDur"_k])}))});
            V v_d = v_Pm[L"dir"_k];
            V v_sx = (V(v_d > V(0)) ? (v_W * (V(0.05) + (V(0.9) * v_u))) : (v_W * (V(0.95) - (V(0.9) * v_u))));
            V v_acc = v_accentOn({v_sc});
            V v_s = (v_M * V(0.046));
            V v_far = (V(v_d > V(0)) ? (v_W + V(10)) : (-V(10)));
            V v_near = (V(v_d > V(0)) ? (-V(10)) : (v_W + V(10)));
            v_dashL({v_env, v_sx, v_yl, root[L"lerp"_k]({v_sx, v_far, v_e}), v_yl, v_sc[L"fg"_k], (v_lw * V(2)), v_out, list({(v_lw * V(7)), (v_lw * V(6))})});
            v_Ln({v_env, v_near, v_yl, (v_sx - ((v_d * v_s) * V(1.5))), v_yl, v_sc[L"sub"_k], v_lw, ((V(0.45) * v_out) * v_e)});
            V v_a = (v_e * v_out);
            if(V(v_a > V(0))){
                V v_op = (V(0.35) + (V(0.3) * V(std::sin(((v_env[L"ltb"_k] * V(13))).number()))));
                V v_px = (v_sx - ((v_d * v_s) * V(0.2)));
                V sourceentry159 = list({(-V(1)), V(1)});
                for(V entry159 : sourceentry159.each()){
                    verifyBudget();
                    V v_k = entry159;
                    v_env.invoke(L"circle"_k, {(v_sx - ((v_d * v_s) * V(1.25))), (v_yl + ((v_k * v_s) * V(0.5))), (v_s * V(0.3)), V(nullptr), v_sc[L"fg"_k], (v_lw * V(2.4)), v_a, V(false)});
                    v_env.invoke(L"line"_k, {list({list({(v_sx - ((v_d * v_s) * V(0.98))), (v_yl + ((v_k * v_s) * V(0.34)))}), list({v_px, v_yl}), list({(v_sx + ((v_d * v_s) * V(0.95))), (v_yl - ((v_k * v_s) * v_op))})}), v_sc[L"fg"_k], (v_lw * V(2.4)), v_a, V(false)});
                }
                v_env.invoke(L"circle"_k, {v_px, v_yl, (v_lw * V(2.2)), v_acc, V(nullptr), V(1), v_a, V(false)});
            }
            V v_la = (v_inC({v_env, V(0.3), V(0.3)}) * v_out);
            V v_latin = v_isLatinT({v_txt});
            v_label({v_env, (v_latin ? L"CUT HERE"_v : L"キリトリ"_v), (V(v_d > V(0)) ? (v_W * V(0.93)) : (v_W * V(0.07))), (v_yl + (((v_low ? (-V(1)) : V(1)) * v_ls) * V(1.1))), record({{L"align"_k, (V(v_d > V(0)) ? L"right"_v : L"left"_v)}, {L"font"_k, v_bodyF({v_env})}, {L"alpha"_k, v_la}, {L"size"_k, (v_ls * V(0.9))}, {L"track"_k, V(0.3)}})});
            v_label({v_env, (L"No."_v + string(string((V(1) + (root[L"h"_k]({v_cut[L"seed"_k], V(5)}) % V(9999)))).invoke(L"padStart"_k, {V(4), L"0"_v}))), (v_W * V(0.07)), (v_scy - (v_sh * V(0.2))), record({{L"alpha"_k, v_la}, {L"color"_k, v_acc}})});
            if(V(v_Pm[L"stub"_k] == L"bar"_v)){
                v_greek({v_env, (v_W * V(0.07)), (v_scy - (v_sh * V(0.02))), (v_W * V(0.32)), V(2), (v_ls * V(1.2)), v_dimOf({v_sc}), v_la, v_cut[L"seed"_k], v_inE({v_env, V(0.5), V(0.3)})});
                v_barcode({v_env, ((v_W * V(0.93)) - (v_W * V(0.3))), (v_scy - (v_sh * V(0.22))), (v_W * V(0.3)), (v_sh * V(0.44)), v_sc[L"sub"_k], v_la, v_cut[L"seed"_k], v_inE({v_env, V(0.6), V(0.3)})});
            }else{
                list({L"NAME"_v, L"DATE"_v, L"SIGN"_v}).invoke(L"forEach"_k, {formula([&](Arguments args160) mutable -> V {
                    V v_t = args160[0];
                    V v_k = args160[1];
                    V v_x = ((v_W * V(0.07)) + ((v_k * v_W) * V(0.3)));
                    V v_w = (v_W * V(0.26));
                    v_label({v_env, v_t, v_x, (v_scy + (v_sh * V(0.02))), record({{L"alpha"_k, v_la}, {L"size"_k, (v_ls * V(0.8))}})});
                    v_Ln({v_env, v_x, (v_scy + (v_sh * V(0.2))), (v_x + (v_w * v_inE({v_env, V(0.5), (V(0.3) + (v_k * V(0.08)))}))), (v_scy + (v_sh * V(0.2))), v_sc[L"sub"_k], v_lw, v_out});
                    return {};
                })});
            }
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_zy0 + v_zy1) / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    v_reg({L"xaChecklist"_v, record({
        {L"name"_k, L"チェック欄"_v},
        {L"en"_k, L"Checklist"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"calm"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args161) mutable -> V {
            V v_n = args161[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args162) mutable -> V {
            V v_rng = args162[0];
            V v_cut = args162[1];
            V v_st = args162[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v, L"serif"_v})})})}, {L"box"_k, v_rng.invoke(L"pick"_k, {list({L"sq"_v, L"sq"_v, L"circle"_v})})}, {L"pre"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}, {L"post"_k, v_rng.invoke(L"int"_k, {V(1), V(2)})}});
        })},
        {L"render"_k, formula([=](Arguments args163) mutable -> V {
            V v_env = args163[0];
            V item164 = v_base({v_env});
            V v_W = item164[L"W"_k];
            V v_H = item164[L"H"_k];
            V v_sc = item164[L"sc"_k];
            V v_cut = item164[L"cut"_k];
            V v_Pm = item164[L"Pm"_k];
            V v_M = item164[L"M"_k];
            V v_port = item164[L"port"_k];
            V v_txt = item164[L"txt"_k];
            V v_out = item164[L"out"_k];
            V v_lw = item164[L"lw"_k];
            V v_ls = item164[L"ls"_k];
            V v_no = item164[L"no"_k];
            V v_n = flatten({v_txt})[L"length"_k];
            V v_lines = v_smartSplit({v_txt, (v_port ? (V(v_n <= V(4)) ? V(1) : (V(v_n <= V(8)) ? V(2) : (V(v_n <= V(12)) ? V(3) : V(4)))) : (V(v_n <= V(7)) ? V(1) : (V(v_n <= V(13)) ? V(2) : V(3)))), v_port});
            V v_L = v_lines[L"length"_k];
            V v_pre = v_Pm[L"pre"_k];
            V v_post = (V(v_L >= V(3)) ? V(1) : v_Pm[L"post"_k]);
            V v_rows = ((v_pre + v_L) + v_post);
            V v_areaH = (v_H * V(0.72));
            V v_size = minimum(flatten({list({(v_M * V(0.22))}), list({((v_areaH / v_rows) * V(0.62))}), v_lines.invoke(L"map"_k, {formula([&](Arguments args165) mutable -> V {
                V v_l = args165[0];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_W * V(0.7)), V(1000000), record({{L"track"_k, V(0.03)}})});
            })})}).items());
            V v_pitch = minimum({(v_size * V(1.55)), (v_areaH / v_rows)});
            V v_bs = (v_size * V(0.62));
            V v_x0 = (v_W * V(0.08));
            V v_tx = (v_x0 + (v_bs * V(1.7)));
            V v_yT = ((v_H * V(0.53)) - ((v_rows * v_pitch) / V(2)));
            V v_acc = v_accentOn({v_sc});
            V v_dim = v_dimOf({v_sc});
            V v_la = (v_inC({v_env, V(0.3), V(0.15)}) * v_out);
            V v_bb = V(nullptr);
            V v_done = v_pre;
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                V v_y = (v_yT + ((v_r + V(0.5)) * v_pitch));
                V v_li = (v_r - v_pre);
                V v_live = ([&](V t)->V{return bool(t) ? V(v_li < v_L) : t;})(V(v_li >= V(0)));
                V v_a = (v_inC({v_env, V(0.3), (V(0.05) + (v_r * V(0.06)))}) * v_out);
                V v_e = v_inE({v_env, V(0.5), (V(0.05) + (v_r * V(0.06)))});
                v_Ln({v_env, v_x0, (v_y + (v_pitch / V(2))), (v_x0 + ((v_W * V(0.84)) * v_e)), (v_y + (v_pitch / V(2))), v_sc[L"sub"_k], v_lw, (V(0.5) * v_out)});
                V v_bc = (v_live ? v_sc[L"fg"_k] : v_sc[L"sub"_k]);
                if(V(v_a > V(0))){
                    if(V(v_Pm[L"box"_k] == L"circle"_v)){
                        v_env.invoke(L"circle"_k, {(v_x0 + (v_bs / V(2))), v_y, (v_bs / V(2)), V(nullptr), v_bc, (v_lw * V(2)), v_a, V(false)});
                    }else{
                        v_frame({v_env, v_x0, (v_y - (v_bs / V(2))), v_bs, v_bs, v_bc, (v_lw * V(2)), v_a});
                    }
                }
                V v_t0 = (v_live ? ((v_env[L"cut"_k][L"inDur"_k] * V(0.7)) + (v_li * V(0.16))) : V(0.1));
                V v_ec = (V(v_r < (v_pre + v_L)) ? (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t0) / V(0.22))})}) * v_out) : V(0));
                if(V(v_ec > V(0))){
                    v_env.invoke(L"polyPartial"_k, {list({list({(v_x0 + (v_bs * V(0.12))), (v_y - (v_bs * V(0.02)))}), list({(v_x0 + (v_bs * V(0.42))), (v_y + (v_bs * V(0.3)))}), list({(v_x0 + (v_bs * V(1.12))), (v_y - (v_bs * V(0.62)))})}), v_ec, (v_live ? v_acc : v_sc[L"sub"_k]), maximum({V(3), (v_bs * V(0.13))}), V(1), V(false)});
                }
                if(([&](V t)->V{return bool(t) ? V(v_ec > V(0.5)) : t;})(v_live)){
                    (v_done++);
                }
                if(v_live){
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_lines[v_li]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, v_tx}, {L"y"_k, v_y}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_li * V(2))}})})}));
                }else{
                    V v_w = (v_W * (V(0.3) + (V(0.3) * root[L"r"_k]({v_cut[L"seed"_k], v_r, V(61)}))));
                    v_R({v_env, v_tx, (v_y - (v_size * V(0.09))), (v_w * v_e), (v_size * V(0.18)), v_dim, v_out});
                    if(V(v_r < v_pre)){
                        v_Ln({v_env, (v_tx - (v_size * V(0.1))), v_y, ((v_tx - (v_size * V(0.1))) + ((v_w + (v_size * V(0.2))) * v_inE({v_env, V(0.5), V(0.3)}))), v_y, v_sc[L"sub"_k], (v_lw * V(1.5)), (V(0.8) * v_out)});
                    }
                }
            }
            v_label({v_env, L"CHECK LIST"_v, v_x0, (v_yT - (v_ls * V(1.4))), record({{L"alpha"_k, v_la}, {L"track"_k, V(0.3)}})});
            v_label({v_env, (L""_v + string(v_done) + L" / "_v + string(v_rows)), (v_x0 + (v_W * V(0.84))), (v_yT - (v_ls * V(1.4))), record({{L"align"_k, L"right"_v}, {L"alpha"_k, v_la}, {L"color"_k, v_acc}})});
            return v_bb;
        })}
    })});
    v_reg({L"xaBlockquote"_v, record({
        {L"name"_k, L"引用線"_v},
        {L"en"_k, L"Block Quote Bar"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args166) mutable -> V {
            V v_n = args166[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(22)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args167) mutable -> V {
            V v_rng = args167[0];
            V v_cut = args167[1];
            V v_st = args167[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"l"_v, L"l"_v, L"r"_v})})}, {L"bar"_k, v_rng.invoke(L"pick"_k, {list({L"solid"_v, L"solid"_v, L"double"_v, L"dots"_v})})}, {L"cite"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"fg"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args168) mutable -> V {
            V v_env = args168[0];
            V item169 = v_base({v_env});
            V v_W = item169[L"W"_k];
            V v_H = item169[L"H"_k];
            V v_sc = item169[L"sc"_k];
            V v_cut = item169[L"cut"_k];
            V v_Pm = item169[L"Pm"_k];
            V v_M = item169[L"M"_k];
            V v_port = item169[L"port"_k];
            V v_txt = item169[L"txt"_k];
            V v_out = item169[L"out"_k];
            V v_lw = item169[L"lw"_k];
            V v_ls = item169[L"ls"_k];
            V v_no = item169[L"no"_k];
            V v_o = record({{L"lead"_k, V(1.32)}, {L"track"_k, V(0.03)}});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.72)), (v_H * V(0.56)), v_o, (v_port ? V(4) : V(3))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
            V v_left = V(v_Pm[L"side"_k] == L"l"_v);
            V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, (v_left ? L"left"_v : L"right"_v)}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_m = root[L"measure"_k]({v_it});
            V v_bwd = maximum({V(6), (v_size * V(0.09))});
            V v_gap = (v_size * V(0.5));
            V v_tot = ((v_bwd + v_gap) + v_m[L"w"_k]);
            V v_bx = (v_left ? ((v_W - v_tot) / V(2)) : (((v_W + v_tot) / V(2)) - v_bwd));
            (v_it.at(L"x"_k) = (v_left ? ((v_bx + v_bwd) + v_gap) : (v_bx - v_gap)));
            (v_it.at(L"y"_k) = ((v_H / V(2)) - (v_Pm[L"cite"_k] ? (v_size * V(0.2)) : V(0))));
            V v_y0 = ((v_it[L"y"_k] - (v_m[L"h"_k] / V(2))) - (v_size * V(0.18)));
            V v_hh = (v_m[L"h"_k] + (v_size * V(0.36)));
            V v_e = (v_inE({v_env, V(0.55)}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            V v_c = (V(v_Pm[L"col"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k]);
            if(V(v_e > V(0))){
                if(V(v_Pm[L"bar"_k] == L"dots"_v)){
                    V v_k = maximum({V(3), round((v_hh / (v_bwd * V(2))))});
                    for(V v_i = V(0); V(v_i < (v_k * v_e)); (v_i++)){
                        verifyBudget();
                        v_R({v_env, v_bx, (v_y0 + ((v_hh - v_bwd) * (v_i / maximum({V(1), (v_k - V(1))})))), v_bwd, v_bwd, v_c, V(1)});
                    }
                }else{
                    v_R({v_env, v_bx, v_y0, (v_bwd * (V(v_Pm[L"bar"_k] == L"double"_v) ? V(0.6) : V(1))), (v_hh * v_e), v_c, V(1)});
                    if(V(v_Pm[L"bar"_k] == L"double"_v)){
                        v_R({v_env, (v_bx + (v_left ? (v_bwd * V(0.9)) : (((-v_bwd) * V(0.3)) - v_lw))), v_y0, maximum({v_lw, (v_bwd * V(0.12))}), (v_hh * v_e), v_c, V(1)});
                    }
                }
            }
            if(v_Pm[L"cite"_k]){
                V v_a = (v_inC({v_env, V(0.35), V(0.35)}) * v_out);
                V v_cy = minimum({(v_H * V(0.94)), ((v_y0 + v_hh) + (v_size * V(0.45)))});
                V v_cx = (v_left ? (v_it[L"x"_k] + v_m[L"w"_k]) : (v_it[L"x"_k] - v_m[L"w"_k]));
                v_label({v_env, (L"LINE "_v + string(v_pad2({v_no}))), v_cx, v_cy, record({{L"align"_k, (v_left ? L"right"_v : L"left"_v)}, {L"alpha"_k, v_a}})});
                v_Ln({v_env, (v_cx + (((v_left ? (-V(1)) : V(1)) * v_ls) * V(5.4))), v_cy, (v_cx + ((v_left ? (-V(1)) : V(1)) * ((v_ls * V(5.4)) + ((v_size * V(0.6)) * v_inE({v_env, V(0.5), V(0.35)}))))), v_cy, v_sc[L"sub"_k], v_lw, (V(0.8) * v_out)});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xaScreenplay"_v, record({
        {L"name"_k, L"台本"_v},
        {L"en"_k, L"Screenplay"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args170) mutable -> V {
            V v_n = args170[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(22)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args171) mutable -> V {
            V v_rng = args171[0];
            V v_cut = args171[1];
            V v_st = args171[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v})})})}, {L"scn"_k, v_rng.invoke(L"int"_k, {V(1), V(99)})}, {L"io"_k, v_rng.invoke(L"pick"_k, {list({L"INT."_v, L"EXT."_v})})}, {L"time"_k, v_rng.invoke(L"pick"_k, {list({L"NIGHT"_v, L"DAY"_v, L"DAWN"_v, L"DUSK"_v})})}, {L"vo"_k, v_rng.invoke(L"pick"_k, {list({L" (V.O.)"_v, L" (O.S.)"_v, L""_v})})}, {L"trans"_k, v_rng.invoke(L"pick"_k, {list({L"CUT TO:"_v, L"FADE OUT."_v, L"DISSOLVE TO:"_v})})}, {L"guides"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args172) mutable -> V {
            V v_env = args172[0];
            V item173 = v_base({v_env});
            V v_W = item173[L"W"_k];
            V v_H = item173[L"H"_k];
            V v_sc = item173[L"sc"_k];
            V v_cut = item173[L"cut"_k];
            V v_Pm = item173[L"Pm"_k];
            V v_M = item173[L"M"_k];
            V v_port = item173[L"port"_k];
            V v_txt = item173[L"txt"_k];
            V v_out = item173[L"out"_k];
            V v_lw = item173[L"lw"_k];
            V v_ls = item173[L"ls"_k];
            V v_no = item173[L"no"_k];
            V v_colW = (v_W * (v_port ? V(0.8) : V(0.6)));
            V v_o = record({{L"lead"_k, V(1.32)}, {L"track"_k, V(0.03)}});
            V v_s2 = (v_ls * V(1.15));
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_colW * V(0.96)), (v_H * V(0.42)), v_o, (v_port ? V(4) : V(3))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.2))});
            V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H * V(0.55))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_m = root[L"measure"_k]({v_it});
            V v_la = formula([=](Arguments args174) mutable -> V {
                V v_k = args174[0];
                return (v_inC({v_env, V(0.3), (V(0.08) * v_k)}) * v_out);
            });
            V v_x0 = (v_W * V(0.08));
            V v_x1 = (v_W * V(0.92));
            V v_hy = (v_H * V(0.11));
            v_label({v_env, (L""_v + string(v_Pm[L"scn"_k]) + L"   "_v + string(v_Pm[L"io"_k]) + L" LYRIC — "_v + string(v_Pm[L"time"_k])), v_x0, v_hy, record({{L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_la({V(0)})}, {L"size"_k, v_s2}})});
            v_label({v_env, (L""_v + string(v_no) + L"."_v), v_x1, v_hy, record({{L"align"_k, L"right"_v}, {L"alpha"_k, v_la({V(0)})}, {L"size"_k, v_s2}})});
            v_Ln({v_env, v_x0, (v_hy + (v_s2 * V(1.1))), (v_x0 + ((v_x1 - v_x0) * v_inE({v_env, V(0.6)}))), (v_hy + (v_s2 * V(1.1))), v_sc[L"sub"_k], v_lw, (V(0.8) * v_out)});
            v_label({v_env, (L"VOICE"_v + string(v_Pm[L"vo"_k])), (v_W / V(2)), ((v_it[L"y"_k] - (v_m[L"h"_k] / V(2))) - (v_s2 * V(1.9))), record({{L"align"_k, L"center"_v}, {L"color"_k, v_accentOn({v_sc})}, {L"alpha"_k, v_la({V(2)})}, {L"size"_k, v_s2}, {L"track"_k, V(0.3)}})});
            if(v_Pm[L"guides"_k]){
                V sourceentry175 = list({(-V(1)), V(1)});
                for(V entry175 : sourceentry175.each()){
                    verifyBudget();
                    V v_k = entry175;
                    v_dashL({v_env, ((v_W / V(2)) + ((v_k * v_colW) / V(2))), (v_hy + (v_s2 * V(2.6))), ((v_W / V(2)) + ((v_k * v_colW) / V(2))), root[L"lerp"_k]({(v_hy + (v_s2 * V(2.6))), (v_H * V(0.86)), v_inE({v_env, V(0.7), V(0.1)})}), v_sc[L"sub"_k], v_lw, (V(0.5) * v_out), list({(v_lw * V(3)), (v_lw * V(5))})});
                }
            }
            v_label({v_env, L"(CONTINUED)"_v, v_x0, (v_H * V(0.9)), record({{L"alpha"_k, (v_la({V(4)}) * V(0.8))}, {L"size"_k, (v_s2 * V(0.9))}})});
            v_label({v_env, v_Pm[L"trans"_k], v_x1, (v_H * V(0.9)), record({{L"align"_k, L"right"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_la({V(5)})}, {L"size"_k, v_s2}})});
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xaTearTabs"_v, record({
        {L"name"_k, L"ちぎり札"_v},
        {L"en"_k, L"Tear-off Flyer"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args176) mutable -> V {
            V v_n = args176[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args177) mutable -> V {
            V v_rng = args177[0];
            V v_cut = args177[1];
            V v_st = args177[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"nT"_k, v_rng.invoke(L"pick"_k, {list({V(7), V(8), V(9)})})}, {L"g1"_k, v_rng.invoke(L"int"_k, {V(0), V(8)})}, {L"g2"_k, v_rng.invoke(L"int"_k, {V(0), V(8)})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({(-V(1.5)), V(0), V(1.5)})})}, {L"pin"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args178) mutable -> V {
            V v_env = args178[0];
            V item179 = v_base({v_env});
            V v_W = item179[L"W"_k];
            V v_H = item179[L"H"_k];
            V v_sc = item179[L"sc"_k];
            V v_cut = item179[L"cut"_k];
            V v_Pm = item179[L"Pm"_k];
            V v_M = item179[L"M"_k];
            V v_port = item179[L"port"_k];
            V v_txt = item179[L"txt"_k];
            V v_out = item179[L"out"_k];
            V v_lw = item179[L"lw"_k];
            V v_ls = item179[L"ls"_k];
            V v_no = item179[L"no"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_fw = (v_port ? (v_W * V(0.84)) : minimum({(v_W * V(0.62)), v_H}));
            V v_fh = (v_H * V(0.86));
            V v_x0 = ((v_W - v_fw) / V(2));
            V v_y0 = ((v_H - v_fh) / V(2));
            V v_tabH = (v_fh * V(0.25));
            V v_bodyH = (v_fh - v_tabH);
            V v_paper = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_paper});
            V v_faint = root[L"mix"_k]({v_paper, v_ink, V(0.4)});
            V v_latin = v_isLatinT({v_txt});
            V v_nT = v_Pm[L"nT"_k];
            V v_tw = (v_fw / v_nT);
            V v_tabT = v_short({v_txt.invoke(L"replace"_k, {regex(L"\\s+", L"g"), (v_latin ? L" "_v : L""_v)}), (v_latin ? V(12) : V(6))});
            V v_tl = flatten({v_tabT})[L"length"_k];
            return v_tilted({v_env, (v_W / V(2)), v_y0, v_Pm[L"tilt"_k], formula([=](Arguments ) mutable -> V {
                V v_e = v_inE({v_env, V(0.45)});
                V v_a = (v_e * v_out);
                V v_la = (v_inC({v_env, V(0.3), V(0.3)}) * v_out);
                v_R({v_env, v_x0, v_y0, v_fw, (v_bodyH * v_e), v_paper, v_out});
                for(V v_k = V(0); V(v_k < v_nT); (v_k++)){
                    verifyBudget();
                    V v_gone = ([&](V t)->V{return bool(t) ? t : V(v_k == ((v_Pm[L"g2"_k] + V(3)) % v_nT));})(V(v_k == (v_Pm[L"g1"_k] % v_nT)));
                    V v_cx = (v_x0 + ((v_k + V(0.5)) * v_tw));
                    V v_ty = (v_y0 + v_bodyH);
                    V v_ea = (v_inE({v_env, V(0.4), (V(0.2) + (v_k * V(0.03)))}) * v_out);
                    if(V(v_ea <= V(0))){
                        continue;
                    }
                    if(v_gone){
                        v_R({v_env, (v_cx - (v_tw * V(0.46))), (v_ty - V(1)), (v_tw * V(0.92)), ((v_tabH * V(0.05)) + V(1)), v_paper, v_ea});
                        continue;
                    }
                    V v_sway = ((V(std::sin((((v_env[L"ltb"_k] * V(1.4)) + (v_k * V(1.9)))).number())) * V(1.6)) * ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_cx, v_ty});
                    v_ctx.invoke(L"rotate"_k, {(v_sway * root[L"DEG"_k])});
                    v_ctx.invoke(L"translate"_k, {(-v_cx), (-v_ty)});
                    v_R({v_env, (v_cx - (v_tw * V(0.46))), (v_ty - V(1)), (v_tw * V(0.92)), ((v_tabH * v_ea) + V(1)), v_paper, v_out});
                    V v_fsz = minimum({(v_tw * V(0.4)), ((v_tabH * V(0.84)) / maximum({V(1), (v_tl * (v_latin ? V(0.62) : V(1.06)))}))});
                    v_label({v_env, v_tabT, v_cx, (v_ty + (v_tabH * V(0.5))), record({{L"align"_k, L"center"_v}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_fsz}, {L"color"_k, v_ink}, {L"alpha"_k, (v_ea * v_la)}, {L"track"_k, V(0.02)}, {L"vertical"_k, V(!v_latin)}, {L"rot"_k, (v_latin ? V(90) : V(0))}})});
                    v_ctx.invoke(L"restore"_k);
                }
                v_dashL({v_env, v_x0, (v_y0 + v_bodyH), (v_x0 + v_fw), (v_y0 + v_bodyH), v_faint, (v_lw * V(1.3)), v_la, list({(v_lw * V(4)), (v_lw * V(4))})});
                v_label({v_env, L"TAKE ONE"_v, (v_W / V(2)), ((v_y0 + v_bodyH) - (v_ls * V(1.5))), record({{L"align"_k, L"center"_v}, {L"color"_k, v_faint}, {L"alpha"_k, v_la}, {L"track"_k, V(0.4)}})});
                if(([&](V t)->V{return bool(t) ? V(v_a > V(0)) : t;})(v_Pm[L"pin"_k])){
                    v_env.invoke(L"circle"_k, {(v_W / V(2)), (v_y0 + (v_fh * V(0.035))), (v_M * V(0.013)), v_accOn({v_sc, v_paper}), V(nullptr), V(1), v_a, V(false)});
                    v_env.invoke(L"circle"_k, {((v_W / V(2)) - (v_M * V(0.004))), ((v_y0 + (v_fh * V(0.035))) - (v_M * V(0.004))), (v_M * V(0.004)), v_paper, V(nullptr), V(1), (v_a * V(0.7)), V(false)});
                }
                V v_o = record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_fw * V(0.84)), (v_bodyH * V(0.62)), v_o, (v_port ? V(4) : V(3))});
                V v_size = minimum({v_f[L"size"_k], (v_M * V(0.26))});
                return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_y0 + (v_bodyH * V(0.49)))}, {L"color"_k, v_ink}}), v_o})});
            })});
        })}
    })});
    V v_bracePts = formula([=](Arguments args181) mutable -> V {
        V v_x = args181[0];
        V v_y0 = args181[1];
        V v_y1 = args181[2];
        V v_d = args181[3];
        V v_r = args181[4];
        V v_ym = ((v_y0 + v_y1) / V(2));
        V v_top = list({});
        V v_N = V(8);
        for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
            verifyBudget();
            V v_t = (((v_i / v_N) * V(3.141592653589793)) / V(2));
            v_top.invoke(L"push"_k, {list({(v_x + ((v_d / V(2)) * V(std::sin((v_t).number())))), (v_y0 + (v_r * (V(1) - V(std::cos((v_t).number())))))})});
        }
        for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
            verifyBudget();
            V v_t = (((v_i / v_N) * V(3.141592653589793)) / V(2));
            v_top.invoke(L"push"_k, {list({((v_x + (v_d / V(2))) + ((v_d / V(2)) * (V(1) - V(std::cos((v_t).number()))))), ((v_ym - v_r) + (v_r * V(std::sin((v_t).number()))))})});
        }
        V v_bot = v_top.invoke(L"slice"_k, {V(0), (-V(1))}).invoke(L"reverse"_k).invoke(L"map"_k, {formula([&](Arguments args182) mutable -> V {
            V item183 = args182[0];
            V v_px = item183[0u];
            V v_py = item183[1u];
            return list({v_px, ((v_y0 + v_y1) - v_py)});
        })});
        return v_top.invoke(L"concat"_k, {v_bot});
    });
    v_reg({L"xaBrace"_v, record({
        {L"name"_k, L"括弧まとめ"_v},
        {L"en"_k, L"Gathering Brace"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args184) mutable -> V {
            V v_n = args184[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args185) mutable -> V {
            V v_rng = args185[0];
            V v_cut = args185[1];
            V v_st = args185[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({L"r"_v, L"l"_v, L"under"_v, L"r"_v})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"fg"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args186) mutable -> V {
            V v_env = args186[0];
            V item187 = v_base({v_env});
            V v_W = item187[L"W"_k];
            V v_H = item187[L"H"_k];
            V v_sc = item187[L"sc"_k];
            V v_cut = item187[L"cut"_k];
            V v_Pm = item187[L"Pm"_k];
            V v_M = item187[L"M"_k];
            V v_port = item187[L"port"_k];
            V v_txt = item187[L"txt"_k];
            V v_out = item187[L"out"_k];
            V v_lw = item187[L"lw"_k];
            V v_ls = item187[L"ls"_k];
            V v_no = item187[L"no"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_latin = v_isLatinT({v_txt});
            V v_c = (V(v_Pm[L"col"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k]);
            V v_cnt = (v_latin ? (L""_v + string(v_txt.invoke(L"split"_k, {regex(L"\\s+", L"")})[L"length"_k]) + L" WORDS"_v) : (L""_v + string(v_n) + L" 字"_v));
            V v_e = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.12)) / V(0.6))})}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            V v_la = (v_inC({v_env, V(0.3), V(0.55)}) * v_out);
            V v_under = ([&](V t)->V{return bool(t) ? V(v_n <= V(9)) : t;})(([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_Pm[L"pos"_k] == L"under"_v)));
            V v_o = record({{L"lead"_k, V(1.25)}, {L"track"_k, V(0.03)}});
            if(v_under){
                V v_size = minimum({root[L"fitSize"_k]({v_txt, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * V(0.3)), v_o}), (v_M * V(0.26))});
                V v_it = assign({record({{L"text"_k, v_txt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H * V(0.44))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
                V v_m = root[L"measure"_k]({v_it});
                V v_by = ((v_it[L"y"_k] + (v_m[L"h"_k] / V(2))) + (v_size * V(0.22)));
                V v_d = (v_size * V(0.36));
                V v_pts = v_bracePts({v_by, ((v_W / V(2)) - (v_m[L"w"_k] / V(2))), ((v_W / V(2)) + (v_m[L"w"_k] / V(2))), v_d, (v_d * V(0.5))}).invoke(L"map"_k, {formula([&](Arguments args188) mutable -> V {
                    V item189 = args188[0];
                    V v_a = item189[0u];
                    V v_b = item189[1u];
                    return list({v_b, v_a});
                })});
                if(V(v_e > V(0))){
                    v_env.invoke(L"polyPartial"_k, {v_pts, v_e, v_c, maximum({V(2.5), (v_size * V(0.028))}), V(1), V(false)});
                }
                v_label({v_env, v_cnt, (v_W / V(2)), ((v_by + v_d) + (v_ls * V(1.9))), record({{L"align"_k, L"center"_v}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_ls * V(2.2))}, {L"color"_k, v_c}, {L"alpha"_k, v_la}})});
                v_label({v_env, (L"LINE "_v + string(v_pad2({v_no}))), (v_W / V(2)), ((v_by + v_d) + (v_ls * V(4.2))), record({{L"align"_k, L"center"_v}, {L"alpha"_k, v_la}})});
                return root[L"mainDraw"_k]({v_env, v_it});
            }
            V v_labW = (v_ls * (v_latin ? V(11) : V(8.5)));
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (((v_W * V(0.84)) - v_labW) - (v_M * V(0.1))), (v_H * V(0.6)), v_o, (v_port ? V(4) : V(3))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
            V v_right = V(v_Pm[L"pos"_k] != L"l"_v);
            V v_it = assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, (v_right ? L"left"_v : L"right"_v)}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_m = root[L"measure"_k]({v_it});
            V v_d = minimum({(v_size * V(0.4)), (v_M * V(0.07))});
            V v_gap = (v_size * V(0.3));
            V v_tot = ((((v_m[L"w"_k] + v_gap) + v_d) + (v_gap * V(0.6))) + v_labW);
            V v_xs = ((v_W - v_tot) / V(2));
            V v_s = (v_right ? V(1) : (-V(1)));
            (v_it.at(L"x"_k) = (v_right ? v_xs : (v_W - v_xs)));
            V v_bx = (v_it[L"x"_k] + (v_s * (v_m[L"w"_k] + v_gap)));
            V v_pts = v_bracePts({v_bx, (((v_H / V(2)) - (v_m[L"h"_k] / V(2))) - (v_size * V(0.1))), (((v_H / V(2)) + (v_m[L"h"_k] / V(2))) + (v_size * V(0.1))), (v_s * v_d), minimum({(v_d * V(0.6)), (v_m[L"h"_k] * V(0.2))})});
            if(V(v_e > V(0))){
                v_env.invoke(L"polyPartial"_k, {v_pts, v_e, v_c, maximum({V(2.5), (v_size * V(0.028))}), V(1), V(false)});
            }
            V v_lx = (v_bx + (v_s * (v_d + (v_gap * V(0.6)))));
            v_label({v_env, v_cnt, v_lx, ((v_H / V(2)) - (v_ls * V(1.1))), record({{L"align"_k, (v_right ? L"left"_v : L"right"_v)}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_ls * V(2.1))}, {L"color"_k, v_c}, {L"alpha"_k, v_la}, {L"track"_k, V(0.05)}})});
            v_label({v_env, (L"LINE "_v + string(v_pad2({v_no}))), v_lx, ((v_H / V(2)) + (v_ls * V(1.3))), record({{L"align"_k, (v_right ? L"left"_v : L"right"_v)}, {L"alpha"_k, v_la}})});
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xaNutrition"_v, record({
        {L"name"_k, L"成分表示"_v},
        {L"en"_k, L"Facts Label"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args190) mutable -> V {
            V v_n = args190[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args191) mutable -> V {
            V v_rng = args191[0];
            V v_cut = args191[1];
            V v_st = args191[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), (-V(1.5)), V(1.5)})})}, {L"inv"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"render"_k, formula([=](Arguments args192) mutable -> V {
            V v_env = args192[0];
            V item193 = v_base({v_env});
            V v_W = item193[L"W"_k];
            V v_H = item193[L"H"_k];
            V v_sc = item193[L"sc"_k];
            V v_cut = item193[L"cut"_k];
            V v_Pm = item193[L"Pm"_k];
            V v_M = item193[L"M"_k];
            V v_port = item193[L"port"_k];
            V v_txt = item193[L"txt"_k];
            V v_out = item193[L"out"_k];
            V v_lw = item193[L"lw"_k];
            V v_ls = item193[L"ls"_k];
            V v_no = item193[L"no"_k];
            V v_bw = (v_port ? (v_W * V(0.84)) : minimum({(v_W * V(0.52)), (v_H * V(0.95))}));
            V v_bh = (v_H * V(0.84));
            V v_x0 = ((v_W - v_bw) / V(2));
            V v_y0 = ((v_H - v_bh) / V(2));
            V v_p = (v_bw * V(0.055));
            V v_paper = v_paperOf({v_sc});
            V v_ink = (v_Pm[L"inv"_k] ? v_onCol({v_sc, v_paper}) : v_sc[L"fg"_k]);
            V v_sub = (v_Pm[L"inv"_k] ? root[L"mix"_k]({v_paper, v_ink, V(0.6)}) : v_sc[L"sub"_k]);
            V v_chars = flatten({v_txt.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})});
            V v_nK = v_chars.invoke(L"filter"_k, {root[L"isKanji"_k]})[L"length"_k];
            V v_nKa = v_chars.invoke(L"filter"_k, {formula([&](Arguments args194) mutable -> V {
                V v_c = args194[0];
                return ([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_c});})(root[L"isHira"_k]({v_c}));
            })})[L"length"_k];
            V v_nL = v_chars.invoke(L"filter"_k, {root[L"isLatin"_k]})[L"length"_k];
            V v_rowsD = list({list({L"GLYPHS"_v, v_chars[L"length"_k]}), list({L"KANJI"_v, v_nK}), list({L"KANA"_v, v_nKa}), list({L"LATIN"_v, v_nL}), list({L"LINE No."_v, v_no}), list({L"SECONDS"_v, ([&](V t)->V{return bool(t) ? t : V(0);})(v_cut[L"dur"_k]).invoke(L"toFixed"_k, {V(1)})})});
            return v_tilted({v_env, (v_W / V(2)), (v_H / V(2)), v_Pm[L"tilt"_k], formula([=](Arguments ) mutable -> V {
                V v_e = v_inE({v_env, V(0.5)});
                V v_bl = maximum({V(4), (v_M * V(0.007))});
                if(v_Pm[L"inv"_k]){
                    v_R({v_env, (v_x0 + ((v_bw / V(2)) * (V(1) - v_e))), v_y0, (v_bw * v_e), v_bh, v_paper, v_out});
                }
                if(([&](V t)->V{return bool(t) ? V(v_out > V(0)) : t;})(V(v_e > V(0)))){
                    v_env.invoke(L"polyPartial"_k, {list({list({v_x0, v_y0}), list({(v_x0 + v_bw), v_y0}), list({(v_x0 + v_bw), (v_y0 + v_bh)}), list({v_x0, (v_y0 + v_bh)}), list({v_x0, v_y0})}), v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})}), v_ink, v_bl, v_out, V(false)});
                }
                V v_zh = (v_bh * V(0.38));
                V v_yb = ((v_y0 + v_zh) + v_p);
                V v_xl = (v_x0 + v_p);
                V v_xr = ((v_x0 + v_bw) - v_p);
                V v_iw = (v_bw - (v_p * V(2)));
                v_R({v_env, v_xl, v_yb, (v_iw * v_inE({v_env, V(0.5), V(0.1)})), (v_bh * V(0.022)), v_ink, v_out});
                V v_la0 = (v_inC({v_env, V(0.3), V(0.2)}) * v_out);
                V v_rs = minimum({(v_ls * V(1.25)), (v_bw * V(0.045))});
                v_label({v_env, L"Per 1 line"_v, v_xl, ((v_yb + (v_bh * V(0.022))) + (v_rs * V(1.2))), record({{L"color"_k, v_sub}, {L"alpha"_k, v_la0}, {L"size"_k, (v_rs * V(0.85))}, {L"font"_k, v_bodyF({v_env})}, {L"track"_k, V(0.04)}})});
                V v_ry0 = ((v_yb + (v_bh * V(0.022))) + (v_rs * V(2.2)));
                V v_rh = (((((v_y0 + v_bh) - v_p) - (v_rs * V(1.6))) - v_ry0) / v_rowsD[L"length"_k]);
                v_rowsD.invoke(L"forEach"_k, {formula([&](Arguments args196) mutable -> V {
                    V item197 = args196[0];
                    V v_k = item197[0u];
                    V v_v = item197[1u];
                    V v_i = args196[1];
                    V v_y = (v_ry0 + (v_rh * v_i));
                    V v_a = (v_inC({v_env, V(0.3), (V(0.2) + (v_i * V(0.05)))}) * v_out);
                    V v_ee = v_inE({v_env, V(0.5), (V(0.15) + (v_i * V(0.05)))});
                    if(V(v_i == V(1))){
                        v_R({v_env, v_xl, (v_y - (v_bh * V(0.005))), (v_iw * v_ee), (v_bh * V(0.01)), v_ink, v_out});
                    }else{
                        v_Ln({v_env, v_xl, v_y, (v_xl + (v_iw * v_ee)), v_y, v_ink, v_lw, v_out});
                    }
                    v_label({v_env, v_k, (v_xl + (([&](V t)->V{return bool(t) ? V(v_i < V(4)) : t;})(V(v_i > V(0))) ? v_rs : V(0))), (v_y + (v_rh / V(2))), record({{L"color"_k, v_ink}, {L"alpha"_k, v_a}, {L"size"_k, v_rs}, {L"track"_k, V(0.08)}})});
                    v_label({v_env, string(v_v), v_xr, (v_y + (v_rh / V(2))), record({{L"align"_k, L"right"_v}, {L"color"_k, v_ink}, {L"alpha"_k, v_a}, {L"size"_k, (v_rs * V(1.15))}, {L"font"_k, v_bodyF({v_env})}, {L"track"_k, V(0.02)}})});
                    return {};
                })});
                v_R({v_env, v_xl, ((v_ry0 + (v_rh * v_rowsD[L"length"_k])) - (v_bh * V(0.005))), (v_iw * v_inE({v_env, V(0.5), V(0.4)})), (v_bh * V(0.01)), v_ink, v_out});
                v_label({v_env, L"* DAILY VALUE NOT ESTABLISHED"_v, v_xl, (((v_y0 + v_bh) - v_p) - (v_rs * V(0.3))), record({{L"color"_k, v_sub}, {L"alpha"_k, v_la0}, {L"size"_k, (v_rs * V(0.7))}, {L"track"_k, V(0.04)}})});
                V v_o = record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.01)}});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], v_iw, (v_zh * V(0.82)), v_o, V(4)});
                V v_size = minimum({v_f[L"size"_k], (v_M * V(0.26))});
                return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, v_xl}, {L"y"_k, ((v_y0 + (v_p * V(0.6))) + (v_zh / V(2)))}, {L"color"_k, v_ink}}), v_o})});
            })});
        })}
    })});
    v_reg({L"xaDogEar"_v, record({
        {L"name"_k, L"折れ角"_v},
        {L"en"_k, L"Dog-eared Page"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args198) mutable -> V {
            V v_n = args198[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(22)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args199) mutable -> V {
            V v_rng = args199[0];
            V v_cut = args199[1];
            V v_st = args199[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"corner"_k, v_rng.invoke(L"pick"_k, {list({L"tr"_v, L"tr"_v, L"tl"_v, L"br"_v})})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({(-V(1.5)), V(0), V(0), V(1.5)})})}, {L"stack"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.11), V(0.17)})}});
        })},
        {L"render"_k, formula([=](Arguments args200) mutable -> V {
            V v_env = args200[0];
            V item201 = v_base({v_env});
            V v_W = item201[L"W"_k];
            V v_H = item201[L"H"_k];
            V v_sc = item201[L"sc"_k];
            V v_cut = item201[L"cut"_k];
            V v_Pm = item201[L"Pm"_k];
            V v_M = item201[L"M"_k];
            V v_port = item201[L"port"_k];
            V v_txt = item201[L"txt"_k];
            V v_out = item201[L"out"_k];
            V v_lw = item201[L"lw"_k];
            V v_ls = item201[L"ls"_k];
            V v_no = item201[L"no"_k];
            V v_pw = (v_port ? (v_W * V(0.84)) : minimum({(v_W * V(0.68)), (v_H * V(1.15))}));
            V v_ph = (v_H * V(0.84));
            V v_x0 = ((v_W - v_pw) / V(2));
            V v_y0 = ((v_H - v_ph) / V(2));
            V v_x1 = (v_x0 + v_pw);
            V v_y1 = (v_y0 + v_ph);
            V v_paper = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_paper});
            V v_faint = root[L"mix"_k]({v_paper, v_ink, V(0.45)});
            V v_shade = root[L"mix"_k]({v_paper, v_ink, V(0.24)});
            V v_mxf = (v_Pm[L"corner"_k].invoke(L"includes"_k, {L"l"_v}) ? formula([=](Arguments args202) mutable -> V {
                V v_x = args202[0];
                return ((v_x0 + v_x1) - v_x);
            }) : formula([=](Arguments args203) mutable -> V {
                V v_x = args203[0];
                return v_x;
            }));
            V v_myf = (v_Pm[L"corner"_k].invoke(L"includes"_k, {L"b"_v}) ? formula([=](Arguments args204) mutable -> V {
                V v_y = args204[0];
                return ((v_y0 + v_y1) - v_y);
            }) : formula([=](Arguments args205) mutable -> V {
                V v_y = args205[0];
                return v_y;
            }));
            V v_mp = formula([=](Arguments args206) mutable -> V {
                V v_pts = args206[0];
                return v_pts.invoke(L"map"_k, {formula([&](Arguments args207) mutable -> V {
                    V item208 = args207[0];
                    V v_x = item208[0u];
                    V v_y = item208[1u];
                    return list({v_mxf({v_x}), v_myf({v_y})});
                })});
            });
            return v_tilted({v_env, (v_W / V(2)), (v_H / V(2)), v_Pm[L"tilt"_k], formula([=](Arguments ) mutable -> V {
                V v_e = v_inE({v_env, V(0.45)});
                V v_a = (v_e * v_out);
                V v_fs = ((v_M * v_Pm[L"k"_k]) * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.3)) / V(0.45))})}));
                V v_la = (v_inC({v_env, V(0.3), V(0.3)}) * v_out);
                V v_dy = (((V(1) - v_e) * v_M) * V(0.04));
                if(V(v_a > V(0))){
                    if(v_Pm[L"stack"_k]){
                        v_R({v_env, (v_x0 + (v_M * V(0.016))), ((v_y0 + (v_M * V(0.016))) + v_dy), v_pw, v_ph, root[L"mix"_k]({v_paper, v_sc[L"bg"_k], V(0.5)}), v_a});
                    }
                    v_env.invoke(L"poly"_k, {v_mp({list({list({v_x0, (v_y0 + v_dy)}), list({(v_x1 - v_fs), (v_y0 + v_dy)}), list({v_x1, ((v_y0 + v_fs) + v_dy)}), list({v_x1, (v_y1 + v_dy)}), list({v_x0, (v_y1 + v_dy)})})}), v_paper, v_a, V(false)});
                    if(V(v_fs > V(1))){
                        v_env.invoke(L"poly"_k, {v_mp({list({list({(v_x1 - v_fs), v_y0}), list({(v_x1 - v_fs), (v_y0 + v_fs)}), list({v_x1, (v_y0 + v_fs)})})}), v_shade, v_a, V(false)});
                        v_env.invoke(L"line"_k, {v_mp({list({list({(v_x1 - v_fs), v_y0}), list({v_x1, (v_y0 + v_fs)})})}), v_faint, v_lw, v_a, V(false)});
                    }
                }
                V v_hy = (v_y0 + (v_ph * V(0.09)));
                V v_top = V(!v_Pm[L"corner"_k].invoke(L"includes"_k, {L"b"_v}));
                v_label({v_env, v_short({([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k]), (v_port ? V(14) : V(22))}), (v_x0 + (v_pw * V(0.08))), (v_hy - (v_ls * V(0.9))), record({{L"font"_k, v_bodyF({v_env})}, {L"color"_k, v_faint}, {L"alpha"_k, v_la}, {L"size"_k, (v_ls * V(0.9))}, {L"track"_k, V(0.08)}})});
                v_Ln({v_env, (v_x0 + (v_pw * V(0.08))), v_hy, ((v_x0 + (v_pw * V(0.08))) + ((v_pw * (v_top ? V(0.66) : V(0.84))) * v_inE({v_env, V(0.6), V(0.15)}))), v_hy, v_faint, v_lw, v_out});
                v_label({v_env, (L"— "_v + string(v_no) + L" —"_v), (v_W / V(2)), (v_y1 - (v_ph * V(0.06))), record({{L"align"_k, L"center"_v}, {L"color"_k, v_faint}, {L"alpha"_k, v_la}})});
                V v_o = record({{L"lead"_k, V(1.32)}, {L"track"_k, V(0.03)}});
                V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_pw * V(0.8)), (v_ph * V(0.56)), v_o, V(4)});
                V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
                return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_y0 + (v_ph * V(0.51)))}, {L"color"_k, v_ink}}), v_o})});
            })});
        })}
    })});
    V v_RULES = list({list({L"thick"_v, L"4 PT"_v}), list({L"double"_v, L"DOUBLE"_v}), list({L"dotted"_v, L"DOTTED"_v}), list({L"wave"_v, L"WAVE"_v}), list({L"scotch"_v, L"SCOTCH"_v}), list({L"dashed"_v, L"DASHED"_v})});
    v_reg({L"xaRuleSpecimen"_v, record({
        {L"name"_k, L"罫線見本"_v},
        {L"en"_k, L"Rule Specimen"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args210) mutable -> V {
            V v_n = args210[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args211) mutable -> V {
            V v_rng = args211[0];
            V v_cut = args211[1];
            V v_st = args211[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"o"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"lab"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"al"_k, v_rng.invoke(L"pick"_k, {list({L"left"_v, L"left"_v, L"center"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args212) mutable -> V {
            V v_env = args212[0];
            V item213 = v_base({v_env});
            V v_W = item213[L"W"_k];
            V v_H = item213[L"H"_k];
            V v_sc = item213[L"sc"_k];
            V v_cut = item213[L"cut"_k];
            V v_Pm = item213[L"Pm"_k];
            V v_M = item213[L"M"_k];
            V v_port = item213[L"port"_k];
            V v_txt = item213[L"txt"_k];
            V v_out = item213[L"out"_k];
            V v_lw = item213[L"lw"_k];
            V v_ls = item213[L"ls"_k];
            V v_no = item213[L"no"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_n = flatten({v_txt})[L"length"_k];
            V v_lines = v_smartSplit({v_txt, (v_port ? (V(v_n <= V(4)) ? V(1) : (V(v_n <= V(8)) ? V(2) : (V(v_n <= V(12)) ? V(3) : V(4)))) : (V(v_n <= V(8)) ? V(1) : (V(v_n <= V(14)) ? V(2) : V(3)))), v_port});
            V v_L = v_lines[L"length"_k];
            V v_x0 = (v_W * V(0.07));
            V v_tw = (v_W * V(0.86));
            V v_size = minimum(flatten({list({(v_M * V(0.24))}), list({((v_H * V(0.7)) / (v_L * V(1.75)))}), v_lines.invoke(L"map"_k, {formula([&](Arguments args214) mutable -> V {
                V v_l = args214[0];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], v_tw, V(1000000), record({{L"track"_k, V(0.03)}})});
            })})}).items());
            V v_pitch = (v_size * V(1.75));
            V v_ys = list({});
            for(V v_k = V(0); V(v_k <= v_L); (v_k++)){
                verifyBudget();
                v_ys.invoke(L"push"_k, {((v_H / V(2)) + ((v_k - (v_L / V(2))) * v_pitch))});
            }
            if(V(v_L == V(1))){
                v_ys.invoke(L"unshift"_k, {(v_ys[V(0)] - (v_pitch * V(0.3)))});
                v_ys.invoke(L"push"_k, {(v_ys[(v_ys[L"length"_k] - V(1))] + (v_pitch * V(0.3)))});
            }
            V v_labW = (v_Pm[L"lab"_k] ? (v_ls * V(7)) : V(0));
            V v_t = maximum({V(3), (v_size * V(0.045))});
            v_ys.invoke(L"forEach"_k, {formula([&](Arguments args215) mutable -> V {
                V v_y = args215[0];
                V v_k = args215[1];
                V item216 = v_RULES[((v_k + v_Pm[L"o"_k]) % v_RULES[L"length"_k])];
                V v_kind = item216[0u];
                V v_name = item216[1u];
                V v_e = (v_inE({v_env, V(0.6), (V(0.06) * v_k)}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
                V v_c = (V(v_k == (v_Pm[L"acc"_k] % v_ys[L"length"_k])) ? v_accentOn({v_sc}) : v_sc[L"fg"_k]);
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_full = (v_tw - v_labW);
                V v_xa = ((v_k % V(2)) ? (v_x0 + (v_full * (V(1) - v_e))) : v_x0);
                V v_xb = ((v_k % V(2)) ? (v_x0 + v_full) : (v_x0 + (v_full * v_e)));
                if(V(v_kind == L"thick"_v)){
                    v_R({v_env, v_xa, (v_y - (v_t / V(2))), (v_xb - v_xa), v_t, v_c, V(1)});
                }else{
                    if(V(v_kind == L"double"_v)){
                        v_Ln({v_env, v_xa, (v_y - (v_t * V(0.45))), v_xb, (v_y - (v_t * V(0.45))), v_c, (v_t * V(0.3))});
                        v_Ln({v_env, v_xa, (v_y + (v_t * V(0.45))), v_xb, (v_y + (v_t * V(0.45))), v_c, (v_t * V(0.3))});
                    }else{
                        if(V(v_kind == L"scotch"_v)){
                            v_R({v_env, v_xa, (v_y - (v_t * V(0.7))), (v_xb - v_xa), (v_t * V(0.8)), v_c, V(1)});
                            v_Ln({v_env, v_xa, (v_y + (v_t * V(0.7))), v_xb, (v_y + (v_t * V(0.7))), v_c, maximum({v_lw, (v_t * V(0.16))})});
                        }else{
                            if(V(v_kind == L"dashed"_v)){
                                v_dashL({v_env, v_xa, v_y, v_xb, v_y, v_c, (v_t * V(0.4)), V(1), list({(v_t * V(2.4)), (v_t * V(1.4))})});
                            }else{
                                if(V(v_kind == L"dotted"_v)){
                                    if(V(v_env[L"pass"_k] == L"main"_v)){
                                        v_ctx.invoke(L"save"_k);
                                        (v_ctx.at(L"strokeStyle"_k) = v_c);
                                        (v_ctx.at(L"lineWidth"_k) = (v_t * V(0.6)));
                                        (v_ctx.at(L"lineCap"_k) = L"round"_v);
                                        v_ctx.invoke(L"setLineDash"_k, {list({V(0.01), (v_t * V(1.5))})});
                                        v_ctx.invoke(L"beginPath"_k);
                                        v_ctx.invoke(L"moveTo"_k, {v_xa, v_y});
                                        v_ctx.invoke(L"lineTo"_k, {v_xb, v_y});
                                        v_ctx.invoke(L"stroke"_k);
                                        v_ctx.invoke(L"restore"_k);
                                    }
                                }else{
                                    V v_pts = list({});
                                    for(V v_x = v_xa; V(v_x <= v_xb); (v_x += (v_t * V(0.8)))){
                                        verifyBudget();
                                        v_pts.invoke(L"push"_k, {list({v_x, (v_y + ((V(std::sin((((v_x - v_x0) / (v_t * V(1.3)))).number())) * v_t) * V(0.55)))})});
                                    }
                                    if(V(v_pts[L"length"_k] > V(1))){
                                        v_env.invoke(L"line"_k, {v_pts, v_c, (v_t * V(0.32)), V(1), V(false)});
                                    }
                                }
                            }
                        }
                    }
                }
                if(v_Pm[L"lab"_k]){
                    v_label({v_env, v_name, (v_x0 + v_tw), v_y, record({{L"align"_k, L"right"_v}, {L"alpha"_k, (v_inC({v_env, V(0.3), (V(0.25) + (V(0.06) * v_k))}) * v_out)}, {L"size"_k, (v_ls * V(0.9))}})});
                }
                return {};
            })});
            V v_bb = V(nullptr);
            V v_o0 = (V(v_L == V(1)) ? V(1) : V(0));
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args217) mutable -> V {
                V v_l = args217[0];
                V v_i = args217[1];
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, v_Pm[L"al"_k]}, {L"x"_k, (V(v_Pm[L"al"_k] == L"left"_v) ? v_x0 : (v_W / V(2)))}, {L"y"_k, ((v_ys[(v_i + v_o0)] + v_ys[((v_i + v_o0) + V(1))]) / V(2))}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(2))}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xaLetterhead"_v, record({
        {L"name"_k, L"レターヘッド"_v},
        {L"en"_k, L"Letterhead"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args218) mutable -> V {
            V v_n = args218[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(22)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args219) mutable -> V {
            V v_rng = args219[0];
            V v_cut = args219[1];
            V v_st = args219[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"circle"_v, L"sq"_v, L"tri"_v})})}, {L"sign"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"s1"_k, v_rng.invoke(L"int"_k, {V(1), V(999)})}});
        })},
        {L"render"_k, formula([=](Arguments args220) mutable -> V {
            V v_env = args220[0];
            V item221 = v_base({v_env});
            V v_W = item221[L"W"_k];
            V v_H = item221[L"H"_k];
            V v_sc = item221[L"sc"_k];
            V v_cut = item221[L"cut"_k];
            V v_Pm = item221[L"Pm"_k];
            V v_M = item221[L"M"_k];
            V v_port = item221[L"port"_k];
            V v_txt = item221[L"txt"_k];
            V v_out = item221[L"out"_k];
            V v_lw = item221[L"lw"_k];
            V v_ls = item221[L"ls"_k];
            V v_no = item221[L"no"_k];
            V v_x0 = (v_W * V(0.08));
            V v_x1 = (v_W * V(0.92));
            V v_ty = (v_H * V(0.075));
            V v_ms = (v_M * V(0.075));
            V v_acc = v_accentOn({v_sc});
            V v_dim = v_dimOf({v_sc});
            V v_em = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))}), V(1.6)}) * v_out);
            V v_cx = (v_x0 + (v_ms / V(2)));
            V v_cy = (v_ty + (v_ms / V(2)));
            if(V(v_em > V(0))){
                if(V(v_Pm[L"mark"_k] == L"circle"_v)){
                    v_env.invoke(L"circle"_k, {v_cx, v_cy, ((v_ms / V(2)) * v_em), v_acc, V(nullptr), V(1), V(1), V(false)});
                    v_env.invoke(L"circle"_k, {(v_cx + (v_ms * V(0.38))), v_cy, ((v_ms / V(2)) * v_em), V(nullptr), v_sc[L"fg"_k], (v_lw * V(2)), V(1), V(false)});
                }else{
                    if(V(v_Pm[L"mark"_k] == L"sq"_v)){
                        v_R({v_env, (v_cx - ((v_ms / V(2)) * v_em)), (v_cy - ((v_ms / V(2)) * v_em)), (v_ms * v_em), (v_ms * v_em), v_acc, V(1)});
                        v_frame({v_env, (v_cx - (v_ms * V(0.2))), (v_cy - (v_ms * V(0.2))), (v_ms * v_em), (v_ms * v_em), v_sc[L"fg"_k], (v_lw * V(2)), V(1)});
                    }else{
                        v_env.invoke(L"poly"_k, {list({list({(v_cx - ((v_ms / V(2)) * v_em)), (v_cy + ((v_ms / V(2)) * v_em))}), list({v_cx, (v_cy - ((v_ms / V(2)) * v_em))}), list({(v_cx + ((v_ms / V(2)) * v_em)), (v_cy + ((v_ms / V(2)) * v_em))})}), v_acc, V(1), V(false)});
                        v_env.invoke(L"circle"_k, {(v_cx + (v_ms * V(0.34))), (v_cy + (v_ms * V(0.1))), ((v_ms * V(0.3)) * v_em), V(nullptr), v_sc[L"fg"_k], (v_lw * V(2)), V(1), V(false)});
                    }
                }
            }
            V v_e1 = v_inE({v_env, V(0.55), V(0.1)});
            V v_la = (v_inC({v_env, V(0.3), V(0.3)}) * v_out);
            v_R({v_env, (v_x0 + (v_ms * V(1.7))), (v_cy - (v_ms * V(0.22))), ((v_W * V(0.2)) * v_e1), (v_ms * V(0.16)), v_sc[L"fg"_k], (V(0.9) * v_out)});
            v_R({v_env, (v_x0 + (v_ms * V(1.7))), (v_cy + (v_ms * V(0.1))), ((v_W * V(0.12)) * v_e1), (v_ms * V(0.1)), v_dim, v_out});
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                V v_w = ((v_W * (V(0.16) - (v_k * V(0.03)))) * v_e1);
                v_R({v_env, (v_x1 - v_w), (v_ty + (v_ms * (V(0.12) + (v_k * V(0.3))))), v_w, (v_ms * V(0.09)), v_dim, v_out});
            }
            V v_hy = ((v_ty + v_ms) + (v_M * V(0.03)));
            v_Ln({v_env, v_x0, v_hy, (v_x0 + ((v_x1 - v_x0) * v_inE({v_env, V(0.7), V(0.05)}))), v_hy, v_sc[L"fg"_k], (v_lw * V(1.4)), v_out});
            v_label({v_env, (L"REF. "_v + string(v_pad2({v_no})) + L"-"_v + string(string(v_Pm[L"s1"_k]).invoke(L"padStart"_k, {V(3), L"0"_v}))), v_x1, (v_hy + (v_ls * V(1.4))), record({{L"align"_k, L"right"_v}, {L"alpha"_k, v_la}})});
            v_Ln({v_env, v_x0, (v_H * V(0.925)), (v_x0 + ((v_x1 - v_x0) * v_inE({v_env, V(0.7), V(0.2)}))), (v_H * V(0.925)), v_sc[L"sub"_k], v_lw, (V(0.7) * v_out)});
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                v_R({v_env, (((v_W / V(2)) - (v_W * V(0.15))) + ((v_k * v_W) * V(0.105))), (v_H * V(0.945)), ((v_W * V(0.09)) * v_e1), (v_ms * V(0.08)), v_dim, v_out});
            }
            V v_o = record({{L"lead"_k, V(1.32)}, {L"track"_k, V(0.03)}});
            V v_top = (v_hy + (v_ls * V(2.6)));
            V v_bot = (v_H * (v_Pm[L"sign"_k] ? V(0.76) : V(0.88)));
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), ((v_bot - v_top) * V(0.86)), v_o, (v_port ? V(4) : V(3))});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.22))});
            if(v_Pm[L"sign"_k]){
                V v_sw = (v_M * V(0.3));
                V v_sx = (v_x1 - v_sw);
                V v_sy = (v_H * V(0.845));
                V v_es = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.5)) / V(0.7))})});
                V v_pts = list({});
                V v_ph = ((v_cut[L"seed"_k] % V(628)) / V(100));
                for(V v_i = V(0); V(v_i <= V(96)); (v_i++)){
                    verifyBudget();
                    V v_u = (v_i / V(96));
                    V v_k = (V(1) - (v_u * V(0.55)));
                    V v_th = ((v_u * V(34)) + v_ph);
                    v_pts.invoke(L"push"_k, {list({((v_sx + ((v_u * v_sw) * V(0.86))) + (((V(std::cos((v_th).number())) * v_sw) * V(0.04)) * v_k)), (v_sy - ((((((V(std::sin((v_th).number())) * V(0.55)) + (V(std::sin((((v_u * V(9)) + (v_ph * V(2)))).number())) * V(0.45))) + V(0.3)) * v_M) * V(0.036)) * v_k))})});
                }
                v_pts.invoke(L"push"_k, {list({(v_sx + (v_sw * V(0.98))), (v_sy - (v_M * V(0.02)))})});
                if(([&](V t)->V{return bool(t) ? V(v_out > V(0)) : t;})(V(v_es > V(0)))){
                    v_env.invoke(L"polyPartial"_k, {v_pts, v_es, v_acc, maximum({V(2.5), (v_M * V(0.004))}), v_out, V(false)});
                }
                v_Ln({v_env, v_sx, (v_sy + (v_M * V(0.03))), (v_sx + (v_sw * v_inE({v_env, V(0.5), V(0.35)}))), (v_sy + (v_M * V(0.03))), v_sc[L"sub"_k], v_lw, v_out});
                v_label({v_env, L"SIGNED"_v, v_sx, ((v_sy + (v_M * V(0.03))) + (v_ls * V(1.1))), record({{L"alpha"_k, v_la}, {L"size"_k, (v_ls * V(0.85))}})});
            }
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, v_x0}, {L"y"_k, ((v_top + v_bot) / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    v_reg({L"xaSwatchFan"_v, record({
        {L"name"_k, L"色見本帳"_v},
        {L"en"_k, L"Swatch Fan"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args222) mutable -> V {
            V v_n = args222[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args223) mutable -> V {
            V v_rng = args223[0];
            V v_cut = args223[1];
            V v_st = args223[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"nb"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(3), V(3)})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"code"_k, v_rng.invoke(L"int"_k, {V(100), V(999)})}, {L"ang"_k, v_rng.invoke(L"range"_k, {V(9), V(13)})}});
        })},
        {L"render"_k, formula([=](Arguments args224) mutable -> V {
            V v_env = args224[0];
            V item225 = v_base({v_env});
            V v_W = item225[L"W"_k];
            V v_H = item225[L"H"_k];
            V v_sc = item225[L"sc"_k];
            V v_cut = item225[L"cut"_k];
            V v_Pm = item225[L"Pm"_k];
            V v_M = item225[L"M"_k];
            V v_port = item225[L"port"_k];
            V v_txt = item225[L"txt"_k];
            V v_out = item225[L"out"_k];
            V v_lw = item225[L"lw"_k];
            V v_ls = item225[L"ls"_k];
            V v_no = item225[L"no"_k];
            V v_ch = (v_port ? minimum({(v_H * V(0.68)), ((v_W * V(0.66)) * V(1.75))}) : (v_H * V(0.82)));
            V v_cw = (v_port ? (v_W * V(0.66)) : minimum({(v_W * V(0.4)), (v_ch * V(0.66))}));
            V v_d = v_Pm[L"dir"_k];
            V v_cx = ((v_W / V(2)) + ((v_d * v_W) * (v_port ? V(0.05) : V(0.09))));
            V v_x0 = (v_cx - (v_cw / V(2)));
            V v_y0 = ((v_H - v_ch) / V(2));
            V v_px = v_cx;
            V v_py = ((v_y0 + v_ch) - (v_cw * V(0.13)));
            V v_r = (v_cw * V(0.05));
            V v_paper = v_paperOf({v_sc});
            V v_ink = v_onCol({v_sc, v_paper});
            V v_fieldH = (v_ch * V(0.68));
            V v_ok = formula([=](Arguments args226) mutable -> V {
                V v_c = args226[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_paper}) >= V(1.35)) : t;})(v_c);
            });
            V v_cols = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k], v_sc[L"sub"_k], root[L"mix"_k]({v_paper, v_ink, V(0.6)})}).invoke(L"filter"_k, {v_ok});
            V v_field = ([&](V t)->V{return bool(t) ? t : root[L"mix"_k]({v_paper, v_ink, V(0.8)});})(v_cols[V(0)]);
            V v_fon = v_onCol({v_sc, v_field});
            V v_e = v_inE({v_env, V(0.45)});
            V v_a = (v_e * v_out);
            V v_ef = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.15)) / V(0.6))}), V(1.2)});
            V v_chip = formula([=](Arguments args227) mutable -> V {
                V v_col = args227[0];
                V v_top = args227[1];
                v_env.invoke(L"rrect"_k, {v_x0, (v_y0 + (((V(1) - v_e) * v_M) * V(0.05))), v_cw, v_ch, v_r, v_paper, v_a, V(false)});
                v_env.invoke(L"rrect"_k, {(v_x0 + (v_cw * V(0.05))), ((v_y0 + (v_cw * V(0.05))) + (((V(1) - v_e) * v_M) * V(0.05))), (v_cw * V(0.9)), v_fieldH, (v_r * V(0.5)), v_col, v_a, V(false)});
                if(v_top){
                    V v_la = (v_inC({v_env, V(0.3), V(0.3)}) * v_out);
                    V v_ly = ((v_y0 + (v_cw * V(0.05))) + v_fieldH);
                    v_label({v_env, (L"JZ "_v + string(v_Pm[L"code"_k]) + L" C"_v), (v_x0 + (v_cw * V(0.07))), (v_ly + (((v_py - (v_r * V(2))) - v_ly) * V(0.34))), record({{L"color"_k, v_ink}, {L"alpha"_k, v_la}, {L"size"_k, minimum({(v_ls * V(1.3)), (v_cw * V(0.07))})}})});
                    v_label({v_env, v_short({([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k]), V(14)}), (v_x0 + (v_cw * V(0.07))), (v_ly + (((v_py - (v_r * V(2))) - v_ly) * V(0.72))), record({{L"font"_k, v_bodyF({v_env})}, {L"color"_k, root[L"mix"_k]({v_paper, v_ink, V(0.55)})}, {L"alpha"_k, v_la}, {L"size"_k, minimum({v_ls, (v_cw * V(0.055))})}, {L"track"_k, V(0.04)}})});
                }
                v_env.invoke(L"circle"_k, {v_px, v_py, v_r, v_sc[L"bg"_k], V(nullptr), V(1), v_a, V(false)});
                v_env.invoke(L"circle"_k, {v_px, v_py, (v_r * V(1.5)), V(nullptr), root[L"mix"_k]({v_paper, v_ink, V(0.5)}), (v_lw * V(1.5)), v_a, V(false)});
                return {};
            });
            if(V(v_a > V(0))){
                for(V v_k = v_Pm[L"nb"_k]; V(v_k >= V(1)); (v_k--)){
                    verifyBudget();
                    v_tilted({v_env, v_px, v_py, ((((-v_d) * v_k) * v_Pm[L"ang"_k]) * v_ef), formula([=](Arguments ) mutable -> V {
                        return v_chip({([&](V t)->V{return bool(t) ? t : v_field;})(v_cols[(v_k % maximum({V(1), v_cols[L"length"_k]}))]), V(false)});
                    })});
                }
            }
            if(V(v_a > V(0))){
                v_chip({v_field, V(true)});
            }
            V v_o = record({{L"lead"_k, V(1.18)}, {L"track"_k, V(0.02)}});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_cw * V(0.8)), (v_fieldH * V(0.8)), v_o, V(5)});
            V v_size = minimum({v_f[L"size"_k], (v_cw * V(0.42))});
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, ((v_y0 + (v_cw * V(0.05))) + (v_fieldH / V(2)))}, {L"color"_k, v_fon}}), v_o})});
        })}
    })});
}
}
