// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_layB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_layB(V root){
    V v_isLatinT = formula([=](Arguments args1) mutable -> V {
        V v_t = args1[0];
        return root[L"isLatinText"_k]({v_t});
    });
    V v_E = root[L"E"_k];
    V v_P = L"x2layB"_v;
    V v_reg = formula([=](Arguments args2) mutable -> V {
        V v_key = args2[0];
        V v_def = args2[1];
        return root[L"register"_k]({L"layout"_v, v_key, v_def, v_P});
    });
    V v_TAU = root[L"TAU"_k];
    V v_DEG = root[L"DEG"_k];
    V v_slotsOf = formula([=](Arguments args3) mutable -> V {
        V v_t = args3[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s　]+", L"g"), L" "_v})});
    });
    V v_isSp = formula([=](Arguments args4) mutable -> V {
        V v_c = args4[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
    });
    V v_closeP = formula([=](Arguments args5) mutable -> V {
        V v_ch = args5[0];
        return ([&](V t)->V{return bool(t) ? V(!L"「『（(［【〈《“‘"_v.invoke(L"includes"_k, {v_ch})) : t;})(root[L"isPunct"_k]({v_ch}));
    });
    V v_cellsOf = formula([=](Arguments args6) mutable -> V {
        V v_t = args6[0];
        V v_o = list({});
        V sourceentry7 = v_slotsOf({v_t});
        for(V entry7 : sourceentry7.each()){
            verifyBudget();
            V v_ch = entry7;
            V v_l = v_o[(v_o[L"length"_k] - V(1))];
            if(([&](V t)->V{return bool(t) ? V(flatten({v_l})[L"length"_k] < V(2)) : t;})(([&](V t)->V{return bool(t) ? v_closeP({v_ch}) : t;})(([&](V t)->V{return bool(t) ? V(!v_isSp({v_l})) : t;})(v_l)))){
                (v_o.at((v_o[L"length"_k] - V(1))) += v_ch);
            }else{
                v_o.invoke(L"push"_k, {v_ch});
            }
        }
        return v_o;
    });
    V v_chunk = formula([=](Arguments args8) mutable -> V {
        V v_a = args8[0];
        V v_per = args8[1];
        V v_o = list({});
        for(V v_i = V(0); V(v_i < v_a[L"length"_k]); (v_i += v_per)){
            verifyBudget();
            v_o.invoke(L"push"_k, {v_a.invoke(L"slice"_k, {v_i, (v_i + v_per)})});
        }
        return v_o;
    });
    V v_padRows = formula([=](Arguments args9) mutable -> V {
        V v_rows = args9[0];
        V v_per = maximum(flatten({list({V(1)}), v_rows.invoke(L"map"_k, {formula([&](Arguments args10) mutable -> V {
            V v_r = args10[0];
            return v_r[L"length"_k];
        })})}).items());
        return record({{L"per"_k, v_per}, {L"rows"_k, v_rows[L"length"_k]}, {L"flat"_k, v_rows.invoke(L"flatMap"_k, {formula([&](Arguments args11) mutable -> V {
            V v_r = args11[0];
            return v_r.invoke(L"concat"_k, {array((v_per - v_r[L"length"_k])).invoke(L"fill"_k, {L" "_v})});
        })})}});
    });
    V v_fontsOf = formula([=](Arguments args12) mutable -> V {
        V v_st = args12[0];
        V v_roles = args12[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_monoF = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_inE = formula([=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        V v_d = fallback(args14[1], V(0.35));
        V v_delay = fallback(args14[2], V(0));
        return v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_inC = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        V v_d = fallback(args15[1], V(0.35));
        V v_delay = fallback(args15[2], V(0));
        return v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_outK = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_hair = formula([=](Arguments args17) mutable -> V {
        V v_env = args17[0];
        return maximum({V(1), (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.0016))});
    });
    V v_U = root[L"unionBB"_k];
    V v_splitL = formula([=](Arguments args18) mutable -> V {
        V v_t = args18[0];
        V v_per = args18[1];
        V v_ls = root[L"splitLines"_k]({string(v_t), maximum({V(1), v_per})}).invoke(L"split"_k, {L"\n"_v});
        V v_out = list({});
        V sourceentry19 = v_ls;
        for(V entry19 : sourceentry19.each()){
            verifyBudget();
            V v_l = entry19;
            if(([&](V t)->V{return bool(t) ? flatten({v_l}).invoke(L"every"_k, {formula([&](Arguments args20) mutable -> V {
                V v_c = args20[0];
                return ([&](V t)->V{return bool(t) ? t : V(v_c == L" "_v);})(root[L"isPunct"_k]({v_c}));
            })}) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_l);
            }else{
                v_out.invoke(L"push"_k, {v_l});
            }
        }
        return v_out.invoke(L"join"_k, {L"\n"_v});
    });
    V v_linesOf = formula([=](Arguments args21) mutable -> V {
        V v_t = args21[0];
        V v_L = args21[1];
        V v_s = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k);
        V v_n = flatten({v_s})[L"length"_k];
        return (V(v_L <= V(1)) ? v_s : v_splitL({v_s, V(std::ceil(((v_n / v_L)).number()))}));
    });
    V v_rowCells = formula([=](Arguments args22) mutable -> V {
        V v_txt = args22[0];
        V v_RN = args22[1];
        V v_all = v_cellsOf({v_txt});
        if(([&](V t)->V{return bool(t) ? v_all.invoke(L"includes"_k, {L" "_v}) : t;})(v_isLatinT({v_txt}))){
            return v_linesOf({v_txt.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}), v_RN}).invoke(L"split"_k, {L"\n"_v}).invoke(L"map"_k, {v_cellsOf});
        }
        return v_chunk({v_all, V(std::ceil(((v_all[L"length"_k] / maximum({V(1), minimum({v_RN, v_all[L"length"_k]})}))).number()))});
    });
    V v_fitBox = formula([=](Arguments args23) mutable -> V {
        V v_text = args23[0];
        V v_font = args23[1];
        V v_bw = args23[2];
        V v_bh = args23[3];
        V v_o = fallback(args23[4], record());
        V v_maxL = fallback(args23[5], V(4));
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
    V v_mainLines = formula([=](Arguments args24) mutable -> V {
        V v_text = args24[0];
        V v_W = args24[1];
        V v_H = args24[2];
        V v_perL = fallback(args24[3], V(11));
        V v_perP = fallback(args24[4], V(5));
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        V v_n = root[L"glyphCount"_k]({v_t});
        V v_per = (V(v_W < v_H) ? v_perP : v_perL);
        return (V(v_n <= v_per) ? v_t : v_splitL({v_t, V(std::ceil(((v_n / V(std::ceil(((v_n / v_per)).number())))).number()))}));
    });
    V v_onCol = formula([=](Arguments args25) mutable -> V {
        V v_sc = args25[0];
        V v_fill = args25[1];
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry26 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"sub"_k]});
        for(V entry26 : sourceentry26.each()){
            verifyBudget();
            V v_c = entry26;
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
    V v_plateCol = formula([=](Arguments args27) mutable -> V {
        V v_sc = args27[0];
        V v_pref = args27[1];
        V sourceentry28 = v_pref;
        for(V entry28 : sourceentry28.each()){
            verifyBudget();
            V v_c = entry28;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.7)) : t;})(v_c)){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_pickPlate = formula([=](Arguments args29) mutable -> V {
        V v_sc = args29[0];
        V v_k = args29[1];
        return v_plateCol({v_sc, (V(v_k == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}) : (V(v_k == L"accent2"_v) ? list({v_sc[L"accent2"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}) : (V(v_k == L"ink"_v) ? list({v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}) : list({v_sc[L"fg"_k], v_sc[L"ink"_k]}))))});
    });
    V v_accentOn = formula([=](Arguments args30) mutable -> V {
        V v_sc = args30[0];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(2)) ? v_sc[L"accent"_k] : (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_sc[L"bg"_k]}) >= V(2)) : t;})(v_sc[L"accent2"_k]) ? v_sc[L"accent2"_k] : v_sc[L"fg"_k]));
    });
    V v_dimOf = formula([=](Arguments args31) mutable -> V {
        V v_sc = args31[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.17)});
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
        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_o[L"font"_k])}, {L"size"_k, ([&](V t)->V{return bool(t) ? t : v_lsz({v_env});})(v_o[L"size"_k])}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"left"_v;})(v_o[L"align"_k])}, {L"track"_k, ([&](V t)->V{return t.present() ? t : V(0.1);})(v_o[L"track"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"sub"_k];})(v_o[L"color"_k])}, {L"alpha"_k, ([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k])}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"rot"_k])}, {L"ghost"_k, V(false)}})});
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
    V v_poly = formula([=](Arguments args36) mutable -> V {
        V v_env = args36[0];
        V v_pts = args36[1];
        V v_c = args36[2];
        V v_a = fallback(args36[3], V(1));
        if(V(v_a > V(0.003))){
            v_env.invoke(L"poly"_k, {v_pts, v_c, v_a, V(false)});
        }
        return {};
    });
    V v_disc = formula([=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_cx = args37[1];
        V v_cy = args37[2];
        V v_r = args37[3];
        V v_c = args37[4];
        V v_a = fallback(args37[5], V(1));
        if(([&](V t)->V{return bool(t) ? V(v_r > V(0)) : t;})(V(v_a > V(0.003)))){
            v_env.invoke(L"circle"_k, {v_cx, v_cy, v_r, v_c, V(nullptr), V(0), v_a, V(false)});
        }
        return {};
    });
    V v_ringS = formula([=](Arguments args38) mutable -> V {
        V v_env = args38[0];
        V v_cx = args38[1];
        V v_cy = args38[2];
        V v_r = args38[3];
        V v_c = args38[4];
        V v_lw = args38[5];
        V v_a = fallback(args38[6], V(1));
        if(([&](V t)->V{return bool(t) ? V(v_r > V(0)) : t;})(V(v_a > V(0.003)))){
            v_env.invoke(L"circle"_k, {v_cx, v_cy, v_r, V(nullptr), v_c, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v_loop = formula([=](Arguments args39) mutable -> V {
        V v_env = args39[0];
        V v_pts = args39[1];
        V v_c = args39[2];
        V v_lw = args39[3];
        V v_a = fallback(args39[4], V(1));
        if(([&](V t)->V{return bool(t) ? V(v_pts[L"length"_k] > V(2)) : t;})(V(v_a > V(0.003)))){
            v_env.invoke(L"line"_k, {flatten({v_pts, list({v_pts[V(0)]}), list({v_pts[V(1)]})}), v_c, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v_mainOnly = formula([=](Arguments args40) mutable -> V {
        V v_env = args40[0];
        V v_fn = args40[1];
        if(V(v_env[L"pass"_k] != L"main"_v)){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        {OnExit cleanup41{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({v_ctx});
        }}
        return {};
    });
    V v_pathPoly = formula([=](Arguments args42) mutable -> V {
        V v_ctx = args42[0];
        V v_pts = args42[1];
        v_pts.invoke(L"forEach"_k, {formula([&](Arguments args43) mutable -> V {
            V v_p = args43[0];
            V v_i = args43[1];
            return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
        })});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    V v_pathCirc = formula([=](Arguments args44) mutable -> V {
        V v_ctx = args44[0];
        V v_cx = args44[1];
        V v_cy = args44[2];
        V v_r = args44[3];
        v_ctx.invoke(L"moveTo"_k, {(v_cx + v_r), v_cy});
        v_ctx.invoke(L"arc"_k, {v_cx, v_cy, maximum({V(0.01), v_r}), V(0), v_TAU});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    V v_clipped = formula([=](Arguments args45) mutable -> V {
        V v_env = args45[0];
        V v_pathFn = args45[1];
        V v_fn = args45[2];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"beginPath"_k);
        v_pathFn({v_ctx});
        v_ctx.invoke(L"clip"_k);
        V v_r;
        {OnExit cleanup46{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            (v_r = v_fn({}));
        }}
        return v_r;
    });
    V v_clippedOut = formula([=](Arguments args47) mutable -> V {
        V v_env = args47[0];
        V v_pathFn = args47[1];
        V v_fn = args47[2];
        V v_ctx = v_env[L"ctx"_k];
        V v_W = v_env[L"W"_k];
        V v_H = v_env[L"H"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"rect"_k, {((-v_W) * V(3)), ((-v_H) * V(3)), (v_W * V(7)), (v_H * V(7))});
        v_pathFn({v_ctx});
        v_ctx.invoke(L"clip"_k, {L"evenodd"_v});
        V v_r;
        {OnExit cleanup48{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            (v_r = v_fn({}));
        }}
        return v_r;
    });
    V v_sector = formula([=](Arguments args49) mutable -> V {
        V v_env = args49[0];
        V v_cx = args49[1];
        V v_cy = args49[2];
        V v_r0 = args49[3];
        V v_r1 = args49[4];
        V v_a0 = args49[5];
        V v_a1 = args49[6];
        V v_c = args49[7];
        V v_a = fallback(args49[8], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_r1 <= V(0));})(([&](V t)->V{return bool(t) ? t : V((v_a1 - v_a0) < V(0.01));})(V(v_a <= V(0.003))))){
            return V{};
        }
        v_mainOnly({v_env, formula([=](Arguments args50) mutable -> V {
            V v_ctx = args50[0];
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"fillStyle"_k) = v_c);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r1, (v_a0 * v_DEG), (v_a1 * v_DEG)});
            if(V(v_r0 > V(0))){
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r0, (v_a1 * v_DEG), (v_a0 * v_DEG), V(true)});
            }else{
                v_ctx.invoke(L"lineTo"_k, {v_cx, v_cy});
            }
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            return {};
        })});
        return {};
    });
    V v_arcS = formula([=](Arguments args51) mutable -> V {
        V v_env = args51[0];
        V v_cx = args51[1];
        V v_cy = args51[2];
        V v_r = args51[3];
        V v_a0 = args51[4];
        V v_a1 = args51[5];
        V v_c = args51[6];
        V v_lw = args51[7];
        V v_a = fallback(args51[8], V(1));
        if(([&](V t)->V{return bool(t) ? V((v_a1 - v_a0) > V(0.01)) : t;})(V(v_a > V(0.003)))){
            v_env.invoke(L"arc"_k, {v_cx, v_cy, v_r, v_a0, v_a1, v_c, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v_mkBB = formula([=](Arguments args52) mutable -> V {
        V v_x0 = args52[0];
        V v_y0 = args52[1];
        V v_x1 = args52[2];
        V v_y1 = args52[3];
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"boxes"_k, list({})}});
    });
    V v_ptsBB = formula([=](Arguments args53) mutable -> V {
        V v_pts = args53[0];
        V v_x0 = V(1000000000);
        V v_y0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y1 = (-V(1000000000));
        V sourceentry54 = v_pts;
        for(V entry54 : sourceentry54.each()){
            verifyBudget();
            V v_p = entry54;
            (v_x0 = minimum({v_x0, v_p[V(0)]}));
            (v_x1 = maximum({v_x1, v_p[V(0)]}));
            (v_y0 = minimum({v_y0, v_p[V(1)]}));
            (v_y1 = maximum({v_y1, v_p[V(1)]}));
        }
        return v_mkBB({v_x0, v_y0, v_x1, v_y1});
    });
    V v_xfPt = formula([=](Arguments args55) mutable -> V {
        V v_m = args55[0];
        V v_x = args55[1];
        V v_y = args55[2];
        return list({(((v_m[V(0)] * v_x) + (v_m[V(2)] * v_y)) + v_m[V(4)]), (((v_m[V(1)] * v_x) + (v_m[V(3)] * v_y)) + v_m[V(5)])});
    });
    V v_withXf = formula([=](Arguments args56) mutable -> V {
        V v_env = args56[0];
        V v_m = args56[1];
        V v_fn = args56[2];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"transform"_k, {v_m[V(0)], v_m[V(1)], v_m[V(2)], v_m[V(3)], v_m[V(4)], v_m[V(5)]});
        V v_r;
        {OnExit cleanup57{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            (v_r = v_fn({}));
        }}
        return (v_r ? v_ptsBB({list({v_xfPt({v_m, v_r[L"x0"_k], v_r[L"y0"_k]}), v_xfPt({v_m, v_r[L"x1"_k], v_r[L"y0"_k]}), v_xfPt({v_m, v_r[L"x1"_k], v_r[L"y1"_k]}), v_xfPt({v_m, v_r[L"x0"_k], v_r[L"y1"_k]})})}) : v_r);
    });
    V v_rotM = formula([=](Arguments args58) mutable -> V {
        V v_cx = args58[0];
        V v_cy = args58[1];
        V v_deg = args58[2];
        V v_c = V(std::cos(((v_deg * v_DEG)).number()));
        V v_s = V(std::sin(((v_deg * v_DEG)).number()));
        return list({v_c, v_s, (-v_s), v_c, ((v_cx - (v_c * v_cx)) + (v_s * v_cy)), ((v_cy - (v_s * v_cx)) - (v_c * v_cy))});
    });
    V v_rectPts = formula([=](Arguments args59) mutable -> V {
        V v_cx = args59[0];
        V v_cy = args59[1];
        V v_w = args59[2];
        V v_h = args59[3];
        V v_deg = fallback(args59[4], V(0));
        V v_m = v_rotM({v_cx, v_cy, v_deg});
        return list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})}).invoke(L"map"_k, {formula([&](Arguments args60) mutable -> V {
            V v_k = args60[0];
            return v_xfPt({v_m, (v_cx + ((v_k[V(0)] * v_w) / V(2))), (v_cy + ((v_k[V(1)] * v_h) / V(2)))});
        })});
    });
    V v_ngon = formula([=](Arguments args61) mutable -> V {
        V v_cx = args61[0];
        V v_cy = args61[1];
        V v_rx = args61[2];
        V v_ry = args61[3];
        V v_n = args61[4];
        V v_deg = fallback(args61[5], (-V(90)));
        V v_o = list({});
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_a = ((v_deg + ((v_i * V(360)) / v_n)) * v_DEG);
            v_o.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_rx)), (v_cy + (V(std::sin((v_a).number())) * v_ry))})});
        }
        return v_o;
    });
    V v_base = formula([=](Arguments args62) mutable -> V {
        V v_env = args62[0];
        V v_cut = v_env[L"cut"_k];
        return record({{L"W"_k, v_env[L"W"_k]}, {L"H"_k, v_env[L"H"_k]}, {L"sc"_k, v_env[L"sc"_k]}, {L"cut"_k, v_cut}, {L"Pm"_k, ([&](V t)->V{return bool(t) ? t : record();})(v_cut[L"params"_k])}, {L"lt"_k, v_env[L"lt"_k]}, {L"M"_k, minimum({v_env[L"W"_k], v_env[L"H"_k]})}, {L"port"_k, V(v_env[L"W"_k] < v_env[L"H"_k])}, {L"txt"_k, string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k])).invoke(L"trim"_k)}, {L"out"_k, v_outK({v_env})}, {L"lw"_k, v_hair({v_env})}, {L"ls"_k, v_lsz({v_env})}, {L"no"_k, ((v_cut[L"line"_k] | V(0)) + V(1))}});
    });
    V v_stg = formula([=](Arguments args63) mutable -> V {
        V v_env = args63[0];
        V v_i = args63[1];
        V v_step = fallback(args63[2], V(0.05));
        V v_d = fallback(args63[3], V(0.4));
        return v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * v_step)) / v_d)})});
    });
    v_reg({L"xbHalfDisc"_v, record({
        {L"name"_k, L"半円またぎ"_v},
        {L"en"_k, L"Half Disc"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.2)},
        {L"treat"_k, L"safe"_v},
        {L"emph"_k, V(1.2)},
        {L"fits"_k, formula([=](Arguments args64) mutable -> V {
            V v_n = args64[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args65) mutable -> V {
            V v_rng = args65[0];
            V v_cut = args65[1];
            V v_st = args65[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"b"_v, L"b"_v, L"t"_v, L"l"_v, L"r"_v})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"fg"_v})})}, {L"off"_k, v_rng.invoke(L"range"_k, {(-V(0.1)), V(0.1)})}, {L"ring"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V item67 = v_base({v_env});
            V v_W = item67[L"W"_k];
            V v_H = item67[L"H"_k];
            V v_sc = item67[L"sc"_k];
            V v_Pm = item67[L"Pm"_k];
            V v_M = item67[L"M"_k];
            V v_txt = item67[L"txt"_k];
            V v_out = item67[L"out"_k];
            V v_lw = item67[L"lw"_k];
            V v_lead = V(1.2);
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.5)), record({{L"lead"_k, v_lead}, {L"track"_k, V(0.02)}}), V(4)});
            V v_mt = v_fb[L"text"_k];
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.32))});
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_pon = v_onCol({v_sc, v_plate});
            V v_q = (v_inE({v_env, V(0.6)}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            V v_R0 = maximum({(v_W * V(0.42)), (v_H * V(0.45))});
            V v_horiz = ([&](V t)->V{return bool(t) ? t : V(v_Pm[L"side"_k] == L"t"_v);})(V(v_Pm[L"side"_k] == L"b"_v));
            V v_sg = (([&](V t)->V{return bool(t) ? t : V(v_Pm[L"side"_k] == L"r"_v);})(V(v_Pm[L"side"_k] == L"b"_v)) ? V(1) : (-V(1)));
            V v_cx = (v_horiz ? ((v_W / V(2)) + (v_Pm[L"off"_k] * v_W)) : ((v_W / V(2)) + ((v_sg * v_R0) * V(0.97))));
            V v_cy = (v_horiz ? ((v_H / V(2)) + ((v_sg * v_R0) * V(0.97))) : ((v_H / V(2)) + (v_Pm[L"off"_k] * v_H)));
            V v_r = (v_R0 * v_q);
            v_disc({v_env, v_cx, v_cy, v_r, v_plate, V(1)});
            if(v_Pm[L"ring"_k]){
                v_ringS({v_env, v_cx, v_cy, (v_R0 * (V(0.6) + (V(0.5) * v_q))), v_sc[L"sub"_k], (v_lw * V(1.5)), ((V(0.6) * v_out) * v_q)});
                v_ringS({v_env, v_cx, v_cy, (v_R0 * (V(0.5) + (V(0.72) * v_q))), v_sc[L"sub"_k], v_lw, ((V(0.35) * v_out) * v_q)});
            }
            V v_mk = formula([=](Arguments args68) mutable -> V {
                V v_color = args68[0];
                return record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, v_lead}, {L"track"_k, V(0.02)}, {L"color"_k, v_color}});
            });
            V v_bb = v_clippedOut({v_env, formula([=](Arguments args69) mutable -> V {
                V v_c = args69[0];
                return v_pathCirc({v_c, v_cx, v_cy, v_r});
            }), formula([=](Arguments ) mutable -> V {
                return root[L"mainDraw"_k]({v_env, v_mk({v_sc[L"fg"_k]})});
            })});
            if(V(v_r > V(1))){
                (v_bb = v_U({v_bb, v_clipped({v_env, formula([=](Arguments args71) mutable -> V {
                    V v_c = args71[0];
                    return v_pathCirc({v_c, v_cx, v_cy, v_r});
                }), formula([=](Arguments ) mutable -> V {
                    return root[L"mainDraw"_k]({v_env, v_mk({v_pon})});
                })})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbDiagSplit"_v, record({
        {L"name"_k, L"斜め二色"_v},
        {L"en"_k, L"Diagonal Split"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.2)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args73) mutable -> V {
            V v_n = args73[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args74) mutable -> V {
            V v_rng = args74[0];
            V v_cut = args74[1];
            V v_st = args74[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({(-V(34)), (-V(22)), V(22), V(34), V(58), (-V(58))})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"fg"_v})})}, {L"line"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}});
        })},
        {L"render"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V item76 = v_base({v_env});
            V v_W = item76[L"W"_k];
            V v_H = item76[L"H"_k];
            V v_sc = item76[L"sc"_k];
            V v_Pm = item76[L"Pm"_k];
            V v_M = item76[L"M"_k];
            V v_txt = item76[L"txt"_k];
            V v_out = item76[L"out"_k];
            V v_lw = item76[L"lw"_k];
            V v_lead = V(1.2);
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.5)), record({{L"lead"_k, v_lead}, {L"track"_k, V(0.02)}}), V(4)});
            V v_mt = v_fb[L"text"_k];
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.32))});
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_pon = v_onCol({v_sc, v_plate});
            V v_q = (v_inE({v_env, V(0.55)}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            V v_a = (v_Pm[L"ang"_k] * v_DEG);
            V v_dx = V(std::cos((v_a).number()));
            V v_dy = V(std::sin((v_a).number()));
            V v_nx = ((-v_dy) * v_Pm[L"side"_k]);
            V v_ny = (v_dx * v_Pm[L"side"_k]);
            V v_L = V(std::hypot((v_W).number(), (v_H).number()));
            V v_o = (((V(1) - v_q) * v_L) * V(0.8));
            V v_c0 = list({((v_W / V(2)) + (v_nx * v_o)), ((v_H / V(2)) + (v_ny * v_o))});
            V v_pts = list({list({(v_c0[V(0)] - (v_dx * v_L)), (v_c0[V(1)] - (v_dy * v_L))}), list({(v_c0[V(0)] + (v_dx * v_L)), (v_c0[V(1)] + (v_dy * v_L))}), list({((v_c0[V(0)] + (v_dx * v_L)) + ((v_nx * v_L) * V(2))), ((v_c0[V(1)] + (v_dy * v_L)) + ((v_ny * v_L) * V(2)))}), list({((v_c0[V(0)] - (v_dx * v_L)) + ((v_nx * v_L) * V(2))), ((v_c0[V(1)] - (v_dy * v_L)) + ((v_ny * v_L) * V(2)))})});
            if(V(v_q > V(0.001))){
                v_poly({v_env, v_pts, v_plate, V(1)});
            }
            if(v_Pm[L"line"_k]){
                V v_g = (v_M * V(0.028));
                V v_e = (v_inE({v_env, V(0.6), V(0.15)}) * v_out);
                v_Ln({v_env, (((v_W / V(2)) - (v_nx * v_g)) - ((v_dx * v_L) * v_e)), (((v_H / V(2)) - (v_ny * v_g)) - ((v_dy * v_L) * v_e)), (((v_W / V(2)) - (v_nx * v_g)) + ((v_dx * v_L) * v_e)), (((v_H / V(2)) - (v_ny * v_g)) + ((v_dy * v_L) * v_e)), v_accentOn({v_sc}), (v_lw * V(2.5)), v_out});
            }
            V v_mk = formula([=](Arguments args77) mutable -> V {
                V v_color = args77[0];
                return record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, v_lead}, {L"track"_k, V(0.02)}, {L"color"_k, v_color}});
            });
            V v_bb = v_clippedOut({v_env, formula([=](Arguments args78) mutable -> V {
                V v_c = args78[0];
                return v_pathPoly({v_c, v_pts});
            }), formula([=](Arguments ) mutable -> V {
                return root[L"mainDraw"_k]({v_env, v_mk({v_sc[L"fg"_k]})});
            })});
            if(V(v_q > V(0.001))){
                (v_bb = v_U({v_bb, v_clipped({v_env, formula([=](Arguments args80) mutable -> V {
                    V v_c = args80[0];
                    return v_pathPoly({v_c, v_pts});
                }), formula([=](Arguments ) mutable -> V {
                    return root[L"mainDraw"_k]({v_env, v_mk({v_pon})});
                })})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbChevronChain"_v, record({
        {L"name"_k, L"矢印つなぎ"_v},
        {L"en"_k, L"Chevron Chain"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args82) mutable -> V {
            V v_n = args82[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args83) mutable -> V {
            V v_rng = args83[0];
            V v_cut = args83[1];
            V v_st = args83[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"swap"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"second"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"fg"_v, L"accent2"_v})})}, {L"tail"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V item85 = v_base({v_env});
            V v_W = item85[L"W"_k];
            V v_H = item85[L"H"_k];
            V v_sc = item85[L"sc"_k];
            V v_Pm = item85[L"Pm"_k];
            V v_M = item85[L"M"_k];
            V v_port = item85[L"port"_k];
            V v_txt = item85[L"txt"_k];
            V v_out = item85[L"out"_k];
            V v_lw = item85[L"lw"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_rowMode = ([&](V t)->V{return bool(t) ? t : V(v_n > V(6));})(v_port);
            V v_K0 = (v_port ? minimum({V(4), V(std::ceil(((v_n / V(4))).number()))}) : (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(10)) ? V(2) : V(3))));
            V v_segs = v_linesOf({v_txt, v_K0}).invoke(L"split"_k, {L"\n"_v});
            V v_K = v_segs[L"length"_k];
            V v_cA = v_pickPlate({v_sc, L"ink"_v});
            V v_cB = v_pickPlate({v_sc, v_Pm[L"second"_k]});
            V v_cols = (v_Pm[L"swap"_k] ? list({v_cB, v_cA}) : list({v_cA, v_cB}));
            V v_hh;
            V v_t;
            V v_ws;
            V v_size;
            V v_gap = (v_M * V(0.014));
            V v_wsI = V(nullptr);
            V v_fit = formula([=](Arguments args86) mutable -> V {
                V v_w = args86[0];
                V v_h = args86[1];
                return minimum(flatten({v_segs.invoke(L"map"_k, {formula([&](Arguments args87) mutable -> V {
                    V v_s = args87[0];
                    return root[L"fitSize"_k]({v_s, v_Pm[L"font"_k], v_w, v_h, record({{L"track"_k, V(0.03)}})});
                })})}).items());
            });
            if(v_rowMode){
                (v_hh = minimum({(((v_H * V(0.66)) / v_K) - v_gap), (v_M * (V(v_K == V(1)) ? V(0.34) : V(0.26)))}));
                (v_t = (v_hh * V(0.4)));
                (v_size = v_fit({(((v_W * V(0.84)) - (V(2) * v_t)) - (v_hh * V(0.15))), (v_hh * V(0.6))}));
                V v_h2 = maximum({(v_size * V(1.7)), (v_hh * V(0.5))});
                if(V(v_h2 < v_hh)){
                    (v_hh = v_h2);
                    (v_t = (v_hh * V(0.4)));
                }
                (v_wsI = v_segs.invoke(L"map"_k, {formula([&](Arguments args88) mutable -> V {
                    V v_s = args88[0];
                    return maximum({(v_W * V(0.34)), ((root[L"measure"_k]({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.03)}})})[L"w"_k] + (V(2) * v_t)) + (v_hh * V(0.3)))});
                })}));
            }else{
                (v_hh = (v_M * V(0.34)));
                (v_t = (v_hh * V(0.42)));
                for(V v_k = V(0); V(v_k < V(2)); (v_k++)){
                    verifyBudget();
                    (v_ws = (((v_W * V(0.9)) + ((v_K - V(1)) * (v_t - v_gap))) / v_K));
                    (v_size = v_fit({((v_ws - (V(2) * v_t)) - (v_hh * V(0.12))), (v_hh * V(0.6))}));
                    (v_hh = root[L"clamp"_k]({(v_size * V(1.8)), (v_M * V(0.13)), (v_M * V(0.34))}));
                    (v_t = (v_hh * V(0.42)));
                }
                (v_ws = (((v_W * V(0.9)) + ((v_K - V(1)) * (v_t - v_gap))) / v_K));
            }
            V v_chev = formula([=](Arguments args89) mutable -> V {
                V v_x0 = args89[0];
                V v_yc = args89[1];
                V v_w = args89[2];
                return list({list({v_x0, (v_yc - (v_hh / V(2)))}), list({((v_x0 + v_w) - v_t), (v_yc - (v_hh / V(2)))}), list({(v_x0 + v_w), v_yc}), list({((v_x0 + v_w) - v_t), (v_yc + (v_hh / V(2)))}), list({v_x0, (v_yc + (v_hh / V(2)))}), list({(v_x0 + v_t), v_yc})});
            });
            V v_stepX = (v_rowMode ? minimum({(v_W * V(0.05)), (((v_W * V(0.92)) - maximum(flatten({v_wsI}).items())) / maximum({V(1), (v_K - V(1))}))}) : V(0));
            V v_bb = V(nullptr);
            V v_xe = V(0);
            V v_ye = (v_H / V(2));
            for(V v_i = V(0); V(v_i < v_K); (v_i++)){
                verifyBudget();
                V v_e = v_stg({v_env, v_i, V(0.08), V(0.45)});
                V v_dx = (((-(V(1) - v_e)) * v_W) * V(0.45));
                V v_w = (v_rowMode ? v_wsI[v_i] : v_ws);
                V v_x0 = (v_rowMode ? (((v_W - v_w) / V(2)) + ((v_i - ((v_K - V(1)) / V(2))) * v_stepX)) : ((v_W * V(0.05)) + (v_i * ((v_ws - v_t) + v_gap))));
                V v_yc = (v_rowMode ? ((v_H / V(2)) + ((v_i - ((v_K - V(1)) / V(2))) * (v_hh + v_gap))) : (v_H / V(2)));
                V v_col = v_cols[(v_i % V(2))];
                v_poly({v_env, v_chev({(v_x0 + v_dx), v_yc, v_w}), v_col, (v_out * root[L"clamp"_k]({(v_e * V(3))}))});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_segs[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_x0 + (v_w / V(2))) + (v_t * V(0.08)))}, {L"y"_k, v_yc}, {L"track"_k, V(0.03)}, {L"color"_k, v_onCol({v_sc, v_col})}, {L"mi"_k, v_i}})})}));
                (v_xe = (v_x0 + v_w));
                (v_ye = v_yc);
            }
            if(v_Pm[L"tail"_k]){
                V v_yc = v_ye;
                for(V v_k = V(1); V(v_k <= V(2)); (v_k++)){
                    verifyBudget();
                    V v_e = v_inE({v_env, V(0.4), (V(0.2) + (v_k * V(0.08)))});
                    V v_x = ((v_xe + ((v_k * v_gap) * V(2.2))) - ((V(1) - v_e) * v_t));
                    if(V(v_x > (v_W * V(0.99)))){
                        break;
                    }
                    v_env.invoke(L"line"_k, {list({list({(v_x - v_t), (v_yc - (v_hh / V(2)))}), list({v_x, v_yc}), list({(v_x - v_t), (v_yc + (v_hh / V(2)))})}), (V(v_k == V(1)) ? v_accentOn({v_sc}) : v_sc[L"sub"_k]), (v_lw * V(3)), ((v_e * v_out) * (V(v_k == V(1)) ? V(0.9) : V(0.5))), V(false)});
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbTwistFrames"_v, record({
        {L"name"_k, L"ねじれ枠"_v},
        {L"en"_k, L"Twisted Frames"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args90) mutable -> V {
            V v_n = args90[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args91) mutable -> V {
            V v_rng = args91[0];
            V v_cut = args91[1];
            V v_st = args91[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"th"_k, ([&]()->V{V before15494=v_rng.invoke(L"range"_k, {V(5), V(10)});return before15494 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(5), V(6), V(7)})})}, {L"plate"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(1), V(3)})}, {L"sq"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args92) mutable -> V {
            V v_env = args92[0];
            V item93 = v_base({v_env});
            V v_W = item93[L"W"_k];
            V v_H = item93[L"H"_k];
            V v_sc = item93[L"sc"_k];
            V v_Pm = item93[L"Pm"_k];
            V v_M = item93[L"M"_k];
            V v_port = item93[L"port"_k];
            V v_txt = item93[L"txt"_k];
            V v_out = item93[L"out"_k];
            V v_lw = item93[L"lw"_k];
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * (v_port ? V(0.7) : V(0.6))), (v_H * (v_port ? V(0.34) : V(0.42))), record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.03)}}), V(3)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.22))});
            V v_it = record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.2)}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_bw = (v_m[L"w"_k] + (v_size * V(0.9)));
            V v_bh = (v_m[L"h"_k] + (v_size * V(0.8)));
            if(v_Pm[L"sq"_k]){
                (v_bh = maximum({v_bh, minimum({v_bw, (v_M * V(0.5))})}));
            }
            V v_d = (v_M * V(0.075));
            V v_plate = v_pickPlate({v_sc, L"ink"_v});
            for(V v_k = v_Pm[L"n"_k]; V(v_k >= V(0)); (v_k--)){
                verifyBudget();
                V v_e = v_stg({v_env, v_k, V(0.045), V(0.6)});
                V v_rot = ((v_k * v_Pm[L"th"_k]) * ((v_e + (V(0.1) * V(std::sin((((v_env[L"ltb"_k] * V(0.8)) + (v_k * V(0.5)))).number())))) + (v_env[L"pOut"_k] * V(0.7))));
                V v_pts = v_rectPts({(v_W / V(2)), (v_H / V(2)), ((v_bw + ((v_k * v_d) * V(2))) * (V(0.7) + (V(0.3) * v_e))), ((v_bh + ((v_k * v_d) * V(2))) * (V(0.7) + (V(0.3) * v_e))), v_rot});
                V v_a = (v_out * root[L"clamp"_k]({(v_e * V(2))}));
                if(([&](V t)->V{return bool(t) ? v_Pm[L"plate"_k] : t;})(V(v_k == V(0)))){
                    v_poly({v_env, v_pts, v_plate, v_a});
                }
                v_loop({v_env, v_pts, (V(v_k == V(0)) ? v_sc[L"fg"_k] : (V(v_k == v_Pm[L"acc"_k]) ? v_accentOn({v_sc}) : v_sc[L"sub"_k])), (V(v_k == V(0)) ? (v_lw * V(3)) : (V(v_k == v_Pm[L"acc"_k]) ? (v_lw * V(2.5)) : (v_lw * V(1.5)))), (v_a * (([&](V t)->V{return bool(t) ? t : V(v_k == v_Pm[L"acc"_k]);})(V(v_k == V(0))) ? V(1) : (V(0.8) - ((V(0.5) * v_k) / v_Pm[L"n"_k]))))});
            }
            if(v_Pm[L"plate"_k]){
                (v_it.at(L"color"_k) = v_onCol({v_sc, v_plate}));
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xbDonut"_v, record({
        {L"name"_k, L"ドーナツ図"_v},
        {L"en"_k, L"Donut Chart"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"calm"_v})},
        {L"ae"_k, L"circle"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args94) mutable -> V {
            V v_n = args94[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args95) mutable -> V {
            V v_rng = args95[0];
            V v_cut = args95[1];
            V v_st = args95[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"seg"_v, L"gauge"_v, L"seg"_v})})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(5)})}, {L"a0"_k, v_rng.invoke(L"range"_k, {V(0), V(360)})}, {L"val"_k, v_rng.invoke(L"range"_k, {V(0.55), V(0.92)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args96) mutable -> V {
            V v_env = args96[0];
            V item97 = v_base({v_env});
            V v_W = item97[L"W"_k];
            V v_H = item97[L"H"_k];
            V v_sc = item97[L"sc"_k];
            V v_cut = item97[L"cut"_k];
            V v_Pm = item97[L"Pm"_k];
            V v_M = item97[L"M"_k];
            V v_txt = item97[L"txt"_k];
            V v_out = item97[L"out"_k];
            V v_lw = item97[L"lw"_k];
            V v_ls = item97[L"ls"_k];
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_Ro = (v_M * V(0.455));
            V v_th = (v_M * V(0.07));
            V v_Ri = (v_Ro - v_th);
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_Ri * V(1.5)), (v_Ri * V(1.12)), record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), V(4)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.22))});
            V v_e = v_inE({v_env, V(0.7)});
            V v_plate = v_pickPlate({v_sc, L"ink"_v});
            V v_acc = v_accentOn({v_sc});
            if(V(v_Pm[L"mode"_k] == L"gauge"_v)){
                v_sector({v_env, v_cx, v_cy, v_Ri, v_Ro, V(0), V(360), v_dimOf({v_sc}), (v_out * v_inC({v_env, V(0.3)}))});
                V v_a1 = (((-V(90)) + (((V(360) * v_Pm[L"val"_k]) * v_e) * (V(1) - (V(0.06) * v_env[L"pOut"_k])))) + (V(3) * V(std::sin(((v_env[L"ltb"_k] * V(1.3))).number()))));
                v_sector({v_env, v_cx, v_cy, v_Ri, v_Ro, (-V(90)), v_a1, v_acc, v_out});
                V v_er = (v_a1 * v_DEG);
                v_disc({v_env, (v_cx + (V(std::cos((v_er).number())) * (v_Ro - (v_th / V(2))))), (v_cy + (V(std::sin((v_er).number())) * (v_Ro - (v_th / V(2))))), (v_th * V(0.24)), v_onCol({v_sc, v_acc}), (v_out * v_e)});
                v_label({v_env, (string(round(((v_Pm[L"val"_k] * V(100)) * v_e))).invoke(L"padStart"_k, {V(3), L"0"_v}) + L"%"_v), v_cx, (v_cy + (v_Ri * V(0.78))), record({{L"align"_k, L"center"_v}, {L"size"_k, (v_ls * V(1.2))}, {L"alpha"_k, (v_out * v_inC({v_env, V(0.3), V(0.2)}))}})});
            }else{
                V v_cols = list({v_plate, v_acc, v_pickPlate({v_sc, L"accent2"_v}), v_sc[L"sub"_k]});
                V v_wts = list({});
                V v_sum = V(0);
                for(V v_i = V(0); V(v_i < v_Pm[L"n"_k]); (v_i++)){
                    verifyBudget();
                    V v_w = (V(0.5) + root[L"r"_k]({v_cut[L"seed"_k], v_i, V(21)}));
                    v_wts.invoke(L"push"_k, {v_w});
                    (v_sum += v_w);
                }
                V v_a = ((v_Pm[L"a0"_k] + ((v_env[L"ltb"_k] * V(5)) * v_Pm[L"dir"_k])) + (((V(1) - v_e) * V(120)) * v_Pm[L"dir"_k]));
                for(V v_i = V(0); V(v_i < v_Pm[L"n"_k]); (v_i++)){
                    verifyBudget();
                    V v_span = ((v_wts[v_i] / v_sum) * V(360));
                    V v_ei = v_stg({v_env, v_i, V(0.07), V(0.6)});
                    v_sector({v_env, v_cx, v_cy, (V(v_i == V(1)) ? (v_Ri - (v_th * V(0.18))) : v_Ri), (V(v_i == V(1)) ? (v_Ro + (v_th * V(0.18))) : v_Ro), (v_a + V(2)), ((v_a + V(2)) + ((v_span - V(4)) * v_ei)), v_cols[(v_i % v_cols[L"length"_k])], (v_out * (V((v_i % v_cols[L"length"_k]) == V(3)) ? V(0.6) : V(1)))});
                    (v_a += v_span);
                }
            }
            v_mainOnly({v_env, formula([=](Arguments args98) mutable -> V {
                V v_ctx = args98[0];
                (v_ctx.at(L"globalAlpha"_k) = (V(0.55) * v_out));
                (v_ctx.at(L"strokeStyle"_k) = v_sc[L"sub"_k]);
                (v_ctx.at(L"lineWidth"_k) = (v_lw * V(1.5)));
                v_ctx.invoke(L"beginPath"_k);
                V v_N = V(60);
                V v_r0 = (v_Ro + (v_M * V(0.014)));
                for(V v_i = V(0); V(v_i < (v_N * v_e)); (v_i++)){
                    verifyBudget();
                    V v_an = ((((v_i / v_N) * V(360)) - V(90)) * v_DEG);
                    V v_r1 = (v_r0 + (v_M * ((v_i % V(5)) ? V(0.008) : V(0.018))));
                    v_ctx.invoke(L"moveTo"_k, {(v_cx + (V(std::cos((v_an).number())) * v_r0)), (v_cy + (V(std::sin((v_an).number())) * v_r0))});
                    v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_an).number())) * v_r1)), (v_cy + (V(std::sin((v_an).number())) * v_r1))});
                }
                v_ctx.invoke(L"stroke"_k);
                return {};
            })});
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    })});
    v_reg({L"xbIsoStack"_v, record({
        {L"name"_k, L"アイソメ積層"_v},
        {L"en"_k, L"Isometric Stack"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args99) mutable -> V {
            V v_n = args99[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args100) mutable -> V {
            V v_rng = args100[0];
            V v_cut = args100[1];
            V v_st = args100[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(13), V(17), V(21)})})}, {L"shift"_k, ([&]()->V{V before19948=v_rng.invoke(L"range"_k, {V(0.4), V(1)});return before19948 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"second"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"fg"_v})})}, {L"deep"_k, v_rng.invoke(L"range"_k, {V(0.55), V(0.9)})}});
        })},
        {L"render"_k, formula([=](Arguments args101) mutable -> V {
            V v_env = args101[0];
            V item102 = v_base({v_env});
            V v_W = item102[L"W"_k];
            V v_H = item102[L"H"_k];
            V v_sc = item102[L"sc"_k];
            V v_Pm = item102[L"Pm"_k];
            V v_M = item102[L"M"_k];
            V v_port = item102[L"port"_k];
            V v_txt = item102[L"txt"_k];
            V v_out = item102[L"out"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_lines = v_linesOf({v_txt, (v_port ? (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(6)) ? V(2) : (V(v_n <= V(10)) ? V(3) : V(4)))) : (V(v_n <= V(5)) ? V(1) : (V(v_n <= V(10)) ? V(2) : V(3))))}).invoke(L"split"_k, {L"\n"_v});
            V v_L = v_lines[L"length"_k];
            V v_c = V(std::cos(((v_Pm[L"ang"_k] * v_DEG)).number()));
            V v_s = V(std::sin(((v_Pm[L"ang"_k] * v_DEG)).number()));
            V v_size = minimum(flatten({list({(v_M * V(0.22))}), v_lines.invoke(L"map"_k, {formula([&](Arguments args103) mutable -> V {
                V v_l = args103[0];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], ((v_W * V(0.74)) / v_c), v_M, record({{L"track"_k, V(0.03)}})});
            })})}).items());
            V v_build = formula([=](Arguments args104) mutable -> V {
                V v_sz = args104[0];
                V v_h = (v_sz * V(1.42));
                V v_D = (v_sz * v_Pm[L"deep"_k]);
                V v_slabs = list({});
                V v_all = list({});
                v_lines.invoke(L"forEach"_k, {formula([&](Arguments args105) mutable -> V {
                    V v_l = args105[0];
                    V v_i = args105[1];
                    V v_w = (root[L"measure"_k]({record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz}, {L"track"_k, V(0.03)}})})[L"w"_k] + (v_sz * V(0.8)));
                    V v_u = (((((((v_i % V(2)) ? V(1) : (-V(1))) * v_sz) * V(0.4)) * v_Pm[L"shift"_k]) * (V(v_L > V(1)) ? V(1) : V(0))) - (v_w / V(2)));
                    V v_p = list({(v_u * v_c), (((-v_u) * v_s) + ((v_i + V(1)) * v_h))});
                    V v_q = list({(v_p[V(0)] + (v_w * v_c)), (v_p[V(1)] - (v_w * v_s))});
                    V v_dz = list({((-v_c) * v_D), ((-v_s) * v_D)});
                    V v_front = list({v_p, v_q, list({v_q[V(0)], (v_q[V(1)] - v_h)}), list({v_p[V(0)], (v_p[V(1)] - v_h)})});
                    V v_top = list({v_front[V(3)], v_front[V(2)], list({(v_front[V(2)][V(0)] + v_dz[V(0)]), (v_front[V(2)][V(1)] + v_dz[V(1)])}), list({(v_front[V(3)][V(0)] + v_dz[V(0)]), (v_front[V(3)][V(1)] + v_dz[V(1)])})});
                    V v_side = list({v_p, v_front[V(3)], v_top[V(3)], list({(v_p[V(0)] + v_dz[V(0)]), (v_p[V(1)] + v_dz[V(1)])})});
                    v_slabs.invoke(L"push"_k, {record({{L"p"_k, v_p}, {L"w"_k, v_w}, {L"front"_k, v_front}, {L"top"_k, v_top}, {L"side"_k, v_side}})});
                    v_all.call(L"push"_k, flatten({v_front, v_top, v_side}).items());
                    return {};
                })});
                return record({{L"h"_k, v_h}, {L"slabs"_k, v_slabs}, {L"bb"_k, v_ptsBB({v_all})}});
            });
            V v_B = v_build({v_size});
            V v_k = minimum({V(1), ((v_W * V(0.88)) / (v_B[L"bb"_k][L"x1"_k] - v_B[L"bb"_k][L"x0"_k])), ((v_H * V(0.8)) / (v_B[L"bb"_k][L"y1"_k] - v_B[L"bb"_k][L"y0"_k]))});
            if(V(v_k < V(1))){
                (v_size *= v_k);
                (v_B = v_build({v_size}));
            }
            V v_ox = ((v_W / V(2)) - v_B[L"bb"_k][L"cx"_k]);
            V v_oy = ((v_H / V(2)) - v_B[L"bb"_k][L"cy"_k]);
            V v_cA = v_pickPlate({v_sc, L"ink"_v});
            V v_cB = v_pickPlate({v_sc, v_Pm[L"second"_k]});
            V v_bb = V(nullptr);
            for(V v_i = (v_L - V(1)); V(v_i >= V(0)); (v_i--)){
                verifyBudget();
                V v_S = v_B[L"slabs"_k][v_i];
                V v_e = v_stg({v_env, ((v_L - V(1)) - v_i), V(0.09), V(0.5)});
                V v_dy = ((((-(V(1) - v_e)) * v_H) * V(0.45)) + v_oy);
                V v_a = (v_out * root[L"clamp"_k]({(v_e * V(4))}));
                V v_col = ((v_i % V(2)) ? v_cB : v_cA);
                V v_mv = formula([=](Arguments args106) mutable -> V {
                    V v_pts = args106[0];
                    return v_pts.invoke(L"map"_k, {formula([&](Arguments args107) mutable -> V {
                        V v_p = args107[0];
                        return list({(v_p[V(0)] + v_ox), (v_p[V(1)] + v_dy)});
                    })});
                });
                v_poly({v_env, v_mv({v_S[L"side"_k]}), root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.68)}), v_a});
                v_poly({v_env, v_mv({v_S[L"top"_k]}), root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.4)}), v_a});
                v_poly({v_env, v_mv({v_S[L"front"_k]}), v_col, v_a});
                (v_bb = v_U({v_bb, v_withXf({v_env, list({v_c, (-v_s), V(0), V(1), (v_S[L"p"_k][V(0)] + v_ox), (v_S[L"p"_k][V(1)] + v_oy)}), formula([=](Arguments ) mutable -> V {
                    return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_lines[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_S[L"w"_k] / V(2))}, {L"y"_k, ((-v_B[L"h"_k]) / V(2))}, {L"track"_k, V(0.03)}, {L"color"_k, v_onCol({v_sc, v_col})}, {L"mi"_k, v_i}})});
                })})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbPolyTrack"_v, record({
        {L"name"_k, L"多角形周回"_v},
        {L"en"_k, L"Polygon Track"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"ae"_k, L"ring"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args109) mutable -> V {
            V v_n = args109[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args110) mutable -> V {
            V v_rng = args110[0];
            V v_cut = args110[1];
            V v_st = args110[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fontS"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"mono"_v})})})}, {L"sides"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(4), V(6), V(6)})})}, {L"speed"_k, ([&]()->V{V before22744=v_rng.invoke(L"range"_k, {V(0.012), V(0.03)});return before22744 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"inner"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V item112 = v_base({v_env});
            V v_W = item112[L"W"_k];
            V v_H = item112[L"H"_k];
            V v_sc = item112[L"sc"_k];
            V v_Pm = item112[L"Pm"_k];
            V v_M = item112[L"M"_k];
            V v_txt = item112[L"txt"_k];
            V v_out = item112[L"out"_k];
            V v_lw = item112[L"lw"_k];
            V v_pts;
            V v_bw;
            V v_bh;
            V v_ty = (v_H / V(2));
            if(V(v_Pm[L"sides"_k] == V(3))){
                V v_ry = (v_H * V(0.6));
                V v_rx = (v_W * V(0.53));
                V v_f = (v_Pm[L"flip"_k] ? (-V(1)) : V(1));
                V v_cy = ((v_H / V(2)) + ((v_f * v_ry) * V(0.25)));
                (v_pts = list({list({(v_W / V(2)), (v_cy - (v_f * v_ry))}), list({((v_W / V(2)) + (v_rx * V(0.866))), (v_cy + ((v_f * v_ry) * V(0.5)))}), list({((v_W / V(2)) - (v_rx * V(0.866))), (v_cy + ((v_f * v_ry) * V(0.5)))})}));
                if(V(v_f < V(0))){
                    (v_pts = list({v_pts[V(0)], v_pts[V(2)], v_pts[V(1)]}));
                }
                (v_bw = (v_rx * V(0.86)));
                (v_bh = (v_ry * V(0.56)));
                (v_ty = (v_cy + ((v_f * v_ry) * V(0.13))));
            }else{
                if(V(v_Pm[L"sides"_k] == V(4))){
                    (v_pts = v_ngon({(v_W / V(2)), (v_H / V(2)), (v_W * V(0.47)), (v_H * V(0.47)), V(4), (-V(90))}));
                    (v_bw = ((v_W * V(0.47)) * V(0.98)));
                    (v_bh = ((v_H * V(0.47)) * V(0.84)));
                }else{
                    (v_pts = v_ngon({(v_W / V(2)), (v_H / V(2)), (v_W * V(0.47)), (v_H * V(0.5)), V(6), V(0)}));
                    (v_bw = ((v_W * V(0.47)) * V(1.3)));
                    (v_bh = ((v_H * V(0.5)) * V(1.1)));
                }
            }
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], v_bw, v_bh, record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), V(4)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
            V v_N = v_pts[L"length"_k];
            V v_segL = list({});
            V v_cum = list({V(0)});
            V v_Lp = V(0);
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_a = v_pts[v_i];
                V v_b = v_pts[((v_i + V(1)) % v_N)];
                V v_d = V(std::hypot(((v_b[V(0)] - v_a[V(0)])).number(), ((v_b[V(1)] - v_a[V(1)])).number()));
                v_segL.invoke(L"push"_k, {v_d});
                (v_Lp += v_d);
                v_cum.invoke(L"push"_k, {v_Lp});
            }
            V v_gs = (v_M * V(0.036));
            V v_cnt = minimum({V(110), V(std::floor(((v_Lp / (v_gs * V(1.22)))).number()))});
            V v_pitch = (v_Lp / v_cnt);
            V v_unit = flatten({(v_txt.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}) + L" ◆ "_v)});
            V v_e = v_inE({v_env, V(0.8)});
            if(v_Pm[L"inner"_k]){
                v_loop({v_env, v_pts.invoke(L"map"_k, {formula([&](Arguments args113) mutable -> V {
                    V v_p = args113[0];
                    return list({((v_W / V(2)) + ((v_p[V(0)] - (v_W / V(2))) * V(0.86))), ((V(v_Pm[L"sides"_k] == V(3)) ? v_ty : (v_H / V(2))) + ((v_p[V(1)] - (V(v_Pm[L"sides"_k] == V(3)) ? v_ty : (v_H / V(2)))) * V(0.86)))});
                })}), v_sc[L"sub"_k], (v_lw * V(1.5)), ((V(0.5) * v_out) * v_e)});
            }
            for(V v_i = V(0); V(v_i < v_cnt); (v_i++)){
                verifyBudget();
                V v_ch = v_unit[(v_i % v_unit[L"length"_k])];
                if(V(v_ch == L" "_v)){
                    continue;
                }
                V v_a = (root[L"clamp"_k]({((v_env[L"lt"_k] - ((v_i / v_cnt) * V(0.6))) / V(0.12))}) * v_out);
                if(V(v_a <= V(0))){
                    continue;
                }
                V v_d = (((((v_i * v_pitch) + ((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) * v_Lp)) % v_Lp) + v_Lp) % v_Lp);
                V v_k = V(0);
                while(([&](V t)->V{return bool(t) ? V(v_cum[(v_k + V(1))] < v_d) : t;})(V(v_k < (v_N - V(1))))){
                    verifyBudget();
                    (v_k++);
                }
                V v_u = ((v_d - v_cum[v_k]) / v_segL[v_k]);
                V v_A = v_pts[v_k];
                V v_Bp = v_pts[((v_k + V(1)) % v_N)];
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"fontS"_k]}, {L"size"_k, (V(v_ch == L"◆"_v) ? (v_gs * V(0.6)) : v_gs)}, {L"x"_k, root[L"lerp"_k]({v_A[V(0)], v_Bp[V(0)], v_u})}, {L"y"_k, root[L"lerp"_k]({v_A[V(1)], v_Bp[V(1)], v_u})}, {L"rot"_k, (V(std::atan2(((v_Bp[V(1)] - v_A[V(1)])).number(), ((v_Bp[V(0)] - v_A[V(0)])).number())) / v_DEG)}, {L"color"_k, (V(v_ch == L"◆"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"alpha"_k, (v_a * (V(v_ch == L"◆"_v) ? V(1) : V(0.85)))}, {L"ghost"_k, V(false)}})});
            }
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_ty}, {L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    })});
    v_reg({L"xbShapeRow"_v, record({
        {L"name"_k, L"図形並べ"_v},
        {L"en"_k, L"Shape Parade"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args114) mutable -> V {
            V v_n = args114[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args115) mutable -> V {
            V v_rng = args115[0];
            V v_cut = args115[1];
            V v_st = args115[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"order"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"rot"_k, v_rng.invoke(L"range"_k, {V(0), V(9)})}, {L"fill"_k, v_rng.invoke(L"pick"_k, {list({L"mix"_v, L"mix"_v, L"solid"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args116) mutable -> V {
            V v_env = args116[0];
            V item117 = v_base({v_env});
            V v_W = item117[L"W"_k];
            V v_H = item117[L"H"_k];
            V v_sc = item117[L"sc"_k];
            V v_cut = item117[L"cut"_k];
            V v_Pm = item117[L"Pm"_k];
            V v_M = item117[L"M"_k];
            V v_port = item117[L"port"_k];
            V v_txt = item117[L"txt"_k];
            V v_out = item117[L"out"_k];
            V v_lw = item117[L"lw"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_RN0 = (v_port ? V(std::ceil(((v_n / V(3))).number())) : (V(v_n <= V(6)) ? V(1) : (V(v_n <= V(12)) ? V(2) : V(3))));
            V v_rowsT = v_rowCells({v_txt, v_RN0});
            V v_units = formula([=](Arguments args118) mutable -> V {
                V v_r = args118[0];
                return v_r.invoke(L"reduce"_k, {formula([&](Arguments args119) mutable -> V {
                    V v_s = args119[0];
                    V v_c = args119[1];
                    return (v_s + (v_isSp({v_c}) ? V(0.4) : V(1)));
                }), V(0)});
            });
            V v_maxU = maximum(flatten({v_rowsT.invoke(L"map"_k, {v_units})}).items());
            V v_RN = v_rowsT[L"length"_k];
            V v_cell = minimum({((v_W * V(0.9)) / v_maxU), ((v_H * V(0.78)) / v_RN), (v_M * V(0.38))});
            V v_r = (v_cell * V(0.46));
            V v_cA = v_pickPlate({v_sc, L"ink"_v});
            V v_cB = v_pickPlate({v_sc, L"accent"_v});
            V v_cC = v_pickPlate({v_sc, L"accent2"_v});
            V v_bb = V(nullptr);
            V v_gi = V(0);
            v_rowsT.invoke(L"forEach"_k, {formula([&](Arguments args120) mutable -> V {
                V v_row = args120[0];
                V v_ri = args120[1];
                V v_x = ((v_W / V(2)) - ((v_units({v_row}) * v_cell) / V(2)));
                V v_y = ((v_H / V(2)) + ((v_ri - ((v_RN - V(1)) / V(2))) * v_cell));
                V sourceentry121 = v_row;
                for(V entry121 : sourceentry121.each()){
                    verifyBudget();
                    V v_ch = entry121;
                    if(v_isSp({v_ch})){
                        (v_x += (v_cell * V(0.4)));
                        continue;
                    }
                    V v_i = (v_gi++);
                    V v_kind = ((v_i + v_Pm[L"order"_k]) % V(4));
                    V v_sty = (V(v_Pm[L"fill"_k] == L"solid"_v) ? (v_i % V(2)) : (v_i % V(3)));
                    V v_col = (V(v_sty == V(0)) ? v_cA : (V(v_sty == V(1)) ? ((v_i % V(2)) ? v_cB : (V(v_cC == v_cA) ? v_cB : v_cC)) : V(nullptr)));
                    V v_p = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.035))) / V(0.32))}), V(1.5)});
                    V v_rr = (v_r * v_p);
                    V v_cx = (v_x + (v_cell / V(2)));
                    V v_wob = (root[L"rs"_k]({v_cut[L"seed"_k], v_i, V(33)}) * v_Pm[L"rot"_k]);
                    V v_pts = V(nullptr);
                    V v_gs = (v_cell * V(0.5));
                    V v_gy = v_y;
                    if(V(v_kind == V(1))){
                        (v_pts = v_rectPts({v_cx, v_y, (v_rr * V(1.72)), (v_rr * V(1.72)), v_wob}));
                        (v_gs = (v_cell * V(0.54)));
                    }else{
                        if(V(v_kind == V(2))){
                            (v_pts = list({list({v_cx, (v_y - (v_rr * V(1.22)))}), list({(v_cx + (v_rr * V(1.16))), (v_y + (v_rr * V(0.86)))}), list({(v_cx - (v_rr * V(1.16))), (v_y + (v_rr * V(0.86)))})}));
                            (v_gs = (v_cell * V(0.42)));
                            (v_gy = (v_y + (v_r * V(0.3))));
                        }else{
                            if(V(v_kind == V(3))){
                                (v_pts = v_ngon({v_cx, v_y, (v_rr * V(1.08)), (v_rr * V(1.08)), V(4), (-V(90))}));
                                (v_gs = (v_cell * V(0.42)));
                            }
                        }
                    }
                    if(V(v_p > V(0))){
                        if(v_col){
                            if(v_pts){
                                v_poly({v_env, v_pts, v_col, v_out});
                            }else{
                                v_disc({v_env, v_cx, v_y, v_rr, v_col, v_out});
                            }
                        }else{
                            if(v_pts){
                                v_loop({v_env, v_pts, v_sc[L"fg"_k], (v_lw * V(2.5)), v_out});
                            }else{
                                v_ringS({v_env, v_cx, v_y, v_rr, v_sc[L"fg"_k], (v_lw * V(2.5)), v_out});
                            }
                        }
                    }
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (V(flatten({v_ch})[L"length"_k] > V(1)) ? (v_gs * V(0.74)) : v_gs)}, {L"x"_k, v_cx}, {L"y"_k, v_gy}, {L"color"_k, (v_col ? v_onCol({v_sc, v_col}) : v_sc[L"fg"_k])}, {L"mi"_k, v_i}})})}));
                    (v_x += v_cell);
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xbCompGrid"_v, record({
        {L"name"_k, L"分割構成"_v},
        {L"en"_k, L"Composition Grid"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"busy"_k, V(true)},
        {L"fits"_k, formula([=](Arguments args122) mutable -> V {
            V v_n = args122[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args123) mutable -> V {
            V v_rng = args123[0];
            V v_cut = args123[1];
            V v_st = args123[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"vx"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1)})})}, {L"hy"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1)})})}, {L"fills"_k, v_rng.invoke(L"int"_k, {V(0), V(4)})}, {L"fr"_k, v_rng.invoke(L"range"_k, {V(0.24), V(0.3)})}, {L"ya"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.66)})}, {L"xa"_k, v_rng.invoke(L"range"_k, {V(0.5), V(0.72)})}});
        })},
        {L"render"_k, formula([=](Arguments args124) mutable -> V {
            V v_env = args124[0];
            V item125 = v_base({v_env});
            V v_W = item125[L"W"_k];
            V v_H = item125[L"H"_k];
            V v_sc = item125[L"sc"_k];
            V v_Pm = item125[L"Pm"_k];
            V v_M = item125[L"M"_k];
            V v_port = item125[L"port"_k];
            V v_txt = item125[L"txt"_k];
            V v_out = item125[L"out"_k];
            V v_fx = (v_port ? V(0.2) : v_Pm[L"fr"_k]);
            V v_fy = (v_port ? (v_Pm[L"fr"_k] * V(0.85)) : V(0.22));
            V v_T = (v_M * V(0.011));
            V v_xv = (v_Pm[L"vx"_k] ? (v_W * v_fx) : (v_W * (V(1) - v_fx)));
            V v_yh = (v_Pm[L"hy"_k] ? (v_H * v_fy) : (v_H * (V(1) - v_fy)));
            V v_bx0 = (v_Pm[L"vx"_k] ? v_xv : V(0));
            V v_bx1 = (v_Pm[L"vx"_k] ? v_W : v_xv);
            V v_by0 = (v_Pm[L"hy"_k] ? v_yh : V(0));
            V v_by1 = (v_Pm[L"hy"_k] ? v_H : v_yh);
            V v_cx0 = (v_Pm[L"vx"_k] ? V(0) : v_xv);
            V v_cx1 = (v_Pm[L"vx"_k] ? v_xv : v_W);
            V v_ry0 = (v_Pm[L"hy"_k] ? V(0) : v_yh);
            V v_ry1 = (v_Pm[L"hy"_k] ? v_yh : v_H);
            V v_ya = root[L"lerp"_k]({v_by0, v_by1, v_Pm[L"ya"_k]});
            V v_xa = root[L"lerp"_k]({v_bx0, v_bx1, v_Pm[L"xa"_k]});
            V v_yc = list({V(0), v_yh, v_ya, v_H}).invoke(L"sort"_k, {formula([&](Arguments args126) mutable -> V {
                V v_a = args126[0];
                V v_b = args126[1];
                return (v_a - v_b);
            })});
            V v_cells = list({list({v_cx0, v_yc[V(0)], v_cx1, v_yc[V(1)]}), list({v_cx0, v_yc[V(1)], v_cx1, v_yc[V(2)]}), list({v_cx0, v_yc[V(2)], v_cx1, v_yc[V(3)]}), list({v_bx0, v_ry0, v_xa, v_ry1}), list({v_xa, v_ry0, v_bx1, v_ry1})});
            V v_colsAll = list({v_accentOn({v_sc}), v_pickPlate({v_sc, L"ink"_v}), V(nullptr), v_pickPlate({v_sc, L"accent2"_v}), V(nullptr)});
            v_cells.invoke(L"forEach"_k, {formula([&](Arguments args127) mutable -> V {
                V v_c = args127[0];
                V v_i = args127[1];
                V v_col = v_colsAll[((v_i + v_Pm[L"fills"_k]) % V(5))];
                if(V(!v_col)){
                    return V{};
                }
                V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.18)) - (v_i * V(0.06))) / V(0.35))})});
                v_R({v_env, v_c[V(0)], v_c[V(1)], ((v_c[V(2)] - v_c[V(0)]) * v_e), (v_c[V(3)] - v_c[V(1)]), v_col, v_out});
                return {};
            })});
            V v_fg = v_sc[L"fg"_k];
            V v_g = formula([=](Arguments args128) mutable -> V {
                V v_k = args128[0];
                return v_inE({v_env, V(0.5), (v_k * V(0.05))});
            });
            v_R({v_env, (v_xv - (v_T / V(2))), V(0), v_T, (v_H * v_g({V(0)})), v_fg, v_out});
            v_R({v_env, (v_W * (V(1) - v_g({V(1)}))), (v_yh - (v_T / V(2))), (v_W * v_g({V(1)})), v_T, v_fg, v_out});
            v_R({v_env, v_cx0, (v_ya - (v_T / V(2))), ((v_cx1 - v_cx0) * v_g({V(3)})), v_T, v_fg, v_out});
            v_R({v_env, (v_xa - (v_T / V(2))), v_ry0, v_T, ((v_ry1 - v_ry0) * v_g({V(4)})), v_fg, v_out});
            V v_tx0 = maximum({(v_bx0 + v_T), (v_W * V(0.05))});
            V v_tx1 = minimum({(v_bx1 - v_T), (v_W * V(0.95))});
            V v_ty0 = maximum({(v_by0 + v_T), (v_H * V(0.05))});
            V v_ty1 = minimum({(v_by1 - v_T), (v_H * V(0.95))});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], ((v_tx1 - v_tx0) * V(0.86)), ((v_ty1 - v_ty0) * V(0.78)), record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), V(4)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.3))});
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_tx0 + v_tx1) / V(2))}, {L"y"_k, ((v_ty0 + v_ty1) / V(2))}, {L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    })});
    v_reg({L"xbPrimitives"_v, record({
        {L"name"_k, L"三原形"_v},
        {L"en"_k, L"Three Primitives"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"calm"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args129) mutable -> V {
            V v_n = args129[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args130) mutable -> V {
            V v_rng = args130[0];
            V v_cut = args130[1];
            V v_st = args130[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"mir"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"rot"_k, v_rng.invoke(L"range"_k, {(-V(24)), V(24)})}, {L"bar"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"v"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}});
        })},
        {L"render"_k, formula([=](Arguments args131) mutable -> V {
            V v_env = args131[0];
            V item132 = v_base({v_env});
            V v_W = item132[L"W"_k];
            V v_H = item132[L"H"_k];
            V v_sc = item132[L"sc"_k];
            V v_Pm = item132[L"Pm"_k];
            V v_M = item132[L"M"_k];
            V v_port = item132[L"port"_k];
            V v_txt = item132[L"txt"_k];
            V v_out = item132[L"out"_k];
            V v_lw = item132[L"lw"_k];
            V v_ms = (v_Pm[L"mir"_k] ? (-V(1)) : V(1));
            V v_fs = (v_Pm[L"flip"_k] ? (-V(1)) : V(1));
            V v_S = (v_port ? (v_M * V(0.3)) : minimum({(v_M * V(0.27)), (v_W * V(0.15))}));
            V v_gx = (v_port ? ((v_W / V(2)) + ((v_ms * v_W) * V(0.08))) : (V(v_ms > V(0)) ? ((v_W - (v_W * V(0.05))) - (v_S * V(1.35))) : ((v_W * V(0.05)) + (v_S * V(1.35)))));
            V v_gy = (v_port ? ((v_H / V(2)) - ((v_fs * v_H) * V(0.2))) : ((v_H / V(2)) - ((v_fs * v_H) * V(0.1))));
            V v_cA = v_accentOn({v_sc});
            V v_cB = v_pickPlate({v_sc, L"ink"_v});
            V v_cC = v_pickPlate({v_sc, L"accent2"_v});
            V v_e1 = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))}), V(1.4)});
            V v_e2 = v_inE({v_env, V(0.6), V(0.08)});
            V v_e3 = v_inE({v_env, V(0.6), V(0.16)});
            V v_t = v_env[L"ltb"_k];
            v_disc({v_env, (v_gx + ((v_S * V(0.3)) * v_ms)), (v_gy - (v_S * V(0.15))), (v_S * v_e1), list({v_cA, v_cB, v_cA})[v_Pm[L"v"_k]], v_out});
            V v_sq = v_rectPts({((v_gx - ((v_S * V(0.55)) * v_ms)) + ((((V(1) - v_e2) * v_ms) * (-v_W)) * V(0.3))), (v_gy + (v_S * V(0.55))), (v_S * V(1.05)), (v_S * V(1.05)), (((v_Pm[L"rot"_k] * V(0.4)) + ((V(1) - v_e2) * V(60))) + (V(std::sin(((v_t * V(0.5))).number())) * V(2)))});
            v_poly({v_env, v_sq, list({v_cB, v_cA, v_cC})[v_Pm[L"v"_k]], (v_out * root[L"clamp"_k]({(v_e2 * V(3))}))});
            V v_tc = list({(v_gx + ((v_S * V(0.75)) * v_ms)), ((v_gy + (v_S * V(0.7))) + (((V(1) - v_e3) * v_H) * V(0.4)))});
            V v_ta = (v_Pm[L"rot"_k] + (v_t * V(4)));
            v_poly({v_env, v_ngon({v_tc[V(0)], v_tc[V(1)], (v_S * V(0.62)), (v_S * V(0.62)), V(3), (v_ta - V(90))}), list({(V(v_cC == v_cB) ? v_sc[L"fg"_k] : v_cC), v_sc[L"fg"_k], v_cB})[v_Pm[L"v"_k]], (v_out * root[L"clamp"_k]({(v_e3 * V(3))}))});
            if(v_Pm[L"bar"_k]){
                V v_a = (((v_Pm[L"rot"_k] * V(0.6)) - (V(35) * v_ms)) * v_DEG);
                V v_L = ((v_S * V(2.3)) * v_inE({v_env, V(0.7), V(0.2)}));
                v_Ln({v_env, (v_gx - (V(std::cos((v_a).number())) * v_L)), (v_gy - (V(std::sin((v_a).number())) * v_L)), (v_gx + (V(std::cos((v_a).number())) * v_L)), (v_gy + (V(std::sin((v_a).number())) * v_L)), v_sc[L"fg"_k], (v_lw * V(3)), v_out});
            }
            v_ringS({v_env, (v_gx - ((v_S * V(0.9)) * v_ms)), (v_gy - (v_S * V(0.75))), ((v_S * V(0.22)) * v_e3), v_sc[L"fg"_k], (v_lw * V(3)), v_out});
            V v_tw = (v_port ? (v_W * V(0.86)) : ((v_W * V(0.85)) - (v_S * V(2.7))));
            V v_th = (v_port ? (v_H * V(0.3)) : (v_H * V(0.5)));
            V v_tx = (v_port ? (v_Pm[L"mir"_k] ? (v_W * V(0.93)) : (v_W * V(0.07))) : (v_Pm[L"mir"_k] ? (v_W * V(0.94)) : (v_W * V(0.06))));
            V v_tyc = (v_port ? ((v_H / V(2)) + ((v_fs * v_H) * V(0.24))) : ((v_H / V(2)) + ((v_fs * v_H) * V(0.12))));
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], v_tw, v_th, record({{L"lead"_k, V(1.18)}, {L"track"_k, V(0.02)}}), V(4)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
            V v_it = record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_tx}, {L"y"_k, v_tyc}, {L"align"_k, (v_Pm[L"mir"_k] ? L"right"_v : L"left"_v)}, {L"lead"_k, V(1.18)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_eb = v_inE({v_env, V(0.5), V(0.1)});
            v_R({v_env, ((v_tx - (v_Pm[L"mir"_k] ? ((-v_size) * V(0.22)) : (v_size * V(0.22)))) - (v_lw * V(2))), ((v_tyc - ((v_m[L"h"_k] / V(2)) * v_eb)) - (v_size * V(0.1))), (v_lw * V(4)), ((v_m[L"h"_k] + (v_size * V(0.2))) * v_eb), v_cA, v_out});
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xbArcPoster"_v, record({
        {L"name"_k, L"同心弧"_v},
        {L"en"_k, L"Concentric Arcs"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args133) mutable -> V {
            V v_n = args133[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args134) mutable -> V {
            V v_rng = args134[0];
            V v_cut = args134[1];
            V v_st = args134[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v, L"serif"_v})})})}, {L"corner"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(5), V(6)})})}, {L"a0"_k, v_rng.invoke(L"range"_k, {V(0), V(360)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"fg"_v, L"fg"_v, L"ink"_v, L"accent"_v})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(7)})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args135) mutable -> V {
            V v_env = args135[0];
            V item136 = v_base({v_env});
            V v_W = item136[L"W"_k];
            V v_H = item136[L"H"_k];
            V v_sc = item136[L"sc"_k];
            V v_cut = item136[L"cut"_k];
            V v_Pm = item136[L"Pm"_k];
            V v_M = item136[L"M"_k];
            V v_port = item136[L"port"_k];
            V v_txt = item136[L"txt"_k];
            V v_out = item136[L"out"_k];
            V v_lw = item136[L"lw"_k];
            V v_ls = item136[L"ls"_k];
            V v_no = item136[L"no"_k];
            V v_right = V((v_Pm[L"corner"_k] % V(2)) == V(1));
            V v_low = V(v_Pm[L"corner"_k] >= V(2));
            V v_cx = (v_W * (v_right ? V(0.74) : V(0.26)));
            V v_cy = (v_H * (v_low ? V(0.7) : V(0.3)));
            V v_tw = (v_port ? (v_W * V(0.88)) : (v_W * V(0.5)));
            V v_th = (v_H * (v_port ? V(0.28) : V(0.36)));
            V v_tx = (v_port ? (v_right ? (v_W * V(0.06)) : (v_W * V(0.94))) : (v_right ? (v_W * V(0.06)) : (v_W * V(0.94))));
            V v_ty0 = (v_low ? (v_H * V(0.08)) : ((v_H * V(0.92)) - v_th));
            V v_zx0 = (v_right ? v_tx : (v_tx - v_tw));
            V v_zx1 = (v_zx0 + v_tw);
            V v_px = root[L"clamp"_k]({v_cx, v_zx0, v_zx1});
            V v_py = root[L"clamp"_k]({v_cy, v_ty0, (v_ty0 + v_th)});
            V v_dist = V(std::hypot(((v_px - v_cx)).number(), ((v_py - v_cy)).number()));
            V v_n = v_Pm[L"n"_k];
            V v_wMax = (v_dist * V(0.15));
            V v_rMax = ((v_dist - (v_wMax / V(2))) - (v_M * V(0.03)));
            V v_col = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_acc = v_accentOn({v_sc});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_r = (v_rMax * V(std::pow((V(1.5)).number(), ((v_k - (v_n - V(1)))).number())));
                V v_w = (v_wMax * V(std::pow((V(1.6)).number(), ((v_k - (v_n - V(1)))).number())));
                V v_e = v_stg({v_env, ((v_n - V(1)) - v_k), V(0.06), V(0.8)});
                V v_a0 = (((v_Pm[L"a0"_k] + (v_k * V(53))) + ((v_env[L"ltb"_k] * ((v_k % V(2)) ? (-V(1)) : V(1))) * (V(7) - (v_k * V(0.8))))) + ((V(1) - v_e) * V(90)));
                V v_sw = (((V(130) + (V(90) * root[L"r"_k]({v_cut[L"seed"_k], v_k, V(51)}))) * v_e) * (V(1) - (V(0.5) * v_env[L"pOut"_k])));
                v_arcS({v_env, v_cx, v_cy, v_r, v_a0, (v_a0 + v_sw), (V(v_k == v_Pm[L"acc"_k]) ? v_acc : v_col), v_w, v_out});
            }
            v_disc({v_env, v_cx, v_cy, (((v_rMax * V(std::pow((V(1.5)).number(), ((-(v_n - V(1)))).number()))) * V(0.3)) * v_inE({v_env, V(0.5)})), v_acc, v_out});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], v_tw, v_th, record({{L"lead"_k, V(1.22)}, {L"track"_k, V(0.03)}}), V(4)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.2))});
            V v_it = record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_tx}, {L"y"_k, (v_ty0 + (v_th / V(2)))}, {L"align"_k, (v_right ? L"left"_v : L"right"_v)}, {L"lead"_k, V(1.22)}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}});
            if(v_Pm[L"rule"_k]){
                V v_m = root[L"measure"_k]({v_it});
                V v_yr = ((v_it[L"y"_k] - (v_m[L"h"_k] / V(2))) - (v_size * V(0.42)));
                V v_e = v_inE({v_env, V(0.5), V(0.1)});
                V v_sg = (v_right ? V(1) : (-V(1)));
                v_R({v_env, (v_right ? v_tx : (v_tx - ((v_M * V(0.16)) * v_e))), (v_yr - (v_lw * V(1.5))), ((v_M * V(0.16)) * v_e), (v_lw * V(3)), v_sc[L"fg"_k], v_out});
                v_label({v_env, (L"No."_v + string(v_no).invoke(L"padStart"_k, {V(2), L"0"_v})), (v_tx + ((v_sg * v_M) * V(0.18))), v_yr, record({{L"align"_k, (v_right ? L"left"_v : L"right"_v)}, {L"alpha"_k, (v_out * v_inC({v_env, V(0.3), V(0.25)}))}})});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xbZiggurat"_v, record({
        {L"name"_k, L"段ピラミッド"_v},
        {L"en"_k, L"Step Pyramid"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args137) mutable -> V {
            V v_n = args137[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args138) mutable -> V {
            V v_rng = args138[0];
            V v_cut = args138[1];
            V v_st = args138[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"inv"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"alt"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"fg"_v, L"accent"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args139) mutable -> V {
            V v_env = args139[0];
            V item140 = v_base({v_env});
            V v_W = item140[L"W"_k];
            V v_H = item140[L"H"_k];
            V v_sc = item140[L"sc"_k];
            V v_Pm = item140[L"Pm"_k];
            V v_M = item140[L"M"_k];
            V v_port = item140[L"port"_k];
            V v_txt = item140[L"txt"_k];
            V v_out = item140[L"out"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_lines = v_linesOf({v_txt, (v_port ? minimum({V(4), V(std::ceil(((v_n / V(4))).number()))}) : (V(v_n <= V(6)) ? V(1) : (V(v_n <= V(12)) ? V(2) : V(3))))}).invoke(L"split"_k, {L"\n"_v});
            V v_L = v_lines[L"length"_k];
            V v_size = minimum(flatten({list({(v_M * V(0.21))}), list({((v_H * V(0.66)) / ((v_L * V(1.5)) + V(0.85)))}), v_lines.invoke(L"map"_k, {formula([&](Arguments args141) mutable -> V {
                V v_l = args141[0];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_W * V(0.74)), v_M, record({{L"track"_k, V(0.03)}})});
            })})}).items());
            V v_build = formula([=](Arguments args142) mutable -> V {
                V v_sz = args142[0];
                V v_inc = (v_sz * V(0.5));
                V v_tw = v_lines.invoke(L"map"_k, {formula([&](Arguments args143) mutable -> V {
                    V v_l = args143[0];
                    return (root[L"measure"_k]({record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz}, {L"track"_k, V(0.03)}})})[L"w"_k] + (v_sz * V(0.9)));
                })});
                V v_w = v_tw.invoke(L"slice"_k);
                if(V(!v_Pm[L"inv"_k])){
                    for(V v_i = V(1); V(v_i < v_L); (v_i++)){
                        verifyBudget();
                        (v_w.at(v_i) = maximum({v_w[v_i], (v_w[(v_i - V(1))] + (v_inc * V(2)))}));
                    }
                }else{
                    for(V v_i = (v_L - V(2)); V(v_i >= V(0)); (v_i--)){
                        verifyBudget();
                        (v_w.at(v_i) = maximum({v_w[v_i], (v_w[(v_i + V(1))] + (v_inc * V(2)))}));
                    }
                }
                V v_h = (v_sz * V(1.5));
                V v_nar = minimum(flatten({v_w}).items());
                V v_wid = maximum(flatten({v_w}).items());
                V v_cap = record({{L"w"_k, maximum({(v_sz * V(0.7)), (v_nar - (v_inc * V(2.2)))})}, {L"h"_k, (v_h * V(0.42))}, {L"k"_k, L"cap"_v}});
                V v_bs = record({{L"w"_k, (v_wid + (v_inc * V(2)))}, {L"h"_k, (v_h * V(0.28))}, {L"k"_k, L"base"_v}});
                V v_mid = v_w.invoke(L"map"_k, {formula([&](Arguments args144) mutable -> V {
                    V v_ww = args144[0];
                    V v_i = args144[1];
                    return record({{L"w"_k, v_ww}, {L"h"_k, v_h}, {L"k"_k, L"line"_v}, {L"i"_k, v_i}});
                })});
                return (v_Pm[L"inv"_k] ? flatten({list({v_bs}), v_mid, list({v_cap})}) : flatten({list({v_cap}), v_mid, list({v_bs})}));
            });
            V v_steps = v_build({v_size});
            V v_mw = maximum(flatten({v_steps.invoke(L"map"_k, {formula([&](Arguments args145) mutable -> V {
                V v_s = args145[0];
                return v_s[L"w"_k];
            })})}).items());
            if(V(v_mw > (v_W * V(0.92)))){
                (v_size *= ((v_W * V(0.92)) / v_mw));
                (v_steps = v_build({v_size}));
            }
            V v_TH = v_steps.invoke(L"reduce"_k, {formula([&](Arguments args146) mutable -> V {
                V v_s = args146[0];
                V v_x = args146[1];
                return (v_s + v_x[L"h"_k]);
            }), V(0)});
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_p2 = root[L"mix"_k]({v_plate, v_sc[L"bg"_k], V(0.22)});
            V v_acc = (V(v_accentOn({v_sc}) == v_plate) ? v_sc[L"sub"_k] : v_accentOn({v_sc}));
            V v_y = ((v_H / V(2)) - (v_TH / V(2)));
            V v_bb = V(nullptr);
            v_steps.invoke(L"forEach"_k, {formula([&](Arguments args147) mutable -> V {
                V v_s = args147[0];
                V v_si = args147[1];
                V v_ord = (v_Pm[L"inv"_k] ? v_si : ((v_steps[L"length"_k] - V(1)) - v_si));
                V v_e = v_stg({v_env, v_ord, V(0.07), V(0.45)});
                V v_col = (V(v_s[L"k"_k] == L"cap"_v) ? v_acc : (([&](V t)->V{return bool(t) ? (v_s[L"i"_k] % V(2)) : t;})(([&](V t)->V{return bool(t) ? V(v_s[L"k"_k] == L"line"_v) : t;})(v_Pm[L"alt"_k])) ? v_p2 : v_plate));
                v_R({v_env, ((v_W / V(2)) - ((v_s[L"w"_k] / V(2)) * v_e)), v_y, (v_s[L"w"_k] * v_e), (v_s[L"h"_k] + V(0.6)), v_col, v_out});
                if(V(v_s[L"k"_k] == L"line"_v)){
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_lines[v_s[L"i"_k]]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_y + (v_s[L"h"_k] / V(2)))}, {L"track"_k, V(0.03)}, {L"color"_k, v_onCol({v_sc, v_col})}, {L"mi"_k, v_s[L"i"_k]}})})}));
                }
                (v_y += v_s[L"h"_k]);
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xbHoneycomb"_v, record({
        {L"name"_k, L"ハニカム"_v},
        {L"en"_k, L"Honeycomb"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args148) mutable -> V {
            V v_n = args148[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(15)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args149) mutable -> V {
            V v_rng = args149[0];
            V v_cut = args149[1];
            V v_st = args149[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(30)})}, {L"extra"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"fg"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args150) mutable -> V {
            V v_env = args150[0];
            V item151 = v_base({v_env});
            V v_W = item151[L"W"_k];
            V v_H = item151[L"H"_k];
            V v_sc = item151[L"sc"_k];
            V v_cut = item151[L"cut"_k];
            V v_Pm = item151[L"Pm"_k];
            V v_M = item151[L"M"_k];
            V v_port = item151[L"port"_k];
            V v_txt = item151[L"txt"_k];
            V v_out = item151[L"out"_k];
            V v_lw = item151[L"lw"_k];
            V v_c0 = v_cellsOf({v_txt})[L"length"_k];
            V v_pr = v_padRows({v_rowCells({v_txt, (v_port ? V(std::ceil(((v_c0 / V(3))).number())) : (V(v_c0 <= V(5)) ? V(1) : (V(v_c0 <= V(10)) ? V(2) : V(3))))})});
            V v_sl = v_pr[L"flat"_k];
            V v_n = v_sl[L"length"_k];
            V v_rows = v_pr[L"rows"_k];
            V v_per = v_pr[L"per"_k];
            V v_wu = (v_per + (V(v_rows > V(1)) ? V(0.5) : V(0)));
            V v_r = minimum({((v_W * V(0.88)) / (v_wu * V(1.732))), ((v_H * V(0.8)) / (((v_rows - V(1)) * V(1.5)) + V(2))), (v_M * V(0.19))});
            V v_cw = (v_r * V(1.732));
            V v_X0 = ((v_W - (v_wu * v_cw)) / V(2));
            V v_Y0 = (((v_H - ((((v_rows - V(1)) * V(1.5)) + V(2)) * v_r)) / V(2)) + v_r);
            V v_pos = formula([=](Arguments args152) mutable -> V {
                V v_ri = args152[0];
                V v_c = args152[1];
                return list({(v_X0 + (((v_c + V(0.5)) + ((((v_ri % V(2)) + V(2)) % V(2)) * V(0.5))) * v_cw)), (v_Y0 + ((v_ri * V(1.5)) * v_r))});
            });
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_acc = (V(v_accentOn({v_sc}) == v_plate) ? v_pickPlate({v_sc, L"fg"_v}) : v_accentOn({v_sc}));
            if(v_Pm[L"extra"_k]){
                for(V v_ri = (-V(1)); V(v_ri <= v_rows); (v_ri++)){
                    verifyBudget();
                    for(V v_c = (-V(1)); V(v_c <= v_per); (v_c++)){
                        verifyBudget();
                        V v_idx = ((v_ri * v_per) + v_c);
                        V v_used = ([&](V t)->V{return bool(t) ? V(!v_isSp({v_sl[v_idx]})) : t;})(([&](V t)->V{return bool(t) ? V(v_idx < v_n) : t;})(([&](V t)->V{return bool(t) ? V(v_c < v_per) : t;})(([&](V t)->V{return bool(t) ? V(v_c >= V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_ri < v_rows) : t;})(V(v_ri >= V(0)))))));
                        if(([&](V t)->V{return bool(t) ? t : V(root[L"r"_k]({v_cut[L"seed"_k], (v_ri + V(3)), (v_c + V(3)), V(61)}) < V(0.35));})(v_used)){
                            continue;
                        }
                        V item153 = v_pos({v_ri, v_c});
                        V v_x = item153[0u];
                        V v_y = item153[1u];
                        V v_e = v_inE({v_env, V(0.5), (V(0.1) + (root[L"r"_k]({v_cut[L"seed"_k], (v_ri + V(3)), (v_c + V(3)), V(62)}) * V(0.3)))});
                        if(([&](V t)->V{return bool(t) ? t : V(v_y > (v_H - (v_r * V(0.2))));})(([&](V t)->V{return bool(t) ? t : V(v_y < (v_r * V(0.2)));})(([&](V t)->V{return bool(t) ? t : V(v_x > (v_W - (v_r * V(0.2))));})(V(v_x < (v_r * V(0.2))))))){
                            continue;
                        }
                        v_loop({v_env, v_ngon({v_x, v_y, ((v_r * V(0.9)) * v_e), ((v_r * V(0.9)) * v_e), V(6), (-V(90))}), v_sc[L"sub"_k], (v_lw * V(1.5)), ((V(0.55) * v_out) * v_e)});
                    }
                }
            }
            V v_bb = V(nullptr);
            V v_gi = V(0);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                if(v_isSp({v_sl[v_i]})){
                    continue;
                }
                V v_ri = V(std::floor(((v_i / v_per)).number()));
                V v_c = (v_i % v_per);
                V item154 = v_pos({v_ri, v_c});
                V v_x = item154[0u];
                V v_y = item154[1u];
                V v_p = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_gi * V(0.03))) / V(0.32))}), V(1.4)});
                V v_col = (V(v_gi == (v_Pm[L"acc"_k] % maximum({V(1), v_n}))) ? v_acc : v_plate);
                if(V(v_p > V(0))){
                    v_poly({v_env, v_ngon({v_x, v_y, ((v_r * V(0.93)) * v_p), ((v_r * V(0.93)) * v_p), V(6), (-V(90))}), v_col, v_out});
                }
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_sl[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (V(flatten({v_sl[v_i]})[L"length"_k] > V(1)) ? (v_r * V(0.72)) : (v_r * V(1.02)))}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_onCol({v_sc, v_col})}, {L"mi"_k, v_gi}})})}));
                (v_gi++);
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbShear"_v, record({
        {L"name"_k, L"平行四辺形"_v},
        {L"en"_k, L"Slanted Slabs"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1.1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args155) mutable -> V {
            V v_n = args155[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args156) mutable -> V {
            V v_rng = args156[0];
            V v_cut = args156[1];
            V v_st = args156[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"k"_k, v_rng.invoke(L"pick"_k, {list({V(0.26), V(0.36), (-V(0.26)), (-V(0.36))})})}, {L"cols"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}, {L"stag"_k, v_rng.invoke(L"range"_k, {V(0.025), V(0.06)})}});
        })},
        {L"render"_k, formula([=](Arguments args157) mutable -> V {
            V v_env = args157[0];
            V item158 = v_base({v_env});
            V v_W = item158[L"W"_k];
            V v_H = item158[L"H"_k];
            V v_sc = item158[L"sc"_k];
            V v_Pm = item158[L"Pm"_k];
            V v_M = item158[L"M"_k];
            V v_port = item158[L"port"_k];
            V v_txt = item158[L"txt"_k];
            V v_out = item158[L"out"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_lines = v_linesOf({v_txt, (v_port ? minimum({V(4), V(std::ceil(((v_n / V(4))).number()))}) : (V(v_n <= V(6)) ? V(1) : (V(v_n <= V(12)) ? V(2) : V(3))))}).invoke(L"split"_k, {L"\n"_v});
            V v_L = v_lines[L"length"_k];
            V v_size = minimum(flatten({list({(v_M * V(0.23))}), list({((v_H * V(0.66)) / (v_L * V(1.5)))}), v_lines.invoke(L"map"_k, {formula([&](Arguments args159) mutable -> V {
                V v_l = args159[0];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_W * (V(0.7) - (V(v_L > V(1)) ? (v_Pm[L"stag"_k] * V(2)) : V(0)))), v_M, record({{L"track"_k, V(0.03)}})});
            })})}).items());
            V v_h = (v_size * V(1.5));
            V v_k = v_Pm[L"k"_k];
            V v_m = list({V(1), V(0), (-v_k), V(1), ((v_k * v_H) / V(2)), V(0)});
            V v_cs = list({v_pickPlate({v_sc, L"ink"_v}), v_accentOn({v_sc}), v_pickPlate({v_sc, L"fg"_v})});
            V v_bb = V(nullptr);
            V v_ctx = v_env[L"ctx"_k];
            for(V v_i = V(0); V(v_i < v_L); (v_i++)){
                verifyBudget();
                V v_w = (root[L"measure"_k]({record({{L"text"_k, v_lines[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.03)}})})[L"w"_k] + (v_size * V(1.3)));
                V v_sd = ((v_i % V(2)) ? V(1) : (-V(1)));
                V v_xc = ((v_W / V(2)) + (V(v_L > V(1)) ? ((v_sd * v_W) * v_Pm[L"stag"_k]) : V(0)));
                V v_yc = ((v_H / V(2)) + ((v_i - ((v_L - V(1)) / V(2))) * v_h));
                V v_e = v_stg({v_env, v_i, V(0.07), V(0.5)});
                V v_col = v_cs[((v_i + v_Pm[L"cols"_k]) % V(3))];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"transform"_k, {v_m[V(0)], v_m[V(1)], v_m[V(2)], v_m[V(3)], v_m[V(4)], v_m[V(5)]});
                v_R({v_env, ((v_xc - (v_w / V(2))) + (((V(1) - v_e) * v_sd) * v_W)), (v_yc - (v_h / V(2))), v_w, (v_h + V(0.6)), v_col, v_out});
                if(V(v_L == V(1))){
                    V v_a2 = v_cs[((v_Pm[L"cols"_k] + V(1)) % V(3))];
                    V v_e2 = v_stg({v_env, V(2), V(0.07), V(0.5)});
                    v_R({v_env, ((v_xc + (v_w * V(0.02))) - ((V(1) - v_e2) * v_W)), ((v_yc - (v_h / V(2))) - (v_h * V(0.2))), (v_w * V(0.48)), ((v_h * V(0.2)) + V(0.6)), v_a2, v_out});
                    v_R({v_env, ((v_xc - (v_w / V(2))) + ((V(1) - v_e2) * v_W)), (v_yc + (v_h / V(2))), (v_w * V(0.36)), (v_h * V(0.2)), v_a2, v_out});
                }
                v_ctx.invoke(L"restore"_k);
                (v_bb = v_U({v_bb, v_withXf({v_env, v_m, formula([=](Arguments ) mutable -> V {
                    return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_lines[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_xc}, {L"y"_k, v_yc}, {L"track"_k, V(0.03)}, {L"color"_k, v_onCol({v_sc, v_col})}, {L"mi"_k, v_i}})});
                })})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbPatternPanel"_v, record({
        {L"name"_k, L"図形タイル"_v},
        {L"en"_k, L"Tile Panel"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"calm"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args161) mutable -> V {
            V v_n = args161[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args162) mutable -> V {
            V v_rng = args162[0];
            V v_cut = args162[1];
            V v_st = args162[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"kind"_k, v_rng.invoke(L"pick"_k, {list({L"quarter"_v, L"half"_v, L"tri"_v, L"mix"_v})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1)})})}, {L"align"_k, v_rng.invoke(L"pick"_k, {list({L"c"_v, L"c"_v, L"e"_v})})}});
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
            V v_tile = (v_port ? (v_W / V(5)) : (v_H / V(5)));
            V v_cols = (v_port ? V(5) : maximum({V(2), round(((v_W * V(0.31)) / v_tile))}));
            V v_rows = (v_port ? maximum({V(2), round(((v_H * V(0.3)) / v_tile))}) : V(5));
            V v_pw = (v_cols * v_tile);
            V v_ph = (v_rows * v_tile);
            V v_px = (v_port ? V(0) : (v_Pm[L"side"_k] ? (v_W - v_pw) : V(0)));
            V v_py = (v_port ? (v_Pm[L"side"_k] ? (v_H - v_ph) : V(0)) : V(0));
            V v_cFg = list({v_accentOn({v_sc}), v_pickPlate({v_sc, L"fg"_v}), v_pickPlate({v_sc, L"accent2"_v})});
            V v_cBg = list({v_pickPlate({v_sc, L"ink"_v}), V(nullptr), v_dimOf({v_sc})});
            v_mainOnly({v_env, formula([=](Arguments args165) mutable -> V {
                V v_ctx = args165[0];
                V v_kinds = list({L"quarter"_v, L"half"_v, L"tri"_v});
                for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                    verifyBudget();
                    for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                        verifyBudget();
                        V v_s = v_cut[L"seed"_k];
                        V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - ((v_i + v_j) * V(0.035))) / V(0.35))})});
                        if(V(v_e <= V(0))){
                            continue;
                        }
                        V v_kind = (V(v_Pm[L"kind"_k] == L"mix"_v) ? v_kinds[(root[L"h"_k]({v_s, v_i, v_j, V(71)}) % V(3))] : v_Pm[L"kind"_k]);
                        V v_turn = (root[L"h"_k]({v_s, v_i, v_j, V(72)}) % V(4));
                        if(V(root[L"r"_k]({v_s, v_i, v_j, V(73)}) < V(0.55))){
                            V v_per = (V(1.4) + (root[L"r"_k]({v_s, v_i, v_j, V(74)}) * V(1.6)));
                            V v_u = ((v_env[L"lt"_k] / v_per) + root[L"r"_k]({v_s, v_i, v_j, V(75)}));
                            (v_turn += (V(std::floor((v_u).number())) + v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_u - V(std::floor((v_u).number()))) / V(0.3))})})));
                        }
                        V v_bg = v_cBg[(root[L"h"_k]({v_s, v_i, v_j, V(76)}) % V(3))];
                        V v_fg = v_cFg[(root[L"h"_k]({v_s, v_i, v_j, V(77)}) % V(3))];
                        if(V(v_fg == v_bg)){
                            (v_fg = v_sc[L"bg"_k]);
                        }
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {(v_px + ((v_i + V(0.5)) * v_tile)), (v_py + ((v_j + V(0.5)) * v_tile))});
                        (v_ctx.at(L"globalAlpha"_k) = v_out);
                        V v_t = (v_tile * v_e);
                        V v_hf = (v_t / V(2));
                        if(v_bg){
                            (v_ctx.at(L"fillStyle"_k) = v_bg);
                            v_ctx.invoke(L"fillRect"_k, {(-v_hf), (-v_hf), v_t, v_t});
                        }
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"rect"_k, {(-v_hf), (-v_hf), v_t, v_t});
                        v_ctx.invoke(L"clip"_k);
                        v_ctx.invoke(L"rotate"_k, {((v_turn * V(90)) * v_DEG)});
                        (v_ctx.at(L"fillStyle"_k) = v_fg);
                        v_ctx.invoke(L"beginPath"_k);
                        if(V(v_kind == L"quarter"_v)){
                            v_ctx.invoke(L"moveTo"_k, {(-v_hf), (-v_hf)});
                            v_ctx.invoke(L"arc"_k, {(-v_hf), (-v_hf), v_t, V(0), (V(90) * v_DEG)});
                        }else{
                            if(V(v_kind == L"half"_v)){
                                v_ctx.invoke(L"moveTo"_k, {(-v_hf), (-v_hf)});
                                v_ctx.invoke(L"arc"_k, {V(0), (-v_hf), v_hf, V(0), (V(180) * v_DEG)});
                            }else{
                                v_ctx.invoke(L"moveTo"_k, {(-v_hf), (-v_hf)});
                                v_ctx.invoke(L"lineTo"_k, {v_hf, (-v_hf)});
                                v_ctx.invoke(L"lineTo"_k, {(-v_hf), v_hf});
                            }
                        }
                        v_ctx.invoke(L"closePath"_k);
                        v_ctx.invoke(L"fill"_k);
                        v_ctx.invoke(L"restore"_k);
                    }
                }
                return {};
            })});
            V v_ax0 = (v_port ? (v_W * V(0.06)) : (v_Pm[L"side"_k] ? (v_W * V(0.05)) : (v_pw + (v_W * V(0.045)))));
            V v_ax1 = (v_port ? (v_W * V(0.94)) : (v_Pm[L"side"_k] ? ((v_W - v_pw) - (v_W * V(0.045))) : (v_W * V(0.95))));
            V v_ay0 = (v_port ? (v_Pm[L"side"_k] ? (v_H * V(0.06)) : (v_ph + (v_H * V(0.04)))) : (v_H * V(0.08)));
            V v_ay1 = (v_port ? (v_Pm[L"side"_k] ? ((v_H - v_ph) - (v_H * V(0.04))) : (v_H * V(0.94))) : (v_H * V(0.92)));
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], ((v_ax1 - v_ax0) * V(0.96)), ((v_ay1 - v_ay0) * V(0.7)), record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), V(4)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.26))});
            V v_edge = ([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_Pm[L"align"_k] == L"e"_v));
            V v_al = (v_edge ? (v_Pm[L"side"_k] ? L"right"_v : L"left"_v) : L"center"_v);
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_edge ? (v_Pm[L"side"_k] ? v_ax1 : v_ax0) : ((v_ax0 + v_ax1) / V(2)))}, {L"y"_k, ((v_ay0 + v_ay1) / V(2))}, {L"align"_k, v_al}, {L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    })});
    V v_DIA = record({{L"1"_k, list({V(1)})}, {L"2"_k, list({V(2)})}, {L"3"_k, list({V(3)})}, {L"4"_k, list({V(1), V(2), V(1)})}, {L"5"_k, list({V(1), V(3), V(1)})}, {L"6"_k, list({V(1), V(2), V(2), V(1)})}, {L"7"_k, list({V(2), V(3), V(2)})}, {L"8"_k, list({V(1), V(3), V(3), V(1)})}, {L"9"_k, list({V(2), V(5), V(2)})}, {L"10"_k, list({V(3), V(4), V(3)})}, {L"11"_k, list({V(3), V(5), V(3)})}, {L"12"_k, list({V(2), V(4), V(4), V(2)})}, {L"13"_k, list({V(1), V(3), V(5), V(3), V(1)})}, {L"14"_k, list({V(3), V(4), V(4), V(3)})}, {L"15"_k, list({V(1), V(4), V(5), V(4), V(1)})}, {L"16"_k, list({V(3), V(5), V(5), V(3)})}});
    V v_DIAW = assign({record(), v_DIA, record({{L"6"_k, list({V(1), V(4), V(1)})}, {L"9"_k, list({V(2), V(5), V(2)})}, {L"12"_k, list({V(3), V(6), V(3)})}, {L"14"_k, list({V(2), V(5), V(5), V(2)})}})});
    V v_TRI = record({{L"1"_k, list({V(1)})}, {L"2"_k, list({V(2)})}, {L"3"_k, list({V(1), V(2)})}, {L"4"_k, list({V(1), V(3)})}, {L"5"_k, list({V(2), V(3)})}, {L"6"_k, list({V(1), V(2), V(3)})}, {L"7"_k, list({V(3), V(4)})}, {L"8"_k, list({V(1), V(3), V(4)})}, {L"9"_k, list({V(2), V(3), V(4)})}, {L"10"_k, list({V(1), V(2), V(3), V(4)})}, {L"11"_k, list({V(2), V(4), V(5)})}, {L"12"_k, list({V(3), V(4), V(5)})}, {L"13"_k, list({V(1), V(3), V(4), V(5)})}, {L"14"_k, list({V(2), V(3), V(4), V(5)})}, {L"15"_k, list({V(1), V(2), V(3), V(4), V(5)})}, {L"16"_k, list({V(1), V(2), V(3), V(4), V(6)})}});
    V v_shapeRows = formula([=](Arguments args166) mutable -> V {
        V v_txt = args166[0];
        V v_table = args166[1];
        V v_rev = args166[2];
        if(v_isLatinT({v_txt})){
            return V(nullptr);
        }
        V v_a = flatten({v_txt.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})});
        V v_pat = v_table[v_a[L"length"_k]];
        if(V(!v_pat)){
            return V(nullptr);
        }
        if(v_rev){
            (v_pat = v_pat.invoke(L"slice"_k).invoke(L"reverse"_k));
        }
        V v_rows = list({});
        V v_k = V(0);
        V sourceentry167 = v_pat;
        for(V entry167 : sourceentry167.each()){
            verifyBudget();
            V v_c = entry167;
            v_rows.invoke(L"push"_k, {v_a.invoke(L"slice"_k, {v_k, (v_k + v_c)})});
            (v_k += v_c);
        }
        V v_bad = formula([=](Arguments args168) mutable -> V {
            V v_ch = args168[0];
            return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isSmallKana"_k]({v_ch});})(([&](V t)->V{return bool(t) ? V(!L"「『（(［【〈《“‘"_v.invoke(L"includes"_k, {v_ch})) : t;})(root[L"isPunct"_k]({v_ch}))));
        });
        for(V v_i = V(1); V(v_i < v_rows[L"length"_k]); (v_i++)){
            verifyBudget();
            while(([&](V t)->V{return bool(t) ? v_bad({v_rows[v_i][V(0)]}) : t;})(V(v_rows[v_i][L"length"_k] > V(1)))){
                verifyBudget();
                v_rows[(v_i - V(1))].invoke(L"push"_k, {v_rows[v_i].invoke(L"shift"_k)});
            }
        }
        return v_rows.invoke(L"map"_k, {formula([&](Arguments args169) mutable -> V {
            V v_r = args169[0];
            return v_r.invoke(L"join"_k, {L""_v});
        })});
    });
    v_reg({L"xbDiamond"_v, record({
        {L"name"_k, L"菱形組"_v},
        {L"en"_k, L"Diamond Setting"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args170) mutable -> V {
            V v_n = args170[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args171) mutable -> V {
            V v_rng = args171[0];
            V v_cut = args171[1];
            V v_st = args171[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"plate"_v, L"plate"_v, L"outline"_v})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"fg"_v})})}, {L"spin"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args172) mutable -> V {
            V v_env = args172[0];
            V item173 = v_base({v_env});
            V v_W = item173[L"W"_k];
            V v_H = item173[L"H"_k];
            V v_sc = item173[L"sc"_k];
            V v_Pm = item173[L"Pm"_k];
            V v_M = item173[L"M"_k];
            V v_txt = item173[L"txt"_k];
            V v_out = item173[L"out"_k];
            V v_lw = item173[L"lw"_k];
            V v_rows = ([&](V t)->V{return bool(t) ? t : v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.5)), (v_H * V(0.36)), record({{L"track"_k, V(0.04)}}), V(3)})[L"text"_k].invoke(L"split"_k, {L"\n"_v});})(v_shapeRows({v_txt, (V(v_W > (v_H * V(1.2))) ? v_DIAW : v_DIA)}));
            V v_Rn = v_rows[L"length"_k];
            V v_lead = V(1.16);
            V v_hw = v_rows.invoke(L"map"_k, {formula([&](Arguments args174) mutable -> V {
                V v_r = args174[0];
                return (root[L"measure"_k]({record({{L"text"_k, v_r}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, V(0.04)}})})[L"w"_k] / V(2));
            })});
            V v_b0 = ((((v_Rn * V(100)) * v_lead) / V(2)) + V(78));
            V v_a0 = maximum(flatten({v_hw.invoke(L"map"_k, {formula([&](Arguments args175) mutable -> V {
                V v_w = args175[0];
                V v_r = args175[1];
                return (v_w / (V(1) - ((((V(std::abs(((v_r - ((v_Rn - V(1)) / V(2)))).number())) * V(100)) * v_lead) + V(44)) / v_b0)));
            })})}).items());
            V v_k = minimum({((v_W * V(0.47)) / v_a0), ((v_H * V(0.465)) / v_b0), (v_M * V(0.0027))});
            V v_size = (V(100) * v_k);
            V v_a = (v_a0 * v_k);
            V v_b = (v_b0 * v_k);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))}), V(1.2)});
            V v_rot = (((V(1) - v_inE({v_env, V(0.6)})) * V(45)) * v_Pm[L"spin"_k]);
            V v_m = v_rotM({v_cx, v_cy, v_rot});
            V v_dia = formula([=](Arguments args176) mutable -> V {
                V v_s = args176[0];
                return list({list({v_cx, (v_cy - (v_b * v_s))}), list({(v_cx + (v_a * v_s)), v_cy}), list({v_cx, (v_cy + (v_b * v_s))}), list({(v_cx - (v_a * v_s)), v_cy})}).invoke(L"map"_k, {formula([&](Arguments args177) mutable -> V {
                    V v_p = args177[0];
                    return v_xfPt({v_m, v_p[V(0)], v_p[V(1)]});
                })});
            });
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_solid = V(v_Pm[L"style"_k] == L"plate"_v);
            V v_acc = v_accentOn({v_sc});
            if(V(v_e > V(0))){
                if(v_solid){
                    v_poly({v_env, v_dia({v_e}), v_plate, v_out});
                }else{
                    v_loop({v_env, v_dia({v_e}), v_sc[L"fg"_k], (v_lw * V(3)), v_out});
                }
                V v_g = (v_M * V(0.03));
                v_loop({v_env, v_dia({v_e}).invoke(L"map"_k, {formula([&](Arguments args178) mutable -> V {
                    V v_p = args178[0];
                    return list({(v_cx + ((v_p[V(0)] - v_cx) * (V(1) + (v_g / v_a)))), (v_cy + ((v_p[V(1)] - v_cy) * (V(1) + (v_g / v_b))))});
                })}), (v_solid ? v_plate : v_acc), (v_lw * V(2)), (v_out * V(0.8))});
                V v_q = v_inE({v_env, V(0.5), V(0.25)});
                list({list({(v_a + (v_g * V(2.2))), V(0)}), list({((-v_a) - (v_g * V(2.2))), V(0)})}).invoke(L"forEach"_k, {formula([&](Arguments args179) mutable -> V {
                    V v_d = args179[0];
                    if(([&](V t)->V{return bool(t) ? V((v_cx + v_d[V(0)]) < (v_W - v_g)) : t;})(V((v_cx + v_d[V(0)]) > v_g))){
                        v_disc({v_env, (v_cx + v_d[V(0)]), v_cy, ((v_M * V(0.008)) * v_q), v_acc, v_out});
                    }
                    return {};
                })});
            }
            V v_bb = V(nullptr);
            v_rows.invoke(L"forEach"_k, {formula([&](Arguments args180) mutable -> V {
                V v_r = args180[0];
                V v_i = args180[1];
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_r}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, (v_cy + (((v_i - ((v_Rn - V(1)) / V(2))) * v_size) * v_lead))}, {L"track"_k, V(0.04)}, {L"color"_k, (v_solid ? v_onCol({v_sc, v_plate}) : v_sc[L"fg"_k])}, {L"mi"_k, v_i}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xbShapeLens"_v, record({
        {L"name"_k, L"図形レンズ"_v},
        {L"en"_k, L"Shape Lenses"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"ae"_k, L"huge"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args181) mutable -> V {
            V v_n = args181[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args182) mutable -> V {
            V v_rng = args182[0];
            V v_cut = args182[1];
            V v_st = args182[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"ord"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"drift"_k, v_rng.invoke(L"range"_k, {V(0.5), V(1)})}, {L"sz"_k, v_rng.invoke(L"range"_k, {V(0.95), V(1.2)})}, {L"rot"_k, v_rng.invoke(L"range"_k, {(-V(20)), V(20)})}});
        })},
        {L"render"_k, formula([=](Arguments args183) mutable -> V {
            V v_env = args183[0];
            V item184 = v_base({v_env});
            V v_W = item184[L"W"_k];
            V v_H = item184[L"H"_k];
            V v_sc = item184[L"sc"_k];
            V v_Pm = item184[L"Pm"_k];
            V v_M = item184[L"M"_k];
            V v_txt = item184[L"txt"_k];
            V v_out = item184[L"out"_k];
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.88)), (v_H * V(0.54)), record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}}), V(3)});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.36))});
            V v_mk = formula([=](Arguments ) mutable -> V {
                return record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}});
            });
            V v_m = root[L"measure"_k]({v_mk({})});
            V v_t = v_env[L"ltb"_k];
            V v_bb = root[L"mainDraw"_k]({v_env, assign({v_mk({}), record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(2.5), (v_size * V(0.03))})}, {L"strokeColor"_k, v_sc[L"fg"_k]}})})});
            V v_perm = list({list({V(0), V(1), V(2)}), list({V(0), V(2), V(1)}), list({V(1), V(0), V(2)}), list({V(1), V(2), V(0)}), list({V(2), V(0), V(1)}), list({V(2), V(1), V(0)})})[(v_Pm[L"ord"_k] % V(6))];
            V v_cols = list({v_accentOn({v_sc}), v_pickPlate({v_sc, L"ink"_v}), v_pickPlate({v_sc, L"accent2"_v})});
            V v_fxs = list({V(0.16), V(0.5), V(0.84)});
            V v_rs = root[L"clamp"_k]({(maximum({(v_m[L"h"_k] * V(0.6)), (v_M * V(0.15))}) * v_Pm[L"sz"_k]), (v_M * V(0.12)), minimum({(v_M * V(0.3)), ((v_m[L"w"_k] * V(0.3)) + (v_M * V(0.06)))})});
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                V v_kind = v_perm[v_i];
                V v_p = (v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.05)) - (v_i * V(0.07))) / V(0.45))}), V(1.3)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                if(V(v_p <= V(0.01))){
                    continue;
                }
                V v_x = (((v_W / V(2)) + ((v_fxs[v_i] - V(0.5)) * v_m[L"w"_k])) + (((V(std::sin((((v_t * V(0.55)) + (v_i * V(2.1)))).number())) * v_M) * V(0.035)) * v_Pm[L"drift"_k]));
                V v_y = (((v_H / V(2)) + ((((v_i % V(2)) ? V(1) : (-V(1))) * v_m[L"h"_k]) * V(0.1))) + (((V(std::cos((((v_t * V(0.45)) + (v_i * V(1.3)))).number())) * v_M) * V(0.025)) * v_Pm[L"drift"_k]));
                V v_r = (v_rs * v_p);
                V v_pts = (V(v_kind == V(1)) ? v_ngon({v_x, (v_y + (v_r * V(0.12))), (v_r * V(1.25)), (v_r * V(1.25)), V(3), (((-V(90)) + (v_Pm[L"rot"_k] * V(0.4))) + (v_t * V(3)))}) : (V(v_kind == V(2)) ? v_rectPts({v_x, v_y, (v_r * V(1.7)), (v_r * V(1.7)), (v_Pm[L"rot"_k] + (v_t * V(2)))}) : V(nullptr)));
                V v_path = formula([=](Arguments args186) mutable -> V {
                    V v_c = args186[0];
                    return (v_pts ? v_pathPoly({v_c, v_pts}) : v_pathCirc({v_c, v_x, v_y, v_r}));
                });
                V v_col = v_cols[v_i];
                if(v_pts){
                    v_poly({v_env, v_pts, v_col, V(1)});
                }else{
                    v_disc({v_env, v_x, v_y, v_r, v_col, V(1)});
                }
                v_clipped({v_env, v_path, formula([=](Arguments ) mutable -> V {
                    return root[L"mainDraw"_k]({v_env, assign({v_mk({}), record({{L"color"_k, v_onCol({v_sc, v_col})}})})});
                })});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbConstruct"_v, record({
        {L"name"_k, L"斜め構成"_v},
        {L"en"_k, L"Slant Construction"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"diag"_v},
        {L"w"_k, V(1.1)},
        {L"treat"_k, L"safe"_v},
        {L"emph"_k, V(1.2)},
        {L"fits"_k, formula([=](Arguments args188) mutable -> V {
            V v_n = args188[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args189) mutable -> V {
            V v_rng = args189[0];
            V v_cut = args189[1];
            V v_st = args189[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({(-V(16)), (-V(12)), V(12), V(16)})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"fg"_v, L"accent"_v})})}, {L"wedge"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"circ"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"key"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}});
        })},
        {L"render"_k, formula([=](Arguments args190) mutable -> V {
            V v_env = args190[0];
            V item191 = v_base({v_env});
            V v_W = item191[L"W"_k];
            V v_H = item191[L"H"_k];
            V v_sc = item191[L"sc"_k];
            V v_Pm = item191[L"Pm"_k];
            V v_M = item191[L"M"_k];
            V v_port = item191[L"port"_k];
            V v_txt = item191[L"txt"_k];
            V v_out = item191[L"out"_k];
            V v_lw = item191[L"lw"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_lines = v_linesOf({v_txt, (v_port ? minimum({V(4), V(std::ceil(((v_n / V(4))).number()))}) : (V(v_n <= V(7)) ? V(1) : (V(v_n <= V(14)) ? V(2) : V(3))))}).invoke(L"split"_k, {L"\n"_v});
            V v_L = v_lines[L"length"_k];
            V v_size = minimum(flatten({list({(v_M * V(0.24))}), list({((v_H * V(0.5)) / (v_L * V(1.34)))}), v_lines.invoke(L"map"_k, {formula([&](Arguments args192) mutable -> V {
                V v_l = args192[0];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_W * (v_port ? V(0.76) : V(0.7))), v_M, record({{L"track"_k, V(0.02)}})});
            })})}).items());
            V v_h = (v_size * V(1.34));
            V v_ws = v_lines.invoke(L"map"_k, {formula([&](Arguments args193) mutable -> V {
                V v_l = args193[0];
                return root[L"measure"_k]({record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.02)}})})[L"w"_k];
            })});
            V v_mw = maximum(flatten({v_ws}).items());
            V v_xL = ((v_W / V(2)) - (v_mw / V(2)));
            V v_key = (V(v_L > V(1)) ? (v_Pm[L"key"_k] % v_L) : V(0));
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_acc = (V(v_accentOn({v_sc}) == v_plate) ? v_pickPlate({v_sc, L"fg"_v}) : v_accentOn({v_sc}));
            V v_yTop = ((v_H / V(2)) - ((v_L * v_h) / V(2)));
            V v_yBot = ((v_H / V(2)) + ((v_L * v_h) / V(2)));
            return v_withXf({v_env, v_rotM({(v_W / V(2)), (v_H / V(2)), v_Pm[L"ang"_k]}), formula([=](Arguments ) mutable -> V {
                V v_e0 = v_inE({v_env, V(0.5)});
                V v_e1 = v_inE({v_env, V(0.55), V(0.1)});
                V v_e2 = v_inE({v_env, V(0.6), V(0.18)});
                v_R({v_env, (v_xL - (v_size * V(0.62))), ((v_H / V(2)) - ((v_H * V(1.5)) * v_e1)), (v_size * V(0.16)), ((v_H * V(3)) * v_e1), v_sc[L"fg"_k], v_out});
                V v_kx1 = ((v_xL + v_ws[v_key]) + (v_size * V(0.4)));
                v_R({v_env, (-v_W), ((v_yTop + (v_key * v_h)) + (v_h * V(0.02))), ((v_kx1 + v_W) * v_e0), (v_h * V(0.96)), v_plate, v_out});
                if(v_Pm[L"wedge"_k]){
                    V v_ty = (v_yBot + (v_size * V(0.3)));
                    V v_tx = ((v_xL + (v_mw * V(0.15))) + ((V(1) - v_e2) * v_W));
                    v_poly({v_env, list({list({v_tx, (v_ty + (v_size * V(0.12)))}), list({((v_W * V(1.6)) + ((V(1) - v_e2) * v_W)), (v_ty - (v_size * V(0.05)))}), list({((v_W * V(1.6)) + ((V(1) - v_e2) * v_W)), (v_ty + (v_size * V(1.5)))})}), v_acc, v_out});
                }
                if(v_Pm[L"circ"_k]){
                    v_ringS({v_env, ((v_xL + v_mw) + (v_size * V(0.2))), (v_yTop - (v_size * V(0.75))), ((v_size * V(0.55)) * v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.2)) / V(0.4))}), V(1.5)})), v_sc[L"fg"_k], (v_lw * V(5)), v_out});
                }
                V v_bb = V(nullptr);
                v_lines.invoke(L"forEach"_k, {formula([&](Arguments args195) mutable -> V {
                    V v_l = args195[0];
                    V v_i = args195[1];
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_xL}, {L"y"_k, (v_yTop + ((v_i + V(0.5)) * v_h))}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.02)}, {L"color"_k, (V(v_i == v_key) ? v_onCol({v_sc, v_plate}) : v_sc[L"fg"_k])}, {L"mi"_k, v_i}})})}));
                    return {};
                })});
                return v_bb;
            })});
        })}
    })});
    v_reg({L"xbGolden"_v, record({
        {L"name"_k, L"黄金分割"_v},
        {L"en"_k, L"Golden Section"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args196) mutable -> V {
            V v_n = args196[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args197) mutable -> V {
            V v_rng = args197[0];
            V v_cut = args197[1];
            V v_st = args197[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"fh"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"fv"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"fill"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(2), V(3)})})}, {L"spiral"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}});
        })},
        {L"render"_k, formula([=](Arguments args198) mutable -> V {
            V v_env = args198[0];
            V item199 = v_base({v_env});
            V v_W = item199[L"W"_k];
            V v_H = item199[L"H"_k];
            V v_sc = item199[L"sc"_k];
            V v_Pm = item199[L"Pm"_k];
            V v_M = item199[L"M"_k];
            V v_port = item199[L"port"_k];
            V v_txt = item199[L"txt"_k];
            V v_out = item199[L"out"_k];
            V v_lw = item199[L"lw"_k];
            V v_Wc = (v_port ? v_H : v_W);
            V v_Hc = (v_port ? v_W : v_H);
            V v_PHI = V(1.618034);
            V v_s0 = minimum({(v_Hc * V(0.86)), ((v_Wc * V(0.9)) / v_PHI)});
            V v_fh = (v_Pm[L"fh"_k] ? (-V(1)) : V(1));
            V v_fv = (v_Pm[L"fv"_k] ? (-V(1)) : V(1));
            V v_tx = (v_Pm[L"fh"_k] ? v_Wc : V(0));
            V v_ty = (v_Pm[L"fv"_k] ? v_Hc : V(0));
            V v_m = (v_port ? list({V(0), v_fh, v_fv, V(0), v_ty, v_tx}) : list({v_fh, V(0), V(0), v_fv, v_tx, v_ty}));
            V v_sq = list({});
            V v_x = ((v_Wc - (v_s0 * v_PHI)) / V(2));
            V v_y = ((v_Hc - v_s0) / V(2));
            V v_w = (v_s0 * v_PHI);
            V v_h = v_s0;
            for(V v_k = V(0); V(v_k < V(7)); (v_k++)){
                verifyBudget();
                V v_d = (v_k % V(4));
                V v_s;
                if(V(v_d == V(0))){
                    (v_s = v_h);
                    v_sq.invoke(L"push"_k, {record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"s"_k, v_s}, {L"cx"_k, (v_x + v_s)}, {L"cy"_k, (v_y + v_s)}, {L"a"_k, V(180)}})});
                    (v_x += v_s);
                    (v_w -= v_s);
                }else{
                    if(V(v_d == V(1))){
                        (v_s = v_w);
                        v_sq.invoke(L"push"_k, {record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"s"_k, v_s}, {L"cx"_k, v_x}, {L"cy"_k, (v_y + v_s)}, {L"a"_k, V(270)}})});
                        (v_y += v_s);
                        (v_h -= v_s);
                    }else{
                        if(V(v_d == V(2))){
                            (v_s = v_h);
                            v_sq.invoke(L"push"_k, {record({{L"x"_k, ((v_x + v_w) - v_s)}, {L"y"_k, v_y}, {L"s"_k, v_s}, {L"cx"_k, ((v_x + v_w) - v_s)}, {L"cy"_k, v_y}, {L"a"_k, V(0)}})});
                            (v_w -= v_s);
                        }else{
                            (v_s = v_w);
                            v_sq.invoke(L"push"_k, {record({{L"x"_k, v_x}, {L"y"_k, ((v_y + v_h) - v_s)}, {L"s"_k, v_s}, {L"cx"_k, (v_x + v_w)}, {L"cy"_k, ((v_y + v_h) - v_s)}, {L"a"_k, V(90)}})});
                            (v_h -= v_s);
                        }
                    }
                }
            }
            V v_e = v_inE({v_env, V(1)});
            V v_acc = v_accentOn({v_sc});
            v_mainOnly({v_env, formula([=](Arguments args200) mutable -> V {
                V v_ctx = args200[0];
                v_ctx.invoke(L"transform"_k, {v_m[V(0)], v_m[V(1)], v_m[V(2)], v_m[V(3)], v_m[V(4)], v_m[V(5)]});
                v_sq.invoke(L"forEach"_k, {formula([&](Arguments args201) mutable -> V {
                    V v_q = args201[0];
                    V v_k = args201[1];
                    V v_a = (v_out * root[L"clamp"_k]({((v_env[L"lt"_k] - (v_k * V(0.06))) / V(0.25))}));
                    if(V(v_a <= V(0))){
                        return V{};
                    }
                    if(V(v_k == v_Pm[L"fill"_k])){
                        (v_ctx.at(L"globalAlpha"_k) = v_a);
                        (v_ctx.at(L"fillStyle"_k) = v_acc);
                        v_ctx.invoke(L"fillRect"_k, {v_q[L"x"_k], v_q[L"y"_k], v_q[L"s"_k], v_q[L"s"_k]});
                    }else{
                        if(V(v_k == (v_Pm[L"fill"_k] + V(2)))){
                            (v_ctx.at(L"globalAlpha"_k) = v_a);
                            (v_ctx.at(L"fillStyle"_k) = v_pickPlate({v_sc, L"ink"_v}));
                            v_ctx.invoke(L"fillRect"_k, {v_q[L"x"_k], v_q[L"y"_k], v_q[L"s"_k], v_q[L"s"_k]});
                        }
                    }
                    (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.75)));
                    (v_ctx.at(L"strokeStyle"_k) = v_sc[L"sub"_k]);
                    (v_ctx.at(L"lineWidth"_k) = (v_lw * V(1.5)));
                    v_ctx.invoke(L"strokeRect"_k, {v_q[L"x"_k], v_q[L"y"_k], v_q[L"s"_k], v_q[L"s"_k]});
                    return {};
                })});
                if(v_Pm[L"spiral"_k]){
                    (v_ctx.at(L"globalAlpha"_k) = v_out);
                    (v_ctx.at(L"strokeStyle"_k) = v_sc[L"fg"_k]);
                    (v_ctx.at(L"lineWidth"_k) = (v_lw * V(2.5)));
                    v_ctx.invoke(L"beginPath"_k);
                    v_sq.invoke(L"forEach"_k, {formula([&](Arguments args202) mutable -> V {
                        V v_q = args202[0];
                        V v_k = args202[1];
                        V v_f = root[L"clamp"_k]({((v_e * V(7)) - v_k)});
                        if(V(v_f > V(0))){
                            v_ctx.invoke(L"arc"_k, {v_q[L"cx"_k], v_q[L"cy"_k], v_q[L"s"_k], (v_q[L"a"_k] * v_DEG), ((v_q[L"a"_k] + (V(90) * v_f)) * v_DEG)});
                        }
                        return {};
                    })});
                    v_ctx.invoke(L"stroke"_k);
                }
                return {};
            })});
            V v_c = v_xfPt({v_m, (v_sq[V(0)][L"x"_k] + (v_s0 / V(2))), (v_sq[V(0)][L"y"_k] + (v_s0 / V(2)))});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], (v_s0 * V(0.86)), (v_s0 * V(0.6)), record({{L"lead"_k, V(1.22)}, {L"track"_k, V(0.03)}}), V(4)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.24))});
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_c[V(0)]}, {L"y"_k, v_c[V(1)]}, {L"lead"_k, V(1.22)}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    })});
    v_reg({L"xbVenn"_v, record({
        {L"name"_k, L"ベン図"_v},
        {L"en"_k, L"Venn Diagram"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"calm"_v})},
        {L"ae"_k, L"circle"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args203) mutable -> V {
            V v_n = args203[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args204) mutable -> V {
            V v_rng = args204[0];
            V v_cut = args204[1];
            V v_st = args204[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"swap"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"second"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"fg"_v})})}, {L"ol"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args205) mutable -> V {
            V v_env = args205[0];
            V item206 = v_base({v_env});
            V v_W = item206[L"W"_k];
            V v_H = item206[L"H"_k];
            V v_sc = item206[L"sc"_k];
            V v_Pm = item206[L"Pm"_k];
            V v_M = item206[L"M"_k];
            V v_port = item206[L"port"_k];
            V v_txt = item206[L"txt"_k];
            V v_out = item206[L"out"_k];
            V v_lw = item206[L"lw"_k];
            V v_l2 = v_linesOf({v_txt, V(2)}).invoke(L"split"_k, {L"\n"_v});
            V v_g2 = v_l2.invoke(L"map"_k, {formula([&](Arguments args207) mutable -> V {
                V v_l = args207[0];
                return root[L"glyphCount"_k]({v_l});
            })});
            V v_parts = (V(v_l2[L"length"_k] >= V(2)) ? list({v_l2[V(0)], v_l2.invoke(L"slice"_k, {V(1)}).invoke(L"join"_k, {(v_isLatinT({v_txt}) ? L" "_v : L""_v)})}) : list({v_txt}));
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V((minimum(flatten({v_g2}).items()) / maximum(flatten({v_g2}).items())) < V(0.3));})(V(v_l2[L"length"_k] != V(2))) : t;})(V(!v_isLatinT({v_txt})))){
                V v_a = flatten({v_txt.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})});
                V v_c = round((v_a[L"length"_k] / V(2)));
                while(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_a[v_c] == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isSmallKana"_k]({v_a[v_c]});})(v_closeP({v_a[v_c]}))) : t;})(V(v_c < (v_a[L"length"_k] - V(1))))){
                    verifyBudget();
                    (v_c++);
                }
                (v_parts = (([&](V t)->V{return bool(t) ? V(v_c < v_a[L"length"_k]) : t;})(V(v_c > V(0))) ? list({v_a.invoke(L"slice"_k, {V(0), v_c}).invoke(L"join"_k, {L""_v}), v_a.invoke(L"slice"_k, {v_c}).invoke(L"join"_k, {L""_v})}) : list({v_txt})));
            }
            V v_two = V(v_parts[L"length"_k] == V(2));
            V v_Rr = (v_port ? minimum({(v_W * V(0.42)), (v_H * V(0.26))}) : minimum({(v_H * V(0.42)), (v_W * V(0.26))}));
            V v_d = (v_Rr * V(0.74));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_c1 = (v_port ? list({v_cx, (v_cy - v_d)}) : list({(v_cx - v_d), v_cy}));
            V v_c2 = (v_port ? list({v_cx, (v_cy + v_d)}) : list({(v_cx + v_d), v_cy}));
            V v_colA = v_pickPlate({v_sc, L"ink"_v});
            V v_colB = v_pickPlate({v_sc, v_Pm[L"second"_k]});
            if(V(v_colA == v_colB)){
                (v_colB = v_pickPlate({v_sc, L"fg"_v}));
            }
            if(v_Pm[L"swap"_k]){
                V v_t = v_colA;
                (v_colA = v_colB);
                (v_colB = v_t);
            }
            V v_e1 = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))}), V(1.3)});
            V v_e2 = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.5))}), V(1.3)});
            v_disc({v_env, v_c1[V(0)], v_c1[V(1)], (v_Rr * v_e1), v_colA, v_out});
            if(v_two){
                v_disc({v_env, v_c2[V(0)], v_c2[V(1)], (v_Rr * v_e2), v_colB, v_out});
                V v_lens = root[L"mix"_k]({v_colA, v_colB, V(0.5)});
                if(([&](V t)->V{return bool(t) ? V(v_e2 > V(0)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                    v_clipped({v_env, formula([=](Arguments args208) mutable -> V {
                        V v_c = args208[0];
                        return v_pathCirc({v_c, v_c1[V(0)], v_c1[V(1)], (v_Rr * v_e1)});
                    }), formula([=](Arguments ) mutable -> V {
                        return v_disc({v_env, v_c2[V(0)], v_c2[V(1)], (v_Rr * v_e2), (V(root[L"contrast"_k]({v_lens, v_colA}) > V(1.15)) ? v_lens : v_sc[L"bg"_k]), v_out});
                    })});
                }
            }else{
                v_ringS({v_env, v_c2[V(0)], v_c2[V(1)], (v_Rr * v_e2), v_sc[L"fg"_k], (v_lw * V(3)), v_out});
            }
            if(v_Pm[L"ol"_k]){
                v_ringS({v_env, v_c1[V(0)], v_c1[V(1)], ((v_Rr * v_e1) + (v_M * V(0.018))), v_sc[L"sub"_k], (v_lw * V(1.5)), (V(0.6) * v_out)});
                if(v_two){
                    v_ringS({v_env, v_c2[V(0)], v_c2[V(1)], ((v_Rr * v_e2) + (v_M * V(0.018))), v_sc[L"sub"_k], (v_lw * V(1.5)), (V(0.6) * v_out)});
                }
            }
            V v_o = record({{L"lead"_k, V(1.18)}, {L"track"_k, V(0.02)}});
            V v_bw = (v_Rr * V(1.2));
            V v_bh = (v_Rr * V(1));
            V v_size = minimum(flatten({list({(v_M * V(0.2))}), v_parts.invoke(L"map"_k, {formula([&](Arguments args210) mutable -> V {
                V v_p = args210[0];
                return v_fitBox({v_p, v_Pm[L"font"_k], v_bw, v_bh, v_o, V(3)})[L"size"_k];
            })})}).items());
            V v_fs = v_parts.invoke(L"map"_k, {formula([&](Arguments args211) mutable -> V {
                V v_p = args211[0];
                for(V v_L = V(1); V(v_L <= V(3)); (v_L++)){
                    verifyBudget();
                    V v_t = v_linesOf({v_p, v_L});
                    if(V(root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], v_bw, v_bh, v_o}) >= (v_size * V(0.995)))){
                        return record({{L"text"_k, v_t}});
                    }
                }
                return v_fitBox({v_p, v_Pm[L"font"_k], v_bw, v_bh, v_o, V(3)});
            })});
            V v_bb = V(nullptr);
            v_parts.invoke(L"forEach"_k, {formula([&](Arguments args212) mutable -> V {
                V v_p = args212[0];
                V v_i = args212[1];
                V v_c = (v_i ? v_c2 : v_c1);
                V v_sh = (v_two ? ((v_Rr * V(0.26)) * (v_i ? V(1) : (-V(1)))) : V(0));
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_fs[v_i][L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_c[V(0)] + (v_port ? V(0) : v_sh))}, {L"y"_k, (v_c[V(1)] + (v_port ? v_sh : V(0)))}, {L"color"_k, v_onCol({v_sc, (v_i ? v_colB : v_colA)})}, {L"mi"_k, (v_i * V(2))}}), v_o})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xbSlitDisc"_v, record({
        {L"name"_k, L"割れ円"_v},
        {L"en"_k, L"Split Disc"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v})},
        {L"ae"_k, L"circle"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args213) mutable -> V {
            V v_n = args213[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args214) mutable -> V {
            V v_rng = args214[0];
            V v_cut = args214[1];
            V v_st = args214[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"cols"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}, {L"shift"_k, v_rng.invoke(L"range"_k, {V(0.22), V(0.5)})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args215) mutable -> V {
            V v_env = args215[0];
            V item216 = v_base({v_env});
            V v_W = item216[L"W"_k];
            V v_H = item216[L"H"_k];
            V v_sc = item216[L"sc"_k];
            V v_Pm = item216[L"Pm"_k];
            V v_M = item216[L"M"_k];
            V v_port = item216[L"port"_k];
            V v_txt = item216[L"txt"_k];
            V v_out = item216[L"out"_k];
            V v_lw = item216[L"lw"_k];
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.88)), (v_H * (v_port ? V(0.22) : V(0.3))), record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.03)}}), (v_port ? V(3) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.26))});
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_gap = (v_m[L"h"_k] + (v_size * V(0.5)));
            V v_Rr = maximum({(v_M * V(0.16)), minimum({(v_M * V(0.42)), ((v_H * V(0.47)) - (v_gap / V(2))), (v_W * V(0.36))})});
            V v_eR = v_inE({v_env, V(0.4)});
            V v_eG = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.08)) / V(0.5))})}) * (V(1) - (V(0.6) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_g = ((v_gap / V(2)) * v_eG);
            V v_sh = (((v_Rr * v_Pm[L"shift"_k]) * v_Pm[L"dir"_k]) * v_eG);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_pal = list({list({v_accentOn({v_sc}), v_pickPlate({v_sc, L"ink"_v})}), list({v_pickPlate({v_sc, L"ink"_v}), v_accentOn({v_sc})}), list({v_pickPlate({v_sc, L"fg"_v}), v_accentOn({v_sc})})})[(v_Pm[L"cols"_k] % V(3))];
            v_sector({v_env, (v_cx - v_sh), (v_cy - v_g), V(0), (v_Rr * v_eR), V(180), V(360), v_pal[V(0)], v_out});
            v_sector({v_env, (v_cx + v_sh), (v_cy + v_g), V(0), (v_Rr * v_eR), V(0), V(180), v_pal[V(1)], v_out});
            if(v_Pm[L"rule"_k]){
                V v_k = ((v_Rr * V(1.35)) * v_eG);
                v_Ln({v_env, ((v_cx - v_sh) - v_k), (v_cy - v_g), ((v_cx - v_sh) + v_k), (v_cy - v_g), v_sc[L"sub"_k], (v_lw * V(1.5)), (V(0.7) * v_out)});
                v_Ln({v_env, ((v_cx + v_sh) - v_k), (v_cy + v_g), ((v_cx + v_sh) + v_k), (v_cy + v_g), v_sc[L"sub"_k], (v_lw * V(1.5)), (V(0.7) * v_out)});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xbDial"_v, record({
        {L"name"_k, L"文字盤"_v},
        {L"en"_k, L"Dial Face"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"pop"_v})},
        {L"ae"_k, L"ring"_v},
        {L"w"_k, V(0.6)},
        {L"fits"_k, formula([=](Arguments args217) mutable -> V {
            V v_n = args217[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args218) mutable -> V {
            V v_rng = args218[0];
            V v_cut = args218[1];
            V v_st = args218[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"ticks"_k, v_rng.invoke(L"pick"_k, {list({V(60), V(48), V(72)})})}, {L"hub"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"inner"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args219) mutable -> V {
            V v_env = args219[0];
            V item220 = v_base({v_env});
            V v_W = item220[L"W"_k];
            V v_H = item220[L"H"_k];
            V v_sc = item220[L"sc"_k];
            V v_cut = item220[L"cut"_k];
            V v_Pm = item220[L"Pm"_k];
            V v_M = item220[L"M"_k];
            V v_txt = item220[L"txt"_k];
            V v_out = item220[L"out"_k];
            V v_lw = item220[L"lw"_k];
            V v_sl = v_slotsOf({v_txt});
            V v_N = v_sl[L"length"_k];
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_gs = minimum({(v_M * V(0.15)), ((((v_TAU * v_M) * V(0.33)) / v_N) * V(0.72))});
            V v_Rg = ((v_M * V(0.44)) - (v_gs * V(0.82)));
            V v_Ro = (v_Rg + (v_gs * V(0.82)));
            V v_e = v_inE({v_env, V(0.7)});
            V v_acc = v_accentOn({v_sc});
            v_ringS({v_env, v_cx, v_cy, (v_Ro * (V(0.8) + (V(0.2) * v_e))), v_sc[L"fg"_k], (v_lw * V(2.5)), (v_out * v_e)});
            if(v_Pm[L"inner"_k]){
                v_ringS({v_env, v_cx, v_cy, ((v_Rg - (v_gs * V(0.8))) * v_e), v_sc[L"sub"_k], (v_lw * V(1.5)), (V(0.6) * v_out)});
            }
            v_mainOnly({v_env, formula([=](Arguments args221) mutable -> V {
                V v_ctx = args221[0];
                (v_ctx.at(L"globalAlpha"_k) = (V(0.8) * v_out));
                (v_ctx.at(L"strokeStyle"_k) = v_sc[L"sub"_k]);
                (v_ctx.at(L"lineWidth"_k) = (v_lw * V(2)));
                v_ctx.invoke(L"beginPath"_k);
                V v_T = v_Pm[L"ticks"_k];
                for(V v_i = V(0); V(v_i < (v_T * v_e)); (v_i++)){
                    verifyBudget();
                    V v_a = ((((v_i / v_T) * V(360)) - V(90)) * v_DEG);
                    V v_r1 = (v_Ro + (v_M * ((v_i % (v_T / V(12))) ? V(0.011) : V(0.024))));
                    v_ctx.invoke(L"moveTo"_k, {(v_cx + (V(std::cos((v_a).number())) * (v_Ro + (v_M * V(0.004))))), (v_cy + (V(std::sin((v_a).number())) * (v_Ro + (v_M * V(0.004)))))});
                    v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a).number())) * v_r1)), (v_cy + (V(std::sin((v_a).number())) * v_r1))});
                }
                v_ctx.invoke(L"stroke"_k);
                return {};
            })});
            V v_hold = maximum({V(0.05), ((v_cut[L"dur"_k] - v_cut[L"inDur"_k]) - v_cut[L"outDur"_k])});
            V v_pr = v_E[L"inOutSine"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_cut[L"inDur"_k] * V(0.8))) / v_hold)})});
            V v_pos = (v_pr * (v_N - V(1)));
            V v_cur = round(v_pos);
            V v_ha = (((-V(90)) + ((v_pos * V(360)) / v_N)) * v_DEG);
            V v_hl = ((v_Rg - (v_gs * V(0.72))) * v_e);
            V v_hw = (v_M * V(0.012));
            V v_ca = V(std::cos((v_ha).number()));
            V v_sa = V(std::sin((v_ha).number()));
            v_poly({v_env, list({list({((v_cx - (v_sa * v_hw)) - ((v_ca * v_hw) * V(2))), ((v_cy + (v_ca * v_hw)) - ((v_sa * v_hw) * V(2)))}), list({(v_cx + (v_ca * v_hl)), (v_cy + (v_sa * v_hl))}), list({((v_cx + (v_sa * v_hw)) - ((v_ca * v_hw) * V(2))), ((v_cy - (v_ca * v_hw)) - ((v_sa * v_hw) * V(2)))})}), v_acc, v_out});
            v_disc({v_env, v_cx, v_cy, ((v_M * V(0.022)) * v_e), v_sc[L"fg"_k], v_out});
            if(v_Pm[L"hub"_k]){
                v_ringS({v_env, v_cx, v_cy, ((v_M * V(0.04)) * v_e), v_sc[L"fg"_k], (v_lw * V(2)), v_out});
            }
            v_poly({v_env, list({list({(v_cx - (v_M * V(0.012))), ((v_cy - v_Ro) - (v_M * V(0.045)))}), list({(v_cx + (v_M * V(0.012))), ((v_cy - v_Ro) - (v_M * V(0.045)))}), list({v_cx, ((v_cy - v_Ro) - (v_M * V(0.027)))})}), v_acc, (v_out * v_e)});
            V v_bb = V(nullptr);
            v_sl.invoke(L"forEach"_k, {formula([&](Arguments args222) mutable -> V {
                V v_ch = args222[0];
                V v_i = args222[1];
                if(v_isSp({v_ch})){
                    return V{};
                }
                V v_a = (((-V(90)) + ((v_i * V(360)) / v_N)) * v_DEG);
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_gs}, {L"x"_k, (v_cx + (V(std::cos((v_a).number())) * v_Rg))}, {L"y"_k, (v_cy + (V(std::sin((v_a).number())) * v_Rg))}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_env[L"lt"_k] > v_cut[L"inDur"_k]) : t;})(V(v_i == v_cur)) ? v_acc : v_sc[L"fg"_k])}, {L"mi"_k, (v_i * V(0.6))}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xbCrosshair"_v, record({
        {L"name"_k, L"照準"_v},
        {L"en"_k, L"Crosshair"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"calm"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args223) mutable -> V {
            V v_n = args223[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args224) mutable -> V {
            V v_rng = args224[0];
            V v_cut = args224[1];
            V v_st = args224[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"body"_v})})})}, {L"qx"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1)})})}, {L"qy"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1)})})}, {L"fr"_k, v_rng.invoke(L"range"_k, {V(0.22), V(0.3)})}, {L"pulse"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"marks"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args225) mutable -> V {
            V v_env = args225[0];
            V item226 = v_base({v_env});
            V v_W = item226[L"W"_k];
            V v_H = item226[L"H"_k];
            V v_sc = item226[L"sc"_k];
            V v_Pm = item226[L"Pm"_k];
            V v_M = item226[L"M"_k];
            V v_port = item226[L"port"_k];
            V v_txt = item226[L"txt"_k];
            V v_out = item226[L"out"_k];
            V v_lw = item226[L"lw"_k];
            V v_ls = item226[L"ls"_k];
            V v_fxr = (v_port ? (v_Pm[L"fr"_k] * V(0.9)) : v_Pm[L"fr"_k]);
            V v_fyr = (v_port ? (v_Pm[L"fr"_k] * V(0.8)) : (v_Pm[L"fr"_k] * V(1.05)));
            V v_px = (v_W * (v_Pm[L"qx"_k] ? (V(1) - v_fxr) : v_fxr));
            V v_py = (v_H * (v_Pm[L"qy"_k] ? (V(1) - v_fyr) : v_fyr));
            V v_gp = (v_M * V(0.05));
            V v_x0 = (v_Pm[L"qx"_k] ? (v_W * V(0.05)) : (v_px + v_gp));
            V v_x1 = (v_Pm[L"qx"_k] ? (v_px - v_gp) : (v_W * V(0.95)));
            V v_y0 = (v_Pm[L"qy"_k] ? (v_H * V(0.06)) : (v_py + v_gp));
            V v_y1 = (v_Pm[L"qy"_k] ? (v_py - v_gp) : (v_H * V(0.94)));
            V v_e = v_inE({v_env, V(0.7)});
            V v_acc = v_accentOn({v_sc});
            v_Ln({v_env, (v_px - (v_px * v_e)), v_py, (v_px + ((v_W - v_px) * v_e)), v_py, v_sc[L"fg"_k], (v_lw * V(2)), (V(0.85) * v_out)});
            v_Ln({v_env, v_px, (v_py - (v_py * v_e)), v_px, (v_py + ((v_H - v_py) * v_e)), v_sc[L"fg"_k], (v_lw * V(2)), (V(0.85) * v_out)});
            v_mainOnly({v_env, formula([=](Arguments args227) mutable -> V {
                V v_ctx = args227[0];
                (v_ctx.at(L"globalAlpha"_k) = (V(0.7) * v_out));
                (v_ctx.at(L"strokeStyle"_k) = v_sc[L"sub"_k]);
                (v_ctx.at(L"lineWidth"_k) = (v_lw * V(1.5)));
                v_ctx.invoke(L"beginPath"_k);
                V v_st = (v_M * V(0.04));
                V v_kx = V(std::ceil(((v_W / v_st)).number()));
                V v_ky = V(std::ceil(((v_H / v_st)).number()));
                for(V v_i = (-v_kx); V(v_i <= v_kx); (v_i++)){
                    verifyBudget();
                    V v_x = (v_px + (v_i * v_st));
                    if(([&](V t)->V{return bool(t) ? t : V(V(std::abs((v_i).number())) > (v_kx * v_e));})(([&](V t)->V{return bool(t) ? t : V(v_x > v_W);})(([&](V t)->V{return bool(t) ? t : V(v_x < V(0));})(V(!v_i))))){
                        continue;
                    }
                    V v_t = (v_M * ((v_i % V(5)) ? V(0.007) : V(0.016)));
                    v_ctx.invoke(L"moveTo"_k, {v_x, (v_py - v_t)});
                    v_ctx.invoke(L"lineTo"_k, {v_x, (v_py + v_t)});
                }
                for(V v_i = (-v_ky); V(v_i <= v_ky); (v_i++)){
                    verifyBudget();
                    V v_y = (v_py + (v_i * v_st));
                    if(([&](V t)->V{return bool(t) ? t : V(V(std::abs((v_i).number())) > (v_ky * v_e));})(([&](V t)->V{return bool(t) ? t : V(v_y > v_H);})(([&](V t)->V{return bool(t) ? t : V(v_y < V(0));})(V(!v_i))))){
                        continue;
                    }
                    V v_t = (v_M * ((v_i % V(5)) ? V(0.007) : V(0.016)));
                    v_ctx.invoke(L"moveTo"_k, {(v_px - v_t), v_y});
                    v_ctx.invoke(L"lineTo"_k, {(v_px + v_t), v_y});
                }
                v_ctx.invoke(L"stroke"_k);
                return {};
            })});
            v_ringS({v_env, v_px, v_py, ((v_M * V(0.034)) * v_e), v_sc[L"fg"_k], (v_lw * V(2.5)), v_out});
            v_ringS({v_env, v_px, v_py, ((v_M * V(0.085)) * v_e), v_acc, (v_lw * V(2)), v_out});
            v_disc({v_env, v_px, v_py, ((v_M * V(0.009)) * v_e), v_acc, v_out});
            if(v_Pm[L"pulse"_k]){
                V v_f = ((v_env[L"ltb"_k] * V(0.55)) % V(1));
                v_ringS({v_env, v_px, v_py, (v_M * (V(0.085) + (V(0.2) * v_f))), v_acc, (v_lw * V(1.5)), ((((V(1) - v_f) * V(0.6)) * v_out) * v_e)});
            }
            V v_sx = (v_Pm[L"qx"_k] ? V(1) : (-V(1)));
            V v_sy = (v_Pm[L"qy"_k] ? V(1) : (-V(1)));
            V v_la = (v_out * v_inC({v_env, V(0.3), V(0.3)}));
            v_label({v_env, (L"X "_v + (v_px / v_W).invoke(L"toFixed"_k, {V(3)})), (v_px + ((v_sx * v_M) * V(0.11))), (v_py + ((v_sy * v_ls) * V(1.5))), record({{L"align"_k, (v_Pm[L"qx"_k] ? L"left"_v : L"right"_v)}, {L"alpha"_k, v_la}})});
            v_label({v_env, (L"Y "_v + (v_py / v_H).invoke(L"toFixed"_k, {V(3)})), (v_px + ((v_sx * v_M) * V(0.11))), (v_py + ((v_sy * v_ls) * V(3.1))), record({{L"align"_k, (v_Pm[L"qx"_k] ? L"left"_v : L"right"_v)}, {L"alpha"_k, v_la}})});
            V v_f = v_fitBox({v_txt, v_Pm[L"font"_k], ((v_x1 - v_x0) * V(0.9)), ((v_y1 - v_y0) * V(0.72)), record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), V(4)});
            V v_size = minimum({v_f[L"size"_k], (v_M * V(0.26))});
            V v_it = record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_x0 + v_x1) / V(2))}, {L"y"_k, ((v_y0 + v_y1) / V(2))}, {L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}});
            if(v_Pm[L"marks"_k]){
                V v_m = root[L"measure"_k]({v_it});
                V v_bx = ((v_m[L"w"_k] / V(2)) + (v_size * V(0.35)));
                V v_by = ((v_m[L"h"_k] / V(2)) + (v_size * V(0.3)));
                V v_k = ((v_size * V(0.32)) * v_inE({v_env, V(0.5), V(0.2)}));
                list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})}).invoke(L"forEach"_k, {formula([&](Arguments args228) mutable -> V {
                    V v_c = args228[0];
                    return v_env.invoke(L"line"_k, {list({list({(v_it[L"x"_k] + (v_c[V(0)] * v_bx)), (v_it[L"y"_k] + (v_c[V(1)] * (v_by - v_k)))}), list({(v_it[L"x"_k] + (v_c[V(0)] * v_bx)), (v_it[L"y"_k] + (v_c[V(1)] * v_by))}), list({(v_it[L"x"_k] + (v_c[V(0)] * (v_bx - v_k))), (v_it[L"y"_k] + (v_c[V(1)] * v_by))})}), v_acc, (v_lw * V(2.5)), v_out, V(false)});
                })});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xbStripeDisc"_v, record({
        {L"name"_k, L"縞の円"_v},
        {L"en"_k, L"Striped Disc"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"ae"_k, L"circle"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args229) mutable -> V {
            V v_n = args229[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args230) mutable -> V {
            V v_rng = args230[0];
            V v_cut = args230[1];
            V v_st = args230[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"ink"_v, L"fg"_v})})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({V(0.08), V(0.18), V(0.28)})})}, {L"off"_k, v_rng.invoke(L"range"_k, {(-V(0.06)), V(0.06)})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(5), V(6), V(7)})})}, {L"up"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"render"_k, formula([=](Arguments args231) mutable -> V {
            V v_env = args231[0];
            V item232 = v_base({v_env});
            V v_W = item232[L"W"_k];
            V v_H = item232[L"H"_k];
            V v_sc = item232[L"sc"_k];
            V v_Pm = item232[L"Pm"_k];
            V v_M = item232[L"M"_k];
            V v_port = item232[L"port"_k];
            V v_txt = item232[L"txt"_k];
            V v_out = item232[L"out"_k];
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.88)), (v_H * (v_port ? V(0.2) : V(0.26))), record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.03)}}), (v_port ? V(3) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.24))});
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"x"_k, (v_W / V(2))}});
            V v_m = root[L"measure"_k]({v_it});
            V v_Rr = (v_M * V(0.43));
            V v_cx = ((v_W / V(2)) + (v_Pm[L"off"_k] * v_W));
            V v_cy = (v_H / V(2));
            V v_dir = (v_Pm[L"up"_k] ? (-V(1)) : V(1));
            V v_ty = (v_cy + ((v_dir * v_Rr) * v_Pm[L"pos"_k]));
            V v_gh = ((v_m[L"h"_k] / V(2)) + (v_size * V(0.24)));
            (v_it.at(L"y"_k) = v_ty);
            V v_e = v_inE({v_env, V(0.6)});
            V v_col = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            v_mainOnly({v_env, formula([=](Arguments args233) mutable -> V {
                V v_ctx = args233[0];
                if(V(v_e <= V(0))){
                    return V{};
                }
                (v_ctx.at(L"globalAlpha"_k) = v_out);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_Rr * v_e), V(0), v_TAU});
                v_ctx.invoke(L"clip"_k);
                (v_ctx.at(L"fillStyle"_k) = v_col);
                if(V(v_dir > V(0))){
                    v_ctx.invoke(L"fillRect"_k, {(v_cx - v_Rr), (v_cy - v_Rr), (v_Rr * V(2)), maximum({V(0), ((v_ty - v_gh) - (v_cy - v_Rr))})});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {(v_cx - v_Rr), (v_ty + v_gh), (v_Rr * V(2)), maximum({V(0), ((v_cy + v_Rr) - (v_ty + v_gh))})});
                }
                V v_ya = (V(v_dir > V(0)) ? (v_ty + v_gh) : (v_ty - v_gh));
                V v_len = (V(v_dir > V(0)) ? ((v_cy + v_Rr) - v_ya) : (v_ya - (v_cy - v_Rr)));
                V v_N = v_Pm[L"n"_k];
                V v_ph = ((v_env[L"lt"_k] * V(0.22)) % V(1));
                if(V(v_len > V(2))){
                    for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                        verifyBudget();
                        V v_u = ((v_k + v_ph) / v_N);
                        V v_th = (((v_len / v_N) * ((V(0.78) * (V(1) - v_u)) + V(0.06))) * root[L"clamp"_k]({(v_u * v_N)}));
                        V v_off = ((v_u * v_len) + ((v_len / v_N) * V(0.2)));
                        v_ctx.invoke(L"fillRect"_k, {(v_cx - v_Rr), (V(v_dir > V(0)) ? (v_ya + v_off) : ((v_ya - v_off) - v_th)), (v_Rr * V(2)), v_th});
                    }
                }
                return {};
            })});
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xbWedge"_v, record({
        {L"name"_k, L"くさび"_v},
        {L"en"_k, L"Wedge"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v})},
        {L"ae"_k, L"diag"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args234) mutable -> V {
            V v_n = args234[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args235) mutable -> V {
            V v_rng = args235[0];
            V v_cut = args235[1];
            V v_st = args235[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"th"_k, v_rng.invoke(L"pick"_k, {list({V(4.5), V(6), V(7.5)})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"ink"_v})})}, {L"dot"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args236) mutable -> V {
            V v_env = args236[0];
            V item237 = v_base({v_env});
            V v_W = item237[L"W"_k];
            V v_H = item237[L"H"_k];
            V v_sc = item237[L"sc"_k];
            V v_Pm = item237[L"Pm"_k];
            V v_M = item237[L"M"_k];
            V v_port = item237[L"port"_k];
            V v_txt = item237[L"txt"_k];
            V v_out = item237[L"out"_k];
            V v_lw = item237[L"lw"_k];
            V v_ls = item237[L"ls"_k];
            V v_no = item237[L"no"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_lines = v_linesOf({v_txt, ((v_port ? V(v_n <= V(3)) : V(v_n <= V(5))) ? V(1) : V(2))}).invoke(L"split"_k, {L"\n"_v});
            V v_L2 = V(v_lines[L"length"_k] > V(1));
            if(V(v_lines[L"length"_k] > V(2))){
                (v_lines.at(V(1)) = v_lines.invoke(L"slice"_k, {V(1)}).invoke(L"join"_k, {L""_v}));
                (v_lines.setSize(unsigned((V(2)).integer())), V{});
            }
            V v_th = (v_Pm[L"th"_k] * v_DEG);
            V v_c = V(std::cos((v_th).number()));
            V v_s = V(std::sin((v_th).number()));
            V v_d = v_Pm[L"dir"_k];
            V v_Lw = (v_W * V(0.86));
            V v_ax = (V(v_d > V(0)) ? (v_W * V(0.07)) : (v_W * V(0.93)));
            V v_ay = (v_H / V(2));
            V v_size = minimum(flatten({list({(v_M * V(0.2))}), list({(v_H * V(0.2))}), v_lines.invoke(L"map"_k, {formula([&](Arguments args238) mutable -> V {
                V v_l = args238[0];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_Lw * V(0.8)), v_M, record({{L"track"_k, V(0.03)}})});
            })})}).items());
            V v_e = (v_inE({v_env, V(0.6)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_col = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_far = ((v_Lw / v_c) * v_e);
            if(V(v_e > V(0.001))){
                v_poly({v_env, list({list({v_ax, v_ay}), list({(v_ax + ((v_d * v_c) * v_far)), (v_ay - (v_s * v_far))}), list({(v_ax + ((v_d * v_c) * v_far)), (v_ay + (v_s * v_far))})}), v_col, V(1)});
            }
            if(v_Pm[L"dot"_k]){
                v_disc({v_env, (v_ax - ((v_d * v_M) * V(0.022))), v_ay, ((v_M * V(0.009)) * v_inE({v_env, V(0.4), V(0.2)})), v_sc[L"fg"_k], v_out});
            }
            V v_t = ((v_Lw * V(0.55)) / v_c);
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args239) mutable -> V {
                V v_l = args239[0];
                V v_i = args239[1];
                V v_sg = (v_i ? V(1) : (-V(1)));
                V v_ex = (v_ax + ((v_d * v_c) * v_t));
                V v_ey = (v_ay + ((v_sg * v_s) * v_t));
                V v_nx = ((-v_s) * v_d);
                V v_ny = (v_sg * v_c);
                V v_off = (v_size * V(0.64));
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_ex + (v_nx * v_off))}, {L"y"_k, (v_ey + (v_ny * v_off))}, {L"rot"_k, ((v_sg * v_d) * v_Pm[L"th"_k])}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}})})}));
                return {};
            })});
            if(V(!v_L2)){
                V v_ex = (v_ax + ((v_d * v_c) * v_t));
                V v_ey = ((v_ay + (v_s * v_t)) + ((v_c * v_ls) * V(1.6)));
                v_label({v_env, ((((L"No."_v + string(v_no).invoke(L"padStart"_k, {V(2), L"0"_v})) + L"  "_v) + v_Pm[L"th"_k].invoke(L"toFixed"_k, {V(1)})) + L"°"_v), v_ex, v_ey, record({{L"align"_k, L"center"_v}, {L"rot"_k, (v_d * v_Pm[L"th"_k])}, {L"alpha"_k, (v_out * v_inC({v_env, V(0.3), V(0.3)}))}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbGradBars"_v, record({
        {L"name"_k, L"漸増ストライプ"_v},
        {L"en"_k, L"Growing Bars"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"busy"_k, V(true)},
        {L"fits"_k, formula([=](Arguments args240) mutable -> V {
            V v_n = args240[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args241) mutable -> V {
            V v_rng = args241[0];
            V v_cut = args241[1];
            V v_st = args241[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v, L"serif"_v})})})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"fg"_v, L"ink"_v, L"accent"_v})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(4)})}, {L"align"_k, v_rng.invoke(L"pick"_k, {list({L"left"_v, L"left"_v, L"center"_v, L"right"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args242) mutable -> V {
            V v_env = args242[0];
            V item243 = v_base({v_env});
            V v_W = item243[L"W"_k];
            V v_H = item243[L"H"_k];
            V v_sc = item243[L"sc"_k];
            V v_Pm = item243[L"Pm"_k];
            V v_M = item243[L"M"_k];
            V v_port = item243[L"port"_k];
            V v_txt = item243[L"txt"_k];
            V v_out = item243[L"out"_k];
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.88)), (v_H * (v_port ? V(0.24) : V(0.3))), record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.03)}}), (v_port ? V(3) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.24))});
            V v_al = v_Pm[L"align"_k];
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (V(v_al == L"left"_v) ? (v_W * V(0.06)) : (V(v_al == L"right"_v) ? (v_W * V(0.94)) : (v_W / V(2))))}, {L"align"_k, v_al}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_sg = (v_Pm[L"flip"_k] ? (-V(1)) : V(1));
            V v_ty = ((v_H / V(2)) + ((v_sg * v_H) * V(0.12)));
            (v_it.at(L"y"_k) = v_ty);
            V v_col = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_acc = (V(v_accentOn({v_sc}) == v_col) ? v_pickPlate({v_sc, L"fg"_v}) : v_accentOn({v_sc}));
            V v_t0 = minimum({(v_size * V(0.4)), (v_M * V(0.07))});
            V v_y = (v_ty - (v_sg * ((v_m[L"h"_k] / V(2)) + (v_size * V(0.32)))));
            V v_k = V(0);
            for(; V(v_k < V(9)); (v_k++)){
                verifyBudget();
                V v_th = (v_t0 * V(std::pow((V(0.68)).number(), (v_k).number())));
                if(V(v_th < V(1.2))){
                    break;
                }
                V v_e = v_stg({v_env, v_k, V(0.045), V(0.5)});
                V v_yy = (V(v_sg > V(0)) ? (v_y - v_th) : v_y);
                if(([&](V t)->V{return bool(t) ? t : V((v_yy + v_th) < V(0));})(V(v_yy > v_H))){
                    break;
                }
                v_R({v_env, ((v_k % V(2)) ? (v_W * (V(1) - v_e)) : V(0)), v_yy, (v_W * v_e), v_th, (V(v_k == v_Pm[L"acc"_k]) ? v_acc : v_col), v_out});
                (v_y -= ((v_sg * v_th) * V(2)));
            }
            (v_y = (v_ty + (v_sg * ((v_m[L"h"_k] / V(2)) + (v_size * V(0.32))))));
            for(V v_j = V(0); V(v_j < V(4)); (v_j++)){
                verifyBudget();
                V v_th = (v_t0 * V(std::pow((V(1.6)).number(), ((v_j + V(1))).number())));
                V v_e = v_stg({v_env, (v_j + V(1)), V(0.06), V(0.5)});
                V v_yy = (V(v_sg > V(0)) ? v_y : (v_y - v_th));
                if(([&](V t)->V{return bool(t) ? t : V((v_yy + v_th) < V(0));})(V(v_yy > v_H))){
                    break;
                }
                v_R({v_env, ((v_j % V(2)) ? V(0) : (v_W * (V(1) - v_e))), v_yy, (v_W * v_e), v_th, v_col, v_out});
                (v_y += (v_sg * (v_th + ((v_t0 * V(0.6)) * V(std::pow((V(1.3)).number(), (v_j).number()))))));
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xbGraph"_v, record({
        {L"name"_k, L"折れ線グラフ"_v},
        {L"en"_k, L"Line Chart"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"wave"_v},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args244) mutable -> V {
            V v_n = args244[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args245) mutable -> V {
            V v_rng = args245[0];
            V v_cut = args245[1];
            V v_st = args245[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"trend"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1)), V(0)})})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.5), V(1)})}, {L"area"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"drop"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args246) mutable -> V {
            V v_env = args246[0];
            V item247 = v_base({v_env});
            V v_W = item247[L"W"_k];
            V v_H = item247[L"H"_k];
            V v_sc = item247[L"sc"_k];
            V v_cut = item247[L"cut"_k];
            V v_Pm = item247[L"Pm"_k];
            V v_M = item247[L"M"_k];
            V v_port = item247[L"port"_k];
            V v_txt = item247[L"txt"_k];
            V v_out = item247[L"out"_k];
            V v_lw = item247[L"lw"_k];
            V v_ls = item247[L"ls"_k];
            V v_N0 = v_cellsOf({v_txt})[L"length"_k];
            V v_pr = v_padRows({v_rowCells({v_txt, (v_port ? (V(v_N0 > V(10)) ? V(3) : (V(v_N0 > V(5)) ? V(2) : V(1))) : (V(v_N0 > V(9)) ? V(2) : V(1)))})});
            V v_cells = v_pr[L"flat"_k];
            V v_RN = v_pr[L"rows"_k];
            V v_per = v_pr[L"per"_k];
            V v_x0 = (v_W * V(0.09));
            V v_x1 = (v_W * V(0.94));
            V v_RH = minimum({((v_H * V(0.84)) / v_RN), (v_M * V(0.62))});
            V v_top = ((v_H / V(2)) - ((v_RH * v_RN) / V(2)));
            V v_cw = ((v_x1 - v_x0) / v_per);
            V v_gs = minimum({(v_M * V(0.2)), (v_cw * V(0.84)), (v_RH * V(0.33))});
            V v_acc = v_accentOn({v_sc});
            V v_e = v_inE({v_env, V(0.9)});
            V v_bb = V(nullptr);
            V v_gi = V(0);
            V v_lab = V(0);
            for(V v_r = V(0); V(v_r < v_RN); (v_r++)){
                verifyBudget();
                V v_yb = ((v_top + (v_r * v_RH)) + (v_RH * V(0.9)));
                V v_row = v_cells.invoke(L"slice"_k, {(v_r * v_per), ((v_r + V(1)) * v_per)});
                V v_pts = list({});
                v_Ln({v_env, v_x0, v_yb, (v_x0 + ((v_x1 - v_x0) * v_e)), v_yb, v_sc[L"fg"_k], (v_lw * V(2.5)), v_out});
                v_Ln({v_env, v_x0, v_yb, v_x0, (v_yb - ((v_RH * V(0.82)) * v_e)), v_sc[L"fg"_k], (v_lw * V(2.5)), v_out});
                v_poly({v_env, list({list({(v_x1 + (v_M * V(0.014))), v_yb}), list({v_x1, (v_yb - (v_M * V(0.008)))}), list({v_x1, (v_yb + (v_M * V(0.008)))})}), v_sc[L"fg"_k], (v_out * root[L"clamp"_k]({((v_e * V(4)) - V(3))}))});
                v_row.invoke(L"forEach"_k, {formula([&](Arguments args248) mutable -> V {
                    V v_ch = args248[0];
                    V v_c = args248[1];
                    if(v_isSp({v_ch})){
                        return V{};
                    }
                    V v_i = ((v_r * v_per) + v_c);
                    V v_x = (v_x0 + ((v_c + V(0.6)) * v_cw));
                    V v_u = (V(v_per > V(1)) ? (v_c / (v_per - V(1))) : V(0.5));
                    V v_v = (((V(v_Pm[L"trend"_k] > V(0)) ? v_u : (V(v_Pm[L"trend"_k] < V(0)) ? (V(1) - v_u) : V(0.5))) * V(0.62)) + ((V(0.38) * root[L"r"_k]({v_cut[L"seed"_k], v_i, V(81)})) * v_Pm[L"amp"_k]));
                    V v_y = (v_yb - (v_RH * (V(0.1) + (V(0.36) * v_v))));
                    v_Ln({v_env, v_x, v_yb, v_x, (v_yb + (v_M * V(0.012))), v_sc[L"fg"_k], (v_lw * V(2)), (v_out * v_e)});
                    v_label({v_env, string((++v_lab)).invoke(L"padStart"_k, {V(2), L"0"_v}), v_x, ((v_yb + (v_M * V(0.012))) + (v_ls * V(0.9))), record({{L"align"_k, L"center"_v}, {L"size"_k, (v_ls * V(0.85))}, {L"alpha"_k, ((V(0.8) * v_out) * root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.1)) - (v_c * V(0.03))) / V(0.2))}))}})});
                    v_pts.invoke(L"push"_k, {list({v_x, v_y, v_ch, v_i})});
                    return {};
                })});
                if(([&](V t)->V{return bool(t) ? V(v_pts[L"length"_k] > V(1)) : t;})(v_Pm[L"area"_k])){
                    V v_k = maximum({V(2), V(std::ceil(((v_pts[L"length"_k] * v_e)).number()))});
                    v_poly({v_env, flatten({list({list({v_pts[V(0)][V(0)], v_yb})}), v_pts.invoke(L"slice"_k, {V(0), v_k}).invoke(L"map"_k, {formula([&](Arguments args249) mutable -> V {
                        V v_p = args249[0];
                        return list({v_p[V(0)], v_p[V(1)]});
                    })}), list({list({v_pts[(v_k - V(1))][V(0)], v_yb})})}), v_acc, (V(0.16) * v_out)});
                }
                v_env.invoke(L"polyPartial"_k, {v_pts.invoke(L"map"_k, {formula([&](Arguments args250) mutable -> V {
                    V v_p = args250[0];
                    return list({v_p[V(0)], v_p[V(1)]});
                })}), v_e, v_acc, (v_lw * V(3.5)), v_out, V(false)});
                v_pts.invoke(L"forEach"_k, {formula([&](Arguments args251) mutable -> V {
                    V v_p = args251[0];
                    V v_j = args251[1];
                    V v_a = root[L"clamp"_k]({(((v_e * v_pts[L"length"_k]) - v_j) * V(2))});
                    if(v_Pm[L"drop"_k]){
                        v_Ln({v_env, v_p[V(0)], v_p[V(1)], v_p[V(0)], v_yb, v_sc[L"sub"_k], (v_lw * V(1.2)), ((V(0.5) * v_out) * v_a)});
                    }
                    v_disc({v_env, v_p[V(0)], v_p[V(1)], ((v_gs * V(0.085)) * v_a), v_sc[L"fg"_k], v_out});
                    v_disc({v_env, v_p[V(0)], v_p[V(1)], ((v_gs * V(0.045)) * v_a), v_sc[L"bg"_k], v_out});
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_p[V(2)]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (V(flatten({v_p[V(2)]})[L"length"_k] > V(1)) ? (v_gs * V(0.74)) : v_gs)}, {L"x"_k, v_p[V(0)]}, {L"y"_k, (v_p[V(1)] - (v_gs * V(0.78)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_gi++)}})})}));
                    return {};
                })});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbPie"_v, record({
        {L"name"_k, L"円グラフ"_v},
        {L"en"_k, L"Pie Chart"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args252) mutable -> V {
            V v_n = args252[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args253) mutable -> V {
            V v_rng = args253[0];
            V v_cut = args253[1];
            V v_st = args253[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v, L"serif"_v})})})}, {L"a0"_k, v_rng.invoke(L"range"_k, {(-V(150)), (-V(60))})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1)})})}, {L"rest"_k, v_rng.invoke(L"range"_k, {V(0.14), V(0.3)})}, {L"ex"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"hole"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"render"_k, formula([=](Arguments args254) mutable -> V {
            V v_env = args254[0];
            V item255 = v_base({v_env});
            V v_W = item255[L"W"_k];
            V v_H = item255[L"H"_k];
            V v_sc = item255[L"sc"_k];
            V v_Pm = item255[L"Pm"_k];
            V v_M = item255[L"M"_k];
            V v_port = item255[L"port"_k];
            V v_txt = item255[L"txt"_k];
            V v_out = item255[L"out"_k];
            V v_lw = item255[L"lw"_k];
            V v_ls = item255[L"ls"_k];
            V v_Rp = (v_port ? minimum({(v_W * V(0.3)), (v_H * V(0.15))}) : minimum({(v_H * V(0.3)), (v_W * V(0.15))}));
            V v_pcx = (v_port ? (v_W / V(2)) : (v_Pm[L"side"_k] ? ((v_W * V(0.95)) - (v_Rp * V(1.2))) : ((v_W * V(0.05)) + (v_Rp * V(1.2)))));
            V v_pcy = (v_port ? (v_Pm[L"side"_k] ? ((v_H * V(0.94)) - (v_Rp * V(1.15))) : ((v_H * V(0.06)) + (v_Rp * V(1.15)))) : (v_H / V(2)));
            V v_zx0 = (v_port ? (v_W * V(0.08)) : (v_Pm[L"side"_k] ? (v_W * V(0.06)) : (v_pcx + (v_Rp * V(1.45)))));
            V v_zx1 = (v_port ? (v_W * V(0.94)) : (v_Pm[L"side"_k] ? (v_pcx - (v_Rp * V(1.45))) : (v_W * V(0.94))));
            V v_zy0 = (v_port ? (v_Pm[L"side"_k] ? (v_H * V(0.08)) : (v_pcy + (v_Rp * V(1.4)))) : (v_H * V(0.14)));
            V v_zy1 = (v_port ? (v_Pm[L"side"_k] ? (v_pcy - (v_Rp * V(1.4))) : (v_H * V(0.92))) : (v_H * V(0.86)));
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], ((v_zx1 - v_zx0) * V(0.84)), ((v_zy1 - v_zy0) * V(0.82)), record({{L"lead"_k, V(1.5)}, {L"track"_k, V(0.03)}}), V(4)});
            V v_lines = v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v});
            V v_L = v_lines[L"length"_k];
            V v_size = minimum({(v_M * V(0.2)), v_fb[L"size"_k]});
            V v_chip = (v_size * V(0.3));
            V v_pitch = minimum({(v_size * V(1.5)), ((v_zy1 - v_zy0) / v_L)});
            V v_mw = maximum(flatten({v_lines.invoke(L"map"_k, {formula([&](Arguments args256) mutable -> V {
                V v_l = args256[0];
                return root[L"measure"_k]({record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.03)}})})[L"w"_k];
            })})}).items());
            V v_bx = (((v_zx0 + v_zx1) / V(2)) - (((v_mw + v_chip) + (v_size * V(0.35))) / V(2)));
            V v_tx = ((v_bx + v_chip) + (v_size * V(0.35)));
            V v_cyT = ((v_zy0 + v_zy1) / V(2));
            V v_cnt = v_lines.invoke(L"map"_k, {formula([&](Arguments args257) mutable -> V {
                V v_l = args257[0];
                return maximum({V(1), root[L"glyphCount"_k]({v_l})});
            })});
            V v_tot = (v_cnt.invoke(L"reduce"_k, {formula([&](Arguments args258) mutable -> V {
                V v_a = args258[0];
                V v_b = args258[1];
                return (v_a + v_b);
            }), V(0)}) / (V(1) - v_Pm[L"rest"_k]));
            V v_c1 = v_accentOn({v_sc});
            V v_c2 = v_pickPlate({v_sc, L"ink"_v});
            V v_c3 = v_pickPlate({v_sc, L"accent2"_v});
            if(([&](V t)->V{return bool(t) ? t : V(v_c3 == v_c2);})(V(v_c3 == v_c1))){
                (v_c3 = v_pickPlate({v_sc, L"fg"_v}));
            }
            V v_cols = list({v_c1, v_c2, v_c3, v_sc[L"sub"_k]});
            V v_e = v_inE({v_env, V(0.9)});
            V v_lim = (v_Pm[L"a0"_k] + (V(360) * v_e));
            V v_a = v_Pm[L"a0"_k];
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_L); (v_i++)){
                verifyBudget();
                V v_sp = (((V(v_i < v_L) ? v_cnt[v_i] : (v_tot - v_cnt.invoke(L"reduce"_k, {formula([&](Arguments args259) mutable -> V {
                    V v_x = args259[0];
                    V v_y = args259[1];
                    return (v_x + v_y);
                }), V(0)}))) / v_tot) * V(360));
                V v_a1 = minimum({(v_a + v_sp), v_lim});
                V v_mid = ((v_a + (v_sp / V(2))) * v_DEG);
                V v_col = (V(v_i < v_L) ? v_cols[(v_i % V(4))] : v_dimOf({v_sc}));
                V v_exo = (([&](V t)->V{return bool(t) ? V(v_i == (v_Pm[L"ex"_k] % v_L)) : t;})(V(v_i < v_L)) ? (v_Rp * V(0.09)) : V(0));
                V v_ox = (V(std::cos((v_mid).number())) * v_exo);
                V v_oy = (V(std::sin((v_mid).number())) * v_exo);
                v_sector({v_env, (v_pcx + v_ox), (v_pcy + v_oy), (v_Pm[L"hole"_k] ? (v_Rp * V(0.42)) : V(0)), v_Rp, (v_a + V(0.6)), (v_a1 - V(0.6)), v_col, v_out});
                if(V(v_i < v_L)){
                    V v_y = (v_cyT + ((v_i - ((v_L - V(1)) / V(2))) * v_pitch));
                    V v_el = v_inE({v_env, V(0.5), (V(0.25) + (v_i * V(0.08)))});
                    V v_p0 = list({((v_pcx + v_ox) + ((V(std::cos((v_mid).number())) * v_Rp) * V(0.72))), ((v_pcy + v_oy) + ((V(std::sin((v_mid).number())) * v_Rp) * V(0.72)))});
                    V v_p1 = list({((v_pcx + v_ox) + ((V(std::cos((v_mid).number())) * v_Rp) * V(1.14))), ((v_pcy + v_oy) + ((V(std::sin((v_mid).number())) * v_Rp) * V(1.14)))});
                    V v_p2 = list({(v_bx - (v_size * V(0.18))), v_y});
                    if(V(((V(std::cos((v_mid).number())) * (v_p2[V(0)] - v_pcx)) + (V(std::sin((v_mid).number())) * (v_p2[V(1)] - v_pcy))) > (v_Rp * V(0.3)))){
                        v_env.invoke(L"polyPartial"_k, {list({v_p0, v_p1, v_p2}), v_el, v_sc[L"sub"_k], (v_lw * V(1.6)), (V(0.8) * v_out), V(false)});
                    }
                    v_disc({v_env, v_p0[V(0)], v_p0[V(1)], ((v_M * V(0.006)) * v_el), v_onCol({v_sc, v_col}), v_out});
                    v_R({v_env, v_bx, (v_y - (v_chip / V(2))), (v_chip * v_el), v_chip, v_col, v_out});
                    v_label({v_env, (round(((v_cnt[v_i] / v_tot) * V(100))) + L"%"_v), (v_p1[V(0)] + (V(V(std::cos((v_mid).number())) >= V(0)) ? (v_ls * V(0.4)) : ((-v_ls) * V(0.4)))), (v_p1[V(1)] - (v_ls * V(0.9))), record({{L"align"_k, (V(V(std::cos((v_mid).number())) >= V(0)) ? L"left"_v : L"right"_v)}, {L"size"_k, (v_ls * V(0.9))}, {L"alpha"_k, (v_out * root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.5)) - (v_i * V(0.08))) / V(0.2))}))}})});
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_lines[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_tx}, {L"y"_k, v_y}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}})})}));
                }
                (v_a += v_sp);
            }
            return v_bb;
        })}
    })});
    v_reg({L"xbCircleFit"_v, record({
        {L"name"_k, L"円形組"_v},
        {L"en"_k, L"Disc Setting"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"circle"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"emph"_k, V(1.2)},
        {L"fits"_k, formula([=](Arguments args260) mutable -> V {
            V v_n = args260[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args261) mutable -> V {
            V v_rng = args261[0];
            V v_cut = args261[1];
            V v_st = args261[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"plate"_v, L"plate"_v, L"ring"_v})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"fg"_v})})}, {L"orb"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args262) mutable -> V {
            V v_env = args262[0];
            V item263 = v_base({v_env});
            V v_W = item263[L"W"_k];
            V v_H = item263[L"H"_k];
            V v_sc = item263[L"sc"_k];
            V v_Pm = item263[L"Pm"_k];
            V v_M = item263[L"M"_k];
            V v_txt = item263[L"txt"_k];
            V v_out = item263[L"out"_k];
            V v_lw = item263[L"lw"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_lines = v_linesOf({v_txt, (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(7)) ? V(2) : (V(v_n <= V(12)) ? V(3) : V(4))))}).invoke(L"split"_k, {L"\n"_v});
            V v_L = v_lines[L"length"_k];
            V v_Rr = (v_M * V(0.44));
            V v_Ri = (v_Rr * V(0.9));
            V v_ld = V(1.1);
            V v_u = v_lines.invoke(L"map"_k, {formula([&](Arguments args264) mutable -> V {
                V v_l = args264[0];
                return maximum({V(0.2), (root[L"measure"_k]({record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, V(0.02)}})})[L"w"_k] / V(100))});
            })});
            V v_sz = v_lines.invoke(L"map"_k, {formula([&](Arguments ) mutable -> V {
                return ((v_Ri * V(1.5)) / v_L);
            })});
            V v_ys = list({});
            for(V v_k = V(0); V(v_k < V(14)); (v_k++)){
                verifyBudget();
                V v_tot = v_sz.invoke(L"reduce"_k, {formula([&](Arguments args266) mutable -> V {
                    V v_a = args266[0];
                    V v_b = args266[1];
                    return (v_a + (v_b * v_ld));
                }), V(0)});
                V v_y = ((-v_tot) / V(2));
                (v_ys = list({}));
                v_sz.invoke(L"forEach"_k, {formula([&](Arguments args267) mutable -> V {
                    V v_s = args267[0];
                    v_ys.invoke(L"push"_k, {(v_y + ((v_s * v_ld) / V(2)))});
                    (v_y += (v_s * v_ld));
                    return {};
                })});
                (v_sz = v_sz.invoke(L"map"_k, {formula([&](Arguments args268) mutable -> V {
                    V v_s = args268[0];
                    V v_i = args268[1];
                    V v_far = (V(std::abs((v_ys[v_i]).number())) + (v_s * V(0.46)));
                    V v_ch = (V(2) * V(std::sqrt((maximum({((v_Ri * v_Ri) * V(0.01)), ((v_Ri * v_Ri) - (v_far * v_far))})).number())));
                    return ((v_s * V(0.45)) + (V(0.55) * minimum({(v_Ri * V(0.95)), ((v_ch * V(0.95)) / v_u[v_i])})));
                })}));
            }
            {
                V v_tot = v_sz.invoke(L"reduce"_k, {formula([&](Arguments args269) mutable -> V {
                    V v_a = args269[0];
                    V v_b = args269[1];
                    return (v_a + (v_b * v_ld));
                }), V(0)});
                V v_y = ((-v_tot) / V(2));
                (v_ys = list({}));
                v_sz.invoke(L"forEach"_k, {formula([&](Arguments args270) mutable -> V {
                    V v_s = args270[0];
                    v_ys.invoke(L"push"_k, {(v_y + ((v_s * v_ld) / V(2)))});
                    (v_y += (v_s * v_ld));
                    return {};
                })});
                (v_sz = v_sz.invoke(L"map"_k, {formula([&](Arguments args271) mutable -> V {
                    V v_s = args271[0];
                    V v_i = args271[1];
                    V v_far = (V(std::abs((v_ys[v_i]).number())) + (v_s * V(0.46)));
                    V v_ch = (V(2) * V(std::sqrt((maximum({((v_Ri * v_Ri) * V(0.01)), ((v_Ri * v_Ri) - (v_far * v_far))})).number())));
                    return minimum({v_s, ((v_ch * V(0.97)) / v_u[v_i])});
                })}));
            }
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))}), V(1.2)});
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_solid = V(v_Pm[L"style"_k] == L"plate"_v);
            V v_acc = v_accentOn({v_sc});
            if(v_solid){
                v_disc({v_env, v_cx, v_cy, (v_Rr * v_e), v_plate, v_out});
            }else{
                v_ringS({v_env, v_cx, v_cy, (v_Rr * v_e), v_sc[L"fg"_k], (v_lw * V(4)), v_out});
            }
            v_ringS({v_env, v_cx, v_cy, ((v_Rr + (v_M * V(0.022))) * v_e), (v_solid ? v_plate : v_acc), (v_lw * V(1.6)), (V(0.7) * v_out)});
            if(v_Pm[L"orb"_k]){
                V v_a = ((v_env[L"ltb"_k] * V(0.5)) - V(1.2));
                v_disc({v_env, (v_cx + (V(std::cos((v_a).number())) * (v_Rr + (v_M * V(0.022))))), (v_cy + (V(std::sin((v_a).number())) * (v_Rr + (v_M * V(0.022))))), ((v_M * V(0.011)) * v_e), (V(v_acc == v_plate) ? v_sc[L"fg"_k] : v_acc), v_out});
            }
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args272) mutable -> V {
                V v_l = args272[0];
                V v_i = args272[1];
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz[v_i]}, {L"x"_k, v_cx}, {L"y"_k, (v_cy + v_ys[v_i])}, {L"track"_k, V(0.02)}, {L"color"_k, (v_solid ? v_onCol({v_sc, v_plate}) : v_sc[L"fg"_k])}, {L"mi"_k, v_i}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xbTriangleSet"_v, record({
        {L"name"_k, L"三角組"_v},
        {L"en"_k, L"Triangle Setting"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args273) mutable -> V {
            V v_n = args273[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args274) mutable -> V {
            V v_rng = args274[0];
            V v_cut = args274[1];
            V v_st = args274[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"inv"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"plate"_v, L"plate"_v, L"outline"_v})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"fg"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args275) mutable -> V {
            V v_env = args275[0];
            V item276 = v_base({v_env});
            V v_W = item276[L"W"_k];
            V v_H = item276[L"H"_k];
            V v_sc = item276[L"sc"_k];
            V v_Pm = item276[L"Pm"_k];
            V v_M = item276[L"M"_k];
            V v_txt = item276[L"txt"_k];
            V v_out = item276[L"out"_k];
            V v_lw = item276[L"lw"_k];
            V v_fbk = formula([=](Arguments ) mutable -> V {
                return v_linesOf({v_txt, (V(v_txt.invoke(L"split"_k, {regex(L"\\s+", L"")})[L"length"_k] >= V(3)) ? V(3) : V(2))}).invoke(L"split"_k, {L"\n"_v});
            });
            V v_shaped = v_shapeRows({v_txt, v_TRI, v_Pm[L"inv"_k]});
            V v_rows = ([&](V t)->V{return bool(t) ? t : v_fbk({});})(v_shaped);
            V v_Rn = v_rows[L"length"_k];
            V v_ld = V(116);
            V v_sg = (v_Pm[L"inv"_k] ? (-V(1)) : V(1));
            V v_hw = v_rows.invoke(L"map"_k, {formula([&](Arguments args278) mutable -> V {
                V v_r = args278[0];
                return (root[L"measure"_k]({record({{L"text"_k, v_r}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, V(0.04)}})})[L"w"_k] / V(2));
            })});
            V v_yr = formula([=](Arguments args279) mutable -> V {
                V v_i = args279[0];
                return (((v_Pm[L"inv"_k] ? ((v_Rn - V(1)) - v_i) : v_i) - ((v_Rn - V(1)) / V(2))) * v_ld);
            });
            V v_yB = (((v_Rn * v_ld) / V(2)) + V(26));
            V v_yA = V(0);
            V v_Ht = V(1);
            V v_hb = V(1);
            V v_k = V(0);
            V sourceentry280 = list({V(92), V(140), V(200), V(270), V(350)});
            for(V entry280 : sourceentry280.each()){
                verifyBudget();
                V v_A = entry280;
                V v_ya = (((-(v_Rn * v_ld)) / V(2)) - v_A);
                V v_ht = (v_yB - v_ya);
                V v_h2 = maximum(flatten({v_hw.invoke(L"map"_k, {formula([&](Arguments args281) mutable -> V {
                    V v_w = args281[0];
                    V v_i = args281[1];
                    return (((v_w + V(24)) * v_ht) / ((v_yr({v_i}) - V(46)) - v_ya));
                })})}).items());
                V v_kk = minimum({((v_W * V(0.465)) / v_h2), ((v_H * V(0.9)) / v_ht), (v_M * V(0.0026))});
                if(V(v_kk > (v_k * V(1.03)))){
                    (v_k = v_kk);
                    (v_yA = v_ya);
                    (v_Ht = v_ht);
                    (v_hb = v_h2);
                }
            }
            V v_size = (V(100) * v_k);
            V v_cx = (v_W / V(2));
            V v_mid = ((v_yA + v_yB) / V(2));
            V v_Y = formula([=](Arguments args282) mutable -> V {
                V v_y = args282[0];
                return ((v_H / V(2)) + ((v_sg * (v_y - v_mid)) * v_k));
            });
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))}), V(1.15)});
            V v_plate = v_pickPlate({v_sc, v_Pm[L"col"_k]});
            V v_solid = V(v_Pm[L"style"_k] == L"plate"_v);
            V v_acc = v_accentOn({v_sc});
            V v_tri = formula([=](Arguments args283) mutable -> V {
                V v_s = args283[0];
                V v_g = args283[1];
                return list({list({v_cx, (v_Y({v_mid}) + ((v_sg * (((v_yA - v_mid) * v_k) - (v_g * V(2)))) * v_s))}), list({(v_cx + (((v_hb * v_k) + (v_g * V(1.8))) * v_s)), (v_Y({v_mid}) + ((v_sg * (((v_yB - v_mid) * v_k) + v_g)) * v_s))}), list({(v_cx - (((v_hb * v_k) + (v_g * V(1.8))) * v_s)), (v_Y({v_mid}) + ((v_sg * (((v_yB - v_mid) * v_k) + v_g)) * v_s))})});
            });
            if(V(v_e > V(0))){
                if(v_solid){
                    v_poly({v_env, v_tri({v_e, V(0)}), v_plate, v_out});
                }else{
                    v_loop({v_env, v_tri({v_e, V(0)}), v_sc[L"fg"_k], (v_lw * V(3)), v_out});
                }
                V v_g = minimum({(v_M * V(0.022)), (((v_H * V(0.96)) - (v_Ht * v_k)) / V(6))});
                if(V(v_g > V(2))){
                    v_loop({v_env, v_tri({v_e, v_g}), (v_solid ? v_plate : v_acc), (v_lw * V(2)), (V(0.8) * v_out)});
                }
            }
            V v_bb = V(nullptr);
            v_rows.invoke(L"forEach"_k, {formula([&](Arguments args284) mutable -> V {
                V v_r = args284[0];
                V v_i = args284[1];
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_r}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_Y({v_yr({v_i})})}, {L"track"_k, V(0.04)}, {L"color"_k, (v_solid ? v_onCol({v_sc, v_plate}) : v_sc[L"fg"_k])}, {L"mi"_k, v_i}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
}
}
