// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_entB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_entB(V root){
    V v_addPre=deferred();
    V v_addPost=deferred();
    V v_copyDraw=deferred();
    V v_box=deferred();
    V v_toLocal=deferred();
    V v_clipLocal=deferred();
    V v_hookLocal=deferred();
    V v_uv=deferred();
    V v_parts=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2entB"_v;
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
    V v_oQuint = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(5)).number())));
    });
    V v_ioCubic = formula([=](Arguments args5) mutable -> V {
        V v_x = args5[0];
        (v_x = v_clamp({v_x}));
        return (V(v_x < V(0.5)) ? (((V(4) * v_x) * v_x) * v_x) : (V(1) - (V(std::pow(((((-V(2)) * v_x) + V(2))).number(), (V(3)).number())) / V(2))));
    });
    V v_sstep = formula([=](Arguments args6) mutable -> V {
        V v_a = args6[0];
        V v_b = args6[1];
        V v_x = args6[2];
        return root[L"smooth"_k]({v_a, v_b, v_x});
    });
    V v_spring = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        V v_k = args7[1];
        V v_f = args7[2];
        (v_t = v_clamp({v_t}));
        return ((V(std::exp((((-v_k) * v_t)).number())) * V(std::cos((((v_f * v_PI) * v_t)).number()))) * (V(1) - ((v_t * v_t) * v_t)));
    });
    V v_bounce = formula([=](Arguments args8) mutable -> V {
        V v_x = args8[0];
        (v_x = v_clamp({v_x}));
        V v_n1 = V(7.5625);
        V v_d1 = V(2.75);
        if(V(v_x < (V(1) / v_d1))){
            return ((v_n1 * v_x) * v_x);
        }
        if(V(v_x < (V(2) / v_d1))){
            return ([&]()->V{V before1050=([&]()->V{V before1050=(v_n1 * (v_x -= (V(1.5) / v_d1)));return before1050 * v_x;}());return before1050 + V(0.75);}());
        }
        if(V(v_x < (V(2.5) / v_d1))){
            return ([&]()->V{V before1111=([&]()->V{V before1111=(v_n1 * (v_x -= (V(2.25) / v_d1)));return before1111 * v_x;}());return before1111 + V(0.9375);}());
        }
        return ([&]()->V{V before1157=([&]()->V{V before1157=(v_n1 * (v_x -= (V(2.625) / v_d1)));return before1157 * v_x;}());return before1157 + V(0.984375);}());
    });
    V v_stg = formula([=](Arguments args9) mutable -> V {
        V v_p = args9[0];
        V v_k = args9[1];
        V v_spread = args9[2];
        return v_clamp({((v_p - (v_spread * v_k)) / (V(1) - v_spread))});
    });
    V v_isHex = formula([=](Arguments args10) mutable -> V {
        V v_c = args10[0];
        return ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c[L"length"_k] == V(4));})(V(v_c[L"length"_k] == V(7))) : t;})(([&](V t)->V{return bool(t) ? V(v_c[V(0)] == L"#"_v) : t;})(V(kindOf(v_c) == L"string"_v)));
    });
    V v_pick = formula([=](Arguments args11) mutable -> V {
        V v_cs = argsList(args11, 0);
        return ([&](V t)->V{return bool(t) ? t : L"#ffffff"_v;})(v_cs.invoke(L"find"_k, {v_isHex}));
    });
    V v_colOf = formula([=](Arguments args12) mutable -> V {
        V v_it = args12[0];
        return (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : L"#ffffff"_v);
    });
    V v_dirOf = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        V v_salt = args13[1];
        return (V(root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_salt, V(5)}) < V(0.5)) ? (-V(1)) : V(1));
    });
    V v_glyphN = formula([=](Arguments args14) mutable -> V {
        V v_t = args14[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s", L"g"), L""_v})})[L"length"_k];
    });
    V v_isMain = formula([=](Arguments args15) mutable -> V {
        V v_it = args15[0];
        V v_env = args15[1];
        return ([&](V t)->V{return bool(t) ? V(!([&](V t)->V{return bool(t) ? V(v_glyphN({v_env[L"cut"_k][L"text"_k]}) > V(2)) : t;})(V(v_glyphN({v_it[L"text"_k]}) <= V(1)))) : t;})(([&](V t)->V{return bool(t) ? V(v_it[L"fill"_k] != V(false)) : t;})(V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= V(0.85))));
    });
    V v_hotOf = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_it = args16[1];
        return (V(v_it[L"color"_k] == v_env[L"sc"_k][L"accent"_k]) ? v_pick({v_env[L"sc"_k][L"accent2"_k], v_env[L"sc"_k][L"fg"_k]}) : v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]}));
    });
    bindFormula(v_addPre, [=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_fn = args17[1];
        V v_prev = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_prev ? formula([=](Arguments args18) mutable -> V {
            V v_env = args18[0];
            V v_x = args18[1];
            v_prev({v_env, v_x});
            v_fn({v_env, v_x});
            return {};
        }) : v_fn));
        return {};
    });
    bindFormula(v_addPost, [=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_fn = args19[1];
        V v_prev = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_prev ? formula([=](Arguments args20) mutable -> V {
            V v_env = args20[0];
            V v_x = args20[1];
            V v_bb = args20[2];
            v_prev({v_env, v_x, v_bb});
            v_fn({v_env, v_x, v_bb});
            return {};
        }) : v_fn));
        return {};
    });
    V v_STRIP = record({{L"pieceFn"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}});
    bindFormula(v_copyDraw, [=](Arguments args21) mutable -> V {
        V v_env = args21[0];
        V v_x = args21[1];
        V v_extra = args21[2];
        V v_fns = ([&](V t)->V{return bool(t) ? t : list({});})(v_x[L"charFns"_k]);
        return root[L"drawItem"_k]({v_env, assign({record(), v_x, v_STRIP, record({{L"charFn"_k, (v_fns[L"length"_k] ? root[L"combineChar"_k]({v_fns}) : V(nullptr))}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)})});
    });
    V v_OUTLINE = formula([=](Arguments args22) mutable -> V {
        V v_it = args22[0];
        V v_k = args22[1];
        return record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.2), (v_it[L"size"_k] * ([&](V t)->V{return bool(t) ? t : V(0.024);})(v_k))})}, {L"strokeColor"_k, v_colOf({v_it})}, {L"strokeUnder"_k, V(false)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}});
    });
    bindFormula(v_box, [=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_m = root[L"measure"_k]({v_it});
        V v_x0 = (v_it[L"vertical"_k] ? ((-v_m[L"w"_k]) / V(2)) : (V(v_it[L"align"_k] == L"left"_v) ? V(0) : (V(v_it[L"align"_k] == L"right"_v) ? (-v_m[L"w"_k]) : ((-v_m[L"w"_k]) / V(2)))));
        V v_y0 = (([&](V t)->V{return bool(t) ? V(v_it[L"align"_k] == L"left"_v) : t;})(v_it[L"vertical"_k]) ? V(0) : ((-v_m[L"h"_k]) / V(2)));
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, (v_x0 + v_m[L"w"_k])}, {L"y1"_k, (v_y0 + v_m[L"h"_k])}, {L"w"_k, v_m[L"w"_k]}, {L"h"_k, v_m[L"h"_k]}, {L"cx"_k, (v_x0 + (v_m[L"w"_k] / V(2)))}, {L"cy"_k, (v_y0 + (v_m[L"h"_k] / V(2)))}});
    });
    bindFormula(v_toLocal, [=](Arguments args24) mutable -> V {
        V v_ctx = args24[0];
        V v_it = args24[1];
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        if(v_it[L"skew"_k]){
            v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_it[L"skew"_k] * v_DEG)).number())), V(1), V(0), V(0)});
        }
        return {};
    });
    bindFormula(v_clipLocal, [=](Arguments args25) mutable -> V {
        V v_it = args25[0];
        V v_fn = args25[1];
        (v_it.at(L"clipFn"_k) = formula([=](Arguments args26) mutable -> V {
            V v_ctx = args26[0];
            V v_env = args26[1];
            V v_x = args26[2];
            V v_b = v_box({v_x});
            v_ctx.invoke(L"save"_k);
            v_toLocal({v_ctx, v_x});
            v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
            v_fn({v_ctx, v_b, v_x, v_env});
            v_ctx.invoke(L"restore"_k);
            return {};
        }));
        return {};
    });
    bindFormula(v_hookLocal, [=](Arguments args27) mutable -> V {
        V v_add = args27[0];
        V v_it = args27[1];
        V v_fn = args27[2];
        v_add({v_it, formula([=](Arguments args28) mutable -> V {
            V v_env = args28[0];
            V v_x = args28[1];
            V v_A = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])});
            if(V(v_A <= V(0.01))){
                return V{};
            }
            V v_b = v_box({v_x});
            V v_ctx = v_env[L"ctx"_k];
            v_ctx.invoke(L"save"_k);
            v_toLocal({v_ctx, v_x});
            {OnExit cleanup29{[&](){
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }}; {
                v_fn({v_env, v_b, v_x, v_A});
            }}
            return {};
        })});
        return {};
    });
    V v_postLocal = formula([=](Arguments args30) mutable -> V {
        V v_it = args30[0];
        V v_fn = args30[1];
        return v_hookLocal({v_addPost, v_it, v_fn});
    });
    V v_preLocal = formula([=](Arguments args31) mutable -> V {
        V v_it = args31[0];
        V v_fn = args31[1];
        return v_hookLocal({v_addPre, v_it, v_fn});
    });
    bindFormula(v_uv, [=](Arguments args32) mutable -> V {
        V v_it = args32[0];
        V v_b = args32[1];
        V v_m = args32[2];
        V v_vert = V(!V(!v_it[L"vertical"_k]));
        (v_m = (V(!(v_m).present()) ? (v_it[L"size"_k] * V(0.2)) : v_m));
        V v_U0 = ((v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]) - v_m);
        V v_U1 = ((v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]) + v_m);
        V v_V0 = ((v_vert ? v_b[L"x0"_k] : v_b[L"y0"_k]) - v_m);
        V v_V1 = ((v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]) + v_m);
        return record({{L"vert"_k, v_vert}, {L"U0"_k, v_U0}, {L"U1"_k, v_U1}, {L"V0"_k, v_V0}, {L"V1"_k, v_V1}, {L"L"_k, (v_U1 - v_U0)}, {L"T"_k, (v_V1 - v_V0)}, {L"uc"_k, ((v_U0 + v_U1) / V(2))}, {L"vc"_k, ((v_V0 + v_V1) / V(2))}, {L"big"_k, (((v_it[L"size"_k] * V(40)) + (v_U1 - v_U0)) + (v_V1 - v_V0))}});
    });
    V v_P2 = formula([=](Arguments args33) mutable -> V {
        V v_g = args33[0];
        V v_u = args33[1];
        V v_v = args33[2];
        return (v_g[L"vert"_k] ? list({v_v, v_u}) : list({v_u, v_v}));
    });
    V v_rectUV = formula([=](Arguments args34) mutable -> V {
        V v_ctx = args34[0];
        V v_g = args34[1];
        V v_u0 = args34[2];
        V v_v0 = args34[3];
        V v_u1 = args34[4];
        V v_v1 = args34[5];
        if(([&](V t)->V{return bool(t) ? t : V(v_v1 <= v_v0);})(V(v_u1 <= v_u0))){
            return V{};
        }
        if(v_g[L"vert"_k]){
            v_ctx.invoke(L"rect"_k, {v_v0, v_u0, (v_v1 - v_v0), (v_u1 - v_u0)});
        }else{
            v_ctx.invoke(L"rect"_k, {v_u0, v_v0, (v_u1 - v_u0), (v_v1 - v_v0)});
        }
        return {};
    });
    V v_polyUV = formula([=](Arguments args35) mutable -> V {
        V v_ctx = args35[0];
        V v_g = args35[1];
        V v_pts = args35[2];
        v_pts.invoke(L"forEach"_k, {formula([&](Arguments args36) mutable -> V {
            V v_q = args36[0];
            V v_i = args36[1];
            V item37 = v_P2({v_g, v_q[V(0)], v_q[V(1)]});
            V v_x = item37[0u];
            V v_y = item37[1u];
            if(v_i){
                v_ctx.invoke(L"lineTo"_k, {v_x, v_y});
            }else{
                v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
            }
            return {};
        })});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    V v_eRect = formula([=](Arguments args38) mutable -> V {
        V v_env = args38[0];
        V v_g = args38[1];
        V v_u0 = args38[2];
        V v_v0 = args38[3];
        V v_u1 = args38[4];
        V v_v1 = args38[5];
        V v_col = args38[6];
        V v_a = args38[7];
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.004));})(([&](V t)->V{return bool(t) ? t : V(v_v1 <= v_v0);})(V(v_u1 <= v_u0)))){
            return V{};
        }
        if(v_g[L"vert"_k]){
            v_env.invoke(L"rect"_k, {v_v0, v_u0, (v_v1 - v_v0), (v_u1 - v_u0), v_col, v_a, V(false)});
        }else{
            v_env.invoke(L"rect"_k, {v_u0, v_v0, (v_u1 - v_u0), (v_v1 - v_v0), v_col, v_a, V(false)});
        }
        return {};
    });
    V v_eLine = formula([=](Arguments args39) mutable -> V {
        V v_env = args39[0];
        V v_g = args39[1];
        V v_pts = args39[2];
        V v_col = args39[3];
        V v_lw = args39[4];
        V v_a = args39[5];
        if(V(v_a > V(0.004))){
            v_env.invoke(L"line"_k, {v_pts.invoke(L"map"_k, {formula([&](Arguments args40) mutable -> V {
                V v_q = args40[0];
                return v_P2({v_g, v_q[V(0)], v_q[V(1)]});
            })}), v_col, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v_ePoly = formula([=](Arguments args41) mutable -> V {
        V v_env = args41[0];
        V v_g = args41[1];
        V v_pts = args41[2];
        V v_col = args41[3];
        V v_a = args41[4];
        if(V(v_a > V(0.004))){
            v_env.invoke(L"poly"_k, {v_pts.invoke(L"map"_k, {formula([&](Arguments args42) mutable -> V {
                V v_q = args42[0];
                return v_P2({v_g, v_q[V(0)], v_q[V(1)]});
            })}), v_col, v_a, V(false)});
        }
        return {};
    });
    V v_lineW = formula([=](Arguments args43) mutable -> V {
        V v_it = args43[0];
        return maximum({V(2), (v_it[L"size"_k] * V(0.03))});
    });
    bindFormula(v_parts, [=](Arguments args44) mutable -> V {
        V v_it = args44[0];
        V v_list = args44[1];
        (v_it.at(L"clipFn"_k) = formula([=](Arguments args45) mutable -> V {
            V v_ctx = args45[0];
            v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
            return {};
        }));
        v_addPost({v_it, formula([=](Arguments args46) mutable -> V {
            V v_env = args46[0];
            V v_x = args46[1];
            V v_ctx = v_env[L"ctx"_k];
            V v_b = v_box({v_x});
            V v_g = v_uv({v_x, v_b});
            V v_ov = (V(1.2) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k]));
            V v_A = ([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k]);
            V v_r0 = (([&](V t)->V{return bool(t) ? t : V(0);})(v_x[L"rot"_k]) * v_DEG);
            V v_c0 = V(std::cos((v_r0).number()));
            V v_s0 = V(std::sin((v_r0).number()));
            V sourceentry47 = v_list;
            for(V entry47 : sourceentry47.each()){
                verifyBudget();
                V v_s = entry47;
                V v_a = (V(!(v_s[L"a"_k]).present()) ? V(1) : v_s[L"a"_k]);
                if(V(v_a <= V(0.004))){
                    continue;
                }
                V v_o = assign({record(), v_x});
                if(([&](V t)->V{return bool(t) ? t : v_s[L"dv"_k];})(v_s[L"du"_k])){
                    V item48 = v_P2({v_g, ([&](V t)->V{return bool(t) ? t : V(0);})(v_s[L"du"_k]), ([&](V t)->V{return bool(t) ? t : V(0);})(v_s[L"dv"_k])});
                    V v_dx = item48[0u];
                    V v_dy = item48[1u];
                    (v_o.at(L"x"_k) += ((v_c0 * v_dx) - (v_s0 * v_dy)));
                    (v_o.at(L"y"_k) += ((v_s0 * v_dx) + (v_c0 * v_dy)));
                }
                if(v_s[L"rot"_k]){
                    V v_r1 = (v_r0 + (v_s[L"rot"_k] * v_DEG));
                    V v_c1 = V(std::cos((v_r1).number()));
                    V v_s1 = V(std::sin((v_r1).number()));
                    (v_o.at(L"x"_k) += (((v_c0 - v_c1) * v_b[L"cx"_k]) - ((v_s0 - v_s1) * v_b[L"cy"_k])));
                    (v_o.at(L"y"_k) += (((v_s0 - v_s1) * v_b[L"cx"_k]) + ((v_c0 - v_c1) * v_b[L"cy"_k])));
                    (v_o.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_x[L"rot"_k]) + v_s[L"rot"_k]));
                }
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, (v_s[L"fixed"_k] ? v_x : v_o)});
                v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                v_s.invoke(L"clip"_k, {v_ctx, v_g, v_b, v_ov});
                v_ctx.invoke(L"restore"_k);
                v_ctx.invoke(L"clip"_k);
                v_copyDraw({v_env, v_o, (V(v_a < V(1)) ? record({{L"alpha"_k, (v_A * v_a)}}) : V(nullptr))});
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })});
        return {};
    });
    v_reg({L"xfCornerBloom"_v, record({
        {L"name"_k, L"角から円"_v},
        {L"en"_k, L"Corner Bloom"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args49) mutable -> V {
            V v_dur = args49[0];
            return v_clamp({(v_dur * V(0.4)), V(0.16), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_p = args50[2];
            V v_size = v_it[L"size"_k];
            V v_e = v_ioCubic({v_p});
            V v_c = (root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(301)}) & V(3));
            V v_geo = formula([=](Arguments args51) mutable -> V {
                V v_b = args51[0];
                V v_m = (v_size * V(0.25));
                return record({{L"x"_k, ((v_c & V(1)) ? (v_b[L"x1"_k] + v_m) : (v_b[L"x0"_k] - v_m))}, {L"y"_k, ((v_c & V(2)) ? (v_b[L"y0"_k] - v_m) : (v_b[L"y1"_k] + v_m))}, {L"r"_k, ((V(std::hypot(((v_b[L"w"_k] + (v_m * V(2)))).number(), ((v_b[L"h"_k] + (v_m * V(2)))).number())) + V(2)) * v_e)}});
            });
            v_clipLocal({v_it, formula([=](Arguments args52) mutable -> V {
                V v_ctx = args52[0];
                V v_b = args52[1];
                V v_G = v_geo({v_b});
                if(V(v_G[L"r"_k] <= V(0.01))){
                    return V{};
                }
                v_ctx.invoke(L"moveTo"_k, {(v_G[L"x"_k] + v_G[L"r"_k]), v_G[L"y"_k]});
                v_ctx.invoke(L"arc"_k, {v_G[L"x"_k], v_G[L"y"_k], v_G[L"r"_k], V(0), v_TAU});
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args53) mutable -> V {
                V v_env2 = args53[0];
                V v_b = args53[1];
                V v_x = args53[2];
                V v_A = args53[3];
                V v_G = v_geo({v_b});
                V v_a = (v_A * (V(1) - v_sstep({V(0.5), V(0.92), v_p})));
                if(([&](V t)->V{return bool(t) ? t : V(v_G[L"r"_k] < V(1));})(V(v_a <= V(0.01)))){
                    return V{};
                }
                V v_a0 = ((v_c & V(1)) ? ((v_c & V(2)) ? V(90) : V(180)) : ((v_c & V(2)) ? V(0) : V(270)));
                V v_col = v_hotOf({v_env2, v_x});
                v_env2.invoke(L"arc"_k, {v_G[L"x"_k], v_G[L"y"_k], v_G[L"r"_k], v_a0, (v_a0 + V(90)), v_col, v_lineW({v_x}), v_a, V(false)});
                v_env2.invoke(L"arc"_k, {v_G[L"x"_k], v_G[L"y"_k], (v_G[L"r"_k] * V(0.82)), v_a0, (v_a0 + V(90)), v_col, (v_lineW({v_x}) * V(0.5)), (v_a * V(0.5)), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfChevron"_v, record({
        {L"name"_k, L"山形ワイプ"_v},
        {L"en"_k, L"Chevron Wipe"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args54) mutable -> V {
            V v_env = args54[0];
            V v_it = args54[1];
            V v_p = args54[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(302)});
            V v_e = v_ioCubic({v_p});
            V v_k = V(0.6);
            V v_geo = formula([=](Arguments args55) mutable -> V {
                V v_b = args55[0];
                V v_g = v_uv({v_it, v_b});
                V v_hv = (v_g[L"T"_k] / V(2));
                return record({
                    {L"g"_k, v_g},
                    {L"hv"_k, v_hv},
                    {L"tip"_k, (((v_g[L"L"_k] + (v_k * v_hv)) + V(1)) * v_e)},
                    {L"u"_k, formula([=](Arguments args56) mutable -> V {
                        V v_s = args56[0];
                        return (V(v_dir > V(0)) ? (v_g[L"U0"_k] + v_s) : (v_g[L"U1"_k] - v_s));
                    })}
                });
            });
            v_clipLocal({v_it, formula([=](Arguments args57) mutable -> V {
                V v_ctx = args57[0];
                V v_b = args57[1];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                if(V(v_e <= V(0))){
                    return V{};
                }
                v_polyUV({v_ctx, v_g, list({list({v_G.invoke(L"u"_k, {(-v_g[L"big"_k])}), v_g[L"V0"_k]}), list({v_G.invoke(L"u"_k, {(v_G[L"tip"_k] - (v_k * v_G[L"hv"_k]))}), v_g[L"V0"_k]}), list({v_G.invoke(L"u"_k, {v_G[L"tip"_k]}), v_g[L"vc"_k]}), list({v_G.invoke(L"u"_k, {(v_G[L"tip"_k] - (v_k * v_G[L"hv"_k]))}), v_g[L"V1"_k]}), list({v_G.invoke(L"u"_k, {(-v_g[L"big"_k])}), v_g[L"V1"_k]})})});
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args58) mutable -> V {
                V v_env2 = args58[0];
                V v_b = args58[1];
                V v_x = args58[2];
                V v_A = args58[3];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                V v_fade = ((v_A * v_clamp({(v_p * V(8))})) * (V(1) - v_sstep({V(0.72), V(0.96), v_p})));
                V v_col = v_hotOf({v_env2, v_x});
                for(V v_j = V(0); V(v_j < V(2)); (v_j++)){
                    verifyBudget();
                    V v_o = (v_G[L"tip"_k] + (v_size * (V(0.16) + (V(0.3) * v_j))));
                    v_eLine({v_env2, v_g, list({list({v_G.invoke(L"u"_k, {(v_o - (v_k * v_G[L"hv"_k]))}), v_g[L"V0"_k]}), list({v_G.invoke(L"u"_k, {v_o}), v_g[L"vc"_k]}), list({v_G.invoke(L"u"_k, {(v_o - (v_k * v_G[L"hv"_k]))}), v_g[L"V1"_k]})}), v_col, (v_lineW({v_x}) * (v_j ? V(0.6) : V(1.2))), (v_fade * (v_j ? V(0.5) : V(1)))});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfJaws"_v, record({
        {L"name"_k, L"噛み合わせ"_v},
        {L"en"_k, L"Jaws"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args59) mutable -> V {
            V v_env = args59[0];
            V v_it = args59[1];
            V v_p = args59[2];
            V v_size = v_it[L"size"_k];
            V v_e = v_ioCubic({(v_p / V(0.94))});
            V v_snap = v_sstep({V(0.8), V(1), v_p});
            V v_geo = formula([=](Arguments args60) mutable -> V {
                V v_b = args60[0];
                V v_g = v_uv({v_it, v_b, (v_size * V(0.06))});
                V v_nT = maximum({V(2), minimum({V(40), round((v_g[L"L"_k] / (v_size * V(0.62))))})});
                V v_tw = (v_g[L"L"_k] / v_nT);
                V v_am = minimum({(v_g[L"T"_k] * V(0.2)), (v_size * V(0.26))});
                V v_D = (((v_g[L"T"_k] / V(2)) + (v_am * V(0.5))) * (V(1) - v_e));
                V v_z = list({});
                for(V v_j = V(0); V(v_j <= (v_nT * V(2))); (v_j++)){
                    verifyBudget();
                    v_z.invoke(L"push"_k, {list({(v_g[L"U0"_k] + ((v_j * v_tw) / V(2))), (v_g[L"vc"_k] + ((v_j % V(2)) ? v_am : (-v_am)))})});
                }
                (v_z[V(0)].at(V(0)) -= v_g[L"big"_k]);
                (v_z[(v_z[L"length"_k] - V(1))].at(V(0)) += v_g[L"big"_k]);
                return record({{L"g"_k, v_g}, {L"D"_k, v_D}, {L"z"_k, v_z}});
            });
            v_clipLocal({v_it, formula([=](Arguments args61) mutable -> V {
                V v_ctx = args61[0];
                V v_b = args61[1];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                if(V(v_p <= V(0))){
                    return V{};
                }
                v_polyUV({v_ctx, v_g, list({list({(v_g[L"U0"_k] - v_g[L"big"_k]), (v_g[L"V0"_k] - v_g[L"big"_k])}), list({(v_g[L"U1"_k] + v_g[L"big"_k]), (v_g[L"V0"_k] - v_g[L"big"_k])})}).invoke(L"concat"_k, {v_G[L"z"_k].invoke(L"slice"_k).invoke(L"reverse"_k).invoke(L"map"_k, {formula([&](Arguments args62) mutable -> V {
                    V v_q = args62[0];
                    return list({v_q[V(0)], ((v_q[V(1)] - v_G[L"D"_k]) + V(0.4))});
                })})})});
                v_polyUV({v_ctx, v_g, v_G[L"z"_k].invoke(L"map"_k, {formula([&](Arguments args63) mutable -> V {
                    V v_q = args63[0];
                    return list({v_q[V(0)], ((v_q[V(1)] + v_G[L"D"_k]) - V(0.4))});
                })}).invoke(L"concat"_k, {list({list({(v_g[L"U1"_k] + v_g[L"big"_k]), (v_g[L"V1"_k] + v_g[L"big"_k])}), list({(v_g[L"U0"_k] - v_g[L"big"_k]), (v_g[L"V1"_k] + v_g[L"big"_k])})})})});
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args64) mutable -> V {
                V v_env2 = args64[0];
                V v_b = args64[1];
                V v_x = args64[2];
                V v_A = args64[3];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                V v_a = ((v_A * v_clamp({(v_p * V(6))})) * (V(1) - v_snap));
                V v_col = v_hotOf({v_env2, v_x});
                V v_z = v_G[L"z"_k].invoke(L"slice"_k);
                (v_z.at(V(0)) = list({v_g[L"U0"_k], v_z[V(0)][V(1)]}));
                (v_z.at((v_z[L"length"_k] - V(1))) = list({v_g[L"U1"_k], v_z[(v_z[L"length"_k] - V(1))][V(1)]}));
                v_eLine({v_env2, v_g, v_z.invoke(L"map"_k, {formula([&](Arguments args65) mutable -> V {
                    V v_q = args65[0];
                    return list({v_q[V(0)], (v_q[V(1)] - v_G[L"D"_k])});
                })}), v_col, v_lineW({v_x}), v_a});
                v_eLine({v_env2, v_g, v_z.invoke(L"map"_k, {formula([&](Arguments args66) mutable -> V {
                    V v_q = args66[0];
                    return list({v_q[V(0)], (v_q[V(1)] + v_G[L"D"_k])});
                })}), v_col, v_lineW({v_x}), v_a});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfSlantLouver"_v, record({
        {L"name"_k, L"斜めルーバー"_v},
        {L"en"_k, L"Slant Louvre"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args67) mutable -> V {
            V v_dur = args67[0];
            return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args68) mutable -> V {
            V v_env = args68[0];
            V v_it = args68[1];
            V v_p = args68[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(304)});
            V v_k = (V(0.75) * v_dirOf({v_env, V(305)}));
            v_clipLocal({v_it, formula([=](Arguments args69) mutable -> V {
                V v_ctx = args69[0];
                V v_b = args69[1];
                V v_g = v_uv({v_it, v_b});
                V v_ak = ((V(std::abs((v_k).number())) * v_g[L"T"_k]) / V(2));
                V v_lo = (v_g[L"U0"_k] - v_ak);
                V v_hi = (v_g[L"U1"_k] + v_ak);
                V v_pitch = maximum({(v_size * V(0.46)), ((v_hi - v_lo) / V(70))});
                V v_drift = ((((V(1) - v_oCubic({v_p})) * v_pitch) * V(2.5)) * v_dir);
                V v_j0 = (V(std::floor((((v_lo - v_drift) / v_pitch)).number())) - V(1));
                V v_j1 = (V(std::ceil((((v_hi - v_drift) / v_pitch)).number())) + V(1));
                for(V v_j = v_j0; V(v_j <= v_j1); (v_j++)){
                    verifyBudget();
                    V v_c = ((v_j * v_pitch) + v_drift);
                    V v_f = v_clamp({((v_c - v_lo) / maximum({V(1), (v_hi - v_lo)}))});
                    V v_d = v_ioCubic({v_stg({v_p, (V(v_dir > V(0)) ? (V(1) - v_f) : v_f), V(0.45)})});
                    if(V(v_d <= V(0))){
                        continue;
                    }
                    V v_hw = (((v_pitch * V(0.5)) * v_d) + V(0.5));
                    v_polyUV({v_ctx, v_g, list({list({((v_c - v_hw) - ((v_k * v_g[L"T"_k]) / V(2))), v_g[L"V0"_k]}), list({((v_c + v_hw) - ((v_k * v_g[L"T"_k]) / V(2))), v_g[L"V0"_k]}), list({((v_c + v_hw) + ((v_k * v_g[L"T"_k]) / V(2))), v_g[L"V1"_k]}), list({((v_c - v_hw) + ((v_k * v_g[L"T"_k]) / V(2))), v_g[L"V1"_k]})})});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfHolesMerge"_v, record({
        {L"name"_k, L"穴がつながる"_v},
        {L"en"_k, L"Merging Holes"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args70) mutable -> V {
            V v_dur = args70[0];
            return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args71) mutable -> V {
            V v_env = args71[0];
            V v_it = args71[1];
            V v_p = args71[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_holes = formula([=](Arguments args72) mutable -> V {
                V v_b = args72[0];
                V v_g = v_uv({v_it, v_b});
                V v_n = v_clamp({round((v_g[L"L"_k] / (v_size * V(1.2)))), V(2), V(7)});
                V v_cw = (v_g[L"L"_k] / v_n);
                V v_out = list({});
                for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                    verifyBudget();
                    V v_ju = ((root[L"rs"_k]({v_seed, v_k, V(311)}) * v_cw) * V(0.28));
                    V v_jv = ((root[L"rs"_k]({v_seed, v_k, V(312)}) * v_g[L"T"_k]) * V(0.28));
                    V v_q = v_stg({v_p, root[L"r"_k]({v_seed, v_k, V(313)}), V(0.4)});
                    V item73 = v_P2({v_g, ((v_g[L"U0"_k] + ((v_k + V(0.5)) * v_cw)) + v_ju), (v_g[L"vc"_k] + v_jv)});
                    V v_x = item73[0u];
                    V v_y = item73[1u];
                    v_out.invoke(L"push"_k, {record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"q"_k, v_q}, {L"r"_k, (((V(std::hypot((((v_cw / V(2)) + V(std::abs((v_ju).number())))).number(), (((v_g[L"T"_k] / V(2)) + V(std::abs((v_jv).number())))).number())) * V(1.03)) + V(1)) * v_ioCubic({v_q}))}})});
                }
                return v_out;
            });
            v_clipLocal({v_it, formula([=](Arguments args74) mutable -> V {
                V v_ctx = args74[0];
                V v_b = args74[1];
                V sourceentry75 = v_holes({v_b});
                for(V entry75 : sourceentry75.each()){
                    verifyBudget();
                    V v_h = entry75;
                    if(V(v_h[L"r"_k] > V(0.01))){
                        v_ctx.invoke(L"moveTo"_k, {(v_h[L"x"_k] + v_h[L"r"_k]), v_h[L"y"_k]});
                        v_ctx.invoke(L"arc"_k, {v_h[L"x"_k], v_h[L"y"_k], v_h[L"r"_k], V(0), v_TAU});
                    }
                }
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args76) mutable -> V {
                V v_env2 = args76[0];
                V v_b = args76[1];
                V v_x = args76[2];
                V v_A = args76[3];
                V v_col = v_hotOf({v_env2, v_x});
                V sourceentry77 = v_holes({v_b});
                for(V entry77 : sourceentry77.each()){
                    verifyBudget();
                    V v_h = entry77;
                    if(V(v_h[L"q"_k] > V(0))){
                        v_env2.invoke(L"circle"_k, {v_h[L"x"_k], v_h[L"y"_k], v_h[L"r"_k], V(nullptr), v_col, (v_lineW({v_x}) * V(0.8)), (v_A * (V(1) - v_sstep({V(0.25), V(0.8), v_h[L"q"_k]}))), V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfSunburst"_v, record({
        {L"name"_k, L"放射びらき"_v},
        {L"en"_k, L"Sunburst"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args78) mutable -> V {
            V v_env = args78[0];
            V v_it = args78[1];
            V v_p = args78[2];
            V v_n = V(8);
            V v_dir = v_dirOf({v_env, V(321)});
            V v_a0 = ((root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(322)}) * v_TAU) + (((V(1) - v_oCubic({v_p})) * V(0.8)) * v_dir));
            V v_ha = (((v_PI / v_n) * v_ioCubic({v_p})) * V(1.03));
            V v_R = formula([=](Arguments args79) mutable -> V {
                V v_g = args79[0];
                return ((V(std::hypot((v_g[L"L"_k]).number(), (v_g[L"T"_k]).number())) / V(2)) + V(2));
            });
            v_clipLocal({v_it, formula([=](Arguments args80) mutable -> V {
                V v_ctx = args80[0];
                V v_b = args80[1];
                if(V(v_ha <= V(0))){
                    return V{};
                }
                V v_g = v_uv({v_it, v_b});
                V v_r = (v_R({v_g}) / V(std::cos((minimum({v_ha, (v_PI / v_n)})).number())));
                for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                    verifyBudget();
                    V v_a = (v_a0 + ((v_k * v_TAU) / v_n));
                    v_polyUV({v_ctx, v_g, list({list({v_g[L"uc"_k], v_g[L"vc"_k]}), list({(v_g[L"uc"_k] + (V(std::cos(((v_a - v_ha)).number())) * v_r)), (v_g[L"vc"_k] + (V(std::sin(((v_a - v_ha)).number())) * v_r))}), list({(v_g[L"uc"_k] + (V(std::cos(((v_a + v_ha)).number())) * v_r)), (v_g[L"vc"_k] + (V(std::sin(((v_a + v_ha)).number())) * v_r))})})});
                }
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args81) mutable -> V {
                V v_env2 = args81[0];
                V v_b = args81[1];
                V v_x = args81[2];
                V v_A = args81[3];
                V v_g = v_uv({v_x, v_b});
                V v_a = ((v_A * v_clamp({(v_p * V(10))})) * (V(1) - v_sstep({V(0.15), V(0.6), v_p})));
                V v_r = (v_R({v_g}) * v_oCubic({(v_p * V(2.2))}));
                V v_col = v_hotOf({v_env2, v_x});
                for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                    verifyBudget();
                    V v_an = (v_a0 + ((v_k * v_TAU) / v_n));
                    v_eLine({v_env2, v_g, list({list({v_g[L"uc"_k], v_g[L"vc"_k]}), list({(v_g[L"uc"_k] + (V(std::cos((v_an).number())) * v_r)), (v_g[L"vc"_k] + (V(std::sin((v_an).number())) * v_r))})}), v_col, (v_lineW({v_x}) * V(0.6)), v_a});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfTriptych"_v, record({
        {L"name"_k, L"三連窓"_v},
        {L"en"_k, L"Triple Windows"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args82) mutable -> V {
            V v_dur = args82[0];
            return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args83) mutable -> V {
            V v_env = args83[0];
            V v_it = args83[1];
            V v_p = args83[2];
            V v_ORD = list({V(1), V(0), V(2)});
            V v_panes = formula([=](Arguments args84) mutable -> V {
                V v_b = args84[0];
                V v_g = v_uv({v_it, v_b});
                V v_w = (v_g[L"L"_k] / V(3));
                V v_out = list({});
                for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                    verifyBudget();
                    V v_q = v_stg({v_p, (v_ORD[v_k] / V(2)), V(0.45)});
                    V v_e = v_oQuart({v_q});
                    V v_c = (v_g[L"U0"_k] + ((v_k + V(0.5)) * v_w));
                    v_out.invoke(L"push"_k, {record({{L"q"_k, v_q}, {L"u0"_k, (v_c - (((v_w / V(2)) + V(0.5)) * v_e))}, {L"u1"_k, (v_c + (((v_w / V(2)) + V(0.5)) * v_e))}, {L"v0"_k, (v_g[L"vc"_k] - ((v_g[L"T"_k] / V(2)) * v_e))}, {L"v1"_k, (v_g[L"vc"_k] + ((v_g[L"T"_k] / V(2)) * v_e))}})});
                }
                return record({{L"g"_k, v_g}, {L"out"_k, v_out}});
            });
            v_clipLocal({v_it, formula([=](Arguments args85) mutable -> V {
                V v_ctx = args85[0];
                V v_b = args85[1];
                V v_G = v_panes({v_b});
                V sourceentry86 = v_G[L"out"_k];
                for(V entry86 : sourceentry86.each()){
                    verifyBudget();
                    V v_w = entry86;
                    v_rectUV({v_ctx, v_G[L"g"_k], v_w[L"u0"_k], v_w[L"v0"_k], v_w[L"u1"_k], v_w[L"v1"_k]});
                }
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args87) mutable -> V {
                V v_env2 = args87[0];
                V v_b = args87[1];
                V v_x = args87[2];
                V v_A = args87[3];
                V v_G = v_panes({v_b});
                V v_col = v_hotOf({v_env2, v_x});
                V sourceentry88 = v_G[L"out"_k];
                for(V entry88 : sourceentry88.each()){
                    verifyBudget();
                    V v_w = entry88;
                    if(V(v_w[L"q"_k] <= V(0))){
                        continue;
                    }
                    v_eLine({v_env2, v_G[L"g"_k], list({list({v_w[L"u0"_k], v_w[L"v0"_k]}), list({v_w[L"u1"_k], v_w[L"v0"_k]}), list({v_w[L"u1"_k], v_w[L"v1"_k]}), list({v_w[L"u0"_k], v_w[L"v1"_k]}), list({v_w[L"u0"_k], v_w[L"v0"_k]}), list({v_w[L"u1"_k], v_w[L"v0"_k]})}), v_col, (v_lineW({v_x}) * V(0.8)), (v_A * (V(1) - v_sstep({V(0.55), V(1), v_w[L"q"_k]})))});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfRovingWindow"_v, record({
        {L"name"_k, L"覗き窓"_v},
        {L"en"_k, L"Roving Window"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args89) mutable -> V {
            V v_dur = args89[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V v_it = args90[1];
            V v_p = args90[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(331)});
            V v_win = formula([=](Arguments args91) mutable -> V {
                V v_b = args91[0];
                V v_g = v_uv({v_it, v_b});
                V v_w0 = minimum({v_clamp({(v_g[L"L"_k] * V(0.28)), (v_size * V(0.9)), (v_size * V(2.6))}), (v_g[L"L"_k] * V(0.6))});
                V v_t1 = v_ioCubic({(v_p / V(0.5))});
                V v_t2 = v_ioCubic({((v_p - V(0.5)) / V(0.5))});
                V v_a = (V(v_p < V(0.5)) ? v_lerp({(-v_w0), (v_g[L"L"_k] - v_w0), v_t1}) : v_lerp({(v_g[L"L"_k] - v_w0), V(0), v_t2}));
                V v_z = (V(v_p < V(0.5)) ? (v_a + v_w0) : v_g[L"L"_k]);
                (v_a = maximum({V(0), v_a}));
                (v_z = minimum({v_g[L"L"_k], v_z}));
                return record({{L"g"_k, v_g}, {L"u0"_k, (V(v_dir > V(0)) ? (v_g[L"U0"_k] + v_a) : (v_g[L"U1"_k] - v_z))}, {L"u1"_k, (V(v_dir > V(0)) ? (v_g[L"U0"_k] + v_z) : (v_g[L"U1"_k] - v_a))}});
            });
            v_clipLocal({v_it, formula([=](Arguments args92) mutable -> V {
                V v_ctx = args92[0];
                V v_b = args92[1];
                V v_G = v_win({v_b});
                v_rectUV({v_ctx, v_G[L"g"_k], v_G[L"u0"_k], v_G[L"g"_k][L"V0"_k], v_G[L"u1"_k], v_G[L"g"_k][L"V1"_k]});
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args93) mutable -> V {
                V v_env2 = args93[0];
                V v_b = args93[1];
                V v_x = args93[2];
                V v_A = args93[3];
                V v_G = v_win({v_b});
                V v_g = v_G[L"g"_k];
                V v_a = (v_A * (V(1) - v_sstep({V(0.78), V(1), v_p})));
                if(V((v_G[L"u1"_k] - v_G[L"u0"_k]) < V(1))){
                    return V{};
                }
                v_eLine({v_env2, v_g, list({list({v_G[L"u0"_k], v_g[L"V0"_k]}), list({v_G[L"u1"_k], v_g[L"V0"_k]}), list({v_G[L"u1"_k], v_g[L"V1"_k]}), list({v_G[L"u0"_k], v_g[L"V1"_k]}), list({v_G[L"u0"_k], v_g[L"V0"_k]}), list({v_G[L"u1"_k], v_g[L"V0"_k]})}), v_hotOf({v_env2, v_x}), v_lineW({v_x}), v_a});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfStaircase"_v, record({
        {L"name"_k, L"階段ワイプ"_v},
        {L"en"_k, L"Staircase"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args94) mutable -> V {
            V v_env = args94[0];
            V v_it = args94[1];
            V v_p = args94[2];
            V v_size = v_it[L"size"_k];
            V v_rev = V(v_dirOf({v_env, V(341)}) < V(0));
            V v_up = V(v_dirOf({v_env, V(342)}) < V(0));
            V v_s = V(0.75);
            V v_cols = formula([=](Arguments args95) mutable -> V {
                V v_b = args95[0];
                V v_g = v_uv({v_it, v_b});
                V v_N = v_clamp({round((v_g[L"L"_k] / (v_size * V(0.62)))), V(4), V(14)});
                V v_w = (v_g[L"L"_k] / v_N);
                V v_out = list({});
                for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                    verifyBudget();
                    v_out.invoke(L"push"_k, {record({{L"u0"_k, (v_g[L"U0"_k] + (v_k * v_w))}, {L"u1"_k, (v_g[L"U0"_k] + ((v_k + V(1)) * v_w))}, {L"f"_k, v_ioCubic({v_clamp({((v_p * (V(1) + v_s)) - ((v_s * (v_rev ? ((v_N - V(1)) - v_k) : v_k)) / (v_N - V(1))))})})}})});
                }
                return record({{L"g"_k, v_g}, {L"out"_k, v_out}});
            });
            v_clipLocal({v_it, formula([=](Arguments args96) mutable -> V {
                V v_ctx = args96[0];
                V v_b = args96[1];
                V v_G = v_cols({v_b});
                V v_g = v_G[L"g"_k];
                V sourceentry97 = v_G[L"out"_k];
                for(V entry97 : sourceentry97.each()){
                    verifyBudget();
                    V v_c = entry97;
                    if(V(v_c[L"f"_k] > V(0))){
                        if(v_up){
                            v_rectUV({v_ctx, v_g, v_c[L"u0"_k], (v_g[L"V1"_k] - (v_g[L"T"_k] * v_c[L"f"_k])), (v_c[L"u1"_k] + V(0.6)), (v_g[L"V1"_k] + v_g[L"big"_k])});
                        }else{
                            v_rectUV({v_ctx, v_g, v_c[L"u0"_k], (v_g[L"V0"_k] - v_g[L"big"_k]), (v_c[L"u1"_k] + V(0.6)), (v_g[L"V0"_k] + (v_g[L"T"_k] * v_c[L"f"_k]))});
                        }
                    }
                }
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args98) mutable -> V {
                V v_env2 = args98[0];
                V v_b = args98[1];
                V v_x = args98[2];
                V v_A = args98[3];
                V v_G = v_cols({v_b});
                V v_g = v_G[L"g"_k];
                V v_t = v_lineW({v_x});
                V v_col = v_hotOf({v_env2, v_x});
                V sourceentry99 = v_G[L"out"_k];
                for(V entry99 : sourceentry99.each()){
                    verifyBudget();
                    V v_c = entry99;
                    if(([&](V t)->V{return bool(t) ? t : V(v_c[L"f"_k] >= V(1));})(V(v_c[L"f"_k] <= V(0)))){
                        continue;
                    }
                    V v_v = (v_up ? (v_g[L"V1"_k] - (v_g[L"T"_k] * v_c[L"f"_k])) : (v_g[L"V0"_k] + (v_g[L"T"_k] * v_c[L"f"_k])));
                    v_eRect({v_env2, v_g, v_c[L"u0"_k], (v_v - (v_t / V(2))), v_c[L"u1"_k], (v_v + (v_t / V(2))), v_col, (v_A * minimum({V(1), (v_c[L"f"_k] * V(6)), ((V(1) - v_c[L"f"_k]) * V(6))}))});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfQuadRelay"_v, record({
        {L"name"_k, L"四分割リレー"_v},
        {L"en"_k, L"Quad Relay"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args100) mutable -> V {
            V v_dur = args100[0];
            return v_clamp({(v_dur * V(0.45)), V(0.22), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args101) mutable -> V {
            V v_env = args101[0];
            V v_it = args101[1];
            V v_p = args101[2];
            V v_flip = V(v_dirOf({v_env, V(351)}) < V(0));
            V v_quads = formula([=](Arguments args102) mutable -> V {
                V v_b = args102[0];
                V v_g0 = v_uv({v_it, v_b});
                V v_g = (v_flip ? assign({record(), v_g0, record({{L"V0"_k, v_g0[L"V1"_k]}, {L"V1"_k, v_g0[L"V0"_k]}})}) : v_g0);
                V v_out = list({});
                V v_e = formula([=](Arguments args103) mutable -> V {
                    V v_k = args103[0];
                    return v_ioCubic({v_clamp({((v_p - (v_k * V(0.22))) / V(0.34))})});
                });
                V v_U = list({v_g[L"U0"_k], v_g[L"uc"_k], v_g[L"U1"_k]});
                V v_V = list({v_g[L"V0"_k], v_g[L"vc"_k], v_g[L"V1"_k]});
                v_out.invoke(L"push"_k, {record({{L"e"_k, v_e({V(0)})}, {L"r"_k, list({v_U[V(0)], v_lerp({v_U[V(0)], v_U[V(1)], v_e({V(0)})}), v_V[V(0)], v_V[V(1)]})}, {L"bar"_k, L"u"_v}})});
                v_out.invoke(L"push"_k, {record({{L"e"_k, v_e({V(1)})}, {L"r"_k, list({v_U[V(1)], v_U[V(2)], v_V[V(0)], v_lerp({v_V[V(0)], v_V[V(1)], v_e({V(1)})})})}, {L"bar"_k, L"v"_v}})});
                v_out.invoke(L"push"_k, {record({{L"e"_k, v_e({V(2)})}, {L"r"_k, list({v_U[V(2)], v_lerp({v_U[V(2)], v_U[V(1)], v_e({V(2)})}), v_V[V(2)], v_V[V(1)]})}, {L"bar"_k, L"u"_v}})});
                v_out.invoke(L"push"_k, {record({{L"e"_k, v_e({V(3)})}, {L"r"_k, list({v_U[V(1)], v_U[V(0)], v_V[V(2)], v_lerp({v_V[V(2)], v_V[V(1)], v_e({V(3)})})})}, {L"bar"_k, L"v"_v}})});
                return record({{L"g"_k, v_g0}, {L"out"_k, v_out}});
            });
            V v_norm = formula([=](Arguments args104) mutable -> V {
                V v_r = args104[0];
                return list({minimum({v_r[V(0)], v_r[V(1)]}), maximum({v_r[V(0)], v_r[V(1)]}), minimum({v_r[V(2)], v_r[V(3)]}), maximum({v_r[V(2)], v_r[V(3)]})});
            });
            v_clipLocal({v_it, formula([=](Arguments args105) mutable -> V {
                V v_ctx = args105[0];
                V v_b = args105[1];
                V v_G = v_quads({v_b});
                V sourceentry106 = v_G[L"out"_k];
                for(V entry106 : sourceentry106.each()){
                    verifyBudget();
                    V v_q = entry106;
                    if(V(v_q[L"e"_k] <= V(0))){
                        continue;
                    }
                    V v_r = v_norm({v_q[L"r"_k]});
                    v_rectUV({v_ctx, v_G[L"g"_k], (v_r[V(0)] - V(0.4)), (v_r[V(2)] - V(0.4)), (v_r[V(1)] + V(0.4)), (v_r[V(3)] + V(0.4))});
                }
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args107) mutable -> V {
                V v_env2 = args107[0];
                V v_b = args107[1];
                V v_x = args107[2];
                V v_A = args107[3];
                V v_G = v_quads({v_b});
                V v_t = (v_lineW({v_x}) * V(1.3));
                V v_col = v_hotOf({v_env2, v_x});
                V sourceentry108 = v_G[L"out"_k];
                for(V entry108 : sourceentry108.each()){
                    verifyBudget();
                    V v_q = entry108;
                    if(([&](V t)->V{return bool(t) ? t : V(v_q[L"e"_k] >= V(1));})(V(v_q[L"e"_k] <= V(0)))){
                        continue;
                    }
                    V v_r = v_norm({v_q[L"r"_k]});
                    if(V(v_q[L"bar"_k] == L"u"_v)){
                        v_eRect({v_env2, v_G[L"g"_k], (v_q[L"r"_k][V(1)] - (v_t / V(2))), v_r[V(2)], (v_q[L"r"_k][V(1)] + (v_t / V(2))), v_r[V(3)], v_col, v_A});
                    }else{
                        v_eRect({v_env2, v_G[L"g"_k], v_r[V(0)], (v_q[L"r"_k][V(3)] - (v_t / V(2))), v_r[V(1)], (v_q[L"r"_k][V(3)] + (v_t / V(2))), v_col, v_A});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfWiper"_v, record({
        {L"name"_k, L"ワイパー"_v},
        {L"en"_k, L"Wiper"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args109) mutable -> V {
            V v_dur = args109[0];
            return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args110) mutable -> V {
            V v_env = args110[0];
            V v_it = args110[1];
            V v_p = args110[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(361)});
            V v_e = v_ioCubic({(v_p / V(0.94))});
            V v_geo = formula([=](Arguments args111) mutable -> V {
                V v_b = args111[0];
                V v_g = v_uv({v_it, v_b});
                V v_d = ((v_g[L"T"_k] * V(0.55)) + (v_size * V(0.5)));
                V v_pv = (v_g[L"V1"_k] + v_d);
                V v_aL = (V(std::atan2(((-v_d)).number(), (((-v_g[L"L"_k]) / V(2))).number())) - V(0.03));
                V v_aR = (V(std::atan2(((-v_d)).number(), ((v_g[L"L"_k] / V(2))).number())) + V(0.03));
                V v_A0 = (V(v_dir > V(0)) ? v_aL : v_aR);
                V v_A1 = (V(v_dir > V(0)) ? v_aR : v_aL);
                return record({{L"g"_k, v_g}, {L"pv"_k, v_pv}, {L"A0"_k, v_A0}, {L"a"_k, v_lerp({v_A0, v_A1, v_e})}, {L"R"_k, (V(std::hypot(((v_g[L"L"_k] / V(2))).number(), ((v_g[L"T"_k] + v_d)).number())) * V(1.04))}});
            });
            v_clipLocal({v_it, formula([=](Arguments args112) mutable -> V {
                V v_ctx = args112[0];
                V v_b = args112[1];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_n = maximum({V(2), V(std::ceil(((V(std::abs(((v_G[L"a"_k] - v_G[L"A0"_k])).number())) / V(0.05))).number()))});
                V v_pts = list({list({v_g[L"uc"_k], v_G[L"pv"_k]})});
                for(V v_k = V(0); V(v_k <= v_n); (v_k++)){
                    verifyBudget();
                    V v_a = v_lerp({v_G[L"A0"_k], v_G[L"a"_k], (v_k / v_n)});
                    v_pts.invoke(L"push"_k, {list({(v_g[L"uc"_k] + ((V(std::cos((v_a).number())) * v_G[L"R"_k]) * V(1.02))), (v_G[L"pv"_k] + ((V(std::sin((v_a).number())) * v_G[L"R"_k]) * V(1.02)))})});
                }
                v_polyUV({v_ctx, v_g, v_pts});
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args113) mutable -> V {
                V v_env2 = args113[0];
                V v_b = args113[1];
                V v_x = args113[2];
                V v_A = args113[3];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                V v_a = ((v_A * v_clamp({(v_p * V(10))})) * (V(1) - v_sstep({V(0.82), V(0.98), v_p})));
                V v_col = v_hotOf({v_env2, v_x});
                v_eLine({v_env2, v_g, list({list({v_g[L"uc"_k], v_G[L"pv"_k]}), list({(v_g[L"uc"_k] + (V(std::cos((v_G[L"a"_k]).number())) * v_G[L"R"_k])), (v_G[L"pv"_k] + (V(std::sin((v_G[L"a"_k]).number())) * v_G[L"R"_k]))})}), v_col, (v_lineW({v_x}) * V(1.6)), v_a});
                V item114 = v_P2({v_g, v_g[L"uc"_k], v_G[L"pv"_k]});
                V v_cx = item114[0u];
                V v_cy = item114[1u];
                v_env2.invoke(L"circle"_k, {v_cx, v_cy, (v_lineW({v_x}) * V(2.2)), v_col, V(nullptr), V(1), v_a, V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfSpiral"_v, record({
        {L"name"_k, L"渦巻き窓"_v},
        {L"en"_k, L"Spiral Slit"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args115) mutable -> V {
            V v_dur = args115[0];
            return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args116) mutable -> V {
            V v_env = args116[0];
            V v_it = args116[1];
            V v_p = args116[2];
            V v_dir = v_dirOf({v_env, V(371)});
            V v_th0 = (root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(372)}) * v_TAU);
            V v_turns = V(3);
            V v_eL = v_oCubic({(v_p / V(0.7))});
            V v_eW = v_ioCubic({((v_p - V(0.3)) / V(0.7))});
            V v_geo = formula([=](Arguments args117) mutable -> V {
                V v_b = args117[0];
                V v_g = v_uv({v_it, v_b});
                V v_kx = v_clamp({(v_g[L"L"_k] / v_g[L"T"_k]), V(1), V(3.2)});
                V v_Rm = (V(std::hypot((((v_g[L"L"_k] / V(2)) / v_kx)).number(), ((v_g[L"T"_k] / V(2))).number())) + V(1));
                V v_pitch = (v_Rm / v_turns);
                return record({{L"g"_k, v_g}, {L"kx"_k, v_kx}, {L"pitch"_k, v_pitch}, {L"tm"_k, ((v_TAU * v_turns) * v_eL)}, {L"hw"_k, (v_pitch * v_lerp({V(0.15), V(1.02), v_eW}))}});
            });
            V v_at = formula([=](Arguments args118) mutable -> V {
                V v_G = args118[0];
                V v_th = args118[1];
                V v_r = args118[2];
                return list({(v_G[L"g"_k][L"uc"_k] + ((V(std::cos(((v_th0 + (v_dir * v_th))).number())) * v_r) * v_G[L"kx"_k])), (v_G[L"g"_k][L"vc"_k] + (V(std::sin(((v_th0 + (v_dir * v_th))).number())) * v_r))});
            });
            v_clipLocal({v_it, formula([=](Arguments args119) mutable -> V {
                V v_ctx = args119[0];
                V v_b = args119[1];
                V v_G = v_geo({v_b});
                if(V(v_G[L"tm"_k] <= V(0.02))){
                    return V{};
                }
                V v_n = maximum({V(3), V(std::ceil(((v_G[L"tm"_k] / V(0.17))).number()))});
                V v_o = list({});
                V v_i = list({});
                for(V v_k = V(0); V(v_k <= v_n); (v_k++)){
                    verifyBudget();
                    V v_th = ((v_G[L"tm"_k] * v_k) / v_n);
                    V v_r = ((v_G[L"pitch"_k] * v_th) / v_TAU);
                    v_o.invoke(L"push"_k, {v_at({v_G, v_th, (v_r + v_G[L"hw"_k])})});
                    v_i.invoke(L"push"_k, {v_at({v_G, v_th, maximum({V(0), (v_r - v_G[L"hw"_k])})})});
                }
                v_polyUV({v_ctx, v_G[L"g"_k], v_o.invoke(L"concat"_k, {v_i.invoke(L"reverse"_k)})});
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args120) mutable -> V {
                V v_env2 = args120[0];
                V v_b = args120[1];
                V v_x = args120[2];
                V v_A = args120[3];
                V v_G = v_geo({v_b});
                V v_a = (v_A * (V(1) - v_sstep({V(0.35), V(0.8), v_p})));
                if(([&](V t)->V{return bool(t) ? t : V(v_G[L"tm"_k] <= V(0.05));})(V(v_a <= V(0.01)))){
                    return V{};
                }
                V v_n = maximum({V(3), V(std::ceil(((v_G[L"tm"_k] / V(0.17))).number()))});
                V v_pts = list({});
                for(V v_k = V(0); V(v_k <= v_n); (v_k++)){
                    verifyBudget();
                    V v_th = ((v_G[L"tm"_k] * v_k) / v_n);
                    v_pts.invoke(L"push"_k, {v_at({v_G, v_th, ((v_G[L"pitch"_k] * v_th) / v_TAU)})});
                }
                v_eLine({v_env2, v_G[L"g"_k], v_pts, v_hotOf({v_env2, v_x}), (v_lineW({v_x}) * V(0.7)), v_a});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfCrossOpen"_v, record({
        {L"name"_k, L"十字びらき"_v},
        {L"en"_k, L"Cross Open"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args121) mutable -> V {
            V v_env = args121[0];
            V v_it = args121[1];
            V v_p = args121[2];
            V v_e1 = v_ioCubic({v_p});
            V v_e2 = v_ioCubic({((v_p * V(1.15)) - V(0.15))});
            V v_geo = formula([=](Arguments args122) mutable -> V {
                V v_b = args122[0];
                V v_g = v_uv({v_it, v_b});
                return record({{L"g"_k, v_g}, {L"hu"_k, (((v_g[L"L"_k] / V(2)) + V(0.5)) * v_e2)}, {L"hv"_k, (((v_g[L"T"_k] / V(2)) + V(0.5)) * v_e1)}});
            });
            v_clipLocal({v_it, formula([=](Arguments args123) mutable -> V {
                V v_ctx = args123[0];
                V v_b = args123[1];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - V(1)), (v_g[L"vc"_k] - v_G[L"hv"_k]), (v_g[L"U1"_k] + V(1)), (v_g[L"vc"_k] + v_G[L"hv"_k])});
                v_rectUV({v_ctx, v_g, (v_g[L"uc"_k] - v_G[L"hu"_k]), (v_g[L"V0"_k] - V(1)), (v_g[L"uc"_k] + v_G[L"hu"_k]), (v_g[L"V1"_k] + V(1))});
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args124) mutable -> V {
                V v_env2 = args124[0];
                V v_b = args124[1];
                V v_x = args124[2];
                V v_A = args124[3];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                V v_a = ((v_A * v_clamp({(v_p * V(8))})) * (V(1) - v_sstep({V(0.7), V(0.95), v_p})));
                V v_t = v_lineW({v_x});
                V v_col = v_hotOf({v_env2, v_x});
                V v_arm = (v_it[L"size"_k] * V(0.22));
                V sourceentry125 = list({(-V(1)), V(1)});
                for(V entry125 : sourceentry125.each()){
                    verifyBudget();
                    V v_su = entry125;
                    V sourceentry126 = list({(-V(1)), V(1)});
                    for(V entry126 : sourceentry126.each()){
                        verifyBudget();
                        V v_sv = entry126;
                        V v_u = (v_g[L"uc"_k] + (v_su * v_G[L"hu"_k]));
                        V v_v = (v_g[L"vc"_k] + (v_sv * v_G[L"hv"_k]));
                        v_eRect({v_env2, v_g, minimum({v_u, (v_u + (v_su * v_arm))}), (v_v - (v_t / V(2))), maximum({v_u, (v_u + (v_su * v_arm))}), (v_v + (v_t / V(2))), v_col, v_a});
                        v_eRect({v_env2, v_g, (v_u - (v_t / V(2))), minimum({v_v, (v_v + (v_sv * v_arm))}), (v_u + (v_t / V(2))), maximum({v_v, (v_v + (v_sv * v_arm))}), v_col, v_a});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfClosingHole"_v, record({
        {L"name"_k, L"閉じる穴"_v},
        {L"en"_k, L"Closing Hole"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args127) mutable -> V {
            V v_dur = args127[0];
            return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args128) mutable -> V {
            V v_env = args128[0];
            V v_it = args128[1];
            V v_p = args128[2];
            V v_size = v_it[L"size"_k];
            V v_e = ((V(0.5) * v_oCubic({v_p})) + (V(0.5) * v_ioCubic({v_p})));
            V v_geo = formula([=](Arguments args129) mutable -> V {
                V v_b = args129[0];
                return record({{L"rx"_k, ((((v_b[L"w"_k] / V(2)) * V(1.42)) + V(2)) * (V(1) - v_e))}, {L"ry"_k, ((((v_b[L"h"_k] / V(2)) * V(1.42)) + V(2)) * (V(1) - v_e))}});
            });
            v_clipLocal({v_it, formula([=](Arguments args130) mutable -> V {
                V v_ctx = args130[0];
                V v_b = args130[1];
                V v_G = v_geo({v_b});
                V v_big = (((v_size * V(40)) + v_b[L"w"_k]) + v_b[L"h"_k]);
                if(V(v_p <= V(0))){
                    return V{};
                }
                v_ctx.invoke(L"rect"_k, {(v_b[L"cx"_k] - v_big), (v_b[L"cy"_k] - v_big), (v_big * V(2)), (v_big * V(2))});
                if(([&](V t)->V{return bool(t) ? V(v_G[L"ry"_k] > V(0.3)) : t;})(V(v_G[L"rx"_k] > V(0.3)))){
                    v_ctx.invoke(L"moveTo"_k, {(v_b[L"cx"_k] + v_G[L"rx"_k]), v_b[L"cy"_k]});
                    v_ctx.invoke(L"ellipse"_k, {v_b[L"cx"_k], v_b[L"cy"_k], v_G[L"rx"_k], v_G[L"ry"_k], V(0), V(0), v_TAU, V(true)});
                }
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args131) mutable -> V {
                V v_env2 = args131[0];
                V v_b = args131[1];
                V v_x = args131[2];
                V v_A = args131[3];
                V v_G = v_geo({v_b});
                V v_a = ((v_A * v_clamp({(v_p * V(3.5))})) * (V(1) - v_sstep({V(0.75), V(1), v_p})));
                if(([&](V t)->V{return bool(t) ? t : V(v_G[L"ry"_k] < V(1));})(([&](V t)->V{return bool(t) ? t : V(v_G[L"rx"_k] < V(1));})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_env2[L"pass"_k] != L"main"_v))))){
                    return V{};
                }
                V v_ctx = v_env2[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                (v_ctx.at(L"strokeStyle"_k) = v_hotOf({v_env2, v_x}));
                (v_ctx.at(L"lineWidth"_k) = (v_lineW({v_x}) * V(0.8)));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {v_b[L"cx"_k], v_b[L"cy"_k], v_G[L"rx"_k], v_G[L"ry"_k], V(0), V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfWeave"_v, record({
        {L"name"_k, L"織り目"_v},
        {L"en"_k, L"Weave"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args132) mutable -> V {
            V v_dur = args132[0];
            return v_clamp({(v_dur * V(0.48)), V(0.24), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args133) mutable -> V {
            V v_env = args133[0];
            V v_it = args133[1];
            V v_p = args133[2];
            V v_size = v_it[L"size"_k];
            V v_x1 = v_ioCubic({(v_p / V(0.55))});
            V v_x2 = v_ioCubic({((v_p - V(0.1)) / V(0.55))});
            V v_d = v_lerp({V(0.42), V(1), v_ioCubic({((v_p - V(0.5)) / V(0.5))})});
            v_clipLocal({v_it, formula([=](Arguments args134) mutable -> V {
                V v_ctx = args134[0];
                V v_b = args134[1];
                V v_g = v_uv({v_it, v_b});
                V v_nH = v_clamp({round((v_g[L"T"_k] / (v_size * V(0.34)))), V(3), V(12)});
                V v_ph = (v_g[L"T"_k] / v_nH);
                V v_nV = v_clamp({round((v_g[L"L"_k] / (v_size * V(0.34)))), V(3), V(44)});
                V v_pw = (v_g[L"L"_k] / v_nV);
                if(V(v_x1 > V(0))){
                    for(V v_j = V(0); V(v_j < v_nH); (v_j++)){
                        verifyBudget();
                        V v_c = (v_g[L"V0"_k] + ((v_j + V(0.5)) * v_ph));
                        V v_hw = (((v_ph * v_d) / V(2)) + V(0.4));
                        if((v_j % V(2))){
                            v_rectUV({v_ctx, v_g, (v_g[L"U1"_k] - (v_g[L"L"_k] * v_x1)), (v_c - v_hw), (v_g[L"U1"_k] + V(1)), (v_c + v_hw)});
                        }else{
                            v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - V(1)), (v_c - v_hw), (v_g[L"U0"_k] + (v_g[L"L"_k] * v_x1)), (v_c + v_hw)});
                        }
                    }
                }
                if(V(v_x2 > V(0))){
                    for(V v_k = V(0); V(v_k < v_nV); (v_k++)){
                        verifyBudget();
                        V v_c = (v_g[L"U0"_k] + ((v_k + V(0.5)) * v_pw));
                        V v_hw = (((v_pw * v_d) / V(2)) + V(0.4));
                        if((v_k % V(2))){
                            v_rectUV({v_ctx, v_g, (v_c - v_hw), (v_g[L"V1"_k] - (v_g[L"T"_k] * v_x2)), (v_c + v_hw), (v_g[L"V1"_k] + V(1))});
                        }else{
                            v_rectUV({v_ctx, v_g, (v_c - v_hw), (v_g[L"V0"_k] - V(1)), (v_c + v_hw), (v_g[L"V0"_k] + (v_g[L"T"_k] * v_x2))});
                        }
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfPassingWipes"_v, record({
        {L"name"_k, L"すれ違いワイプ"_v},
        {L"en"_k, L"Passing Wipes"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args135) mutable -> V {
            V v_env = args135[0];
            V v_it = args135[1];
            V v_p = args135[2];
            V v_dir = v_dirOf({v_env, V(381)});
            V v_e = v_ioCubic({v_p});
            V v_geo = formula([=](Arguments args136) mutable -> V {
                V v_b = args136[0];
                V v_g = v_uv({v_it, v_b});
                return record({{L"g"_k, v_g}, {L"a"_k, (V(v_dir > V(0)) ? (v_g[L"U0"_k] + (v_g[L"L"_k] * v_e)) : (v_g[L"U1"_k] - (v_g[L"L"_k] * v_e)))}, {L"z"_k, (V(v_dir > V(0)) ? (v_g[L"U1"_k] - (v_g[L"L"_k] * v_e)) : (v_g[L"U0"_k] + (v_g[L"L"_k] * v_e)))}});
            });
            v_clipLocal({v_it, formula([=](Arguments args137) mutable -> V {
                V v_ctx = args137[0];
                V v_b = args137[1];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                if(V(v_e <= V(0))){
                    return V{};
                }
                v_rectUV({v_ctx, v_g, (V(v_dir > V(0)) ? (v_g[L"U0"_k] - v_g[L"big"_k]) : v_G[L"a"_k]), (v_g[L"V0"_k] - v_g[L"big"_k]), (V(v_dir > V(0)) ? v_G[L"a"_k] : (v_g[L"U1"_k] + v_g[L"big"_k])), (v_g[L"vc"_k] + V(0.4))});
                v_rectUV({v_ctx, v_g, (V(v_dir > V(0)) ? v_G[L"z"_k] : (v_g[L"U0"_k] - v_g[L"big"_k])), v_g[L"vc"_k], (V(v_dir > V(0)) ? (v_g[L"U1"_k] + v_g[L"big"_k]) : v_G[L"z"_k]), (v_g[L"V1"_k] + v_g[L"big"_k])});
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args138) mutable -> V {
                V v_env2 = args138[0];
                V v_b = args138[1];
                V v_x = args138[2];
                V v_A = args138[3];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                V v_t = (maximum({V(4), (v_it[L"size"_k] * V(0.07))}) / V(2));
                V v_col = v_hotOf({v_env2, v_x});
                V v_a = (v_A * v_clamp({(v_p * V(12))}));
                v_eRect({v_env2, v_g, (v_G[L"a"_k] - v_t), v_g[L"V0"_k], (v_G[L"a"_k] + v_t), v_g[L"vc"_k], v_col, v_a});
                v_eRect({v_env2, v_g, (v_G[L"z"_k] - v_t), v_g[L"vc"_k], (v_G[L"z"_k] + v_t), v_g[L"V1"_k], v_col, v_a});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfPrintHead"_v, record({
        {L"name"_k, L"印字ヘッド"_v},
        {L"en"_k, L"Print Head"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, formula([=](Arguments args139) mutable -> V {
            V v_dur = args139[0];
            return v_clamp({(v_dur * V(0.5)), V(0.28), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args140) mutable -> V {
            V v_env = args140[0];
            V v_it = args140[1];
            V v_p = args140[2];
            V v_size = v_it[L"size"_k];
            V v_first = v_dirOf({v_env, V(391)});
            V v_rows = formula([=](Arguments args141) mutable -> V {
                V v_b = args141[0];
                V v_g = v_uv({v_it, v_b});
                V v_N = v_clamp({round((v_g[L"T"_k] / (v_size * V(0.36)))), V(3), V(8)});
                V v_h = (v_g[L"T"_k] / v_N);
                V v_out = list({});
                for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                    verifyBudget();
                    V v_q = v_clamp({((v_p * v_N) - v_k)});
                    V v_e = v_E[L"inOutSine"_k]({v_q});
                    V v_d = (((v_k % V(2)) ? (-V(1)) : V(1)) * v_first);
                    v_out.invoke(L"push"_k, {record({{L"q"_k, v_q}, {L"v0"_k, (v_g[L"V0"_k] + (v_k * v_h))}, {L"v1"_k, (v_g[L"V0"_k] + ((v_k + V(1)) * v_h))}, {L"edge"_k, (V(v_d > V(0)) ? (v_g[L"U0"_k] + (v_g[L"L"_k] * v_e)) : (v_g[L"U1"_k] - (v_g[L"L"_k] * v_e)))}, {L"d"_k, v_d}})});
                }
                return record({{L"g"_k, v_g}, {L"out"_k, v_out}});
            });
            v_clipLocal({v_it, formula([=](Arguments args142) mutable -> V {
                V v_ctx = args142[0];
                V v_b = args142[1];
                V v_G = v_rows({v_b});
                V v_g = v_G[L"g"_k];
                V sourceentry143 = v_G[L"out"_k];
                for(V entry143 : sourceentry143.each()){
                    verifyBudget();
                    V v_r = entry143;
                    if(V(v_r[L"q"_k] > V(0))){
                        v_rectUV({v_ctx, v_g, (V(v_r[L"d"_k] > V(0)) ? (v_g[L"U0"_k] - V(1)) : v_r[L"edge"_k]), (v_r[L"v0"_k] - V(0.4)), (V(v_r[L"d"_k] > V(0)) ? v_r[L"edge"_k] : (v_g[L"U1"_k] + V(1))), (v_r[L"v1"_k] + V(0.4))});
                    }
                }
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args144) mutable -> V {
                V v_env2 = args144[0];
                V v_b = args144[1];
                V v_x = args144[2];
                V v_A = args144[3];
                V v_G = v_rows({v_b});
                V v_hw = (v_size * V(0.11));
                V v_col = v_hotOf({v_env2, v_x});
                V sourceentry145 = v_G[L"out"_k];
                for(V entry145 : sourceentry145.each()){
                    verifyBudget();
                    V v_r = entry145;
                    if(([&](V t)->V{return bool(t) ? V(v_r[L"q"_k] < V(1)) : t;})(V(v_r[L"q"_k] > V(0)))){
                        v_eRect({v_env2, v_G[L"g"_k], (v_r[L"edge"_k] - v_hw), (v_r[L"v0"_k] - (v_size * V(0.04))), (v_r[L"edge"_k] + v_hw), (v_r[L"v1"_k] + (v_size * V(0.04))), v_col, v_A});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfTwoFields"_v, record({
        {L"name"_k, L"二版合わせ"_v},
        {L"en"_k, L"Two Fields"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slice"_v},
        {L"inDur"_k, formula([=](Arguments args146) mutable -> V {
            V v_dur = args146[0];
            return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args147) mutable -> V {
            V v_env = args147[0];
            V v_it = args147[1];
            V v_p = args147[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(401)});
            V v_b0 = v_box({v_it});
            V v_g0 = v_uv({v_it, v_b0});
            V v_D = ((v_size * V(1.4)) + (v_g0[L"L"_k] * V(0.18)));
            V v_field = formula([=](Arguments args148) mutable -> V {
                V v_f = args148[0];
                return formula([=](Arguments args149) mutable -> V {
                    V v_ctx = args149[0];
                    V v_g = args149[1];
                    V v_b = args149[2];
                    V v_ov = args149[3];
                    V v_hr = maximum({(v_size * V(0.075)), V(3), (v_g[L"T"_k] / V(120))});
                    V v_n = V(std::ceil(((v_g[L"T"_k] / v_hr)).number()));
                    for(V v_k = v_f; V(v_k < v_n); (v_k += V(2))){
                        verifyBudget();
                        v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_g[L"big"_k]), ((v_g[L"V0"_k] + (v_k * v_hr)) - (V(v_k < V(2)) ? v_g[L"big"_k] : V(0))), (v_g[L"U1"_k] + v_g[L"big"_k]), (((v_g[L"V0"_k] + ((v_k + V(1)) * v_hr)) + (v_ov * V(0.5))) + (V(v_k >= (v_n - V(2))) ? v_g[L"big"_k] : V(0)))});
                    }
                    return {};
                });
            });
            v_parts({v_it, list({record({{L"fixed"_k, V(true)}, {L"clip"_k, v_field({V(0)})}, {L"du"_k, (((-v_dir) * v_D) * (V(1) - v_oQuart({(v_p / V(0.66))})))}, {L"a"_k, v_clamp({(v_p * V(6))})}}), record({{L"fixed"_k, V(true)}, {L"clip"_k, v_field({V(1)})}, {L"du"_k, ((v_dir * v_D) * (V(1) - v_oQuart({((v_p - V(0.3)) / V(0.7))})))}, {L"a"_k, v_clamp({((v_p - V(0.3)) * V(6))})}})})});
            return {};
        })}
    })});
    v_reg({L"xfThreeTier"_v, record({
        {L"name"_k, L"三段ずれ"_v},
        {L"en"_k, L"Three-Tier Slip"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"slice"_v},
        {L"inDur"_k, formula([=](Arguments args150) mutable -> V {
            V v_dur = args150[0];
            return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args151) mutable -> V {
            V v_env = args151[0];
            V v_it = args151[1];
            V v_p = args151[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(411)});
            V v_D = (v_size * V(1.7));
            V v_list = list({});
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                V v_q = v_stg({v_p, (v_k / V(2)), V(0.3)});
                v_list.invoke(L"push"_k, {record({
                    {L"clip"_k, formula([=](Arguments args152) mutable -> V {
                        V v_ctx = args152[0];
                        V v_g = args152[1];
                        V v_b = args152[2];
                        V v_ov = args152[3];
                        return v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_g[L"big"_k]), (v_k ? (v_g[L"V0"_k] + ((v_k * v_g[L"T"_k]) / V(3))) : (v_g[L"V0"_k] - v_g[L"big"_k])), (v_g[L"U1"_k] + v_g[L"big"_k]), (V(v_k < V(2)) ? ((v_g[L"V0"_k] + (((v_k + V(1)) * v_g[L"T"_k]) / V(3))) + v_ov) : (v_g[L"V1"_k] + v_g[L"big"_k]))});
                    })},
                    {L"du"_k, ((v_dir * v_D) * v_spring({v_q, V(3.4), V(2.5)}))},
                    {L"a"_k, v_clamp({(v_q * V(5))})}
                })});
            }
            v_parts({v_it, v_list});
            return {};
        })}
    })});
    v_reg({L"xfStripSort"_v, record({
        {L"name"_k, L"帯の並べ替え"_v},
        {L"en"_k, L"Strip Sort"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"slice"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args153) mutable -> V {
            V v_dur = args153[0];
            return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args154) mutable -> V {
            V v_env = args154[0];
            V v_it = args154[1];
            V v_p = args154[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_g0 = v_uv({v_it, v_box({v_it})});
            V v_N = v_clamp({round((v_g0[L"L"_k] / (v_size * V(0.95)))), V(3), V(7)});
            V v_w = (v_g0[L"L"_k] / v_N);
            V v_sh = (V(1) + (root[L"h"_k]({v_seed, V(421)}) % (v_N - V(1))));
            V v_slot = list({});
            for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                verifyBudget();
                v_slot.invoke(L"push"_k, {((v_k + v_sh) % v_N)});
            }
            V v_sw = (root[L"h"_k]({v_seed, V(422)}) % (v_N - V(1)));
            ([&]()->V{
                V item155 = list({v_slot[(v_sw + V(1))], v_slot[v_sw]});
                v_slot.at(v_sw) = item155[0u];
                v_slot.at((v_sw + V(1))) = item155[1u];
            return {}; }());
            V v_list = list({});
            for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                verifyBudget();
                V v_q = v_stg({v_p, (v_k / (v_N - V(1))), V(0.4)});
                V v_e = v_ioCubic({v_q});
                v_list.invoke(L"push"_k, {record({
                    {L"clip"_k, formula([=](Arguments args156) mutable -> V {
                        V v_ctx = args156[0];
                        V v_g = args156[1];
                        V v_b = args156[2];
                        V v_ov = args156[3];
                        return v_rectUV({v_ctx, v_g, ((v_g[L"U0"_k] + (v_k * v_w)) - (v_k ? V(0) : v_g[L"big"_k])), (v_g[L"V0"_k] - v_g[L"big"_k]), ((v_g[L"U0"_k] + ((v_k + V(1)) * v_w)) + (V(v_k < (v_N - V(1))) ? v_ov : v_g[L"big"_k])), (v_g[L"V1"_k] + v_g[L"big"_k])});
                    })},
                    {L"du"_k, (((v_slot[v_k] - v_k) * v_w) * (V(1) - v_e))},
                    {L"dv"_k, ((((-V(std::sin(((v_PI * v_q)).number()))) * v_size) * V(0.5)) * ((v_k % V(2)) ? V(1) : (-V(1))))},
                    {L"a"_k, v_clamp({(v_p * V(7))})}
                })});
            }
            v_parts({v_it, v_list});
            return {};
        })}
    })});
    v_reg({L"xfEqualizer"_v, record({
        {L"name"_k, L"イコライザ"_v},
        {L"en"_k, L"Equalizer"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slice"_v},
        {L"inDur"_k, formula([=](Arguments args157) mutable -> V {
            V v_dur = args157[0];
            return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args158) mutable -> V {
            V v_env = args158[0];
            V v_it = args158[1];
            V v_p = args158[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_g0 = v_uv({v_it, v_box({v_it})});
            V v_N = v_clamp({round((v_g0[L"L"_k] / (v_size * V(0.5)))), V(4), V(14)});
            V v_w = (v_g0[L"L"_k] / v_N);
            V v_list = list({});
            for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                verifyBudget();
                V v_q = v_stg({v_p, root[L"r"_k]({v_seed, v_k, V(431)}), V(0.5)});
                v_list.invoke(L"push"_k, {record({
                    {L"fixed"_k, V(true)},
                    {L"a"_k, (V(v_q > V(0)) ? V(1) : V(0))},
                    {L"clip"_k, formula([=](Arguments args159) mutable -> V {
                        V v_ctx = args159[0];
                        V v_g = args159[1];
                        V v_b = args159[2];
                        V v_ov = args159[3];
                        return v_rectUV({v_ctx, v_g, ((v_g[L"U0"_k] + (v_k * v_w)) - (v_k ? V(0) : v_g[L"big"_k])), (v_g[L"V0"_k] - v_g[L"big"_k]), ((v_g[L"U0"_k] + ((v_k + V(1)) * v_w)) + (V(v_k < (v_N - V(1))) ? v_ov : v_g[L"big"_k])), v_g[L"V1"_k]});
                    })},
                    {L"dv"_k, ((v_g0[L"T"_k] + (v_size * V(0.1))) * (V(1) - v_E[L"outBack"_k]({v_q, V(1.5)})))}
                })});
            }
            v_parts({v_it, v_list});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args160) mutable -> V {
                V v_env2 = args160[0];
                V v_b = args160[1];
                V v_x = args160[2];
                V v_A = args160[3];
                V v_g = v_uv({v_x, v_b});
                V v_t = v_lineW({v_x});
                V v_hl = ((v_g[L"L"_k] / V(2)) * v_oQuart({(v_p / V(0.2))}));
                V v_a = (v_A * (V(1) - v_sstep({V(0.8), V(1), v_p})));
                v_eRect({v_env2, v_g, (v_g[L"uc"_k] - v_hl), (v_g[L"V1"_k] - (v_t / V(2))), (v_g[L"uc"_k] + v_hl), (v_g[L"V1"_k] + (v_t / V(2))), v_hotOf({v_env2, v_x}), v_a});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfDiagStrips"_v, record({
        {L"name"_k, L"斜め帯合わせ"_v},
        {L"en"_k, L"Diagonal Strips"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slice"_v},
        {L"inDur"_k, formula([=](Arguments args161) mutable -> V {
            V v_dur = args161[0];
            return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args162) mutable -> V {
            V v_env = args162[0];
            V v_it = args162[1];
            V v_p = args162[2];
            V v_size = v_it[L"size"_k];
            V v_k = (V(0.6) * v_dirOf({v_env, V(441)}));
            V v_g0 = v_uv({v_it, v_box({v_it})});
            V v_ak = ((V(std::abs((v_k).number())) * v_g0[L"T"_k]) / V(2));
            V v_lo = (v_g0[L"U0"_k] - v_ak);
            V v_hi = (v_g0[L"U1"_k] + v_ak);
            V v_N = v_clamp({round(((v_hi - v_lo) / (v_size * V(1.15)))), V(3), V(7)});
            V v_sw = ((v_hi - v_lo) / v_N);
            V v_nrm = V(std::hypot((v_k).number(), (V(1)).number()));
            V v_D = (v_g0[L"T"_k] + (v_size * V(1.4)));
            V v_list = list({});
            for(V v_j = V(0); V(v_j < v_N); (v_j++)){
                verifyBudget();
                V v_q = v_stg({v_p, (v_j / (v_N - V(1))), V(0.42)});
                V v_e = v_oQuint({v_q});
                V v_sg = ((v_j % V(2)) ? V(1) : (-V(1)));
                v_list.invoke(L"push"_k, {record({
                    {L"clip"_k, formula([=](Arguments args163) mutable -> V {
                        V v_ctx = args163[0];
                        V v_g = args163[1];
                        V v_b = args163[2];
                        V v_ov = args163[3];
                        V v_a = (v_j ? (v_lo + (v_j * v_sw)) : (v_lo - v_g[L"big"_k]));
                        V v_z = (V(v_j < (v_N - V(1))) ? ((v_lo + ((v_j + V(1)) * v_sw)) + v_ov) : (v_hi + v_g[L"big"_k]));
                        V v_Y = v_g[L"big"_k];
                        v_polyUV({v_ctx, v_g, list({list({(v_a - (v_k * v_Y)), (v_g[L"vc"_k] - v_Y)}), list({(v_z - (v_k * v_Y)), (v_g[L"vc"_k] - v_Y)}), list({(v_z + (v_k * v_Y)), (v_g[L"vc"_k] + v_Y)}), list({(v_a + (v_k * v_Y)), (v_g[L"vc"_k] + v_Y)})})});
                        return {};
                    })},
                    {L"du"_k, ((((v_sg * v_k) / v_nrm) * v_D) * (V(1) - v_e))},
                    {L"dv"_k, (((v_sg / v_nrm) * v_D) * (V(1) - v_e))},
                    {L"a"_k, v_clamp({(v_q * V(4))})}
                })});
            }
            v_parts({v_it, v_list});
            return {};
        })}
    })});
    v_reg({L"xfRingDial"_v, record({
        {L"name"_k, L"ダイヤル合わせ"_v},
        {L"en"_k, L"Ring Dial"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"spin"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args164) mutable -> V {
            V v_dur = args164[0];
            return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args165) mutable -> V {
            V v_env = args165[0];
            V v_it = args165[1];
            V v_p = args165[2];
            V v_size = v_it[L"size"_k];
            V v_n = V(4);
            V v_dir = v_dirOf({v_env, V(451)});
            V v_b0 = v_box({v_it});
            V v_Rm = ((V(std::hypot((v_b0[L"w"_k]).number(), (v_b0[L"h"_k]).number())) / V(2)) + (v_size * V(0.15)));
            V v_list = list({});
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                V v_q = v_stg({v_p, (v_j / (v_n - V(1))), V(0.4)});
                v_list.invoke(L"push"_k, {record({
                    {L"fixed"_k, V(true)},
                    {L"rot"_k, (((v_dir * ((v_j % V(2)) ? (-V(1)) : V(1))) * (V(52) - (V(9) * v_j))) * (V(1) - v_oQuint({v_q})))},
                    {L"a"_k, v_clamp({(v_q * V(4))})},
                    {L"clip"_k, formula([=](Arguments args166) mutable -> V {
                        V v_ctx = args166[0];
                        V v_g = args166[1];
                        V v_b = args166[2];
                        V v_ov = args166[3];
                        V v_r1 = (V(v_j < (v_n - V(1))) ? (((v_Rm * (v_j + V(1))) / v_n) + v_ov) : v_g[L"big"_k]);
                        V v_r0 = ((v_Rm * v_j) / v_n);
                        v_ctx.invoke(L"moveTo"_k, {(v_b[L"cx"_k] + v_r1), v_b[L"cy"_k]});
                        v_ctx.invoke(L"arc"_k, {v_b[L"cx"_k], v_b[L"cy"_k], v_r1, V(0), v_TAU});
                        if(v_j){
                            v_ctx.invoke(L"moveTo"_k, {(v_b[L"cx"_k] + v_r0), v_b[L"cy"_k]});
                            v_ctx.invoke(L"arc"_k, {v_b[L"cx"_k], v_b[L"cy"_k], v_r0, V(0), v_TAU, V(true)});
                        }
                        return {};
                    })}
                })});
            }
            v_parts({v_it, v_list});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args167) mutable -> V {
                V v_env2 = args167[0];
                V v_b = args167[1];
                V v_x = args167[2];
                V v_A = args167[3];
                V v_a = (((v_A * V(0.5)) * v_clamp({(v_p * V(8))})) * (V(1) - v_sstep({V(0.6), V(0.95), v_p})));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                for(V v_j = V(1); V(v_j < v_n); (v_j++)){
                    verifyBudget();
                    v_env2.invoke(L"circle"_k, {v_b[L"cx"_k], v_b[L"cy"_k], ((v_Rm * v_j) / v_n), V(nullptr), v_hotOf({v_env2, v_x}), (v_lineW({v_x}) * V(0.5)), v_a, V(false)});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfStackStrips"_v, record({
        {L"name"_k, L"積み帯"_v},
        {L"en"_k, L"Stacked Strips"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args168) mutable -> V {
            V v_dur = args168[0];
            return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args169) mutable -> V {
            V v_env = args169[0];
            V v_it = args169[1];
            V v_p = args169[2];
            V v_size = v_it[L"size"_k];
            V v_N = V(4);
            V v_g0 = v_uv({v_it, v_box({v_it})});
            V v_h = (v_g0[L"T"_k] / v_N);
            V v_list = list({});
            for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                verifyBudget();
                V v_q = v_stg({v_p, (((v_N - V(1)) - v_k) / (v_N - V(1))), V(0.5)});
                v_list.invoke(L"push"_k, {record({
                    {L"clip"_k, formula([=](Arguments args170) mutable -> V {
                        V v_ctx = args170[0];
                        V v_g = args170[1];
                        V v_b = args170[2];
                        V v_ov = args170[3];
                        return v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_g[L"big"_k]), (v_k ? (v_g[L"V0"_k] + (v_k * v_h)) : (v_g[L"V0"_k] - v_g[L"big"_k])), (v_g[L"U1"_k] + v_g[L"big"_k]), (V(v_k < (v_N - V(1))) ? ((v_g[L"V0"_k] + ((v_k + V(1)) * v_h)) + v_ov) : (v_g[L"V1"_k] + v_g[L"big"_k]))});
                    })},
                    {L"dv"_k, ((-(v_g0[L"T"_k] + (v_size * V(0.9)))) * (V(1) - v_bounce({v_q})))},
                    {L"a"_k, v_clamp({(v_q * V(8))})}
                })});
            }
            v_parts({v_it, v_list});
            return {};
        })}
    })});
    v_reg({L"xfUnderSweep"_v, record({
        {L"name"_k, L"下線が掃く"_v},
        {L"en"_k, L"Underline Sweep"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args171) mutable -> V {
            V v_dur = args171[0];
            return v_clamp({(v_dur * V(0.45)), V(0.22), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args172) mutable -> V {
            V v_env = args172[0];
            V v_it = args172[1];
            V v_p = args172[2];
            V v_dir = v_dirOf({v_env, V(501)});
            V v_grow = v_oQuart({(v_p / V(0.2))});
            V v_lift = v_ioCubic({((v_p - V(0.12)) / V(0.7))});
            V v_away = v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.82)) / V(0.18))})});
            V v_main = v_isMain({v_it, v_env});
            V v_lf = (v_main ? v_lift : v_ioCubic({v_p}));
            V v_barV = formula([=](Arguments args173) mutable -> V {
                V v_g = args173[0];
                return v_lerp({v_g[L"V1"_k], v_g[L"V0"_k], v_lf});
            });
            v_clipLocal({v_it, formula([=](Arguments args174) mutable -> V {
                V v_ctx = args174[0];
                V v_b = args174[1];
                V v_g = v_uv({v_it, v_b});
                if(V(v_lf > V(0))){
                    v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_g[L"big"_k]), v_barV({v_g}), (v_g[L"U1"_k] + v_g[L"big"_k]), (v_g[L"V1"_k] + v_g[L"big"_k])});
                }
                return {};
            })});
            if(V(!v_main)){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args175) mutable -> V {
                V v_env2 = args175[0];
                V v_b = args175[1];
                V v_x = args175[2];
                V v_A = args175[3];
                V v_g = v_uv({v_x, v_b});
                V v_t = maximum({V(3), (v_x[L"size"_k] * V(0.055))});
                V v_v = v_barV({v_g});
                V v_s0 = (v_g[L"L"_k] * v_away);
                V v_s1 = (v_g[L"L"_k] * v_grow);
                if(V((v_s1 - v_s0) < V(0.5))){
                    return V{};
                }
                v_eRect({v_env2, v_g, (V(v_dir > V(0)) ? (v_g[L"U0"_k] + v_s0) : (v_g[L"U1"_k] - v_s1)), (v_v - (v_t / V(2))), (V(v_dir > V(0)) ? (v_g[L"U0"_k] + v_s1) : (v_g[L"U1"_k] - v_s0)), (v_v + (v_t / V(2))), v_hotOf({v_env2, v_x}), v_A});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfTapeOff"_v, record({
        {L"name"_k, L"テープ剥がし"_v},
        {L"en"_k, L"Tape Off"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args176) mutable -> V {
            V v_dur = args176[0];
            return v_clamp({(v_dur * V(0.55)), V(0.3), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args177) mutable -> V {
            V v_env = args177[0];
            V v_it = args177[1];
            V v_p = args177[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_first = v_dirOf({v_env, V(511)});
            V v_main = v_isMain({v_it, v_env});
            V v_tapes = formula([=](Arguments args178) mutable -> V {
                V v_b = args178[0];
                V v_g = v_uv({v_it, v_b, (v_size * V(0.14))});
                V v_ex = (v_size * V(0.07));
                V v_out = list({});
                for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                    verifyBudget();
                    V v_d = (((v_k % V(2)) ? (-V(1)) : V(1)) * v_first);
                    V v_lay = v_oQuart({v_clamp({((v_p - (v_k * V(0.05))) / V(0.18))})});
                    V v_off = v_ioCubic({v_clamp({(((v_p - V(0.3)) - (v_k * V(0.13))) / V(0.42))})});
                    V v_s0 = ((v_g[L"L"_k] + (v_ex * V(2))) * v_off);
                    V v_s1 = ((v_g[L"L"_k] + (v_ex * V(2))) * v_lay);
                    v_out.invoke(L"push"_k, {record({
                        {L"d"_k, v_d},
                        {L"lay"_k, v_lay},
                        {L"off"_k, v_off},
                        {L"s0"_k, v_s0},
                        {L"s1"_k, v_s1},
                        {L"v0"_k, (v_g[L"V0"_k] + ((v_k * v_g[L"T"_k]) / V(3)))},
                        {L"v1"_k, (v_g[L"V0"_k] + (((v_k + V(1)) * v_g[L"T"_k]) / V(3)))},
                        {L"tilt"_k, ((root[L"rs"_k]({v_seed, v_k, V(512)}) * v_ex) * V(0.7))},
                        {L"u"_k, formula([=](Arguments args179) mutable -> V {
                            V v_s = args179[0];
                            return (V(v_d > V(0)) ? ((v_g[L"U0"_k] - v_ex) + v_s) : ((v_g[L"U1"_k] + v_ex) - v_s));
                        })}
                    })});
                }
                return record({{L"g"_k, v_g}, {L"ex"_k, v_ex}, {L"out"_k, v_out}});
            });
            v_clipLocal({v_it, formula([=](Arguments args180) mutable -> V {
                V v_ctx = args180[0];
                V v_b = args180[1];
                V v_G = v_tapes({v_b});
                V v_g = v_G[L"g"_k];
                V sourceentry181 = v_G[L"out"_k];
                for(V entry181 : sourceentry181.each()){
                    verifyBudget();
                    V v_t = entry181;
                    V v_lay = (v_main ? v_t[L"lay"_k] : v_ioCubic({v_p}));
                    if(V(v_lay <= V(0))){
                        continue;
                    }
                    V v_e = (V(v_lay >= V(1)) ? v_g[L"big"_k] : (((v_g[L"L"_k] + (v_G[L"ex"_k] * V(2))) * v_lay) - V(2)));
                    v_rectUV({v_ctx, v_g, minimum({v_t.invoke(L"u"_k, {(-v_g[L"big"_k])}), v_t.invoke(L"u"_k, {v_e})}), (v_t[L"v0"_k] - (V(v_t[L"v0"_k] == v_g[L"V0"_k]) ? v_g[L"big"_k] : V(0.4))), maximum({v_t.invoke(L"u"_k, {(-v_g[L"big"_k])}), v_t.invoke(L"u"_k, {v_e})}), (v_t[L"v1"_k] + (V(v_t[L"v1"_k] >= (v_g[L"V1"_k] - V(0.01))) ? v_g[L"big"_k] : V(0.4)))});
                }
                return {};
            })});
            if(V(!v_main)){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args182) mutable -> V {
                V v_env2 = args182[0];
                V v_b = args182[1];
                V v_x = args182[2];
                V v_A = args182[3];
                V v_G = v_tapes({v_b});
                V v_g = v_G[L"g"_k];
                V v_cols = list({v_hotOf({v_env2, v_x}), v_pick({v_env2[L"sc"_k][L"accent2"_k], v_env2[L"sc"_k][L"sub"_k], v_env2[L"sc"_k][L"fg"_k]}), v_hotOf({v_env2, v_x})});
                for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                    verifyBudget();
                    V v_t = v_G[L"out"_k][v_k];
                    if(V((v_t[L"s1"_k] - v_t[L"s0"_k]) < V(0.5))){
                        continue;
                    }
                    V v_tv = formula([=](Arguments args183) mutable -> V {
                        V v_s = args183[0];
                        return (v_t[L"tilt"_k] * ((v_s / ((v_g[L"L"_k] / V(2)) + v_G[L"ex"_k])) - V(1)));
                    });
                    v_ePoly({v_env2, v_g, list({list({v_t.invoke(L"u"_k, {v_t[L"s0"_k]}), ((v_t[L"v0"_k] - v_G[L"ex"_k]) + v_tv({v_t[L"s0"_k]}))}), list({v_t.invoke(L"u"_k, {v_t[L"s1"_k]}), ((v_t[L"v0"_k] - v_G[L"ex"_k]) + v_tv({v_t[L"s1"_k]}))}), list({v_t.invoke(L"u"_k, {v_t[L"s1"_k]}), ((v_t[L"v1"_k] + v_G[L"ex"_k]) + v_tv({v_t[L"s1"_k]}))}), list({v_t.invoke(L"u"_k, {v_t[L"s0"_k]}), ((v_t[L"v1"_k] + v_G[L"ex"_k]) + v_tv({v_t[L"s0"_k]}))})}), v_cols[v_k], v_A});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfScanner"_v, record({
        {L"name"_k, L"スキャナ"_v},
        {L"en"_k, L"Scanner"_v},
        {L"tags"_k, list({L"glitch"_v, L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.7)},
        {L"inDur"_k, formula([=](Arguments args184) mutable -> V {
            V v_dur = args184[0];
            return v_clamp({(v_dur * V(0.55)), V(0.32), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args185) mutable -> V {
            V v_env = args185[0];
            V v_it = args185[1];
            V v_p = args185[2];
            V v_size = v_it[L"size"_k];
            V v_down = v_ioCubic({(v_p / V(0.46))});
            V v_up = v_ioCubic({((v_p - V(0.52)) / V(0.48))});
            V v_main = v_isMain({v_it, v_env});
            V v_barV = formula([=](Arguments args186) mutable -> V {
                V v_g = args186[0];
                return (V(v_p < V(0.5)) ? v_lerp({v_g[L"V0"_k], v_g[L"V1"_k], v_down}) : v_lerp({v_g[L"V1"_k], v_g[L"V0"_k], v_up}));
            });
            v_clipLocal({v_it, formula([=](Arguments args187) mutable -> V {
                V v_ctx = args187[0];
                V v_b = args187[1];
                V v_g = v_uv({v_it, v_b});
                if(V(!v_main)){
                    v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_g[L"big"_k]), (v_g[L"V0"_k] - v_g[L"big"_k]), (v_g[L"U1"_k] + v_g[L"big"_k]), v_lerp({v_g[L"V0"_k], v_g[L"V1"_k], v_ioCubic({v_p})})});
                    return V{};
                }
                if(V(v_up > V(0))){
                    v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_g[L"big"_k]), v_barV({v_g}), (v_g[L"U1"_k] + v_g[L"big"_k]), (v_g[L"V1"_k] + v_g[L"big"_k])});
                }
                return {};
            })});
            if(V(!v_main)){
                return V{};
            }
            v_addPre({v_it, formula([=](Arguments args188) mutable -> V {
                V v_env2 = args188[0];
                V v_x = args188[1];
                V v_ctx = v_env2[L"ctx"_k];
                V v_b = v_box({v_x});
                V v_g = v_uv({v_x, v_b});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, v_x});
                v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_g[L"big"_k]), (v_g[L"V0"_k] - v_g[L"big"_k]), (v_g[L"U1"_k] + v_g[L"big"_k]), v_barV({v_g})});
                v_ctx.invoke(L"restore"_k);
                v_ctx.invoke(L"clip"_k);
                v_copyDraw({v_env2, v_x, assign({v_OUTLINE({v_x, V(0.02)}), record({{L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k]) * V(0.8))}})})});
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            v_postLocal({v_it, formula([=](Arguments args189) mutable -> V {
                V v_env2 = args189[0];
                V v_b = args189[1];
                V v_x = args189[2];
                V v_A = args189[3];
                V v_g = v_uv({v_x, v_b});
                V v_v = v_barV({v_g});
                V v_t = v_lineW({v_x});
                V v_a = ((v_A * v_clamp({(v_p * V(14))})) * (V(1) - v_sstep({V(0.9), V(1), v_p})));
                V v_col = v_hotOf({v_env2, v_x});
                V v_tail = ((v_size * V(0.22)) * (V(v_p < V(0.5)) ? (-V(1)) : V(1)));
                v_eRect({v_env2, v_g, (v_g[L"U0"_k] - (v_size * V(0.2))), (v_v - (v_t / V(2))), (v_g[L"U1"_k] + (v_size * V(0.2))), (v_v + (v_t / V(2))), v_col, v_a});
                v_eRect({v_env2, v_g, (v_g[L"U0"_k] - (v_size * V(0.2))), minimum({v_v, (v_v + v_tail)}), (v_g[L"U1"_k] + (v_size * V(0.2))), maximum({v_v, (v_v + v_tail)}), v_col, (v_a * V(0.18))});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfRollerShutter"_v, record({
        {L"name"_k, L"巻き上げ"_v},
        {L"en"_k, L"Roller Shutter"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args190) mutable -> V {
            V v_dur = args190[0];
            return v_clamp({(v_dur * V(0.55)), V(0.3), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args191) mutable -> V {
            V v_env = args191[0];
            V v_it = args191[1];
            V v_p = args191[2];
            V v_size = v_it[L"size"_k];
            V v_main = v_isMain({v_it, v_env});
            V v_drop = v_oCubic({(v_p / V(0.2))});
            V v_rise = v_ioCubic({((v_p - V(0.3)) / V(0.7))});
            V v_edge = formula([=](Arguments args192) mutable -> V {
                V v_g = args192[0];
                return (V(v_p < V(0.3)) ? v_lerp({v_g[L"V0"_k], v_g[L"V1"_k], v_drop}) : v_lerp({v_g[L"V1"_k], v_g[L"V0"_k], v_rise}));
            });
            v_clipLocal({v_it, formula([=](Arguments args193) mutable -> V {
                V v_ctx = args193[0];
                V v_b = args193[1];
                V v_g = v_uv({v_it, v_b});
                if(V(!v_main)){
                    v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_g[L"big"_k]), v_lerp({v_g[L"V1"_k], v_g[L"V0"_k], v_ioCubic({v_p})}), (v_g[L"U1"_k] + v_g[L"big"_k]), (v_g[L"V1"_k] + v_g[L"big"_k])});
                    return V{};
                }
                if(V(v_p < V(0.3))){
                    v_rectUV({v_ctx, v_g, v_g[L"U0"_k], v_g[L"V0"_k], v_g[L"U1"_k], (v_edge({v_g}) - V(2))});
                }else{
                    v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_g[L"big"_k]), (v_g[L"V0"_k] - v_g[L"big"_k]), (v_g[L"U1"_k] + v_g[L"big"_k]), (v_g[L"V1"_k] + v_g[L"big"_k])});
                }
                return {};
            })});
            if(V(!v_main)){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args194) mutable -> V {
                V v_env2 = args194[0];
                V v_b = args194[1];
                V v_x = args194[2];
                V v_A = args194[3];
                V v_g = v_uv({v_x, v_b});
                V v_v = v_edge({v_g});
                V v_m = (v_size * V(0.1));
                if(V((v_v - v_g[L"V0"_k]) < V(0.5))){
                    return V{};
                }
                V v_col = v_hotOf({v_env2, v_x});
                V v_bg = v_pick({v_env2[L"sc"_k][L"bg"_k]});
                V v_pitch = maximum({(v_size * V(0.2)), (v_g[L"T"_k] / V(14))});
                V v_t = maximum({V(1.5), (v_size * V(0.018))});
                v_eRect({v_env2, v_g, (v_g[L"U0"_k] - v_m), (v_g[L"V0"_k] - V(1)), (v_g[L"U1"_k] + v_m), v_v, v_col, v_A});
                for(V v_j = V(1); V(v_j < V(16)); (v_j++)){
                    verifyBudget();
                    V v_y = (v_v - (v_j * v_pitch));
                    if(V(v_y <= v_g[L"V0"_k])){
                        break;
                    }
                    v_eRect({v_env2, v_g, (v_g[L"U0"_k] - v_m), (v_y - (v_t / V(2))), (v_g[L"U1"_k] + v_m), (v_y + (v_t / V(2))), v_bg, (v_A * V(0.4))});
                }
                v_eRect({v_env2, v_g, (v_g[L"U0"_k] - (v_m * V(1.6))), (v_v - minimum({(v_v - v_g[L"V0"_k]), (v_size * V(0.09))})), (v_g[L"U1"_k] + (v_m * V(1.6))), v_v, v_pick({v_env2[L"sc"_k][L"fg"_k]}), v_A});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfOutlineLead"_v, record({
        {L"name"_k, L"輪郭が先行"_v},
        {L"en"_k, L"Outline Leads"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args195) mutable -> V {
            V v_dur = args195[0];
            return v_clamp({(v_dur * V(0.48)), V(0.24), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args196) mutable -> V {
            V v_env = args196[0];
            V v_it = args196[1];
            V v_p = args196[2];
            V v_dir = v_dirOf({v_env, V(601)});
            V v_main = v_isMain({v_it, v_env});
            V v_e1 = v_ioCubic({(v_p / V(0.7))});
            V v_e2 = (v_main ? v_ioCubic({((v_p - V(0.3)) / V(0.7))}) : v_ioCubic({v_p}));
            V v_span = formula([=](Arguments args197) mutable -> V {
                V v_g = args197[0];
                V v_a = args197[1];
                V v_z = args197[2];
                return list({(V(v_dir > V(0)) ? (v_g[L"U0"_k] + v_a) : (v_g[L"U1"_k] - v_z)), (V(v_dir > V(0)) ? (v_g[L"U0"_k] + v_z) : (v_g[L"U1"_k] - v_a))});
            });
            v_clipLocal({v_it, formula([=](Arguments args198) mutable -> V {
                V v_ctx = args198[0];
                V v_b = args198[1];
                V v_g = v_uv({v_it, v_b});
                if(V(v_e2 <= V(0))){
                    return V{};
                }
                V v_s = v_span({v_g, (-v_g[L"big"_k]), (v_g[L"L"_k] * v_e2)});
                v_rectUV({v_ctx, v_g, v_s[V(0)], (v_g[L"V0"_k] - v_g[L"big"_k]), v_s[V(1)], (v_g[L"V1"_k] + v_g[L"big"_k])});
                return {};
            })});
            if(V(!v_main)){
                return V{};
            }
            v_addPre({v_it, formula([=](Arguments args199) mutable -> V {
                V v_env2 = args199[0];
                V v_x = args199[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_e2 >= V(1));})(V(v_e1 <= V(0)))){
                    return V{};
                }
                V v_ctx = v_env2[L"ctx"_k];
                V v_b = v_box({v_x});
                V v_g = v_uv({v_x, v_b});
                V v_s = v_span({v_g, ((v_g[L"L"_k] * v_e2) - V(0.5)), (V(v_e1 >= V(1)) ? v_g[L"big"_k] : (v_g[L"L"_k] * v_e1))});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, v_x});
                v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                v_rectUV({v_ctx, v_g, v_s[V(0)], (v_g[L"V0"_k] - v_g[L"big"_k]), v_s[V(1)], (v_g[L"V1"_k] + v_g[L"big"_k])});
                v_ctx.invoke(L"restore"_k);
                v_ctx.invoke(L"clip"_k);
                v_copyDraw({v_env2, v_x, v_OUTLINE({v_x})});
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            v_postLocal({v_it, formula([=](Arguments args200) mutable -> V {
                V v_env2 = args200[0];
                V v_b = args200[1];
                V v_x = args200[2];
                V v_A = args200[3];
                V v_g = v_uv({v_x, v_b});
                V v_t = (maximum({V(3), (v_x[L"size"_k] * V(0.05))}) / V(2));
                V v_col = v_hotOf({v_env2, v_x});
                if(([&](V t)->V{return bool(t) ? V(v_e1 < V(1)) : t;})(V(v_e1 > V(0)))){
                    V v_u = (V(v_dir > V(0)) ? (v_g[L"U0"_k] + (v_g[L"L"_k] * v_e1)) : (v_g[L"U1"_k] - (v_g[L"L"_k] * v_e1)));
                    v_eRect({v_env2, v_g, (v_u - (v_t * V(0.5))), v_g[L"V0"_k], (v_u + (v_t * V(0.5))), v_g[L"V1"_k], v_col, (v_A * V(0.7))});
                }
                if(([&](V t)->V{return bool(t) ? V(v_e2 < V(1)) : t;})(V(v_e2 > V(0)))){
                    V v_u = (V(v_dir > V(0)) ? (v_g[L"U0"_k] + (v_g[L"L"_k] * v_e2)) : (v_g[L"U1"_k] - (v_g[L"L"_k] * v_e2)));
                    v_eRect({v_env2, v_g, (v_u - v_t), v_g[L"V0"_k], (v_u + v_t), v_g[L"V1"_k], v_col, v_A});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xfTraceFlood"_v, record({
        {L"name"_k, L"なぞって流す"_v},
        {L"en"_k, L"Trace and Flood"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.8)},
        {L"inDur"_k, formula([=](Arguments args201) mutable -> V {
            V v_dur = args201[0];
            return v_clamp({(v_dur * V(0.55)), V(0.35), V(1.05)});
        })},
        {L"apply"_k, formula([=](Arguments args202) mutable -> V {
            V v_env = args202[0];
            V v_it = args202[1];
            V v_p = args202[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(611)});
            V v_k = V(0.5);
            if(V(!v_isMain({v_it, v_env}))){
                (v_it.at(L"dash"_k) = v_E[L"outQuad"_k]({v_p}));
                if(V(v_it[L"fill"_k] != V(false))){
                    (v_it.at(L"fillAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"fillAlpha"_k]) * v_sstep({V(0.5), V(1), v_p})));
                }
                return V{};
            }
            V v_d = v_E[L"outQuad"_k]({v_clamp({(v_p / V(0.58))})});
            V v_fl = v_ioCubic({((v_p - V(0.46)) / V(0.54))});
            V v_oa = (V(1) - v_sstep({V(0.84), V(1), v_p}));
            V v_geo = formula([=](Arguments args203) mutable -> V {
                V v_b = args203[0];
                V v_g = v_uv({v_it, v_b});
                V v_hv = (v_g[L"T"_k] / V(2));
                return record({
                    {L"g"_k, v_g},
                    {L"hv"_k, v_hv},
                    {L"s"_k, (((-v_k) * v_hv) + (((v_g[L"L"_k] + ((V(2) * v_k) * v_hv)) + V(1)) * v_fl))},
                    {L"u"_k, formula([=](Arguments args204) mutable -> V {
                        V v_s = args204[0];
                        return (V(v_dir > V(0)) ? (v_g[L"U0"_k] + v_s) : (v_g[L"U1"_k] - v_s));
                    })}
                });
            });
            v_clipLocal({v_it, formula([=](Arguments args205) mutable -> V {
                V v_ctx = args205[0];
                V v_b = args205[1];
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                if(V(v_fl <= V(0))){
                    return V{};
                }
                v_polyUV({v_ctx, v_g, list({list({v_G.invoke(L"u"_k, {(-v_g[L"big"_k])}), v_g[L"V0"_k]}), list({v_G.invoke(L"u"_k, {(v_G[L"s"_k] + (v_k * v_G[L"hv"_k]))}), v_g[L"V0"_k]}), list({v_G.invoke(L"u"_k, {(v_G[L"s"_k] - (v_k * v_G[L"hv"_k]))}), v_g[L"V1"_k]}), list({v_G.invoke(L"u"_k, {(-v_g[L"big"_k])}), v_g[L"V1"_k]})})});
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args206) mutable -> V {
                V v_env2 = args206[0];
                V v_x = args206[1];
                if(V(v_oa > V(0.01))){
                    v_copyDraw({v_env2, v_x, assign({v_OUTLINE({v_x, V(0.022)}), record({{L"dash"_k, (V(v_d < V(1)) ? v_d : V(nullptr))}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k]) * v_oa)}})})});
                }
                return {};
            })});
            v_postLocal({v_it, formula([=](Arguments args207) mutable -> V {
                V v_env2 = args207[0];
                V v_b = args207[1];
                V v_x = args207[2];
                V v_A = args207[3];
                if(([&](V t)->V{return bool(t) ? t : V(v_fl >= V(1));})(V(v_fl <= V(0)))){
                    return V{};
                }
                V v_G = v_geo({v_b});
                V v_g = v_G[L"g"_k];
                V v_w = (v_size * V(0.09));
                v_ePoly({v_env2, v_g, list({list({v_G.invoke(L"u"_k, {(v_G[L"s"_k] + (v_k * v_G[L"hv"_k]))}), v_g[L"V0"_k]}), list({v_G.invoke(L"u"_k, {((v_G[L"s"_k] + (v_k * v_G[L"hv"_k])) + v_w)}), v_g[L"V0"_k]}), list({v_G.invoke(L"u"_k, {((v_G[L"s"_k] - (v_k * v_G[L"hv"_k])) + v_w)}), v_g[L"V1"_k]}), list({v_G.invoke(L"u"_k, {(v_G[L"s"_k] - (v_k * v_G[L"hv"_k]))}), v_g[L"V1"_k]})}), v_hotOf({v_env2, v_x}), (v_A * minimum({V(1), (v_fl * V(8)), ((V(1) - v_fl) * V(8))}))});
                return {};
            })});
            return {};
        })}
    })});
}
}
