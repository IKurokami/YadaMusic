// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_layD
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_layD(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2layD"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, v_def, v_P});
    });
    V v_TAU = root[L"TAU"_k];
    V v_DEG = root[L"DEG"_k];
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_isSp = formula([=](Arguments args2) mutable -> V {
        V v_c = args2[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
    });
    V v_isLatinT = formula([=](Arguments args3) mutable -> V {
        V v_t = args3[0];
        return root[L"isLatinText"_k]({v_t});
    });
    V v_closeP = formula([=](Arguments args4) mutable -> V {
        V v_ch = args4[0];
        return ([&](V t)->V{return bool(t) ? V(!L"「『（(［【〈《“‘"_v.invoke(L"includes"_k, {v_ch})) : t;})(root[L"isPunct"_k]({v_ch}));
    });
    V v_cellsOf = formula([=](Arguments args5) mutable -> V {
        V v_t = args5[0];
        V v_s = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s　]+", L"g"), L" "_v});
        if(V(!([&](V t)->V{return bool(t) ? v_s.invoke(L"includes"_k, {L" "_v}) : t;})(v_isLatinT({v_s})))){
            (v_s = v_s.invoke(L"replace"_k, {regex(L" ", L"g"), L""_v}));
        }
        V v_o = list({});
        V sourceentry6 = flatten({v_s});
        for(V entry6 : sourceentry6.each()){
            verifyBudget();
            V v_ch = entry6;
            V v_l = v_o[(v_o[L"length"_k] - V(1))];
            if(([&](V t)->V{return bool(t) ? V(flatten({v_l})[L"length"_k] < V(2)) : t;})(([&](V t)->V{return bool(t) ? v_closeP({v_ch}) : t;})(([&](V t)->V{return bool(t) ? V(!v_isSp({v_l})) : t;})(v_l)))){
                (v_o.at((v_o[L"length"_k] - V(1))) += v_ch);
            }else{
                v_o.invoke(L"push"_k, {v_ch});
            }
        }
        return v_o;
    });
    V v_glyphsOf = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        return v_cellsOf({v_t}).invoke(L"filter"_k, {formula([&](Arguments args8) mutable -> V {
            V v_c = args8[0];
            return V(!v_isSp({v_c}));
        })});
    });
    V v_chunkBal = formula([=](Arguments args9) mutable -> V {
        V v_a = args9[0];
        V v_R = args9[1];
        V v_o = list({});
        V v_n = v_a[L"length"_k];
        (v_R = maximum({V(1), minimum({v_R, v_n})}));
        V v_at = V(0);
        for(V v_r = V(0); V(v_r < v_R); (v_r++)){
            verifyBudget();
            V v_k = V(std::ceil((((v_n - v_at) / (v_R - v_r))).number()));
            v_o.invoke(L"push"_k, {v_a.invoke(L"slice"_k, {v_at, (v_at + v_k)})});
            (v_at += v_k);
        }
        return v_o;
    });
    V v_splitL = formula([=](Arguments args10) mutable -> V {
        V v_t = args10[0];
        V v_per = args10[1];
        V v_ls = root[L"splitLines"_k]({string(v_t), maximum({V(1), v_per})}).invoke(L"split"_k, {L"\n"_v});
        V v_out = list({});
        V sourceentry11 = v_ls;
        for(V entry11 : sourceentry11.each()){
            verifyBudget();
            V v_l = entry11;
            if(([&](V t)->V{return bool(t) ? flatten({v_l}).invoke(L"every"_k, {formula([&](Arguments args12) mutable -> V {
                V v_c = args12[0];
                return ([&](V t)->V{return bool(t) ? t : V(v_c == L" "_v);})(root[L"isPunct"_k]({v_c}));
            })}) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_l);
            }else{
                v_out.invoke(L"push"_k, {v_l});
            }
        }
        return v_out.invoke(L"join"_k, {L"\n"_v});
    });
    V v_linesOf = formula([=](Arguments args13) mutable -> V {
        V v_t = args13[0];
        V v_L = args13[1];
        V v_s = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k);
        V v_n = flatten({v_s})[L"length"_k];
        return (V(v_L <= V(1)) ? v_s : v_splitL({v_s, V(std::ceil(((v_n / v_L)).number()))}));
    });
    V v_rowCells = formula([=](Arguments args14) mutable -> V {
        V v_txt = args14[0];
        V v_RN = args14[1];
        V v_all = v_cellsOf({v_txt});
        if(V(v_RN <= V(1))){
            return list({v_all});
        }
        if(v_all.invoke(L"includes"_k, {L" "_v})){
            return v_linesOf({string(v_txt).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}), v_RN}).invoke(L"split"_k, {L"\n"_v}).invoke(L"map"_k, {v_cellsOf}).invoke(L"filter"_k, {formula([&](Arguments args15) mutable -> V {
                V v_r = args15[0];
                return v_r[L"length"_k];
            })});
        }
        return v_chunkBal({v_all, v_RN});
    });
    V v_fontsOf = formula([=](Arguments args16) mutable -> V {
        V v_st = args16[0];
        V v_roles = args16[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_monoF = formula([=](Arguments args17) mutable -> V {
        V v_env = args17[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_inE = formula([=](Arguments args18) mutable -> V {
        V v_env = args18[0];
        V v_d = fallback(args18[1], V(0.35));
        V v_delay = fallback(args18[2], V(0));
        return v_E[L"outExpo"_k]({v_clamp({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_inC = formula([=](Arguments args19) mutable -> V {
        V v_env = args19[0];
        V v_d = fallback(args19[1], V(0.35));
        V v_delay = fallback(args19[2], V(0));
        return v_E[L"outCubic"_k]({v_clamp({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_outK = formula([=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_hair = formula([=](Arguments args21) mutable -> V {
        V v_env = args21[0];
        return maximum({V(1), (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.0016))});
    });
    V v_U = root[L"unionBB"_k];
    V v_frac = formula([=](Arguments args22) mutable -> V {
        V v_x = args22[0];
        return (v_x - V(std::floor((v_x).number())));
    });
    V v_accentOn = formula([=](Arguments args23) mutable -> V {
        V v_sc = args23[0];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(2)) ? v_sc[L"accent"_k] : (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_sc[L"bg"_k]}) >= V(2)) : t;})(v_sc[L"accent2"_k]) ? v_sc[L"accent2"_k] : v_sc[L"fg"_k]));
    });
    V v_subOn = formula([=](Arguments args24) mutable -> V {
        V v_sc = args24[0];
        return (V(root[L"contrast"_k]({v_sc[L"sub"_k], v_sc[L"bg"_k]}) >= V(1.6)) ? v_sc[L"sub"_k] : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.6)}));
    });
    V v_dimOf = formula([=](Arguments args25) mutable -> V {
        V v_sc = args25[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.17)});
    });
    V v_lsz = formula([=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        return v_clamp({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.019)), V(11), V(24)});
    });
    V v_label = formula([=](Arguments args27) mutable -> V {
        V v_env = args27[0];
        V v_text = args27[1];
        V v_x = args27[2];
        V v_y = args27[3];
        V v_o = fallback(args27[4], record());
        if(V(([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k]) <= V(0.003))){
            return V{};
        }
        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_o[L"font"_k])}, {L"size"_k, ([&](V t)->V{return bool(t) ? t : v_lsz({v_env});})(v_o[L"size"_k])}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"center"_v;})(v_o[L"align"_k])}, {L"track"_k, ([&](V t)->V{return t.present() ? t : V(0.08);})(v_o[L"track"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"sub"_k];})(v_o[L"color"_k])}, {L"alpha"_k, ([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k])}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"rot"_k])}, {L"ghost"_k, V(false)}})});
        return {};
    });
    V v_Rc = formula([=](Arguments args28) mutable -> V {
        V v_env = args28[0];
        V v_x = args28[1];
        V v_y = args28[2];
        V v_w = args28[3];
        V v_h = args28[4];
        V v_c = args28[5];
        V v_a = fallback(args28[6], V(1));
        if(([&](V t)->V{return bool(t) ? V(v_h > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_w > V(0)) : t;})(V(v_a > V(0.003))))){
            v_env.invoke(L"rect"_k, {v_x, v_y, v_w, v_h, v_c, v_a, V(false)});
        }
        return {};
    });
    V v_Ln = formula([=](Arguments args29) mutable -> V {
        V v_env = args29[0];
        V v_x0 = args29[1];
        V v_y0 = args29[2];
        V v_x1 = args29[3];
        V v_y1 = args29[4];
        V v_c = args29[5];
        V v_lw = args29[6];
        V v_a = fallback(args29[7], V(1));
        if(V(v_a > V(0.003))){
            v_env.invoke(L"line"_k, {list({list({v_x0, v_y0}), list({v_x1, v_y1})}), v_c, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v_disc = formula([=](Arguments args30) mutable -> V {
        V v_env = args30[0];
        V v_cx = args30[1];
        V v_cy = args30[2];
        V v_r = args30[3];
        V v_c = args30[4];
        V v_a = fallback(args30[5], V(1));
        if(([&](V t)->V{return bool(t) ? V(v_r > V(0)) : t;})(V(v_a > V(0.003)))){
            v_env.invoke(L"circle"_k, {v_cx, v_cy, v_r, v_c, V(nullptr), V(0), v_a, V(false)});
        }
        return {};
    });
    V v_ringS = formula([=](Arguments args31) mutable -> V {
        V v_env = args31[0];
        V v_cx = args31[1];
        V v_cy = args31[2];
        V v_r = args31[3];
        V v_c = args31[4];
        V v_lw = args31[5];
        V v_a = fallback(args31[6], V(1));
        if(([&](V t)->V{return bool(t) ? V(v_r > V(0)) : t;})(V(v_a > V(0.003)))){
            v_env.invoke(L"circle"_k, {v_cx, v_cy, v_r, V(nullptr), v_c, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v_polyF = formula([=](Arguments args32) mutable -> V {
        V v_env = args32[0];
        V v_pts = args32[1];
        V v_c = args32[2];
        V v_a = fallback(args32[3], V(1));
        if(V(v_a > V(0.003))){
            v_env.invoke(L"poly"_k, {v_pts, v_c, v_a, V(false)});
        }
        return {};
    });
    V v_mainOnly = formula([=](Arguments args33) mutable -> V {
        V v_env = args33[0];
        V v_fn = args33[1];
        if(V(v_env[L"pass"_k] != L"main"_v)){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        {OnExit cleanup34{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({v_ctx});
        }}
        return {};
    });
    V v_pathPoly = formula([=](Arguments args35) mutable -> V {
        V v_ctx = args35[0];
        V v_pts = args35[1];
        v_pts.invoke(L"forEach"_k, {formula([&](Arguments args36) mutable -> V {
            V v_p = args36[0];
            V v_i = args36[1];
            return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
        })});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    V v_clipped = formula([=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_pathFn = args37[1];
        V v_fn = args37[2];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"beginPath"_k);
        v_pathFn({v_ctx});
        v_ctx.invoke(L"clip"_k);
        V v_r;
        {OnExit cleanup38{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            (v_r = v_fn({}));
        }}
        return v_r;
    });
    V v_clippedOut = formula([=](Arguments args39) mutable -> V {
        V v_env = args39[0];
        V v_pathFn = args39[1];
        V v_fn = args39[2];
        V v_ctx = v_env[L"ctx"_k];
        V v_W = v_env[L"W"_k];
        V v_H = v_env[L"H"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"rect"_k, {((-v_W) * V(3)), ((-v_H) * V(3)), (v_W * V(7)), (v_H * V(7))});
        v_pathFn({v_ctx});
        v_ctx.invoke(L"clip"_k, {L"evenodd"_v});
        V v_r;
        {OnExit cleanup40{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            (v_r = v_fn({}));
        }}
        return v_r;
    });
    V v_base = formula([=](Arguments args41) mutable -> V {
        V v_env = args41[0];
        V v_cut = v_env[L"cut"_k];
        return record({{L"W"_k, v_env[L"W"_k]}, {L"H"_k, v_env[L"H"_k]}, {L"sc"_k, v_env[L"sc"_k]}, {L"cut"_k, v_cut}, {L"Pm"_k, ([&](V t)->V{return bool(t) ? t : record();})(v_cut[L"params"_k])}, {L"lt"_k, v_env[L"lt"_k]}, {L"M"_k, minimum({v_env[L"W"_k], v_env[L"H"_k]})}, {L"port"_k, V(v_env[L"H"_k] > (v_env[L"W"_k] * V(1.08)))}, {L"txt"_k, string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k])).invoke(L"trim"_k)}, {L"out"_k, v_outK({v_env})}, {L"lw"_k, v_hair({v_env})}, {L"seed"_k, (v_cut[L"seed"_k] | V(0))}});
    });
    V v_stg = formula([=](Arguments args42) mutable -> V {
        V v_env = args42[0];
        V v_i = args42[1];
        V v_step = fallback(args42[2], V(0.05));
        V v_d = fallback(args42[3], V(0.4));
        return v_E[L"outExpo"_k]({v_clamp({((v_env[L"lt"_k] - (v_i * v_step)) / v_d)})});
    });
    V v_fitBox = formula([=](Arguments args43) mutable -> V {
        V v_text = args43[0];
        V v_font = args43[1];
        V v_bw = args43[2];
        V v_bh = args43[3];
        V v_o = fallback(args43[4], record());
        V v_maxL = fallback(args43[5], V(4));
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
    V v_advOf = formula([=](Arguments args44) mutable -> V {
        V v_font = args44[0];
        V v_c = args44[1];
        V v_o = args44[2];
        return (v_isSp({v_c}) ? ([&](V t)->V{return t.present() ? t : (v_o[L"mono"_k] ? (v_o[L"mono"_k] * V(0.5)) : V(0.34));})(v_o[L"spw"_k]) : (v_o[L"mono"_k] ? v_o[L"mono"_k] : flatten({v_c}).invoke(L"reduce"_k, {formula([&](Arguments args45) mutable -> V {
            V v_s = args45[0];
            V v_ch = args45[1];
            return (v_s + root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch}));
        }), V(0)})));
    });
    V v_rowW = formula([=](Arguments args46) mutable -> V {
        V v_row = args46[0];
        V v_font = args46[1];
        V v_o = args46[2];
        return (v_row.invoke(L"reduce"_k, {formula([&](Arguments args47) mutable -> V {
            V v_s = args47[0];
            V v_c = args47[1];
            return (v_s + v_advOf({v_font, v_c, v_o}));
        }), V(0)}) + (([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"track"_k]) * maximum({V(0), (v_row[L"length"_k] - V(1))})));
    });
    V v_layRows = formula([=](Arguments args48) mutable -> V {
        V v_txt = args48[0];
        V v_font = args48[1];
        V v_bw = args48[2];
        V v_bh = args48[3];
        V v_o = fallback(args48[4], record());
        V v_lead = ([&](V t)->V{return t.present() ? t : V(1.2);})(v_o[L"lead"_k]);
        V v_maxR = ([&](V t)->V{return bool(t) ? t : V(1);})(v_o[L"maxR"_k]);
        V v_tr = ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"track"_k]);
        V v_best = V(nullptr);
        for(V v_R = V(1); V(v_R <= v_maxR); (v_R++)){
            verifyBudget();
            V v_rows = v_rowCells({v_txt, v_R});
            if(([&](V t)->V{return bool(t) ? V(v_rows[L"length"_k] <= v_best[L"rows"_k][L"length"_k]) : t;})(v_best)){
                continue;
            }
            V v_ws = v_rows.invoke(L"map"_k, {formula([&](Arguments args49) mutable -> V {
                V v_r = args49[0];
                return maximum({V(0.3), v_rowW({v_r, v_font, v_o})});
            })});
            V v_size = minimum({(v_bw / maximum(flatten({v_ws}).items())), (v_bh / ((v_rows[L"length"_k] * v_lead) - (v_lead - V(1)))), ([&](V t)->V{return bool(t) ? t : V(1000000000);})(v_o[L"cap"_k])});
            if(([&](V t)->V{return bool(t) ? t : V(v_size > (v_best[L"size"_k] * V(1.04)));})(V(!v_best))){
                (v_best = record({{L"rows"_k, v_rows}, {L"ws"_k, v_ws}, {L"size"_k, v_size}}));
            }
        }
        V v_g = list({});
        V v_R = v_best[L"rows"_k][L"length"_k];
        V v_gi = V(0);
        v_best[L"rows"_k].invoke(L"forEach"_k, {formula([&](Arguments args50) mutable -> V {
            V v_row = args50[0];
            V v_r = args50[1];
            V v_x = ((-v_best[L"ws"_k][v_r]) / V(2));
            v_row.invoke(L"forEach"_k, {formula([&](Arguments args51) mutable -> V {
                V v_c = args51[0];
                V v_j = args51[1];
                V v_a = v_advOf({v_font, v_c, v_o});
                if(V(!v_isSp({v_c}))){
                    v_g.invoke(L"push"_k, {record({{L"t"_k, v_c}, {L"i"_k, (v_gi++)}, {L"r"_k, v_r}, {L"j"_k, v_j}, {L"ex"_k, (v_x + (v_a / V(2)))}, {L"ey"_k, ((v_r - ((v_R - V(1)) / V(2))) * v_lead)}, {L"a"_k, v_a}})});
                }
                (v_x += (v_a + v_tr));
                return {};
            })});
            return {};
        })});
        return record({{L"g"_k, v_g}, {L"size"_k, v_best[L"size"_k]}, {L"R"_k, v_R}, {L"ws"_k, v_best[L"ws"_k]}, {L"n"_k, v_gi}, {L"lead"_k, v_lead}});
    });
    V v_sqz = formula([=](Arguments args52) mutable -> V {
        V v_c = args52[0];
        return (V(flatten({v_c})[L"length"_k] > V(1)) ? V(0.68) : V(1));
    });
    V v_miOf = formula([=](Arguments args53) mutable -> V {
        V v_i = args53[0];
        V v_n = args53[1];
        return (V(v_n <= V(10)) ? v_i : round(((v_i * V(10)) / v_n)));
    });
    V v_put = formula([=](Arguments args54) mutable -> V {
        V v_env = args54[0];
        V v_g = args54[1];
        V v_n = args54[2];
        V v_it = args54[3];
        return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_g[L"t"_k]}, {L"mi"_k, v_miOf({v_g[L"i"_k], v_n})}, {L"color"_k, v_env[L"sc"_k][L"fg"_k]}}), v_it})});
    });
    V v_copyStyle = formula([=](Arguments args55) mutable -> V {
        V v_env = args55[0];
        V v_kind = args55[1];
        V v_size = args55[2];
        V v_k = fallback(args55[3], V(1));
        V v_sc = v_env[L"sc"_k];
        if(V(v_kind == L"dim"_v)){
            return record({{L"color"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.3)})}, {L"alpha"_k, (V(0.9) * v_k)}});
        }
        if(V(v_kind == L"lines"_v)){
            return record({{L"pattern"_k, L"lines"_v}, {L"patternColor"_k, v_sc[L"fg"_k]}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (V(0.75) * v_k)}});
        }
        if(V(v_kind == L"dots"_v)){
            return record({{L"pattern"_k, L"dots"_v}, {L"patternColor"_k, v_sc[L"fg"_k]}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (V(0.8) * v_k)}});
        }
        if(V(v_kind == L"stripes"_v)){
            return record({{L"pattern"_k, L"stripes"_v}, {L"patternColor"_k, v_accentOn({v_sc})}, {L"color"_k, v_accentOn({v_sc})}, {L"alpha"_k, (V(0.85) * v_k)}});
        }
        return record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.5), (v_size * V(0.016))})}, {L"strokeColor"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (V(0.75) * v_k)}});
    });
    v_reg({L"xdHelix"_v, record({
        {L"name"_k, L"二重らせん"_v},
        {L"en"_k, L"Double Helix"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"wave"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args56) mutable -> V {
            V v_n = args56[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args57) mutable -> V {
            V v_rng = args57[0];
            V v_cut = args57[1];
            V v_st = args57[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"turns"_k, v_rng.invoke(L"range"_k, {V(0.9), V(1.5)})}, {L"speed"_k, ([&]()->V{V before8419=v_rng.invoke(L"range"_k, {V(16), V(30)});return before8419 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"rungs"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"dot"_k, v_rng.invoke(L"pick"_k, {list({L"dot"_v, L"ring"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V item59 = v_base({v_env});
            V v_W = item59[L"W"_k];
            V v_H = item59[L"H"_k];
            V v_sc = item59[L"sc"_k];
            V v_Pm = item59[L"Pm"_k];
            V v_M = item59[L"M"_k];
            V v_port = item59[L"port"_k];
            V v_txt = item59[L"txt"_k];
            V v_out = item59[L"out"_k];
            V v_lw = item59[L"lw"_k];
            V v_sl = v_cellsOf({v_txt});
            V v_N = v_sl[L"length"_k];
            V v_n = v_sl.invoke(L"filter"_k, {formula([&](Arguments args60) mutable -> V {
                V v_c = args60[0];
                return V(!v_isSp({v_c}));
            })})[L"length"_k];
            V v_K = V(1.08);
            V v_size = (v_port ? minimum({((v_H * V(0.8)) / (v_N * v_K)), (v_W * V(0.24))}) : minimum({((v_W * V(0.84)) / (v_N * v_K)), (v_M * V(0.2))}));
            V v_amp = (v_port ? minimum({(v_size * V(0.7)), ((v_W * V(0.44)) - (v_size * V(0.62)))}) : (v_size * V(0.62)));
            V v_ph0 = ((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) * v_DEG);
            V v_q = (v_inE({v_env, V(0.5)}) * v_out);
            V v_acc = v_accentOn({v_sc});
            V v_at = formula([=](Arguments args61) mutable -> V {
                V v_s = args61[0];
                V v_ph = ((((V(v_N > V(1)) ? (v_s / (v_N - V(1))) : V(0.5)) * v_Pm[L"turns"_k]) * v_TAU) + v_ph0);
                V v_a = (((v_s - ((v_N - V(1)) / V(2))) * v_size) * v_K);
                V v_o = (V(std::sin((v_ph).number())) * v_amp);
                V v_c = V(std::cos((v_ph).number()));
                return (v_port ? record({{L"x"_k, ((v_W / V(2)) + v_o)}, {L"y"_k, ((v_H / V(2)) + v_a)}, {L"xb"_k, ((v_W / V(2)) - v_o)}, {L"yb"_k, ((v_H / V(2)) + v_a)}, {L"c"_k, v_c}}) : record({{L"x"_k, ((v_W / V(2)) + v_a)}, {L"y"_k, ((v_H / V(2)) + v_o)}, {L"xb"_k, ((v_W / V(2)) + v_a)}, {L"yb"_k, ((v_H / V(2)) - v_o)}, {L"c"_k, v_c}}));
            });
            V v_pts = list({});
            for(V v_k = V(0); V(v_k <= V(48)); (v_k++)){
                verifyBudget();
                V v_p = v_at({((-V(0.4)) + (((v_N - V(0.2)) * v_k) / V(48)))});
                v_pts.invoke(L"push"_k, {list({v_p[L"xb"_k], v_p[L"yb"_k]})});
            }
            v_env.invoke(L"polyPartial"_k, {v_pts, v_inE({v_env, V(0.8)}), v_sc[L"sub"_k], (v_lw * V(1.2)), (V(0.45) * v_out), V(false)});
            V v_items = list({});
            V v_gi = V(0);
            v_sl.invoke(L"forEach"_k, {formula([&](Arguments args62) mutable -> V {
                V v_c = args62[0];
                V v_s = args62[1];
                V v_p = v_at({v_s});
                V v_e = (v_stg({v_env, v_s, V(0.03), V(0.4)}) * v_out);
                if(v_Pm[L"rungs"_k]){
                    v_Ln({v_env, v_p[L"x"_k], v_p[L"y"_k], v_p[L"xb"_k], v_p[L"yb"_k], v_sc[L"sub"_k], v_lw, (V(0.28) * v_e)});
                }
                V v_r = (((v_size * V(0.075)) * (V(1) - (V(0.4) * v_p[L"c"_k]))) * v_e);
                if(V(v_Pm[L"dot"_k] == L"ring"_v)){
                    v_ringS({v_env, v_p[L"xb"_k], v_p[L"yb"_k], (v_r * V(1.2)), v_acc, (v_lw * V(1.5)), (V(0.9) * v_out)});
                }else{
                    v_disc({v_env, v_p[L"xb"_k], v_p[L"yb"_k], v_r, v_acc, (V(0.9) * v_out)});
                }
                if(V(!v_isSp({v_c}))){
                    v_items.invoke(L"push"_k, {record({{L"t"_k, v_c}, {L"i"_k, (v_gi++)}, {L"p"_k, v_p}})});
                }
                return {};
            })});
            v_items.invoke(L"sort"_k, {formula([&](Arguments args63) mutable -> V {
                V v_a = args63[0];
                V v_b = args63[1];
                return (v_a[L"p"_k][L"c"_k] - v_b[L"p"_k][L"c"_k]);
            })});
            V v_bb = V(nullptr);
            V sourceentry64 = v_items;
            for(V entry64 : sourceentry64.each()){
                verifyBudget();
                V v_g = entry64;
                (v_bb = v_U({v_bb, v_put({v_env, v_g, v_n, record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * (V(1) + (V(0.16) * v_g[L"p"_k][L"c"_k])))}, {L"sx"_k, v_sqz({v_g[L"t"_k]})}, {L"x"_k, v_g[L"p"_k][L"x"_k]}, {L"y"_k, v_g[L"p"_k][L"y"_k]}})})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdConstellation"_v, record({
        {L"name"_k, L"星座つなぎ"_v},
        {L"en"_k, L"Constellation"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"ae"_k, L"scatter"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args65) mutable -> V {
            V v_n = args65[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args66) mutable -> V {
            V v_rng = args66[0];
            V v_cut = args66[1];
            V v_st = args66[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"body"_v})})})}, {L"jit"_k, v_rng.invoke(L"range"_k, {V(0.18), V(0.28)})}, {L"star"_k, v_rng.invoke(L"pick"_k, {list({L"dot"_v, L"cross"_v})})}, {L"extra"_k, v_rng.invoke(L"int"_k, {V(6), V(11)})}, {L"turn"_k, ([&]()->V{V before10751=v_rng.invoke(L"range"_k, {V(0.5), V(1.1)});return before10751 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}});
        })},
        {L"render"_k, formula([=](Arguments args67) mutable -> V {
            V v_env = args67[0];
            V item68 = v_base({v_env});
            V v_W = item68[L"W"_k];
            V v_H = item68[L"H"_k];
            V v_sc = item68[L"sc"_k];
            V v_Pm = item68[L"Pm"_k];
            V v_M = item68[L"M"_k];
            V v_port = item68[L"port"_k];
            V v_txt = item68[L"txt"_k];
            V v_out = item68[L"out"_k];
            V v_lw = item68[L"lw"_k];
            V v_seed = item68[L"seed"_k];
            V v_cut = item68[L"cut"_k];
            V v_lt = item68[L"lt"_k];
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.74)), (v_H * V(0.56)), record({{L"mono"_k, V(1)}, {L"track"_k, V(0.42)}, {L"lead"_k, V(1.8)}, {L"maxR"_k, (v_port ? V(5) : V(3))}, {L"cap"_k, (v_M * V(0.19))}})});
            V v_size = v_L[L"size"_k];
            V v_rot = (((v_lt - (v_cut[L"dur"_k] / V(2))) * v_Pm[L"turn"_k]) * v_DEG);
            V v_cr = V(std::cos((v_rot).number()));
            V v_sr = V(std::sin((v_rot).number()));
            V v_pt = v_L[L"g"_k].invoke(L"map"_k, {formula([&](Arguments args69) mutable -> V {
                V v_g = args69[0];
                V v_x = ((v_g[L"ex"_k] + (root[L"rs"_k]({v_seed, v_g[L"i"_k], V(1)}) * v_Pm[L"jit"_k])) * v_size);
                V v_y = ((v_g[L"ey"_k] + ((root[L"rs"_k]({v_seed, v_g[L"i"_k], V(2)}) * v_Pm[L"jit"_k]) * V(1.5))) * v_size);
                return record({{L"g"_k, v_g}, {L"k"_k, (V(0.8) + (V(0.4) * root[L"r"_k]({v_seed, v_g[L"i"_k], V(3)})))}, {L"x"_k, (((v_W / V(2)) + (v_x * v_cr)) - (v_y * v_sr))}, {L"y"_k, (((v_H / V(2)) + (v_x * v_sr)) + (v_y * v_cr))}});
            })});
            for(V v_k = V(0); V(v_k < v_Pm[L"extra"_k]); (v_k++)){
                verifyBudget();
                V v_x0 = (((root[L"r"_k]({v_seed, v_k, V(11)}) - V(0.5)) * v_W) * V(0.88));
                V v_y0 = (((root[L"r"_k]({v_seed, v_k, V(12)}) - V(0.5)) * v_H) * V(0.84));
                V v_x = (((v_W / V(2)) + (v_x0 * v_cr)) - (v_y0 * v_sr));
                V v_y = (((v_H / V(2)) + (v_x0 * v_sr)) + (v_y0 * v_cr));
                V v_a = (((V(0.3) + (V(0.3) * V(std::sin((((v_lt * V(2.2)) + (v_k * V(1.7)))).number())))) * v_inC({v_env, V(0.5), (v_k * V(0.04))})) * v_out);
                V v_r = (v_lw * (V(1.4) + (V(1.6) * root[L"r"_k]({v_seed, v_k, V(13)}))));
                if(v_pt.invoke(L"some"_k, {formula([&](Arguments args70) mutable -> V {
                    V v_p = args70[0];
                    return V(V(std::hypot(((v_p[L"x"_k] - v_x)).number(), ((v_p[L"y"_k] - v_y)).number())) < (v_size * V(0.6)));
                })})){
                    continue;
                }
                if(V(v_Pm[L"star"_k] == L"cross"_v)){
                    v_Ln({v_env, (v_x - (v_r * V(2.4))), v_y, (v_x + (v_r * V(2.4))), v_y, v_sc[L"sub"_k], v_lw, v_a});
                    v_Ln({v_env, v_x, (v_y - (v_r * V(2.4))), v_x, (v_y + (v_r * V(2.4))), v_sc[L"sub"_k], v_lw, v_a});
                }else{
                    v_disc({v_env, v_x, v_y, v_r, v_sc[L"sub"_k], v_a});
                }
            }
            for(V v_i = V(0); V(v_i < (v_pt[L"length"_k] - V(1))); (v_i++)){
                verifyBudget();
                V v_a = v_pt[v_i];
                V v_b = v_pt[(v_i + V(1))];
                V v_d = V(std::hypot(((v_b[L"x"_k] - v_a[L"x"_k])).number(), ((v_b[L"y"_k] - v_a[L"y"_k])).number()));
                V v_ra = ((v_size * v_a[L"k"_k]) * V(0.6));
                V v_rb = ((v_size * v_b[L"k"_k]) * V(0.6));
                if(V(v_d < ((v_ra + v_rb) + (v_size * V(0.08))))){
                    continue;
                }
                V v_ux = ((v_b[L"x"_k] - v_a[L"x"_k]) / v_d);
                V v_uy = ((v_b[L"y"_k] - v_a[L"y"_k]) / v_d);
                V v_e = v_stg({v_env, v_i, V(0.07), V(0.45)});
                V v_x0 = (v_a[L"x"_k] + (v_ux * v_ra));
                V v_y0 = (v_a[L"y"_k] + (v_uy * v_ra));
                V v_x1 = v_lerp({v_x0, (v_b[L"x"_k] - (v_ux * v_rb)), v_e});
                V v_y1 = v_lerp({v_y0, (v_b[L"y"_k] - (v_uy * v_rb)), v_e});
                v_Ln({v_env, v_x0, v_y0, v_x1, v_y1, v_sc[L"sub"_k], (v_lw * V(1.2)), ((V(v_a[L"g"_k][L"r"_k] == v_b[L"g"_k][L"r"_k]) ? V(0.7) : V(0.3)) * v_out)});
                v_disc({v_env, v_x0, v_y0, (v_lw * V(2)), v_accentOn({v_sc}), (v_out * v_e)});
                v_disc({v_env, v_x1, v_y1, (v_lw * V(2)), v_accentOn({v_sc}), (v_out * v_e)});
            }
            V v_bb = V(nullptr);
            V sourceentry71 = v_pt;
            for(V entry71 : sourceentry71.each()){
                verifyBudget();
                V v_p = entry71;
                (v_bb = v_U({v_bb, v_put({v_env, v_p[L"g"_k], v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * v_p[L"k"_k])}, {L"sx"_k, v_sqz({v_p[L"g"_k][L"t"_k]})}, {L"x"_k, v_p[L"x"_k]}, {L"y"_k, v_p[L"y"_k]}})})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdBrick"_v, record({
        {L"name"_k, L"レンガ積み"_v},
        {L"en"_k, L"Brick Bond"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"tile"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args72) mutable -> V {
            V v_n = args72[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args73) mutable -> V {
            V v_rng = args73[0];
            V v_cut = args73[1];
            V v_st = args73[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"line"_v, L"line"_v, L"fill"_v})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"off"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1)})})}});
        })},
        {L"render"_k, formula([=](Arguments args74) mutable -> V {
            V v_env = args74[0];
            V item75 = v_base({v_env});
            V v_W = item75[L"W"_k];
            V v_H = item75[L"H"_k];
            V v_sc = item75[L"sc"_k];
            V v_Pm = item75[L"Pm"_k];
            V v_M = item75[L"M"_k];
            V v_port = item75[L"port"_k];
            V v_txt = item75[L"txt"_k];
            V v_out = item75[L"out"_k];
            V v_lw = item75[L"lw"_k];
            V v_seed = item75[L"seed"_k];
            V v_best = V(nullptr);
            for(V v_R = V(1); V(v_R <= (v_port ? V(6) : V(3))); (v_R++)){
                verifyBudget();
                V v_rows = v_rowCells({v_txt, v_R});
                if(([&](V t)->V{return bool(t) ? V(v_rows[L"length"_k] <= v_best[L"rows"_k][L"length"_k]) : t;})(v_best)){
                    continue;
                }
                V v_per = maximum(flatten({v_rows.invoke(L"map"_k, {formula([&](Arguments args76) mutable -> V {
                    V v_r = args76[0];
                    return v_r[L"length"_k];
                })})}).items());
                V v_s = minimum({((v_W * V(0.86)) / ((v_per + V(0.5)) * V(1.22))), ((v_H * V(0.74)) / (v_rows[L"length"_k] * V(1.3))), (v_M * V(0.26))});
                if(([&](V t)->V{return bool(t) ? t : V(v_s > (v_best[L"s"_k] * V(1.04)));})(V(!v_best))){
                    (v_best = record({{L"rows"_k, v_rows}, {L"per"_k, v_per}, {L"s"_k, v_s}}));
                }
            }
            V item77 = v_best;
            V v_rows = item77[L"rows"_k];
            V v_per = item77[L"per"_k];
            V v_s = item77[L"s"_k];
            V v_R = v_rows[L"length"_k];
            V v_bw = (v_s * V(1.22));
            V v_bh = (v_s * V(1.3));
            V v_ww = ((v_per + V(0.5)) * v_bw);
            V v_left = ((v_W / V(2)) - (v_ww / V(2)));
            V v_top = ((v_H / V(2)) - ((v_R * v_bh) / V(2)));
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_col = v_subOn({v_sc});
            V v_gap = maximum({(v_lw * V(2)), (v_s * V(0.035))});
            V v_x0r = formula([=](Arguments args78) mutable -> V {
                V v_r = args78[0];
                return (v_left + ((((v_r + v_Pm[L"off"_k]) % V(2)) * v_bw) / V(2)));
            });
            if(V(v_Pm[L"style"_k] == L"line"_v)){
                for(V v_r = V(0); V(v_r <= v_R); (v_r++)){
                    verifyBudget();
                    V v_e = v_inE({v_env, V(0.5), (v_r * V(0.05))});
                    v_Ln({v_env, v_left, (v_top + (v_r * v_bh)), (v_left + (v_ww * v_e)), (v_top + (v_r * v_bh)), v_col, (v_lw * V(1.4)), (V(0.8) * v_out)});
                }
                for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                    verifyBudget();
                    V v_xs = list({v_left, (v_left + v_ww)});
                    for(V v_j = V(0); V(v_j <= v_per); (v_j++)){
                        verifyBudget();
                        v_xs.invoke(L"push"_k, {(v_x0r({v_r}) + (v_j * v_bw))});
                    }
                    v_xs.invoke(L"forEach"_k, {formula([&](Arguments args79) mutable -> V {
                        V v_x = args79[0];
                        V v_j = args79[1];
                        V v_e = v_inE({v_env, V(0.35), ((V(0.12) + (v_r * V(0.05))) + (v_j * V(0.02)))});
                        v_Ln({v_env, v_x, (v_top + (v_r * v_bh)), v_x, ((v_top + (v_r * v_bh)) + (v_bh * v_e)), v_col, (v_lw * V(1.4)), (V(0.8) * v_out)});
                        return {};
                    })});
                }
            }else{
                for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                    verifyBudget();
                    V v_x0 = v_x0r({v_r});
                    V v_cells = list({});
                    if(V(v_x0 > (v_left + V(1)))){
                        v_cells.invoke(L"push"_k, {list({v_left, v_x0})});
                    }
                    for(V v_j = V(0); V(v_j < v_per); (v_j++)){
                        verifyBudget();
                        v_cells.invoke(L"push"_k, {list({(v_x0 + (v_j * v_bw)), (v_x0 + ((v_j + V(1)) * v_bw))})});
                    }
                    if(V((v_x0 + (v_per * v_bw)) < ((v_left + v_ww) - V(1)))){
                        v_cells.invoke(L"push"_k, {list({(v_x0 + (v_per * v_bw)), (v_left + v_ww)})});
                    }
                    v_cells.invoke(L"forEach"_k, {formula([&](Arguments args80) mutable -> V {
                        V v_c = args80[0];
                        V v_j = args80[1];
                        V v_e = (v_E[L"outBack"_k]({v_clamp({(((v_env[L"lt"_k] - (v_r * V(0.05))) - (v_j * V(0.025))) / V(0.35))}), V(1.4)}) * v_out);
                        if(V(v_e > V(0.01))){
                            v_Rc({v_env, (v_c[V(0)] + (v_gap / V(2))), (((v_top + (v_r * v_bh)) + (v_gap / V(2))) + (((v_bh - v_gap) * (V(1) - v_e)) / V(2))), ((v_c[V(1)] - v_c[V(0)]) - v_gap), ((v_bh - v_gap) * v_e), v_dimOf({v_sc}), V(1)});
                        }
                        return {};
                    })});
                }
            }
            if(v_Pm[L"acc"_k]){
                V v_r = (root[L"h"_k]({v_seed, V(5)}) % v_R);
                V v_onL = V(((v_r + v_Pm[L"off"_k]) % V(2)) == V(1));
                V v_e = (v_E[L"outBack"_k]({v_clamp({((v_env[L"lt"_k] - V(0.3)) / V(0.35))}), V(1.6)}) * v_out);
                if(V(v_e > V(0.01))){
                    v_Rc({v_env, ((v_onL ? v_left : ((v_left + v_ww) - (v_bw / V(2)))) + (v_gap / V(2))), ((v_top + (v_r * v_bh)) + (v_gap / V(2))), ((v_bw / V(2)) - v_gap), ((v_bh - v_gap) * v_e), v_accentOn({v_sc}), V(1)});
                }
            }
            V v_bb = V(nullptr);
            V v_gi = V(0);
            v_rows.invoke(L"forEach"_k, {formula([&](Arguments args81) mutable -> V {
                V v_row = args81[0];
                V v_r = args81[1];
                return v_row.invoke(L"forEach"_k, {formula([&](Arguments args82) mutable -> V {
                    V v_c = args82[0];
                    V v_j = args82[1];
                    if(v_isSp({v_c})){
                        return V{};
                    }
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_s}, {L"sx"_k, v_sqz({v_c})}, {L"x"_k, (v_x0r({v_r}) + ((v_j + V(0.5)) * v_bw))}, {L"y"_k, (v_top + ((v_r + V(0.5)) * v_bh))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miOf({(v_gi++), v_n})}})})}));
                    return {};
                })});
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xdMirrorAxis"_v, record({
        {L"name"_k, L"鏡合わせ"_v},
        {L"en"_k, L"Centre Mirror"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"calm"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args83) mutable -> V {
            V v_n = args83[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args84) mutable -> V {
            V v_rng = args84[0];
            V v_cut = args84[1];
            V v_st = args84[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), (-V(1)), V(1)})})}, {L"copy"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"dim"_v, L"lines"_v})})}, {L"ticks"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V item86 = v_base({v_env});
            V v_W = item86[L"W"_k];
            V v_H = item86[L"H"_k];
            V v_sc = item86[L"sc"_k];
            V v_Pm = item86[L"Pm"_k];
            V v_M = item86[L"M"_k];
            V v_port = item86[L"port"_k];
            V v_txt = item86[L"txt"_k];
            V v_out = item86[L"out"_k];
            V v_lw = item86[L"lw"_k];
            V v_it;
            if(v_port){
                V v_n = root[L"glyphCount"_k]({v_txt});
                V v_text = v_linesOf({v_txt, (V(v_n > V(8)) ? V(2) : V(1))});
                V v_o = record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}});
                V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.36)), (v_H * V(0.8)), v_o}), (v_M * V(0.28))});
                V v_gap = maximum({(v_size * V(0.14)), (v_M * V(0.022))});
                (v_it = record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, (v_H / V(2))}, {L"vertical"_k, V(true)}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}}));
                (v_it.at(L"x"_k) = ((v_W / V(2)) + (v_Pm[L"side"_k] * (v_gap + (root[L"measure"_k]({v_it})[L"w"_k] / V(2))))));
            }else{
                V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.4)), (v_H * V(0.62)), record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), V(4)});
                V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.3))});
                V v_gap = maximum({(v_size * V(0.14)), (v_M * V(0.022))});
                (v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + (v_Pm[L"side"_k] * v_gap))}, {L"y"_k, (v_H / V(2))}, {L"align"_k, (V(v_Pm[L"side"_k] < V(0)) ? L"right"_v : L"left"_v)}, {L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}}));
            }
            V v_e = v_inE({v_env, V(0.6)});
            V v_L = ((v_H * V(0.4)) * v_e);
            v_Ln({v_env, (v_W / V(2)), ((v_H / V(2)) - v_L), (v_W / V(2)), ((v_H / V(2)) + v_L), v_accentOn({v_sc}), (v_lw * V(2)), v_out});
            if(v_Pm[L"ticks"_k]){
                for(V v_k = (-V(6)); V(v_k <= V(6)); (v_k++)){
                    verifyBudget();
                    V v_y = ((v_H / V(2)) + ((v_k * v_H) * V(0.06)));
                    if(V(V(std::abs(((v_y - (v_H / V(2)))).number())) < v_L)){
                        v_Ln({v_env, ((v_W / V(2)) - (v_M * V(0.012))), v_y, ((v_W / V(2)) + (v_M * V(0.012))), v_y, v_accentOn({v_sc}), v_lw, (V(0.7) * v_out)});
                    }
                }
            }
            V v_kf = v_inE({v_env, V(0.7), V(0.12)});
            if(V(v_kf > V(0.01))){
                v_mainOnly({v_env, formula([=](Arguments args87) mutable -> V {
                    V v_ctx = args87[0];
                    v_ctx.invoke(L"translate"_k, {(v_W / V(2)), V(0)});
                    v_ctx.invoke(L"scale"_k, {(-v_kf), V(1)});
                    v_ctx.invoke(L"translate"_k, {((-v_W) / V(2)), V(0)});
                    v_env.invoke(L"draw"_k, {assign({record(), v_it, v_copyStyle({v_env, v_Pm[L"copy"_k], v_it[L"size"_k], (v_kf * v_out)}), record({{L"ghost"_k, V(false)}})})});
                    return {};
                })});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xdUpSide"_v, record({
        {L"name"_k, L"縦横交互"_v},
        {L"en"_k, L"Upright Sideways"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"ae"_k, L"mixed"_v},
        {L"w"_k, V(0.6)},
        {L"fits"_k, formula([=](Arguments args88) mutable -> V {
            V v_n = args88[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args89) mutable -> V {
            V v_rng = args89[0];
            V v_cut = args89[1];
            V v_st = args89[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"pairs"_v})})}, {L"sgn"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"marks"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"swap"_k, v_rng.invoke(L"chance"_k, {V(0.55)})}});
        })},
        {L"render"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V item91 = v_base({v_env});
            V v_W = item91[L"W"_k];
            V v_H = item91[L"H"_k];
            V v_sc = item91[L"sc"_k];
            V v_Pm = item91[L"Pm"_k];
            V v_M = item91[L"M"_k];
            V v_port = item91[L"port"_k];
            V v_txt = item91[L"txt"_k];
            V v_out = item91[L"out"_k];
            V v_lw = item91[L"lw"_k];
            V v_cut = item91[L"cut"_k];
            V v_lt = item91[L"lt"_k];
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.62)), record({{L"mono"_k, V(1.12)}, {L"lead"_k, V(1.3)}, {L"maxR"_k, (v_port ? V(4) : V(2))}, {L"cap"_k, (v_M * V(0.26))}})});
            V v_size = v_L[L"size"_k];
            V v_tw = (([&](V t)->V{return bool(t) ? V(v_cut[L"dur"_k] > V(1.8)) : t;})(v_Pm[L"swap"_k]) ? v_E[L"inOutCubic"_k]({v_clamp({((v_lt - (v_cut[L"dur"_k] * V(0.5))) / V(0.45))})}) : V(0));
            V v_acc = v_accentOn({v_sc});
            V v_bb = V(nullptr);
            V sourceentry92 = v_L[L"g"_k];
            for(V entry92 : sourceentry92.each()){
                verifyBudget();
                V v_g = entry92;
                V v_side = (V(v_Pm[L"mode"_k] == L"alt"_v) ? V((v_g[L"i"_k] % V(2)) == V(1)) : V(((v_g[L"i"_k] >> V(1)) % V(2)) == V(1)));
                V v_f = (v_side ? (V(1) - v_tw) : v_tw);
                V v_x = ((v_W / V(2)) + (v_g[L"ex"_k] * v_size));
                V v_y = ((v_H / V(2)) + (v_g[L"ey"_k] * v_size));
                if(v_Pm[L"marks"_k]){
                    V v_e = (v_stg({v_env, v_g[L"i"_k], V(0.04), V(0.35)}) * v_out);
                    V v_d = (v_size * V(0.6));
                    V v_h = (v_size * V(0.26));
                    v_Ln({v_env, (v_x - v_h), (v_y + v_d), (v_x + v_h), (v_y + v_d), v_acc, (v_lw * V(2)), (v_e * (V(1) - v_f))});
                    v_Ln({v_env, (v_x - (v_Pm[L"sgn"_k] * v_d)), (v_y - v_h), (v_x - (v_Pm[L"sgn"_k] * v_d)), (v_y + v_h), v_acc, (v_lw * V(2)), (v_e * v_f)});
                }
                (v_bb = v_U({v_bb, v_put({v_env, v_g, v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_sqz({v_g[L"t"_k]})}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, ((V(90) * v_Pm[L"sgn"_k]) * v_f)}})})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdPivotFan"_v, record({
        {L"name"_k, L"回転コピー"_v},
        {L"en"_k, L"Pivot Fan"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"emph"_k, V(1.2)},
        {L"fits"_k, formula([=](Arguments args93) mutable -> V {
            V v_n = args93[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args94) mutable -> V {
            V v_rng = args94[0];
            V v_cut = args94[1];
            V v_st = args94[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({L"up"_v, L"down"_v, L"both"_v})})}, {L"K"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"step"_k, v_rng.invoke(L"range"_k, {V(6.5), V(10)})}, {L"pv"_k, v_rng.invoke(L"pick"_k, {list({L"l"_v, L"l"_v, L"r"_v})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"dim"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args95) mutable -> V {
            V v_env = args95[0];
            V item96 = v_base({v_env});
            V v_W = item96[L"W"_k];
            V v_H = item96[L"H"_k];
            V v_sc = item96[L"sc"_k];
            V v_Pm = item96[L"Pm"_k];
            V v_M = item96[L"M"_k];
            V v_port = item96[L"port"_k];
            V v_txt = item96[L"txt"_k];
            V v_out = item96[L"out"_k];
            V v_lw = item96[L"lw"_k];
            V v_lt = item96[L"lt"_k];
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * (v_port ? V(0.76) : V(0.6))), (v_H * V(0.26)), record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}}), (v_port ? V(3) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.2))});
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_H / V(2)) + (((V(v_Pm[L"dir"_k] == L"up"_v) ? V(1) : (V(v_Pm[L"dir"_k] == L"down"_v) ? (-V(1)) : V(0))) * v_H) * (v_port ? V(0.1) : V(0.15))))}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_sp = (V(v_Pm[L"pv"_k] == L"l"_v) ? (-V(1)) : V(1));
            V v_px = ((v_W / V(2)) + (v_sp * ((v_m[L"w"_k] / V(2)) + (v_size * V(0.2)))));
            V v_py = v_it[L"y"_k];
            (v_it.at(L"x"_k) -= ((v_sp * v_size) * V(0.1)));
            V v_a = ((v_Pm[L"step"_k] * (V(0.15) + (V(0.85) * v_inE({v_env, V(0.8)})))) + (v_lt * V(0.45)));
            V v_K = v_Pm[L"K"_k];
            V v_amax = V(0);
            V v_amin = V(0);
            for(V v_k = v_K; V(v_k >= V(1)); (v_k--)){
                verifyBudget();
                V v_up = (V(v_Pm[L"dir"_k] == L"up"_v) ? V(1) : (V(v_Pm[L"dir"_k] == L"down"_v) ? (-V(1)) : ((v_k % V(2)) ? V(1) : (-V(1)))));
                V v_mag = (V(v_Pm[L"dir"_k] == L"both"_v) ? V(std::ceil(((v_k / V(2))).number())) : v_k);
                V v_ang = (((v_up * v_mag) * v_a) * v_sp);
                (v_amax = maximum({v_amax, v_ang}));
                (v_amin = minimum({v_amin, v_ang}));
                V v_al = (((V(0.85) - (V(0.11) * v_mag)) * v_inC({v_env, V(0.4), (V(0.05) * v_mag)})) * v_out);
                if(V(v_al > V(0.01))){
                    v_mainOnly({v_env, formula([=](Arguments args97) mutable -> V {
                        V v_ctx = args97[0];
                        v_ctx.invoke(L"translate"_k, {v_px, v_py});
                        v_ctx.invoke(L"rotate"_k, {(v_ang * v_DEG)});
                        v_ctx.invoke(L"translate"_k, {(-v_px), (-v_py)});
                        v_env.invoke(L"draw"_k, {assign({record(), v_it, v_copyStyle({v_env, v_Pm[L"style"_k], v_size, v_al}), record({{L"ghost"_k, V(false)}})})});
                        return {};
                    })});
                }
            }
            V v_base0 = (V(v_sp < V(0)) ? V(0) : V(180));
            if(V((v_amax - v_amin) > V(0.5))){
                v_env.invoke(L"arc"_k, {v_px, v_py, (v_size * V(0.55)), (v_base0 + v_amin), (v_base0 + v_amax), v_accentOn({v_sc}), (v_lw * V(1.5)), (V(0.8) * v_out), V(false)});
            }
            v_disc({v_env, v_px, v_py, ((v_size * V(0.05)) * v_inE({v_env, V(0.3)})), v_accentOn({v_sc}), v_out});
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xdDrum"_v, record({
        {L"name"_k, L"回転ドラム"_v},
        {L"en"_k, L"Rolling Drum"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"editorial"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args98) mutable -> V {
            V v_n = args98[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args99) mutable -> V {
            V v_rng = args99[0];
            V v_cut = args99[1];
            V v_st = args99[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"dim"_v, L"outline"_v})})}, {L"rails"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args100) mutable -> V {
            V v_env = args100[0];
            V item101 = v_base({v_env});
            V v_W = item101[L"W"_k];
            V v_H = item101[L"H"_k];
            V v_sc = item101[L"sc"_k];
            V v_Pm = item101[L"Pm"_k];
            V v_M = item101[L"M"_k];
            V v_port = item101[L"port"_k];
            V v_txt = item101[L"txt"_k];
            V v_out = item101[L"out"_k];
            V v_lw = item101[L"lw"_k];
            V v_lt = item101[L"lt"_k];
            V v_cut = item101[L"cut"_k];
            V v_K = (v_port ? V(3) : V(2));
            V v_D = V(27);
            V v_maxP = (v_H * (V(v_K == V(2)) ? V(0.215) : V(0.185)));
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.76)), (v_maxP * V(0.72)), record({{L"lead"_k, V(1.1)}, {L"track"_k, V(0.03)}}), (v_port ? V(2) : V(1))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.2))});
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.1)}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_pitch = minimum({v_maxP, (v_m[L"h"_k] + (v_size * V(0.38)))});
            V v_Rd = (v_pitch / V(std::sin(((v_D * v_DEG)).number())));
            V v_drift = (((((v_lt / maximum({V(0.5), v_cut[L"dur"_k]})) - V(0.5)) * v_D) * V(0.7)) * v_Pm[L"dir"_k]);
            V v_hw = ((v_m[L"w"_k] / V(2)) + (v_size * V(0.45)));
            if(v_Pm[L"rails"_k]){
                V v_e = v_inE({v_env, V(0.6)});
                V v_top = ((v_H / V(2)) - ((v_Rd * V(0.99)) * v_e));
                V v_bot = ((v_H / V(2)) + ((v_Rd * V(0.99)) * v_e));
                V sourceentry102 = list({(-V(1)), V(1)});
                for(V entry102 : sourceentry102.each()){
                    verifyBudget();
                    V v_sx = entry102;
                    v_Ln({v_env, ((v_W / V(2)) + (v_sx * v_hw)), v_top, ((v_W / V(2)) + (v_sx * v_hw)), v_bot, v_sc[L"sub"_k], (v_lw * V(1.2)), (V(0.6) * v_out)});
                    for(V v_k = (-V(8)); V(v_k <= V(8)); (v_k++)){
                        verifyBudget();
                        V v_th = ((((v_k * v_D) / V(2)) + v_drift) * v_DEG);
                        if(V(V(std::abs((v_th).number())) > V(1.5))){
                            continue;
                        }
                        V v_y = ((v_H / V(2)) + ((v_Rd * V(std::sin((v_th).number()))) * v_e));
                        V v_c = V(std::cos((v_th).number()));
                        v_Ln({v_env, ((v_W / V(2)) + (v_sx * v_hw)), v_y, ((v_W / V(2)) + (v_sx * (v_hw + (v_size * V(0.12))))), v_y, v_sc[L"sub"_k], (v_lw * V(1.2)), ((V(0.7) * v_c) * v_out)});
                    }
                }
            }
            for(V v_k = (-v_K); V(v_k <= v_K); (v_k++)){
                verifyBudget();
                if(V(!v_k)){
                    continue;
                }
                V v_th = (((v_k * v_D) + v_drift) * v_DEG);
                if(V(V(std::abs((v_th).number())) > V(1.5))){
                    continue;
                }
                V v_c = V(std::cos((v_th).number()));
                V v_al = ((V(std::pow((v_c).number(), (V(1.2)).number())) * v_inC({v_env, V(0.4), (V(std::abs((v_k).number())) * V(0.07))})) * v_out);
                v_env.invoke(L"draw"_k, {assign({record(), v_it, record({{L"y"_k, ((v_H / V(2)) + (v_Rd * V(std::sin((v_th).number()))))}, {L"sy"_k, v_c}}), v_copyStyle({v_env, v_Pm[L"style"_k], v_size, v_al}), record({{L"ghost"_k, V(false)}})})});
            }
            V v_y0 = ((v_H / V(2)) + (v_Rd * V(std::sin(((v_drift * v_DEG)).number()))));
            V v_e = v_inE({v_env, V(0.5), V(0.1)});
            V sourceentry103 = list({(-V(1)), V(1)});
            for(V entry103 : sourceentry103.each()){
                verifyBudget();
                V v_s = entry103;
                v_Ln({v_env, ((v_W / V(2)) - (v_hw * v_e)), (v_y0 + ((v_s * v_pitch) / V(2))), ((v_W / V(2)) + (v_hw * v_e)), (v_y0 + ((v_s * v_pitch) / V(2))), v_accentOn({v_sc}), (v_lw * V(1.5)), v_out});
            }
            return root[L"mainDraw"_k]({v_env, assign({v_it, record({{L"y"_k, v_y0}, {L"sy"_k, V(std::cos(((v_drift * v_DEG)).number()))}})})});
        })}
    })});
    v_reg({L"xdSlowSpread"_v, record({
        {L"name"_k, L"じわ開き"_v},
        {L"en"_k, L"Slow Spread"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.2)},
        {L"fits"_k, formula([=](Arguments args104) mutable -> V {
            V v_n = args104[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args105) mutable -> V {
            V v_rng = args105[0];
            V v_cut = args105[1];
            V v_st = args105[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"open"_v, L"open"_v, L"close"_v})})}, {L"dots"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"arrows"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args106) mutable -> V {
            V v_env = args106[0];
            V item107 = v_base({v_env});
            V v_W = item107[L"W"_k];
            V v_H = item107[L"H"_k];
            V v_sc = item107[L"sc"_k];
            V v_Pm = item107[L"Pm"_k];
            V v_M = item107[L"M"_k];
            V v_port = item107[L"port"_k];
            V v_txt = item107[L"txt"_k];
            V v_out = item107[L"out"_k];
            V v_lw = item107[L"lw"_k];
            V v_lt = item107[L"lt"_k];
            V v_cut = item107[L"cut"_k];
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.5)), (v_H * V(0.6)), record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.4)}, {L"maxR"_k, (v_port ? V(4) : V(2))}, {L"cap"_k, (v_M * V(0.19))}})});
            V v_size = v_L[L"size"_k];
            V v_wmax = (maximum(flatten({v_L[L"ws"_k]}).items()) * v_size);
            V v_fmax = v_clamp({(((v_W * V(0.87)) - v_size) / maximum({V(1), (v_wmax - v_size)})), V(1.15), V(2.3)});
            V v_u = v_clamp({(v_lt / maximum({V(0.6), (v_cut[L"dur"_k] - (v_cut[L"outDur"_k] * V(0.4)))}))});
            V v_k0 = ((V(0.35) * v_E[L"outCubic"_k]({v_u})) + (V(0.65) * v_u));
            V v_k = (V(v_Pm[L"mode"_k] == L"close"_v) ? (V(1) - v_k0) : v_k0);
            V v_f = v_lerp({V(1), v_fmax, v_k});
            V v_acc = v_accentOn({v_sc});
            V v_q = (v_inE({v_env, V(0.4)}) * v_out);
            V v_bb = V(nullptr);
            V v_prev = V(nullptr);
            V sourceentry108 = v_L[L"g"_k];
            for(V entry108 : sourceentry108.each()){
                verifyBudget();
                V v_g = entry108;
                V v_x = ((v_W / V(2)) + ((v_g[L"ex"_k] * v_size) * v_f));
                V v_y = ((v_H / V(2)) + (v_g[L"ey"_k] * v_size));
                if(([&](V t)->V{return bool(t) ? V(v_prev[L"r"_k] == v_g[L"r"_k]) : t;})(([&](V t)->V{return bool(t) ? v_prev : t;})(v_Pm[L"dots"_k]))){
                    v_disc({v_env, ((v_prev[L"x"_k] + v_x) / V(2)), v_y, maximum({(v_lw * V(1.6)), (v_size * V(0.022))}), v_sc[L"sub"_k], (v_clamp({((((v_f - V(1)) / (v_fmax - V(1))) * V(1.6)) - V(0.15))}) * v_out)});
                }
                (v_prev = record({{L"x"_k, v_x}, {L"r"_k, v_g[L"r"_k]}}));
                (v_bb = v_U({v_bb, v_put({v_env, v_g, v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}})})}));
            }
            if(v_Pm[L"arrows"_k]){
                v_L[L"ws"_k].invoke(L"forEach"_k, {formula([&](Arguments args109) mutable -> V {
                    V v_w = args109[0];
                    V v_r = args109[1];
                    V v_y = ((v_H / V(2)) + (((v_r - ((v_L[L"R"_k] - V(1)) / V(2))) * v_L[L"lead"_k]) * v_size));
                    V v_hx = ((((((v_w * v_size) - v_size) / V(2)) * v_f) + (v_size * V(0.5))) + (v_size * V(0.34)));
                    V v_a = (v_size * V(0.11));
                    V v_d = (V(v_Pm[L"mode"_k] == L"close"_v) ? (-V(1)) : V(1));
                    V sourceentry110 = list({(-V(1)), V(1)});
                    for(V entry110 : sourceentry110.each()){
                        verifyBudget();
                        V v_s = entry110;
                        v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) + (v_s * (v_hx - (v_a * v_d)))), (v_y - v_a)}), list({((v_W / V(2)) + (v_s * v_hx)), v_y}), list({((v_W / V(2)) + (v_s * (v_hx - (v_a * v_d)))), (v_y + v_a)})}), v_acc, (v_lw * V(2)), v_q, V(false)});
                    }
                    return {};
                })});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdBentRoad"_v, record({
        {L"name"_k, L"曲がり道"_v},
        {L"en"_k, L"Bent Road"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"mixed"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args111) mutable -> V {
            V v_n = args111[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args112) mutable -> V {
            V v_rng = args112[0];
            V v_cut = args112[1];
            V v_st = args112[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"road"_k, v_rng.invoke(L"pick"_k, {list({L"dim"_v, L"dim"_v, L"accent"_v})})}, {L"arrow"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V item114 = v_base({v_env});
            V v_W = item114[L"W"_k];
            V v_H = item114[L"H"_k];
            V v_sc = item114[L"sc"_k];
            V v_Pm = item114[L"Pm"_k];
            V v_M = item114[L"M"_k];
            V v_port = item114[L"port"_k];
            V v_txt = item114[L"txt"_k];
            V v_out = item114[L"out"_k];
            V v_lw = item114[L"lw"_k];
            V v_sl = v_cellsOf({v_txt});
            V v_N = v_sl[L"length"_k];
            V v_n = v_sl.invoke(L"filter"_k, {formula([&](Arguments args115) mutable -> V {
                V v_c = args115[0];
                return V(!v_isSp({v_c}));
            })})[L"length"_k];
            V v_h1;
            V v_h2;
            V v_v;
            if(v_port){
                (v_h1 = v_clamp({round((v_N * V(0.2))), V(1), V(3)}));
                (v_h2 = (V(v_N >= V(5)) ? v_clamp({round((v_N * V(0.2))), V(1), V(3)}) : V(0)));
                (v_v = ((v_N - v_h1) - v_h2));
            }else{
                (v_v = v_clamp({round((v_N * V(0.22))), V(1), V(4)}));
                (v_h1 = V(std::ceil((((v_N - v_v) / V(2))).number())));
                (v_h2 = ((v_N - v_v) - v_h1));
            }
            V v_cols = (v_h1 + v_h2);
            V v_rowsN = (v_v + V(1));
            V v_cell = minimum({((v_W * V(0.86)) / v_cols), ((v_H * V(0.8)) / v_rowsN), (v_M * V(0.25))});
            V v_size = (v_cell * V(0.82));
            V v_ox = ((v_W / V(2)) - (((v_cols - V(1)) * v_cell) / V(2)));
            V v_oy = ((v_H / V(2)) - (((v_rowsN - V(1)) * v_cell) / V(2)));
            V v_at = formula([=](Arguments args116) mutable -> V {
                V v_s = args116[0];
                return (V(v_s < v_h1) ? list({v_s, V(0)}) : (V(v_s < (v_h1 + v_v)) ? list({(v_h1 - V(1)), ((v_s - v_h1) + V(1))}) : list({(v_h1 + ((v_s - v_h1) - v_v)), v_v})));
            });
            V v_XY = formula([=](Arguments args117) mutable -> V {
                V v_c = args117[0];
                return list({(v_ox + (v_c[V(0)] * v_cell)), (v_oy + (v_c[V(1)] * v_cell))});
            });
            V v_pts = list({list({(v_ox - (v_cell / V(2))), v_oy}), v_XY({list({(v_h1 - V(1)), V(0)})}), v_XY({list({(v_h1 - V(1)), v_v})})});
            if(V(v_h2 > V(0))){
                v_pts.invoke(L"push"_k, {list({((v_ox + ((v_cols - V(1)) * v_cell)) + (v_cell / V(2))), (v_oy + (v_v * v_cell))})});
            }else{
                (v_pts.at(V(2)) = list({v_pts[V(2)][V(0)], (v_pts[V(2)][V(1)] + (v_cell / V(2)))}));
            }
            V v_e = v_E[L"inOutCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(0.6))})});
            V v_rc = (V(v_Pm[L"road"_k] == L"accent"_v) ? root[L"mix"_k]({v_sc[L"bg"_k], v_accentOn({v_sc}), V(0.32)}) : v_dimOf({v_sc}));
            v_env.invoke(L"polyPartial"_k, {v_pts, v_e, v_rc, (v_cell * V(0.96)), v_out, V(false)});
            if(v_Pm[L"arrow"_k]){
                V v_end = v_pts[(v_pts[L"length"_k] - V(1))];
                V v_hz = V(v_h2 > V(0));
                V v_a = (v_cell * V(0.2));
                V v_q = (v_E[L"outBack"_k]({v_clamp({((v_env[L"lt"_k] - V(0.45)) / V(0.3))}), V(1.6)}) * v_out);
                V v_g = (v_cell * V(0.12));
                if(V(v_q > V(0.01))){
                    v_polyF({v_env, (v_hz ? list({list({(v_end[V(0)] + v_g), (v_end[V(1)] - (v_a * v_q))}), list({((v_end[V(0)] + v_g) + ((v_a * V(1.1)) * v_q)), v_end[V(1)]}), list({(v_end[V(0)] + v_g), (v_end[V(1)] + (v_a * v_q))})}) : list({list({(v_end[V(0)] - (v_a * v_q)), (v_end[V(1)] + v_g)}), list({v_end[V(0)], ((v_end[V(1)] + v_g) + ((v_a * V(1.1)) * v_q))}), list({(v_end[V(0)] + (v_a * v_q)), (v_end[V(1)] + v_g)})})), v_accentOn({v_sc}), V(1)});
                }
                v_disc({v_env, (v_pts[V(0)][V(0)] - (v_cell * V(0.14))), v_pts[V(0)][V(1)], ((v_cell * V(0.05)) * v_inE({v_env, V(0.3)})), v_accentOn({v_sc}), v_out});
            }
            V v_bb = V(nullptr);
            V v_gi = V(0);
            v_sl.invoke(L"forEach"_k, {formula([&](Arguments args118) mutable -> V {
                V v_c = args118[0];
                V v_s = args118[1];
                if(v_isSp({v_c})){
                    return V{};
                }
                V v_p = v_XY({v_at({v_s})});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_sqz({v_c})}, {L"x"_k, v_p[V(0)]}, {L"y"_k, v_p[V(1)]}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miOf({(v_gi++), v_n})}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xdStaff"_v, record({
        {L"name"_k, L"五線譜"_v},
        {L"en"_k, L"Music Staff"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"wave"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args119) mutable -> V {
            V v_n = args119[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args120) mutable -> V {
            V v_rng = args120[0];
            V v_cut = args120[1];
            V v_st = args120[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"play"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"stems"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"sig"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}});
        })},
        {L"render"_k, formula([=](Arguments args121) mutable -> V {
            V v_env = args121[0];
            V item122 = v_base({v_env});
            V v_W = item122[L"W"_k];
            V v_H = item122[L"H"_k];
            V v_sc = item122[L"sc"_k];
            V v_Pm = item122[L"Pm"_k];
            V v_M = item122[L"M"_k];
            V v_port = item122[L"port"_k];
            V v_txt = item122[L"txt"_k];
            V v_out = item122[L"out"_k];
            V v_lw = item122[L"lw"_k];
            V v_seed = item122[L"seed"_k];
            V v_lt = item122[L"lt"_k];
            V v_cut = item122[L"cut"_k];
            V v_sl = v_cellsOf({v_txt});
            V v_N = v_sl[L"length"_k];
            V v_n = v_sl.invoke(L"filter"_k, {formula([&](Arguments args123) mutable -> V {
                V v_c = args123[0];
                return V(!v_isSp({v_c}));
            })})[L"length"_k];
            V v_R = (v_port ? v_clamp({V(std::ceil(((v_N / V(4.5))).number())), V(1), V(4)}) : (V(v_N > V(9)) ? V(2) : V(1)));
            V v_per = V(std::ceil(((v_N / v_R)).number()));
            V v_sg = (v_Pm[L"sig"_k] ? V(1.5) : V(0.7));
            V v_size = minimum({((v_W * V(0.86)) / ((v_per * V(1.2)) + v_sg)), ((v_H * V(0.8)) / (v_R * V(3.5))), (v_M * V(0.2))});
            V v_g = (v_size / V(2.5));
            V v_pitch = (v_size * V(1.2));
            V v_sw = ((v_per * v_pitch) + (v_sg * v_size));
            V v_left = ((v_W / V(2)) - (v_sw / V(2)));
            V v_rowH = (v_size * V(3.5));
            V v_acc = v_accentOn({v_sc});
            V v_col = v_subOn({v_sc});
            V v_bb = V(nullptr);
            V v_gi = V(0);
            for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                verifyBudget();
                V v_cy = ((v_H / V(2)) + ((v_r - ((v_R - V(1)) / V(2))) * v_rowH));
                V v_e = v_inE({v_env, V(0.6), (v_r * V(0.08))});
                for(V v_k = V(0); V(v_k < V(5)); (v_k++)){
                    verifyBudget();
                    v_Ln({v_env, v_left, (v_cy + ((v_k - V(2)) * v_g)), (v_left + (v_sw * v_e)), (v_cy + ((v_k - V(2)) * v_g)), v_col, (v_lw * V(1.2)), (V(0.55) * v_out)});
                }
                v_Ln({v_env, v_left, (v_cy - (V(2) * v_g)), v_left, (v_cy + (V(2) * v_g)), v_col, (v_lw * V(1.5)), ((V(0.8) * v_out) * v_e)});
                if(V(v_e > V(0.98))){
                    v_Ln({v_env, (v_left + v_sw), (v_cy - (V(2) * v_g)), (v_left + v_sw), (v_cy + (V(2) * v_g)), v_col, (v_lw * (V(v_r == (v_R - V(1))) ? V(4) : V(1.5))), (V(0.8) * v_out)});
                    if(V(v_r == (v_R - V(1)))){
                        v_Ln({v_env, ((v_left + v_sw) - (v_g * V(0.45))), (v_cy - (V(2) * v_g)), ((v_left + v_sw) - (v_g * V(0.45))), (v_cy + (V(2) * v_g)), v_col, (v_lw * V(1.2)), (V(0.8) * v_out)});
                    }
                }
                if(([&](V t)->V{return bool(t) ? V(v_r == V(0)) : t;})(v_Pm[L"sig"_k])){
                    V v_a = (v_inC({v_env, V(0.4), V(0.15)}) * v_out);
                    v_label({v_env, v_n, (v_left + (v_size * V(0.5))), (v_cy - v_g), record({{L"size"_k, (v_g * V(1.9))}, {L"color"_k, v_col}, {L"alpha"_k, v_a}, {L"track"_k, V(0)}})});
                    v_label({v_env, V(4), (v_left + (v_size * V(0.5))), (v_cy + v_g), record({{L"size"_k, (v_g * V(1.9))}, {L"color"_k, v_col}, {L"alpha"_k, v_a}, {L"track"_k, V(0)}})});
                }
                for(V v_j = V(0); V(v_j < v_per); (v_j++)){
                    verifyBudget();
                    V v_s = ((v_r * v_per) + v_j);
                    if(V(v_s >= v_N)){
                        break;
                    }
                    V v_c = v_sl[v_s];
                    if(v_isSp({v_c})){
                        continue;
                    }
                    V v_lv = v_clamp({round(((V(2.6) * V(std::sin((((v_s * V(1.25)) + v_Pm[L"ph"_k])).number()))) + root[L"rs"_k]({v_seed, v_s, V(4)}))), (-V(3)), V(3)});
                    V v_x = ((v_left + ((v_sg - V(0.1)) * v_size)) + ((v_j + V(0.5)) * v_pitch));
                    V v_y = (v_cy - ((v_lv * v_g) * V(0.5)));
                    if(v_Pm[L"stems"_k]){
                        V v_up = V(v_lv <= V(0));
                        V v_q = (v_stg({v_env, v_s, V(0.04), V(0.35)}) * v_out);
                        V v_sx = (v_x + (((v_up ? V(1) : (-V(1))) * v_size) * V(0.5)));
                        v_Ln({v_env, v_sx, v_y, v_sx, (v_y + ((((v_up ? (-V(1)) : V(1)) * v_size) * V(0.95)) * v_q)), v_sc[L"fg"_k], (v_lw * V(1.6)), (V(0.7) * v_out)});
                    }
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_sqz({v_c})}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miOf({(v_gi++), v_n})}})})}));
                }
            }
            if(v_Pm[L"play"_k]){
                V v_u = (v_clamp({(v_lt / maximum({V(0.5), v_cut[L"dur"_k]}))}) * v_R);
                V v_r = minimum({(v_R - V(1)), V(std::floor((v_u).number()))});
                V v_f = (v_u - v_r);
                V v_cy = ((v_H / V(2)) + ((v_r - ((v_R - V(1)) / V(2))) * v_rowH));
                V v_x = (v_left + (v_sw * v_clamp({v_f})));
                v_Ln({v_env, v_x, (v_cy - (V(3.2) * v_g)), v_x, (v_cy + (V(3.2) * v_g)), v_acc, (v_lw * V(2)), ((V(0.9) * v_out) * v_inC({v_env, V(0.3)}))});
                v_polyF({v_env, list({list({(v_x - (v_g * V(0.4))), (v_cy - (V(3.9) * v_g))}), list({(v_x + (v_g * V(0.4))), (v_cy - (V(3.9) * v_g))}), list({v_x, (v_cy - (V(3.2) * v_g))})}), v_acc, (v_out * v_inC({v_env, V(0.3)}))});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdOverlap"_v, record({
        {L"name"_k, L"重なり連鎖"_v},
        {L"en"_k, L"Overlap Chain"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v})},
        {L"ae"_k, L"condensed"_v},
        {L"w"_k, V(1.1)},
        {L"emph"_k, V(1.3)},
        {L"treat"_k, V(false)},
        {L"fits"_k, formula([=](Arguments args124) mutable -> V {
            V v_n = args124[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args125) mutable -> V {
            V v_rng = args125[0];
            V v_cut = args125[1];
            V v_st = args125[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"ov"_k, v_rng.invoke(L"range"_k, {V(0.22), V(0.32)})}, {L"cols"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"mono"_v, L"tri"_v})})}, {L"breathe"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"order"_k, v_rng.invoke(L"pick"_k, {list({L"fwd"_v, L"fwd"_v, L"rev"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args126) mutable -> V {
            V v_env = args126[0];
            V item127 = v_base({v_env});
            V v_W = item127[L"W"_k];
            V v_H = item127[L"H"_k];
            V v_sc = item127[L"sc"_k];
            V v_Pm = item127[L"Pm"_k];
            V v_M = item127[L"M"_k];
            V v_port = item127[L"port"_k];
            V v_txt = item127[L"txt"_k];
            V v_lt = item127[L"lt"_k];
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * V(0.6)), record({{L"track"_k, (-v_Pm[L"ov"_k])}, {L"spw"_k, V(0.6)}, {L"lead"_k, V(1)}, {L"maxR"_k, (v_port ? V(4) : V(2))}, {L"cap"_k, (v_M * V(0.36))}})});
            V v_size = v_L[L"size"_k];
            V v_f = (v_Pm[L"breathe"_k] ? (V(1) + (V(0.045) * V(std::sin(((v_lt * V(1.1))).number())))) : V(1));
            V v_acc = v_accentOn({v_sc});
            V v_main = V(v_env[L"pass"_k] == L"main"_v);
            V v_colOf = formula([=](Arguments args128) mutable -> V {
                V v_i = args128[0];
                return (V(v_Pm[L"cols"_k] == L"mono"_v) ? v_sc[L"fg"_k] : (V(v_Pm[L"cols"_k] == L"alt"_v) ? ((v_i % V(2)) ? v_acc : v_sc[L"fg"_k]) : list({v_sc[L"fg"_k], v_acc, v_subOn({v_sc})})[(v_i % V(3))]));
            });
            V v_gs = (V(v_Pm[L"order"_k] == L"rev"_v) ? v_L[L"g"_k].invoke(L"slice"_k).invoke(L"reverse"_k) : v_L[L"g"_k]);
            V v_bb = V(nullptr);
            V sourceentry129 = v_gs;
            for(V entry129 : sourceentry129.each()){
                verifyBudget();
                V v_g = entry129;
                (v_bb = v_U({v_bb, v_put({v_env, v_g, v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + ((v_g[L"ex"_k] * v_size) * v_f))}, {L"y"_k, ((v_H / V(2)) + (v_g[L"ey"_k] * v_size))}, {L"color"_k, v_colOf({v_g[L"i"_k]})}, {L"stroke"_k, (v_main ? (v_size * V(0.075)) : V(0))}, {L"strokeColor"_k, v_sc[L"bg"_k]}, {L"strokeUnder"_k, V(true)}})})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdCyclic"_v, record({
        {L"name"_k, L"巡回ずらし"_v},
        {L"en"_k, L"Cyclic Shift"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"editorial"_v})},
        {L"ae"_k, L"tile"_v},
        {L"w"_k, V(0.9)},
        {L"busy"_k, V(true)},
        {L"fits"_k, formula([=](Arguments args130) mutable -> V {
            V v_n = args130[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args131) mutable -> V {
            V v_rng = args131[0];
            V v_cut = args131[1];
            V v_st = args131[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"dim"_v, L"outline"_v, L"dim"_v})})}, {L"move"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(1), V(1.6)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"marks"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args132) mutable -> V {
            V v_env = args132[0];
            V item133 = v_base({v_env});
            V v_W = item133[L"W"_k];
            V v_H = item133[L"H"_k];
            V v_sc = item133[L"sc"_k];
            V v_Pm = item133[L"Pm"_k];
            V v_M = item133[L"M"_k];
            V v_port = item133[L"port"_k];
            V v_txt = item133[L"txt"_k];
            V v_out = item133[L"out"_k];
            V v_lw = item133[L"lw"_k];
            V v_lt = item133[L"lt"_k];
            V v_sl = v_cellsOf({v_txt});
            V v_N = v_sl[L"length"_k];
            V v_n = v_sl.invoke(L"filter"_k, {formula([&](Arguments args134) mutable -> V {
                V v_c = args134[0];
                return V(!v_isSp({v_c}));
            })})[L"length"_k];
            V v_R = (V(v_N >= V(5)) ? V(5) : V(3));
            V v_cw;
            V v_chh;
            if(V(!v_port)){
                (v_cw = minimum({((v_W * V(0.86)) / v_N), (v_M * V(0.22))}));
                (v_chh = (v_cw * V(1.2)));
                if(V((v_R * v_chh) > (v_H * V(0.8)))){
                    (v_chh = ((v_H * V(0.8)) / v_R));
                    (v_cw = (v_chh / V(1.2)));
                }
            }else{
                (v_chh = minimum({((v_H * V(0.82)) / v_N), (v_M * V(0.22))}));
                (v_cw = (v_chh * V(1.16)));
                if(V((v_R * v_cw) > (v_W * V(0.86)))){
                    (v_cw = ((v_W * V(0.86)) / v_R));
                    (v_chh = (v_cw / V(1.16)));
                }
            }
            V v_size = (minimum({v_cw, v_chh}) * V(0.84));
            V v_mid = ((v_R - V(1)) / V(2));
            V v_u = (maximum({V(0), (v_lt - V(0.6))}) / v_Pm[L"per"_k]);
            V v_c = (v_Pm[L"move"_k] ? (V(std::floor((v_u).number())) + v_E[L"inOutCubic"_k]({v_clamp({((v_frac({v_u}) * V(2.6)) - V(1.6))})})) : V(0));
            V v_XY = formula([=](Arguments args135) mutable -> V {
                V v_a = args135[0];
                V v_k = args135[1];
                return (v_port ? list({((v_W / V(2)) - (v_k * v_cw)), ((v_H / V(2)) + ((v_a - ((v_N - V(1)) / V(2))) * v_chh))}) : list({((v_W / V(2)) + ((v_a - ((v_N - V(1)) / V(2))) * v_cw)), ((v_H / V(2)) + (v_k * v_chh))}));
            });
            if(V(v_env[L"pass"_k] == L"main"_v)){
                for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                    verifyBudget();
                    V v_k = (v_r - v_mid);
                    if(V(!v_k)){
                        continue;
                    }
                    V v_ra = (((V(0.62) - (V(0.17) * (V(std::abs((v_k).number())) - V(1)))) * v_inC({v_env, V(0.4), (V(0.08) * V(std::abs((v_k).number())))})) * v_out);
                    if(V(v_ra <= V(0.01))){
                        continue;
                    }
                    V v_o = ((v_k * (V(1) + v_c)) * v_Pm[L"dir"_k]);
                    V v_stl = v_copyStyle({v_env, v_Pm[L"style"_k], v_size, V(1)});
                    v_sl.invoke(L"forEach"_k, {formula([&](Arguments args136) mutable -> V {
                        V v_ch = args136[0];
                        V v_s = args136[1];
                        if(v_isSp({v_ch})){
                            return V{};
                        }
                        V v_col = ((((v_s + v_o) % v_N) + v_N) % v_N);
                        V v_over = v_clamp({(v_col - (v_N - V(1)))});
                        V v_one = formula([=](Arguments args137) mutable -> V {
                            V v_a = args137[0];
                            V v_al = args137[1];
                            if(V(v_al <= V(0.01))){
                                return V{};
                            }
                            V v_p = v_XY({v_a, v_k});
                            v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, (v_port ? V(1) : v_sqz({v_ch}))}, {L"x"_k, v_p[V(0)]}, {L"y"_k, v_p[V(1)]}, {L"vertical"_k, v_port}, {L"ghost"_k, V(false)}}), v_stl, record({{L"alpha"_k, ((v_stl[L"alpha"_k] * v_ra) * v_al)}})})});
                            return {};
                        });
                        v_one({(v_col - (v_over * V(0.6))), (V(1) - v_over)});
                        if(V(v_over > V(0))){
                            v_one({((-V(0.4)) + (v_over * V(0.4))), v_over});
                        }
                        return {};
                    })});
                }
            }
            if(v_Pm[L"marks"_k]){
                V v_e = v_inE({v_env, V(0.5)});
                V v_a0 = v_XY({(-V(0.62)), V(0)});
                V v_a1 = v_XY({(v_N - V(0.38)), V(0)});
                V v_acc = v_accentOn({v_sc});
                V sourceentry138 = list({(-V(1)), V(1)});
                for(V entry138 : sourceentry138.each()){
                    verifyBudget();
                    V v_s = entry138;
                    if(v_port){
                        v_Ln({v_env, ((v_W / V(2)) + ((v_s * v_cw) * V(0.52))), v_a0[V(1)], ((v_W / V(2)) + ((v_s * v_cw) * V(0.52))), v_lerp({v_a0[V(1)], v_a1[V(1)], v_e}), v_acc, (v_lw * V(1.6)), v_out});
                    }else{
                        v_Ln({v_env, v_a0[V(0)], ((v_H / V(2)) + ((v_s * v_chh) * V(0.5))), v_lerp({v_a0[V(0)], v_a1[V(0)], v_e}), ((v_H / V(2)) + ((v_s * v_chh) * V(0.5))), v_acc, (v_lw * V(1.6)), v_out});
                    }
                }
            }
            V v_bb = V(nullptr);
            V v_gi = V(0);
            v_sl.invoke(L"forEach"_k, {formula([&](Arguments args139) mutable -> V {
                V v_ch = args139[0];
                V v_s = args139[1];
                if(v_isSp({v_ch})){
                    return V{};
                }
                V v_p = v_XY({v_s, V(0)});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, (v_port ? V(1) : v_sqz({v_ch}))}, {L"x"_k, v_p[V(0)]}, {L"y"_k, v_p[V(1)]}, {L"vertical"_k, v_port}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miOf({(v_gi++), v_n})}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xdKaraoke"_v, record({
        {L"name"_k, L"カラオケ送り"_v},
        {L"en"_k, L"Karaoke Fill"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args140) mutable -> V {
            V v_n = args140[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args141) mutable -> V {
            V v_rng = args141[0];
            V v_cut = args141[1];
            V v_st = args141[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"un"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"dim"_v, L"outline"_v})})}, {L"bar"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"clock"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"fg"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args142) mutable -> V {
            V v_env = args142[0];
            V item143 = v_base({v_env});
            V v_W = item143[L"W"_k];
            V v_H = item143[L"H"_k];
            V v_sc = item143[L"sc"_k];
            V v_Pm = item143[L"Pm"_k];
            V v_M = item143[L"M"_k];
            V v_port = item143[L"port"_k];
            V v_txt = item143[L"txt"_k];
            V v_out = item143[L"out"_k];
            V v_lw = item143[L"lw"_k];
            V v_lt = item143[L"lt"_k];
            V v_cut = item143[L"cut"_k];
            V v_o = record({{L"lead"_k, V(1.3)}, {L"track"_k, V(0.03)}});
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.5)), v_o, (v_port ? V(4) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.3))});
            V v_lines = v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v});
            V v_LN = v_lines[L"length"_k];
            V v_cnt = v_lines.invoke(L"map"_k, {formula([&](Arguments args144) mutable -> V {
                V v_l = args144[0];
                return maximum({V(1), root[L"glyphCount"_k]({v_l})});
            })});
            V v_total = v_cnt.invoke(L"reduce"_k, {formula([&](Arguments args145) mutable -> V {
                V v_a = args145[0];
                V v_b = args145[1];
                return (v_a + v_b);
            }), V(0)});
            V v_t0 = (v_cut[L"inDur"_k] * V(0.6));
            V v_p = (v_clamp({((v_lt - v_t0) / maximum({V(0.3), (((v_cut[L"dur"_k] - v_t0) - v_cut[L"outDur"_k]) - V(0.12))}))}) * v_total);
            V v_acc = v_accentOn({v_sc});
            V v_dim = V(v_Pm[L"un"_k] == L"dim"_v);
            V v_sung = (([&](V t)->V{return bool(t) ? V(v_acc != v_sc[L"fg"_k]) : t;})(V(v_Pm[L"col"_k] == L"accent"_v)) ? v_acc : v_sc[L"fg"_k]);
            V v_unCol = (v_dim ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.34)}) : v_sc[L"fg"_k]);
            V v_bb = V(nullptr);
            V v_at = V(0);
            V v_barAt = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args146) mutable -> V {
                V v_l = args146[0];
                V v_i = args146[1];
                V v_y = ((v_H / V(2)) + (((v_i - ((v_LN - V(1)) / V(2))) * v_size) * v_o[L"lead"_k]));
                V v_mk = formula([=](Arguments args147) mutable -> V {
                    V v_extra = args147[0];
                    return assign({record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_y}, {L"track"_k, v_o[L"track"_k]}, {L"mi"_k, (v_i * V(2))}}), v_extra});
                });
                V v_w = root[L"measure"_k]({v_mk({record()})})[L"w"_k];
                V v_pl = v_clamp({((v_p - v_at) / v_cnt[v_i])});
                V v_xs = ((((v_W / V(2)) - (v_w / V(2))) - (v_size * V(0.05))) + ((v_w + (v_size * V(0.1))) * v_pl));
                (v_at += v_cnt[v_i]);
                if(([&](V t)->V{return bool(t) ? V(v_pl < V(1)) : t;})(V(v_pl > V(0)))){
                    (v_barAt = list({v_xs, v_y}));
                }
                V v_ctx = v_env[L"ctx"_k];
                if(V(v_pl < V(1))){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {v_xs, (-v_H), (v_W * V(3)), (v_H * V(3))});
                    v_ctx.invoke(L"clip"_k);
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_mk({(v_dim ? record({{L"color"_k, v_unCol}}) : record({{L"color"_k, v_sc[L"fg"_k]}, {L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.5), (v_size * V(0.022))})}, {L"strokeColor"_k, v_unCol}}))})})}));
                    v_ctx.invoke(L"restore"_k);
                }
                if(V(v_pl > V(0))){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(-v_W), (-v_H), (v_xs + v_W), (v_H * V(3))});
                    v_ctx.invoke(L"clip"_k);
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_mk({record({{L"color"_k, v_sung}})})})}));
                    v_ctx.invoke(L"restore"_k);
                }
                return {};
            })});
            if(([&](V t)->V{return bool(t) ? v_barAt : t;})(v_Pm[L"bar"_k])){
                v_Rc({v_env, (v_barAt[V(0)] - (v_lw * V(1.5))), (v_barAt[V(1)] - (v_size * V(0.6))), (v_lw * V(3)), (v_size * V(1.2)), v_acc, v_out});
            }
            if(v_Pm[L"clock"_k]){
                V v_fmt = formula([=](Arguments args148) mutable -> V {
                    V v_t = args148[0];
                    return ((((V(std::floor(((v_t / V(60))).number())) + L":"_v) + string(V(std::floor(((v_t % V(60))).number()))).invoke(L"padStart"_k, {V(2), L"0"_v})) + L"."_v) + V(std::floor((((v_t * V(10)) % V(10))).number())));
                });
                v_label({v_env, ((v_fmt({minimum({v_lt, v_cut[L"dur"_k]})}) + L" / "_v) + v_fmt({v_cut[L"dur"_k]})), (v_W / V(2)), (((v_H / V(2)) + (((v_LN / V(2)) * v_size) * v_o[L"lead"_k])) + (v_lsz({v_env}) * V(1.6))), record({{L"alpha"_k, (v_inC({v_env, V(0.4), V(0.1)}) * v_out)}, {L"color"_k, v_subOn({v_sc})}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdPassing"_v, record({
        {L"name"_k, L"すれ違い"_v},
        {L"en"_k, L"Passing Rows"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v, L"editorial"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args149) mutable -> V {
            V v_n = args149[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args150) mutable -> V {
            V v_rng = args150[0];
            V v_cut = args150[1];
            V v_st = args150[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"travel"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.12)})}, {L"rails"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}});
        })},
        {L"render"_k, formula([=](Arguments args151) mutable -> V {
            V v_env = args151[0];
            V item152 = v_base({v_env});
            V v_W = item152[L"W"_k];
            V v_H = item152[L"H"_k];
            V v_sc = item152[L"sc"_k];
            V v_Pm = item152[L"Pm"_k];
            V v_M = item152[L"M"_k];
            V v_port = item152[L"port"_k];
            V v_txt = item152[L"txt"_k];
            V v_out = item152[L"out"_k];
            V v_lw = item152[L"lw"_k];
            V v_lt = item152[L"lt"_k];
            V v_cut = item152[L"cut"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_T = (v_Pm[L"travel"_k] * v_W);
            V v_lines = V(nullptr);
            V v_size = V(0);
            for(V v_k = V(2); V(v_k <= (([&](V t)->V{return bool(t) ? V(v_n > V(6)) : t;})(v_port) ? V(4) : V(2))); (v_k++)){
                verifyBudget();
                V v_ls = v_linesOf({v_txt, v_k}).invoke(L"split"_k, {L"\n"_v});
                V v_s = minimum(flatten({v_ls.invoke(L"map"_k, {formula([&](Arguments args153) mutable -> V {
                    V v_l = args153[0];
                    return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], ((v_W * V(0.9)) - v_T), (v_H * V(0.3)), record({{L"track"_k, V(0.03)}})});
                })}), list({(v_M * V(0.25))}), list({((v_H * V(0.7)) / (v_ls[L"length"_k] * V(1.5)))})}).items());
                if(([&](V t)->V{return bool(t) ? t : V(v_s > (v_size * V(1.04)));})(V(!v_lines))){
                    (v_lines = v_ls);
                    (v_size = v_s);
                }
            }
            V v_Rn = v_lines[L"length"_k];
            V v_pitch = (v_size * V(1.5));
            V v_u = (v_clamp({(v_lt / maximum({V(0.5), v_cut[L"dur"_k]}))}) - V(0.5));
            V v_acc = v_accentOn({v_sc});
            V v_e = v_inE({v_env, V(0.6)});
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args154) mutable -> V {
                V v_l = args154[0];
                V v_i = args154[1];
                V v_sg = (((v_i % V(2)) ? (-V(1)) : V(1)) * v_Pm[L"dir"_k]);
                V v_y = ((v_H / V(2)) + ((v_i - ((v_Rn - V(1)) / V(2))) * v_pitch));
                if(v_Pm[L"rails"_k]){
                    V v_ry = (v_y + (v_size * V(0.68)));
                    V v_x0 = (v_W * V(0.05));
                    V v_x1 = (v_W * V(0.95));
                    V v_a = (v_size * V(0.07));
                    v_Ln({v_env, (V(v_sg > V(0)) ? v_x0 : v_x1), v_ry, (V(v_sg > V(0)) ? v_lerp({v_x0, v_x1, v_e}) : v_lerp({v_x1, v_x0, v_e})), v_ry, v_subOn({v_sc}), (v_lw * V(1.2)), (V(0.6) * v_out)});
                    for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                        verifyBudget();
                        V v_x = (v_x0 + (v_frac({((v_k / V(4)) + ((v_sg * v_env[L"ltb"_k]) * V(0.09)))}) * (v_x1 - v_x0)));
                        V v_al = ((V(std::sin((((V(3.141592653589793) * (v_x - v_x0)) / (v_x1 - v_x0))).number())) * v_e) * v_out);
                        if(V(v_al > V(0.01))){
                            v_env.invoke(L"line"_k, {list({list({(v_x - (v_sg * v_a)), (v_ry - v_a)}), list({v_x, v_ry}), list({(v_x - (v_sg * v_a)), (v_ry + v_a)})}), v_acc, (v_lw * V(1.6)), v_al, V(false)});
                        }
                    }
                }
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + ((v_sg * v_u) * v_T))}, {L"y"_k, v_y}, {L"track"_k, V(0.03)}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_i == V(1)) : t;})(v_Pm[L"acc"_k]) ? v_acc : v_sc[L"fg"_k])}, {L"mi"_k, (v_i * V(3))}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xdChecker"_v, record({
        {L"name"_k, L"チェッカー"_v},
        {L"en"_k, L"Checkerboard"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"ae"_k, L"tile"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args155) mutable -> V {
            V v_n = args155[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args156) mutable -> V {
            V v_rng = args156[0];
            V v_cut = args156[1];
            V v_st = args156[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"sq"_k, v_rng.invoke(L"pick"_k, {list({L"solid"_v, L"solid"_v, L"outline"_v, L"dot"_v})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"fg"_v, L"accent"_v, L"dim"_v})})}, {L"start"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), V(1)})})}, {L"blink"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}});
        })},
        {L"render"_k, formula([=](Arguments args157) mutable -> V {
            V v_env = args157[0];
            V item158 = v_base({v_env});
            V v_W = item158[L"W"_k];
            V v_H = item158[L"H"_k];
            V v_sc = item158[L"sc"_k];
            V v_Pm = item158[L"Pm"_k];
            V v_M = item158[L"M"_k];
            V v_txt = item158[L"txt"_k];
            V v_lw = item158[L"lw"_k];
            V v_lt = item158[L"lt"_k];
            V v_seed = item158[L"seed"_k];
            V v_gl = v_glyphsOf({v_txt});
            V v_n = v_gl[L"length"_k];
            V v_best = V(nullptr);
            for(V v_C = V(2); V(v_C <= V(9)); (v_C++)){
                verifyBudget();
                for(V v_R = V(1); V(v_R <= V(9)); (v_R++)){
                    verifyBudget();
                    V v_cap = (V(v_Pm[L"start"_k] == V(0)) ? V(std::ceil((((v_C * v_R) / V(2))).number())) : V(std::floor((((v_C * v_R) / V(2))).number())));
                    if(V(v_cap < v_n)){
                        continue;
                    }
                    V v_cell = minimum({((v_W * V(0.86)) / v_C), ((v_H * V(0.8)) / v_R), (v_M * V(0.3))});
                    V v_score = ((v_cell * (V(1) - (V(0.07) * (v_cap - v_n)))) * (V(v_R == V(1)) ? V(0.8) : V(1)));
                    if(([&](V t)->V{return bool(t) ? t : V(v_score > v_best[L"score"_k]);})(V(!v_best))){
                        (v_best = record({{L"C"_k, v_C}, {L"R"_k, v_R}, {L"cell"_k, v_cell}, {L"score"_k, v_score}}));
                    }
                }
            }
            V item159 = v_best;
            V v_C = item159[L"C"_k];
            V v_R = item159[L"R"_k];
            V v_cell = item159[L"cell"_k];
            V v_ox = ((v_W / V(2)) - ((v_C * v_cell) / V(2)));
            V v_oy = ((v_H / V(2)) - ((v_R * v_cell) / V(2)));
            V v_size = (v_cell * V(0.8));
            V v_pc = (V(v_Pm[L"col"_k] == L"accent"_v) ? v_accentOn({v_sc}) : (V(v_Pm[L"col"_k] == L"dim"_v) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.3)}) : v_sc[L"fg"_k]));
            V v_acc = (V(v_Pm[L"col"_k] == L"accent"_v) ? v_sc[L"fg"_k] : v_accentOn({v_sc}));
            V v_sq = list({});
            V v_bb = V(nullptr);
            V v_gi = V(0);
            for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                verifyBudget();
                for(V v_c = V(0); V(v_c < v_C); (v_c++)){
                    verifyBudget();
                    V v_x = (v_ox + ((v_c + V(0.5)) * v_cell));
                    V v_y = (v_oy + ((v_r + V(0.5)) * v_cell));
                    if(V(((v_r + v_c) % V(2)) == v_Pm[L"start"_k])){
                        if(V(v_gi < v_n)){
                            (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_gl[v_gi]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_sqz({v_gl[v_gi]})}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miOf({v_gi, v_n})}})})}));
                            (v_gi++);
                        }
                    }else{
                        v_sq.invoke(L"push"_k, {list({v_x, v_y, (v_r + v_c)})});
                    }
                }
            }
            V v_hot = (([&](V t)->V{return bool(t) ? v_sq[L"length"_k] : t;})(v_Pm[L"blink"_k]) ? (root[L"h"_k]({v_seed, V(std::floor(((v_lt / V(0.55))).number())), V(3)}) % v_sq[L"length"_k]) : (-V(1)));
            v_sq.invoke(L"forEach"_k, {formula([&](Arguments args160) mutable -> V {
                V item161 = args160[0];
                V v_x = item161[0u];
                V v_y = item161[1u];
                V v_d = item161[2u];
                V v_k = args160[1];
                V v_e = (v_E[L"outBack"_k]({v_clamp({((v_lt - (v_d * V(0.035))) / V(0.32))}), V(1.5)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                V v_h = ((v_cell * V(0.46)) * v_e);
                V v_on = ([&](V t)->V{return bool(t) ? V(v_lt > V(0.6)) : t;})(V(v_k == v_hot));
                V v_col = (v_on ? v_acc : v_pc);
                if(V(v_e <= V(0.01))){
                    return V{};
                }
                if(V(v_Pm[L"sq"_k] == L"dot"_v)){
                    v_disc({v_env, v_x, v_y, (v_h * V(0.86)), v_col, V(1)});
                }else{
                    if(V(v_Pm[L"sq"_k] == L"outline"_v)){
                        v_env.invoke(L"rrect"_k, {(v_x - v_h), (v_y - v_h), (v_h * V(2)), (v_h * V(2)), V(0), (v_on ? v_col : V(nullptr)), V(1), V(false), v_col, (v_lw * V(2))});
                    }else{
                        v_Rc({v_env, (v_x - v_h), (v_y - v_h), (v_h * V(2)), (v_h * V(2)), v_col, V(1)});
                    }
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xdSquareWave"_v, record({
        {L"name"_k, L"矩形波"_v},
        {L"en"_k, L"Square Wave"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"wave"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args162) mutable -> V {
            V v_n = args162[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args163) mutable -> V {
            V v_rng = args163[0];
            V v_cut = args163[1];
            V v_st = args163[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"mono"_v, L"body"_v})})})}, {L"wl"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(4), V(4), V(6)})})}, {L"speed"_k, ([&]()->V{V before43142=v_rng.invoke(L"range"_k, {V(0.1), V(0.2)});return before43142 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"line"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.36), V(0.44)})}, {L"bits"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args164) mutable -> V {
            V v_env = args164[0];
            V item165 = v_base({v_env});
            V v_W = item165[L"W"_k];
            V v_H = item165[L"H"_k];
            V v_sc = item165[L"sc"_k];
            V v_Pm = item165[L"Pm"_k];
            V v_M = item165[L"M"_k];
            V v_port = item165[L"port"_k];
            V v_txt = item165[L"txt"_k];
            V v_out = item165[L"out"_k];
            V v_lw = item165[L"lw"_k];
            V v_n0 = root[L"glyphCount"_k]({v_txt});
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * V(0.76)), record({{L"mono"_k, V(1.12)}, {L"spw"_k, V(1.12)}, {L"lead"_k, V(2.35)}, {L"maxR"_k, (v_port ? V(4) : (V(v_n0 > V(10)) ? V(2) : V(1)))}, {L"cap"_k, (v_M * V(0.19))}})});
            V v_size = v_L[L"size"_k];
            V v_sg = formula([=](Arguments args166) mutable -> V {
                V v_xc = args166[0];
                return v_clamp({(V(std::sin((((v_TAU * ((v_xc / v_Pm[L"wl"_k]) - (v_env[L"ltb"_k] * v_Pm[L"speed"_k]))) + V(0.4))).number())) * V(6)), (-V(1)), V(1)});
            });
            V v_acc = v_accentOn({v_sc});
            if(v_Pm[L"line"_k]){
                for(V v_r = V(0); V(v_r < v_L[L"R"_k]); (v_r++)){
                    verifyBudget();
                    V v_y = ((v_H / V(2)) + (((v_r - ((v_L[L"R"_k] - V(1)) / V(2))) * v_L[L"lead"_k]) * v_size));
                    V v_w = v_L[L"ws"_k][v_r];
                    V v_pts = list({});
                    V v_K = minimum({V(160), (V(std::ceil((((v_w / V(1.12)) * V(10))).number())) + V(10))});
                    for(V v_k = V(0); V(v_k <= v_K); (v_k++)){
                        verifyBudget();
                        V v_xe = ((((-v_w) / V(2)) - V(0.5)) + (((v_w + V(1)) * v_k) / v_K));
                        v_pts.invoke(L"push"_k, {list({((v_W / V(2)) + (v_xe * v_size)), (v_y - ((v_sg({((((v_xe + (v_w / V(2))) / V(1.12)) - V(0.5)) + (v_r * V(1.7)))}) * v_size) * V(0.15)))})});
                    }
                    v_env.invoke(L"polyPartial"_k, {v_pts, v_inE({v_env, V(0.7), (v_r * V(0.08))}), v_acc, (v_lw * V(2)), (V(0.9) * v_out), V(false)});
                    if(v_Pm[L"bits"_k]){
                        V v_a = (v_inC({v_env, V(0.4), V(0.2)}) * v_out);
                        V v_x = ((v_W / V(2)) - (((v_w / V(2)) + V(0.85)) * v_size));
                        v_label({v_env, L"1"_v, v_x, (v_y - (v_Pm[L"amp"_k] * v_size)), record({{L"alpha"_k, v_a}})});
                        v_label({v_env, L"0"_v, v_x, (v_y + (v_Pm[L"amp"_k] * v_size)), record({{L"alpha"_k, v_a}})});
                    }
                }
            }
            V v_bb = V(nullptr);
            V sourceentry167 = v_L[L"g"_k];
            for(V entry167 : sourceentry167.each()){
                verifyBudget();
                V v_g = entry167;
                V v_w = v_L[L"ws"_k][v_g[L"r"_k]];
                V v_s = v_sg({((((v_g[L"ex"_k] + (v_w / V(2))) / V(1.12)) - V(0.5)) + (v_g[L"r"_k] * V(1.7)))});
                (v_bb = v_U({v_bb, v_put({v_env, v_g, v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_sqz({v_g[L"t"_k]})}, {L"x"_k, ((v_W / V(2)) + (v_g[L"ex"_k] * v_size))}, {L"y"_k, (((v_H / V(2)) + (v_g[L"ey"_k] * v_size)) + ((v_s * v_Pm[L"amp"_k]) * v_size))}})})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdAxisAlt"_v, record({
        {L"name"_k, L"軸振り分け"_v},
        {L"en"_k, L"Axis Branches"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"mixed"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args168) mutable -> V {
            V v_n = args168[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args169) mutable -> V {
            V v_rng = args169[0];
            V v_cut = args169[1];
            V v_st = args169[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"first"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"marker"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"nums"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"render"_k, formula([=](Arguments args170) mutable -> V {
            V v_env = args170[0];
            V item171 = v_base({v_env});
            V v_W = item171[L"W"_k];
            V v_H = item171[L"H"_k];
            V v_sc = item171[L"sc"_k];
            V v_Pm = item171[L"Pm"_k];
            V v_M = item171[L"M"_k];
            V v_port = item171[L"port"_k];
            V v_txt = item171[L"txt"_k];
            V v_out = item171[L"out"_k];
            V v_lw = item171[L"lw"_k];
            V v_lt = item171[L"lt"_k];
            V v_cut = item171[L"cut"_k];
            V v_sl = v_cellsOf({v_txt});
            V v_N = v_sl[L"length"_k];
            V v_n = v_sl.invoke(L"filter"_k, {formula([&](Arguments args172) mutable -> V {
                V v_c = args172[0];
                return V(!v_isSp({v_c}));
            })})[L"length"_k];
            V v_K = V(1);
            V v_size = (v_port ? minimum({((v_H * V(0.84)) / (((v_N - V(1)) * v_K) + V(1))), (v_W * V(0.28))}) : minimum({((v_W * V(0.86)) / (((v_N - V(1)) * v_K) + V(1))), (v_H * V(0.27)), (v_M * V(0.26))}));
            V v_pitch = (v_size * v_K);
            V v_off = (v_size * V(0.62));
            V v_acc = v_accentOn({v_sc});
            V v_col = v_subOn({v_sc});
            V v_A = formula([=](Arguments args173) mutable -> V {
                V v_s = args173[0];
                return ((v_s - ((v_N - V(1)) / V(2))) * v_pitch);
            });
            V v_P2 = formula([=](Arguments args174) mutable -> V {
                V v_a = args174[0];
                V v_d = args174[1];
                return (v_port ? list({((v_W / V(2)) + v_d), ((v_H / V(2)) + v_a)}) : list({((v_W / V(2)) + v_a), ((v_H / V(2)) + v_d)}));
            });
            V v_e = v_inE({v_env, V(0.7)});
            V v_a0 = v_A({(-V(0.9))});
            V v_a1 = v_lerp({v_a0, v_A({(v_N - V(0.1))}), v_e});
            V v_p0 = v_P2({v_a0, V(0)});
            V v_p1 = v_P2({v_a1, V(0)});
            v_Ln({v_env, v_p0[V(0)], v_p0[V(1)], v_p1[V(0)], v_p1[V(1)], v_col, (v_lw * V(1.6)), (V(0.85) * v_out)});
            if(V(v_e > V(0.9))){
                V v_h = (v_size * V(0.07));
                V v_q = v_P2({(v_a1 - (v_h * V(1.4))), v_h});
                V v_q2 = v_P2({(v_a1 - (v_h * V(1.4))), (-v_h)});
                v_env.invoke(L"line"_k, {list({v_q, v_p1, v_q2}), v_col, (v_lw * V(1.6)), (V(0.85) * v_out), V(false)});
            }
            V v_bb = V(nullptr);
            V v_gi = V(0);
            v_sl.invoke(L"forEach"_k, {formula([&](Arguments args175) mutable -> V {
                V v_c = args175[0];
                V v_s = args175[1];
                if(v_isSp({v_c})){
                    return V{};
                }
                V v_side = (v_Pm[L"first"_k] * ((v_s % V(2)) ? (-V(1)) : V(1)));
                V v_nd = v_P2({v_A({v_s}), V(0)});
                V v_gp = v_P2({v_A({v_s}), (v_side * v_off)});
                V v_st0 = v_P2({v_A({v_s}), ((v_side * v_size) * V(0.13))});
                V v_q = (v_stg({v_env, v_s, V(0.04), V(0.35)}) * v_out);
                v_Ln({v_env, v_nd[V(0)], v_nd[V(1)], v_lerp({v_nd[V(0)], v_st0[V(0)], v_q}), v_lerp({v_nd[V(1)], v_st0[V(1)], v_q}), v_col, (v_lw * V(1.2)), (V(0.8) * v_out)});
                v_disc({v_env, v_nd[V(0)], v_nd[V(1)], ((v_size * V(0.035)) * v_q), v_sc[L"fg"_k], V(1)});
                if(v_Pm[L"nums"_k]){
                    V v_np = v_P2({v_A({v_s}), (((-v_side) * v_size) * V(0.17))});
                    v_label({v_env, string((v_gi + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v}), v_np[V(0)], v_np[V(1)], record({{L"size"_k, (v_size * V(0.11))}, {L"alpha"_k, (v_q * V(0.9))}})});
                }
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_sqz({v_c})}, {L"x"_k, v_gp[V(0)]}, {L"y"_k, v_gp[V(1)]}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miOf({(v_gi++), v_n})}})})}));
                return {};
            })});
            if(v_Pm[L"marker"_k]){
                V v_u = v_clamp({(v_lt / maximum({V(0.5), v_cut[L"dur"_k]}))});
                V v_m = v_P2({v_lerp({v_A({(-V(0.5))}), v_A({(v_N - V(0.5))}), v_u}), V(0)});
                v_ringS({v_env, v_m[V(0)], v_m[V(1)], (v_size * V(0.085)), v_acc, (v_lw * V(2.2)), (v_inC({v_env, V(0.3), V(0.2)}) * v_out)});
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdPointSym"_v, record({
        {L"name"_k, L"回転コピー対"_v},
        {L"en"_k, L"Half-Turn Twin"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v, L"calm"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args176) mutable -> V {
            V v_n = args176[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args177) mutable -> V {
            V v_rng = args177[0];
            V v_cut = args177[1];
            V v_st = args177[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"tb"_v, L"tb"_v, L"corner"_v})})}, {L"copy"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"dim"_v, L"lines"_v})})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"diamond"_v, L"dot"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args178) mutable -> V {
            V v_env = args178[0];
            V item179 = v_base({v_env});
            V v_W = item179[L"W"_k];
            V v_H = item179[L"H"_k];
            V v_sc = item179[L"sc"_k];
            V v_Pm = item179[L"Pm"_k];
            V v_M = item179[L"M"_k];
            V v_port = item179[L"port"_k];
            V v_txt = item179[L"txt"_k];
            V v_out = item179[L"out"_k];
            V v_lw = item179[L"lw"_k];
            V v_corner = V(v_Pm[L"mode"_k] == L"corner"_v);
            V v_o = record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}});
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * (v_corner ? V(0.62) : V(0.8))), (v_H * (v_corner ? V(0.3) : V(0.31))), v_o, (v_port ? V(4) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.26))});
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_acc = v_accentOn({v_sc});
            if(v_corner){
                (v_it.at(L"align"_k) = L"left"_v);
                (v_it.at(L"x"_k) = (v_W * V(0.07)));
                (v_it.at(L"y"_k) = ((v_H * V(0.08)) + (v_m[L"h"_k] / V(2))));
            }else{
                (v_it.at(L"y"_k) = (((v_H / V(2)) - (v_m[L"h"_k] / V(2))) - maximum({(v_size * V(0.32)), (v_H * V(0.04))})));
            }
            V v_sw = v_inE({v_env, V(0.8), V(0.05)});
            V v_al = (v_inC({v_env, V(0.4), V(0.05)}) * v_out);
            if(V(v_al > V(0.01))){
                v_mainOnly({v_env, formula([=](Arguments args180) mutable -> V {
                    V v_ctx = args180[0];
                    v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
                    v_ctx.invoke(L"rotate"_k, {(V(3.141592653589793) * v_sw)});
                    v_ctx.invoke(L"translate"_k, {((-v_W) / V(2)), ((-v_H) / V(2))});
                    v_env.invoke(L"draw"_k, {assign({record(), v_it, v_copyStyle({v_env, v_Pm[L"copy"_k], v_size, v_al}), record({{L"ghost"_k, V(false)}})})});
                    return {};
                })});
            }
            V v_e = v_inE({v_env, V(0.6), V(0.1)});
            V v_r = ((v_M * V(0.016)) * v_e);
            if(v_corner){
                V v_dx = ((v_W * V(0.5)) - (v_it[L"x"_k] + v_m[L"w"_k]));
                V v_dy = ((v_H * V(0.5)) - (v_it[L"y"_k] + (v_m[L"h"_k] / V(2))));
                V v_k = V(0.55);
                v_Ln({v_env, ((v_W / V(2)) - ((v_dx * v_k) * v_e)), ((v_H / V(2)) - ((v_dy * v_k) * v_e)), ((v_W / V(2)) + ((v_dx * v_k) * v_e)), ((v_H / V(2)) + ((v_dy * v_k) * v_e)), v_subOn({v_sc}), (v_lw * V(1.2)), (V(0.6) * v_out)});
            }else{
                V sourceentry181 = list({(-V(1)), V(1)});
                for(V entry181 : sourceentry181.each()){
                    verifyBudget();
                    V v_s = entry181;
                    v_Ln({v_env, ((v_W / V(2)) + ((v_s * v_r) * V(2.2))), (v_H / V(2)), ((v_W / V(2)) + (v_s * ((v_r * V(2.2)) + ((v_W * V(0.3)) * v_e)))), (v_H / V(2)), v_subOn({v_sc}), (v_lw * V(1.2)), (V(0.6) * v_out)});
                }
            }
            if(V(v_Pm[L"mark"_k] == L"dot"_v)){
                v_disc({v_env, (v_W / V(2)), (v_H / V(2)), (v_r * V(0.8)), v_acc, v_out});
            }else{
                v_polyF({v_env, list({list({((v_W / V(2)) - v_r), (v_H / V(2))}), list({(v_W / V(2)), ((v_H / V(2)) - (v_r * V(1.4)))}), list({((v_W / V(2)) + v_r), (v_H / V(2))}), list({(v_W / V(2)), ((v_H / V(2)) + (v_r * V(1.4)))})}), v_acc, v_out});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xdWindSway"_v, record({
        {L"name"_k, L"なびく字"_v},
        {L"en"_k, L"Wind Sway"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"ae"_k, L"wave"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args182) mutable -> V {
            V v_n = args182[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args183) mutable -> V {
            V v_rng = args183[0];
            V v_cut = args183[1];
            V v_st = args183[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"serif"_v})})})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(11), V(18)})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(1.2), V(1.9)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"streaks"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"ground"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args184) mutable -> V {
            V v_env = args184[0];
            V item185 = v_base({v_env});
            V v_W = item185[L"W"_k];
            V v_H = item185[L"H"_k];
            V v_sc = item185[L"sc"_k];
            V v_Pm = item185[L"Pm"_k];
            V v_M = item185[L"M"_k];
            V v_port = item185[L"port"_k];
            V v_txt = item185[L"txt"_k];
            V v_out = item185[L"out"_k];
            V v_lw = item185[L"lw"_k];
            V v_seed = item185[L"seed"_k];
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.78)), (v_H * V(0.58)), record({{L"track"_k, V(0.07)}, {L"lead"_k, V(1.5)}, {L"maxR"_k, (v_port ? V(4) : V(2))}, {L"cap"_k, (v_M * V(0.26))}})});
            V v_size = v_L[L"size"_k];
            V v_t = v_env[L"ltb"_k];
            V v_gust = (V(0.7) + (V(0.3) * V(std::sin((((v_t * V(0.7)) + (v_seed % V(7)))).number()))));
            if(v_Pm[L"ground"_k]){
                v_L[L"ws"_k].invoke(L"forEach"_k, {formula([&](Arguments args186) mutable -> V {
                    V v_w = args186[0];
                    V v_r = args186[1];
                    V v_y = (((v_H / V(2)) + (((v_r - ((v_L[L"R"_k] - V(1)) / V(2))) * v_L[L"lead"_k]) * v_size)) + (v_size * V(0.56)));
                    V v_e = v_inE({v_env, V(0.6), (v_r * V(0.06))});
                    V v_hw = (((v_w / V(2)) + V(0.3)) * v_size);
                    v_Ln({v_env, ((v_W / V(2)) - (v_hw * v_e)), v_y, ((v_W / V(2)) + (v_hw * v_e)), v_y, v_subOn({v_sc}), (v_lw * V(1.4)), (V(0.7) * v_out)});
                    return {};
                })});
            }
            if(v_Pm[L"streaks"_k]){
                for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                    verifyBudget();
                    V v_u = v_frac({(((v_t * V(0.16)) * (V(0.8) + (V(0.3) * root[L"r"_k]({v_seed, v_k, V(2)})))) + root[L"r"_k]({v_seed, v_k, V(1)}))});
                    V v_x = (v_W * (V(v_Pm[L"dir"_k] > V(0)) ? ((-V(0.1)) + (V(1.2) * v_u)) : (V(1.1) - (V(1.2) * v_u))));
                    V v_y = (v_H * (V(0.16) + (V(0.68) * root[L"r"_k]({v_seed, v_k, V(3)}))));
                    V v_len = (v_W * (V(0.05) + (V(0.06) * root[L"r"_k]({v_seed, v_k, V(4)}))));
                    v_Ln({v_env, v_x, v_y, (v_x + v_len), v_y, v_sc[L"sub"_k], (v_lw * V(1.2)), (((V(0.4) * V(std::sin(((V(3.141592653589793) * v_u)).number()))) * v_inC({v_env, V(0.5)})) * v_out)});
                }
            }
            V v_bb = V(nullptr);
            V sourceentry187 = v_L[L"g"_k];
            for(V entry187 : sourceentry187.each()){
                verifyBudget();
                V v_g = entry187;
                V v_sk = (((v_Pm[L"dir"_k] * v_Pm[L"amp"_k]) * v_gust) * (V(0.3) + (V(0.7) * (V(0.5) + (V(0.5) * V(std::sin(((((v_t * v_Pm[L"speed"_k]) - (v_Pm[L"dir"_k] * (v_g[L"j"_k] * V(0.55)))) + (v_g[L"r"_k] * V(1.3)))).number())))))));
                V v_tn = V(std::tan((((-v_sk) * v_DEG)).number()));
                (v_bb = v_U({v_bb, v_put({v_env, v_g, v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (((v_W / V(2)) + (v_g[L"ex"_k] * v_size)) - ((v_tn * v_size) * V(0.5)))}, {L"y"_k, ((v_H / V(2)) + (v_g[L"ey"_k] * v_size))}, {L"skew"_k, (-v_sk)}})})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdSunShadow"_v, record({
        {L"name"_k, L"動く影"_v},
        {L"en"_k, L"Moving Shadow"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args188) mutable -> V {
            V v_n = args188[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args189) mutable -> V {
            V v_rng = args189[0];
            V v_cut = args189[1];
            V v_st = args189[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"sun"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"fill"_v, L"fill"_v, L"lines"_v})})}});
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
            V v_lt = item191[L"lt"_k];
            V v_cut = item191[L"cut"_k];
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.7)), (v_H * V(0.28)), record({{L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}}), (v_port ? V(3) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.24))});
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H * V(0.43))}, {L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_by = ((v_it[L"y"_k] + (v_m[L"h"_k] / V(2))) - (v_size * V(0.04)));
            V v_u = v_clamp({(v_lt / maximum({V(0.5), v_cut[L"dur"_k]}))});
            V v_sh = (v_Pm[L"dir"_k] * v_lerp({V(1.15), V(0.3), v_u}));
            V v_len = (V(0.5) + (V(0.34) * V(std::abs((v_sh).number()))));
            V v_a = (v_inC({v_env, V(0.5)}) * v_out);
            V v_e = v_inE({v_env, V(0.6)});
            V v_gw = minimum({(v_W * V(0.45)), ((v_m[L"w"_k] / V(2)) + (v_size * V(1.2)))});
            v_Ln({v_env, ((v_W / V(2)) - (v_gw * v_e)), v_by, ((v_W / V(2)) + (v_gw * v_e)), v_by, v_subOn({v_sc}), (v_lw * V(1.4)), (V(0.7) * v_out)});
            if(V(v_a > V(0.01))){
                v_mainOnly({v_env, formula([=](Arguments args192) mutable -> V {
                    V v_ctx = args192[0];
                    v_ctx.invoke(L"transform"_k, {V(1), V(0), (-v_sh), (-v_len), (v_sh * v_by), (v_by * (V(1) + v_len))});
                    v_env.invoke(L"draw"_k, {assign({record(), v_it, (V(v_Pm[L"style"_k] == L"lines"_v) ? record({{L"pattern"_k, L"lines"_v}, {L"patternColor"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.4)})}, {L"color"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.4)})}}) : record({{L"color"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.27)})}})), record({{L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})})});
                    return {};
                })});
            }
            if(v_Pm[L"sun"_k]){
                V v_Rs = (v_by - (v_H * V(0.09)));
                V v_rx = minimum({v_Rs, (v_W * V(0.42))});
                V v_ph = (((-v_sh) * V(50)) * v_DEG);
                V v_acc = v_accentOn({v_sc});
                V v_sx = ((v_W / V(2)) + (V(std::sin((v_ph).number())) * v_rx));
                V v_sy = (v_by - (V(std::cos((v_ph).number())) * v_Rs));
                V v_r = ((v_M * V(0.02)) * v_inE({v_env, V(0.4), V(0.1)}));
                for(V v_k = (-V(6)); V(v_k <= V(6)); (v_k++)){
                    verifyBudget();
                    V v_p2 = ((v_k * V(8.5)) * v_DEG);
                    v_disc({v_env, ((v_W / V(2)) + (V(std::sin((v_p2).number())) * v_rx)), (v_by - (V(std::cos((v_p2).number())) * v_Rs)), (v_lw * V(1.3)), v_sc[L"sub"_k], ((V(0.45) * v_inC({v_env, V(0.5), (V(0.03) * (v_k + V(6)))})) * v_out)});
                }
                v_disc({v_env, v_sx, v_sy, v_r, v_acc, v_out});
                v_ringS({v_env, v_sx, v_sy, (v_r * V(1.9)), v_acc, (v_lw * V(1.4)), (V(0.6) * v_out)});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xdSkewSweep"_v, record({
        {L"name"_k, L"斜体の残像"_v},
        {L"en"_k, L"Skew Sweep"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v, L"emotional"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(0.9)},
        {L"emph"_k, V(1.2)},
        {L"fits"_k, formula([=](Arguments args193) mutable -> V {
            V v_n = args193[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args194) mutable -> V {
            V v_rng = args194[0];
            V v_cut = args194[1];
            V v_st = args194[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"K"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"total"_k, v_rng.invoke(L"range"_k, {V(36), V(50)})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"dim"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args195) mutable -> V {
            V v_env = args195[0];
            V item196 = v_base({v_env});
            V v_W = item196[L"W"_k];
            V v_H = item196[L"H"_k];
            V v_sc = item196[L"sc"_k];
            V v_Pm = item196[L"Pm"_k];
            V v_M = item196[L"M"_k];
            V v_port = item196[L"port"_k];
            V v_txt = item196[L"txt"_k];
            V v_out = item196[L"out"_k];
            V v_lw = item196[L"lw"_k];
            V v_lt = item196[L"lt"_k];
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * (v_port ? V(0.7) : V(0.6))), (v_H * V(0.3)), record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}}), (v_port ? V(3) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.24))});
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_by = ((v_it[L"y"_k] + (v_m[L"h"_k] / V(2))) - (v_size * V(0.05)));
            (v_it.at(L"x"_k) = ((v_W / V(2)) - (v_Pm[L"dir"_k] * minimum({(v_m[L"h"_k] * V(0.3)), (v_W * V(0.06))}))));
            V v_a = (((v_Pm[L"total"_k] / v_Pm[L"K"_k]) * (V(0.12) + (V(0.88) * v_inE({v_env, V(0.8)})))) * (V(0.86) + (V(0.14) * V(std::sin(((v_lt * V(0.9))).number())))));
            for(V v_k = v_Pm[L"K"_k]; V(v_k >= V(1)); (v_k--)){
                verifyBudget();
                V v_sk = (V(std::tan((((v_k * v_a) * v_DEG)).number())) * v_Pm[L"dir"_k]);
                V v_al = (((V(0.9) - (V(0.12) * v_k)) * v_inC({v_env, V(0.4), (V(0.04) * v_k)})) * v_out);
                if(V(v_al > V(0.01))){
                    v_mainOnly({v_env, formula([=](Arguments args197) mutable -> V {
                        V v_ctx = args197[0];
                        v_ctx.invoke(L"transform"_k, {V(1), V(0), (-v_sk), V(1), (v_sk * v_by), V(0)});
                        v_env.invoke(L"draw"_k, {assign({record(), v_it, v_copyStyle({v_env, v_Pm[L"style"_k], v_size, v_al}), record({{L"ghost"_k, V(false)}})})});
                        return {};
                    })});
                }
            }
            V v_e = v_inE({v_env, V(0.6)});
            V v_hw = ((v_m[L"w"_k] / V(2)) + (v_size * V(0.3)));
            v_Ln({v_env, (v_it[L"x"_k] - (v_hw * v_e)), (v_by + (v_size * V(0.08))), (v_it[L"x"_k] + (v_hw * v_e)), (v_by + (v_size * V(0.08))), v_accentOn({v_sc}), (v_lw * V(2)), v_out});
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xdStretchEcho"_v, record({
        {L"name"_k, L"縦伸びエコー"_v},
        {L"en"_k, L"Stretch Echo"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"glitch"_v})},
        {L"ae"_k, L"condensed"_v},
        {L"w"_k, V(1)},
        {L"emph"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args198) mutable -> V {
            V v_n = args198[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args199) mutable -> V {
            V v_rng = args199[0];
            V v_cut = args199[1];
            V v_st = args199[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"up"_v, L"up"_v, L"both"_v})})}, {L"K"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"q"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.58)})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"dim"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args200) mutable -> V {
            V v_env = args200[0];
            V item201 = v_base({v_env});
            V v_W = item201[L"W"_k];
            V v_H = item201[L"H"_k];
            V v_sc = item201[L"sc"_k];
            V v_Pm = item201[L"Pm"_k];
            V v_M = item201[L"M"_k];
            V v_port = item201[L"port"_k];
            V v_txt = item201[L"txt"_k];
            V v_out = item201[L"out"_k];
            V v_lt = item201[L"lt"_k];
            V v_maxSy = (V(1) + (v_Pm[L"K"_k] * v_Pm[L"q"_k]));
            V v_o = record({{L"lead"_k, V(1.08)}, {L"track"_k, V(0.03)}});
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), ((v_H * V(0.7)) / v_maxSy), v_o, (v_port ? V(3) : V(1))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.2))});
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.08)}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_up = V(v_Pm[L"mode"_k] == L"up"_v);
            V v_by = ((v_H / V(2)) + ((v_m[L"h"_k] * v_maxSy) / V(2)));
            for(V v_k = v_Pm[L"K"_k]; V(v_k >= V(1)); (v_k--)){
                verifyBudget();
                V v_sy = (V(1) + (((v_k * v_Pm[L"q"_k]) * v_inE({v_env, V(0.7), (v_k * V(0.06))})) * (V(1) + (V(0.06) * V(std::sin((((v_lt * V(1.3)) + (v_k * V(0.9)))).number()))))));
                V v_al = (((V(0.85) - (V(0.15) * v_k)) * v_inC({v_env, V(0.3), (v_k * V(0.05))})) * v_out);
                if(V(v_al > V(0.01))){
                    v_env.invoke(L"draw"_k, {assign({record(), v_it, record({{L"sy"_k, v_sy}, {L"y"_k, (v_up ? (v_by - ((v_m[L"h"_k] * v_sy) / V(2))) : (v_H / V(2)))}}), v_copyStyle({v_env, v_Pm[L"style"_k], v_size, v_al}), record({{L"ghost"_k, V(false)}})})});
                }
            }
            if(v_up){
                (v_it.at(L"y"_k) = (v_by - (v_m[L"h"_k] / V(2))));
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xdColumnEcho"_v, record({
        {L"name"_k, L"縦こだま"_v},
        {L"en"_k, L"Column Echo"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"emotional"_v, L"glitch"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args202) mutable -> V {
            V v_n = args202[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args203) mutable -> V {
            V v_rng = args203[0];
            V v_cut = args203[1];
            V v_st = args203[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.22), V(0.36)})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"dim"_v})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"pair"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args204) mutable -> V {
            V v_env = args204[0];
            V item205 = v_base({v_env});
            V v_W = item205[L"W"_k];
            V v_H = item205[L"H"_k];
            V v_sc = item205[L"sc"_k];
            V v_Pm = item205[L"Pm"_k];
            V v_M = item205[L"M"_k];
            V v_port = item205[L"port"_k];
            V v_txt = item205[L"txt"_k];
            V v_out = item205[L"out"_k];
            V v_sl = v_cellsOf({v_txt});
            V v_N = v_sl[L"length"_k];
            V v_n = v_sl.invoke(L"filter"_k, {formula([&](Arguments args206) mutable -> V {
                V v_c = args206[0];
                return V(!v_isSp({v_c}));
            })})[L"length"_k];
            V v_K = V(3);
            V v_pk = V(1.08);
            V v_size = (v_port ? minimum({((v_H * V(0.82)) / (v_N * v_pk)), (v_W * V(0.165))}) : minimum({((v_W * V(0.86)) / (v_N * v_pk)), (v_H * V(0.165)), (v_M * V(0.2))}));
            V v_XY = formula([=](Arguments args207) mutable -> V {
                V v_s = args207[0];
                V v_d = args207[1];
                return (v_port ? list({((v_W / V(2)) + v_d), ((v_H / V(2)) + (((v_s - ((v_N - V(1)) / V(2))) * v_size) * v_pk))}) : list({((v_W / V(2)) + (((v_s - ((v_N - V(1)) / V(2))) * v_size) * v_pk)), ((v_H / V(2)) + v_d)}));
            });
            V v_q = (v_inC({v_env, V(0.5), V(0.15)}) * v_out);
            V v_bb = V(nullptr);
            V v_gi = V(0);
            v_sl.invoke(L"forEach"_k, {formula([&](Arguments args208) mutable -> V {
                V v_c = args208[0];
                V v_s = args208[1];
                if(v_isSp({v_c})){
                    return V{};
                }
                V v_i = (v_gi++);
                V v_sgn = ((V(v_Pm[L"mode"_k] == L"alt"_v) ? (v_i % V(2)) : ((v_i >> V(1)) % V(2))) ? V(1) : (-V(1)));
                if(([&](V t)->V{return bool(t) ? V(v_q > V(0.01)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                    for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                        verifyBudget();
                        V v_u = (v_k + v_frac({((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) + (v_i * V(0.37)))}));
                        V v_d = (v_size * (V(0.3) + (V(0.6) * v_u)));
                        V v_al = (((V(1) - (v_u / v_K)) * v_clamp({(v_u * V(2.2))})) * v_q);
                        if(V(v_al <= V(0.01))){
                            continue;
                        }
                        V v_p = v_XY({v_s, (v_sgn * v_d)});
                        v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, v_c}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * (V(1) - (V(0.1) * v_u)))}, {L"sx"_k, v_sqz({v_c})}, {L"x"_k, v_p[V(0)]}, {L"y"_k, v_p[V(1)]}, {L"ghost"_k, V(false)}}), v_copyStyle({v_env, v_Pm[L"style"_k], v_size, v_al})})});
                    }
                }
                V v_p = v_XY({v_s, V(0)});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_sqz({v_c})}, {L"x"_k, v_p[V(0)]}, {L"y"_k, v_p[V(1)]}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miOf({v_i, v_n})}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"xdSkyline"_v, record({
        {L"name"_k, L"伸び縮み"_v},
        {L"en"_k, L"Stretch Skyline"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"ae"_k, L"condensed"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args209) mutable -> V {
            V v_n = args209[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args210) mutable -> V {
            V v_rng = args210[0];
            V v_cut = args210[1];
            V v_st = args210[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"wave"_v, L"wave"_v, L"rand"_v})})}, {L"A"_k, v_rng.invoke(L"range"_k, {V(0.8), V(1.25)})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.8), V(1.3)})}, {L"sx"_k, v_rng.invoke(L"pick"_k, {list({V(0.82), V(0.9), V(1)})})}, {L"ground"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args211) mutable -> V {
            V v_env = args211[0];
            V item212 = v_base({v_env});
            V v_W = item212[L"W"_k];
            V v_H = item212[L"H"_k];
            V v_sc = item212[L"sc"_k];
            V v_Pm = item212[L"Pm"_k];
            V v_M = item212[L"M"_k];
            V v_port = item212[L"port"_k];
            V v_txt = item212[L"txt"_k];
            V v_out = item212[L"out"_k];
            V v_lw = item212[L"lw"_k];
            V v_seed = item212[L"seed"_k];
            V v_n0 = root[L"glyphCount"_k]({v_txt});
            V v_rowK = (V(1) + v_Pm[L"A"_k]);
            V v_lead = (v_rowK + V(0.32));
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], ((v_W * V(0.84)) / v_Pm[L"sx"_k]), (v_H * V(0.78)), record({{L"track"_k, V(0.03)}, {L"lead"_k, v_lead}, {L"maxR"_k, (v_port ? V(3) : (V(v_n0 > V(9)) ? V(2) : V(1)))}, {L"cap"_k, (v_M * V(0.2))}})});
            V v_size = v_L[L"size"_k];
            V v_t = v_env[L"ltb"_k];
            V v_top = ((v_H / V(2)) - ((((v_L[L"R"_k] * v_lead) - V(0.32)) * v_size) / V(2)));
            V v_lvl = formula([=](Arguments args213) mutable -> V {
                V v_g = args213[0];
                return (V(v_Pm[L"mode"_k] == L"wave"_v) ? (V(0.5) + (V(0.5) * V(std::sin(((((v_t * v_Pm[L"speed"_k]) * V(1.6)) - (v_g[L"i"_k] * V(0.95)))).number())))) : ((V(0.5) + (V(0.27) * V(std::sin(((((v_t * v_Pm[L"speed"_k]) * V(1.9)) + (root[L"r"_k]({v_seed, v_g[L"i"_k], V(1)}) * V(6.3)))).number())))) + (V(0.23) * V(std::sin(((((v_t * v_Pm[L"speed"_k]) * V(1.1)) + (root[L"r"_k]({v_seed, v_g[L"i"_k], V(2)}) * V(6.3)))).number())))));
            });
            V v_bb = V(nullptr);
            if(v_Pm[L"ground"_k]){
                v_L[L"ws"_k].invoke(L"forEach"_k, {formula([&](Arguments args214) mutable -> V {
                    V v_w = args214[0];
                    V v_r = args214[1];
                    V v_y = (((v_top + ((v_r * v_lead) * v_size)) + (v_rowK * v_size)) + (v_size * V(0.07)));
                    V v_e = v_inE({v_env, V(0.6), (v_r * V(0.06))});
                    V v_hw = ((((v_w * v_Pm[L"sx"_k]) / V(2)) + V(0.2)) * v_size);
                    v_Ln({v_env, ((v_W / V(2)) - (v_hw * v_e)), v_y, ((v_W / V(2)) + (v_hw * v_e)), v_y, v_accentOn({v_sc}), (v_lw * V(2.4)), v_out});
                    return {};
                })});
            }
            V sourceentry215 = v_L[L"g"_k];
            for(V entry215 : sourceentry215.each()){
                verifyBudget();
                V v_g = entry215;
                V v_sy = (V(1) + (v_Pm[L"A"_k] * v_lvl({v_g})));
                V v_by = ((v_top + ((v_g[L"r"_k] * v_lead) * v_size)) + (v_rowK * v_size));
                (v_bb = v_U({v_bb, v_put({v_env, v_g, v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_Pm[L"sx"_k]}, {L"sy"_k, v_sy}, {L"x"_k, ((v_W / V(2)) + ((v_g[L"ex"_k] * v_size) * v_Pm[L"sx"_k]))}, {L"y"_k, (v_by - ((v_size * v_sy) / V(2)))}})})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdSpiralEcho"_v, record({
        {L"name"_k, L"渦巻きコピー"_v},
        {L"en"_k, L"Nautilus Echo"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"calm"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args216) mutable -> V {
            V v_n = args216[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args217) mutable -> V {
            V v_rng = args217[0];
            V v_cut = args217[1];
            V v_st = args217[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"K"_k, v_rng.invoke(L"int"_k, {V(6), V(8)})}, {L"th"_k, v_rng.invoke(L"range"_k, {V(17), V(24)})}, {L"q"_k, v_rng.invoke(L"range"_k, {V(0.8), V(0.85)})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"dim"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args218) mutable -> V {
            V v_env = args218[0];
            V item219 = v_base({v_env});
            V v_W = item219[L"W"_k];
            V v_H = item219[L"H"_k];
            V v_sc = item219[L"sc"_k];
            V v_Pm = item219[L"Pm"_k];
            V v_M = item219[L"M"_k];
            V v_port = item219[L"port"_k];
            V v_txt = item219[L"txt"_k];
            V v_out = item219[L"out"_k];
            V v_lw = item219[L"lw"_k];
            V v_lt = item219[L"lt"_k];
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * (v_port ? V(0.74) : V(0.5))), (v_H * V(0.2)), record({{L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}}), (v_port ? V(3) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.19))});
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = root[L"measure"_k]({v_it});
            V v_r0 = maximum({(v_m[L"h"_k] * V(1.25)), minimum({(v_H * V(0.26)), (v_m[L"w"_k] * V(0.5))})});
            (v_it.at(L"y"_k) = ((v_H / V(2)) - (v_r0 * V(0.5))));
            (v_it.at(L"x"_k) = ((v_W / V(2)) - ((v_Pm[L"dir"_k] * v_m[L"w"_k]) * V(0.12))));
            V v_px = (v_it[L"x"_k] - ((v_Pm[L"dir"_k] * v_m[L"w"_k]) * V(0.16)));
            V v_py = (v_it[L"y"_k] + v_r0);
            V v_open = ((V(0.15) + (V(0.85) * v_inE({v_env, V(0.9)}))) * (V(1) + (V(0.07) * V(std::sin(((v_lt * V(0.8))).number())))));
            for(V v_k = v_Pm[L"K"_k]; V(v_k >= V(1)); (v_k--)){
                verifyBudget();
                V v_al = (((V(0.9) - (V(0.09) * v_k)) * v_inC({v_env, V(0.4), (V(0.04) * v_k)})) * v_out);
                V v_sc2 = V(std::pow((v_Pm[L"q"_k]).number(), (v_k).number()));
                if(V(v_al > V(0.01))){
                    v_mainOnly({v_env, formula([=](Arguments args220) mutable -> V {
                        V v_ctx = args220[0];
                        v_ctx.invoke(L"translate"_k, {v_px, v_py});
                        v_ctx.invoke(L"rotate"_k, {((((v_Pm[L"dir"_k] * v_k) * v_Pm[L"th"_k]) * v_open) * v_DEG)});
                        v_ctx.invoke(L"scale"_k, {v_sc2, v_sc2});
                        v_ctx.invoke(L"translate"_k, {(-v_px), (-v_py)});
                        v_env.invoke(L"draw"_k, {assign({record(), v_it, v_copyStyle({v_env, v_Pm[L"style"_k], v_size, v_al}), record({{L"ghost"_k, V(false)}})})});
                        return {};
                    })});
                }
            }
            v_disc({v_env, v_px, v_py, ((v_size * V(0.045)) * v_inE({v_env, V(0.3)})), v_accentOn({v_sc}), v_out});
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_reg({L"xdRipple"_v, record({
        {L"name"_k, L"波紋の字"_v},
        {L"en"_k, L"Ripple Drops"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"ae"_k, L"scatter"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args221) mutable -> V {
            V v_n = args221[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args222) mutable -> V {
            V v_rng = args222[0];
            V v_cut = args222[1];
            V v_st = args222[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"body"_v})})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"ring"_v, L"ring"_v, L"square"_v})})}, {L"sync"_k, v_rng.invoke(L"pick"_k, {list({L"wave"_v, L"rand"_v})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.32), V(0.5)})}, {L"K"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(3)})})}});
        })},
        {L"render"_k, formula([=](Arguments args223) mutable -> V {
            V v_env = args223[0];
            V item224 = v_base({v_env});
            V v_W = item224[L"W"_k];
            V v_H = item224[L"H"_k];
            V v_sc = item224[L"sc"_k];
            V v_Pm = item224[L"Pm"_k];
            V v_M = item224[L"M"_k];
            V v_port = item224[L"port"_k];
            V v_txt = item224[L"txt"_k];
            V v_out = item224[L"out"_k];
            V v_lw = item224[L"lw"_k];
            V v_seed = item224[L"seed"_k];
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.76)), (v_H * V(0.6)), record({{L"mono"_k, V(1)}, {L"track"_k, V(0.34)}, {L"lead"_k, V(1.62)}, {L"maxR"_k, (v_port ? V(5) : V(3))}, {L"cap"_k, (v_M * V(0.19))}})});
            V v_size = v_L[L"size"_k];
            V v_q = (v_inC({v_env, V(0.6), V(0.1)}) * v_out);
            V v_col = v_subOn({v_sc});
            V v_bb = V(nullptr);
            V sourceentry225 = v_L[L"g"_k];
            for(V entry225 : sourceentry225.each()){
                verifyBudget();
                V v_g = entry225;
                V v_x = ((v_W / V(2)) + (v_g[L"ex"_k] * v_size));
                V v_y = ((v_H / V(2)) + (v_g[L"ey"_k] * v_size));
                V v_ph = (V(v_Pm[L"sync"_k] == L"wave"_v) ? ((-v_g[L"i"_k]) * V(0.14)) : root[L"r"_k]({v_seed, v_g[L"i"_k], V(5)}));
                if(V(v_q > V(0.01))){
                    for(V v_k = V(0); V(v_k < v_Pm[L"K"_k]); (v_k++)){
                        verifyBudget();
                        V v_u = v_frac({(((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) + (v_k / v_Pm[L"K"_k])) + v_ph)});
                        V v_r = (v_size * (V(0.5) + (V(0.62) * v_u)));
                        V v_a = (((V(std::pow(((V(1) - v_u)).number(), (V(1.2)).number())) * v_clamp({(v_u * V(5))})) * V(0.95)) * v_q);
                        if(V(v_Pm[L"shape"_k] == L"ring"_v)){
                            v_ringS({v_env, v_x, v_y, v_r, v_col, (v_lw * V(2)), v_a});
                        }else{
                            if(V(v_a > V(0.003))){
                                v_env.invoke(L"rrect"_k, {(v_x - v_r), (v_y - v_r), (v_r * V(2)), (v_r * V(2)), (v_r * V(0.16)), V(nullptr), v_a, V(false), v_col, (v_lw * V(2))});
                            }
                        }
                    }
                }
                (v_bb = v_U({v_bb, v_put({v_env, v_g, v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_sqz({v_g[L"t"_k]})}, {L"x"_k, v_x}, {L"y"_k, v_y}})})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdFourUp"_v, record({
        {L"name"_k, L"四面刷り"_v},
        {L"en"_k, L"Four-Up Print"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"ae"_k, L"tile"_v},
        {L"w"_k, V(1)},
        {L"busy"_k, V(true)},
        {L"fits"_k, formula([=](Arguments args226) mutable -> V {
            V v_n = args226[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args227) mutable -> V {
            V v_rng = args227[0];
            V v_cut = args227[1];
            V v_st = args227[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"main"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"cyc"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"cross"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"rot"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1.1)})}});
        })},
        {L"render"_k, formula([=](Arguments args228) mutable -> V {
            V v_env = args228[0];
            V item229 = v_base({v_env});
            V v_W = item229[L"W"_k];
            V v_H = item229[L"H"_k];
            V v_sc = item229[L"sc"_k];
            V v_Pm = item229[L"Pm"_k];
            V v_M = item229[L"M"_k];
            V v_port = item229[L"port"_k];
            V v_txt = item229[L"txt"_k];
            V v_out = item229[L"out"_k];
            V v_lw = item229[L"lw"_k];
            V v_lt = item229[L"lt"_k];
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_col1 = ([&](V t)->V{return bool(t) ? V(v_n > V(4)) : t;})(v_port);
            V v_C = (v_col1 ? V(1) : V(2));
            V v_R = (v_col1 ? V(4) : V(2));
            V v_cw = ((v_W * V(0.92)) / v_C);
            V v_ch = ((v_H * V(0.9)) / v_R);
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_cw * V(0.84)), (v_ch * V(0.7)), record({{L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}}), V(3)});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.2))});
            V v_kinds = list({L"outline"_v, L"stripes"_v, L"dots"_v, L"lines"_v, L"dim"_v});
            V v_stp = (v_Pm[L"cyc"_k] ? V(std::floor(((maximum({V(0), (v_lt - V(0.5))}) / v_Pm[L"per"_k])).number())) : V(0));
            if(v_Pm[L"cross"_k]){
                V v_e = v_inE({v_env, V(0.6)});
                V v_col = v_subOn({v_sc});
                for(V v_c = V(1); V(v_c < v_C); (v_c++)){
                    verifyBudget();
                    v_Ln({v_env, (v_W / V(2)), ((v_H / V(2)) - ((v_H * V(0.45)) * v_e)), (v_W / V(2)), ((v_H / V(2)) + ((v_H * V(0.45)) * v_e)), v_col, (v_lw * V(1.3)), (V(0.7) * v_out)});
                }
                for(V v_r = V(1); V(v_r < v_R); (v_r++)){
                    verifyBudget();
                    V v_y = ((v_H / V(2)) + ((v_r - (v_R / V(2))) * v_ch));
                    v_Ln({v_env, ((v_W / V(2)) - ((v_W * V(0.46)) * v_e)), v_y, ((v_W / V(2)) + ((v_W * V(0.46)) * v_e)), v_y, v_col, (v_lw * V(1.3)), (V(0.7) * v_out)});
                }
            }
            V v_bb = V(nullptr);
            V v_k = V(0);
            for(V v_i = V(0); V(v_i < (v_C * v_R)); (v_i++)){
                verifyBudget();
                V v_x = ((v_W / V(2)) + (((v_i % v_C) - ((v_C - V(1)) / V(2))) * v_cw));
                V v_y = ((v_H / V(2)) + ((V(std::floor(((v_i / v_C)).number())) - ((v_R - V(1)) / V(2))) * v_ch));
                V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}});
                if(V(v_i == (v_Pm[L"main"_k] % (v_C * v_R)))){
                    (v_bb = root[L"mainDraw"_k]({v_env, v_it}));
                    continue;
                }
                V v_al = (v_inC({v_env, V(0.35), (V(0.1) + (v_k * V(0.1)))}) * v_out);
                if(V(v_al > V(0.01))){
                    v_env.invoke(L"draw"_k, {assign({v_it, v_copyStyle({v_env, v_kinds[(((v_k + v_Pm[L"rot"_k]) + v_stp) % v_kinds[L"length"_k])], v_size, v_al}), record({{L"ghost"_k, V(false)}})})});
                }
                (v_k++);
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdTrace"_v, record({
        {L"name"_k, L"なぞり書き"_v},
        {L"en"_k, L"Trace Copies"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v, L"pop"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args230) mutable -> V {
            V v_n = args230[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args231) mutable -> V {
            V v_rng = args231[0];
            V v_cut = args231[1];
            V v_st = args231[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"serif"_v})})})}, {L"C"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(2), V(3)})})}, {L"guide"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"fg"_v, L"accent"_v, L"fg"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args232) mutable -> V {
            V v_env = args232[0];
            V item233 = v_base({v_env});
            V v_W = item233[L"W"_k];
            V v_H = item233[L"H"_k];
            V v_sc = item233[L"sc"_k];
            V v_Pm = item233[L"Pm"_k];
            V v_M = item233[L"M"_k];
            V v_port = item233[L"port"_k];
            V v_txt = item233[L"txt"_k];
            V v_out = item233[L"out"_k];
            V v_lw = item233[L"lw"_k];
            V v_lt = item233[L"lt"_k];
            V v_cut = item233[L"cut"_k];
            V v_n0 = root[L"glyphCount"_k]({v_txt});
            V v_o = record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.2)}, {L"maxR"_k, (v_port ? (V(v_n0 > V(10)) ? V(3) : (V(v_n0 > V(5)) ? V(2) : V(1))) : V(1))}});
            V v_R0 = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), v_H, v_o})[L"R"_k];
            V v_C = maximum({V(1), minimum({v_Pm[L"C"_k], (V(v_R0 >= V(3)) ? V(1) : (V(v_R0 == V(2)) ? V(2) : V(3)))})});
            V v_gapK = V(1.3);
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), ((v_H * V(0.8)) / ((v_C + V(1)) * v_gapK)), assign({record({{L"cap"_k, (v_M * V(0.19))}}), v_o})});
            V v_size = v_L[L"size"_k];
            V v_hb = (((v_L[L"R"_k] * V(1.2)) - V(0.2)) * v_size);
            V v_pit = (v_hb * v_gapK);
            V v_top = ((v_H / V(2)) - ((((v_C + V(1)) * v_pit) - (v_pit - v_hb)) / V(2)));
            V v_tc = (V(v_Pm[L"col"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k]);
            V v_dt = v_clamp({(((v_cut[L"dur"_k] * V(0.82)) - V(0.35)) / maximum({V(1), (v_C * v_L[L"n"_k])})), V(0.03), V(0.16)});
            V v_bb = V(nullptr);
            for(V v_b = V(0); V(v_b <= v_C); (v_b++)){
                verifyBudget();
                V v_cy = ((v_top + (v_b * v_pit)) + (v_hb / V(2)));
                if(v_Pm[L"guide"_k]){
                    v_L[L"ws"_k].invoke(L"forEach"_k, {formula([&](Arguments args234) mutable -> V {
                        V v_w = args234[0];
                        V v_r = args234[1];
                        V v_y = ((v_cy + (((v_r - ((v_L[L"R"_k] - V(1)) / V(2))) * V(1.2)) * v_size)) + (v_size * V(0.56)));
                        V v_e = v_inE({v_env, V(0.5), (v_b * V(0.08))});
                        V v_hw = (((maximum(flatten({v_L[L"ws"_k]}).items()) / V(2)) * v_size) + (v_size * V(0.2)));
                        v_Ln({v_env, ((v_W / V(2)) - (v_hw * v_e)), v_y, ((v_W / V(2)) + (v_hw * v_e)), v_y, v_sc[L"sub"_k], v_lw, (V(0.5) * v_out)});
                        return {};
                    })});
                }
                V sourceentry235 = v_L[L"g"_k];
                for(V entry235 : sourceentry235.each()){
                    verifyBudget();
                    V v_g = entry235;
                    V v_x = ((v_W / V(2)) + (v_g[L"ex"_k] * v_size));
                    V v_y = (v_cy + (v_g[L"ey"_k] * v_size));
                    if(V(v_b == V(0))){
                        (v_bb = v_U({v_bb, v_put({v_env, v_g, v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}})})}));
                        continue;
                    }
                    if(V(v_env[L"pass"_k] != L"main"_v)){
                        continue;
                    }
                    V v_p = v_clamp({(((v_lt - V(0.35)) - ((((v_b - V(1)) * v_L[L"n"_k]) + v_g[L"i"_k]) * v_dt)) / (v_dt * V(2.4)))});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_g[L"t"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.12)})}, {L"alpha"_k, (v_inC({v_env, V(0.4), V(0.1)}) * v_out)}, {L"ghost"_k, V(false)}})});
                    if(V(v_p > V(0.002))){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_g[L"t"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.6), (v_size * V(0.022))})}, {L"strokeColor"_k, v_tc}, {L"color"_k, v_tc}, {L"dash"_k, v_p}, {L"alpha"_k, v_out}, {L"ghost"_k, V(false)}})});
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"xdTide"_v, record({
        {L"name"_k, L"満ち潮"_v},
        {L"en"_k, L"Rising Tide"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args236) mutable -> V {
            V v_n = args236[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args237) mutable -> V {
            V v_rng = args237[0];
            V v_cut = args237[1];
            V v_st = args237[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"lvl"_k, v_rng.invoke(L"range"_k, {V(0.5), V(0.78)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"accent2"_v})})}, {L"speed"_k, ([&]()->V{V before68012=v_rng.invoke(L"range"_k, {V(1.4), V(2.2)});return before68012 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"body"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args238) mutable -> V {
            V v_env = args238[0];
            V item239 = v_base({v_env});
            V v_W = item239[L"W"_k];
            V v_H = item239[L"H"_k];
            V v_sc = item239[L"sc"_k];
            V v_Pm = item239[L"Pm"_k];
            V v_M = item239[L"M"_k];
            V v_port = item239[L"port"_k];
            V v_txt = item239[L"txt"_k];
            V v_out = item239[L"out"_k];
            V v_lw = item239[L"lw"_k];
            V v_lt = item239[L"lt"_k];
            V v_cut = item239[L"cut"_k];
            V v_fb = v_fitBox({v_txt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.5)), record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), (v_port ? V(4) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_M * V(0.32))});
            V v_mk = formula([=](Arguments args240) mutable -> V {
                V v_color = args240[0];
                return record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}, {L"color"_k, v_color}});
            });
            V v_m = root[L"measure"_k]({v_mk({v_sc[L"fg"_k]})});
            V v_y1 = ((v_H / V(2)) + (v_m[L"h"_k] / V(2)));
            V v_wc = (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_sc[L"bg"_k]}) >= V(2)) : t;})(([&](V t)->V{return bool(t) ? v_sc[L"accent2"_k] : t;})(V(v_Pm[L"col"_k] == L"accent2"_v))) ? v_sc[L"accent2"_k] : v_accentOn({v_sc}));
            if(V(v_wc == v_sc[L"fg"_k])){
                (v_wc = root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.45)}));
            }
            V v_u = v_E[L"inOutSine"_k]({v_clamp({(v_lt / maximum({V(0.6), (v_cut[L"dur"_k] * V(0.85))}))})});
            V v_ys = v_lerp({(v_y1 + (v_size * V(0.3))), (v_y1 - (v_m[L"h"_k] * v_Pm[L"lvl"_k])), v_u});
            V v_A = (v_size * V(0.05));
            V v_t = (v_env[L"ltb"_k] * v_Pm[L"speed"_k]);
            V v_pts = list({});
            for(V v_k = V(0); V(v_k <= V(40)); (v_k++)){
                verifyBudget();
                V v_x = (((-v_W) * V(0.05)) + (((v_W * V(1.1)) * v_k) / V(40)));
                v_pts.invoke(L"push"_k, {list({v_x, ((v_ys + (v_A * V(std::sin((((((v_x / v_W) * v_TAU) * V(2.2)) + v_t)).number())))) + ((v_A * V(0.45)) * V(std::sin((((((v_x / v_W) * v_TAU) * V(5.1)) - (v_t * V(1.6)))).number()))))})});
            }
            V v_q = (v_inC({v_env, V(0.5)}) * v_out);
            V v_poly = v_pts.invoke(L"concat"_k, {list({list({(v_W * V(1.05)), (v_H * V(1.2))}), list({((-v_W) * V(0.05)), (v_H * V(1.2))})})});
            if(([&](V t)->V{return bool(t) ? V(v_q > V(0.01)) : t;})(v_Pm[L"body"_k])){
                v_mainOnly({v_env, formula([=](Arguments args241) mutable -> V {
                    V v_ctx = args241[0];
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.13) * v_q));
                    (v_ctx.at(L"fillStyle"_k) = v_wc);
                    v_ctx.invoke(L"beginPath"_k);
                    v_pathPoly({v_ctx, v_poly});
                    v_ctx.invoke(L"fill"_k);
                    return {};
                })});
            }
            v_env.invoke(L"line"_k, {v_pts, v_wc, (v_lw * V(2)), (V(0.85) * v_q), V(false)});
            V v_bb = v_clippedOut({v_env, formula([=](Arguments args242) mutable -> V {
                V v_c = args242[0];
                return v_pathPoly({v_c, v_poly});
            }), formula([=](Arguments ) mutable -> V {
                return root[L"mainDraw"_k]({v_env, v_mk({v_sc[L"fg"_k]})});
            })});
            (v_bb = v_U({v_bb, v_clipped({v_env, formula([=](Arguments args244) mutable -> V {
                V v_c = args244[0];
                return v_pathPoly({v_c, v_poly});
            }), formula([=](Arguments ) mutable -> V {
                return root[L"mainDraw"_k]({v_env, v_mk({v_wc})});
            })})}));
            return v_bb;
        })}
    })});
    v_reg({L"xdStitch"_v, record({
        {L"name"_k, L"縫い目"_v},
        {L"en"_k, L"Running Stitch"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"ae"_k, L"wave"_v},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args246) mutable -> V {
            V v_n = args246[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args247) mutable -> V {
            V v_rng = args247[0];
            V v_cut = args247[1];
            V v_st = args247[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"dash"_v, L"dash"_v, L"knot"_v})})}, {L"speed"_k, ([&]()->V{V before70026=v_rng.invoke(L"range"_k, {V(0.5), V(0.9)});return before70026 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"first"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"sub"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args248) mutable -> V {
            V v_env = args248[0];
            V item249 = v_base({v_env});
            V v_W = item249[L"W"_k];
            V v_H = item249[L"H"_k];
            V v_sc = item249[L"sc"_k];
            V v_Pm = item249[L"Pm"_k];
            V v_M = item249[L"M"_k];
            V v_port = item249[L"port"_k];
            V v_txt = item249[L"txt"_k];
            V v_out = item249[L"out"_k];
            V v_lw = item249[L"lw"_k];
            V v_n0 = root[L"glyphCount"_k]({v_txt});
            V v_pk = V(1.3);
            V v_L = v_layRows({v_txt, v_Pm[L"font"_k], (v_W * V(0.78)), (v_H * V(0.6)), record({{L"mono"_k, v_pk}, {L"spw"_k, v_pk}, {L"lead"_k, V(2)}, {L"maxR"_k, (v_port ? V(4) : (V(v_n0 > V(9)) ? V(2) : V(1)))}, {L"cap"_k, (v_M * V(0.19))}})});
            V v_size = v_L[L"size"_k];
            V v_A = (v_size * V(0.68));
            V v_col = (V(v_Pm[L"col"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_subOn({v_sc}));
            V v_dx = (v_size * V(0.15));
            for(V v_r = V(0); V(v_r < v_L[L"R"_k]); (v_r++)){
                verifyBudget();
                V v_cy = ((v_H / V(2)) + (((v_r - ((v_L[L"R"_k] - V(1)) / V(2))) * v_L[L"lead"_k]) * v_size));
                V v_w = (v_L[L"ws"_k][v_r] * v_size);
                V v_x0 = (((v_W / V(2)) - (v_w / V(2))) + ((v_pk * v_size) / V(2)));
                V v_xa = (v_x0 - ((v_pk * v_size) * V(0.75)));
                V v_xb = ((v_x0 + v_w) - ((v_pk * v_size) * V(0.25)));
                V v_yAt = formula([=](Arguments args250) mutable -> V {
                    V v_x = args250[0];
                    return (v_cy - ((v_Pm[L"first"_k] * v_A) * V(std::cos((((V(3.141592653589793) * (v_x - v_x0)) / (v_pk * v_size))).number()))));
                });
                V v_e = v_E[L"inOutCubic"_k]({v_clamp({((v_env[L"lt"_k] - (v_r * V(0.1))) / V(0.8))})});
                V v_xe = v_lerp({v_xa, v_xb, v_e});
                if(V(v_Pm[L"style"_k] == L"knot"_v)){
                    V v_pts = list({});
                    for(V v_x = v_xa; V(v_x <= v_xe); (v_x += v_dx)){
                        verifyBudget();
                        v_pts.invoke(L"push"_k, {list({v_x, v_yAt({v_x})})});
                    }
                    if(V(v_pts[L"length"_k] > V(1))){
                        v_env.invoke(L"line"_k, {v_pts, v_col, (v_lw * V(1.6)), (V(0.85) * v_out), V(false)});
                    }
                    for(V v_j = V(0); V(((((v_j * v_pk) * v_size) + v_x0) - ((v_pk * v_size) / V(2))) <= v_xe); (v_j++)){
                        verifyBudget();
                        V v_x = (v_x0 + (((v_j - V(0.5)) * v_pk) * v_size));
                        v_disc({v_env, v_x, v_cy, (v_lw * V(3)), v_col, v_out});
                    }
                }else{
                    V v_off = ((v_frac({(v_env[L"ltb"_k] * v_Pm[L"speed"_k])}) * V(2)) * v_dx);
                    for(V v_x = ((v_xa - (V(2) * v_dx)) + v_off); V(v_x < v_xe); (v_x += (V(2) * v_dx))){
                        verifyBudget();
                        V v_a = maximum({v_xa, v_x});
                        V v_b = minimum({v_xe, (v_x + (v_dx * V(1.15)))});
                        if(V((v_b - v_a) > (v_dx * V(0.2)))){
                            v_env.invoke(L"line"_k, {list({list({v_a, v_yAt({v_a})}), list({((v_a + v_b) / V(2)), v_yAt({((v_a + v_b) / V(2))})}), list({v_b, v_yAt({v_b})})}), v_col, (v_lw * V(2.2)), (V(0.9) * v_out), V(false)});
                        }
                    }
                }
                if(([&](V t)->V{return bool(t) ? V(v_e < V(1)) : t;})(V(v_e > V(0.02)))){
                    V v_s2 = ((v_yAt({(v_xe + V(1))}) - v_yAt({(v_xe - V(1))})) / V(2));
                    V v_d = V(std::hypot((V(1)).number(), (v_s2).number()));
                    v_Ln({v_env, v_xe, v_yAt({v_xe}), (v_xe + ((v_size * V(0.3)) / v_d)), (v_yAt({v_xe}) + (((v_size * V(0.3)) * v_s2) / v_d)), v_sc[L"fg"_k], (v_lw * V(1.6)), v_out});
                }
            }
            V v_bb = V(nullptr);
            V sourceentry251 = v_L[L"g"_k];
            for(V entry251 : sourceentry251.each()){
                verifyBudget();
                V v_g = entry251;
                V v_sgn = (((round((((v_g[L"ex"_k] / v_pk) + ((v_L[L"ws"_k][v_g[L"r"_k]] / v_pk) / V(2))) - V(0.5))) % V(2)) ? (-V(1)) : V(1)) * v_Pm[L"first"_k]);
                (v_bb = v_U({v_bb, v_put({v_env, v_g, v_L[L"n"_k], record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_sqz({v_g[L"t"_k]})}, {L"x"_k, ((v_W / V(2)) + (v_g[L"ex"_k] * v_size))}, {L"y"_k, (((v_H / V(2)) + (v_g[L"ey"_k] * v_size)) + ((v_sgn * v_size) * V(0.07)))}})})}));
            }
            return v_bb;
        })}
    })});
}
}
