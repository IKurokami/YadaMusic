// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_entC
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_entC(V root){
    V v_bounce=deferred();
    V v_addPre=deferred();
    V v_addPost=deferred();
    V v_copyDraw=deferred();
    V v_box=deferred();
    V v_toLocal=deferred();
    V v_toDesign=deferred();
    V v_moveLocal=deferred();
    V v_rotateAbout=deferred();
    V v_scaleFrom=deferred();
    V v_sizeFrom=deferred();
    V v_dRange=deferred();
    V v_postLocal=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2entC"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_PI = V(3.141592653589793);
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"enter"_v, v_key, v_def, v_P});
    });
    V v_oCubic = formula([=](Arguments args2) mutable -> V {
        V v_x = args2[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(3)).number())));
    });
    V v_oQuart = formula([=](Arguments args3) mutable -> V {
        V v_x = args3[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(4)).number())));
    });
    V v_iCubic = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        (v_x = v_clamp({v_x}));
        return ((v_x * v_x) * v_x);
    });
    V v_ioCubic = formula([=](Arguments args5) mutable -> V {
        V v_x = args5[0];
        (v_x = v_clamp({v_x}));
        return (V(v_x < V(0.5)) ? (((V(4) * v_x) * v_x) * v_x) : (V(1) - (V(std::pow(((((-V(2)) * v_x) + V(2))).number(), (V(3)).number())) / V(2))));
    });
    V v_oBack = formula([=](Arguments args6) mutable -> V {
        V v_x = args6[0];
        V v_s = args6[1];
        return v_E[L"outBack"_k]({v_clamp({v_x}), v_s});
    });
    V v_sstep = formula([=](Arguments args7) mutable -> V {
        V v_a = args7[0];
        V v_b = args7[1];
        V v_x = args7[2];
        return root[L"smooth"_k]({v_a, v_b, v_x});
    });
    V v_spring = formula([=](Arguments args8) mutable -> V {
        V v_t = args8[0];
        V v_k = args8[1];
        V v_f = args8[2];
        (v_t = v_clamp({v_t}));
        return ((V(std::exp((((-v_k) * v_t)).number())) * V(std::cos((((v_f * v_PI) * v_t)).number()))) * (V(1) - ((v_t * v_t) * v_t)));
    });
    bindFormula(v_bounce, [=](Arguments args9) mutable -> V {
        V v_x = args9[0];
        (v_x = v_clamp({v_x}));
        V v_n1 = V(7.5625);
        V v_d1 = V(2.75);
        if(V(v_x < (V(1) / v_d1))){
            return ((v_n1 * v_x) * v_x);
        }
        if(V(v_x < (V(2) / v_d1))){
            return ([&]()->V{V before1101=([&]()->V{V before1101=(v_n1 * (v_x -= (V(1.5) / v_d1)));return before1101 * v_x;}());return before1101 + V(0.75);}());
        }
        if(V(v_x < (V(2.5) / v_d1))){
            return ([&]()->V{V before1162=([&]()->V{V before1162=(v_n1 * (v_x -= (V(2.25) / v_d1)));return before1162 * v_x;}());return before1162 + V(0.9375);}());
        }
        return ([&]()->V{V before1208=([&]()->V{V before1208=(v_n1 * (v_x -= (V(2.625) / v_d1)));return before1208 * v_x;}());return before1208 + V(0.984375);}());
    });
    V v_isHex = formula([=](Arguments args10) mutable -> V {
        V v_c = args10[0];
        return ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c[L"length"_k] == V(4));})(V(v_c[L"length"_k] == V(7))) : t;})(([&](V t)->V{return bool(t) ? V(v_c[V(0)] == L"#"_v) : t;})(V(kindOf(v_c) == L"string"_v)));
    });
    V v_colOf = formula([=](Arguments args11) mutable -> V {
        V v_it = args11[0];
        return (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : L"#ffffff"_v);
    });
    V v_pick = formula([=](Arguments args12) mutable -> V {
        V v_cs = argsList(args12, 0);
        return ([&](V t)->V{return bool(t) ? t : L"#ffffff"_v;})(v_cs.invoke(L"find"_k, {v_isHex}));
    });
    V v_dirOf = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        V v_salt = args13[1];
        return (V(root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_salt, V(5)}) < V(0.5)) ? (-V(1)) : V(1));
    });
    V v_glyphN = formula([=](Arguments args14) mutable -> V {
        V v_it = args14[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k])).invoke(L"replace"_k, {regex(L"\\s", L"g"), L""_v})})[L"length"_k];
    });
    V v_hotOf = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        V v_it = args15[1];
        return (V(v_it[L"color"_k] == v_env[L"sc"_k][L"accent"_k]) ? v_pick({v_env[L"sc"_k][L"accent2"_k], v_env[L"sc"_k][L"fg"_k]}) : v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]}));
    });
    V v_isPrimary = formula([=](Arguments args16) mutable -> V {
        V v_it = args16[0];
        return ([&](V t)->V{return bool(t) ? V(v_glyphN({v_it}) > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(v_it[L"fill"_k] != V(false)) : t;})(V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= V(0.85))));
    });
    V v_fade = formula([=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_k = args17[1];
        (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({v_k})));
        return {};
    });
    V v_shade = formula([=](Arguments args18) mutable -> V {
        V v_env = args18[0];
        V v_it = args18[1];
        V v_t = args18[2];
        if(v_isHex({v_it[L"color"_k]})){
            (v_it.at(L"color"_k) = root[L"mix"_k]({v_it[L"color"_k], v_pick({v_env[L"sc"_k][L"bg"_k]}), v_clamp({v_t})}));
        }
        return {};
    });
    V v_tint = formula([=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_c = args19[1];
        V v_t = args19[2];
        (v_t = v_clamp({v_t}));
        if(V(v_t <= V(0.002))){
            return V{};
        }
        if(v_isHex({v_it[L"color"_k]})){
            (v_it.at(L"color"_k) = root[L"mix"_k]({v_it[L"color"_k], v_c, v_t}));
        }
        if(v_isHex({v_it[L"strokeColor"_k]})){
            (v_it.at(L"strokeColor"_k) = root[L"mix"_k]({v_it[L"strokeColor"_k], v_c, v_t}));
        }
        return {};
    });
    bindFormula(v_addPre, [=](Arguments args20) mutable -> V {
        V v_it = args20[0];
        V v_fn = args20[1];
        V v_prev = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_prev ? formula([=](Arguments args21) mutable -> V {
            V v_env = args21[0];
            V v_x = args21[1];
            v_prev({v_env, v_x});
            v_fn({v_env, v_x});
            return {};
        }) : v_fn));
        return {};
    });
    bindFormula(v_addPost, [=](Arguments args22) mutable -> V {
        V v_it = args22[0];
        V v_fn = args22[1];
        V v_prev = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_prev ? formula([=](Arguments args23) mutable -> V {
            V v_env = args23[0];
            V v_x = args23[1];
            V v_bb = args23[2];
            v_prev({v_env, v_x, v_bb});
            v_fn({v_env, v_x, v_bb});
            return {};
        }) : v_fn));
        return {};
    });
    V v_STRIP = record({{L"pieceFn"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"clip"_k, V(nullptr)}, {L"clipY"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}});
    V v_FLAT = record({{L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}});
    bindFormula(v_copyDraw, [=](Arguments args24) mutable -> V {
        V v_env = args24[0];
        V v_x = args24[1];
        V v_extra = args24[2];
        V v_fns = ([&](V t)->V{return bool(t) ? t : list({});})(v_x[L"charFns"_k]);
        return root[L"drawItem"_k]({v_env, assign({record(), v_x, v_STRIP, record({{L"charFn"_k, (v_fns[L"length"_k] ? root[L"combineChar"_k]({v_fns}) : V(nullptr))}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)})});
    });
    bindFormula(v_box, [=](Arguments args25) mutable -> V {
        V v_it = args25[0];
        V v_m = root[L"measure"_k]({v_it});
        V v_x0 = (v_it[L"vertical"_k] ? ((-v_m[L"w"_k]) / V(2)) : (V(v_it[L"align"_k] == L"left"_v) ? V(0) : (V(v_it[L"align"_k] == L"right"_v) ? (-v_m[L"w"_k]) : ((-v_m[L"w"_k]) / V(2)))));
        V v_y0 = (([&](V t)->V{return bool(t) ? V(v_it[L"align"_k] == L"left"_v) : t;})(v_it[L"vertical"_k]) ? V(0) : ((-v_m[L"h"_k]) / V(2)));
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, (v_x0 + v_m[L"w"_k])}, {L"y1"_k, (v_y0 + v_m[L"h"_k])}, {L"w"_k, v_m[L"w"_k]}, {L"h"_k, v_m[L"h"_k]}, {L"cx"_k, (v_x0 + (v_m[L"w"_k] / V(2)))}, {L"cy"_k, (v_y0 + (v_m[L"h"_k] / V(2)))}});
    });
    bindFormula(v_toLocal, [=](Arguments args26) mutable -> V {
        V v_ctx = args26[0];
        V v_it = args26[1];
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        return {};
    });
    bindFormula(v_toDesign, [=](Arguments args27) mutable -> V {
        V v_it = args27[0];
        V v_lx = args27[1];
        V v_ly = args27[2];
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        return list({((v_it[L"x"_k] + (v_c * v_lx)) - (v_s * v_ly)), ((v_it[L"y"_k] + (v_s * v_lx)) + (v_c * v_ly))});
    });
    bindFormula(v_moveLocal, [=](Arguments args28) mutable -> V {
        V v_it = args28[0];
        V v_dx = args28[1];
        V v_dy = args28[2];
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        (v_it.at(L"x"_k) += ((v_c * v_dx) - (v_s * v_dy)));
        (v_it.at(L"y"_k) += ((v_s * v_dx) + (v_c * v_dy)));
        return {};
    });
    bindFormula(v_rotateAbout, [=](Arguments args29) mutable -> V {
        V v_it = args29[0];
        V v_ang = args29[1];
        V v_lx = args29[2];
        V v_ly = args29[3];
        if(V(!v_ang)){
            return V{};
        }
        V item30 = v_toDesign({v_it, v_lx, v_ly});
        V v_px = item30[0u];
        V v_py = item30[1u];
        (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_ang));
        V v_r = (v_it[L"rot"_k] * v_DEG);
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        (v_it.at(L"x"_k) = (v_px - ((v_c * v_lx) - (v_s * v_ly))));
        (v_it.at(L"y"_k) = (v_py - ((v_s * v_lx) + (v_c * v_ly))));
        return {};
    });
    bindFormula(v_scaleFrom, [=](Arguments args31) mutable -> V {
        V v_it = args31[0];
        V v_kx = args31[1];
        V v_ky = args31[2];
        V v_ax = args31[3];
        V v_ay = args31[4];
        (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * v_kx));
        (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_ky));
        (v_it.at(L"_m"_k) = V(nullptr));
        (v_it.at(L"_lay"_k) = V(nullptr));
        v_moveLocal({v_it, ((-v_ax) * (v_kx - V(1))), ((-v_ay) * (v_ky - V(1)))});
        return {};
    });
    bindFormula(v_sizeFrom, [=](Arguments args32) mutable -> V {
        V v_it = args32[0];
        V v_k = args32[1];
        V v_ax = args32[2];
        V v_ay = args32[3];
        if(V(v_k == V(1))){
            return V{};
        }
        (v_it.at(L"size"_k) *= v_k);
        (v_it.at(L"_m"_k) = V(nullptr));
        (v_it.at(L"_lay"_k) = V(nullptr));
        v_moveLocal({v_it, ((-v_ax) * (v_k - V(1))), ((-v_ay) * (v_k - V(1)))});
        return {};
    });
    bindFormula(v_dRange, [=](Arguments args33) mutable -> V {
        V v_it = args33[0];
        V v_b = args33[1];
        V v_x0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y0 = V(1000000000);
        V v_y1 = (-V(1000000000));
        V sourceentry34 = list({list({v_b[L"x0"_k], v_b[L"y0"_k]}), list({v_b[L"x1"_k], v_b[L"y0"_k]}), list({v_b[L"x0"_k], v_b[L"y1"_k]}), list({v_b[L"x1"_k], v_b[L"y1"_k]})});
        for(V entry34 : sourceentry34.each()){
            verifyBudget();
            V item35 = entry34;
            V v_u = item35[0u];
            V v_v = item35[1u];
            V item36 = v_toDesign({v_it, v_u, v_v});
            V v_X = item36[0u];
            V v_Y = item36[1u];
            (v_x0 = minimum({v_x0, v_X}));
            (v_x1 = maximum({v_x1, v_X}));
            (v_y0 = minimum({v_y0, v_Y}));
            (v_y1 = maximum({v_y1, v_Y}));
        }
        return record({{L"x0"_k, v_x0}, {L"x1"_k, v_x1}, {L"y0"_k, v_y0}, {L"y1"_k, v_y1}});
    });
    bindFormula(v_postLocal, [=](Arguments args37) mutable -> V {
        V v_it = args37[0];
        V v_fn = args37[1];
        v_addPost({v_it, formula([=](Arguments args38) mutable -> V {
            V v_env = args38[0];
            V v_x = args38[1];
            V v_A = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])});
            if(V(v_A <= V(0.01))){
                return V{};
            }
            V v_b = v_box({v_x});
            V v_ctx = v_env[L"ctx"_k];
            v_ctx.invoke(L"save"_k);
            v_toLocal({v_ctx, v_x});
            {OnExit cleanup39{[&](){
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }}; {
                v_fn({v_env, v_b, v_x, v_A});
            }}
            return {};
        })});
        return {};
    });
    v_reg({L"xgGate"_v, record({
        {L"name"_k, L"片開き戸"_v},
        {L"en"_k, L"Gate Swing"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"spin"_v},
        {L"inDur"_k, formula([=](Arguments args40) mutable -> V {
            V v_dur = args40[0];
            return v_clamp({(v_dur * V(0.45)), V(0.22), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args41) mutable -> V {
            V v_env = args41[0];
            V v_it = args41[1];
            V v_p = args41[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_b = v_box({v_it});
            V v_dir = v_dirOf({v_env, V(11)});
            V v_size = v_it[L"size"_k];
            V v_th = (V(88) * V(std::abs((v_spring({v_p, V(1.6), V(2.2)})).number())));
            V v_k = maximum({V(0.02), V(std::cos(((v_th * v_DEG)).number()))});
            if(v_vert){
                v_scaleFrom({v_it, V(1), v_k, v_b[L"cx"_k], (V(v_dir > V(0)) ? v_b[L"y0"_k] : v_b[L"y1"_k])});
            }else{
                v_scaleFrom({v_it, v_k, V(1), (V(v_dir > V(0)) ? v_b[L"x0"_k] : v_b[L"x1"_k]), v_b[L"cy"_k]});
            }
            V v_prim = v_isPrimary({v_it});
            v_fade({v_it, (v_p * V(8))});
            v_shade({v_env, v_it, ((V(1) - v_k) * V(0.5))});
            if(V(!v_prim)){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args42) mutable -> V {
                V v_env2 = args42[0];
                V v_bb = args42[1];
                V v_x = args42[2];
                V v_A = args42[3];
                V v_a = (v_A * (V(1) - v_sstep({V(0.55), V(0.95), v_p})));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_t = maximum({V(2), (v_size * V(0.035))});
                V v_m = (v_size * V(0.12));
                if(v_vert){
                    v_env2.invoke(L"rect"_k, {(v_bb[L"x0"_k] - v_m), ((V(v_dir > V(0)) ? v_bb[L"y0"_k] : v_bb[L"y1"_k]) - (V(v_dir > V(0)) ? (v_t + v_m) : (-v_m))), (v_bb[L"w"_k] + (v_m * V(2))), v_t, v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                }else{
                    v_env2.invoke(L"rect"_k, {((V(v_dir > V(0)) ? v_bb[L"x0"_k] : v_bb[L"x1"_k]) - (V(v_dir > V(0)) ? (v_t + v_m) : (-v_m))), (v_bb[L"y0"_k] - v_m), v_t, (v_bb[L"h"_k] + (v_m * V(2))), v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgSignSpin"_v, record({
        {L"name"_k, L"回転看板"_v},
        {L"en"_k, L"Sign Spin"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"spin"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args43) mutable -> V {
            V v_dur = args43[0];
            return v_clamp({(v_dur * V(0.45)), V(0.25), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args44) mutable -> V {
            V v_env = args44[0];
            V v_it = args44[1];
            V v_p = args44[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_b = v_box({v_it});
            V v_th = ((V(1) - v_oCubic({v_p})) * V(540));
            V v_c = V(std::cos(((v_th * v_DEG)).number()));
            V v_k = maximum({V(0.03), V(std::abs((v_c).number()))});
            if(v_vert){
                v_scaleFrom({v_it, V(1), v_k, v_b[L"cx"_k], v_b[L"cy"_k]});
            }else{
                v_scaleFrom({v_it, v_k, V(1), v_b[L"cx"_k], v_b[L"cy"_k]});
            }
            v_fade({v_it, (v_p * V(5))});
            if(V(v_c < V(0))){
                v_shade({v_env, v_it, V(0.55)});
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return (v_vert ? record({{L"sy"_k, (-V(1))}}) : record({{L"sx"_k, (-V(1))}}));
                })});
            }else{
                v_shade({v_env, v_it, ((V(1) - v_k) * V(0.35))});
            }
            return {};
        })}
    })});
    v_reg({L"xgNoseDive"_v, record({
        {L"name"_k, L"前のめり"_v},
        {L"en"_k, L"Nose Dive"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args46) mutable -> V {
            V v_dur = args46[0];
            return v_clamp({(v_dur * V(0.45)), V(0.25), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args47) mutable -> V {
            V v_env = args47[0];
            V v_it = args47[1];
            V v_p = args47[2];
            V v_dir = v_dirOf({v_env, V(13)});
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_D = (minimum({(v_env[L"W"_k] * V(0.45)), maximum({(v_size * V(3)), (v_b[L"w"_k] * V(0.6))})}) * (V(0.7) + (V(0.5) * v_env[L"fx"_k][L"motion"_k])));
            V v_e = v_oQuart({(v_p / V(0.5))});
            V v_t = ((v_p - V(0.26)) / V(0.74));
            V v_pitch = (V(v_t <= V(0)) ? V(0) : (V(v_t < V(0.28)) ? v_E[L"outCubic"_k]({(v_t / V(0.28))}) : (V(1) - v_bounce({((v_t - V(0.28)) / V(0.72))}))));
            V v_amp = v_clamp({((v_size * V(30)) / maximum({V(1), v_b[L"w"_k]})), V(5), V(15)});
            v_rotateAbout({v_it, ((v_dir * v_amp) * v_pitch), (V(v_dir > V(0)) ? v_b[L"x1"_k] : v_b[L"x0"_k]), v_b[L"y1"_k]});
            (v_it.at(L"x"_k) -= ((v_dir * v_D) * (V(1) - v_e)));
            if(V(v_e < V(0.98))){
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, ((((-v_dir) * v_size) * V(0.3)) * (V(1) - v_e))}, {L"dy"_k, V(0)}, {L"a"_k, (V(0.3) * (V(1) - v_e))}}));
            }
            v_fade({v_it, (v_p * V(7))});
            return {};
        })}
    })});
    v_reg({L"xgQuarterTurn"_v, record({
        {L"name"_k, L"四分回転"_v},
        {L"en"_k, L"Quarter Turn"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"spin"_v},
        {L"inDur"_k, formula([=](Arguments args48) mutable -> V {
            V v_dur = args48[0];
            return v_clamp({(v_dur * V(0.4)), V(0.18), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V v_it = args49[1];
            V v_p = args49[2];
            V v_dir = v_dirOf({v_env, V(15)});
            V v_b = v_box({v_it});
            v_rotateAbout({v_it, ((v_dir * V(90)) * (V(1) - v_oBack({v_p, V(1.5)}))), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_sizeFrom({v_it, v_lerp({V(0.5), V(1), v_oCubic({v_p})}), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_fade({v_it, (v_p * V(5))});
            return {};
        })}
    })});
    v_reg({L"xgCornerUnfurl"_v, record({
        {L"name"_k, L"角から展開"_v},
        {L"en"_k, L"Corner Unfurl"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"zoom"_v},
        {L"inDur"_k, formula([=](Arguments args50) mutable -> V {
            V v_dur = args50[0];
            return v_clamp({(v_dur * V(0.42)), V(0.2), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args51) mutable -> V {
            V v_env = args51[0];
            V v_it = args51[1];
            V v_p = args51[2];
            V v_b = v_box({v_it});
            V v_c = (root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(17)}) % V(4));
            V v_ax = ((v_c & V(1)) ? v_b[L"x1"_k] : v_b[L"x0"_k]);
            V v_ay = ((v_c & V(2)) ? v_b[L"y1"_k] : v_b[L"y0"_k]);
            V v_sgn = (((v_c & V(1)) ^ ((v_c >> V(1)) & V(1))) ? V(1) : (-V(1)));
            v_rotateAbout({v_it, ((v_sgn * V(40)) * v_spring({v_p, V(2.8), V(1.5)})), v_ax, v_ay});
            v_sizeFrom({v_it, maximum({V(0.04), v_oBack({v_p, V(1.3)})}), v_ax, v_ay});
            v_fade({v_it, (v_p * V(6))});
            return {};
        })}
    })});
    v_reg({L"xgWiper"_v, record({
        {L"name"_k, L"弧で滑走"_v},
        {L"en"_k, L"Arc Sweep"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"spin"_v},
        {L"inDur"_k, formula([=](Arguments args52) mutable -> V {
            V v_dur = args52[0];
            return v_clamp({(v_dur * V(0.42)), V(0.2), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args53) mutable -> V {
            V v_env = args53[0];
            V v_it = args53[1];
            V v_p = args53[2];
            V v_b = v_box({v_it});
            V v_dir = v_dirOf({v_env, V(19)});
            V v_up = (root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(20)}) & V(1));
            V v_R = maximum({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.85)), (v_b[L"w"_k] * V(0.7))});
            v_rotateAbout({v_it, ((v_dir * V(40)) * (V(1) - v_oBack({v_p, V(1.2)}))), v_b[L"cx"_k], (v_b[L"cy"_k] + (v_up ? (-v_R) : v_R))});
            v_fade({v_it, (v_p * V(6))});
            return {};
        })}
    })});
    v_reg({L"xgJelly"_v, record({
        {L"name"_k, L"ぷるん"_v},
        {L"en"_k, L"Jelly Pop"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"pop"_v},
        {L"minDur"_k, V(0.45)},
        {L"inDur"_k, formula([=](Arguments args54) mutable -> V {
            V v_dur = args54[0];
            return v_clamp({(v_dur * V(0.45)), V(0.22), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V v_it = args55[1];
            V v_p = args55[2];
            V v_b = v_box({v_it});
            V v_ph = V(1);
            V v_d = (V(std::exp((((-V(4)) * v_p)).number())) * (V(1) - ((v_p * v_p) * v_p)));
            V v_os = formula([=](Arguments args56) mutable -> V {
                V v_v = args56[0];
                return (V(v_v < V(0)) ? (v_v * V(0.35)) : v_v);
            });
            V v_sx = maximum({V(0.03), (V(1) - v_os({(v_d * V(std::cos((((V(3) * v_PI) * v_p)).number())))}))});
            V v_sy = maximum({V(0.03), (V(1) - (v_os({((v_d * V(std::cos(((((V(3) * v_PI) * v_p) - v_ph)).number()))) / V(std::cos((v_ph).number())))}) * (V(1) - (V(0.3) * v_sstep({V(0), V(0.5), v_p})))))});
            v_scaleFrom({v_it, v_sx, v_sy, v_b[L"cx"_k], v_b[L"y1"_k]});
            v_fade({v_it, (v_p * V(8))});
            return {};
        })}
    })});
    v_reg({L"xgShearUp"_v, record({
        {L"name"_k, L"斜体起こし"_v},
        {L"en"_k, L"Shear Up"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"inDur"_k, formula([=](Arguments args57) mutable -> V {
            V v_dur = args57[0];
            return v_clamp({(v_dur * V(0.42)), V(0.2), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_p = args58[2];
            V v_b = v_box({v_it});
            V v_dir = v_dirOf({v_env, V(23)});
            V v_size = v_it[L"size"_k];
            V v_tn = ((v_dir * minimum({V(2.2), ((v_size * V(2.6)) / maximum({V(1), v_b[L"h"_k]}))})) * v_spring({v_p, V(3), V(2.3)}));
            (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) + (V(std::atan((v_tn).number())) / v_DEG)));
            v_moveLocal({v_it, ((-v_tn) * v_b[L"y1"_k]), V(0)});
            v_fade({v_it, (v_p * V(5))});
            return {};
        })}
    })});
    v_reg({L"xgNewsSpin"_v, record({
        {L"name"_k, L"号外スピン"_v},
        {L"en"_k, L"Headline Spin"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"spin"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args59) mutable -> V {
            V v_dur = args59[0];
            return v_clamp({(v_dur * V(0.45)), V(0.25), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_it = args60[1];
            V v_p = args60[2];
            V v_b = v_box({v_it});
            V v_dir = v_dirOf({v_env, V(25)});
            v_rotateAbout({v_it, ((v_dir * V(720)) * (V(1) - v_oCubic({v_p}))), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_sizeFrom({v_it, maximum({V(0.03), v_sstep({V(0), V(1), v_p})}), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_fade({v_it, (v_p * V(4))});
            return {};
        })}
    })});
    v_reg({L"xgCoinSettle"_v, record({
        {L"name"_k, L"コイン着地"_v},
        {L"en"_k, L"Coin Settle"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"spin"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args61) mutable -> V {
            V v_dur = args61[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_p = args62[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_b = v_box({v_it});
            V v_ph = (v_TAU * ((V(1.5) * v_p) + ((V(4.5) * v_p) * v_p)));
            V v_d = V(std::pow(((V(1) - v_p)).number(), (V(1.3)).number()));
            V v_k = maximum({V(0.05), (V(1) - ((V(0.88) * v_d) * (V(0.5) + (V(0.5) * V(std::cos((v_ph).number()))))))});
            v_rotateAbout({v_it, (((V(5) * v_d) * V(std::sin(((v_ph / V(2))).number()))) * (V(1) - v_p)), v_b[L"cx"_k], v_b[L"cy"_k]});
            if(v_vert){
                v_scaleFrom({v_it, v_k, V(1), v_b[L"cx"_k], v_b[L"cy"_k]});
            }else{
                v_scaleFrom({v_it, V(1), v_k, v_b[L"cx"_k], v_b[L"cy"_k]});
            }
            v_shade({v_env, v_it, ((V(1) - v_k) * V(0.4))});
            v_fade({v_it, (v_p * V(7))});
            return {};
        })}
    })});
    v_reg({L"xgPumpUp"_v, record({
        {L"name"_k, L"空気入れ"_v},
        {L"en"_k, L"Pump Up"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"pop"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, formula([=](Arguments args63) mutable -> V {
            V v_dur = args63[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args64) mutable -> V {
            V v_env = args64[0];
            V v_it = args64[1];
            V v_p = args64[2];
            V v_b = v_box({v_it});
            V v_L = list({V(0.02), V(0.45), V(0.75), V(1)});
            V v_x3 = (v_p * V(3));
            V v_k = minimum({V(2), V(std::floor((v_x3).number()))});
            V v_f = (v_x3 - v_k);
            V v_s = v_lerp({v_L[v_k], v_L[(v_k + V(1))], v_oBack({(v_f / V(0.5)), V(2.4)})});
            if(V(v_k < V(2))){
                (v_s -= (V(0.06) * v_sstep({V(0.55), V(1), v_f})));
            }
            V v_puff = (V(std::sin(((v_PI * v_clamp({(v_f / V(0.5))}))).number())) * V(0.07));
            v_sizeFrom({v_it, maximum({V(0.02), v_s}), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_scaleFrom({v_it, (V(1) + v_puff), (V(1) - (v_puff * V(0.6))), (v_b[L"cx"_k] * maximum({V(0.02), v_s})), (v_b[L"cy"_k] * maximum({V(0.02), v_s}))});
            v_fade({v_it, (v_p * V(10))});
            return {};
        })}
    })});
    v_reg({L"xgHeavyDrop"_v, record({
        {L"name"_k, L"どすん"_v},
        {L"en"_k, L"Heavy Drop"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, formula([=](Arguments args65) mutable -> V {
            V v_dur = args65[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V v_it = args66[1];
            V v_p = args66[2];
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_D = ((v_size * V(2.6)) + (v_b[L"h"_k] * V(0.5)));
            V v_dy = V(0);
            V v_sy = V(1);
            V v_seg = formula([=](Arguments args67) mutable -> V {
                V v_a = args67[0];
                V v_c = args67[1];
                return v_clamp({((v_p - v_a) / (v_c - v_a))});
            });
            if(V(v_p < V(0.3))){
                V v_t = (v_p / V(0.3));
                (v_dy = ((-(V(1) - (v_t * v_t))) * v_D));
                (v_sy = (V(1) + (V(0.22) * v_t)));
            }else{
                if(V(v_p < V(0.42))){
                    (v_sy = (V(1) - (V(0.34) * V(std::sin(((v_PI * v_seg({V(0.3), V(0.42)}))).number())))));
                }else{
                    if(V(v_p < V(0.7))){
                        V v_u = v_seg({V(0.42), V(0.7)});
                        (v_dy = (((((-V(4)) * v_u) * (V(1) - v_u)) * v_size) * V(0.55)));
                        (v_sy = (V(1) + (V(0.1) * V(std::sin(((v_PI * v_u)).number())))));
                    }else{
                        if(V(v_p < V(0.78))){
                            (v_sy = (V(1) - (V(0.2) * V(std::sin(((v_PI * v_seg({V(0.7), V(0.78)}))).number())))));
                        }else{
                            if(V(v_p < V(0.92))){
                                V v_u = v_seg({V(0.78), V(0.92)});
                                (v_dy = (((((-V(4)) * v_u) * (V(1) - v_u)) * v_size) * V(0.14)));
                            }else{
                                (v_sy = (V(1) - (V(0.07) * V(std::sin(((v_PI * v_seg({V(0.92), V(1)}))).number())))));
                            }
                        }
                    }
                }
            }
            V v_prim = v_isPrimary({v_it});
            V v_R0 = (v_prim ? v_dRange({v_it, v_b}) : V(nullptr));
            v_scaleFrom({v_it, (V(1) / V(std::pow((v_sy).number(), (V(0.35)).number()))), v_sy, v_b[L"cx"_k], v_b[L"y1"_k]});
            (v_it.at(L"y"_k) += v_dy);
            v_fade({v_it, (v_p * V(10))});
            if(([&](V t)->V{return bool(t) ? t : V(v_p < V(0.3));})(V(!v_prim))){
                return V{};
            }
            v_addPost({v_it, formula([=](Arguments args68) mutable -> V {
                V v_env2 = args68[0];
                V v_x = args68[1];
                V v_t = v_clamp({((v_p - V(0.3)) / V(0.4))});
                V v_a = ((v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * (V(1) - v_t)) * V(0.9));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_w = ((v_R0[L"x1"_k] - v_R0[L"x0"_k]) * (V(0.6) + (V(0.6) * v_oCubic({v_t}))));
                V v_h = maximum({V(2), ((v_size * V(0.035)) * (V(1) - v_t))});
                v_env2.invoke(L"rect"_k, {(((v_R0[L"x0"_k] + v_R0[L"x1"_k]) / V(2)) - (v_w / V(2))), (v_R0[L"y1"_k] + (v_size * V(0.06))), v_w, v_h, v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgPushBar"_v, record({
        {L"name"_k, L"押し棒"_v},
        {L"en"_k, L"Push Bar"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args69) mutable -> V {
            V v_dur = args69[0];
            return v_clamp({(v_dur * V(0.48)), V(0.25), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V v_it = args70[1];
            V v_p = args70[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_dir = v_dirOf({v_env, V(29)});
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_tP = V(0.6);
            V v_a = V(0.25);
            V v_v = (V(1) / (V(1) - (v_a / V(2))));
            V v_D = minimum({((v_vert ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.42)), (((v_vert ? v_b[L"h"_k] : v_b[L"w"_k]) * V(0.35)) + (v_size * V(2.4)))});
            V v_prim = v_isPrimary({v_it});
            V v_off = V(0);
            V v_sq;
            V v_t2 = V(0);
            if(V(v_p < v_tP)){
                V v_t = (v_p / v_tP);
                V v_e = (V(v_t < v_a) ? (((v_v * v_t) * v_t) / (V(2) * v_a)) : (v_v * (v_t - (v_a / V(2)))));
                (v_off = (((-v_dir) * v_D) * (V(1) - v_e)));
                (v_sq = (V(1) - (V(0.09) * v_sstep({V(0), V(0.15), v_t}))));
            }else{
                (v_t2 = ((v_p - v_tP) / (V(1) - v_tP)));
                (v_sq = (V(1) - (V(0.09) * v_spring({v_t2, V(3.5), V(3)}))));
            }
            if(v_vert){
                v_scaleFrom({v_it, V(1), v_sq, v_b[L"cx"_k], (V(v_dir > V(0)) ? v_b[L"y0"_k] : v_b[L"y1"_k])});
                (v_it.at(L"y"_k) += v_off);
            }else{
                v_scaleFrom({v_it, v_sq, V(1), (V(v_dir > V(0)) ? v_b[L"x0"_k] : v_b[L"x1"_k]), v_b[L"cy"_k]});
                (v_it.at(L"x"_k) += v_off);
            }
            v_fade({v_it, (v_p * V(8))});
            if(V(!v_prim)){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args71) mutable -> V {
                V v_env2 = args71[0];
                V v_bb = args71[1];
                V v_x = args71[2];
                V v_A = args71[3];
                V v_al = (v_A * (V(v_p < v_tP) ? V(1) : (V(1) - v_sstep({V(0.25), V(0.85), v_t2}))));
                if(V(v_al <= V(0.01))){
                    return V{};
                }
                V v_bw = maximum({V(6), (v_size * V(0.09))});
                V v_m = (v_size * V(0.2));
                V v_gap = ((v_size * V(0.06)) + ((v_iCubic({v_t2}) * v_size) * V(3)));
                if(v_vert){
                    v_env2.invoke(L"rect"_k, {(v_bb[L"x0"_k] - v_m), (V(v_dir > V(0)) ? ((v_bb[L"y0"_k] - v_gap) - v_bw) : (v_bb[L"y1"_k] + v_gap)), (v_bb[L"w"_k] + (v_m * V(2))), v_bw, v_env2[L"sc"_k][L"accent"_k], v_al, V(false)});
                }else{
                    v_env2.invoke(L"rect"_k, {(V(v_dir > V(0)) ? ((v_bb[L"x0"_k] - v_gap) - v_bw) : (v_bb[L"x1"_k] + v_gap)), (v_bb[L"y0"_k] - v_m), v_bw, (v_bb[L"h"_k] + (v_m * V(2))), v_env2[L"sc"_k][L"accent"_k], v_al, V(false)});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgWallHit"_v, record({
        {L"name"_k, L"壁当て"_v},
        {L"en"_k, L"Wall Hit"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args72) mutable -> V {
            V v_dur = args72[0];
            return v_clamp({(v_dur * V(0.45)), V(0.25), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V v_it = args73[1];
            V v_p = args73[2];
            V v_dir = v_dirOf({v_env, V(31)});
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_tI = V(0.4);
            V v_D = (minimum({(v_env[L"W"_k] * V(0.45)), maximum({(v_size * V(3.5)), (v_b[L"w"_k] * V(0.5))})}) * (V(0.7) + (V(0.5) * v_env[L"fx"_k][L"motion"_k])));
            V v_front = (V(v_dir > V(0)) ? v_b[L"x1"_k] : v_b[L"x0"_k]);
            V v_prim = v_isPrimary({v_it});
            V v_R0 = (v_prim ? v_dRange({v_it, v_b}) : V(nullptr));
            V v_off;
            V v_sq;
            V v_t = V(0);
            if(V(v_p < v_tI)){
                V v_u = (v_p / v_tI);
                V v_e = ((v_u * v_u) * v_u);
                (v_off = (((-v_dir) * v_D) * (V(1) - v_e)));
                (v_sq = (V(1) + ((V(0.18) * v_u) * v_u)));
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(4)}, {L"dx"_k, (((((-v_dir) * v_size) * V(0.5)) * v_u) * v_u)}, {L"dy"_k, V(0)}, {L"a"_k, (V(0.35) * v_u)}}));
            }else{
                (v_t = ((v_p - v_tI) / (V(1) - v_tI)));
                V v_u = v_clamp({((v_t - V(0.16)) / V(0.84))});
                (v_sq = (V(v_t < V(0.16)) ? (V(1) - (V(0.36) * V(std::sin(((((v_PI / V(2)) * v_t) / V(0.16))).number())))) : (V(1) - (V(0.36) * v_spring({v_u, V(3.2), V(2.6)})))));
                (v_off = (((((-v_dir) * v_size) * V(0.4)) * V(std::sin(((v_PI * v_u)).number()))) * (V(1) - v_u)));
            }
            v_scaleFrom({v_it, v_sq, (V(1) / V(std::pow((v_sq).number(), (V(0.5)).number()))), v_front, v_b[L"cy"_k]});
            (v_it.at(L"x"_k) += v_off);
            v_fade({v_it, (v_p * V(6))});
            if(([&](V t)->V{return bool(t) ? t : V(v_p < v_tI);})(V(!v_prim))){
                return V{};
            }
            v_addPost({v_it, formula([=](Arguments args74) mutable -> V {
                V v_env2 = args74[0];
                V v_x = args74[1];
                V v_a = ((v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * V(std::exp((((-v_t) * V(5))).number()))) * (V(1) - v_t));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_bw = maximum({V(4), (v_size * V(0.06))});
                V v_m = (v_size * (V(0.25) + (V(0.5) * v_oCubic({v_t}))));
                v_env2.invoke(L"rect"_k, {(V(v_dir > V(0)) ? (v_R0[L"x1"_k] + (v_size * V(0.05))) : ((v_R0[L"x0"_k] - (v_size * V(0.05))) - v_bw)), (v_R0[L"y0"_k] - v_m), v_bw, ((v_R0[L"y1"_k] - v_R0[L"y0"_k]) + (v_m * V(2))), v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgHangSign"_v, record({
        {L"name"_k, L"吊り看板"_v},
        {L"en"_k, L"Hanging Sign"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args75) mutable -> V {
            V v_dur = args75[0];
            return v_clamp({(v_dur * V(0.55)), V(0.35), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args76) mutable -> V {
            V v_env = args76[0];
            V v_it = args76[1];
            V v_p = args76[2];
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(33)});
            V v_L = ((v_size * V(0.9)) + (v_b[L"h"_k] * V(0.5)));
            V v_prim = v_isPrimary({v_it});
            V v_in0 = (v_b[L"w"_k] * V(0.1));
            V v_rest = (v_prim ? list({v_toDesign({v_it, (v_b[L"x0"_k] + v_in0), v_b[L"y0"_k]}), v_toDesign({v_it, (v_b[L"x1"_k] - v_in0), v_b[L"y0"_k]})}) : V(nullptr));
            V v_amp = v_clamp({((v_size * V(34)) / maximum({V(1), v_b[L"w"_k]})), V(3.5), V(12)});
            v_rotateAbout({v_it, ((v_dir * v_amp) * v_spring({v_p, V(2.2), V(4.4)})), v_b[L"cx"_k], (v_b[L"cy"_k] - v_L)});
            (v_it.at(L"y"_k) -= ((v_size * V(1.2)) * (V(1) - v_oCubic({(v_p / V(0.3))}))));
            v_fade({v_it, (v_p * V(6))});
            if(V(!v_prim)){
                return V{};
            }
            v_addPost({v_it, formula([=](Arguments args77) mutable -> V {
                V v_env2 = args77[0];
                V v_x = args77[1];
                V v_a = ((v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * (V(1) - v_sstep({V(0.7), V(0.98), v_p}))) * V(0.75));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_bx = v_box({v_x});
                V v_lw = maximum({V(1.5), (v_size * V(0.02))});
                V v_ix = (v_bx[L"w"_k] * V(0.1));
                V v_cur = list({v_toDesign({v_x, (v_bx[L"x0"_k] + v_ix), v_bx[L"y0"_k]}), v_toDesign({v_x, (v_bx[L"x1"_k] - v_ix), v_bx[L"y0"_k]})});
                for(V v_k = V(0); V(v_k < V(2)); (v_k++)){
                    verifyBudget();
                    v_env2.invoke(L"line"_k, {list({list({v_rest[v_k][V(0)], (-V(20))}), v_cur[v_k]}), v_env2[L"sc"_k][L"sub"_k], v_lw, v_a, V(false)});
                    v_env2.invoke(L"circle"_k, {v_cur[v_k][V(0)], v_cur[v_k][V(1)], (v_lw * V(1.7)), v_env2[L"sc"_k][L"accent"_k], V(nullptr), V(1), v_a, V(false)});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgStampLift"_v, record({
        {L"name"_k, L"判子の跳ね"_v},
        {L"en"_k, L"Stamp Lift"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"zoom"_v},
        {L"inDur"_k, formula([=](Arguments args78) mutable -> V {
            V v_dur = args78[0];
            return v_clamp({(v_dur * V(0.42)), V(0.2), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args79) mutable -> V {
            V v_env = args79[0];
            V v_it = args79[1];
            V v_p = args79[2];
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(35)});
            V v_tI = V(0.3);
            V v_hot = v_hotOf({v_env, v_it});
            V v_a0 = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k])});
            if(V(v_p < v_tI)){
                V v_t = v_iCubic({(v_p / v_tI)});
                v_rotateAbout({v_it, (((-v_dir) * V(7)) * (V(1) - v_t)), v_b[L"cx"_k], v_b[L"cy"_k]});
                v_sizeFrom({v_it, v_lerp({V(1.45), V(0.93), v_t}), v_b[L"cx"_k], v_b[L"cy"_k]});
                v_fade({v_it, ((v_p / v_tI) * V(2.5))});
                return V{};
            }
            V v_t = ((v_p - v_tI) / (V(1) - v_tI));
            V v_lt = v_clamp({(v_t / V(0.85))});
            v_sizeFrom({v_it, v_lerp({V(0.93), V(1), v_oCubic({(v_t / V(0.5))})}), v_b[L"cx"_k], v_b[L"cy"_k]});
            if(([&](V t)->V{return bool(t) ? t : V(v_a0 < V(0.3));})(V(v_lt >= V(1)))){
                return V{};
            }
            v_addPost({v_it, formula([=](Arguments args80) mutable -> V {
                V v_env2 = args80[0];
                V v_x = args80[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_bx = v_box({v_x});
                V v_c = assign({record(), v_x});
                v_rotateAbout({v_c, ((v_dir * V(5)) * v_oCubic({v_lt})), v_bx[L"cx"_k], v_bx[L"cy"_k]});
                v_sizeFrom({v_c, (V(1) + (V(0.45) * v_oCubic({v_lt}))), v_bx[L"cx"_k], v_bx[L"cy"_k]});
                v_copyDraw({v_env2, v_c, assign({record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.5), (v_size * V(0.03))})}, {L"strokeColor"_k, v_hot}, {L"color"_k, v_hot}, {L"alpha"_k, ((v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * V(0.8)) * V(std::pow(((V(1) - v_lt)).number(), (V(1.4)).number())))}}), v_FLAT})});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgPaperFall"_v, record({
        {L"name"_k, L"ひらり着地"_v},
        {L"en"_k, L"Paper Fall"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args81) mutable -> V {
            V v_dur = args81[0];
            return v_clamp({(v_dur * V(0.55)), V(0.35), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V v_it = args82[1];
            V v_p = args82[2];
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(37)});
            V v_ph = ((v_p * v_TAU) * V(1.75));
            V v_d = V(std::pow(((V(1) - v_p)).number(), (V(1.2)).number()));
            v_rotateAbout({v_it, (((((-v_dir) * V(12)) * V(std::cos((v_ph).number()))) * v_d) * v_sstep({V(0), V(0.15), (V(1) - v_p)})), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_scaleFrom({v_it, V(1), (V(1) - ((V(0.3) * V(std::abs((V(std::sin((v_ph).number()))).number()))) * v_d)), v_b[L"cx"_k], v_b[L"cy"_k]});
            (v_it.at(L"x"_k) += ((((v_dir * v_size) * V(0.9)) * V(std::sin((v_ph).number()))) * v_d));
            (v_it.at(L"y"_k) -= ((v_size * V(2.3)) * (V(1) - V(std::sin((((v_p * v_PI) / V(2))).number())))));
            v_fade({v_it, (v_p * V(4))});
            return {};
        })}
    })});
    v_reg({L"xgRatchet"_v, record({
        {L"name"_k, L"ラチェット"_v},
        {L"en"_k, L"Ratchet"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args83) mutable -> V {
            V v_dur = args83[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V v_it = args84[1];
            V v_p = args84[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(39)});
            V v_N = V(4);
            V v_x4 = (v_p * v_N);
            V v_k = minimum({(v_N - V(1)), V(std::floor((v_x4).number()))});
            V v_f = (v_x4 - v_k);
            V v_e = ((v_k + v_oBack({(v_f / V(0.4)), V(2.6)})) / v_N);
            V v_D = (minimum({((v_vert ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.4)), (v_size * V(2.6))}) * (V(0.7) + (V(0.5) * v_env[L"fx"_k][L"motion"_k])));
            v_rotateAbout({v_it, ((((v_dir * V(2.4)) * V(std::exp((((-v_f) * V(7))).number()))) * V(std::sin(((v_f * V(18))).number()))) * (V(1) - v_f)), v_b[L"cx"_k], v_b[L"cy"_k]});
            if(v_vert){
                (v_it.at(L"y"_k) -= ((v_dir * v_D) * (V(1) - v_e)));
            }else{
                (v_it.at(L"x"_k) -= ((v_dir * v_D) * (V(1) - v_e)));
            }
            v_fade({v_it, ((v_p * v_N) * V(2.5))});
            return {};
        })}
    })});
    v_reg({L"xgZipLine"_v, record({
        {L"name"_k, L"滑車"_v},
        {L"en"_k, L"Zip Line"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.65)},
        {L"inDur"_k, formula([=](Arguments args85) mutable -> V {
            V v_dur = args85[0];
            return v_clamp({(v_dur * V(0.55)), V(0.35), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args86) mutable -> V {
            V v_env = args86[0];
            V v_it = args86[1];
            V v_p = args86[2];
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(41)});
            V v_tS = V(0.55);
            V v_slope = V(0.42);
            V v_hang = (v_size * V(0.7));
            V v_D = maximum({(v_size * V(3)), (v_env[L"W"_k] * V(0.42))});
            V v_prim = v_isPrimary({v_it});
            V v_P0 = (v_prim ? v_toDesign({v_it, v_b[L"cx"_k], (v_b[L"y0"_k] - v_hang)}) : V(nullptr));
            V v_e = V(std::pow((v_clamp({(v_p / v_tS)})).number(), (V(1.6)).number()));
            V v_t = ((v_p - v_tS) / (V(1) - v_tS));
            V v_amp = v_clamp({((v_size * V(40)) / maximum({V(1), v_b[L"w"_k]})), V(4), V(13)});
            V v_ang = (V(v_p < v_tS) ? ((v_dir * v_amp) * v_sstep({V(0), V(0.4), (v_p / v_tS)})) : (((v_dir * v_amp) * V(std::cos((((v_PI * V(2.4)) * v_t)).number()))) * V(std::pow(((V(1) - v_t)).number(), (V(1.4)).number()))));
            V v_ox = (((-v_dir) * v_D) * (V(1) - v_e));
            V v_oy = (((-v_slope) * v_D) * (V(1) - v_e));
            v_rotateAbout({v_it, v_ang, v_b[L"cx"_k], (v_b[L"y0"_k] - v_hang)});
            (v_it.at(L"x"_k) += v_ox);
            (v_it.at(L"y"_k) += v_oy);
            v_fade({v_it, (v_p * V(6))});
            if(V(!v_prim)){
                return V{};
            }
            v_addPost({v_it, formula([=](Arguments args87) mutable -> V {
                V v_env2 = args87[0];
                V v_x = args87[1];
                V v_a = ((v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * (V(1) - v_sstep({V(0.72), V(0.98), v_p}))) * V(0.8));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_lw = maximum({V(1.5), (v_size * V(0.02))});
                V v_far = (maximum({v_env2[L"W"_k], v_env2[L"H"_k]}) * V(1.5));
                V v_bx = v_box({v_x});
                v_env2.invoke(L"line"_k, {list({list({(v_P0[V(0)] - (v_dir * v_far)), (v_P0[V(1)] - (v_slope * v_far))}), list({(v_P0[V(0)] + ((v_dir * v_size) * V(0.5))), (v_P0[V(1)] + ((v_slope * v_size) * V(0.5)))})}), v_env2[L"sc"_k][L"sub"_k], v_lw, v_a, V(false)});
                v_env2.invoke(L"line"_k, {list({list({(v_P0[V(0)] + v_ox), (v_P0[V(1)] + v_oy)}), v_toDesign({v_x, v_bx[L"cx"_k], v_bx[L"y0"_k]})}), v_env2[L"sc"_k][L"sub"_k], v_lw, v_a, V(false)});
                v_env2.invoke(L"circle"_k, {(v_P0[V(0)] + v_ox), (v_P0[V(1)] + v_oy), (v_lw * V(2.4)), v_env2[L"sc"_k][L"accent"_k], V(nullptr), V(1), v_a, V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgFocusHunt"_v, record({
        {L"name"_k, L"ピント迷い"_v},
        {L"en"_k, L"Focus Hunt"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"blur"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args88) mutable -> V {
            V v_dur = args88[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args89) mutable -> V {
            V v_env = args89[0];
            V v_it = args89[1];
            V v_p = args89[2];
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_f = (V(v_p < V(0.45)) ? (V(1) - v_ioCubic({(v_p / V(0.45))})) : (V(v_p < V(0.85)) ? (V(0.42) * V(std::sin((((v_PI * (v_p - V(0.45))) / V(0.4))).number()))) : V(0)));
            v_sizeFrom({v_it, (V(1) + (V(0.08) * v_f)), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_fade({v_it, (V(std::pow((v_clamp({(v_p * V(3))})).number(), (V(0.7)).number())) * (V(1) - (V(0.35) * v_f)))});
            if(v_env[L"allowFilter"_k]){
                (v_it.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"blur"_k]) + (minimum({V(24), (v_size * V(0.12))}) * v_f)));
            }else{
                if(V(v_f > V(0.02))){
                    (v_it.at(L"echo"_k) = record({{L"n"_k, V(3)}, {L"scale"_k, (V(1) + (V(0.035) * v_f))}, {L"a"_k, (V(0.35) * v_f)}, {L"decay"_k, V(0.7)}}));
                }
            }
            return {};
        })}
    })});
    v_reg({L"xgStrobe"_v, record({
        {L"name"_k, L"ストロボ"_v},
        {L"en"_k, L"Strobe"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"flicker"_v},
        {L"minDur"_k, V(0.45)},
        {L"inDur"_k, formula([=](Arguments args90) mutable -> V {
            V v_dur = args90[0];
            return v_clamp({(v_dur * V(0.42)), V(0.25), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args91) mutable -> V {
            V v_env = args91[0];
            V v_it = args91[1];
            V v_p = args91[2];
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(45)});
            V v_hot = v_hotOf({v_env, v_it});
            V v_x3 = (v_p * V(3));
            V v_k = minimum({V(2), V(std::floor((v_x3).number()))});
            V v_f = (v_x3 - v_k);
            V v_pose = list({list({V(1.3), V(0.34), (-V(0.2))}), list({V(1.13), (-V(0.16)), V(0.09)}), list({V(1), V(0), V(0)})})[v_k];
            v_sizeFrom({v_it, v_pose[V(0)], v_b[L"cx"_k], v_b[L"cy"_k]});
            (v_it.at(L"x"_k) += ((v_dir * v_size) * v_pose[V(1)]));
            (v_it.at(L"y"_k) += (v_size * v_pose[V(2)]));
            if(V(v_k < V(2))){
                v_fade({v_it, ((V(0.9) * V(std::exp((((-v_f) * V(3.2))).number()))) * v_clamp({(v_p * V(25))}))});
                v_tint({v_it, v_hot, V(0.5)});
            }else{
                v_tint({v_it, v_hot, ((V(0.9) * V(std::exp((((-v_f) * V(5))).number()))) * (V(1) - v_f))});
            }
            return {};
        })}
    })});
    v_reg({L"xgDoubleVision"_v, record({
        {L"name"_k, L"二重視"_v},
        {L"en"_k, L"Double Vision"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"blur"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args92) mutable -> V {
            V v_dur = args92[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args93) mutable -> V {
            V v_env = args93[0];
            V v_it = args93[1];
            V v_p = args93[2];
            V v_size = v_it[L"size"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_d = (((v_size * V(0.8)) * V(std::pow(((V(1) - v_p)).number(), (V(1.5)).number()))) * V(std::cos((((V(2.5) * v_PI) * v_p)).number())));
            V v_a0 = (v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k])}) * v_clamp({(v_p * V(4))}));
            if(v_vert){
                (v_it.at(L"y"_k) += v_d);
            }else{
                (v_it.at(L"x"_k) += v_d);
            }
            v_fade({v_it, (v_clamp({(v_p * V(4))}) * v_lerp({V(0.55), V(1), v_sstep({V(0.6), V(1), v_p})}))});
            V v_ca = ((V(0.55) * (V(1) - v_sstep({V(0.7), V(1), v_p}))) * v_a0);
            if(V(v_ca <= V(0.01))){
                return V{};
            }
            v_addPre({v_it, formula([=](Arguments args94) mutable -> V {
                V v_env2 = args94[0];
                V v_x = args94[1];
                v_copyDraw({v_env2, assign({record(), v_x, (v_vert ? record({{L"y"_k, (v_x[L"y"_k] - (V(2) * v_d))}}) : record({{L"x"_k, (v_x[L"x"_k] - (V(2) * v_d))}}))}), record({{L"alpha"_k, v_ca}, {L"shadow"_k, V(nullptr)}})});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgComet"_v, record({
        {L"name"_k, L"尾引き着地"_v},
        {L"en"_k, L"Comet Trail"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drop"_v},
        {L"inDur"_k, formula([=](Arguments args95) mutable -> V {
            V v_dur = args95[0];
            return v_clamp({(v_dur * V(0.45)), V(0.22), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args96) mutable -> V {
            V v_env = args96[0];
            V v_it = args96[1];
            V v_p = args96[2];
            V v_size = v_it[L"size"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_dir = (v_vert ? v_dirOf({v_env, V(49)}) : (-V(1)));
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.35))})});
            V v_D = ((v_size * V(3)) * (V(0.7) + (V(0.5) * v_env[L"fx"_k][L"motion"_k])));
            V v_L = (((v_size * V(2.4)) * v_clamp({(v_p / V(0.12))})) * (V(1) - v_oCubic({((v_p - V(0.25)) / V(0.75))})));
            V v_n = V(8);
            if(v_vert){
                (v_it.at(L"x"_k) += ((v_dir * v_D) * (V(1) - v_e)));
            }else{
                (v_it.at(L"y"_k) += ((v_dir * v_D) * (V(1) - v_e)));
            }
            if(V(v_L > V(0.5))){
                (v_it.at(L"streak"_k) = (v_vert ? record({{L"n"_k, v_n}, {L"dx"_k, ((v_dir * v_L) / v_n)}, {L"dy"_k, V(0)}, {L"a"_k, V(0.55)}}) : record({{L"n"_k, v_n}, {L"dx"_k, V(0)}, {L"dy"_k, ((v_dir * v_L) / v_n)}, {L"a"_k, V(0.55)}})));
            }
            v_fade({v_it, (v_p * V(8))});
            return {};
        })}
    })});
    v_reg({L"xgFillDock"_v, record({
        {L"name"_k, L"塗り合わせ"_v},
        {L"en"_k, L"Fill Docking"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slice"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args97) mutable -> V {
            V v_dur = args97[0];
            return v_clamp({(v_dur * V(0.48)), V(0.25), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args98) mutable -> V {
            V v_env = args98[0];
            V v_it = args98[1];
            V v_p = args98[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(51)});
            V v_a0 = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k])});
            V v_col = v_colOf({v_it});
            V v_q = v_clamp({((v_p - V(0.22)) / V(0.78))});
            V v_k = (V(1) - v_oBack({v_q, V(1.6)}));
            V v_ox = (((v_dir * v_size) * V(0.5)) * v_k);
            V v_oy = ((v_size * V(0.32)) * v_k);
            (v_it.at(L"x"_k) += v_ox);
            (v_it.at(L"y"_k) += v_oy);
            if(V(v_it[L"fill"_k] == V(false))){
                v_fade({v_it, (v_q * V(4))});
                return V{};
            }
            v_fade({v_it, (v_clamp({(v_q * V(5))}) * v_lerp({V(0.8), V(1), v_q}))});
            V v_oa = ((v_a0 * v_clamp({(v_p * V(7))})) * (V(1) - v_sstep({V(0.8), V(1), v_p})));
            if(V(v_oa <= V(0.01))){
                return V{};
            }
            v_addPre({v_it, formula([=](Arguments args99) mutable -> V {
                V v_env2 = args99[0];
                V v_x = args99[1];
                v_copyDraw({v_env2, assign({record(), v_x, record({{L"x"_k, (v_x[L"x"_k] - v_ox)}, {L"y"_k, (v_x[L"y"_k] - v_oy)}})}), assign({record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.2), (v_size * V(0.022))})}, {L"strokeColor"_k, v_col}, {L"color"_k, v_col}, {L"alpha"_k, v_oa}, {L"strokeDash"_k, V(nullptr)}, {L"dash"_k, V(nullptr)}}), v_FLAT})});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgColorPour"_v, record({
        {L"name"_k, L"色替わり"_v},
        {L"en"_k, L"Colour Pour"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args100) mutable -> V {
            V v_dur = args100[0];
            return v_clamp({(v_dur * V(0.48)), V(0.25), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args101) mutable -> V {
            V v_env = args101[0];
            V v_it = args101[1];
            V v_p = args101[2];
            V v_b = v_box({v_it});
            V v_up = (root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(53)}) & V(1));
            V v_alt = v_hotOf({v_env, v_it});
            V v_band = (V(v_alt == v_env[L"sc"_k][L"accent"_k]) ? v_pick({v_env[L"sc"_k][L"accent2"_k], v_env[L"sc"_k][L"fg"_k]}) : v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]}));
            v_sizeFrom({v_it, v_lerp({V(0.8), V(1), v_oBack({(v_p / V(0.3)), V(2)})}), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_fade({v_it, (v_p * V(8))});
            V v_k = (v_ioCubic({((v_p - V(0.22)) / V(0.72))}) * V(1.12));
            if(([&](V t)->V{return bool(t) ? t : V(!v_isHex({v_it[L"color"_k]}));})(([&](V t)->V{return bool(t) ? t : v_it[L"pattern"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"gradient"_k];})(V(v_it[L"fill"_k] == V(false)))))){
                v_tint({v_it, v_alt, (V(1) - v_clamp({v_k}))});
                if(([&](V t)->V{return bool(t) ? v_isHex({v_it[L"color"_k]}) : t;})(([&](V t)->V{return bool(t) ? V(!v_isHex({v_it[L"strokeColor"_k]})) : t;})(V(v_it[L"fill"_k] == V(false))))){
                    (v_it.at(L"strokeColor"_k) = v_it[L"color"_k]);
                }
                return V{};
            }
            V v_col = v_it[L"color"_k];
            V v_k1 = v_clamp({v_k});
            V v_k0 = v_clamp({(v_k - V(0.12))});
            (v_it.at(L"gradient"_k) = (v_up ? list({list({V(0), v_alt}), list({(V(1) - v_k1), v_alt}), list({(V(1) - v_k1), v_band}), list({(V(1) - v_k0), v_band}), list({(V(1) - v_k0), v_col}), list({V(1), v_col})}) : list({list({V(0), v_col}), list({v_k0, v_col}), list({v_k0, v_band}), list({v_k1, v_band}), list({v_k1, v_alt}), list({V(1), v_alt})})));
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_it[L"strokeColor"_k] == v_col);})(V(!v_it[L"strokeColor"_k])) : t;})(V(v_it[L"stroke"_k] > V(0)))){
                (v_it.at(L"strokeColor"_k) = root[L"mix"_k]({v_alt, v_col, v_clamp({v_k})}));
            }
            return {};
        })}
    })});
    v_reg({L"xgBlockSink"_v, record({
        {L"name"_k, L"厚み沈み"_v},
        {L"en"_k, L"Extrude Sink"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"zoom"_v},
        {L"inDur"_k, formula([=](Arguments args102) mutable -> V {
            V v_dur = args102[0];
            return v_clamp({(v_dur * V(0.45)), V(0.22), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args103) mutable -> V {
            V v_env = args103[0];
            V v_it = args103[1];
            V v_p = args103[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(55)});
            V v_ex0 = (([&](V t)->V{return bool(t) ? V(v_it[L"extrude"_k][L"n"_k] > V(0)) : t;})(v_it[L"extrude"_k]) ? v_it[L"extrude"_k] : V(nullptr));
            V v_L = (((v_size * V(1.3)) * (V(1) - v_oQuart({v_p}))) * v_clamp({((v_p * V(5)) + V(0.25))}));
            v_fade({v_it, (v_p * V(6))});
            if(V(v_L < V(0.5))){
                return V{};
            }
            V v_dx = ((v_dir * v_L) * V(0.72));
            V v_dy = (v_L * V(0.7));
            V v_n = v_clamp({V(std::ceil(((v_L / maximum({V(1.5), (v_size * V(0.035))}))).number())), V(1), V(26)});
            V v_col = root[L"mix"_k]({v_hotOf({v_env, v_it}), v_pick({v_env[L"sc"_k][L"bg"_k]}), V(0.3)});
            (v_it.at(L"extrude"_k) = (v_ex0 ? assign({record(), v_ex0, record({{L"n"_k, maximum({v_ex0[L"n"_k], v_n})}, {L"dx"_k, (([&](V t)->V{return bool(t) ? t : V(0);})(v_ex0[L"dx"_k]) + v_dx)}, {L"dy"_k, (([&](V t)->V{return bool(t) ? t : V(0);})(v_ex0[L"dy"_k]) + v_dy)}})}) : record({{L"n"_k, v_n}, {L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"color"_k, v_col}, {L"fade"_k, V(true)}, {L"a"_k, v_clamp({(v_L / (v_size * V(0.18)))})}})));
            return {};
        })}
    })});
    v_reg({L"xgLensFringe"_v, record({
        {L"name"_k, L"色収差"_v},
        {L"en"_k, L"Lens Fringe"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"zoom"_v},
        {L"inDur"_k, formula([=](Arguments args104) mutable -> V {
            V v_dur = args104[0];
            return v_clamp({(v_dur * V(0.42)), V(0.2), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args105) mutable -> V {
            V v_env = args105[0];
            V v_it = args105[1];
            V v_p = args105[2];
            V v_b = v_box({v_it});
            V v_k = V(std::pow(((V(1) - v_p)).number(), (V(2)).number()));
            V v_a0 = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k])});
            V v_cols = list({v_pick({v_env[L"sc"_k][L"ghostA"_k], v_env[L"sc"_k][L"accent"_k]}), v_pick({v_env[L"sc"_k][L"ghostB"_k], v_env[L"sc"_k][L"accent2"_k], v_env[L"sc"_k][L"sub"_k]})});
            v_sizeFrom({v_it, (V(1) + (V(0.05) * v_k)), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_fade({v_it, (v_p * V(3))});
            V v_ca = (((v_a0 * V(0.75)) * minimum({V(1), (v_k * V(3))})) * v_clamp({(v_p * V(6))}));
            if(V(v_ca <= V(0.01))){
                return V{};
            }
            v_addPre({v_it, formula([=](Arguments args106) mutable -> V {
                V v_env2 = args106[0];
                V v_x = args106[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_bx = v_box({v_x});
                for(V v_j = V(0); V(v_j < V(2)); (v_j++)){
                    verifyBudget();
                    V v_c = assign({record(), v_x});
                    v_sizeFrom({v_c, (V(1) + ((v_j ? V(0.16) : V(0.32)) * v_k)), v_bx[L"cx"_k], v_bx[L"cy"_k]});
                    v_copyDraw({v_env2, v_c, assign({record({{L"color"_k, v_cols[v_j]}, {L"strokeColor"_k, v_cols[v_j]}, {L"alpha"_k, v_ca}, {L"blur"_k, V(0)}}), v_FLAT})});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xgAfterimage"_v, record({
        {L"name"_k, L"残像焼き"_v},
        {L"en"_k, L"Afterimage"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"flicker"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args107) mutable -> V {
            V v_dur = args107[0];
            return v_clamp({(v_dur * V(0.55)), V(0.35), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_it = args108[1];
            V v_p = args108[2];
            V v_b = v_box({v_it});
            V v_hot = v_hotOf({v_env, v_it});
            V v_tF = V(0.1);
            if(V(v_p < v_tF)){
                v_sizeFrom({v_it, V(1.05), v_b[L"cx"_k], v_b[L"cy"_k]});
                v_tint({v_it, v_hot, V(0.85)});
                v_fade({v_it, (v_p / V(0.03))});
                return V{};
            }
            V v_drop = v_sstep({v_tF, (v_tF + V(0.1)), v_p});
            V v_rise = v_E[L"inOutSine"_k]({v_clamp({((v_p - V(0.28)) / V(0.72))})});
            v_sizeFrom({v_it, (V(1) + (V(0.05) * (V(1) - v_drop))), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_tint({v_it, v_hot, (V(0.85) * (V(1) - v_drop))});
            v_fade({v_it, v_lerp({v_lerp({V(1), V(0.14), v_drop}), V(1), v_rise})});
            return {};
        })}
    })});
    v_reg({L"xgKeyPoses"_v, record({
        {L"name"_k, L"キーポーズ"_v},
        {L"en"_k, L"Key Poses"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"pop"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args109) mutable -> V {
            V v_dur = args109[0];
            return v_clamp({(v_dur * V(0.45)), V(0.28), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args110) mutable -> V {
            V v_env = args110[0];
            V v_it = args110[1];
            V v_p = args110[2];
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(61)});
            V v_K = list({list({V(0.26), (-V(1)), V(0.45), (-V(13)), V(0.7)}), list({V(0.52), V(0.34), (-V(0.3)), V(8), V(1.1)}), list({V(0.74), (-V(0.14)), V(0.08), (-V(3.5)), V(0.95)}), list({V(1), V(0), V(0), V(0), V(1)})});
            V v_k = V(0);
            while(([&](V t)->V{return bool(t) ? V(v_p >= v_K[v_k][V(0)]) : t;})(V(v_k < V(3)))){
                verifyBudget();
                (v_k++);
            }
            V v_t0 = (v_k ? v_K[(v_k - V(1))][V(0)] : V(0));
            V v_f = ((v_p - v_t0) / (v_K[v_k][V(0)] - v_t0));
            V v_c = v_K[v_k];
            V v_pr = (v_k ? v_K[(v_k - V(1))] : V(nullptr));
            V v_settle = (V(v_k == V(3)) ? (V(0.06) * (V(1) - v_oCubic({(v_f / V(0.6))}))) : V(0));
            v_rotateAbout({v_it, (v_dir * v_c[V(3)]), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_sizeFrom({v_it, (v_c[V(4)] + v_settle), v_b[L"cx"_k], v_b[L"cy"_k]});
            (v_it.at(L"x"_k) += ((v_dir * v_size) * v_c[V(1)]));
            (v_it.at(L"y"_k) += (v_size * v_c[V(2)]));
            if(([&](V t)->V{return bool(t) ? V(v_f < V(0.22)) : t;})(v_pr)){
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, (((v_dir * v_size) * (v_pr[V(1)] - v_c[V(1)])) / V(4))}, {L"dy"_k, ((v_size * (v_pr[V(2)] - v_c[V(2)])) / V(4))}, {L"a"_k, V(0.4)}}));
            }
            v_fade({v_it, (v_p * V(20))});
            return {};
        })}
    })});
    v_reg({L"xgRoughCut"_v, record({
        {L"name"_k, L"ラフから清書"_v},
        {L"en"_k, L"Rough To Clean"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"flicker"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, formula([=](Arguments args111) mutable -> V {
            V v_dur = args111[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args112) mutable -> V {
            V v_env = args112[0];
            V v_it = args112[1];
            V v_p = args112[2];
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_k = minimum({V(5), V(std::floor(((v_p * V(6))).number()))});
            if(V(v_k >= V(5))){
                return V{};
            }
            V v_w = list({V(1), V(0.85), V(0.7), V(0.4), V(0.22)})[v_k];
            V v_col = v_colOf({v_it});
            v_rotateAbout({v_it, ((root[L"rs"_k]({v_seed, v_k, V(71)}) * V(3)) * v_w), v_b[L"cx"_k], v_b[L"cy"_k]});
            v_sizeFrom({v_it, (V(1) + ((root[L"rs"_k]({v_seed, v_k, V(72)}) * V(0.045)) * v_w)), v_b[L"cx"_k], v_b[L"cy"_k]});
            (v_it.at(L"x"_k) += (((root[L"rs"_k]({v_seed, v_k, V(73)}) * v_size) * V(0.05)) * v_w));
            (v_it.at(L"y"_k) += (((root[L"rs"_k]({v_seed, v_k, V(74)}) * v_size) * V(0.05)) * v_w));
            (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) + ((root[L"rs"_k]({v_seed, v_k, V(75)}) * V(5)) * v_w)));
            v_fade({v_it, (v_p * V(14))});
            if(V(v_it[L"fill"_k] == V(false))){
                v_fade({v_it, list({V(0.45), V(0.6), V(0.75), V(0.9), V(1)})[v_k]});
                return V{};
            }
            V v_pencil = root[L"mix"_k]({v_col, v_pick({v_env[L"sc"_k][L"sub"_k], v_env[L"sc"_k][L"fg"_k]}), V(0.5)});
            if(V(v_k < V(3))){
                (v_it.at(L"fill"_k) = V(false));
                (v_it.at(L"extrude"_k) = V(nullptr));
                (v_it.at(L"shadow"_k) = V(nullptr));
                (v_it.at(L"stroke"_k) = maximum({V(1), (v_size * (V(0.014) + (V(0.006) * v_k)))}));
                (v_it.at(L"strokeColor"_k) = v_pencil);
                (v_it.at(L"strokeDash"_k) = (V(v_k == V(0)) ? list({(v_size * V(0.16)), (v_size * V(0.07))}) : V(nullptr)));
                v_fade({v_it, list({V(0.6), V(0.8), V(0.95)})[v_k]});
            }else{
                (v_it.at(L"fillAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"fillAlpha"_k]) * (V(v_k == V(3)) ? V(0.45) : V(0.8))));
                if(V(!V(v_it[L"stroke"_k] > V(0)))){
                    (v_it.at(L"stroke"_k) = maximum({V(1), (v_size * V(0.02))}));
                    (v_it.at(L"strokeColor"_k) = v_col);
                }
            }
            return {};
        })}
    })});
}
}
