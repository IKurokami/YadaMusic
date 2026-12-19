// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_exB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_exB(V root){
    V v_chainPost=deferred();
    V v_dBox=deferred();
    V v_frame=deferred();
    V v_setRows=deferred();
    V v_setCols=deferred();
    V v_copyDraw=deferred();
    V v_toOutline=deferred();
    V v_inItem=deferred();
    V v_spiralOrder=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2exB"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_PI = V(3.141592653589793);
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_BIG = V(8000);
    V v_X = record();
    V v_seg = formula([=](Arguments args1) mutable -> V {
        V v_x = args1[0];
        V v_a = args1[1];
        V v_b = args1[2];
        return v_clamp({((v_x - v_a) / (v_b - v_a))});
    });
    V v_ioC = formula([=](Arguments args2) mutable -> V {
        V v_x = args2[0];
        return v_E[L"inOutCubic"_k]({v_clamp({v_x})});
    });
    V v_oC = formula([=](Arguments args3) mutable -> V {
        V v_x = args3[0];
        return v_E[L"outCubic"_k]({v_clamp({v_x})});
    });
    V v_iC = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        (v_x = v_clamp({v_x}));
        return ((v_x * v_x) * v_x);
    });
    V v_iQ = formula([=](Arguments args5) mutable -> V {
        V v_x = args5[0];
        (v_x = v_clamp({v_x}));
        return (v_x * v_x);
    });
    V v_win = formula([=](Arguments args6) mutable -> V {
        V v_p = args6[0];
        V v_o = args6[1];
        V v_spread = args6[2];
        return v_clamp({((v_p - (v_o * v_spread)) / (V(1) - v_spread))});
    });
    V v_isHex = formula([=](Arguments args7) mutable -> V {
        V v_c = args7[0];
        return ([&](V t)->V{return bool(t) ? regex(L"^#([0-9a-f]{3}|[0-9a-f]{6})$", L"i").invoke(L"test"_k, {v_c}) : t;})(V(kindOf(v_c) == L"string"_v));
    });
    V v_al = formula([=](Arguments args8) mutable -> V {
        V v_it = args8[0];
        return ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
    });
    V v_layOf = formula([=](Arguments args9) mutable -> V {
        V v_it = args9[0];
        return ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k])[L"lay"_k];
    });
    V v_cutN = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        return maximum({V(1), root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])))})});
    });
    V v_cutBit = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_k = args11[1];
        return V((root[L"h"_k]({([&](V t)->V{return bool(t) ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : t;})(v_env[L"cut"_k]), v_k, V(991)}) & V(1)) == V(1));
    });
    V v_isBlank = formula([=](Arguments args12) mutable -> V {
        V v_ch = args12[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_hot = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        V v_it = args13[1];
        V v_sc = v_env[L"sc"_k];
        return (V(v_it[L"color"_k] == v_sc[L"accent"_k]) ? ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"accent2"_k]) : v_sc[L"accent"_k]);
    });
    V v_inkOf = formula([=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        V v_it = args14[1];
        return (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_plateCol = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        V v_it = args15[1];
        V v_sc = v_env[L"sc"_k];
        V v_c = v_sc[L"ink"_k];
        return (([&](V t)->V{return bool(t) ? V(V(std::abs(((root[L"lum"_k]({v_c}) - root[L"lum"_k]({v_sc[L"bg"_k]}))).number())) > V(0.3)) : t;})(([&](V t)->V{return bool(t) ? V(v_c != v_it[L"color"_k]) : t;})(([&](V t)->V{return bool(t) ? v_isHex({v_sc[L"bg"_k]}) : t;})(v_isHex({v_c})))) ? v_c : v_hot({v_env, v_it}));
    });
    V v_rot2 = formula([=](Arguments args16) mutable -> V {
        V v_x = args16[0];
        V v_y = args16[1];
        V v_r = args16[2];
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        return list({((v_x * v_c) - (v_y * v_s)), ((v_x * v_s) + (v_y * v_c))});
    });
    bindFormula(v_chainPost, [=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_fn = args17[1];
        V v_p0 = v_it[L"post"_k];
        (v_it.at(L"post"_k) = formula([=](Arguments args18) mutable -> V {
            V v_env = args18[0];
            V v_it2 = args18[1];
            V v_bb = args18[2];
            if(v_p0){
                v_p0({v_env, v_it2, v_bb});
            }
            v_fn({v_env, v_it2, v_bb});
            return {};
        }));
        return {};
    });
    bindFormula(v_dBox, [=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_pad = args19[1];
        (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));
        V v_b = root[L"itemBox"_k]({v_it});
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_x0 = V(1000000000);
        V v_y0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y1 = (-V(1000000000));
        V sourceentry20 = list({list({v_b[L"x0"_k], v_b[L"y0"_k]}), list({v_b[L"x1"_k], v_b[L"y0"_k]}), list({v_b[L"x0"_k], v_b[L"y1"_k]}), list({v_b[L"x1"_k], v_b[L"y1"_k]})});
        for(V entry20 : sourceentry20.each()){
            verifyBudget();
            V item21 = entry20;
            V v_px = item21[0u];
            V v_py = item21[1u];
            V item22 = v_rot2({(v_px - v_it[L"x"_k]), (v_py - v_it[L"y"_k]), v_r});
            V v_dx = item22[0u];
            V v_dy = item22[1u];
            V v_x = (v_it[L"x"_k] + v_dx);
            V v_y = (v_it[L"y"_k] + v_dy);
            (v_x0 = minimum({v_x0, v_x}));
            (v_x1 = maximum({v_x1, v_x}));
            (v_y0 = minimum({v_y0, v_y}));
            (v_y1 = maximum({v_y1, v_y}));
        }
        V v_sk = ((V(std::abs((V(std::tan(((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) * v_DEG)).number()))).number())) * v_b[L"h"_k]) * V(0.5));
        (v_x0 -= (v_pad + v_sk));
        (v_x1 += (v_pad + v_sk));
        (v_y0 -= v_pad);
        (v_y1 += v_pad);
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"w"_k, (v_x1 - v_x0)}, {L"h"_k, (v_y1 - v_y0)}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}});
    });
    bindFormula(v_frame, [=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_pad = args23[1];
        V v_bb = v_dBox({v_it, v_pad});
        V v_turned = V(V(std::abs((V(std::sin(((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)).number()))).number())) > V(0.72));
        V v_v = V(V(!V(!v_it[L"vertical"_k])) != v_turned);
        V v_F = (v_v ? record({{L"v"_k, v_v}, {L"a0"_k, v_bb[L"y0"_k]}, {L"a1"_k, v_bb[L"y1"_k]}, {L"b0"_k, v_bb[L"x0"_k]}, {L"b1"_k, v_bb[L"x1"_k]}, {L"bb"_k, v_bb}}) : record({{L"v"_k, v_v}, {L"a0"_k, v_bb[L"x0"_k]}, {L"a1"_k, v_bb[L"x1"_k]}, {L"b0"_k, v_bb[L"y0"_k]}, {L"b1"_k, v_bb[L"y1"_k]}, {L"bb"_k, v_bb}}));
        (v_F.at(L"len"_k) = (v_F[L"a1"_k] - v_F[L"a0"_k]));
        (v_F.at(L"cr"_k) = (v_F[L"b1"_k] - v_F[L"b0"_k]));
        (v_F.at(L"ac"_k) = ((v_F[L"a0"_k] + v_F[L"a1"_k]) / V(2)));
        (v_F.at(L"bc"_k) = ((v_F[L"b0"_k] + v_F[L"b1"_k]) / V(2)));
        return v_F;
    });
    V v_rAB = formula([=](Arguments args24) mutable -> V {
        V v_ctx = args24[0];
        V v_v = args24[1];
        V v_a0 = args24[2];
        V v_b0 = args24[3];
        V v_a1 = args24[4];
        V v_b1 = args24[5];
        return (v_v ? v_ctx.invoke(L"rect"_k, {v_b0, v_a0, (v_b1 - v_b0), (v_a1 - v_a0)}) : v_ctx.invoke(L"rect"_k, {v_a0, v_b0, (v_a1 - v_a0), (v_b1 - v_b0)}));
    });
    V v_eAB = formula([=](Arguments args25) mutable -> V {
        V v_env = args25[0];
        V v_v = args25[1];
        V v_a0 = args25[2];
        V v_b0 = args25[3];
        V v_a1 = args25[4];
        V v_b1 = args25[5];
        V v_col = args25[6];
        V v_a = args25[7];
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.004));})(([&](V t)->V{return bool(t) ? t : V((v_b1 - v_b0) < V(0.2));})(V((v_a1 - v_a0) < V(0.2))))){
            return V{};
        }
        if(v_v){
            v_env.invoke(L"rect"_k, {v_b0, v_a0, (v_b1 - v_b0), (v_a1 - v_a0), v_col, v_a, V(false)});
        }else{
            v_env.invoke(L"rect"_k, {v_a0, v_b0, (v_a1 - v_a0), (v_b1 - v_b0), v_col, v_a, V(false)});
        }
        return {};
    });
    V v_PT = formula([=](Arguments args26) mutable -> V {
        V v_v = args26[0];
        V v_a = args26[1];
        V v_b = args26[2];
        return (v_v ? list({v_b, v_a}) : list({v_a, v_b}));
    });
    V v_barW = formula([=](Arguments args27) mutable -> V {
        V v_it = args27[0];
        return maximum({V(3), (v_it[L"size"_k] * V(0.045))});
    });
    bindFormula(v_setRows, [=](Arguments args28) mutable -> V {
        V v_it = args28[0];
        V v_F = args28[1];
        V v_rows = args28[2];
        (v_rows[V(0)].at(V(0)) -= v_BIG);
        (v_rows[(v_rows[L"length"_k] - V(1))].at(V(1)) += v_BIG);
        if(v_F[L"v"_k]){
            (v_it.at(L"vbands"_k) = v_rows);
            (v_it.at(L"bands"_k) = V(nullptr));
        }else{
            (v_it.at(L"bands"_k) = v_rows);
            (v_it.at(L"vbands"_k) = V(nullptr));
        }
        return {};
    });
    bindFormula(v_setCols, [=](Arguments args29) mutable -> V {
        V v_it = args29[0];
        V v_F = args29[1];
        V v_cols = args29[2];
        (v_cols[V(0)].at(V(0)) -= v_BIG);
        (v_cols[(v_cols[L"length"_k] - V(1))].at(V(1)) += v_BIG);
        if(v_F[L"v"_k]){
            (v_it.at(L"bands"_k) = v_cols);
            (v_it.at(L"vbands"_k) = V(nullptr));
        }else{
            (v_it.at(L"vbands"_k) = v_cols);
            (v_it.at(L"bands"_k) = V(nullptr));
        }
        return {};
    });
    bindFormula(v_copyDraw, [=](Arguments args30) mutable -> V {
        V v_env = args30[0];
        V v_it = args30[1];
        V v_mods = args30[2];
        V v_pathFn = args30[3];
        V v_ctx = v_env[L"ctx"_k];
        V v_c = assign({record(), v_it, record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}}), v_mods});
        v_ctx.invoke(L"save"_k);
        if(v_pathFn){
            v_ctx.invoke(L"beginPath"_k);
            v_pathFn({v_ctx});
            v_ctx.invoke(L"clip"_k);
        }
        root[L"drawItem"_k]({v_env, v_c});
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_toOutline, [=](Arguments args31) mutable -> V {
        V v_it = args31[0];
        V v_lw = args31[1];
        V v_o = record({{L"fill"_k, v_it[L"fill"_k]}, {L"stroke"_k, v_it[L"stroke"_k]}, {L"strokeColor"_k, v_it[L"strokeColor"_k]}, {L"shadow"_k, v_it[L"shadow"_k]}, {L"extrude"_k, v_it[L"extrude"_k]}, {L"alpha"_k, v_al({v_it})}, {L"dash"_k, v_it[L"dash"_k]}, {L"strokeDash"_k, v_it[L"strokeDash"_k]}});
        (v_it.at(L"fill"_k) = V(false));
        (v_it.at(L"stroke"_k) = maximum({([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"stroke"_k]), v_lw}));
        if(V(!v_it[L"strokeColor"_k])){
            (v_it.at(L"strokeColor"_k) = ([&](V t)->V{return bool(t) ? t : L"#ffffff"_v;})(v_it[L"color"_k]));
        }
        (v_it.at(L"shadow"_k) = V(nullptr));
        (v_it.at(L"extrude"_k) = V(nullptr));
        return v_o;
    });
    bindFormula(v_inItem, [=](Arguments args32) mutable -> V {
        V v_env = args32[0];
        V v_it = args32[1];
        V v_fn = args32[2];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        {OnExit cleanup33{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({v_ctx});
        }}
        return {};
    });
    (v_X.at(L"xiCropTurns"_k) = record({
        {L"name"_k, L"四辺が詰まる"_v},
        {L"en"_k, L"Crop In Turns"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args34) mutable -> V {
            V v_dur = args34[0];
            return v_clamp({(v_dur * V(0.42)), V(0.32), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args35) mutable -> V {
            V v_env = args35[0];
            V v_it = args35[1];
            V v_p = args35[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.3))});
            V v_S = V(11);
            V v_u = (v_p * v_S);
            V v_n = list({V(0), V(0), V(0), V(0)});
            for(V v_s = V(0); V(v_s < v_S); (v_s++)){
                verifyBudget();
                (v_n.at((v_s % V(4))) += v_ioC({v_seg({(v_u - v_s), V(0), V(0.8)})}));
            }
            V v_a0 = v_lerp({v_F[L"a0"_k], v_F[L"ac"_k], (v_n[V(0)] / V(3))});
            V v_b0 = v_lerp({v_F[L"b0"_k], v_F[L"bc"_k], (v_n[V(1)] / V(3))});
            V v_a1 = v_lerp({v_F[L"a1"_k], v_F[L"ac"_k], (v_n[V(2)] / V(3))});
            V v_b1 = v_lerp({v_F[L"b1"_k], v_F[L"bc"_k], (v_n[V(3)] / V(3))});
            if(([&](V t)->V{return bool(t) ? t : V((v_b1 - v_b0) < V(0.5));})(V((v_a1 - v_a0) < V(0.5)))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args36) mutable -> V {
                V v_ctx = args36[0];
                return v_rAB({v_ctx, v_F[L"v"_k], v_a0, v_b0, v_a1, v_b1});
            }));
            V v_s = V(std::floor((v_u).number()));
            V v_j = (v_s % V(4));
            V v_fr = (v_u - v_s);
            V v_th = v_barW({v_it});
            V v_acc = v_hot({v_env, v_it});
            V v_a = v_al({v_it});
            if(V(v_fr < V(0.86))){
                v_chainPost({v_it, formula([=](Arguments args37) mutable -> V {
                    V v_env2 = args37[0];
                    if(V(v_j == V(0))){
                        v_eAB({v_env2, v_F[L"v"_k], (v_a0 - v_th), v_b0, v_a0, v_b1, v_acc, v_a});
                    }else{
                        if(V(v_j == V(1))){
                            v_eAB({v_env2, v_F[L"v"_k], v_a0, (v_b0 - v_th), v_a1, v_b0, v_acc, v_a});
                        }else{
                            if(V(v_j == V(2))){
                                v_eAB({v_env2, v_F[L"v"_k], v_a1, v_b0, (v_a1 + v_th), v_b1, v_acc, v_a});
                            }else{
                                v_eAB({v_env2, v_F[L"v"_k], v_a0, v_b1, v_a1, (v_b1 + v_th), v_acc, v_a});
                            }
                        }
                    }
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xiFinder"_k) = record({
        {L"name"_k, L"覗き窓が去る"_v},
        {L"en"_k, L"Viewfinder Pan"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args38) mutable -> V {
            V v_dur = args38[0];
            return v_clamp({(v_dur * V(0.45)), V(0.36), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args39) mutable -> V {
            V v_env = args39[0];
            V v_it = args39[1];
            V v_p = args39[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.3))});
            V v_len = v_F[L"len"_k];
            V v_hb = (v_F[L"cr"_k] / V(2));
            V v_wl = minimum({maximum({(v_sz * V(0.95)), (v_len * V(0.22))}), (v_len * V(0.55))});
            V v_q1 = v_ioC({v_seg({v_p, V(0), V(0.3)})});
            V v_q2 = v_ioC({v_seg({v_p, V(0.3), V(0.78)})});
            V v_q3 = v_iC({v_seg({v_p, V(0.78), V(1)})});
            V v_s0 = ((v_F[L"a0"_k] + ((v_len - v_wl) * v_q2)) + (v_wl * v_q3));
            V v_s1 = ((v_lerp({v_F[L"a1"_k], (v_F[L"a0"_k] + v_wl), v_q1}) + ((v_len - v_wl) * v_q2)) + (v_wl * v_q3));
            if(v_cutBit({v_env, V(5)})){
                V v_t = v_s0;
                (v_s0 = ((v_F[L"a0"_k] + v_F[L"a1"_k]) - v_s1));
                (v_s1 = ((v_F[L"a0"_k] + v_F[L"a1"_k]) - v_t));
            }
            V v_h = (v_hb * (V(1) - v_q3));
            V v_b0 = (v_F[L"bc"_k] - v_h);
            V v_b1 = (v_F[L"bc"_k] + v_h);
            if(([&](V t)->V{return bool(t) ? t : V((v_s1 - v_s0) < V(0.4));})(V(v_h < V(0.4)))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args40) mutable -> V {
                V v_ctx = args40[0];
                return v_rAB({v_ctx, v_F[L"v"_k], v_s0, v_b0, v_s1, v_b1});
            }));
            V v_a = ((v_al({v_it}) * v_seg({v_p, V(0), V(0.14)})) * (V(1) - v_seg({v_p, V(0.93), V(1)})));
            V v_acc = v_hot({v_env, v_it});
            V v_lw = maximum({V(2), (v_sz * V(0.028))});
            V v_m = minimum({(v_sz * V(0.24)), ((v_s1 - v_s0) * V(0.3)), (v_h * V(0.7))});
            V v_v = v_F[L"v"_k];
            V v_g = (v_lw * V(0.5));
            if(V(v_a > V(0.01))){
                v_chainPost({v_it, formula([=](Arguments args41) mutable -> V {
                    V v_env2 = args41[0];
                    V sourceentry42 = list({list({(v_s0 - v_g), V(1)}), list({(v_s1 + v_g), (-V(1))})});
                    for(V entry42 : sourceentry42.each()){
                        verifyBudget();
                        V item43 = entry42;
                        V v_ca = item43[0u];
                        V v_da = item43[1u];
                        V sourceentry44 = list({list({(v_b0 - v_g), V(1)}), list({(v_b1 + v_g), (-V(1))})});
                        for(V entry44 : sourceentry44.each()){
                            verifyBudget();
                            V item45 = entry44;
                            V v_cb = item45[0u];
                            V v_db = item45[1u];
                            v_env2.invoke(L"line"_k, {list({v_PT({v_v, (v_ca + (v_da * v_m)), v_cb}), v_PT({v_v, v_ca, v_cb}), v_PT({v_v, v_ca, (v_cb + (v_db * v_m))})}), v_acc, v_lw, v_a, V(false)});
                        }
                    }
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xiCounterWipe"_k) = record({
        {L"name"_k, L"すれ違いワイプ"_v},
        {L"en"_k, L"Counter Wipe"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args46) mutable -> V {
            V v_env = args46[0];
            V v_it = args46[1];
            V v_p = args46[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.3))});
            V v_th = v_barW({v_it});
            V v_v = v_F[L"v"_k];
            V v_e1 = v_ioC({v_seg({v_p, V(0), V(0.84)})});
            V v_e2 = v_ioC({v_seg({v_p, V(0.16), V(1)})});
            V v_x1 = v_lerp({v_F[L"a0"_k], v_F[L"a1"_k], v_e1});
            V v_x2 = v_lerp({v_F[L"a1"_k], v_F[L"a0"_k], v_e2});
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args47) mutable -> V {
                V v_ctx = args47[0];
                if(V(v_e1 < V(1))){
                    v_rAB({v_ctx, v_v, v_x1, (v_F[L"b0"_k] - v_BIG), (v_F[L"a1"_k] + v_BIG), v_F[L"bc"_k]});
                }
                if(V(v_e2 < V(1))){
                    v_rAB({v_ctx, v_v, (v_F[L"a0"_k] - v_BIG), v_F[L"bc"_k], v_x2, (v_F[L"b1"_k] + v_BIG)});
                }
                return {};
            }));
            V v_acc = v_hot({v_env, v_it});
            V v_a = v_al({v_it});
            V v_i0 = (v_F[L"b0"_k] + (v_sz * V(0.16)));
            V v_i1 = (v_F[L"b1"_k] - (v_sz * V(0.16)));
            v_chainPost({v_it, formula([=](Arguments args48) mutable -> V {
                V v_env2 = args48[0];
                if(([&](V t)->V{return bool(t) ? V(v_e1 < V(1)) : t;})(V(v_e1 > V(0)))){
                    v_eAB({v_env2, v_v, (v_x1 - v_th), v_i0, v_x1, v_F[L"bc"_k], v_acc, v_a});
                }
                if(([&](V t)->V{return bool(t) ? V(v_e2 < V(1)) : t;})(V(v_e2 > V(0)))){
                    v_eAB({v_env2, v_v, v_x2, v_F[L"bc"_k], (v_x2 + v_th), v_i1, v_acc, v_a});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiTwoPass"_k) = record({
        {L"name"_k, L"二度拭き"_v},
        {L"en"_k, L"Two-Pass Wipe"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args49) mutable -> V {
            V v_dur = args49[0];
            return v_clamp({(v_dur * V(0.45)), V(0.36), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_p = args50[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.3))});
            V v_v = v_F[L"v"_k];
            V v_n = minimum({V(64), maximum({V(4), V(std::ceil(((v_F[L"cr"_k] / maximum({V(3), (v_sz * V(0.085))}))).number()))})});
            V v_pitch = (v_F[L"cr"_k] / v_n);
            V v_e1 = v_ioC({v_seg({v_p, V(0), V(0.46)})});
            V v_e2 = v_ioC({v_seg({v_p, V(0.54), V(1)})});
            V v_xa = v_lerp({v_F[L"a0"_k], v_F[L"a1"_k], v_e1});
            V v_xb = v_lerp({v_F[L"a1"_k], v_F[L"a0"_k], v_e2});
            V v_lim = minimum({v_xa, v_xb});
            if(([&](V t)->V{return bool(t) ? V(v_e1 >= V(1)) : t;})(V((v_lim - v_F[L"a0"_k]) < V(0.4)))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args51) mutable -> V {
                V v_ctx = args51[0];
                if(V(v_e1 < V(1))){
                    v_rAB({v_ctx, v_v, v_xa, (v_F[L"b0"_k] - v_BIG), (v_F[L"a1"_k] + v_BIG), (v_F[L"b1"_k] + v_BIG)});
                }
                if(V(v_lim > v_F[L"a0"_k])){
                    for(V v_j = V(0); V(v_j < v_n); (v_j += V(2))){
                        verifyBudget();
                        v_rAB({v_ctx, v_v, (v_F[L"a0"_k] - (v_j ? V(0) : V(0))), (v_F[L"b0"_k] + (v_j * v_pitch)), v_lim, (v_F[L"b0"_k] + ((v_j + V(1)) * v_pitch))});
                    }
                }
                return {};
            }));
            V v_th = (v_barW({v_it}) * V(1.3));
            V v_acc = v_hot({v_env, v_it});
            V v_a = v_al({v_it});
            V v_pos = (V(v_p < V(0.5)) ? v_xa : v_xb);
            V v_k = (v_oC({v_seg({v_p, V(0), V(0.07)})}) * (V(1) - v_iC({v_seg({v_p, V(0.93), V(1)})})));
            V v_h = (((v_F[L"cr"_k] / V(2)) - (v_sz * V(0.12))) * v_k);
            v_chainPost({v_it, formula([=](Arguments args52) mutable -> V {
                V v_env2 = args52[0];
                return v_eAB({v_env2, v_v, (v_pos - (v_th / V(2))), (v_F[L"bc"_k] - v_h), (v_pos + (v_th / V(2))), (v_F[L"bc"_k] + v_h), v_acc, v_a});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiCentreOut"_k) = record({
        {L"name"_k, L"中央から拭う"_v},
        {L"en"_k, L"Centre Parting"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args53) mutable -> V {
            V v_env = args53[0];
            V v_it = args53[1];
            V v_p = args53[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.3))});
            V v_v = v_F[L"v"_k];
            V v_th = v_barW({v_it});
            V v_g = ((v_F[L"len"_k] / V(2)) * v_ioC({v_seg({v_p, V(0.08), V(1)})}));
            if(V(((v_F[L"len"_k] / V(2)) - v_g) < V(0.4))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args54) mutable -> V {
                V v_ctx = args54[0];
                v_rAB({v_ctx, v_v, (v_F[L"a0"_k] - v_BIG), (v_F[L"b0"_k] - v_BIG), (v_F[L"ac"_k] - v_g), (v_F[L"b1"_k] + v_BIG)});
                v_rAB({v_ctx, v_v, (v_F[L"ac"_k] + v_g), (v_F[L"b0"_k] - v_BIG), (v_F[L"a1"_k] + v_BIG), (v_F[L"b1"_k] + v_BIG)});
                return {};
            }));
            V v_acc = v_hot({v_env, v_it});
            V v_a = v_al({v_it});
            V v_h = ((((v_F[L"cr"_k] / V(2)) - (v_sz * V(0.12))) * v_oC({v_seg({v_p, V(0), V(0.12)})})) * (V(1) - v_iC({v_seg({v_p, V(0.9), V(1)})})));
            v_chainPost({v_it, formula([=](Arguments args55) mutable -> V {
                V v_env2 = args55[0];
                v_eAB({v_env2, v_v, ((v_F[L"ac"_k] - v_g) - v_th), (v_F[L"bc"_k] - v_h), (v_F[L"ac"_k] - v_g), (v_F[L"bc"_k] + v_h), v_acc, v_a});
                v_eAB({v_env2, v_v, (v_F[L"ac"_k] + v_g), (v_F[L"bc"_k] - v_h), ((v_F[L"ac"_k] + v_g) + v_th), (v_F[L"bc"_k] + v_h), v_acc, v_a});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiDiagPinch"_k) = record({
        {L"name"_k, L"斜めに挟む"_v},
        {L"en"_k, L"Diagonal Pinch"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args56) mutable -> V {
            V v_env = args56[0];
            V v_it = args56[1];
            V v_p = args56[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.25))});
            V v_bb = v_F[L"bb"_k];
            V v_ang = (((v_F[L"v"_k] ? V(90) : V(0)) + (v_cutBit({v_env, V(11)}) ? V(34) : (-V(34)))) * v_DEG);
            V v_d = list({V(std::cos((v_ang).number())), V(std::sin((v_ang).number()))});
            V v_t = list({(-v_d[V(1)]), v_d[V(0)]});
            V v_cs = list({list({v_bb[L"x0"_k], v_bb[L"y0"_k]}), list({v_bb[L"x1"_k], v_bb[L"y0"_k]}), list({v_bb[L"x0"_k], v_bb[L"y1"_k]}), list({v_bb[L"x1"_k], v_bb[L"y1"_k]})});
            V v_us = v_cs.invoke(L"map"_k, {formula([&](Arguments args57) mutable -> V {
                V v_c = args57[0];
                return ((v_c[V(0)] * v_d[V(0)]) + (v_c[V(1)] * v_d[V(1)]));
            })});
            V v_ws = v_cs.invoke(L"map"_k, {formula([&](Arguments args58) mutable -> V {
                V v_c = args58[0];
                return ((v_c[V(0)] * v_t[V(0)]) + (v_c[V(1)] * v_t[V(1)]));
            })});
            V v_u0 = minimum(flatten({v_us}).items());
            V v_u1 = maximum(flatten({v_us}).items());
            V v_w0 = minimum(flatten({v_ws}).items());
            V v_w1 = maximum(flatten({v_ws}).items());
            V v_uc = ((v_u0 + v_u1) / V(2));
            V v_s0 = v_lerp({v_u0, v_uc, v_ioC({v_seg({v_p, V(0), V(0.86)})})});
            V v_s1 = v_lerp({v_u1, v_uc, v_ioC({v_seg({v_p, V(0.14), V(1)})})});
            if(V((v_s1 - v_s0) < V(0.5))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_pt = formula([=](Arguments args59) mutable -> V {
                V v_u = args59[0];
                V v_w = args59[1];
                return list({((v_d[V(0)] * v_u) + (v_t[V(0)] * v_w)), ((v_d[V(1)] * v_u) + (v_t[V(1)] * v_w))});
            });
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args60) mutable -> V {
                V v_ctx = args60[0];
                V v_A = v_pt({v_s0, (v_w0 - v_BIG)});
                V v_B = v_pt({v_s0, (v_w1 + v_BIG)});
                V v_C = v_pt({v_s1, (v_w1 + v_BIG)});
                V v_D = v_pt({v_s1, (v_w0 - v_BIG)});
                v_ctx.invoke(L"moveTo"_k, {v_A[V(0)], v_A[V(1)]});
                v_ctx.invoke(L"lineTo"_k, {v_B[V(0)], v_B[V(1)]});
                v_ctx.invoke(L"lineTo"_k, {v_C[V(0)], v_C[V(1)]});
                v_ctx.invoke(L"lineTo"_k, {v_D[V(0)], v_D[V(1)]});
                v_ctx.invoke(L"closePath"_k);
                return {};
            }));
            V v_acc = v_hot({v_env, v_it});
            V v_lw = maximum({V(2), (v_sz * V(0.03))});
            V v_a = ((v_al({v_it}) * v_seg({v_p, V(0), V(0.1)})) * (V(1) - v_seg({v_p, V(0.92), V(1)})));
            V v_ex = (v_sz * V(0.12));
            if(V(v_a > V(0.01))){
                v_chainPost({v_it, formula([=](Arguments args61) mutable -> V {
                    V v_env2 = args61[0];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    V v_ctx = v_env2[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(v_bb[L"x0"_k] - v_ex), (v_bb[L"y0"_k] - v_ex), (v_bb[L"w"_k] + (v_ex * V(2))), (v_bb[L"h"_k] + (v_ex * V(2)))});
                    v_ctx.invoke(L"clip"_k);
                    v_env2.invoke(L"line"_k, {list({v_pt({(v_s0 - (v_lw / V(2))), (v_w0 - v_ex)}), v_pt({(v_s0 - (v_lw / V(2))), (v_w1 + v_ex)})}), v_acc, v_lw, v_a, V(false)});
                    v_env2.invoke(L"line"_k, {list({v_pt({(v_s1 + (v_lw / V(2))), (v_w0 - v_ex)}), v_pt({(v_s1 + (v_lw / V(2))), (v_w1 + v_ex)})}), v_acc, v_lw, v_a, V(false)});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xiMothHoles"_k) = record({
        {L"name"_k, L"虫食い穴"_v},
        {L"en"_k, L"Moth Holes"_v},
        {L"tags"_k, list({L"emotional"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args62) mutable -> V {
            V v_dur = args62[0];
            return v_clamp({(v_dur * V(0.45)), V(0.36), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args63) mutable -> V {
            V v_env = args63[0];
            V v_it = args63[1];
            V v_p = args63[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.15))});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_v = v_F[L"v"_k];
            V v_n = v_clamp({(round((v_F[L"len"_k] / (v_sz * V(0.6)))) + V(3)), V(5), V(12)});
            V v_holes = list({});
            V v_rm = (V(std::hypot((((v_F[L"len"_k] / v_n) * V(0.96))).number(), ((v_F[L"cr"_k] * V(0.86))).number())) + V(2));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_a = (v_F[L"a0"_k] + (v_F[L"len"_k] * v_clamp({(((v_i + V(0.5)) + (root[L"rs"_k]({v_seed, v_i, V(71)}) * V(0.45))) / v_n)})));
                V v_b = (v_F[L"b0"_k] + (v_F[L"cr"_k] * (V(0.15) + (V(0.7) * root[L"r"_k]({v_seed, v_i, V(72)})))));
                V v_q = v_seg({v_p, (V(v_i == V(0)) ? V(0) : (root[L"r"_k]({v_seed, v_i, V(73)}) * V(0.4))), V(1)});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_r0 = (v_sz * (V(0.16) + (V(0.2) * root[L"r"_k]({v_seed, v_i, V(74)}))));
                V v_r = ((v_r0 * v_oC({v_seg({v_q, V(0), V(0.35)})})) + ((v_rm - v_r0) * v_iQ({v_seg({v_q, V(0.3), V(1)})})));
                V v_c = v_PT({v_v, v_a, v_b});
                v_holes.invoke(L"push"_k, {v_c[V(0)], v_c[V(1)], v_r});
            }
            if(V(!v_holes[L"length"_k])){
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args64) mutable -> V {
                V v_ctx = args64[0];
                for(V v_j = V(0); V(v_j < v_holes[L"length"_k]); (v_j += V(3))){
                    verifyBudget();
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(-v_BIG), (-v_BIG), (v_BIG * V(3)), (v_BIG * V(3))});
                    v_ctx.invoke(L"moveTo"_k, {(v_holes[v_j] + v_holes[(v_j + V(2))]), v_holes[(v_j + V(1))]});
                    v_ctx.invoke(L"arc"_k, {v_holes[v_j], v_holes[(v_j + V(1))], v_holes[(v_j + V(2))], V(0), v_TAU});
                    v_ctx.invoke(L"clip"_k, {L"evenodd"_v});
                }
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(-v_BIG), (-v_BIG), (v_BIG * V(3)), (v_BIG * V(3))});
                return {};
            }));
            return {};
        })}
    }));
    (v_X.at(L"xiSawBite"_k) = record({
        {L"name"_k, L"噛みちぎる"_v},
        {L"en"_k, L"Saw Bite"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args65) mutable -> V {
            V v_dur = args65[0];
            return v_clamp({(v_dur * V(0.42)), V(0.34), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V v_it = args66[1];
            V v_p = args66[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.25))});
            V v_v = v_F[L"v"_k];
            V v_A = minimum({(v_sz * V(0.36)), (v_F[L"cr"_k] * V(0.4))});
            V v_pitch = maximum({(v_sz * V(0.62)), (v_F[L"len"_k] / V(30))});
            V v_half = (v_pitch / V(2));
            V v_gap0 = (v_F[L"cr"_k] + v_A);
            V v_gf;
            if(V(v_p < V(0.3))){
                (v_gf = v_lerp({V(1), V(0.2), v_ioC({(v_p / V(0.3))})}));
            }else{
                if(V(v_p < V(0.46))){
                    (v_gf = v_lerp({V(0.2), V(0.42), v_oC({v_seg({v_p, V(0.3), V(0.46)})})}));
                }else{
                    (v_gf = (V(0.42) * (V(1) - v_iC({v_seg({v_p, V(0.46), V(0.8)})}))));
                }
            }
            V v_gap = (v_gap0 * v_gf);
            V v_bt = ((v_F[L"bc"_k] - (v_A / V(2))) - (v_gap / V(2)));
            V v_bb2 = ((v_bt + v_A) + v_gap);
            V v_m = (V(std::ceil((((v_F[L"len"_k] + v_sz) / v_half)).number())) + V(1));
            V v_aS = (v_F[L"a0"_k] - (v_sz * V(0.5)));
            V v_top = list({});
            V v_bot = list({});
            for(V v_i = V(0); V(v_i <= v_m); (v_i++)){
                verifyBudget();
                V v_a = (v_aS + (v_i * v_half));
                v_top.invoke(L"push"_k, {v_PT({v_v, v_a, (v_bt + ((v_i % V(2)) ? v_A : V(0)))})});
                v_bot.invoke(L"push"_k, {v_PT({v_v, v_a, (v_bb2 - ((v_i % V(2)) ? V(0) : v_A))})});
            }
            if(V(v_gap < V(0.4))){
                (v_it.at(L"alpha"_k) = V(0));
            }else{
                (v_it.at(L"clipFn"_k) = formula([=](Arguments args67) mutable -> V {
                    V v_ctx = args67[0];
                    v_ctx.invoke(L"moveTo"_k, {v_top[V(0)][V(0)], v_top[V(0)][V(1)]});
                    for(V v_i = V(1); V(v_i <= v_m); (v_i++)){
                        verifyBudget();
                        v_ctx.invoke(L"lineTo"_k, {v_top[v_i][V(0)], v_top[v_i][V(1)]});
                    }
                    for(V v_i = v_m; V(v_i >= V(0)); (v_i--)){
                        verifyBudget();
                        v_ctx.invoke(L"lineTo"_k, {v_bot[v_i][V(0)], v_bot[v_i][V(1)]});
                    }
                    v_ctx.invoke(L"closePath"_k);
                    return {};
                }));
            }
            V v_acc = v_hot({v_env, v_it});
            V v_lw = maximum({V(2), (v_sz * V(0.03))});
            V v_a = (v_al({v_it}) * v_seg({v_p, V(0), V(0.1)}));
            V v_shut = v_iC({v_seg({v_p, V(0.8), V(1)})});
            V v_k0 = V(std::floor((((v_m / V(2)) * v_shut)).number()));
            V v_k1 = (v_m - v_k0);
            if(([&](V t)->V{return bool(t) ? V((v_k1 - v_k0) >= V(1)) : t;})(V(v_a > V(0.01)))){
                v_chainPost({v_it, formula([=](Arguments args68) mutable -> V {
                    V v_env2 = args68[0];
                    v_env2.invoke(L"line"_k, {v_top.invoke(L"slice"_k, {v_k0, (v_k1 + V(1))}), v_acc, v_lw, v_a, V(false)});
                    if(V(v_gap >= V(0.4))){
                        v_env2.invoke(L"line"_k, {v_bot.invoke(L"slice"_k, {v_k0, (v_k1 + V(1))}), v_acc, v_lw, v_a, V(false)});
                    }
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xiRadialBlinds"_k) = record({
        {L"name"_k, L"放射ブラインド"_v},
        {L"en"_k, L"Radial Blinds"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args69) mutable -> V {
            V v_env = args69[0];
            V v_it = args69[1];
            V v_p = args69[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, (v_sz * V(0.25))});
            V v_n = V(12);
            V v_R = ((V(std::hypot((v_bb[L"w"_k]).number(), (v_bb[L"h"_k]).number())) / V(2)) + (v_sz * V(0.2)));
            V v_turn = ((((v_cutBit({v_env, V(21)}) ? V(1) : (-V(1))) * V(42)) * v_DEG) * v_ioC({v_p}));
            V v_wd = list({});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_h = ((v_PI / v_n) * (V(1) - v_ioC({v_win({v_p, (((v_k % V(2)) * V(0.62)) + ((v_k % V(3)) * V(0.12))), V(0.5)})})));
                if(V(v_h > V(0.002))){
                    v_wd.invoke(L"push"_k, {(((v_k * v_TAU) / v_n) + v_turn), (v_h + (V(v_h > ((v_PI / v_n) * V(0.995))) ? V(0.004) : V(0)))});
                }
            }
            if(V(!v_wd[L"length"_k])){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args70) mutable -> V {
                V v_ctx = args70[0];
                for(V v_j = V(0); V(v_j < v_wd[L"length"_k]); (v_j += V(2))){
                    verifyBudget();
                    v_ctx.invoke(L"moveTo"_k, {v_bb[L"cx"_k], v_bb[L"cy"_k]});
                    v_ctx.invoke(L"arc"_k, {v_bb[L"cx"_k], v_bb[L"cy"_k], v_R, (v_wd[v_j] - v_wd[(v_j + V(1))]), (v_wd[v_j] + v_wd[(v_j + V(1))])});
                    v_ctx.invoke(L"closePath"_k);
                }
                return {};
            }));
            return {};
        })}
    }));
    (v_X.at(L"xiPortholes"_k) = record({
        {L"name"_k, L"丸窓"_v},
        {L"en"_k, L"Portholes"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args71) mutable -> V {
            V v_dur = args71[0];
            return v_clamp({(v_dur * V(0.42)), V(0.34), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args72) mutable -> V {
            V v_env = args72[0];
            V v_it = args72[1];
            V v_p = args72[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.2))});
            V v_v = v_F[L"v"_k];
            V v_n = v_clamp({round((v_F[L"len"_k] / (v_F[L"cr"_k] * V(0.95)))), V(1), V(16)});
            V v_cw = (v_F[L"len"_k] / v_n);
            V v_R0 = (V(std::hypot(((v_cw / V(2))).number(), ((v_F[L"cr"_k] / V(2))).number())) * V(1.03));
            V v_rp = minimum({(v_F[L"cr"_k] * V(0.4)), (v_cw * V(0.46))});
            V v_hs = list({});
            V v_mid = ((v_n - V(1)) / V(2));
            V v_acc = v_hot({v_env, v_it});
            V v_lw = maximum({V(2), (v_sz * V(0.03))});
            V v_a0 = v_al({v_it});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_o = (V(v_n > V(1)) ? (V(1) - (V(std::abs(((v_i - v_mid)).number())) / v_mid)) : V(0));
                V v_q = v_win({v_p, v_o, V(0.3)});
                V v_r = (v_lerp({v_R0, v_rp, v_ioC({v_seg({v_q, V(0), V(0.42)})})}) * (V(1) - v_iC({v_seg({v_q, V(0.58), V(1)})})));
                if(V(v_r < V(0.3))){
                    continue;
                }
                V v_c = v_PT({v_v, (v_F[L"a0"_k] + ((v_i + V(0.5)) * v_cw)), v_F[L"bc"_k]});
                v_hs.invoke(L"push"_k, {v_c[V(0)], v_c[V(1)], v_r, (v_seg({v_q, V(0.2), V(0.42)}) * (V(1) - v_seg({v_q, V(0.9), V(1)})))});
            }
            if(V(!v_hs[L"length"_k])){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args73) mutable -> V {
                V v_ctx = args73[0];
                for(V v_j = V(0); V(v_j < v_hs[L"length"_k]); (v_j += V(4))){
                    verifyBudget();
                    v_ctx.invoke(L"moveTo"_k, {(v_hs[v_j] + v_hs[(v_j + V(2))]), v_hs[(v_j + V(1))]});
                    v_ctx.invoke(L"arc"_k, {v_hs[v_j], v_hs[(v_j + V(1))], v_hs[(v_j + V(2))], V(0), v_TAU});
                }
                return {};
            }));
            v_chainPost({v_it, formula([=](Arguments args74) mutable -> V {
                V v_env2 = args74[0];
                for(V v_j = V(0); V(v_j < v_hs[L"length"_k]); (v_j += V(4))){
                    verifyBudget();
                    if(V(v_hs[(v_j + V(3))] > V(0.01))){
                        v_env2.invoke(L"circle"_k, {v_hs[v_j], v_hs[(v_j + V(1))], (v_hs[(v_j + V(2))] + (v_lw / V(2))), V(nullptr), v_acc, v_lw, (v_a0 * v_hs[(v_j + V(3))]), V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiLattice"_k) = record({
        {L"name"_k, L"網目に痩せる"_v},
        {L"en"_k, L"Lattice Thin"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, formula([=](Arguments args75) mutable -> V {
            V v_dur = args75[0];
            return v_clamp({(v_dur * V(0.42)), V(0.34), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args76) mutable -> V {
            V v_env = args76[0];
            V v_it = args76[1];
            V v_p = args76[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.2))});
            V v_bb = v_F[L"bb"_k];
            V v_f1 = (v_lerp({V(1), V(0.17), v_ioC({v_seg({v_p, V(0), V(0.4)})})}) * (V(1) - v_iQ({v_seg({v_p, V(0.42), V(0.9)})})));
            V v_f2 = (v_lerp({V(1), V(0.17), v_ioC({v_seg({v_p, V(0.06), V(0.46)})})}) * (V(1) - v_iQ({v_seg({v_p, V(0.5), V(1)})})));
            if(([&](V t)->V{return bool(t) ? V(v_f2 < V(0.004)) : t;})(V(v_f1 < V(0.004)))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_pitch = maximum({minimum({(v_F[L"cr"_k] * V(0.75)), (v_sz * V(1.1))}), (v_sz * V(0.55))});
            V v_span = (v_bb[L"w"_k] + v_bb[L"h"_k]);
            if(V((v_span / v_pitch) > V(22))){
                (v_pitch = (v_span / V(22)));
            }
            V v_bands = list({});
            V v_cs = list({list({v_bb[L"x0"_k], v_bb[L"y0"_k]}), list({v_bb[L"x1"_k], v_bb[L"y0"_k]}), list({v_bb[L"x0"_k], v_bb[L"y1"_k]}), list({v_bb[L"x1"_k], v_bb[L"y1"_k]})});
            list({list({((v_F[L"v"_k] ? V(90) : V(0)) + V(52)), v_f1}), list({((v_F[L"v"_k] ? V(90) : V(0)) - V(52)), v_f2})}).invoke(L"forEach"_k, {formula([&](Arguments args77) mutable -> V {
                V item78 = args77[0];
                V v_deg = item78[0u];
                V v_f = item78[1u];
                if(V(v_f < V(0.004))){
                    return V{};
                }
                V v_d = list({V(std::cos(((v_deg * v_DEG)).number())), V(std::sin(((v_deg * v_DEG)).number()))});
                V v_nr = list({(-v_d[V(1)]), v_d[V(0)]});
                V v_os = v_cs.invoke(L"map"_k, {formula([&](Arguments args79) mutable -> V {
                    V v_c = args79[0];
                    return (((v_c[V(0)] - v_bb[L"cx"_k]) * v_nr[V(0)]) + ((v_c[V(1)] - v_bb[L"cy"_k]) * v_nr[V(1)]));
                })});
                V v_lo = minimum(flatten({v_os}).items());
                V v_hi = maximum(flatten({v_os}).items());
                V v_hw = (((v_pitch / V(2)) * v_f) + (V(v_f > V(0.995)) ? V(0.4) : V(0)));
                for(V v_k = V(std::floor(((v_lo / v_pitch)).number())); V(v_k <= V(std::ceil(((v_hi / v_pitch)).number()))); (v_k++)){
                    verifyBudget();
                    v_bands.invoke(L"push"_k, {v_d, v_nr, (v_k * v_pitch), v_hw});
                }
                return {};
            })});
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args80) mutable -> V {
                V v_ctx = args80[0];
                for(V v_j = V(0); V(v_j < v_bands[L"length"_k]); (v_j += V(4))){
                    verifyBudget();
                    V v_d = v_bands[v_j];
                    V v_nr = v_bands[(v_j + V(1))];
                    V v_o = v_bands[(v_j + V(2))];
                    V v_hw = v_bands[(v_j + V(3))];
                    V v_L = v_BIG;
                    V v_q = formula([=](Arguments args81) mutable -> V {
                        V v_l = args81[0];
                        V v_w = args81[1];
                        return list({((v_bb[L"cx"_k] + (v_d[V(0)] * v_l)) + (v_nr[V(0)] * v_w)), ((v_bb[L"cy"_k] + (v_d[V(1)] * v_l)) + (v_nr[V(1)] * v_w))});
                    });
                    V v_A = v_q({(-v_L), (v_o - v_hw)});
                    V v_B = v_q({v_L, (v_o - v_hw)});
                    V v_C = v_q({v_L, (v_o + v_hw)});
                    V v_D = v_q({(-v_L), (v_o + v_hw)});
                    v_ctx.invoke(L"moveTo"_k, {v_A[V(0)], v_A[V(1)]});
                    v_ctx.invoke(L"lineTo"_k, {v_B[V(0)], v_B[V(1)]});
                    v_ctx.invoke(L"lineTo"_k, {v_C[V(0)], v_C[V(1)]});
                    v_ctx.invoke(L"lineTo"_k, {v_D[V(0)], v_D[V(1)]});
                    v_ctx.invoke(L"closePath"_k);
                }
                return {};
            }));
            return {};
        })}
    }));
    (v_X.at(L"xiRings"_k) = record({
        {L"name"_k, L"波紋抜き"_v},
        {L"en"_k, L"Ring Shutters"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args82) mutable -> V {
            V v_dur = args82[0];
            return v_clamp({(v_dur * V(0.4)), V(0.3), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args83) mutable -> V {
            V v_env = args83[0];
            V v_it = args83[1];
            V v_p = args83[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, (v_sz * V(0.2))});
            V v_Rm = (V(std::hypot((v_bb[L"w"_k]).number(), (v_bb[L"h"_k]).number())) / V(2));
            V v_pitch = maximum({(v_sz * V(0.3)), (v_Rm / V(14))});
            V v_n = maximum({V(2), V(std::ceil(((v_Rm / v_pitch)).number()))});
            V v_inward = v_cutBit({v_env, V(31)});
            V v_rs = list({});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_o = (v_inward ? (V(1) - (v_k / (v_n - V(1)))) : (v_k / (v_n - V(1))));
                V v_keep = (V(1) - v_ioC({v_win({v_p, v_o, V(0.55)})}));
                if(V(v_keep < V(0.01))){
                    continue;
                }
                V v_rm = ((v_k + V(0.5)) * v_pitch);
                V v_hw = (((v_pitch / V(2)) * v_keep) + (V(v_keep > V(0.995)) ? V(0.4) : V(0)));
                v_rs.invoke(L"push"_k, {maximum({V(0), (v_rm - v_hw)}), (v_rm + v_hw)});
            }
            if(V(!v_rs[L"length"_k])){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args84) mutable -> V {
                V v_ctx = args84[0];
                for(V v_j = V(0); V(v_j < v_rs[L"length"_k]); (v_j += V(2))){
                    verifyBudget();
                    v_ctx.invoke(L"moveTo"_k, {(v_bb[L"cx"_k] + v_rs[(v_j + V(1))]), v_bb[L"cy"_k]});
                    v_ctx.invoke(L"arc"_k, {v_bb[L"cx"_k], v_bb[L"cy"_k], v_rs[(v_j + V(1))], V(0), v_TAU, V(false)});
                    if(V(v_rs[v_j] > V(0.3))){
                        v_ctx.invoke(L"moveTo"_k, {(v_bb[L"cx"_k] + v_rs[v_j]), v_bb[L"cy"_k]});
                        v_ctx.invoke(L"arc"_k, {v_bb[L"cx"_k], v_bb[L"cy"_k], v_rs[v_j], V(0), v_TAU, V(true)});
                    }
                }
                return {};
            }));
            return {};
        })}
    }));
    V v_SPIRAL = cache();
    bindFormula(v_spiralOrder, [=](Arguments args85) mutable -> V {
        V v_nx = args85[0];
        V v_ny = args85[1];
        V v_key = ((v_nx + L"x"_v) + v_ny);
        V v_o = v_SPIRAL.invoke(L"get"_k, {v_key});
        if(v_o){
            return v_o;
        }
        (v_o = array((v_nx * v_ny)));
        V v_x0 = V(0);
        V v_y0 = V(0);
        V v_x1 = (v_nx - V(1));
        V v_y1 = (v_ny - V(1));
        V v_k = V(0);
        while(([&](V t)->V{return bool(t) ? V(v_y0 <= v_y1) : t;})(V(v_x0 <= v_x1))){
            verifyBudget();
            for(V v_x = v_x0; V(v_x <= v_x1); (v_x++)){
                verifyBudget();
                (v_o.at(((v_y0 * v_nx) + v_x)) = (v_k++));
            }
            for(V v_y = (v_y0 + V(1)); V(v_y <= v_y1); (v_y++)){
                verifyBudget();
                (v_o.at(((v_y * v_nx) + v_x1)) = (v_k++));
            }
            if(V(v_y1 > v_y0)){
                for(V v_x = (v_x1 - V(1)); V(v_x >= v_x0); (v_x--)){
                    verifyBudget();
                    (v_o.at(((v_y1 * v_nx) + v_x)) = (v_k++));
                }
            }
            if(V(v_x1 > v_x0)){
                for(V v_y = (v_y1 - V(1)); V(v_y > v_y0); (v_y--)){
                    verifyBudget();
                    (v_o.at(((v_y * v_nx) + v_x0)) = (v_k++));
                }
            }
            (v_x0++);
            (v_y0++);
            (v_x1--);
            (v_y1--);
        }
        if(V(v_SPIRAL[L"size"_k] > V(200))){
            v_SPIRAL.invoke(L"clear"_k);
        }
        v_SPIRAL.invoke(L"set"_k, {v_key, v_o});
        return v_o;
    });
    (v_X.at(L"xiSpiralTiles"_k) = record({
        {L"name"_k, L"渦巻きタイル"_v},
        {L"en"_k, L"Spiral Tiles"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args86) mutable -> V {
            V v_dur = args86[0];
            return v_clamp({(v_dur * V(0.45)), V(0.36), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args87) mutable -> V {
            V v_env = args87[0];
            V v_it = args87[1];
            V v_p = args87[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.15))});
            V v_v = v_F[L"v"_k];
            V v_ny = v_clamp({round((v_F[L"cr"_k] / (v_sz * V(0.5)))), V(2), V(6)});
            V v_cell = (v_F[L"cr"_k] / v_ny);
            V v_nx = maximum({V(1), V(std::ceil((((v_F[L"len"_k] / v_cell) - V(0.01))).number()))});
            if(V((v_nx * v_ny) > V(132))){
                (v_nx = V(std::floor(((V(132) / v_ny)).number())));
            }
            V v_cw = (v_F[L"len"_k] / v_nx);
            V v_N = (v_nx * v_ny);
            V v_ord = v_spiralOrder({v_nx, v_ny});
            V v_rc = list({});
            for(V v_y = V(0); V(v_y < v_ny); (v_y++)){
                verifyBudget();
                for(V v_x = V(0); V(v_x < v_nx); (v_x++)){
                    verifyBudget();
                    V v_keep = (V(1) - v_ioC({v_win({v_p, (V(v_N > V(1)) ? (v_ord[((v_y * v_nx) + v_x)] / (v_N - V(1))) : V(0)), V(0.62)})}));
                    if(V(v_keep < V(0.015))){
                        continue;
                    }
                    V v_a = (v_F[L"a0"_k] + (v_x * v_cw));
                    V v_b = (v_F[L"b0"_k] + (v_y * v_cell));
                    V v_e = (V(v_keep > V(0.995)) ? V(0.4) : V(0));
                    if(((v_x + v_y) & V(1))){
                        v_rc.invoke(L"push"_k, {(v_a + ((v_cw * (V(1) - v_keep)) / V(2))), v_b, ((v_a + ((v_cw * (V(1) + v_keep)) / V(2))) + v_e), ((v_b + v_cell) + v_e)});
                    }else{
                        v_rc.invoke(L"push"_k, {v_a, (v_b + ((v_cell * (V(1) - v_keep)) / V(2))), ((v_a + v_cw) + v_e), ((v_b + ((v_cell * (V(1) + v_keep)) / V(2))) + v_e)});
                    }
                }
            }
            if(V(!v_rc[L"length"_k])){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args88) mutable -> V {
                V v_ctx = args88[0];
                for(V v_j = V(0); V(v_j < v_rc[L"length"_k]); (v_j += V(4))){
                    verifyBudget();
                    v_rAB({v_ctx, v_v, v_rc[v_j], v_rc[(v_j + V(1))], v_rc[(v_j + V(2))], v_rc[(v_j + V(3))]});
                }
                return {};
            }));
            return {};
        })}
    }));
    (v_X.at(L"xiEyelid"_k) = record({
        {L"name"_k, L"まぶたを閉じる"_v},
        {L"en"_k, L"Eyelid"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args89) mutable -> V {
            V v_dur = args89[0];
            return v_clamp({(v_dur * V(0.45)), V(0.38), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V v_it = args90[1];
            V v_p = args90[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.25))});
            V v_v = v_F[L"v"_k];
            V v_L = ((v_F[L"len"_k] * V(0.5)) + (v_sz * V(0.9)));
            V v_xc = (v_F[L"len"_k] / V(2));
            V v_yc = (v_F[L"cr"_k] / V(2));
            V v_yy = formula([=](Arguments args91) mutable -> V {
                V v_x = args91[0];
                V v_h = args91[1];
                V v_R = (((v_L * v_L) + (v_h * v_h)) / (V(2) * v_h));
                return (V(std::sqrt((maximum({V(0), ((v_R * v_R) - (v_x * v_x))})).number())) - (v_R - v_h));
            });
            V v_h0 = ((v_F[L"cr"_k] * V(0.9)) + (v_sz * V(0.3)));
            for(V v_k = V(0); ([&](V t)->V{return bool(t) ? V(v_yy({v_xc, v_h0}) < v_yc) : t;})(V(v_k < V(8))); (v_k++)){
                verifyBudget();
                (v_h0 *= V(1.3));
            }
            V v_hA = (v_yc * V(0.5));
            V v_hB = (v_yc * V(0.92));
            V v_h;
            if(V(v_p < V(0.3))){
                (v_h = v_lerp({v_h0, v_hA, v_ioC({(v_p / V(0.3))})}));
            }else{
                if(V(v_p < V(0.46))){
                    (v_h = v_lerp({v_hA, v_hB, v_ioC({v_seg({v_p, V(0.3), V(0.46)})})}));
                }else{
                    (v_h = (v_hB * (V(1) - v_ioC({v_seg({v_p, V(0.46), V(0.8)})}))));
                }
            }
            V v_K = V(22);
            V v_up = list({});
            V v_dn = list({});
            V v_shut = v_ioC({v_seg({v_p, V(0.8), V(1)})});
            V v_acc = v_hot({v_env, v_it});
            V v_lw = maximum({V(2), (v_sz * V(0.028))});
            V v_a = (v_al({v_it}) * v_seg({v_p, V(0.02), V(0.14)}));
            if(V(v_h < V(0.6))){
                (v_it.at(L"alpha"_k) = V(0));
                V v_e = (v_L * (V(1) - v_shut));
                if(V(v_e > V(1))){
                    v_chainPost({v_it, formula([=](Arguments args92) mutable -> V {
                        V v_env2 = args92[0];
                        return v_env2.invoke(L"line"_k, {list({v_PT({v_v, (v_F[L"ac"_k] - v_e), v_F[L"bc"_k]}), v_PT({v_v, (v_F[L"ac"_k] + v_e), v_F[L"bc"_k]})}), v_acc, v_lw, v_a, V(false)});
                    })});
                }
                return V{};
            }
            for(V v_i = V(0); V(v_i <= v_K); (v_i++)){
                verifyBudget();
                V v_x = (v_L * (((v_i / v_K) * V(2)) - V(1)));
                V v_y = v_yy({v_x, v_h});
                v_up.invoke(L"push"_k, {v_PT({v_v, (v_F[L"ac"_k] + v_x), (v_F[L"bc"_k] - v_y)})});
                v_dn.invoke(L"push"_k, {v_PT({v_v, (v_F[L"ac"_k] + v_x), (v_F[L"bc"_k] + v_y)})});
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args93) mutable -> V {
                V v_ctx = args93[0];
                v_ctx.invoke(L"moveTo"_k, {v_up[V(0)][V(0)], v_up[V(0)][V(1)]});
                for(V v_i = V(1); V(v_i <= v_K); (v_i++)){
                    verifyBudget();
                    v_ctx.invoke(L"lineTo"_k, {v_up[v_i][V(0)], v_up[v_i][V(1)]});
                }
                for(V v_i = (v_K - V(1)); V(v_i >= V(0)); (v_i--)){
                    verifyBudget();
                    v_ctx.invoke(L"lineTo"_k, {v_dn[v_i][V(0)], v_dn[v_i][V(1)]});
                }
                v_ctx.invoke(L"closePath"_k);
                return {};
            }));
            if(V(v_a > V(0.01))){
                v_chainPost({v_it, formula([=](Arguments args94) mutable -> V {
                    V v_env2 = args94[0];
                    v_env2.invoke(L"line"_k, {v_up, v_acc, v_lw, v_a, V(false)});
                    v_env2.invoke(L"line"_k, {v_dn, v_acc, v_lw, v_a, V(false)});
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xiPicket"_k) = record({
        {L"name"_k, L"格子が通る"_v},
        {L"en"_k, L"Picket Pass"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args95) mutable -> V {
            V v_dur = args95[0];
            return v_clamp({(v_dur * V(0.4)), V(0.3), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args96) mutable -> V {
            V v_env = args96[0];
            V v_it = args96[1];
            V v_p = args96[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.3))});
            V v_v = v_F[L"v"_k];
            V v_pitch = maximum({(v_sz * V(0.3)), (v_F[L"len"_k] / V(48))});
            V v_open = ((v_pitch * v_lerp({V(1), V(0.42), v_ioC({v_seg({v_p, V(0), V(0.34)})})})) * (V(1) - v_iQ({v_seg({v_p, V(0.36), V(0.96)})})));
            if(V(v_open < V(0.3))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_off = ((((v_cutBit({v_env, V(41)}) ? V(1) : (-V(1))) * v_pitch) * V(3.2)) * v_E[L"inOutSine"_k]({v_p}));
            V v_e = (V(v_open > (v_pitch * V(0.995))) ? V(0.5) : V(0));
            V v_s = ((v_F[L"a0"_k] - (v_pitch * V(5))) + v_off);
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args97) mutable -> V {
                V v_ctx = args97[0];
                for(V v_a = v_s; V(v_a < (v_F[L"a1"_k] + v_pitch)); (v_a += v_pitch)){
                    verifyBudget();
                    v_rAB({v_ctx, v_v, (v_a + ((v_pitch - v_open) / V(2))), (v_F[L"b0"_k] - v_BIG), ((v_a + ((v_pitch + v_open) / V(2))) + v_e), (v_F[L"b1"_k] + v_BIG)});
                }
                return {};
            }));
            return {};
        })}
    }));
    (v_X.at(L"xiFields"_k) = record({
        {L"name"_k, L"インターレース"_v},
        {L"en"_k, L"Field Split"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"slice"_v},
        {L"outDur"_k, formula([=](Arguments args98) mutable -> V {
            V v_dur = args98[0];
            return v_clamp({(v_dur * V(0.4)), V(0.3), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args99) mutable -> V {
            V v_env = args99[0];
            V v_it = args99[1];
            V v_p = args99[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.3))});
            V v_v = v_F[L"v"_k];
            V v_pitch = maximum({V(2.5), (v_sz * V(0.055))});
            if(V((v_F[L"cr"_k] / v_pitch) > V(90))){
                (v_pitch = (v_F[L"cr"_k] / V(90)));
            }
            V v_n = V(std::ceil(((v_F[L"cr"_k] / v_pitch)).number()));
            V v_far = ((v_v ? v_env[L"H"_k] : v_env[L"W"_k]) + v_F[L"len"_k]);
            V v_dB = (((v_sz * V(0.11)) * v_oC({v_seg({v_p, V(0), V(0.14)})})) + (v_far * v_iC({v_seg({v_p, V(0.34), V(0.9)})})));
            V v_dA = ((((-v_sz) * V(0.11)) * v_oC({v_seg({v_p, V(0.2), V(0.34)})})) - (v_far * v_iC({v_seg({v_p, V(0.42), V(0.98)})})));
            V v_rows = formula([=](Arguments args100) mutable -> V {
                V v_par = args100[0];
                return formula([=](Arguments args101) mutable -> V {
                    V v_ctx = args101[0];
                    for(V v_j = v_par; V(v_j < v_n); (v_j += V(2))){
                        verifyBudget();
                        v_rAB({v_ctx, v_v, (-v_BIG), (v_F[L"b0"_k] + (v_j * v_pitch)), (v_BIG * V(2)), (v_F[L"b0"_k] + ((v_j + V(1)) * v_pitch))});
                    }
                    if(V(!v_par)){
                        v_rAB({v_ctx, v_v, (-v_BIG), (v_F[L"b0"_k] - v_BIG), (v_BIG * V(2)), v_F[L"b0"_k]});
                        v_rAB({v_ctx, v_v, (-v_BIG), (v_F[L"b0"_k] + (v_n * v_pitch)), (v_BIG * V(2)), (v_F[L"b1"_k] + v_BIG)});
                    }
                    return {};
                });
            });
            if(v_v){
                (v_it.at(L"y"_k) += v_dA);
            }else{
                (v_it.at(L"x"_k) += v_dA);
            }
            (v_it.at(L"clipFn"_k) = v_rows({V(0)}));
            v_chainPost({v_it, formula([=](Arguments args102) mutable -> V {
                V v_env2 = args102[0];
                V v_it2 = args102[1];
                return v_copyDraw({v_env2, v_it2, (v_v ? record({{L"y"_k, ((v_it2[L"y"_k] - v_dA) + v_dB)}}) : record({{L"x"_k, ((v_it2[L"x"_k] - v_dA) + v_dB)}})), v_rows({V(1)})});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiDrawers"_k) = record({
        {L"name"_k, L"引き出し"_v},
        {L"en"_k, L"Drawers"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slice"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, formula([=](Arguments args103) mutable -> V {
            V v_dur = args103[0];
            return v_clamp({(v_dur * V(0.42)), V(0.34), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args104) mutable -> V {
            V v_env = args104[0];
            V v_it = args104[1];
            V v_p = args104[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.2))});
            V v_n = v_clamp({round((v_F[L"cr"_k] / (v_sz * V(0.28)))), V(4), V(9)});
            V v_h = (v_F[L"cr"_k] / v_n);
            V v_far = ((v_F[L"v"_k] ? v_env[L"H"_k] : v_env[L"W"_k]) + v_F[L"len"_k]);
            V v_d = V(0.44);
            V v_st = ((V(1) - v_d) / (v_n - V(1)));
            V v_s0 = (v_cutBit({v_env, V(45)}) ? V(1) : (-V(1)));
            V v_rows = list({});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_q = v_seg({v_p, (v_k * v_st), ((v_k * v_st) + v_d)});
                v_rows.invoke(L"push"_k, {list({(v_F[L"b0"_k] + (v_k * v_h)), ((v_F[L"b0"_k] + ((v_k + V(1)) * v_h)) + (V(v_k < (v_n - V(1))) ? V(0.6) : V(0))), ((((v_k % V(2)) ? V(1) : (-V(1))) * v_s0) * (((v_sz * V(0.24)) * v_oC({v_seg({v_q, V(0), V(0.24)})})) + (v_far * v_iC({v_seg({v_q, V(0.44), V(1)})}))))})});
            }
            v_setRows({v_it, v_F, v_rows});
            return {};
        })}
    }));
    (v_X.at(L"xiCounterScroll"_k) = record({
        {L"name"_k, L"行違い送り"_v},
        {L"en"_k, L"Counter Scroll"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"slice"_v},
        {L"outDur"_k, formula([=](Arguments args105) mutable -> V {
            V v_dur = args105[0];
            return v_clamp({(v_dur * V(0.4)), V(0.3), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args106) mutable -> V {
            V v_env = args106[0];
            V v_it = args106[1];
            V v_p = args106[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.25))});
            V v_v = v_F[L"v"_k];
            V v_n = v_clamp({round((v_F[L"cr"_k] / (v_sz * V(0.55)))), V(2), V(8)});
            V v_h = (v_F[L"cr"_k] / v_n);
            V v_dist = (v_F[L"len"_k] + V(2));
            V v_s0 = (v_cutBit({v_env, V(51)}) ? V(1) : (-V(1)));
            V v_rows = list({});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                v_rows.invoke(L"push"_k, {list({(v_F[L"b0"_k] + (v_k * v_h)), ((v_F[L"b0"_k] + ((v_k + V(1)) * v_h)) + (V(v_k < (v_n - V(1))) ? V(0.6) : V(0))), (((((v_k % V(2)) ? V(1) : (-V(1))) * v_s0) * v_dist) * v_ioC({v_win({v_seg({v_p, V(0.06), V(0.96)}), (v_k / (v_n - V(1))), V(0.3)})}))})});
            }
            v_setRows({v_it, v_F, v_rows});
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args107) mutable -> V {
                V v_ctx = args107[0];
                return v_rAB({v_ctx, v_v, v_F[L"a0"_k], (v_F[L"b0"_k] - v_BIG), v_F[L"a1"_k], (v_F[L"b1"_k] + v_BIG)});
            }));
            V v_th = v_barW({v_it});
            V v_acc = v_hot({v_env, v_it});
            V v_a = v_al({v_it});
            V v_hh = ((((v_F[L"cr"_k] / V(2)) - (v_sz * V(0.1))) * v_oC({v_seg({v_p, V(0), V(0.12)})})) * (V(1) - v_iC({v_seg({v_p, V(0.86), V(1)})})));
            v_chainPost({v_it, formula([=](Arguments args108) mutable -> V {
                V v_env2 = args108[0];
                v_eAB({v_env2, v_v, (v_F[L"a0"_k] - v_th), (v_F[L"bc"_k] - v_hh), v_F[L"a0"_k], (v_F[L"bc"_k] + v_hh), v_acc, v_a});
                v_eAB({v_env2, v_v, v_F[L"a1"_k], (v_F[L"bc"_k] - v_hh), (v_F[L"a1"_k] + v_th), (v_F[L"bc"_k] + v_hh), v_acc, v_a});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiPistons"_k) = record({
        {L"name"_k, L"ピストン抜け"_v},
        {L"en"_k, L"Pistons"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slice"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, formula([=](Arguments args109) mutable -> V {
            V v_dur = args109[0];
            return v_clamp({(v_dur * V(0.42)), V(0.34), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args110) mutable -> V {
            V v_env = args110[0];
            V v_it = args110[1];
            V v_p = args110[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.25))});
            V v_v = v_F[L"v"_k];
            V v_n = v_clamp({round((v_F[L"len"_k] / (v_sz * V(0.5)))), V(3), V(14)});
            V v_w = (v_F[L"len"_k] / v_n);
            V v_dist = (v_F[L"cr"_k] + V(2));
            V v_cols = list({});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_q = v_win({v_seg({v_p, V(0.05), V(0.95)}), (v_k / (v_n - V(1))), V(0.52)});
                V v_dir = ((v_k % V(2)) ? V(1) : (-V(1)));
                v_cols.invoke(L"push"_k, {list({(v_F[L"a0"_k] + (v_k * v_w)), ((v_F[L"a0"_k] + ((v_k + V(1)) * v_w)) + (V(v_k < (v_n - V(1))) ? V(0.6) : V(0))), (v_dir * ((((-v_sz) * V(0.09)) * V(std::sin(((v_PI * v_seg({v_q, V(0), V(0.32)}))).number()))) + (v_dist * v_iC({v_seg({v_q, V(0.26), V(1)})}))))})});
            }
            v_setCols({v_it, v_F, v_cols});
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args111) mutable -> V {
                V v_ctx = args111[0];
                return v_rAB({v_ctx, v_v, (v_F[L"a0"_k] - v_BIG), v_F[L"b0"_k], (v_F[L"a1"_k] + v_BIG), v_F[L"b1"_k]});
            }));
            V v_th = (v_barW({v_it}) * V(0.7));
            V v_acc = v_hot({v_env, v_it});
            V v_a = v_al({v_it});
            V v_hl = (((v_F[L"len"_k] / V(2)) * v_oC({v_seg({v_p, V(0), V(0.12)})})) * (V(1) - v_iC({v_seg({v_p, V(0.88), V(1)})})));
            v_chainPost({v_it, formula([=](Arguments args112) mutable -> V {
                V v_env2 = args112[0];
                v_eAB({v_env2, v_v, (v_F[L"ac"_k] - v_hl), (v_F[L"b0"_k] - v_th), (v_F[L"ac"_k] + v_hl), v_F[L"b0"_k], v_acc, v_a});
                v_eAB({v_env2, v_v, (v_F[L"ac"_k] - v_hl), v_F[L"b1"_k], (v_F[L"ac"_k] + v_hl), (v_F[L"b1"_k] + v_th), v_acc, v_a});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiSliceWave"_k) = record({
        {L"name"_k, L"スライスの波"_v},
        {L"en"_k, L"Slice Wave"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"slice"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args113) mutable -> V {
            V v_dur = args113[0];
            return v_clamp({(v_dur * V(0.42)), V(0.34), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V v_it = args114[1];
            V v_p = args114[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.3))});
            V v_n = v_clamp({round((v_F[L"len"_k] / (v_sz * V(0.4)))), V(4), V(12)});
            V v_w = (v_F[L"len"_k] / v_n);
            V v_far = ((v_F[L"b1"_k] + (v_sz * V(0.6))) + ((v_F[L"v"_k] ? v_env[L"W"_k] : v_env[L"H"_k]) * V(0.08)));
            V v_c = v_lerp({(-V(0.2)), V(1.2), v_seg({v_p, V(0), V(0.42)})});
            V v_cols = list({});
            V v_rev = v_cutBit({v_env, V(55)});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_o = (((v_rev ? ((v_n - V(1)) - v_k) : v_k) + V(0.5)) / v_n);
                V v_hop = maximum({V(0), (V(1) - V(std::pow((((v_o - v_c) / V(0.2))).number(), (V(2)).number())))});
                v_cols.invoke(L"push"_k, {list({(v_F[L"a0"_k] + (v_k * v_w)), ((v_F[L"a0"_k] + ((v_k + V(1)) * v_w)) + (V(v_k < (v_n - V(1))) ? V(0.6) : V(0))), ((((-v_sz) * V(0.2)) * v_hop) - (v_far * v_iQ({v_win({v_seg({v_p, V(0.3), V(0.98)}), v_o, V(0.5)})})))})});
            }
            v_setCols({v_it, v_F, v_cols});
            return {};
        })}
    }));
    (v_X.at(L"xiPlateCarry"_k) = record({
        {L"name"_k, L"板で持ち去る"_v},
        {L"en"_k, L"Plate Carry"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args115) mutable -> V {
            V v_dur = args115[0];
            return v_clamp({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args116) mutable -> V {
            V v_env = args116[0];
            V v_it = args116[1];
            V v_p = args116[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.16))});
            V v_v = v_F[L"v"_k];
            V v_col = v_plateCol({v_env, v_it});
            V v_a = v_al({v_it});
            V v_qa = v_ioC({v_seg({v_p, V(0), V(0.34)})});
            V v_front = v_lerp({v_F[L"b0"_k], v_F[L"b1"_k], v_qa});
            V v_qc = v_seg({v_p, V(0.46), V(1)});
            V v_dir = (v_cutBit({v_env, V(61)}) ? V(1) : (-V(1)));
            V v_far = ((v_v ? v_env[L"H"_k] : v_env[L"W"_k]) + v_F[L"len"_k]);
            V v_slide = (((((v_dir * v_far) * v_qc) * v_qc) * ((V(2.4) * v_qc) - V(1.4))) * V(0.999));
            V v_rot = (((v_dir * V(9)) * v_DEG) * v_iQ({v_qc}));
            if(V(v_qa >= V(1))){
                (v_it.at(L"alpha"_k) = V(0));
            }else{
                (v_it.at(L"clipFn"_k) = formula([=](Arguments args117) mutable -> V {
                    V v_ctx = args117[0];
                    return v_rAB({v_ctx, v_v, (v_F[L"a0"_k] - v_BIG), v_front, (v_F[L"a1"_k] + v_BIG), (v_F[L"b1"_k] + v_BIG)});
                }));
            }
            V v_hl = (v_F[L"len"_k] / V(2));
            V v_hc = ((v_front - v_F[L"b0"_k]) / V(2));
            V v_cb = (v_F[L"b0"_k] + v_hc);
            if(V(v_hc > V(0.2))){
                v_chainPost({v_it, formula([=](Arguments args118) mutable -> V {
                    V v_env2 = args118[0];
                    V v_pts = list({list({(-v_hl), (-v_hc)}), list({v_hl, (-v_hc)}), list({v_hl, v_hc}), list({(-v_hl), v_hc})}).invoke(L"map"_k, {formula([&](Arguments args119) mutable -> V {
                        V item120 = args119[0];
                        V v_x = item120[0u];
                        V v_y = item120[1u];
                        V item121 = v_rot2({v_x, v_y, v_rot});
                        V v_rx = item121[0u];
                        V v_ry = item121[1u];
                        return v_PT({v_v, ((v_F[L"ac"_k] + v_slide) + v_rx), (v_cb + v_ry)});
                    })});
                    v_env2.invoke(L"poly"_k, {v_pts, v_col, v_a, V(false)});
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xiTwinPlates"_k) = record({
        {L"name"_k, L"二枚板で閉じる"_v},
        {L"en"_k, L"Twin Plates"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args122) mutable -> V {
            V v_dur = args122[0];
            return v_clamp({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args123) mutable -> V {
            V v_env = args123[0];
            V v_it = args123[1];
            V v_p = args123[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.16))});
            V v_v = v_F[L"v"_k];
            V v_col = v_hot({v_env, v_it});
            V v_a = v_al({v_it});
            V v_th = v_barW({v_it});
            V v_qa = v_oC({v_seg({v_p, V(0), V(0.36)})});
            V v_eL = v_lerp({v_F[L"a0"_k], v_F[L"ac"_k], v_qa});
            V v_eR = v_lerp({v_F[L"a1"_k], v_F[L"ac"_k], v_qa});
            if(V(v_qa >= V(1))){
                (v_it.at(L"alpha"_k) = V(0));
            }else{
                (v_it.at(L"clipFn"_k) = formula([=](Arguments args124) mutable -> V {
                    V v_ctx = args124[0];
                    return v_rAB({v_ctx, v_v, v_eL, (v_F[L"b0"_k] - v_BIG), v_eR, (v_F[L"b1"_k] + v_BIG)});
                }));
            }
            V v_qb = v_ioC({v_seg({v_p, V(0.46), V(0.76)})});
            V v_qc = v_iC({v_seg({v_p, V(0.76), V(1)})});
            v_chainPost({v_it, formula([=](Arguments args125) mutable -> V {
                V v_env2 = args125[0];
                v_eAB({v_env2, v_v, v_F[L"a0"_k], v_F[L"b0"_k], v_lerp({v_eL, v_F[L"a0"_k], v_qc}), v_lerp({v_F[L"b1"_k], (v_F[L"b0"_k] + v_th), v_qb}), v_col, v_a});
                v_eAB({v_env2, v_v, v_lerp({v_eR, v_F[L"a1"_k], v_qc}), v_lerp({v_F[L"b0"_k], (v_F[L"b1"_k] - v_th), v_qb}), v_F[L"a1"_k], v_F[L"b1"_k], v_col, v_a});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiRollShutter"_k) = record({
        {L"name"_k, L"シャッター"_v},
        {L"en"_k, L"Roll Shutter"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args126) mutable -> V {
            V v_dur = args126[0];
            return v_clamp({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args127) mutable -> V {
            V v_env = args127[0];
            V v_it = args127[1];
            V v_p = args127[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.16))});
            V v_v = v_F[L"v"_k];
            V v_col = v_hot({v_env, v_it});
            V v_a = v_al({v_it});
            V v_n = v_clamp({V(std::ceil(((v_F[L"cr"_k] / (v_sz * V(0.17)))).number())), V(3), V(40)});
            V v_pitch = (v_F[L"cr"_k] / v_n);
            V v_sh = (v_pitch * V(0.84));
            V v_qa = v_oC({v_seg({v_p, V(0), V(0.4)})});
            V v_front = (v_F[L"b0"_k] + (v_F[L"cr"_k] * v_qa));
            V v_p2 = v_seg({v_p, V(0.5), V(1)});
            if(V(v_qa >= V(1))){
                (v_it.at(L"alpha"_k) = V(0));
            }else{
                (v_it.at(L"clipFn"_k) = formula([=](Arguments args128) mutable -> V {
                    V v_ctx = args128[0];
                    return v_rAB({v_ctx, v_v, (v_F[L"a0"_k] - v_BIG), v_front, (v_F[L"a1"_k] + v_BIG), (v_F[L"b1"_k] + v_BIG)});
                }));
            }
            v_chainPost({v_it, formula([=](Arguments args129) mutable -> V {
                V v_env2 = args129[0];
                for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                    verifyBudget();
                    V v_t0 = (v_F[L"b0"_k] + (v_j * v_pitch));
                    if(V(v_t0 >= v_front)){
                        break;
                    }
                    V v_hh = (v_sh * (V(1) - v_ioC({v_win({v_p2, (v_j / (v_n - V(1))), V(0.5)})})));
                    V v_c = (v_t0 + (v_sh / V(2)));
                    v_eAB({v_env2, v_v, v_F[L"a0"_k], (v_c - (v_hh / V(2))), v_F[L"a1"_k], minimum({v_front, (v_c + (v_hh / V(2)))}), v_col, v_a});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiRedact"_k) = record({
        {L"name"_k, L"黒塗り"_v},
        {L"en"_k, L"Redacted"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args130) mutable -> V {
            V v_dur = args130[0];
            return v_clamp({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args131) mutable -> V {
            V v_env = args131[0];
            V v_it = args131[1];
            V v_p = args131[2];
            V v_lay = v_layOf({v_it});
            V v_sz = v_it[L"size"_k];
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_v = V(!V(!v_it[L"vertical"_k]));
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_lines = list({});
            V sourceentry132 = v_lay;
            for(V entry132 : sourceentry132.each()){
                verifyBudget();
                V v_g = entry132;
                if(v_isBlank({v_g[L"ch"_k]})){
                    continue;
                }
                ([&](V t)->V{return bool(t) ? t : (v_lines.at(v_g[L"li"_k]) = list({}));})(v_lines[v_g[L"li"_k]]).invoke(L"push"_k, {v_g});
            }
            V v_segs = list({});
            V v_segOf = record();
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args133) mutable -> V {
                V v_gs = args133[0];
                V v_li = args133[1];
                V v_n = v_gs[L"length"_k];
                V v_parts = (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(8)) ? V(2) : V(3)));
                V v_cuts = list({V(0)});
                for(V v_k = V(1); V(v_k < v_parts); (v_k++)){
                    verifyBudget();
                    v_cuts.invoke(L"push"_k, {v_clamp({round((((v_n * v_k) / v_parts) + ((root[L"rs"_k]({v_seed, v_li, v_k, V(81)}) * v_n) * V(0.12)))), (v_cuts[(v_cuts[L"length"_k] - V(1))] + V(1)), (v_n - V(1))})});
                }
                v_cuts.invoke(L"push"_k, {v_n});
                for(V v_k = V(0); V(v_k < (v_cuts[L"length"_k] - V(1))); (v_k++)){
                    verifyBudget();
                    if(V(v_cuts[(v_k + V(1))] <= v_cuts[v_k])){
                        continue;
                    }
                    V v_S = record({{L"a0"_k, V(1000000000)}, {L"a1"_k, (-V(1000000000))}, {L"b0"_k, V(1000000000)}, {L"b1"_k, (-V(1000000000))}, {L"o"_k, root[L"r"_k]({v_seed, v_li, v_k, V(82)})}, {L"idx"_k, v_segs[L"length"_k]}});
                    for(V v_i = v_cuts[v_k]; V(v_i < v_cuts[(v_k + V(1))]); (v_i++)){
                        verifyBudget();
                        V v_g = v_gs[v_i];
                        (v_segOf.at(v_g[L"i"_k]) = v_S[L"idx"_k]);
                        V v_ga = (v_v ? (v_g[L"y"_k] * v_sy) : (v_g[L"x"_k] * v_sx));
                        V v_ha = ((v_v ? (v_g[L"h"_k] * v_sy) : (v_g[L"w"_k] * v_sx)) / V(2));
                        V v_gb = (v_v ? (v_g[L"x"_k] * v_sx) : (v_g[L"y"_k] * v_sy));
                        V v_hb = ((v_sz * (v_v ? v_sx : v_sy)) / V(2));
                        (v_S.at(L"a0"_k) = minimum({v_S[L"a0"_k], (v_ga - v_ha)}));
                        (v_S.at(L"a1"_k) = maximum({v_S[L"a1"_k], (v_ga + v_ha)}));
                        (v_S.at(L"b0"_k) = minimum({v_S[L"b0"_k], (v_gb - v_hb)}));
                        (v_S.at(L"b1"_k) = maximum({v_S[L"b1"_k], (v_gb + v_hb)}));
                    }
                    V v_on = v_seg({v_p, (v_S[L"o"_k] * V(0.3)), ((v_S[L"o"_k] * V(0.3)) + V(0.1))});
                    V v_w = v_seg({v_p, (V(0.56) + (v_S[L"o"_k] * V(0.2))), (V(0.8) + (v_S[L"o"_k] * V(0.2)))});
                    (v_S.at(L"on"_k) = v_on);
                    (v_S.at(L"kb"_k) = (v_E[L"outExpo"_k]({v_on}) * v_lerp({V(1), V(0.07), v_ioC({v_seg({v_w, V(0), V(0.5)})})})));
                    (v_S.at(L"ka"_k) = (V(1) - v_iC({v_seg({v_w, V(0.4), V(1)})})));
                    v_segs.invoke(L"push"_k, {v_S});
                }
                return {};
            })});
            if(V(!v_segs[L"length"_k])){
                return V{};
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args134) mutable -> V {
                V v_i = args134[0];
                return (([&](V t)->V{return bool(t) ? V(v_segs[v_segOf[v_i]][L"on"_k] >= V(0.55)) : t;})(V((v_segOf[v_i]).present())) ? record({{L"hide"_k, V(true)}}) : V(nullptr));
            })});
            V v_col = v_inkOf({v_env, v_it});
            V v_a = v_al({v_it});
            V v_pa = (v_sz * V(0.07));
            V v_pb = (v_sz * V(0.03));
            v_chainPost({v_it, formula([=](Arguments args135) mutable -> V {
                V v_env2 = args135[0];
                V v_it2 = args135[1];
                return v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V sourceentry137 = v_segs;
                    for(V entry137 : sourceentry137.each()){
                        verifyBudget();
                        V v_S = entry137;
                        if(([&](V t)->V{return bool(t) ? t : V(v_S[L"ka"_k] <= V(0.002));})(V(v_S[L"kb"_k] <= V(0.002)))){
                            continue;
                        }
                        V v_bc = ((v_S[L"b0"_k] + v_S[L"b1"_k]) / V(2));
                        V v_hb = ((((v_S[L"b1"_k] - v_S[L"b0"_k]) / V(2)) + v_pb) * v_S[L"kb"_k]);
                        V v_a0 = (v_S[L"a0"_k] - v_pa);
                        V v_a1 = (v_a0 + (((v_S[L"a1"_k] - v_S[L"a0"_k]) + (v_pa * V(2))) * v_S[L"ka"_k]));
                        v_eAB({v_env2, v_v, v_a0, (v_bc - v_hb), v_a1, (v_bc + v_hb), v_col, v_a});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiInverseBand"_k) = record({
        {L"name"_k, L"反転帯"_v},
        {L"en"_k, L"Inverse Band"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, formula([=](Arguments args138) mutable -> V {
            V v_dur = args138[0];
            return v_clamp({(v_dur * V(0.42)), V(0.34), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args139) mutable -> V {
            V v_env = args139[0];
            V v_it = args139[1];
            V v_p = args139[2];
            V v_sz = v_it[L"size"_k];
            V v_F = v_frame({v_it, (v_sz * V(0.14))});
            V v_v = v_F[L"v"_k];
            V v_col = v_inkOf({v_env, v_it});
            V v_inv = v_env[L"sc"_k][L"bg"_k];
            V v_a = v_al({v_it});
            V v_q1 = v_E[L"outExpo"_k]({v_seg({v_p, V(0), V(0.26)})});
            V v_q2 = v_ioC({v_seg({v_p, V(0.38), V(1)})});
            V v_a0 = v_lerp({v_F[L"a0"_k], v_F[L"ac"_k], v_q2});
            V v_a1 = v_lerp({v_F[L"a1"_k], v_F[L"ac"_k], v_q2});
            V v_hb = ((v_F[L"cr"_k] / V(2)) * v_q1);
            V v_b0 = (v_F[L"bc"_k] - v_hb);
            V v_b1 = (v_F[L"bc"_k] + v_hb);
            if(V(v_seg({v_p, V(0), V(0.26)}) >= V(1))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            if(([&](V t)->V{return bool(t) ? t : V(v_hb < V(0.2));})(V((v_a1 - v_a0) < V(0.4)))){
                return V{};
            }
            v_chainPost({v_it, formula([=](Arguments args140) mutable -> V {
                V v_env2 = args140[0];
                V v_it2 = args140[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_eAB({v_env2, v_v, v_a0, v_b0, v_a1, v_b1, v_col, v_a});
                v_copyDraw({v_env2, v_it2, record({{L"color"_k, v_inv}, {L"strokeColor"_k, v_inv}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"blend"_k, V(nullptr)}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}}), formula([=](Arguments args141) mutable -> V {
                    V v_ctx = args141[0];
                    return v_rAB({v_ctx, v_v, v_a0, v_b0, v_a1, v_b1});
                })});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiFillDrop"_k) = record({
        {L"name"_k, L"塗りが落ちる"_v},
        {L"en"_k, L"Fill Drops Out"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args142) mutable -> V {
            V v_dur = args142[0];
            return v_clamp({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args143) mutable -> V {
            V v_env = args143[0];
            V v_it = args143[1];
            V v_p = args143[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_ud = v_seg({v_p, V(0.38), V(0.97)});
            V v_fade = (V(1) - root[L"smooth"_k]({V(0.92), V(1), v_p}));
            if(V(v_it[L"fill"_k] == V(false))){
                (v_it.at(L"dash"_k) = maximum({V(0.002), (V(1) - v_E[L"inOutSine"_k]({v_p}))}));
                (v_it.at(L"alpha"_k) = (v_a * v_fade));
                return V{};
            }
            V v_bb = v_dBox({v_it, (v_sz * V(0.12))});
            V v_q = v_seg({v_p, V(0), V(0.56)});
            V v_drop = ((v_bb[L"h"_k] + (v_sz * V(0.3))) * ((v_iQ({v_q}) * V(1.02)) - (V(0.02) * V(std::sin(((v_PI * v_seg({v_q, V(0), V(0.3)}))).number())))));
            V v_o = v_toOutline({v_it, ((v_sz * V(0.022)) * minimum({V(1), (v_p * V(10))}))});
            if(V(v_ud > V(0))){
                (v_it.at(L"dash"_k) = maximum({V(0.002), (V(1) - v_E[L"inOutSine"_k]({v_ud}))}));
            }
            (v_it.at(L"alpha"_k) = (v_a * v_fade));
            V v_acc = v_hot({v_env, v_it});
            V v_th = maximum({V(2), (v_sz * V(0.03))});
            V v_la = ((v_a * v_seg({v_p, V(0.02), V(0.12)})) * (V(1) - v_seg({v_p, V(0.5), V(0.62)})));
            v_chainPost({v_it, formula([=](Arguments args144) mutable -> V {
                V v_env2 = args144[0];
                V v_it2 = args144[1];
                if(V(v_q < V(1))){
                    v_copyDraw({v_env2, v_it2, assign({record(), v_o, record({{L"y"_k, (v_it2[L"y"_k] + v_drop)}, {L"dash"_k, V(nullptr)}})}), formula([=](Arguments args145) mutable -> V {
                        V v_ctx = args145[0];
                        return v_ctx.invoke(L"rect"_k, {(-v_BIG), (-v_BIG), (v_BIG * V(3)), (v_BIG + v_bb[L"y1"_k])});
                    })});
                }
                if(V(v_la > V(0.01))){
                    v_env2.invoke(L"rect"_k, {v_bb[L"x0"_k], v_bb[L"y1"_k], v_bb[L"w"_k], v_th, v_acc, v_la, V(false)});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"xiDotted"_k) = record({
        {L"name"_k, L"点線にほどける"_v},
        {L"en"_k, L"Into Dashes"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args146) mutable -> V {
            V v_dur = args146[0];
            return v_clamp({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args147) mutable -> V {
            V v_env = args147[0];
            V v_it = args147[1];
            V v_p = args147[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_F = v_frame({v_it, (v_sz * V(0.3))});
            V v_v = v_F[L"v"_k];
            V v_had = V(v_it[L"fill"_k] != V(false));
            V v_o = v_toOutline({v_it, ((v_sz * V(0.024)) * minimum({V(1), (v_p * V(10))}))});
            V v_unit = maximum({V(5), (v_sz * V(0.1))});
            V v_on = (v_unit * (V(1) - v_ioC({v_seg({v_p, (v_had ? V(0.3) : V(0.05)), V(0.96)})})));
            if(V(v_on < (v_unit - V(0.01)))){
                (v_it.at(L"strokeDash"_k) = list({maximum({V(0.01), v_on}), ((v_unit - v_on) + V(0.01))}));
            }
            if(V(v_on < V(0.05))){
                (v_it.at(L"alpha"_k) = V(0));
            }else{
                (v_it.at(L"alpha"_k) = (v_a * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
            }
            if(V(!v_had)){
                return V{};
            }
            V v_e = v_ioC({v_seg({v_p, V(0), V(0.4)})});
            V v_rev = v_cutBit({v_env, V(65)});
            V v_x = (v_rev ? v_lerp({v_F[L"a1"_k], v_F[L"a0"_k], v_e}) : v_lerp({v_F[L"a0"_k], v_F[L"a1"_k], v_e}));
            if(V(v_e < V(1))){
                v_chainPost({v_it, formula([=](Arguments args148) mutable -> V {
                    V v_env2 = args148[0];
                    V v_it2 = args148[1];
                    return v_copyDraw({v_env2, v_it2, assign({record(), v_o}), formula([=](Arguments args149) mutable -> V {
                        V v_ctx = args149[0];
                        return (v_rev ? v_rAB({v_ctx, v_v, (v_F[L"a0"_k] - v_BIG), (v_F[L"b0"_k] - v_BIG), v_x, (v_F[L"b1"_k] + v_BIG)}) : v_rAB({v_ctx, v_v, v_x, (v_F[L"b0"_k] - v_BIG), (v_F[L"a1"_k] + v_BIG), (v_F[L"b1"_k] + v_BIG)}));
                    })});
                })});
            }
            return {};
        })}
    }));
    V sourceentry150 = keys(v_X);
    for(V entry150 : sourceentry150.each()){
        verifyBudget();
        V v_k = entry150;
        V v_f = v_X[v_k][L"apply"_k];
        (v_X[v_k].at(L"apply"_k) = formula([=](Arguments args151) mutable -> V {
            V v_env = args151[0];
            V v_it = args151[1];
            V v_p = args151[2];
            V v_ctx = args151[3];
            if(V(v_p >= V(0.998))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_N = v_cutN({v_env});
            if(([&](V t)->V{return bool(t) ? V(v_layOf({v_it})[L"N"_k] == V(1)) : t;})(V(v_N > V(1)))){
                (v_p = v_win({v_p, v_clamp({(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])) / (v_N - V(1)))}), V(0.4)}));
                if(V(v_p <= V(0))){
                    return V{};
                }
                if(V(v_p >= V(0.998))){
                    (v_it.at(L"alpha"_k) = V(0));
                    return V{};
                }
            }
            v_f({v_env, v_it, v_p, v_ctx});
            return {};
        }));
        root[L"register"_k]({L"exit"_v, v_k, v_X[v_k], v_P});
    }
}
}
