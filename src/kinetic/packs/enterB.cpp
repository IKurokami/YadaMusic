// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_enterB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_enterB(V root){
    V v_addPre=deferred();
    V v_addPost=deferred();
    V v_glyphs=deferred();
    V v_copyDraw=deferred();
    V v_box=deferred();
    V v_toLocal=deferred();
    V v_clipLocal=deferred();
    V v_postLocal=deferred();
    V v_preLocal=deferred();
    V v_moveLocal=deferred();
    V v_scaleXY=deferred();
    V v_scaleAbout=deferred();
    V v_lines=deferred();
    V v_clipHalf=deferred();
    V v_dRange=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"enterB"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_PI = V(3.141592653589793);
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_oCubic = formula([=](Arguments args1) mutable -> V {
        V v_x = args1[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(3)).number())));
    });
    V v_oQuart = formula([=](Arguments args2) mutable -> V {
        V v_x = args2[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(4)).number())));
    });
    V v_oQuint = formula([=](Arguments args3) mutable -> V {
        V v_x = args3[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(5)).number())));
    });
    V v_ioCubic = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        (v_x = v_clamp({v_x}));
        return (V(v_x < V(0.5)) ? (((V(4) * v_x) * v_x) * v_x) : (V(1) - (V(std::pow(((((-V(2)) * v_x) + V(2))).number(), (V(3)).number())) / V(2))));
    });
    V v_ioQuart = formula([=](Arguments args5) mutable -> V {
        V v_x = args5[0];
        (v_x = v_clamp({v_x}));
        return (V(v_x < V(0.5)) ? ((((V(8) * v_x) * v_x) * v_x) * v_x) : (V(1) - (V(std::pow(((((-V(2)) * v_x) + V(2))).number(), (V(4)).number())) / V(2))));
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
    V v_stg = formula([=](Arguments args9) mutable -> V {
        V v_p = args9[0];
        V v_k = args9[1];
        V v_spread = args9[2];
        return v_clamp({((v_p - (v_spread * v_k)) / (V(1) - v_spread))});
    });
    V v_ordLR = formula([=](Arguments args10) mutable -> V {
        V v_i = args10[0];
        V v_n = args10[1];
        return (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : V(0));
    });
    V v_ordRL = formula([=](Arguments args11) mutable -> V {
        V v_i = args11[0];
        V v_n = args11[1];
        return (V(v_n > V(1)) ? (V(1) - (v_i / (v_n - V(1)))) : V(0));
    });
    V v_isHex = formula([=](Arguments args12) mutable -> V {
        V v_c = args12[0];
        return ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c[L"length"_k] == V(4));})(V(v_c[L"length"_k] == V(7))) : t;})(([&](V t)->V{return bool(t) ? V(v_c[V(0)] == L"#"_v) : t;})(V(kindOf(v_c) == L"string"_v)));
    });
    V v_colOf = formula([=](Arguments args13) mutable -> V {
        V v_it = args13[0];
        return (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : L"#ffffff"_v);
    });
    V v_pick = formula([=](Arguments args14) mutable -> V {
        V v_cs = argsList(args14, 0);
        return ([&](V t)->V{return bool(t) ? t : L"#ffffff"_v;})(v_cs.invoke(L"find"_k, {v_isHex}));
    });
    V v_dirOf = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        V v_salt = args15[1];
        return (V(root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_salt, V(5)}) < V(0.5)) ? (-V(1)) : V(1));
    });
    V v_glyphN = formula([=](Arguments args16) mutable -> V {
        V v_it = args16[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k])).invoke(L"replace"_k, {regex(L"\\s", L"g"), L""_v})})[L"length"_k];
    });
    V v_hotOf = formula([=](Arguments args17) mutable -> V {
        V v_env = args17[0];
        V v_it = args17[1];
        V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
        return (V(root[L"lum"_k]({v_bg}) < V(0.5)) ? L"#ffffff"_v : v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]}));
    });
    V v_isBlank = formula([=](Arguments args18) mutable -> V {
        V v_ch = args18[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_isPrimary = formula([=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        return ([&](V t)->V{return bool(t) ? V(v_glyphN({v_it}) > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(v_it[L"fill"_k] != V(false)) : t;})(V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= V(0.85))));
    });
    V v_isMain = formula([=](Arguments args20) mutable -> V {
        V v_it = args20[0];
        return ([&](V t)->V{return bool(t) ? V(v_it[L"fill"_k] != V(false)) : t;})(V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= V(0.85)));
    });
    bindFormula(v_addPre, [=](Arguments args21) mutable -> V {
        V v_it = args21[0];
        V v_fn = args21[1];
        V v_prev = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_prev ? formula([=](Arguments args22) mutable -> V {
            V v_env = args22[0];
            V v_x = args22[1];
            v_prev({v_env, v_x});
            v_fn({v_env, v_x});
            return {};
        }) : v_fn));
        return {};
    });
    bindFormula(v_addPost, [=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_fn = args23[1];
        V v_prev = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_prev ? formula([=](Arguments args24) mutable -> V {
            V v_env = args24[0];
            V v_x = args24[1];
            V v_bb = args24[2];
            v_prev({v_env, v_x, v_bb});
            v_fn({v_env, v_x, v_bb});
            return {};
        }) : v_fn));
        return {};
    });
    bindFormula(v_glyphs, [=](Arguments args25) mutable -> V {
        V v_it = args25[0];
        V v_fn = args25[1];
        if(V(!v_it[L"charFns"_k])){
            (v_it.at(L"charFns"_k) = list({}));
        }
        v_it[L"charFns"_k].invoke(L"push"_k, {v_fn});
        return v_fn;
    });
    V v_STRIP = record({{L"pieceFn"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}});
    bindFormula(v_copyDraw, [=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        V v_x = args26[1];
        V v_main = args26[2];
        V v_fn = args26[3];
        V v_extra = args26[4];
        V v_others = ([&](V t)->V{return bool(t) ? t : list({});})(v_x[L"charFns"_k]).invoke(L"filter"_k, {formula([&](Arguments args27) mutable -> V {
            V v_f = args27[0];
            return V(v_f != v_main);
        })});
        V v_c = assign({record(), v_x, v_STRIP, record({{L"charFn"_k, (v_fn ? root[L"combineChar"_k]({v_others.invoke(L"concat"_k, {list({v_fn})})}) : (v_others[L"length"_k] ? root[L"combineChar"_k]({v_others}) : V(nullptr)))}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)});
        return root[L"drawItem"_k]({v_env, v_c});
    });
    bindFormula(v_box, [=](Arguments args28) mutable -> V {
        V v_it = args28[0];
        V v_m = root[L"measure"_k]({v_it});
        V v_x0 = (v_it[L"vertical"_k] ? ((-v_m[L"w"_k]) / V(2)) : (V(v_it[L"align"_k] == L"left"_v) ? V(0) : (V(v_it[L"align"_k] == L"right"_v) ? (-v_m[L"w"_k]) : ((-v_m[L"w"_k]) / V(2)))));
        V v_y0 = (([&](V t)->V{return bool(t) ? V(v_it[L"align"_k] == L"left"_v) : t;})(v_it[L"vertical"_k]) ? V(0) : ((-v_m[L"h"_k]) / V(2)));
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, (v_x0 + v_m[L"w"_k])}, {L"y1"_k, (v_y0 + v_m[L"h"_k])}, {L"w"_k, v_m[L"w"_k]}, {L"h"_k, v_m[L"h"_k]}, {L"cx"_k, (v_x0 + (v_m[L"w"_k] / V(2)))}, {L"cy"_k, (v_y0 + (v_m[L"h"_k] / V(2)))}, {L"lay"_k, v_m[L"lay"_k]}});
    });
    bindFormula(v_toLocal, [=](Arguments args29) mutable -> V {
        V v_ctx = args29[0];
        V v_it = args29[1];
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        if(v_it[L"skew"_k]){
            v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_it[L"skew"_k] * v_DEG)).number())), V(1), V(0), V(0)});
        }
        return {};
    });
    bindFormula(v_clipLocal, [=](Arguments args30) mutable -> V {
        V v_it = args30[0];
        V v_fn = args30[1];
        (v_it.at(L"clipFn"_k) = formula([=](Arguments args31) mutable -> V {
            V v_ctx = args31[0];
            V v_env = args31[1];
            V v_x = args31[2];
            V v_b = v_box({v_x});
            v_ctx.invoke(L"save"_k);
            v_toLocal({v_ctx, v_x});
            v_fn({v_ctx, v_b, v_x, v_env});
            v_ctx.invoke(L"restore"_k);
            return {};
        }));
        return {};
    });
    bindFormula(v_postLocal, [=](Arguments args32) mutable -> V {
        V v_it = args32[0];
        V v_fn = args32[1];
        v_addPost({v_it, formula([=](Arguments args33) mutable -> V {
            V v_env = args33[0];
            V v_x = args33[1];
            V v_A = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])});
            if(V(v_A <= V(0.01))){
                return V{};
            }
            V v_b = v_box({v_x});
            V v_ctx = v_env[L"ctx"_k];
            v_ctx.invoke(L"save"_k);
            v_toLocal({v_ctx, v_x});
            {OnExit cleanup34{[&](){
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }}; {
                v_fn({v_env, v_b, v_x, v_A});
            }}
            return {};
        })});
        return {};
    });
    bindFormula(v_preLocal, [=](Arguments args35) mutable -> V {
        V v_it = args35[0];
        V v_fn = args35[1];
        v_addPre({v_it, formula([=](Arguments args36) mutable -> V {
            V v_env = args36[0];
            V v_x = args36[1];
            V v_A = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])});
            if(V(v_A <= V(0.01))){
                return V{};
            }
            V v_b = v_box({v_x});
            V v_ctx = v_env[L"ctx"_k];
            v_ctx.invoke(L"save"_k);
            v_toLocal({v_ctx, v_x});
            {OnExit cleanup37{[&](){
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }}; {
                v_fn({v_env, v_b, v_x, v_A});
            }}
            return {};
        })});
        return {};
    });
    bindFormula(v_moveLocal, [=](Arguments args38) mutable -> V {
        V v_it = args38[0];
        V v_dx = args38[1];
        V v_dy = args38[2];
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        (v_it.at(L"x"_k) += ((v_c * v_dx) - (v_s * v_dy)));
        (v_it.at(L"y"_k) += ((v_s * v_dx) + (v_c * v_dy)));
        return {};
    });
    bindFormula(v_scaleXY, [=](Arguments args39) mutable -> V {
        V v_it = args39[0];
        V v_kx = args39[1];
        V v_ky = args39[2];
        V v_b = args39[3];
        (v_b = ([&](V t)->V{return bool(t) ? t : v_box({v_it});})(v_b));
        (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * v_kx));
        (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_ky));
        (v_it.at(L"_m"_k) = V(nullptr));
        (v_it.at(L"_lay"_k) = V(nullptr));
        v_moveLocal({v_it, ((-v_b[L"cx"_k]) * (v_kx - V(1))), ((-v_b[L"cy"_k]) * (v_ky - V(1)))});
        return {};
    });
    bindFormula(v_scaleAbout, [=](Arguments args40) mutable -> V {
        V v_it = args40[0];
        V v_k = args40[1];
        V v_b = args40[2];
        if(V(v_k == V(1))){
            return V{};
        }
        (v_b = ([&](V t)->V{return bool(t) ? t : v_box({v_it});})(v_b));
        (v_it.at(L"size"_k) *= v_k);
        (v_it.at(L"_m"_k) = V(nullptr));
        (v_it.at(L"_lay"_k) = V(nullptr));
        v_moveLocal({v_it, ((-v_b[L"cx"_k]) * (v_k - V(1))), ((-v_b[L"cy"_k]) * (v_k - V(1)))});
        return {};
    });
    V v_glyphPos = formula([=](Arguments args41) mutable -> V {
        V v_g = args41[0];
        V v_isx = args41[1];
        V v_isy = args41[2];
        return list({((v_g[L"x"_k] + v_g[L"vx"_k]) * v_isx), ((v_g[L"y"_k] + v_g[L"vy"_k]) * v_isy)});
    });
    bindFormula(v_lines, [=](Arguments args42) mutable -> V {
        V v_it = args42[0];
        V v_b = args42[1];
        V v_vert = V(!V(!v_it[L"vertical"_k]));
        V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_map = cache();
        V sourceentry43 = v_b[L"lay"_k];
        for(V entry43 : sourceentry43.each()){
            verifyBudget();
            V v_g = entry43;
            if(v_isBlank({v_g[L"ch"_k]})){
                continue;
            }
            V item44 = v_glyphPos({v_g, v_isx, v_isy});
            V v_gx = item44[0u];
            V v_gy = item44[1u];
            V v_hu = ((v_vert ? (v_g[L"h"_k] * v_isy) : (v_g[L"w"_k] * v_isx)) / V(2));
            V v_u = (v_vert ? v_gy : v_gx);
            V v_v = (v_vert ? (v_g[L"x"_k] * v_isx) : (v_g[L"y"_k] * v_isy));
            V v_L = v_map.invoke(L"get"_k, {v_g[L"li"_k]});
            if(V(!v_L)){
                (v_L = record({{L"li"_k, v_g[L"li"_k]}, {L"u0"_k, V(1000000000)}, {L"u1"_k, (-V(1000000000))}, {L"v"_k, v_v}, {L"n"_k, V(0)}, {L"first"_k, v_g[L"i"_k]}, {L"last"_k, v_g[L"i"_k]}}));
                v_map.invoke(L"set"_k, {v_g[L"li"_k], v_L});
            }
            (v_L.at(L"u0"_k) = minimum({v_L[L"u0"_k], (v_u - v_hu)}));
            (v_L.at(L"u1"_k) = maximum({v_L[L"u1"_k], (v_u + v_hu)}));
            (v_L.at(L"n"_k)++);
            (v_L.at(L"last"_k) = v_g[L"i"_k]);
        }
        return flatten({v_map.invoke(L"values"_k)});
    });
    V v_pt = formula([=](Arguments args45) mutable -> V {
        V v_vert = args45[0];
        V v_u = args45[1];
        V v_v = args45[2];
        return (v_vert ? list({v_v, v_u}) : list({v_u, v_v}));
    });
    V v_BAYER = list({V(0), V(8), V(2), V(10), V(12), V(4), V(14), V(6), V(3), V(11), V(1), V(9), V(15), V(7), V(13), V(5)});
    V v_DEFS = record({
        {L"springIn"_k, record({
            {L"name"_k, L"バネ"_v},
            {L"tags"_k, list({L"pop"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"drop"_v},
            {L"minDur"_k, V(0.5)},
            {L"inDur"_k, formula([=](Arguments args46) mutable -> V {
                V v_dur = args46[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
            })},
            {L"apply"_k, formula([=](Arguments args47) mutable -> V {
                V v_env = args47[0];
                V v_it = args47[1];
                V v_p = args47[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_size = v_it[L"size"_k];
                V v_D = (v_size * V(1.7));
                v_glyphs({v_it, formula([=](Arguments args48) mutable -> V {
                    V v_i = args48[0];
                    V v_g = args48[1];
                    V v_n = args48[2];
                    V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    V v_f = v_spring({v_q, V(4.2), V(3)});
                    V v_v = ((v_spring({(v_q + V(0.01)), V(4.2), V(3)}) - v_f) / V(0.01));
                    V v_st = (V(1) + minimum({V(0.5), (V(std::abs((v_v).number())) * V(0.075))}));
                    V v_cp = (V(1) / V(std::sqrt((v_st).number())));
                    return (v_vert ? record({{L"dx"_k, ((-v_f) * v_D)}, {L"sx"_k, v_st}, {L"sy"_k, v_cp}, {L"a"_k, v_clamp({(v_q * V(6))})}}) : record({{L"dy"_k, (v_f * v_D)}, {L"sy"_k, v_st}, {L"sx"_k, v_cp}, {L"a"_k, v_clamp({(v_q * V(6))})}}));
                })});
                return {};
            })}
        })},
        {L"pendulum"_k, record({
            {L"name"_k, L"振り子"_v},
            {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"spin"_v},
            {L"minDur"_k, V(0.5)},
            {L"inDur"_k, formula([=](Arguments args49) mutable -> V {
                V v_dur = args49[0];
                return v_clamp({(v_dur * V(0.5)), V(0.22), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args50) mutable -> V {
                V v_env = args50[0];
                V v_it = args50[1];
                V v_p = args50[2];
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_dir = v_dirOf({v_env, V(41)});
                V v_size = v_it[L"size"_k];
                V v_qf = formula([=](Arguments args51) mutable -> V {
                    V v_i = args51[0];
                    V v_n = args51[1];
                    return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                });
                V v_ang = formula([=](Arguments args52) mutable -> V {
                    V v_q = args52[0];
                    return ((v_dir * V(62)) * v_spring({v_q, V(3.1), V(2.4)}));
                });
                V v_len = formula([=](Arguments args53) mutable -> V {
                    V v_g = args53[0];
                    return (((v_g[L"h"_k] * v_isy) * V(0.5)) + (v_size * V(0.45)));
                });
                v_glyphs({v_it, formula([=](Arguments args54) mutable -> V {
                    V v_i = args54[0];
                    V v_g = args54[1];
                    V v_n = args54[2];
                    V v_q = v_qf({v_i, v_n});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    V v_th = v_ang({v_q});
                    V v_r = (v_th * v_DEG);
                    V v_L = v_len({v_g});
                    return record({{L"dx"_k, ((-v_L) * V(std::sin((v_r).number())))}, {L"dy"_k, ((v_L * V(std::cos((v_r).number()))) - v_L)}, {L"rot"_k, v_th}, {L"a"_k, v_clamp({(v_q * V(5))})}});
                })});
                if(V(!v_isMain({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args55) mutable -> V {
                    V v_env2 = args55[0];
                    V v_b = args55[1];
                    V v_x = args55[2];
                    V v_A = args55[3];
                    V v_lw = maximum({V(1.2), (v_size * V(0.012))});
                    V v_n = v_b[L"lay"_k][L"N"_k];
                    V sourceentry56 = v_b[L"lay"_k];
                    for(V entry56 : sourceentry56.each()){
                        verifyBudget();
                        V v_g = entry56;
                        if(v_isBlank({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_qf({v_g[L"i"_k], v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                            continue;
                        }
                        V v_a = ((v_A * (V(1) - v_sstep({V(0.45), V(0.9), v_q}))) * v_clamp({(v_q * V(5))}));
                        if(V(v_a <= V(0.01))){
                            continue;
                        }
                        V item57 = v_glyphPos({v_g, v_isx, v_isy});
                        V v_gx = item57[0u];
                        V v_gy = item57[1u];
                        V v_L = v_len({v_g});
                        V v_r = (v_ang({v_q}) * v_DEG);
                        V v_px = v_gx;
                        V v_py = (v_gy - v_L);
                        V v_tx = (v_px - (V(std::sin((v_r).number())) * (v_L - ((v_g[L"h"_k] * v_isy) * V(0.5)))));
                        V v_ty = (v_py + (V(std::cos((v_r).number())) * (v_L - ((v_g[L"h"_k] * v_isy) * V(0.5)))));
                        v_env2.invoke(L"line"_k, {list({list({v_px, v_py}), list({v_tx, v_ty})}), v_env2[L"sc"_k][L"sub"_k], v_lw, (v_a * V(0.8)), V(false)});
                        v_env2.invoke(L"circle"_k, {v_px, v_py, maximum({V(2), (v_size * V(0.035))}), v_env2[L"sc"_k][L"accent"_k], V(nullptr), V(1), v_a, V(false)});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"rollIn"_k, record({
            {L"name"_k, L"転がり"_v},
            {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"spin"_v},
            {L"apply"_k, formula([=](Arguments args58) mutable -> V {
                V v_env = args58[0];
                V v_it = args58[1];
                V v_p = args58[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_dir = v_dirOf({v_env, V(43)});
                V v_D = ((v_size * V(2.3)) * (V(0.75) + (V(0.4) * v_env[L"fx"_k][L"motion"_k])));
                v_glyphs({v_it, formula([=](Arguments args59) mutable -> V {
                    V v_i = args59[0];
                    V v_g = args59[1];
                    V v_n = args59[2];
                    V v_q = v_stg({v_p, (V(v_dir < V(0)) ? v_ordRL({v_i, v_n}) : v_ordLR({v_i, v_n})), V(0.22)});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    V v_off = ((v_dir * v_D) * (V(1) - v_oBack({v_q, V(1.25)})));
                    V v_r = maximum({V(4), (minimum({(v_g[L"w"_k] * v_isx), (v_g[L"h"_k] * v_isy)}) * V(0.5))});
                    V v_rot = (((-v_off) / v_r) / v_DEG);
                    V v_k = v_lerp({V(0.72), V(1), v_oCubic({v_q})});
                    return (v_vert ? record({{L"dy"_k, v_off}, {L"rot"_k, (-v_rot)}, {L"s"_k, v_k}, {L"a"_k, v_clamp({(v_q * V(5))})}}) : record({{L"dx"_k, v_off}, {L"rot"_k, v_rot}, {L"s"_k, v_k}, {L"a"_k, v_clamp({(v_q * V(5))})}}));
                })});
                return {};
            })}
        })},
        {L"slingshot"_k, record({
            {L"name"_k, L"パチンコ"_v},
            {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
            {L"w"_k, V(0.7)},
            {L"ae"_k, L"stretch"_v},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args60) mutable -> V {
                V v_dur = args60[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args61) mutable -> V {
                V v_env = args61[0];
                V v_it = args61[1];
                V v_p = args61[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_b = v_box({v_it});
                V v_size = v_it[L"size"_k];
                V v_tA = V(0.36);
                V v_pull = ((v_size * V(0.7)) + ((v_vert ? v_b[L"w"_k] : v_b[L"h"_k]) * V(0.35)));
                V v_f;
                V v_along = V(1);
                V v_across = V(1);
                V v_a = V(1);
                V v_band = V(1);
                if(V(v_p < v_tA)){
                    V v_t = (v_p / v_tA);
                    (v_f = v_lerp({V(0.2), V(1), v_E[L"outCubic"_k]({v_t})}));
                    (v_a = v_clamp({(v_t * V(3))}));
                    (v_along = (V(1) - (V(0.14) * v_E[L"outCubic"_k]({v_t}))));
                    (v_across = (V(1) + (V(0.07) * v_E[L"outCubic"_k]({v_t}))));
                }else{
                    V v_t = ((v_p - v_tA) / (V(1) - v_tA));
                    V v_v = ((v_spring({(v_t + V(0.01)), V(4.6), V(2.6)}) - v_spring({v_t, V(4.6), V(2.6)})) / V(0.01));
                    (v_f = v_spring({v_t, V(4.6), V(2.6)}));
                    (v_along = (V(1) + minimum({V(0.4), (V(std::abs((v_v).number())) * V(0.05))})));
                    (v_across = (V(1) / V(std::sqrt((v_along).number()))));
                    (v_band = (V(1) - v_sstep({V(0.03), V(0.2), v_t})));
                    if(([&](V t)->V{return bool(t) ? V(V(std::abs((v_f).number())) < V(0.002)) : t;})(V(v_t > V(0.9)))){
                        return V{};
                    }
                }
                V v_R0 = v_dRange({v_it, v_b});
                V v_prim = v_isPrimary({v_it});
                if(v_vert){
                    v_scaleXY({v_it, v_along, v_across, v_b});
                }else{
                    v_scaleXY({v_it, v_across, v_along, v_b});
                }
                if(v_vert){
                    (v_it.at(L"x"_k) += (v_f * v_pull));
                }else{
                    (v_it.at(L"y"_k) += (v_f * v_pull));
                }
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_a));
                if(([&](V t)->V{return bool(t) ? t : V(!v_prim);})(V(v_band <= V(0.01)))){
                    return V{};
                }
                v_addPost({v_it, formula([=](Arguments args62) mutable -> V {
                    V v_env2 = args62[0];
                    V v_x = args62[1];
                    V v_R = v_dRange({v_x, v_box({v_x})});
                    V v_m = (v_size * V(0.35));
                    V v_lw = maximum({V(1.5), (v_size * V(0.03))});
                    V v_col = v_env2[L"sc"_k][L"accent"_k];
                    V v_A = (v_band * v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}));
                    V v_posts = (v_vert ? list({list({((v_R0[L"x0"_k] + v_R0[L"x1"_k]) / V(2)), (v_R0[L"y0"_k] - v_m)}), list({((v_R0[L"x0"_k] + v_R0[L"x1"_k]) / V(2)), (v_R0[L"y1"_k] + v_m)})}) : list({list({(v_R0[L"x0"_k] - v_m), ((v_R0[L"y0"_k] + v_R0[L"y1"_k]) / V(2))}), list({(v_R0[L"x1"_k] + v_m), ((v_R0[L"y0"_k] + v_R0[L"y1"_k]) / V(2))})}));
                    V v_ends = (v_vert ? list({list({v_R[L"x1"_k], (v_R[L"y0"_k] + ((v_R[L"y1"_k] - v_R[L"y0"_k]) * V(0.15)))}), list({v_R[L"x1"_k], (v_R[L"y1"_k] - ((v_R[L"y1"_k] - v_R[L"y0"_k]) * V(0.15)))})}) : list({list({(v_R[L"x0"_k] + ((v_R[L"x1"_k] - v_R[L"x0"_k]) * V(0.12))), v_R[L"y1"_k]}), list({(v_R[L"x1"_k] - ((v_R[L"x1"_k] - v_R[L"x0"_k]) * V(0.12))), v_R[L"y1"_k]})}));
                    for(V v_k = V(0); V(v_k < V(2)); (v_k++)){
                        verifyBudget();
                        v_env2.invoke(L"line"_k, {list({v_posts[v_k], v_ends[v_k]}), v_col, v_lw, v_A, V(false)});
                        v_env2.invoke(L"circle"_k, {v_posts[v_k][V(0)], v_posts[v_k][V(1)], (v_lw * V(1.6)), v_col, V(nullptr), V(1), v_A, V(false)});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"rockSettle"_k, record({
            {L"name"_k, L"ぐらぐら着地"_v},
            {L"tags"_k, list({L"pop"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"drop"_v},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args63) mutable -> V {
                V v_dur = args63[0];
                return v_clamp({(v_dur * V(0.5)), V(0.22), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args64) mutable -> V {
                V v_env = args64[0];
                V v_it = args64[1];
                V v_p = args64[2];
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_tL = V(0.3);
                v_glyphs({v_it, formula([=](Arguments args65) mutable -> V {
                    V v_i = args65[0];
                    V v_g = args65[1];
                    V v_n = args65[2];
                    V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.4)});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    V v_hw = ((v_g[L"w"_k] * v_isx) / V(2));
                    V v_hh = ((v_g[L"h"_k] * v_isy) / V(2));
                    V v_th0 = ((V(root[L"r"_k]({v_seed, v_i, V(45)}) < V(0.5)) ? (-V(1)) : V(1)) * (V(16) + (V(10) * root[L"r"_k]({v_seed, v_i, V(46)}))));
                    V v_th;
                    V v_dy = V(0);
                    if(V(v_q < v_tL)){
                        V v_t = (v_q / v_tL);
                        (v_th = v_th0);
                        (v_dy = (((-(V(1) - (v_t * v_t))) * v_hh) * V(4)));
                    }else{
                        V v_t = ((v_q - v_tL) / (V(1) - v_tL));
                        (v_th = ((v_th0 * V(std::pow(((V(1) - v_t)).number(), (V(1.5)).number()))) * V(std::cos(((v_PI * ((V(1.4) * v_t) + ((V(1.9) * v_t) * v_t)))).number()))));
                    }
                    V v_r = (v_th * v_DEG);
                    V v_c = V(std::cos((v_r).number()));
                    V v_s = V(std::sin((v_r).number()));
                    V v_cx = (V(v_th >= V(0)) ? v_hw : (-v_hw));
                    V v_cy = v_hh;
                    return record({{L"dx"_k, (v_cx - ((v_cx * v_c) - (v_cy * v_s)))}, {L"dy"_k, ((v_dy + v_cy) - ((v_cx * v_s) + (v_cy * v_c)))}, {L"rot"_k, v_th}, {L"a"_k, v_clamp({(v_q * V(8))})}});
                })});
                return {};
            })}
        })},
        {L"bounceBall"_k, record({
            {L"name"_k, L"バウンドボール"_v},
            {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"pop"_v},
            {L"minDur"_k, V(0.8)},
            {L"maxChars"_k, V(20)},
            {L"inDur"_k, formula([=](Arguments args66) mutable -> V {
                V v_dur = args66[0];
                V v_n = args66[1];
                return v_clamp({(V(0.3) + (v_n * V(0.06))), V(0.45), maximum({V(0.45), minimum({V(1.25), (v_dur * V(0.6))})})});
            })},
            {L"apply"_k, formula([=](Arguments args67) mutable -> V {
                V v_env = args67[0];
                V v_it = args67[1];
                V v_p = args67[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_lay = root[L"layoutText"_k]({v_it});
                V v_gl = v_lay.invoke(L"filter"_k, {formula([&](Arguments args68) mutable -> V {
                    V v_g = args68[0];
                    return V(!v_isBlank({v_g[L"ch"_k]}));
                })});
                V v_n = v_gl[L"length"_k];
                if(V(!v_n)){
                    return V{};
                }
                V v_hit = formula([=](Arguments args69) mutable -> V {
                    V v_k = args69[0];
                    return (V(v_n > V(1)) ? v_lerp({V(0.16), V(0.76), (v_k / (v_n - V(1)))}) : V(0.45));
                });
                V v_hitOf = mapOf(v_gl.invoke(L"map"_k, {formula([&](Arguments args70) mutable -> V {
                    V v_g = args70[0];
                    V v_k = args70[1];
                    return list({v_g[L"i"_k], v_hit({v_k})});
                })}));
                v_glyphs({v_it, formula([=](Arguments args71) mutable -> V {
                    V v_i = args71[0];
                    V v_g = args71[1];
                    V v_h = v_hitOf.invoke(L"get"_k, {v_i});
                    if(V(!(v_h).present())){
                        return V(nullptr);
                    }
                    if(V(v_p < v_h)){
                        return v_HIDE;
                    }
                    V v_u = ((v_p - v_h) / V(0.2));
                    if(V(v_u >= V(1))){
                        return V(nullptr);
                    }
                    V v_sq = v_lerp({V(0.55), V(1), v_oBack({v_u, V(2.4)})});
                    V v_gs = (v_vert ? (v_g[L"w"_k] * v_isx) : (v_g[L"h"_k] * v_isy));
                    return (v_vert ? record({{L"sx"_k, v_sq}, {L"sy"_k, (V(1) + (V(0.3) * (V(1) - v_oQuint({v_u}))))}, {L"dx"_k, (((V(1) - v_sq) * v_gs) / V(2))}}) : record({{L"sy"_k, v_sq}, {L"sx"_k, (V(1) + (V(0.3) * (V(1) - v_oQuint({v_u}))))}, {L"dy"_k, (((V(1) - v_sq) * v_gs) / V(2))}}));
                })});
                V v_R = maximum({V(3), (v_size * V(0.13))});
                V v_solo = V(v_n == V(1));
                V v_contact = formula([=](Arguments args72) mutable -> V {
                    V v_g = args72[0];
                    V item73 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item73[0u];
                    V v_gy = item73[1u];
                    return (v_vert ? list({((v_gx + ((v_g[L"w"_k] * v_isx) * V(0.5))) + v_R), v_gy}) : list({v_gx, ((v_gy - ((v_g[L"h"_k] * v_isy) * V(0.5))) - v_R)}));
                });
                V v_up = (v_vert ? list({V(1), V(0)}) : list({V(0), (-V(1))}));
                V v_fw = (v_vert ? list({V(0), V(1)}) : list({V(1), V(0)}));
                V v_H = (v_size * V(0.6));
                V v_P0;
                V v_P1;
                V v_s;
                V v_alpha = V(1);
                V v_c0 = v_contact({v_gl[V(0)]});
                V v_cl = v_contact({v_gl[(v_n - V(1))]});
                if(V(v_p < v_hit({V(0)}))){
                    V v_back = (v_solo ? V(0) : V(1.3));
                    V v_t0 = (v_solo ? (v_hit({V(0)}) * V(0.2)) : V(0));
                    (v_P0 = (v_solo ? v_c0 : list({((v_c0[V(0)] - ((v_fw[V(0)] * v_size) * v_back)) + ((v_up[V(0)] * v_size) * V(0.5))), ((v_c0[V(1)] - ((v_fw[V(1)] * v_size) * v_back)) + ((v_up[V(1)] * v_size) * V(0.5)))})));
                    (v_P1 = v_c0);
                    (v_s = ((v_p - v_t0) / (v_hit({V(0)}) - v_t0)));
                    (v_alpha = v_clamp({(v_s * V(6))}));
                    if(V(v_s <= V(0))){
                        return V{};
                    }
                }else{
                    if(V(v_p >= v_hit({(v_n - V(1))}))){
                        (v_P0 = v_cl);
                        (v_P1 = list({((v_cl[V(0)] + ((v_fw[V(0)] * v_size) * V(1.4))) - ((v_up[V(0)] * v_size) * V(0.2))), ((v_cl[V(1)] + ((v_fw[V(1)] * v_size) * V(1.4))) - ((v_up[V(1)] * v_size) * V(0.2)))}));
                        (v_s = ((v_p - v_hit({(v_n - V(1))})) / V(0.2)));
                        (v_alpha = (V(1) - v_sstep({V(0.4), V(1), v_s})));
                    }else{
                        V v_k = V(1);
                        while(([&](V t)->V{return bool(t) ? V(v_p >= v_hit({v_k})) : t;})(V(v_k < (v_n - V(1))))){
                            verifyBudget();
                            (v_k++);
                        }
                        (v_P0 = v_contact({v_gl[(v_k - V(1))]}));
                        (v_P1 = v_contact({v_gl[v_k]}));
                        (v_s = ((v_p - v_hit({(v_k - V(1))})) / (v_hit({v_k}) - v_hit({(v_k - V(1))}))));
                    }
                }
                if(([&](V t)->V{return bool(t) ? t : V(!v_isMain({v_it}));})(([&](V t)->V{return bool(t) ? t : V(v_s > V(1));})(V(v_alpha <= V(0.01))))){
                    return V{};
                }
                V v_arc = (([&](V t)->V{return bool(t) ? V(v_p < v_hit({V(0)})) : t;})(v_solo) ? ((v_size * V(0.85)) * (V(1) - (v_s * v_s))) : (((V(4) * v_H) * v_s) * (V(1) - v_s)));
                V v_bx = (v_lerp({v_P0[V(0)], v_P1[V(0)], v_s}) + (v_up[V(0)] * v_arc));
                V v_by = (v_lerp({v_P0[V(1)], v_P1[V(1)], v_s}) + (v_up[V(1)] * v_arc));
                v_postLocal({v_it, formula([=](Arguments args74) mutable -> V {
                    V v_env2 = args74[0];
                    V v_b = args74[1];
                    V v_x = args74[2];
                    V v_A = args74[3];
                    return v_env2.invoke(L"circle"_k, {v_bx, v_by, v_R, v_env2[L"sc"_k][L"accent"_k], V(nullptr), V(1), (v_A * v_alpha), V(false)});
                })});
                return {};
            })}
        })},
        {L"snapRail"_k, record({
            {L"name"_k, L"スナップ整列"_v},
            {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"assemble"_v},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args75) mutable -> V {
                V v_dur = args75[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args76) mutable -> V {
                V v_env = args76[0];
                V v_it = args76[1];
                V v_p = args76[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_size = v_it[L"size"_k];
                V v_seed = (v_it[L"seed"_k] | V(0));
                v_glyphs({v_it, formula([=](Arguments args77) mutable -> V {
                    V v_i = args77[0];
                    V v_g = args77[1];
                    V v_n = args77[2];
                    V v_d = (root[L"r"_k]({v_seed, v_i, V(53)}) * V(0.2));
                    V v_a = v_clamp({((v_p - v_d) / V(0.2))});
                    if(V(v_a <= V(0))){
                        return v_HIDE;
                    }
                    V v_ts = (V(0.46) + (root[L"r"_k]({v_seed, v_i, V(54)}) * V(0.06)));
                    V v_sgn = (V(root[L"r"_k]({v_seed, v_i, V(51)}) < V(0.5)) ? (-V(1)) : V(1));
                    V v_off0 = ((v_sgn * v_size) * (V(0.3) + (V(0.6) * root[L"r"_k]({v_seed, v_i, V(52)}))));
                    V v_rot0 = (root[L"rs"_k]({v_seed, v_i, V(55)}) * V(16));
                    V v_off;
                    V v_rot;
                    V v_sq = V(1);
                    if(V(v_p < v_ts)){
                        V v_k = (V(1) - (V(0.14) * (v_p / v_ts)));
                        (v_off = (v_off0 * v_k));
                        (v_rot = (v_rot0 * v_k));
                    }else{
                        V v_t = ((v_p - v_ts) / V(0.13));
                        if(V(v_t < V(1))){
                            V v_e = v_E[L"inCubic"_k]({v_t});
                            (v_off = ((v_off0 * V(0.86)) * (V(1) - v_e)));
                            (v_rot = ((v_rot0 * V(0.86)) * (V(1) - v_e)));
                        }else{
                            V v_u = v_clamp({((v_t - V(1)) / V(1.6))});
                            if(V(v_u >= V(1))){
                                return V(nullptr);
                            }
                            (v_off = (((((-v_sgn) * v_size) * V(0.06)) * V(std::sin(((v_PI * v_u)).number()))) * (V(1) - v_u)));
                            (v_rot = V(0));
                            (v_sq = (V(1) - ((V(0.16) * V(std::sin(((v_PI * v_clamp({(v_u * V(2))}))).number()))) * (V(1) - v_u))));
                        }
                    }
                    V v_o = record({{L"a"_k, v_a}, {L"rot"_k, v_rot}});
                    if(v_vert){
                        (v_o.at(L"dx"_k) = v_off);
                        (v_o.at(L"sx"_k) = v_sq);
                        (v_o.at(L"sy"_k) = (V(1) / V(std::sqrt((v_sq).number()))));
                    }else{
                        (v_o.at(L"dy"_k) = v_off);
                        (v_o.at(L"sy"_k) = v_sq);
                        (v_o.at(L"sx"_k) = (V(1) / V(std::sqrt((v_sq).number()))));
                    }
                    return v_o;
                })});
                if(V(!v_isPrimary({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args78) mutable -> V {
                    V v_env2 = args78[0];
                    V v_b = args78[1];
                    V v_x = args78[2];
                    V v_A = args78[3];
                    V v_grow = v_oQuart({(v_p / V(0.4))});
                    V v_flash = V(std::exp(((-V(std::pow((((v_p - V(0.6)) / V(0.05))).number(), (V(2)).number())))).number()));
                    V v_gone = v_sstep({V(0.68), V(0.95), v_p});
                    if(([&](V t)->V{return bool(t) ? t : V(v_gone >= V(1));})(V(v_grow <= V(0)))){
                        return V{};
                    }
                    V v_t = (maximum({V(2), (v_size * V(0.028))}) * (V(1) + (v_flash * V(1.2))));
                    V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k]);
                    V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k]);
                    V sourceentry79 = v_lines({v_x, v_b});
                    for(V entry79 : sourceentry79.each()){
                        verifyBudget();
                        V v_L = entry79;
                        V v_half = (((v_L[L"u1"_k] - v_L[L"u0"_k]) / V(2)) + (v_size * V(0.15)));
                        V v_c = ((v_L[L"u0"_k] + v_L[L"u1"_k]) / V(2));
                        V v_len = ((v_half * v_grow) * (V(1) - v_gone));
                        V v_v = (v_L[L"v"_k] + ((((v_vert ? (-V(1)) : V(1)) * v_size) * V(0.62)) * (v_vert ? v_isx : v_isy)));
                        if(v_vert){
                            v_env2.invoke(L"rect"_k, {(v_v - (v_t / V(2))), (v_c - v_len), v_t, (v_len * V(2)), v_env2[L"sc"_k][L"accent"_k], v_A, V(false)});
                        }else{
                            v_env2.invoke(L"rect"_k, {(v_c - v_len), (v_v - (v_t / V(2))), (v_len * V(2)), v_t, v_env2[L"sc"_k][L"accent"_k], v_A, V(false)});
                        }
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"fanOpen"_k, record({
            {L"name"_k, L"扇開き"_v},
            {L"tags"_k, list({L"emotional"_v, L"graphic"_v, L"calm"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"spin"_v},
            {L"inDur"_k, formula([=](Arguments args80) mutable -> V {
                V v_dur = args80[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
            })},
            {L"apply"_k, formula([=](Arguments args81) mutable -> V {
                V v_env = args81[0];
                V v_it = args81[1];
                V v_p = args81[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_b = v_box({v_it});
                V v_R0 = ((v_size * V(0.8)) + ((v_vert ? v_b[L"w"_k] : v_b[L"h"_k]) / V(2)));
                V v_pv = (v_vert ? list({(v_b[L"x0"_k] - v_R0), (v_b[L"y0"_k] + (v_size * V(0.5)))}) : list({(v_b[L"x0"_k] + (v_size * V(0.5))), (v_b[L"y1"_k] + v_R0)}));
                V v_aMin = V(1000000000);
                V sourceentry82 = v_b[L"lay"_k];
                for(V entry82 : sourceentry82.each()){
                    verifyBudget();
                    V v_g = entry82;
                    V item83 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item83[0u];
                    V v_gy = item83[1u];
                    (v_aMin = minimum({v_aMin, V(std::atan2(((v_gy - v_pv[V(1)])).number(), ((v_gx - v_pv[V(0)])).number()))}));
                }
                V v_a0 = (v_aMin - V(0.45));
                V v_e = v_oBack({v_p, V(1.15)});
                v_glyphs({v_it, formula([=](Arguments args84) mutable -> V {
                    V v_i = args84[0];
                    V v_g = args84[1];
                    V item85 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item85[0u];
                    V v_gy = item85[1u];
                    V v_vx = (v_gx - v_pv[V(0)]);
                    V v_vy = (v_gy - v_pv[V(1)]);
                    V v_d = ((v_a0 - V(std::atan2((v_vy).number(), (v_vx).number()))) * (V(1) - v_e));
                    V v_c = V(std::cos((v_d).number()));
                    V v_s = V(std::sin((v_d).number()));
                    V v_nx = ((v_c * v_vx) - (v_s * v_vy));
                    V v_ny = ((v_s * v_vx) + (v_c * v_vy));
                    return record({{L"dx"_k, (v_nx - v_vx)}, {L"dy"_k, (v_ny - v_vy)}, {L"rot"_k, (v_d / v_DEG)}, {L"a"_k, v_clamp({(v_p * V(3.5))})}});
                })});
                return {};
            })}
        })},
        {L"cylinder"_k, record({
            {L"name"_k, L"円筒回転"_v},
            {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"spin"_v},
            {L"apply"_k, formula([=](Arguments args86) mutable -> V {
                V v_env = args86[0];
                V v_it = args86[1];
                V v_p = args86[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_b = v_box({v_it});
                V v_U0 = (v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]);
                V v_U1 = (v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]);
                V v_uc = ((v_U0 + v_U1) / V(2));
                V v_R = (maximum({(v_size * V(0.6)), ((v_U1 - v_U0) / V(2))}) / V(1.2));
                V v_dir = v_dirOf({v_env, V(61)});
                V v_phi = ((v_dir * (V(1) - v_oQuart({v_p}))) * V(2.4));
                V v_flat = v_sstep({V(0.5), V(1), v_p});
                V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
                V v_col = v_colOf({v_it});
                V v_A = v_clamp({(v_p * V(6))});
                v_glyphs({v_it, formula([=](Arguments args87) mutable -> V {
                    V v_i = args87[0];
                    V v_g = args87[1];
                    V item88 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item88[0u];
                    V v_gy = item88[1u];
                    V v_u = ((v_vert ? v_gy : v_gx) - v_uc);
                    V v_th = ((v_u / v_R) + v_phi);
                    V v_cu = V(std::cos((v_th).number()));
                    if(([&](V t)->V{return bool(t) ? V(v_flat < V(0.5)) : t;})(V(v_cu <= V(0.04)))){
                        return v_HIDE;
                    }
                    V v_nu = v_lerp({(v_R * V(std::sin((v_th).number()))), v_u, v_flat});
                    V v_k = v_lerp({maximum({V(0.04), v_cu}), V(1), v_flat});
                    V v_o = record({{L"a"_k, (v_A * v_lerp({v_clamp({(v_cu * V(1.6))}), V(1), v_flat}))}, {L"color"_k, root[L"mix"_k]({v_col, v_bg, ((V(1) - v_lerp({v_clamp({v_cu}), V(1), v_flat})) * V(0.6))})}});
                    if(v_vert){
                        (v_o.at(L"dy"_k) = (v_nu - v_u));
                        (v_o.at(L"sy"_k) = v_k);
                    }else{
                        (v_o.at(L"dx"_k) = (v_nu - v_u));
                        (v_o.at(L"sx"_k) = v_k);
                    }
                    return v_o;
                })});
                return {};
            })}
        })},
        {L"shuffle"_k, record({
            {L"name"_k, L"シャッフル"_v},
            {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"scramble"_v},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args89) mutable -> V {
                V v_dur = args89[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args90) mutable -> V {
                V v_env = args90[0];
                V v_it = args90[1];
                V v_p = args90[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_size = v_it[L"size"_k];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_S = record({{L"lay"_k, V(nullptr)}, {L"perm"_k, V(nullptr)}});
                v_addPre({v_it, formula([=](Arguments args91) mutable -> V {
                    V v_env2 = args91[0];
                    V v_x = args91[1];
                    V v_lay = root[L"layoutText"_k]({v_x});
                    V v_ids = v_lay.invoke(L"filter"_k, {formula([&](Arguments args92) mutable -> V {
                        V v_g = args92[0];
                        return V(!v_isBlank({v_g[L"ch"_k]}));
                    })}).invoke(L"map"_k, {formula([&](Arguments args93) mutable -> V {
                        V v_g = args93[0];
                        return v_g[L"i"_k];
                    })});
                    V v_n = v_ids[L"length"_k];
                    V v_arr = v_ids.invoke(L"slice"_k);
                    for(V v_k = (v_n - V(1)); V(v_k > V(0)); (v_k--)){
                        verifyBudget();
                        V v_j = V(std::floor(((root[L"r"_k]({v_seed, v_k, V(71)}) * (v_k + V(1)))).number()));
                        V v_t = v_arr[v_k];
                        (v_arr.at(v_k) = v_arr[v_j]);
                        (v_arr.at(v_j) = v_t);
                    }
                    if(([&](V t)->V{return bool(t) ? v_arr.invoke(L"every"_k, {formula([&](Arguments args94) mutable -> V {
                        V v_v = args94[0];
                        V v_k = args94[1];
                        return V(v_v == v_ids[v_k]);
                    })}) : t;})(V(v_n > V(1)))){
                        v_arr.invoke(L"push"_k, {v_arr.invoke(L"shift"_k)});
                    }
                    V v_perm = cache();
                    v_ids.invoke(L"forEach"_k, {formula([&](Arguments args95) mutable -> V {
                        V v_id = args95[0];
                        V v_k = args95[1];
                        return v_perm.invoke(L"set"_k, {v_id, v_arr[v_k]});
                    })});
                    (v_S.at(L"lay"_k) = v_lay);
                    (v_S.at(L"perm"_k) = v_perm);
                    return {};
                })});
                V v_A = v_clamp({(v_p / V(0.12))});
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                v_glyphs({v_it, formula([=](Arguments args96) mutable -> V {
                    V v_i = args96[0];
                    V v_g = args96[1];
                    V v_n = args96[2];
                    if(V(!v_S[L"lay"_k])){
                        return V(nullptr);
                    }
                    V v_src = v_S[L"lay"_k][([&](V t)->V{return t.present() ? t : v_i;})(v_S[L"perm"_k].invoke(L"get"_k, {v_i}))];
                    V v_q = v_stg({v_clamp({((v_p - V(0.16)) / V(0.84))}), root[L"r"_k]({v_seed, v_i, V(72)}), V(0.3)});
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    V item97 = v_glyphPos({v_src, v_isx, v_isy});
                    V v_sx0 = item97[0u];
                    V v_sy0 = item97[1u];
                    V item98 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_tx = item98[0u];
                    V v_ty = item98[1u];
                    V v_ex = (v_sx0 - v_tx);
                    V v_ey = (v_sy0 - v_ty);
                    V v_d = V(std::hypot((v_ex).number(), (v_ey).number()));
                    V v_e = v_ioCubic({v_q});
                    if(V(v_d < V(0.5))){
                        return record({{L"a"_k, v_A}, {L"s"_k, v_lerp({V(0.8), V(1), v_oBack({v_q, V(2)})})}});
                    }
                    V v_sgn = (V((v_vert ? v_ey : v_ex) > V(0)) ? V(1) : (-V(1)));
                    V v_h = (minimum({(v_size * V(0.85)), (v_d * V(0.4))}) * V(std::sin(((v_PI * v_e)).number())));
                    V v_nx = (((-v_ey) / v_d) * v_sgn);
                    V v_ny = ((v_ex / v_d) * v_sgn);
                    return record({{L"dx"_k, ((v_ex * (V(1) - v_e)) + ((v_nx * v_h) * (v_vert ? (-V(1)) : V(1))))}, {L"dy"_k, ((v_ey * (V(1) - v_e)) + ((v_ny * v_h) * (v_vert ? (-V(1)) : V(1))))}, {L"s"_k, (V(1) + ((v_sgn * V(0.14)) * V(std::sin(((v_PI * v_e)).number()))))}, {L"a"_k, v_A}});
                })});
                return {};
            })}
        })},
        {L"stopMotion"_k, record({
            {L"name"_k, L"コマ撮り"_v},
            {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"pop"_v},
            {L"minDur"_k, V(0.5)},
            {L"inDur"_k, formula([=](Arguments args99) mutable -> V {
                V v_dur = args99[0];
                return v_clamp({(v_dur * V(0.45)), V(0.25), V(0.8)});
            })},
            {L"apply"_k, formula([=](Arguments args100) mutable -> V {
                V v_env = args100[0];
                V v_it = args100[1];
                V v_p = args100[2];
                V v_size = v_it[L"size"_k];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_K = V(5);
                v_glyphs({v_it, formula([=](Arguments args101) mutable -> V {
                    V v_i = args101[0];
                    V v_g = args101[1];
                    V v_n = args101[2];
                    V v_q = v_stg({v_p, ((root[L"r"_k]({v_seed, v_i, V(81)}) * V(0.5)) + (v_ordLR({v_i, v_n}) * V(0.5))), V(0.45)});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    V v_k = minimum({(v_K - V(1)), V(std::floor(((v_q * v_K)).number()))});
                    if(V(v_k >= (v_K - V(1)))){
                        return V(nullptr);
                    }
                    V v_f = (V(1) - v_oCubic({(v_k / (v_K - V(1)))}));
                    V v_ang = (root[L"r"_k]({v_seed, v_i, V(82)}) * v_TAU);
                    V v_D = (v_size * (V(0.7) + (V(0.5) * root[L"r"_k]({v_seed, v_i, V(83)}))));
                    return record({{L"dx"_k, (((V(std::cos((v_ang).number())) * v_D) * v_f) + ((root[L"rs"_k]({v_seed, v_i, v_k, V(84)}) * v_size) * V(0.05)))}, {L"dy"_k, (((V(std::sin((v_ang).number())) * v_D) * v_f) + ((root[L"rs"_k]({v_seed, v_i, v_k, V(85)}) * v_size) * V(0.05)))}, {L"rot"_k, (((root[L"rs"_k]({v_seed, v_i, v_k, V(86)}) * V(22)) * v_f) + ((root[L"rs"_k]({v_seed, v_i, V(87)}) * V(6)) * v_f))}, {L"s"_k, (V(1) + ((root[L"rs"_k]({v_seed, v_i, v_k, V(88)}) * V(0.14)) * v_f))}});
                })});
                return {};
            })}
        })},
        {L"ripple"_k, record({
            {L"name"_k, L"波紋"_v},
            {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"graphic"_v})},
            {L"w"_k, V(1)},
            {L"ae"_k, L"pop"_v},
            {L"apply"_k, formula([=](Arguments args102) mutable -> V {
                V v_env = args102[0];
                V v_it = args102[1];
                V v_p = args102[2];
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_b0 = v_box({v_it});
                V v_Rmax = ((V(std::hypot((v_b0[L"w"_k]).number(), (v_b0[L"h"_k]).number())) / V(2)) + (v_size * V(0.3)));
                v_glyphs({v_it, formula([=](Arguments args103) mutable -> V {
                    V v_i = args103[0];
                    V v_g = args103[1];
                    V item104 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item104[0u];
                    V v_gy = item104[1u];
                    V v_vx = (v_gx - v_b0[L"cx"_k]);
                    V v_vy = (v_gy - v_b0[L"cy"_k]);
                    V v_d = V(std::hypot((v_vx).number(), (v_vy).number()));
                    V v_pd = ((V(0.68) * v_d) / v_Rmax);
                    V v_q = v_clamp({((v_p - v_pd) / V(0.32))});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    V v_w = (V(std::sin((((v_q * v_PI) * V(2))).number())) * V(std::pow(((V(1) - v_q)).number(), (V(2)).number())));
                    V v_push = ((v_size * V(0.28)) * v_w);
                    V v_o = record({{L"s"_k, (V(1) + ((V(0.4) * V(std::sin(((v_q * v_PI)).number()))) * (V(1) - v_q)))}, {L"a"_k, v_clamp({(v_q * V(5))})}});
                    if(V(v_d > V(1))){
                        (v_o.at(L"dx"_k) = ((v_vx / v_d) * v_push));
                        (v_o.at(L"dy"_k) = ((v_vy / v_d) * v_push));
                    }
                    return v_o;
                })});
                if(V(!v_isMain({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args105) mutable -> V {
                    V v_env2 = args105[0];
                    V v_b = args105[1];
                    V v_x = args105[2];
                    V v_A = args105[3];
                    V v_lw = maximum({V(1.5), (v_size * V(0.022))});
                    for(V v_k = V(0); V(v_k < V(2)); (v_k++)){
                        verifyBudget();
                        V v_f = v_clamp({((v_p / V(0.68)) - (v_k * V(0.12)))});
                        if(V(v_f <= V(0))){
                            continue;
                        }
                        V v_r = ((v_Rmax * v_f) * V(1.05));
                        V v_a = ((v_A * (V(1) - v_f)) * (v_k ? V(0.5) : V(0.85)));
                        if(([&](V t)->V{return bool(t) ? V(v_r > V(1)) : t;})(V(v_a > V(0.01)))){
                            v_env2.invoke(L"circle"_k, {v_b[L"cx"_k], v_b[L"cy"_k], v_r, V(nullptr), v_env2[L"sc"_k][L"accent"_k], (v_lw * (V(1) - (v_f * V(0.5)))), v_a, V(false)});
                        }
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"zipper"_k, record({
            {L"name"_k, L"ジッパー"_v},
            {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"slice"_v},
            {L"inDur"_k, formula([=](Arguments args106) mutable -> V {
                V v_dur = args106[0];
                return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
            })},
            {L"apply"_k, formula([=](Arguments args107) mutable -> V {
                V v_env = args107[0];
                V v_it = args107[1];
                V v_p = args107[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_b = v_box({v_it});
                V v_U0 = (v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]);
                V v_U1 = (v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]);
                V v_Lv = (v_size * V(2.4));
                V v_A = (v_size * V(0.8));
                V v_s = v_lerp({(v_U0 - (v_size * V(0.3))), (v_U1 + (v_size * V(0.4))), v_E[L"inOutSine"_k]({v_clamp({(v_p / V(0.92))})})});
                V v_fade = v_clamp({(v_p * V(5))});
                V v_solo = V(v_glyphN({v_it}) <= V(1));
                v_glyphs({v_it, formula([=](Arguments args108) mutable -> V {
                    V v_i = args108[0];
                    V v_g = args108[1];
                    V item109 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item109[0u];
                    V v_gy = item109[1u];
                    V v_u = (v_vert ? v_gy : v_gx);
                    V v_o = v_clamp({(((v_u - v_s) / v_Lv) + V(0.25))});
                    if(V(v_o <= V(0))){
                        return V(nullptr);
                    }
                    V v_sgn = (((v_g[L"ci"_k] + (v_solo ? (v_it[L"mi"_k] | V(0)) : V(0))) % V(2)) ? V(1) : (-V(1)));
                    V v_e = (V(std::pow((v_o).number(), (V(0.8)).number())) * v_A);
                    return (v_vert ? record({{L"dx"_k, (v_sgn * v_e)}, {L"rot"_k, (((-v_sgn) * V(14)) * v_o)}, {L"a"_k, v_fade}}) : record({{L"dy"_k, (v_sgn * v_e)}, {L"rot"_k, ((v_sgn * V(14)) * v_o)}, {L"a"_k, v_fade}}));
                })});
                if(V(!v_isPrimary({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args110) mutable -> V {
                    V v_env2 = args110[0];
                    V v_bb = args110[1];
                    V v_x = args110[2];
                    V v_A2 = args110[3];
                    V v_a = ((v_A2 * v_fade) * (V(1) - v_sstep({V(0.82), V(0.98), v_p})));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V v_w = (v_size * V(0.3));
                    V v_h = (v_size * V(0.46));
                    V v_col = v_env2[L"sc"_k][L"accent"_k];
                    V sourceentry111 = v_lines({v_x, v_bb});
                    for(V entry111 : sourceentry111.each()){
                        verifyBudget();
                        V v_L = entry111;
                        V item112 = v_pt({v_vert, v_s, v_L[L"v"_k]});
                        V v_px = item112[0u];
                        V v_py = item112[1u];
                        if(v_vert){
                            v_env2.invoke(L"rrect"_k, {(v_px - (v_h / V(2))), (v_py - (v_w / V(2))), v_h, v_w, (v_w * V(0.2)), v_col, v_a, V(false)});
                        }else{
                            v_env2.invoke(L"rrect"_k, {(v_px - (v_w / V(2))), (v_py - (v_h / V(2))), v_w, v_h, (v_w * V(0.2)), v_col, v_a, V(false)});
                        }
                        V v_tab = (v_size * V(0.2));
                        if(v_vert){
                            v_env2.invoke(L"rect"_k, {(v_px + (v_h / V(2))), (v_py - (v_tab * V(0.25))), v_tab, (v_tab * V(0.5)), v_col, v_a, V(false)});
                        }else{
                            v_env2.invoke(L"rect"_k, {(v_px - (v_tab * V(0.25))), (v_py + (v_h / V(2))), (v_tab * V(0.5)), v_tab, v_col, v_a, V(false)});
                        }
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"zoomAlt"_k, record({
            {L"name"_k, L"交互ズーム"_v},
            {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"zoom"_v},
            {L"apply"_k, formula([=](Arguments args113) mutable -> V {
                V v_env = args113[0];
                V v_it = args113[1];
                V v_p = args113[2];
                V v_size = v_it[L"size"_k];
                V v_bl = minimum({V(30), (v_size * V(0.1))});
                v_glyphs({v_it, formula([=](Arguments args114) mutable -> V {
                    V v_i = args114[0];
                    V v_g = args114[1];
                    V v_n = args114[2];
                    V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.35)});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    if(V(((v_g[L"ci"_k] + (V(v_glyphN({v_it}) <= V(1)) ? (v_it[L"mi"_k] | V(0)) : V(0))) % V(2)) == V(0))){
                        V v_e = v_oQuint({v_q});
                        return record({{L"s"_k, v_lerp({V(2.4), V(1), v_e})}, {L"blur"_k, (v_bl * (V(1) - v_e))}, {L"a"_k, v_clamp({(v_q * V(2.5))})}});
                    }
                    return record({{L"s"_k, maximum({V(0.02), v_oBack({v_q, V(2.2)})})}, {L"a"_k, v_clamp({(v_q * V(4))})}});
                })});
                return {};
            })}
        })},
        {L"tiltUp"_k, record({
            {L"name"_k, L"起立"_v},
            {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"stretch"_v},
            {L"apply"_k, formula([=](Arguments args115) mutable -> V {
                V v_env = args115[0];
                V v_it = args115[1];
                V v_p = args115[2];
                V v_th = (V(86) * v_spring({v_p, V(3.2), V(1.25)}));
                V v_k = maximum({V(0.03), V(std::cos(((v_th * v_DEG)).number()))});
                V v_b = v_box({v_it});
                V v_size = v_it[L"size"_k];
                V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
                V v_col = v_colOf({v_it});
                V v_main = v_isMain({v_it});
                (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_k));
                (v_it.at(L"_m"_k) = V(nullptr));
                (v_it.at(L"_lay"_k) = V(nullptr));
                v_moveLocal({v_it, V(0), (v_b[L"y1"_k] * (V(1) - v_k))});
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(6))})));
                if(v_isHex({v_it[L"color"_k]})){
                    (v_it.at(L"color"_k) = root[L"mix"_k]({v_col, v_bg, ((V(1) - v_k) * V(0.55))}));
                }
                if(V(!v_main)){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args116) mutable -> V {
                    V v_env2 = args116[0];
                    V v_bb = args116[1];
                    V v_x = args116[2];
                    V v_A = args116[3];
                    V v_a = (v_A * (V(1) - v_sstep({V(0.35), V(0.8), v_p})));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V v_m = (v_size * V(0.2));
                    V v_t = maximum({V(1.5), (v_size * V(0.025))});
                    v_env2.invoke(L"rect"_k, {(v_bb[L"x0"_k] - v_m), (v_bb[L"y1"_k] + v_t), (v_bb[L"w"_k] + (v_m * V(2))), v_t, v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                    return {};
                })});
                return {};
            })}
        })},
        {L"stickerPeel"_k, record({
            {L"name"_k, L"シール貼り"_v},
            {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"wipe"_v},
            {L"minDur"_k, V(0.5)},
            {L"inDur"_k, formula([=](Arguments args117) mutable -> V {
                V v_dur = args117[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.85)});
            })},
            {L"apply"_k, formula([=](Arguments args118) mutable -> V {
                V v_env = args118[0];
                V v_it = args118[1];
                V v_p = args118[2];
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_pad = (v_size * V(0.12));
                V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
                V v_col = v_colOf({v_it});
                V v_qf = formula([=](Arguments args119) mutable -> V {
                    V v_i = args119[0];
                    V v_n = args119[1];
                    return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.5)});
                });
                V v_geo = formula([=](Arguments args120) mutable -> V {
                    V v_g = args120[0];
                    V v_u = args120[1];
                    V item121 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item121[0u];
                    V v_gy = item121[1u];
                    V v_hw = (((v_g[L"w"_k] * v_isx) / V(2)) + v_pad);
                    V v_hh = (((v_g[L"h"_k] * v_isy) / V(2)) + v_pad);
                    V v_L = (v_gx - v_hw);
                    V v_B = (v_gy + v_hh);
                    V v_Sd = ((v_hw * V(2)) + (v_hh * V(2)));
                    return record({{L"gx"_k, v_gx}, {L"gy"_k, v_gy}, {L"L"_k, v_L}, {L"R"_k, (v_gx + v_hw)}, {L"T"_k, (v_gy - v_hh)}, {L"B"_k, v_B}, {L"c"_k, (v_lerp({(-V(0.02)), V(1.02), v_ioCubic({v_u})}) * v_Sd)}});
                });
                V v_quad = formula([=](Arguments args122) mutable -> V {
                    V v_G = args122[0];
                    return list({list({v_G[L"L"_k], v_G[L"T"_k]}), list({v_G[L"R"_k], v_G[L"T"_k]}), list({v_G[L"R"_k], v_G[L"B"_k]}), list({v_G[L"L"_k], v_G[L"B"_k]})});
                });
                V v_side = formula([=](Arguments args123) mutable -> V {
                    V v_G = args123[0];
                    return formula([=](Arguments args124) mutable -> V {
                        V v_v = args124[0];
                        return (v_G[L"c"_k] - ((v_v[V(0)] - v_G[L"L"_k]) + (v_G[L"B"_k] - v_v[V(1)])));
                    });
                });
                v_clipLocal({v_it, formula([=](Arguments args125) mutable -> V {
                    V v_ctx = args125[0];
                    V v_b = args125[1];
                    V v_x = args125[2];
                    V v_n = v_b[L"lay"_k][L"N"_k];
                    V v_any = V(false);
                    V sourceentry126 = v_b[L"lay"_k];
                    for(V entry126 : sourceentry126.each()){
                        verifyBudget();
                        V v_g = entry126;
                        if(v_isBlank({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_u = v_qf({v_g[L"i"_k], v_n});
                        if(V(v_u <= V(0))){
                            continue;
                        }
                        V v_G = v_geo({v_g, v_u});
                        V v_poly = (V(v_u >= V(1)) ? v_quad({v_G}) : v_clipHalf({v_quad({v_G}), v_side({v_G})}));
                        if(V(v_poly[L"length"_k] < V(3))){
                            continue;
                        }
                        v_poly.invoke(L"forEach"_k, {formula([&](Arguments args127) mutable -> V {
                            V v_v = args127[0];
                            V v_k = args127[1];
                            return (v_k ? v_ctx.invoke(L"lineTo"_k, {v_v[V(0)], v_v[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_v[V(0)], v_v[V(1)]}));
                        })});
                        v_ctx.invoke(L"closePath"_k);
                        (v_any = V(true));
                    }
                    if(V(!v_any)){
                        v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                    }
                    return {};
                })});
                v_addPost({v_it, formula([=](Arguments args128) mutable -> V {
                    V v_env2 = args128[0];
                    V v_x = args128[1];
                    V v_A = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])});
                    if(V(v_A <= V(0.01))){
                        return V{};
                    }
                    V v_lay = root[L"layoutText"_k]({v_x});
                    V v_n = v_lay[L"N"_k];
                    V v_ctx = v_env2[L"ctx"_k];
                    V v_lift = root[L"mix"_k]({v_col, v_bg, V(0.3)});
                    V sourceentry129 = v_lay;
                    for(V entry129 : sourceentry129.each()){
                        verifyBudget();
                        V v_g = entry129;
                        if(v_isBlank({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_u = v_qf({v_g[L"i"_k], v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u <= V(0)))){
                            continue;
                        }
                        V v_G = v_geo({v_g, v_u});
                        V v_sd = v_side({v_G});
                        V v_poly = v_clipHalf({v_quad({v_G}), formula([=](Arguments args130) mutable -> V {
                            V v_v = args130[0];
                            return (-v_sd({v_v}));
                        })});
                        if(V(v_poly[L"length"_k] < V(3))){
                            continue;
                        }
                        V v_px = (v_G[L"L"_k] + (v_G[L"c"_k] / V(2)));
                        V v_py = (v_G[L"B"_k] - (v_G[L"c"_k] / V(2)));
                        V v_kk = (V(1) - V(std::cos(((V(62) * v_DEG)).number())));
                        V v_m11 = (V(1) - (v_kk / V(2)));
                        V v_m12 = (v_kk / V(2));
                        v_ctx.invoke(L"save"_k);
                        v_toLocal({v_ctx, v_x});
                        v_ctx.invoke(L"translate"_k, {v_px, v_py});
                        v_ctx.invoke(L"transform"_k, {v_m11, v_m12, v_m12, v_m11, V(0), V(0)});
                        v_ctx.invoke(L"translate"_k, {(-v_px), (-v_py)});
                        v_ctx.invoke(L"beginPath"_k);
                        v_poly.invoke(L"forEach"_k, {formula([&](Arguments args131) mutable -> V {
                            V v_v = args131[0];
                            V v_k = args131[1];
                            return (v_k ? v_ctx.invoke(L"lineTo"_k, {v_v[V(0)], v_v[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_v[V(0)], v_v[V(1)]}));
                        })});
                        v_ctx.invoke(L"closePath"_k);
                        v_ctx.invoke(L"clip"_k);
                        V v_gi = v_g[L"i"_k];
                        root[L"drawItem"_k]({v_env2, assign({record(), v_x, v_STRIP, record({
                            {L"x"_k, V(0)},
                            {L"y"_k, V(0)},
                            {L"rot"_k, V(0)},
                            {L"skew"_k, V(0)},
                            {L"charFn"_k, formula([=](Arguments args132) mutable -> V {
                                V v_j = args132[0];
                                return (V(v_j == v_gi) ? V(nullptr) : v_HIDE);
                            })},
                            {L"shadow"_k, V(nullptr)},
                            {L"extrude"_k, V(nullptr)},
                            {L"gradient"_k, V(nullptr)},
                            {L"pattern"_k, V(nullptr)},
                            {L"color"_k, v_lift},
                            {L"strokeColor"_k, v_lift},
                            {L"alpha"_k, (v_A * v_clamp({(v_u * V(6))}))}
                        })})});
                        v_ctx.invoke(L"restore"_k);
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"crumple"_k, record({
            {L"name"_k, L"くしゃ戻り"_v},
            {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
            {L"w"_k, V(0.7)},
            {L"ae"_k, L"assemble"_v},
            {L"pieces"_k, V(true)},
            {L"minDur"_k, V(0.5)},
            {L"inDur"_k, formula([=](Arguments args133) mutable -> V {
                V v_dur = args133[0];
                return v_clamp({(v_dur * V(0.45)), V(0.22), V(0.8)});
            })},
            {L"apply"_k, formula([=](Arguments args134) mutable -> V {
                V v_env = args134[0];
                V v_it = args134[1];
                V v_p = args134[2];
                if(V(v_p >= V(1))){
                    return V{};
                }
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_N = maximum({V(1), root[L"layoutText"_k]({v_it})[L"N"_k]});
                if(([&](V t)->V{return bool(t) ? t : v_it[L"gradient"_k];})(V(v_it[L"fill"_k] == V(false)))){
                    v_glyphs({v_it, formula([=](Arguments args135) mutable -> V {
                        V v_i = args135[0];
                        V v_g = args135[1];
                        V v_n = args135[2];
                        V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                        if(V(v_q <= V(0))){
                            return v_HIDE;
                        }
                        if(V(v_q >= V(1))){
                            return V(nullptr);
                        }
                        V v_e = v_oBack({v_q, V(1.6)});
                        return record({{L"s"_k, v_lerp({V(0.35), V(1), v_e})}, {L"rot"_k, ((root[L"rs"_k]({v_seed, v_i, V(92)}) * V(120)) * (V(1) - v_e))}, {L"a"_k, v_clamp({(v_q * V(4))})}});
                    })});
                    return V{};
                }
                v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args136) mutable -> V {
                    V v_ci = args136[0];
                    V v_pj = args136[1];
                    V v_pc = args136[2];
                    V v_ox = args136[3];
                    V v_oy = args136[4];
                    V v_g = args136[5];
                    V v_q = v_stg({v_p, (V(v_N > V(1)) ? (v_ci / (v_N - V(1))) : V(0)), V(0.45)});
                    if(V(v_q <= V(0))){
                        return V(nullptr);
                    }
                    if(V(v_q >= V(1))){
                        return root[L"PID"_k];
                    }
                    V v_gx = (v_g ? ((v_g[L"x"_k] + v_g[L"vx"_k]) * v_isx) : v_ox);
                    V v_gy = (v_g ? ((v_g[L"y"_k] + v_g[L"vy"_k]) * v_isy) : v_oy);
                    V v_vx = (v_ox - v_gx);
                    V v_vy = (v_oy - v_gy);
                    V v_tB = V(0.3);
                    V v_k;
                    V v_beta;
                    V v_s;
                    V v_a = V(1);
                    V v_rot;
                    V v_rot0 = (root[L"rs"_k]({v_seed, v_ci, v_pj, V(91)}) * V(160));
                    V v_beta0 = (root[L"rs"_k]({v_seed, v_ci, V(92)}) * V(2.4));
                    if(V(v_q < v_tB)){
                        V v_t = (v_q / v_tB);
                        (v_k = V(0.78));
                        (v_beta = (v_beta0 * (V(1.3) - (V(0.3) * v_t))));
                        (v_s = (V(0.72) * v_oBack({v_t, V(2)})));
                        (v_a = v_clamp({(v_t * V(4))}));
                        (v_rot = v_rot0);
                    }else{
                        V v_t = ((v_q - v_tB) / (V(1) - v_tB));
                        if(V(v_t > V(0.95))){
                            return root[L"PID"_k];
                        }
                        V v_e = v_oBack({v_t, V(1.5)});
                        (v_k = (V(0.78) * (V(1) - v_e)));
                        (v_beta = (v_beta0 * (V(1) - v_e)));
                        (v_s = v_lerp({V(0.72), V(1), v_e}));
                        (v_rot = (v_rot0 * (V(1) - v_e)));
                    }
                    V v_c = V(std::cos((v_beta).number()));
                    V v_sn = V(std::sin((v_beta).number()));
                    V v_fx = (v_vx * (V(1) - v_k));
                    V v_fy = (v_vy * (V(1) - v_k));
                    V v_nx = ((v_c * v_fx) - (v_sn * v_fy));
                    V v_ny = ((v_sn * v_fx) + (v_c * v_fy));
                    return root[L"PT"_k]({(v_nx - v_vx), (v_ny - v_vy), (v_rot + (v_beta / v_DEG)), v_s, V(1), V(0), v_a});
                })});
                return {};
            })}
        })},
        {L"noteUnfold"_k, record({
            {L"name"_k, L"手紙開き"_v},
            {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"graphic"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"pop"_v},
            {L"minDur"_k, V(0.6)},
            {L"inDur"_k, formula([=](Arguments args137) mutable -> V {
                V v_dur = args137[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args138) mutable -> V {
                V v_env = args138[0];
                V v_it = args138[1];
                V v_p = args138[2];
                V v_col = v_colOf({v_it});
                V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
                V v_size = v_it[L"size"_k];
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_qf = formula([=](Arguments args139) mutable -> V {
                    V v_i = args139[0];
                    V v_n = args139[1];
                    return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                });
                V v_T1 = list({V(0.14), V(0.52)});
                V v_T2 = list({V(0.5), V(0.94)});
                V v_op = formula([=](Arguments args140) mutable -> V {
                    V v_q = args140[0];
                    V v_T = args140[1];
                    return v_oCubic({v_clamp({((v_q - v_T[V(0)]) / (v_T[V(1)] - v_T[V(0)]))})});
                });
                V v_shade = formula([=](Arguments args141) mutable -> V {
                    V v_e = args141[0];
                    return root[L"mix"_k]({v_col, v_bg, ((V(1) - v_e) * V(0.55))});
                });
                V v_main = v_glyphs({v_it, formula([=](Arguments args142) mutable -> V {
                    V v_i = args142[0];
                    V v_g = args142[1];
                    V v_n = args142[2];
                    V v_q = v_qf({v_i, v_n});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    if(v_g[L"r90"_k]){
                        return record({{L"a"_k, v_clamp({(v_q * V(2))})}});
                    }
                    if(V(v_q < v_T1[V(1)])){
                        return record({{L"a"_k, v_clamp({(v_q / v_T1[V(0)])})}, {L"s"_k, v_lerp({V(0.9), V(1), v_oBack({(v_q / v_T1[V(0)]), V(2)})})}, {L"clipX"_k, list({(-V(0.64)), V(0.004)})}, {L"clipY"_k, list({(-V(0.66)), V(0.004)})}});
                    }
                    return record({{L"clipX"_k, list({(-V(0.7)), V(0.7)})}, {L"clipY"_k, list({(-V(0.66)), V(0.004)})}});
                })});
                v_addPost({v_it, formula([=](Arguments args143) mutable -> V {
                    V v_env2 = args143[0];
                    V v_x = args143[1];
                    v_copyDraw({v_env2, v_x, v_main, formula([=](Arguments args144) mutable -> V {
                        V v_i = args144[0];
                        V v_g = args144[1];
                        V v_n = args144[2];
                        V v_q = v_qf({v_i, v_n});
                        if(([&](V t)->V{return bool(t) ? t : v_g[L"r90"_k];})(([&](V t)->V{return bool(t) ? t : V(v_q >= v_T1[V(1)]);})(V(v_q <= v_T1[V(0)])))){
                            return v_HIDE;
                        }
                        V v_e = v_op({v_q, v_T1});
                        return record({{L"sx"_k, maximum({V(0.03), v_e})}, {L"clipX"_k, list({V(0), V(0.64)})}, {L"clipY"_k, list({(-V(0.66)), V(0.004)})}, {L"color"_k, v_shade({v_e})}});
                    }), record({{L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}})});
                    v_copyDraw({v_env2, v_x, v_main, formula([=](Arguments args145) mutable -> V {
                        V v_i = args145[0];
                        V v_g = args145[1];
                        V v_n = args145[2];
                        V v_q = v_qf({v_i, v_n});
                        if(([&](V t)->V{return bool(t) ? t : v_g[L"r90"_k];})(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= v_T2[V(0)])))){
                            return v_HIDE;
                        }
                        V v_e = v_op({v_q, v_T2});
                        return record({{L"sy"_k, maximum({V(0.03), v_e})}, {L"clipY"_k, list({V(0), V(0.66)})}, {L"clipX"_k, list({(-V(0.7)), V(0.7)})}, {L"color"_k, v_shade({v_e})}});
                    }), record({{L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}})});
                    if(([&](V t)->V{return bool(t) ? t : V(!v_isMain({v_x}));})(V(v_env2[L"pass"_k] != L"main"_v))){
                        return V{};
                    }
                    V v_A = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])});
                    V v_lay = root[L"layoutText"_k]({v_x});
                    V v_n = v_lay[L"N"_k];
                    V v_ctx = v_env2[L"ctx"_k];
                    V v_lw = maximum({V(1), (v_size * V(0.012))});
                    V v_cc = v_env2[L"sc"_k][L"sub"_k];
                    v_ctx.invoke(L"save"_k);
                    v_toLocal({v_ctx, v_x});
                    V sourceentry146 = v_lay;
                    for(V entry146 : sourceentry146.each()){
                        verifyBudget();
                        V v_g = entry146;
                        if(([&](V t)->V{return bool(t) ? t : v_g[L"r90"_k];})(v_isBlank({v_g[L"ch"_k]}))){
                            continue;
                        }
                        V v_q = v_qf({v_g[L"i"_k], v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                            continue;
                        }
                        V item147 = v_glyphPos({v_g, v_isx, v_isy});
                        V v_gx = item147[0u];
                        V v_gy = item147[1u];
                        V v_hw = ((v_g[L"w"_k] * v_isx) * V(0.55));
                        V v_hh = ((v_g[L"h"_k] * v_isy) * V(0.58));
                        V v_a = (((v_A * V(0.6)) * (V(1) - v_sstep({V(0.85), V(1), v_q}))) * v_clamp({(v_q * V(6))}));
                        v_env2.invoke(L"line"_k, {list({list({v_gx, (v_gy - v_hh)}), list({v_gx, (V(v_q < v_T1[V(1)]) ? v_gy : (v_gy + v_hh))})}), v_cc, v_lw, v_a, V(false)});
                        v_env2.invoke(L"line"_k, {list({list({(v_gx - v_hw), v_gy}), list({(V(v_q < v_T1[V(0)]) ? v_gx : (v_gx + v_hw)), v_gy})}), v_cc, v_lw, v_a, V(false)});
                    }
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })}
        })},
        {L"tornJoin"_k, record({
            {L"name"_k, L"破れ合わせ"_v},
            {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"pop"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"slice"_v},
            {L"inDur"_k, formula([=](Arguments args148) mutable -> V {
                V v_dur = args148[0];
                return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
            })},
            {L"apply"_k, formula([=](Arguments args149) mutable -> V {
                V v_env = args149[0];
                V v_it = args149[1];
                V v_p = args149[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_size = v_it[L"size"_k];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_b0 = v_box({v_it});
                V v_D = ((v_size * V(2)) + ((v_vert ? v_b0[L"h"_k] : v_b0[L"w"_k]) * V(0.25)));
                V v_e = v_oQuart({(v_p / V(0.72))});
                V v_k = (V(1) - v_e);
                V v_hit = (v_sstep({V(0.62), V(0.72), v_p}) * (V(1) - v_sstep({V(0.72), V(1), v_p})));
                V v_seam = formula([=](Arguments args150) mutable -> V {
                    V v_b = args150[0];
                    V v_U = (v_vert ? v_b[L"cy"_k] : v_b[L"cx"_k]);
                    V v_V0 = ((v_vert ? v_b[L"x0"_k] : v_b[L"y0"_k]) - (v_size * V(0.15)));
                    V v_V1 = ((v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]) + (v_size * V(0.15)));
                    V v_K = V(11);
                    V v_out = list({});
                    for(V v_j = V(0); V(v_j <= v_K); (v_j++)){
                        verifyBudget();
                        v_out.invoke(L"push"_k, {list({((v_U + ((root[L"rs"_k]({v_seed, v_j, V(95)}) * v_size) * V(0.1))) + ((((v_j % V(2)) ? V(1) : (-V(1))) * v_size) * V(0.03))), v_lerp({v_V0, v_V1, (v_j / v_K)})})});
                    }
                    return v_out;
                });
                V v_half = formula([=](Arguments args151) mutable -> V {
                    V v_b = args151[0];
                    V v_side = args151[1];
                    V v_ov = fallback(args151[2], V(0));
                    V v_s = v_seam({v_b});
                    V v_far = ((v_vert ? v_b[L"h"_k] : v_b[L"w"_k]) + (v_size * V(6)));
                    V v_U = (v_vert ? v_b[L"cy"_k] : v_b[L"cx"_k]);
                    V v_pts = v_s.invoke(L"map"_k, {formula([&](Arguments args152) mutable -> V {
                        V item153 = args152[0];
                        V v_u = item153[0u];
                        V v_v = item153[1u];
                        return v_pt({v_vert, (v_u - (v_side * v_ov)), v_v});
                    })});
                    V v_cap = list({v_pt({v_vert, (v_U + (v_side * v_far)), v_s[(v_s[L"length"_k] - V(1))][V(1)]}), v_pt({v_vert, (v_U + (v_side * v_far)), v_s[V(0)][V(1)]})});
                    return v_pts.invoke(L"concat"_k, {v_cap});
                });
                V v_path = formula([=](Arguments args154) mutable -> V {
                    V v_ctx = args154[0];
                    V v_poly = args154[1];
                    v_poly.invoke(L"forEach"_k, {formula([&](Arguments args155) mutable -> V {
                        V v_q = args155[0];
                        V v_j = args155[1];
                        return (v_j ? v_ctx.invoke(L"lineTo"_k, {v_q[V(0)], v_q[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_q[V(0)], v_q[V(1)]}));
                    })});
                    v_ctx.invoke(L"closePath"_k);
                    return {};
                });
                V v_shift = formula([=](Arguments args156) mutable -> V {
                    V v_x = args156[0];
                    V v_side = args156[1];
                    V v_o = assign({record(), v_x});
                    V v_d = ((v_side * v_D) * v_k);
                    if(v_vert){
                        (v_o.at(L"y"_k) += v_d);
                    }else{
                        (v_o.at(L"x"_k) += v_d);
                    }
                    (v_o.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_x[L"rot"_k]) + ((v_side * V(5)) * v_k)));
                    return v_o;
                });
                V v_fib = v_pick({v_env[L"sc"_k][L"fg"_k]});
                V v_fa = (V(1) - v_sstep({V(0.7), V(0.95), v_p}));
                V v_prim = v_isPrimary({v_it});
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(5))})));
                V v_jolt = (((v_hit * v_size) * V(0.035)) * V(std::sin(((v_p * V(90))).number())));
                if(v_vert){
                    (v_it.at(L"x"_k) += v_jolt);
                }else{
                    (v_it.at(L"y"_k) += v_jolt);
                }
                V v_fibres = formula([=](Arguments args157) mutable -> V {
                    V v_env2 = args157[0];
                    V v_q = args157[1];
                    V v_ctx = v_env2[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_toLocal({v_ctx, v_q});
                    v_env2.invoke(L"line"_k, {v_seam({v_box({v_q})}).invoke(L"map"_k, {formula([&](Arguments args158) mutable -> V {
                        V item159 = args158[0];
                        V v_u = item159[0u];
                        V v_v = item159[1u];
                        return v_pt({v_vert, v_u, v_v});
                    })}), root[L"mix"_k]({v_fib, v_pick({v_env2[L"sc"_k][L"bg"_k]}), V(0.35)}), maximum({V(1), (v_size * V(0.018))}), ((v_fa * V(0.8)) * v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_q[L"alpha"_k])})), V(false)});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                });
                if(V(v_k <= V(0.0001))){
                    if(([&](V t)->V{return bool(t) ? v_prim : t;})(V(v_fa > V(0.01)))){
                        v_addPost({v_it, formula([=](Arguments args160) mutable -> V {
                            V v_env2 = args160[0];
                            V v_x = args160[1];
                            if(V(v_env2[L"pass"_k] == L"main"_v)){
                                v_fibres({v_env2, v_x});
                            }
                            return {};
                        })});
                    }
                    return V{};
                }
                V v_dX = (-(v_vert ? V(0) : (v_D * v_k)));
                V v_dY = (-(v_vert ? (v_D * v_k) : V(0)));
                V v_dR = ((-V(5)) * v_k);
                (v_it.at(L"x"_k) += v_dX);
                (v_it.at(L"y"_k) += v_dY);
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_dR));
                v_clipLocal({v_it, formula([=](Arguments args161) mutable -> V {
                    V v_ctx = args161[0];
                    V v_b = args161[1];
                    return v_path({v_ctx, v_half({v_b, (-V(1))})});
                })});
                v_addPre({v_it, formula([=](Arguments args162) mutable -> V {
                    V v_env2 = args162[0];
                    V v_x = args162[1];
                    V v_o = assign({record(), v_x, record({{L"x"_k, (v_x[L"x"_k] - (V(2) * v_dX))}, {L"y"_k, (v_x[L"y"_k] - (V(2) * v_dY))}, {L"rot"_k, (([&](V t)->V{return bool(t) ? t : V(0);})(v_x[L"rot"_k]) - (V(2) * v_dR))}})});
                    V v_ctx = v_env2[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"save"_k);
                    v_toLocal({v_ctx, v_o});
                    v_path({v_ctx, v_half({v_box({v_o}), V(1), (V(1.2) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_env2[L"scale"_k]))})});
                    v_ctx.invoke(L"restore"_k);
                    v_ctx.invoke(L"clip"_k);
                    v_copyDraw({v_env2, v_o, V(nullptr), V(nullptr)});
                    v_ctx.invoke(L"restore"_k);
                    if(([&](V t)->V{return bool(t) ? v_prim : t;})(([&](V t)->V{return bool(t) ? V(v_env2[L"pass"_k] == L"main"_v) : t;})(V(v_fa > V(0.01))))){
                        v_fibres({v_env2, v_x});
                        v_fibres({v_env2, v_o});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"splitFlap"_k, record({
            {L"name"_k, L"パタパタ"_v},
            {L"tags"_k, list({L"glitch"_v, L"editorial"_v, L"graphic"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"scramble"_v},
            {L"minDur"_k, V(0.75)},
            {L"inDur"_k, formula([=](Arguments args163) mutable -> V {
                V v_dur = args163[0];
                V v_n = args163[1];
                return v_clamp({(V(0.35) + (v_n * V(0.03))), V(0.45), maximum({V(0.45), minimum({V(1), (v_dur * V(0.55))})})});
            })},
            {L"apply"_k, formula([=](Arguments args164) mutable -> V {
                V v_env = args164[0];
                V v_it = args164[1];
                V v_p = args164[2];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_col = v_colOf({v_it});
                V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
                V v_size = v_it[L"size"_k];
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_st = formula([=](Arguments args165) mutable -> V {
                    V v_i = args165[0];
                    V v_n = args165[1];
                    V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.4)});
                    V v_F = (V(3) + (v_i % V(2)));
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                        return record({{L"q"_k, v_q}, {L"F"_k, v_F}});
                    }
                    V v_x = (v_q * v_F);
                    V v_j = minimum({(v_F - V(1)), V(std::floor((v_x).number()))});
                    V v_f = (v_x - v_j);
                    V v_chOf = formula([=](Arguments args166) mutable -> V {
                        V v_k = args166[0];
                        return (V(v_k <= V(0)) ? V(nullptr) : (V(v_k >= v_F) ? L""_v : root[L"pool"_k]({L"signs"_v})[(root[L"h"_k]({v_seed, v_i, v_k, V(97)}) % root[L"pool"_k]({L"signs"_v})[L"length"_k])]));
                    });
                    return record({{L"q"_k, v_q}, {L"F"_k, v_F}, {L"j"_k, v_j}, {L"f"_k, v_f}, {L"oldCh"_k, v_chOf({v_j})}, {L"newCh"_k, v_chOf({(v_j + V(1))})}});
                });
                V v_ch = formula([=](Arguments args167) mutable -> V {
                    V v_c = args167[0];
                    return (v_c ? record({{L"ch"_k, v_c}}) : record());
                });
                V v_main = v_glyphs({v_it, formula([=](Arguments args168) mutable -> V {
                    V v_i = args168[0];
                    V v_g = args168[1];
                    V v_n = args168[2];
                    V v_S = v_st({v_i, v_n});
                    if(V(v_S[L"q"_k] <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_S[L"q"_k] >= V(1))){
                        return V(nullptr);
                    }
                    if(v_g[L"r90"_k]){
                        return record({{L"a"_k, v_S[L"q"_k]}});
                    }
                    V v_c1 = (V(v_S[L"f"_k] < V(0.5)) ? V(std::cos(((v_S[L"f"_k] * v_PI)).number())) : V(0));
                    return assign({record({{L"clipY"_k, list({(-V(0.64)), ((-V(0.64)) * v_c1)})}, {L"clipX"_k, list({(-V(0.7)), V(0.7)})}}), v_ch({v_S[L"newCh"_k]})});
                })});
                v_addPre({v_it, formula([=](Arguments args169) mutable -> V {
                    V v_env2 = args169[0];
                    V v_x = args169[1];
                    v_copyDraw({v_env2, v_x, v_main, formula([=](Arguments args170) mutable -> V {
                        V v_i = args170[0];
                        V v_g = args170[1];
                        V v_n = args170[2];
                        V v_S = v_st({v_i, v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_S[L"oldCh"_k] == V(nullptr));})(([&](V t)->V{return bool(t) ? t : v_g[L"r90"_k];})(([&](V t)->V{return bool(t) ? t : V(v_S[L"q"_k] >= V(1));})(V(v_S[L"q"_k] <= V(0)))))){
                            return v_HIDE;
                        }
                        V v_c2 = (V(v_S[L"f"_k] >= V(0.5)) ? (-V(std::cos(((v_S[L"f"_k] * v_PI)).number()))) : V(0));
                        return assign({record({{L"clipY"_k, list({(V(0.64) * v_c2), V(0.66)})}, {L"clipX"_k, list({(-V(0.7)), V(0.7)})}}), v_ch({v_S[L"oldCh"_k]})});
                    }), record({{L"shadow"_k, V(nullptr)}})});
                    return {};
                })});
                v_addPost({v_it, formula([=](Arguments args171) mutable -> V {
                    V v_env2 = args171[0];
                    V v_x = args171[1];
                    v_copyDraw({v_env2, v_x, v_main, formula([=](Arguments args172) mutable -> V {
                        V v_i = args172[0];
                        V v_g = args172[1];
                        V v_n = args172[2];
                        V v_S = v_st({v_i, v_n});
                        if(([&](V t)->V{return bool(t) ? t : v_g[L"r90"_k];})(([&](V t)->V{return bool(t) ? t : V(v_S[L"q"_k] >= V(1));})(V(v_S[L"q"_k] <= V(0))))){
                            return v_HIDE;
                        }
                        if(V(v_S[L"f"_k] < V(0.5))){
                            if(V(v_S[L"oldCh"_k] == V(nullptr))){
                                return v_HIDE;
                            }
                            V v_c = maximum({V(0.03), V(std::cos(((v_S[L"f"_k] * v_PI)).number()))});
                            return assign({record({{L"sy"_k, v_c}, {L"clipY"_k, list({(-V(0.64)), V(0)})}, {L"clipX"_k, list({(-V(0.7)), V(0.7)})}, {L"color"_k, root[L"mix"_k]({v_col, v_bg, ((V(1) - v_c) * V(0.5))})}}), v_ch({v_S[L"oldCh"_k]})});
                        }
                        V v_c = maximum({V(0.03), (-V(std::cos(((v_S[L"f"_k] * v_PI)).number())))});
                        return assign({record({{L"sy"_k, v_c}, {L"clipY"_k, list({V(0), V(0.66)})}, {L"clipX"_k, list({(-V(0.7)), V(0.7)})}, {L"color"_k, root[L"mix"_k]({v_col, v_bg, ((V(1) - v_c) * V(0.5))})}}), v_ch({v_S[L"newCh"_k]})});
                    }), record({{L"shadow"_k, V(nullptr)}})});
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    V v_A = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])});
                    V v_lay = root[L"layoutText"_k]({v_x});
                    V v_n = v_lay[L"N"_k];
                    V v_ctx = v_env2[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_toLocal({v_ctx, v_x});
                    V sourceentry173 = v_lay;
                    for(V entry173 : sourceentry173.each()){
                        verifyBudget();
                        V v_g = entry173;
                        if(([&](V t)->V{return bool(t) ? t : v_g[L"r90"_k];})(v_isBlank({v_g[L"ch"_k]}))){
                            continue;
                        }
                        V v_S = v_st({v_g[L"i"_k], v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_S[L"q"_k] >= V(1));})(V(v_S[L"q"_k] <= V(0)))){
                            continue;
                        }
                        V item174 = v_glyphPos({v_g, v_isx, v_isy});
                        V v_gx = item174[0u];
                        V v_gy = item174[1u];
                        V v_w = ((v_g[L"w"_k] * v_isx) * V(1.04));
                        V v_t = maximum({V(1), (v_size * V(0.018))});
                        v_env2.invoke(L"rect"_k, {(v_gx - (v_w / V(2))), (v_gy - (v_t / V(2))), v_w, v_t, v_bg, v_A, V(false)});
                    }
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })}
        })},
        {L"overexpose"_k, record({
            {L"name"_k, L"露出オーバー"_v},
            {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"glitch"_v})},
            {L"w"_k, V(1)},
            {L"ae"_k, L"blur"_v},
            {L"inDur"_k, formula([=](Arguments args175) mutable -> V {
                V v_dur = args175[0];
                return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
            })},
            {L"apply"_k, formula([=](Arguments args176) mutable -> V {
                V v_env = args176[0];
                V v_it = args176[1];
                V v_p = args176[2];
                V v_hot = v_hotOf({v_env, v_it});
                V v_size = v_it[L"size"_k];
                V v_tF = V(0.12);
                V v_ex = (V(v_p < v_tF) ? V(1) : (V(1) - v_E[L"inOutSine"_k]({v_clamp({((v_p - v_tF) / (V(1) - v_tF))})})));
                if(V(v_p < v_tF)){
                    (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_E[L"outCubic"_k]({(v_p / v_tF)})));
                }
                if(v_isHex({v_it[L"color"_k]})){
                    (v_it.at(L"color"_k) = root[L"mix"_k]({v_it[L"color"_k], v_hot, (v_ex * V(0.96))}));
                }
                V v_sc0 = (v_isHex({v_it[L"strokeColor"_k]}) ? v_it[L"strokeColor"_k] : v_colOf({v_it}));
                if(([&](V t)->V{return bool(t) ? t : V(v_it[L"fill"_k] == V(false));})(V(v_it[L"stroke"_k] > V(0)))){
                    (v_it.at(L"strokeColor"_k) = root[L"mix"_k]({v_sc0, v_hot, (v_ex * V(0.96))}));
                }
                if(([&](V t)->V{return bool(t) ? V(v_ex > V(0.02)) : t;})(V(v_it[L"fill"_k] != V(false)))){
                    (v_it.at(L"stroke"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"stroke"_k]) + ((v_size * V(0.045)) * v_ex)));
                    (v_it.at(L"strokeColor"_k) = (V(v_it[L"stroke"_k] > (((v_size * V(0.045)) * v_ex) + V(0.01))) ? v_it[L"strokeColor"_k] : root[L"mix"_k]({v_colOf({v_it}), v_hot, V(1)})));
                    (v_it.at(L"strokeUnder"_k) = V(false));
                }
                (v_it.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"blur"_k]) + ((minimum({V(14), (v_size * V(0.04))}) * v_ex) * v_ex)));
                if(([&](V t)->V{return bool(t) ? V(v_ex > V(0.02)) : t;})(V(!v_it[L"shadow"_k]))){
                    (v_it.at(L"shadow"_k) = record({{L"color"_k, root[L"rgba"_k]({v_hot, (V(0.9) * v_ex)})}, {L"blur"_k, (minimum({V(90), (v_size * V(0.5))}) * v_ex)}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}}));
                }
                v_scaleAbout({v_it, (V(1) + (V(0.06) * v_ex))});
                return {};
            })}
        })},
        {L"glint"_k, record({
            {L"name"_k, L"グリント"_v},
            {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"graphic"_v})},
            {L"w"_k, V(1)},
            {L"ae"_k, L"wipe"_v},
            {L"inDur"_k, formula([=](Arguments args177) mutable -> V {
                V v_dur = args177[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
            })},
            {L"apply"_k, formula([=](Arguments args178) mutable -> V {
                V v_env = args178[0];
                V v_it = args178[1];
                V v_p = args178[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_size = v_it[L"size"_k];
                V v_kS = V(0.45);
                V v_hot = (([&](V t)->V{return bool(t) ? t : V(root[L"lum"_k]({v_pick({v_env[L"sc"_k][L"bg"_k]})}) > V(0.5));})(V(root[L"lum"_k]({v_colOf({v_it})}) > V(0.7))) ? v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]}) : L"#ffffff"_v);
                V v_geo = formula([=](Arguments args179) mutable -> V {
                    V v_b = args179[0];
                    V v_U0 = (v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]);
                    V v_U1 = (v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]);
                    V v_V0 = ((v_vert ? v_b[L"x0"_k] : v_b[L"y0"_k]) - (v_size * V(0.3)));
                    V v_V1 = ((v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]) + (v_size * V(0.3)));
                    V v_vc = ((v_V0 + v_V1) / V(2));
                    V v_bw = (v_size * V(0.55));
                    V v_sl = ((v_kS * (v_V1 - v_V0)) / V(2));
                    return record({{L"U0"_k, v_U0}, {L"U1"_k, v_U1}, {L"V0"_k, v_V0}, {L"V1"_k, v_V1}, {L"vc"_k, v_vc}, {L"bw"_k, v_bw}, {L"B"_k, v_lerp({((v_U0 - v_bw) - v_sl), ((v_U1 + v_bw) + v_sl), v_E[L"inOutSine"_k]({v_clamp({(v_p / V(0.9))})})})}, {L"big"_k, ((v_U1 - v_U0) + (v_size * V(8)))}});
                });
                V v_band = formula([=](Arguments args180) mutable -> V {
                    V v_ctx = args180[0];
                    V v_G = args180[1];
                    V v_a = args180[2];
                    V v_b = args180[3];
                    V v_q = list({list({(v_a - (v_kS * (v_G[L"V0"_k] - v_G[L"vc"_k]))), v_G[L"V0"_k]}), list({(v_b - (v_kS * (v_G[L"V0"_k] - v_G[L"vc"_k]))), v_G[L"V0"_k]}), list({(v_b - (v_kS * (v_G[L"V1"_k] - v_G[L"vc"_k]))), v_G[L"V1"_k]}), list({(v_a - (v_kS * (v_G[L"V1"_k] - v_G[L"vc"_k]))), v_G[L"V1"_k]})});
                    v_q.invoke(L"forEach"_k, {formula([&](Arguments args181) mutable -> V {
                        V item182 = args181[0];
                        V v_u = item182[0u];
                        V v_v = item182[1u];
                        V v_j = args181[1];
                        V v_P2 = v_pt({v_vert, v_u, v_v});
                        (v_j ? v_ctx.invoke(L"lineTo"_k, {v_P2[V(0)], v_P2[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_P2[V(0)], v_P2[V(1)]}));
                        return {};
                    })});
                    v_ctx.invoke(L"closePath"_k);
                    return {};
                });
                v_clipLocal({v_it, formula([=](Arguments args183) mutable -> V {
                    V v_ctx = args183[0];
                    V v_b = args183[1];
                    V v_G = v_geo({v_b});
                    v_band({v_ctx, v_G, (v_G[L"U0"_k] - v_G[L"big"_k]), v_G[L"B"_k]});
                    return {};
                })});
                V v_ghostA = (V(0.2) * v_clamp({(v_p * V(6))}));
                v_addPre({v_it, formula([=](Arguments args184) mutable -> V {
                    V v_env2 = args184[0];
                    V v_x = args184[1];
                    V v_ctx = v_env2[L"ctx"_k];
                    V v_G = v_geo({v_box({v_x})});
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"save"_k);
                    v_toLocal({v_ctx, v_x});
                    v_band({v_ctx, v_G, v_G[L"B"_k], (v_G[L"U1"_k] + v_G[L"big"_k])});
                    v_ctx.invoke(L"restore"_k);
                    v_ctx.invoke(L"clip"_k);
                    v_copyDraw({v_env2, v_x, V(nullptr), V(nullptr), record({{L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k]) * v_ghostA)}, {L"shadow"_k, V(nullptr)}})});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                v_addPost({v_it, formula([=](Arguments args185) mutable -> V {
                    V v_env2 = args185[0];
                    V v_x = args185[1];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    V v_ctx = v_env2[L"ctx"_k];
                    V v_G = v_geo({v_box({v_x})});
                    V v_A = (v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * (V(1) - v_sstep({V(0.85), V(1), v_p})));
                    V sourceentry186 = list({list({(v_G[L"B"_k] - v_G[L"bw"_k]), (v_G[L"B"_k] + (v_G[L"bw"_k] * V(0.15))), V(0.45)}), list({(v_G[L"B"_k] - (v_G[L"bw"_k] * V(0.45))), v_G[L"B"_k], V(1)})});
                    for(V entry186 : sourceentry186.each()){
                        verifyBudget();
                        V item187 = entry186;
                        V v_a = item187[0u];
                        V v_b = item187[1u];
                        V v_al = item187[2u];
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"save"_k);
                        v_toLocal({v_ctx, v_x});
                        v_band({v_ctx, v_G, v_a, v_b});
                        v_ctx.invoke(L"restore"_k);
                        v_ctx.invoke(L"clip"_k);
                        v_copyDraw({v_env2, v_x, V(nullptr), V(nullptr), record({{L"color"_k, v_hot}, {L"strokeColor"_k, v_hot}, {L"alpha"_k, (v_A * v_al)}, {L"shadow"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}})});
                        v_ctx.invoke(L"restore"_k);
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"loupe"_k, record({
            {L"name"_k, L"ルーペ"_v},
            {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"calm"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"zoom"_v},
            {L"minDur"_k, V(0.6)},
            {L"inDur"_k, formula([=](Arguments args188) mutable -> V {
                V v_dur = args188[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args189) mutable -> V {
                V v_env = args189[0];
                V v_it = args189[1];
                V v_p = args189[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_b = v_box({v_it});
                V v_U0 = (v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]);
                V v_U1 = (v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]);
                V v_V0 = (v_vert ? v_b[L"x0"_k] : v_b[L"y0"_k]);
                V v_V1 = (v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]);
                V v_vc = ((v_V0 + v_V1) / V(2));
                V v_r = maximum({(v_size * V(0.95)), ((v_V1 - v_V0) * V(0.62))});
                V v_Lc = v_lerp({(v_U0 - (v_r * V(0.7))), (v_U1 + (v_r * V(1.4))), v_E[L"inOutSine"_k]({v_clamp({(v_p / V(0.9))})})});
                V v_pre = (V(0.14) * v_clamp({(v_p * V(5))}));
                V v_fin = v_clamp({(v_p * V(6))});
                v_glyphs({v_it, formula([=](Arguments args190) mutable -> V {
                    V v_i = args190[0];
                    V v_g = args190[1];
                    V item191 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item191[0u];
                    V v_gy = item191[1u];
                    V v_u = (v_vert ? v_gy : v_gx);
                    V v_v = (v_vert ? v_gx : v_gy);
                    V v_du = (v_u - v_Lc);
                    V v_dv = (v_v - v_vc);
                    V v_d = (V(std::hypot((v_du).number(), (v_dv).number())) / v_r);
                    if(V(v_d >= V(1))){
                        return (V(v_du > V(0)) ? record({{L"a"_k, v_pre}}) : V(nullptr));
                    }
                    V v_m = (V(1) - (v_d * v_d));
                    V v_o = record({{L"s"_k, (V(1) + (V(0.6) * v_m))}, {L"a"_k, (v_fin * (V(v_du > V(0)) ? v_lerp({v_pre, V(1), minimum({V(1), (v_m * V(3))})}) : V(1)))}});
                    V v_push = (V(0.35) * v_m);
                    if(v_vert){
                        (v_o.at(L"dy"_k) = (v_du * v_push));
                        (v_o.at(L"dx"_k) = (v_dv * v_push));
                    }else{
                        (v_o.at(L"dx"_k) = (v_du * v_push));
                        (v_o.at(L"dy"_k) = (v_dv * v_push));
                    }
                    return v_o;
                })});
                if(V(!v_isPrimary({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args192) mutable -> V {
                    V v_env2 = args192[0];
                    V v_bb = args192[1];
                    V v_x = args192[2];
                    V v_A = args192[3];
                    V v_a = ((v_A * v_clamp({(v_p * V(8))})) * (V(1) - v_sstep({V(0.8), V(0.97), v_p})));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V item193 = v_pt({v_vert, v_Lc, v_vc});
                    V v_cx = item193[0u];
                    V v_cy = item193[1u];
                    V v_lw = maximum({V(2), (v_size * V(0.05))});
                    V v_col = v_env2[L"sc"_k][L"accent"_k];
                    v_env2.invoke(L"circle"_k, {v_cx, v_cy, v_r, V(nullptr), v_col, v_lw, v_a, V(false)});
                    v_env2.invoke(L"arc"_k, {v_cx, v_cy, (v_r * V(0.8)), V(200), V(250), v_env2[L"sc"_k][L"fg"_k], (v_lw * V(0.5)), (v_a * V(0.5)), V(false)});
                    V v_hx = (v_cx + (V(std::cos(((v_PI / V(4))).number())) * v_r));
                    V v_hy = (v_cy + (V(std::sin(((v_PI / V(4))).number())) * v_r));
                    v_env2.invoke(L"line"_k, {list({list({v_hx, v_hy}), list({(v_hx + (v_r * V(0.55))), (v_hy + (v_r * V(0.55)))})}), v_col, (v_lw * V(2)), v_a, V(false)});
                    return {};
                })});
                return {};
            })}
        })},
        {L"filmFeed"_k, record({
            {L"name"_k, L"フィルム送り"_v},
            {L"tags"_k, list({L"emotional"_v, L"glitch"_v, L"editorial"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"flicker"_v},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args194) mutable -> V {
                V v_dur = args194[0];
                return v_clamp({(v_dur * V(0.48)), V(0.22), V(0.85)});
            })},
            {L"apply"_k, formula([=](Arguments args195) mutable -> V {
                V v_env = args195[0];
                V v_it = args195[1];
                V v_p = args195[2];
                V v_size = v_it[L"size"_k];
                V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
                V v_b = v_box({v_it});
                V v_R0 = v_dRange({v_it, v_b});
                V v_FH = ((v_R0[L"y1"_k] - v_R0[L"y0"_k]) + (v_size * V(0.7)));
                V v_e = v_oCubic({(v_p / V(0.82))});
                V v_off = (((((v_FH * V(2.35)) * (V(1) - v_e)) % v_FH) + v_FH) % v_FH);
                V v_gate = list({(((v_R0[L"y0"_k] + v_R0[L"y1"_k]) / V(2)) - (v_FH / V(2))), (((v_R0[L"y0"_k] + v_R0[L"y1"_k]) / V(2)) + (v_FH / V(2)))});
                V v_fl = (V(1) - v_sstep({V(0.55), V(0.95), v_p}));
                (v_it.at(L"alpha"_k) = ((([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(7))})) * (V(1) - ((V(0.45) * v_fl) * root[L"r"_k]({v_seed, v_env[L"step"_k], V(99)})))));
                (v_it.at(L"x"_k) += (((root[L"rs"_k]({v_seed, v_env[L"step"_k], V(98)}) * v_size) * V(0.02)) * v_fl));
                if(V(v_off < V(0.5))){
                    return V{};
                }
                (v_it.at(L"y"_k) += v_off);
                (v_it.at(L"clipY"_k) = list({v_gate[V(0)], v_gate[V(1)]}));
                v_addPre({v_it, formula([=](Arguments args196) mutable -> V {
                    V v_env2 = args196[0];
                    V v_x = args196[1];
                    V v_ctx = v_env2[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(-v_env2[L"W"_k]), v_gate[V(0)], (v_env2[L"W"_k] * V(3)), v_FH});
                    v_ctx.invoke(L"clip"_k);
                    v_copyDraw({v_env2, assign({record(), v_x, record({{L"y"_k, (v_x[L"y"_k] - v_FH)}})}), V(nullptr), V(nullptr)});
                    v_ctx.invoke(L"restore"_k);
                    V v_yb = ((v_gate[V(0)] + v_off) - (v_size * V(0.06)));
                    V v_w = ((v_R0[L"x1"_k] - v_R0[L"x0"_k]) + (v_size * V(1.2)));
                    v_env2.invoke(L"rect"_k, {(((v_R0[L"x0"_k] + v_R0[L"x1"_k]) / V(2)) - (v_w / V(2))), v_yb, v_w, (v_size * V(0.12)), root[L"mix"_k]({v_pick({v_env2[L"sc"_k][L"bg"_k]}), v_pick({v_env2[L"sc"_k][L"fg"_k]}), V(0.18)}), v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}), V(false)});
                    return {};
                })});
                return {};
            })}
        })},
        {L"backlight"_k, record({
            {L"name"_k, L"逆光"_v},
            {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"blur"_v},
            {L"minDur"_k, V(0.5)},
            {L"inDur"_k, formula([=](Arguments args197) mutable -> V {
                V v_dur = args197[0];
                return v_clamp({(v_dur * V(0.48)), V(0.22), V(0.85)});
            })},
            {L"apply"_k, formula([=](Arguments args198) mutable -> V {
                V v_env = args198[0];
                V v_it = args198[1];
                V v_p = args198[2];
                V v_size = v_it[L"size"_k];
                V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
                V v_col = v_colOf({v_it});
                V v_glow = v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]});
                V v_rise = v_oCubic({(v_p / V(0.4))});
                V v_lit = v_E[L"inOutSine"_k]({v_clamp({((v_p - V(0.3)) / V(0.6))})});
                V v_halo = (v_rise * (V(1) - v_sstep({V(0.45), V(1), v_p})));
                V v_main = v_isMain({v_it});
                if(v_isHex({v_it[L"color"_k]})){
                    (v_it.at(L"color"_k) = root[L"mix"_k]({root[L"mix"_k]({v_bg, v_col, V(0.12)}), v_col, v_lit}));
                }
                if(([&](V t)->V{return bool(t) ? v_isHex({([&](V t)->V{return bool(t) ? t : v_it[L"color"_k];})(v_it[L"strokeColor"_k])}) : t;})(V(v_it[L"fill"_k] == V(false)))){
                    (v_it.at(L"strokeColor"_k) = root[L"mix"_k]({v_bg, ([&](V t)->V{return bool(t) ? t : v_col;})(v_it[L"strokeColor"_k]), maximum({V(0.25), v_lit})}));
                }
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(5))})));
                if(([&](V t)->V{return bool(t) ? V(v_halo > V(0.01)) : t;})(V(!v_it[L"shadow"_k]))){
                    (v_it.at(L"shadow"_k) = record({{L"color"_k, root[L"rgba"_k]({v_glow, (V(0.95) * v_halo)})}, {L"blur"_k, (minimum({V(110), (v_size * V(0.55))}) * (V(0.5) + (V(0.5) * v_rise)))}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}}));
                }
                v_scaleAbout({v_it, (V(1) + (V(0.035) * (V(1) - v_lit)))});
                if(V(!v_main)){
                    return V{};
                }
                v_preLocal({v_it, formula([=](Arguments args199) mutable -> V {
                    V v_env2 = args199[0];
                    V v_b = args199[1];
                    V v_x = args199[2];
                    V v_A = args199[3];
                    if(([&](V t)->V{return bool(t) ? t : V(v_halo <= V(0.01));})(V(v_env2[L"pass"_k] != L"main"_v))){
                        return V{};
                    }
                    V v_ctx = v_env2[L"ctx"_k];
                    V v_r = ((V(std::hypot((v_b[L"w"_k]).number(), (v_b[L"h"_k]).number())) / V(2)) + (v_size * V(0.8)));
                    V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_b[L"cx"_k], v_b[L"cy"_k], V(0), v_b[L"cx"_k], v_b[L"cy"_k], v_r});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_glow, ((V(0.3) * v_halo) * v_A)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_glow, V(0)})});
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {(v_b[L"cx"_k] - v_r), (v_b[L"cy"_k] - v_r), (v_r * V(2)), (v_r * V(2))});
                    return {};
                })});
                return {};
            })}
        })},
        {L"lightLeak"_k, record({
            {L"name"_k, L"光漏れ"_v},
            {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"blur"_v},
            {L"inDur"_k, formula([=](Arguments args200) mutable -> V {
                V v_dur = args200[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args201) mutable -> V {
                V v_env = args201[0];
                V v_it = args201[1];
                V v_p = args201[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_b = v_box({v_it});
                V v_warm = v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]});
                V v_dark = V(root[L"lum"_k]({v_pick({v_env[L"sc"_k][L"bg"_k]})}) < V(0.5));
                V v_core = root[L"mix"_k]({v_warm, L"#ffffff"_v, (v_dark ? V(0.45) : V(0.2))});
                V v_col = v_colOf({v_it});
                V v_U0 = (v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]);
                V v_U1 = (v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]);
                V v_span = maximum({V(1), (v_U1 - v_U0)});
                V v_bl = minimum({V(20), (v_size * V(0.06))});
                v_glyphs({v_it, formula([=](Arguments args202) mutable -> V {
                    V v_i = args202[0];
                    V v_g = args202[1];
                    V item203 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item203[0u];
                    V v_gy = item203[1u];
                    V v_f = (((v_vert ? v_gy : v_gx) - v_U0) / v_span);
                    V v_q = v_clamp({((v_p - (V(0.55) * v_f)) / V(0.45))});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    V v_e = v_oCubic({v_q});
                    V v_heat = (V(1) - v_e);
                    return record({{L"a"_k, v_clamp({(v_q * V(4))})}, {L"color"_k, root[L"mix"_k]({v_col, (V(v_heat > V(0.6)) ? root[L"mix"_k]({v_warm, v_core, ((v_heat - V(0.6)) / V(0.4))}) : v_warm), minimum({V(1), (v_heat * V(1.5))})})}, {L"s"_k, (V(1) + (V(0.07) * v_heat))}, {L"blur"_k, ((v_bl * v_heat) * v_heat)}});
                })});
                if(V(!v_isPrimary({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args204) mutable -> V {
                    V v_env2 = args204[0];
                    V v_bb = args204[1];
                    V v_x = args204[2];
                    V v_A = args204[3];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    V v_a = ((v_A * v_clamp({(v_p * V(6))})) * (V(1) - v_sstep({V(0.55), V(0.95), v_p})));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V v_ctx = v_env2[L"ctx"_k];
                    V v_H = v_lerp({(v_U0 - (v_size * V(0.5))), (v_U1 + (v_size * V(0.5))), v_clamp({(v_p / V(0.62))})});
                    V item205 = v_pt({v_vert, v_H, (v_vert ? v_bb[L"cx"_k] : v_bb[L"cy"_k])});
                    V v_cx = item205[0u];
                    V v_cy = item205[1u];
                    V v_r = maximum({(v_size * V(1.4)), ((v_vert ? v_bb[L"w"_k] : v_bb[L"h"_k]) * V(1.1))});
                    V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, v_r});
                    V v_tint = (v_dark ? v_warm : root[L"mix"_k]({v_warm, L"#ffffff"_v, V(0.55)}));
                    V v_k = (v_dark ? V(0.55) : V(0.4));
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({(v_dark ? v_core : v_tint), (v_k * v_a)})});
                    v_g.invoke(L"addColorStop"_k, {V(0.45), root[L"rgba"_k]({v_tint, ((v_k * V(0.4)) * v_a)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_tint, V(0)})});
                    (v_ctx.at(L"globalCompositeOperation"_k) = (v_dark ? L"screen"_v : L"multiply"_v));
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {(v_cx - v_r), (v_cy - v_r), (v_r * V(2)), (v_r * V(2))});
                    return {};
                })});
                return {};
            })}
        })},
        {L"heatHaze"_k, record({
            {L"name"_k, L"陽炎"_v},
            {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"glitch"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"slice"_v},
            {L"inDur"_k, formula([=](Arguments args206) mutable -> V {
                V v_dur = args206[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
            })},
            {L"apply"_k, formula([=](Arguments args207) mutable -> V {
                V v_env = args207[0];
                V v_it = args207[1];
                V v_p = args207[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_size = v_it[L"size"_k];
                V v_R = v_dRange({v_it, v_box({v_it})});
                V v_t = v_env[L"lt"_k];
                V v_amp = ((v_size * V(0.36)) * (V(1) - v_E[L"inOutSine"_k]({v_p})));
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_E[L"outCubic"_k]({v_clamp({(v_p * V(2.4))})})));
                if(([&](V t)->V{return bool(t) ? t : V(v_amp < V(0.5));})(V(v_env[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_pad = (v_size * V(0.3));
                if(V(!v_vert)){
                    V v_y0 = (v_R[L"y0"_k] - v_pad);
                    V v_h = ((v_R[L"y1"_k] - v_R[L"y0"_k]) + (v_pad * V(2)));
                    V v_n = v_clamp({round((v_h / (v_size * V(0.085)))), V(8), V(14)});
                    (v_it.at(L"bands"_k) = list({}));
                    for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                        verifyBudget();
                        v_it[L"bands"_k].invoke(L"push"_k, {list({(v_y0 + ((v_h * v_k) / v_n)), ((v_y0 + ((v_h * (v_k + V(1))) / v_n)) + V(0.5)), ((v_amp * V(std::sin((((v_k * V(0.9)) + (v_t * V(17)))).number()))) * (V(0.55) + (V(0.45) * V(std::sin((((v_k * V(0.37)) + (v_t * V(6)))).number())))))})});
                    }
                }else{
                    V v_x0 = (v_R[L"x0"_k] - v_pad);
                    V v_w = ((v_R[L"x1"_k] - v_R[L"x0"_k]) + (v_pad * V(2)));
                    V v_n = v_clamp({round((v_w / (v_size * V(0.085)))), V(8), V(14)});
                    (v_it.at(L"vbands"_k) = list({}));
                    for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                        verifyBudget();
                        v_it[L"vbands"_k].invoke(L"push"_k, {list({(v_x0 + ((v_w * v_k) / v_n)), ((v_x0 + ((v_w * (v_k + V(1))) / v_n)) + V(0.5)), ((v_amp * V(std::sin((((v_k * V(0.9)) + (v_t * V(17)))).number()))) * (V(0.55) + (V(0.45) * V(std::sin((((v_k * V(0.37)) + (v_t * V(6)))).number())))))})});
                    }
                }
                return {};
            })}
        })},
        {L"crtOn"_k, record({
            {L"name"_k, L"CRT電源"_v},
            {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"graphic"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"stretch"_v},
            {L"apply"_k, formula([=](Arguments args208) mutable -> V {
                V v_env = args208[0];
                V v_it = args208[1];
                V v_p = args208[2];
                V v_size = v_it[L"size"_k];
                V v_b = v_box({v_it});
                V v_hot = v_hotOf({v_env, v_it});
                V v_col = v_colOf({v_it});
                V v_prim = v_isPrimary({v_it});
                V v_e1 = v_oQuart({(v_p / V(0.3))});
                V v_e2 = v_oBack({v_clamp({((v_p - V(0.24)) / V(0.5))}), V(1.6)});
                V v_cool = v_sstep({V(0.3), V(0.95), v_p});
                V v_ky = maximum({V(0.012), v_e2});
                V v_kx = v_lerp({V(1.18), V(1), v_oCubic({((v_p - V(0.24)) / V(0.5))})});
                v_scaleXY({v_it, v_kx, v_ky, v_b});
                if(v_isHex({v_it[L"color"_k]})){
                    (v_it.at(L"color"_k) = root[L"mix"_k]({v_col, v_hot, (V(1) - v_cool)}));
                }
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(v_p < V(0.24)) ? V(0) : V(1))));
                if(V(!v_prim)){
                    return V{};
                }
                v_addPost({v_it, formula([=](Arguments args209) mutable -> V {
                    V v_env2 = args209[0];
                    V v_x = args209[1];
                    V v_la = ((V(1) - v_sstep({V(0.3), V(0.55), v_p})) * v_clamp({(v_p * V(12))}));
                    if(V(v_la <= V(0.01))){
                        return V{};
                    }
                    V v_ctx = v_env2[L"ctx"_k];
                    V v_bb = v_box({v_x});
                    v_ctx.invoke(L"save"_k);
                    v_toLocal({v_ctx, v_x});
                    V v_w = ((v_b[L"w"_k] + (v_size * V(0.6))) * v_e1);
                    V v_th = (maximum({V(2), (v_size * V(0.045))}) * (V(1) + (V(2) * v_sstep({V(0.2), V(0.3), v_p}))));
                    v_env2.invoke(L"rect"_k, {(v_bb[L"cx"_k] - (v_w / V(2))), (v_bb[L"cy"_k] - (v_th * V(2))), v_w, (v_th * V(4)), v_hot, (v_la * V(0.25)), V(false)});
                    v_env2.invoke(L"rect"_k, {(v_bb[L"cx"_k] - (v_w / V(2))), (v_bb[L"cy"_k] - (v_th / V(2))), v_w, v_th, v_hot, v_la, V(false)});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })}
        })},
        {L"interlace"_k, record({
            {L"name"_k, L"インターレース"_v},
            {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"editorial"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"slice"_v},
            {L"apply"_k, formula([=](Arguments args210) mutable -> V {
                V v_env = args210[0];
                V v_it = args210[1];
                V v_p = args210[2];
                V v_size = v_it[L"size"_k];
                V v_hr = maximum({V(2.5), (v_size * V(0.065))});
                V v_geo = formula([=](Arguments args211) mutable -> V {
                    V v_b = args211[0];
                    V v_pad = (v_size * V(0.25));
                    V v_V0 = (v_b[L"y0"_k] - v_pad);
                    V v_V1 = (v_b[L"y1"_k] + v_pad);
                    return record({{L"V0"_k, v_V0}, {L"V1"_k, v_V1}, {L"n"_k, minimum({V(260), V(std::ceil((((v_V1 - v_V0) / v_hr)).number()))})}});
                });
                V v_f1 = v_clamp({(v_p / V(0.52))});
                V v_f2 = v_clamp({((v_p - V(0.48)) / V(0.52))});
                v_clipLocal({v_it, formula([=](Arguments args212) mutable -> V {
                    V v_ctx = args212[0];
                    V v_b = args212[1];
                    V v_x = args212[2];
                    V v_env2 = args212[3];
                    V v_G = v_geo({v_b});
                    V v_x0 = (v_b[L"x0"_k] - v_size);
                    V v_w = (v_b[L"w"_k] + (v_size * V(2)));
                    V v_ov = (V(1.2) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_env2[L"scale"_k]));
                    V v_any = V(false);
                    for(V v_k = V(0); V(v_k < v_G[L"n"_k]); (v_k++)){
                        verifyBudget();
                        V v_y = (v_G[L"V0"_k] + (v_k * v_hr));
                        V v_f = ((v_k % V(2)) ? v_f2 : v_f1);
                        if(V(((v_y - v_G[L"V0"_k]) / (v_G[L"V1"_k] - v_G[L"V0"_k])) < v_f)){
                            v_ctx.invoke(L"rect"_k, {v_x0, (v_y - (v_ov / V(2))), v_w, (v_hr + v_ov)});
                            (v_any = V(true));
                        }
                    }
                    if(V(!v_any)){
                        v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                    }
                    return {};
                })});
                if(V(!v_isPrimary({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args213) mutable -> V {
                    V v_env2 = args213[0];
                    V v_b = args213[1];
                    V v_x = args213[2];
                    V v_A = args213[3];
                    V v_G = v_geo({v_b});
                    V v_f = (V(v_p < V(0.5)) ? v_f1 : v_f2);
                    if(([&](V t)->V{return bool(t) ? t : V(v_f >= V(1));})(V(v_f <= V(0)))){
                        return V{};
                    }
                    V v_y = v_lerp({v_G[L"V0"_k], v_G[L"V1"_k], v_f});
                    V v_m = (v_size * V(0.3));
                    V v_fade = (V(v_p < V(0.5)) ? V(1) : (V(1) - v_sstep({V(0.85), V(0.99), v_f})));
                    v_env2.invoke(L"rect"_k, {(v_b[L"x0"_k] - v_m), (v_y - V(1)), (v_b[L"w"_k] + (v_m * V(2))), maximum({V(1.5), (v_size * V(0.02))}), v_hotOf({v_env2, v_x}), ((v_A * V(0.9)) * v_fade), V(false)});
                    return {};
                })});
                return {};
            })}
        })},
        {L"loadingBar"_k, record({
            {L"name"_k, L"ローディング"_v},
            {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"wipe"_v},
            {L"minDur"_k, V(0.7)},
            {L"inDur"_k, formula([=](Arguments args214) mutable -> V {
                V v_dur = args214[0];
                return v_clamp({(v_dur * V(0.55)), V(0.3), V(1)});
            })},
            {L"apply"_k, formula([=](Arguments args215) mutable -> V {
                V v_env = args215[0];
                V v_it = args215[1];
                V v_p = args215[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
                V v_keys = list({list({V(0.06), V(0)}), list({V(0.2), (V(0.16) + (V(0.08) * root[L"r"_k]({v_seed, V(1)})))}), list({V(0.3), (V(0.24) + (V(0.08) * root[L"r"_k]({v_seed, V(2)})))}), list({V(0.42), (V(0.52) + (V(0.1) * root[L"r"_k]({v_seed, V(3)})))}), list({V(0.52), (V(0.6) + (V(0.08) * root[L"r"_k]({v_seed, V(4)})))}), list({V(0.7), V(1)})});
                V v_pr = V(0);
                for(V v_k = V(1); V(v_k < v_keys[L"length"_k]); (v_k++)){
                    verifyBudget();
                    if(V(v_p >= v_keys[(v_k - V(1))][V(0)])){
                        (v_pr = v_lerp({v_keys[(v_k - V(1))][V(1)], v_keys[v_k][V(1)], v_oCubic({((v_p - v_keys[(v_k - V(1))][V(0)]) / (v_keys[v_k][V(0)] - v_keys[(v_k - V(1))][V(0)]))})}));
                    }
                }
                V v_b0 = v_box({v_it});
                V v_U0 = (v_vert ? v_b0[L"y0"_k] : v_b0[L"x0"_k]);
                V v_U1 = (v_vert ? v_b0[L"y1"_k] : v_b0[L"x1"_k]);
                V v_span = maximum({V(1), (v_U1 - v_U0)});
                v_glyphs({v_it, formula([=](Arguments args216) mutable -> V {
                    V v_i = args216[0];
                    V v_g = args216[1];
                    V item217 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item217[0u];
                    V v_gy = item217[1u];
                    V v_f = (((v_vert ? v_gy : v_gx) - v_U0) / v_span);
                    V v_q = v_clamp({(((v_pr - v_f) / V(0.12)) + V(0.35))});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    V v_e = v_oBack({v_q, V(2)});
                    return (v_vert ? record({{L"a"_k, v_clamp({(v_q * V(3))})}, {L"dx"_k, (((-(V(1) - v_e)) * v_size) * V(0.25))}}) : record({{L"a"_k, v_clamp({(v_q * V(3))})}, {L"dy"_k, (((V(1) - v_e) * v_size) * V(0.25))}}));
                })});
                if(V(!v_isPrimary({v_it}))){
                    return V{};
                }
                V v_out = v_sstep({V(0.74), V(0.96), v_p});
                V v_barA = (v_clamp({(v_p / V(0.08))}) * (V(1) - v_sstep({V(0.88), V(1), v_p})));
                V v_font = ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
                v_postLocal({v_it, formula([=](Arguments args218) mutable -> V {
                    V v_env2 = args218[0];
                    V v_b = args218[1];
                    V v_x = args218[2];
                    V v_A = args218[3];
                    V v_a = (v_A * v_barA);
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V v_th = maximum({V(3), (v_size * V(0.07))});
                    V v_gap = (v_size * V(0.24));
                    V v_L = (v_vert ? v_b[L"h"_k] : v_b[L"w"_k]);
                    V v_fs = maximum({V(14), (v_size * V(0.26))});
                    V v_lo = (v_L * v_out);
                    V v_hi = (v_L * v_pr);
                    if(V(!v_vert)){
                        V v_y = (v_b[L"y1"_k] + v_gap);
                        v_env2.invoke(L"rect"_k, {(v_b[L"x0"_k] + v_lo), v_y, (v_L - v_lo), v_th, v_env2[L"sc"_k][L"sub"_k], (v_a * V(0.3)), V(false)});
                        if(V(v_hi > v_lo)){
                            v_env2.invoke(L"rect"_k, {(v_b[L"x0"_k] + v_lo), v_y, (v_hi - v_lo), v_th, v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                        }
                        v_env2.invoke(L"draw"_k, {record({{L"text"_k, (round((v_pr * V(100))) + L"%"_v)}, {L"font"_k, v_font}, {L"size"_k, v_fs}, {L"x"_k, (v_b[L"x1"_k] + (v_fs * V(0.4)))}, {L"y"_k, (v_y + (v_th / V(2)))}, {L"align"_k, L"left"_v}, {L"color"_k, v_env2[L"sc"_k][L"sub"_k]}, {L"alpha"_k, (v_a * (V(1) - v_out))}, {L"ghost"_k, V(false)}})});
                    }else{
                        V v_x0 = ((v_b[L"x0"_k] - v_gap) - v_th);
                        v_env2.invoke(L"rect"_k, {v_x0, (v_b[L"y0"_k] + v_lo), v_th, (v_L - v_lo), v_env2[L"sc"_k][L"sub"_k], (v_a * V(0.3)), V(false)});
                        if(V(v_hi > v_lo)){
                            v_env2.invoke(L"rect"_k, {v_x0, (v_b[L"y0"_k] + v_lo), v_th, (v_hi - v_lo), v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                        }
                        v_env2.invoke(L"draw"_k, {record({{L"text"_k, (round((v_pr * V(100))) + L"%"_v)}, {L"font"_k, v_font}, {L"size"_k, v_fs}, {L"x"_k, (v_x0 + (v_th / V(2)))}, {L"y"_k, (v_b[L"y1"_k] + (v_fs * V(0.9)))}, {L"color"_k, v_env2[L"sc"_k][L"sub"_k]}, {L"alpha"_k, (v_a * (V(1) - v_out))}, {L"ghost"_k, V(false)}})});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"dither"_k, record({
            {L"name"_k, L"ディザ"_v},
            {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"flicker"_v},
            {L"apply"_k, formula([=](Arguments args219) mutable -> V {
                V v_env = args219[0];
                V v_it = args219[1];
                V v_p = args219[2];
                V v_size = v_it[L"size"_k];
                V v_dir = v_dirOf({v_env, V(101)});
                v_clipLocal({v_it, formula([=](Arguments args220) mutable -> V {
                    V v_ctx = args220[0];
                    V v_b = args220[1];
                    V v_x = args220[2];
                    V v_env2 = args220[3];
                    V v_pad = (v_size * V(0.2));
                    V v_W = (v_b[L"w"_k] + (v_pad * V(2)));
                    V v_H = (v_b[L"h"_k] + (v_pad * V(2)));
                    V v_ov = (V(1.2) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_env2[L"scale"_k]));
                    V v_cs = maximum({V(3), (v_size * V(0.075))});
                    while(V(((v_W / v_cs) * (v_H / v_cs)) > V(1400))){
                        verifyBudget();
                        (v_cs *= V(1.2));
                    }
                    V v_nx = V(std::ceil(((v_W / v_cs)).number()));
                    V v_ny = V(std::ceil(((v_H / v_cs)).number()));
                    V v_ox = (v_b[L"cx"_k] - ((v_nx * v_cs) / V(2)));
                    V v_oy = (v_b[L"cy"_k] - ((v_ny * v_cs) / V(2)));
                    V v_any = V(false);
                    for(V v_iy = V(0); V(v_iy < v_ny); (v_iy++)){
                        verifyBudget();
                        V v_run = (-V(1));
                        for(V v_ix = V(0); V(v_ix <= v_nx); (v_ix++)){
                            verifyBudget();
                            V v_on = V(false);
                            if(V(v_ix < v_nx)){
                                V v_th = ((v_BAYER[(((v_iy & V(3)) * V(4)) + (v_ix & V(3)))] + V(0.5)) / V(16));
                                V v_u = (V(v_nx > V(1)) ? (v_ix / (v_nx - V(1))) : V(0));
                                (v_on = V(((v_p * V(1.35)) - (V(0.3) * (V(v_dir > V(0)) ? v_u : (V(1) - v_u)))) > v_th));
                            }
                            if(([&](V t)->V{return bool(t) ? V(v_run < V(0)) : t;})(v_on)){
                                (v_run = v_ix);
                            }
                            if(([&](V t)->V{return bool(t) ? V(v_run >= V(0)) : t;})(V(!v_on))){
                                v_ctx.invoke(L"rect"_k, {((v_ox + (v_run * v_cs)) - (v_ov / V(2))), ((v_oy + (v_iy * v_cs)) - (v_ov / V(2))), (((v_ix - v_run) * v_cs) + v_ov), (v_cs + v_ov)});
                                (v_run = (-V(1)));
                                (v_any = V(true));
                            }
                        }
                    }
                    if(V(!v_any)){
                        v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"odometer"_k, record({
            {L"name"_k, L"ドラム回転"_v},
            {L"tags"_k, list({L"glitch"_v, L"editorial"_v, L"pop"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"scramble"_v},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args221) mutable -> V {
                V v_dur = args221[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args222) mutable -> V {
                V v_env = args222[0];
                V v_it = args222[1];
                V v_p = args222[2];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_digits = regex(L"^[0-9\\s]+$", L"").invoke(L"test"_k, {string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k]))});
                V v_pool = (v_digits ? L"0123456789"_v : root[L"pool"_k]({L"signs"_v}));
                V v_reel = formula([=](Arguments args223) mutable -> V {
                    V v_i = args223[0];
                    V v_n = args223[1];
                    V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                    V v_R = (V(3) + (root[L"h"_k]({v_seed, v_i, V(111)}) % V(3)));
                    return record({{L"q"_k, v_q}, {L"R"_k, v_R}, {L"s"_k, (v_R * (V(1) - v_oBack({v_q, V(1.15)})))}});
                });
                V v_cell = formula([=](Arguments args224) mutable -> V {
                    V v_g = args224[0];
                    V v_j = args224[1];
                    V v_s = args224[2];
                    V v_chs = args224[3];
                    V v_f = ((v_s - v_j) * V(1.02));
                    if(V(V(std::abs((v_f).number())) >= V(1))){
                        return v_HIDE;
                    }
                    V v_o = record({{L"dy"_k, ((v_f * v_g[L"h"_k]) * v_isy)}, {L"clipY"_k, list({((-V(0.58)) - v_f), (V(0.58) - v_f)})}, {L"clipX"_k, list({(-V(2)), V(2)})}, {L"a"_k, (V(1) - (V(0.35) * V(std::abs((v_f).number()))))}});
                    if(v_chs){
                        (v_o.at(L"ch"_k) = v_chs);
                    }
                    return v_o;
                });
                V v_main = v_glyphs({v_it, formula([=](Arguments args225) mutable -> V {
                    V v_i = args225[0];
                    V v_g = args225[1];
                    V v_n = args225[2];
                    V v_r = v_reel({v_i, v_n});
                    if(V(v_r[L"q"_k] <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_r[L"q"_k] >= V(1))){
                        return V(nullptr);
                    }
                    if(v_g[L"r90"_k]){
                        return record({{L"a"_k, v_r[L"q"_k]}});
                    }
                    return v_cell({v_g, V(0), v_r[L"s"_k]});
                })});
                v_addPre({v_it, formula([=](Arguments args226) mutable -> V {
                    V v_env2 = args226[0];
                    V v_x = args226[1];
                    V sourceentry227 = list({V(0), V(1)});
                    for(V entry227 : sourceentry227.each()){
                        verifyBudget();
                        V v_side = entry227;
                        v_copyDraw({v_env2, v_x, v_main, formula([=](Arguments args228) mutable -> V {
                            V v_i = args228[0];
                            V v_g = args228[1];
                            V v_n = args228[2];
                            V v_r = v_reel({v_i, v_n});
                            if(([&](V t)->V{return bool(t) ? t : v_g[L"r90"_k];})(([&](V t)->V{return bool(t) ? t : V(v_r[L"q"_k] >= V(1));})(V(v_r[L"q"_k] <= V(0))))){
                                return v_HIDE;
                            }
                            V v_j = (v_side ? V(std::ceil((v_r[L"s"_k]).number())) : V(std::floor((v_r[L"s"_k]).number())));
                            if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_j == V(std::floor((v_r[L"s"_k]).number()))) : t;})(v_side);})(([&](V t)->V{return bool(t) ? t : V(v_j > v_r[L"R"_k]);})(V(v_j < V(1))))){
                                return v_HIDE;
                            }
                            return v_cell({v_g, v_j, v_r[L"s"_k], v_pool[(root[L"h"_k]({v_seed, v_i, v_j, V(112)}) % v_pool[L"length"_k])]});
                        }), record({{L"shadow"_k, V(nullptr)}})});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"matrixRain"_k, record({
            {L"name"_k, L"データ降下"_v},
            {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"scramble"_v},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args229) mutable -> V {
                V v_dur = args229[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args230) mutable -> V {
                V v_env = args230[0];
                V v_it = args230[1];
                V v_p = args230[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_step = v_env[L"step"_k];
                V v_hot = v_hotOf({v_env, v_it});
                V v_acc = v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]});
                V v_col = v_colOf({v_it});
                V v_K = V(4);
                V v_land = V(0.62);
                V v_lay0 = root[L"layoutText"_k]({v_it});
                V v_nL = v_lay0.invoke(L"reduce"_k, {formula([&](Arguments args231) mutable -> V {
                    V v_m = args231[0];
                    V v_g = args231[1];
                    return maximum({v_m, (v_g[L"li"_k] + V(1))});
                }), V(1)});
                V v_key = formula([=](Arguments args232) mutable -> V {
                    V v_g = args232[0];
                    return ((V(0.35) * root[L"r"_k]({v_seed, v_g[L"i"_k], V(121)})) + (V(0.65) * (v_vert ? (V(v_g[L"n"_k] > V(1)) ? (V(1) - (v_g[L"ci"_k] / (v_g[L"n"_k] - V(1)))) : V(0)) : (V(v_nL > V(1)) ? (((v_nL - V(1)) - v_g[L"li"_k]) / (v_nL - V(1))) : V(0)))));
                });
                V v_st = formula([=](Arguments args233) mutable -> V {
                    V v_g = args233[0];
                    V v_q = v_stg({v_p, v_key({v_g}), V(0.45)});
                    V v_D = (v_size * (V(2.2) + root[L"r"_k]({v_seed, v_g[L"i"_k], V(122)})));
                    return record({{L"q"_k, v_q}, {L"y"_k, ((-v_D) * (V(1) - v_oCubic({(v_q / v_land)})))}});
                });
                V v_rnd = formula([=](Arguments args234) mutable -> V {
                    V v_i = args234[0];
                    V v_k = args234[1];
                    return root[L"pool"_k]({L"signs"_v})[(root[L"h"_k]({v_seed, v_i, v_k, v_step, V(123)}) % root[L"pool"_k]({L"signs"_v})[L"length"_k])];
                });
                V v_main = v_glyphs({v_it, formula([=](Arguments args235) mutable -> V {
                    V v_i = args235[0];
                    V v_g = args235[1];
                    V v_S = v_st({v_g});
                    if(V(v_S[L"q"_k] <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_S[L"q"_k] >= V(1))){
                        return V(nullptr);
                    }
                    if(V(v_S[L"q"_k] < v_land)){
                        return record({{L"dy"_k, v_S[L"y"_k]}, {L"ch"_k, v_rnd({v_i, V(0)})}, {L"color"_k, v_hot}});
                    }
                    return record({{L"color"_k, root[L"mix"_k]({v_col, v_hot, (V(1) - v_oCubic({((v_S[L"q"_k] - v_land) / (V(1) - v_land))}))})}});
                })});
                v_addPre({v_it, formula([=](Arguments args236) mutable -> V {
                    V v_env2 = args236[0];
                    V v_x = args236[1];
                    for(V v_k = V(1); V(v_k <= v_K); (v_k++)){
                        verifyBudget();
                        v_copyDraw({v_env2, v_x, v_main, formula([=](Arguments args237) mutable -> V {
                            V v_i = args237[0];
                            V v_g = args237[1];
                            V v_S = v_st({v_g});
                            if(([&](V t)->V{return bool(t) ? t : V(v_S[L"q"_k] >= V(1));})(V(v_S[L"q"_k] <= V(0)))){
                                return v_HIDE;
                            }
                            V v_a = ((((V(1) - (v_k / (v_K + V(1)))) * V(0.75)) * (V(1) - v_sstep({(v_land * V(0.9)), V(1), v_S[L"q"_k]}))) * v_clamp({(v_S[L"q"_k] * V(6))}));
                            if(V(v_a <= V(0.01))){
                                return v_HIDE;
                            }
                            return record({{L"dy"_k, (v_S[L"y"_k] - (((v_k * v_g[L"h"_k]) * v_isy) * V(0.92)))}, {L"ch"_k, v_rnd({v_i, v_k})}, {L"color"_k, v_acc}, {L"a"_k, v_a}, {L"s"_k, V(0.9)}});
                        }), record({{L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}})});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"hatchFill"_k, record({
            {L"name"_k, L"ハッチ→ベタ"_v},
            {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"blur"_v},
            {L"inDur"_k, formula([=](Arguments args238) mutable -> V {
                V v_dur = args238[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
            })},
            {L"apply"_k, formula([=](Arguments args239) mutable -> V {
                V v_env = args239[0];
                V v_it = args239[1];
                V v_p = args239[2];
                V v_size = v_it[L"size"_k];
                V v_col = v_colOf({v_it});
                V v_pat = list({L"stripes"_v, L"hatch"_v, L"dots"_v})[(root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(131)}) % V(3))];
                V v_qf = formula([=](Arguments args240) mutable -> V {
                    V v_i = args240[0];
                    V v_n = args240[1];
                    return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                });
                V v_main = v_glyphs({v_it, formula([=](Arguments args241) mutable -> V {
                    V v_i = args241[0];
                    V v_g = args241[1];
                    V v_n = args241[2];
                    V v_q = v_qf({v_i, v_n});
                    if(V(v_q <= V(0.35))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    return record({{L"a"_k, v_E[L"inOutSine"_k]({((v_q - V(0.35)) / V(0.55))})}});
                })});
                if(V(v_it[L"fill"_k] == V(false))){
                    return V{};
                }
                v_addPre({v_it, formula([=](Arguments args242) mutable -> V {
                    V v_env2 = args242[0];
                    V v_x = args242[1];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    v_copyDraw({v_env2, v_x, v_main, formula([=](Arguments args243) mutable -> V {
                        V v_i = args243[0];
                        V v_g = args243[1];
                        V v_n = args243[2];
                        V v_q = v_qf({v_i, v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                            return v_HIDE;
                        }
                        return record({{L"a"_k, (v_clamp({(v_q * V(5))}) * (V(1) - v_sstep({V(0.75), V(1), v_q})))}, {L"s"_k, v_lerp({V(1.1), V(1), v_oCubic({(v_q / V(0.4))})})}});
                    }), record({{L"pattern"_k, v_pat}, {L"patternColor"_k, ([&](V t)->V{return bool(t) ? t : v_col;})(v_x[L"color"_k])}, {L"patternBg"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"stroke"_k, maximum({V(1), (v_size * V(0.014))})}, {L"strokeColor"_k, ([&](V t)->V{return bool(t) ? t : v_col;})(v_x[L"color"_k])}, {L"strokeUnder"_k, V(false)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}})});
                    return {};
                })});
                return {};
            })}
        })},
        {L"brushReveal"_k, record({
            {L"name"_k, L"筆払い"_v},
            {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"calm"_v})},
            {L"w"_k, V(1)},
            {L"ae"_k, L"wipe"_v},
            {L"inDur"_k, formula([=](Arguments args244) mutable -> V {
                V v_dur = args244[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.85)});
            })},
            {L"apply"_k, formula([=](Arguments args245) mutable -> V {
                V v_env = args245[0];
                V v_it = args245[1];
                V v_p = args245[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_size = v_it[L"size"_k];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_K = V(14);
                V v_tail = (v_size * V(1.1));
                V v_pad = (v_size * V(0.2));
                V v_strips = formula([=](Arguments args246) mutable -> V {
                    V v_x = args246[0];
                    V v_b = args246[1];
                    V v_fn = args246[2];
                    V v_Ls = v_lines({v_x, v_b});
                    V v_nL = v_Ls[L"length"_k];
                    V sourceentry247 = v_Ls;
                    for(V entry247 : sourceentry247.each()){
                        verifyBudget();
                        V v_L = entry247;
                        V v_q = v_stg({v_p, (V(v_nL > V(1)) ? (v_L[L"li"_k] / (v_nL - V(1))) : V(0)), (V(v_nL > V(1)) ? V(0.4) : V(0))});
                        if(V(v_q <= V(0))){
                            continue;
                        }
                        V v_F = v_lerp({(v_L[L"u0"_k] - v_pad), ((v_L[L"u1"_k] + v_pad) + v_tail), v_E[L"inOutSine"_k]({v_q})});
                        V v_hv = ((v_size * V(0.66)) * (v_vert ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k])));
                        V v_th = ((v_hv * V(2)) / v_K);
                        for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                            verifyBudget();
                            V v_lag = (v_tail * V(std::pow((root[L"r"_k]({v_seed, v_L[L"li"_k], v_k, V(141)})).number(), (V(1.6)).number())));
                            V v_end = (v_F - v_lag);
                            if(V(v_end > (v_L[L"u0"_k] - v_pad))){
                                v_fn({v_L, ((v_L[L"v"_k] - v_hv) + (v_k * v_th)), v_th, (v_L[L"u0"_k] - v_pad), v_end, v_q});
                            }
                        }
                    }
                    return {};
                });
                V v_rect = formula([=](Arguments args248) mutable -> V {
                    V v_ctx = args248[0];
                    V v_v = args248[1];
                    V v_th = args248[2];
                    V v_u0 = args248[3];
                    V v_u1 = args248[4];
                    return (v_vert ? v_ctx.invoke(L"rect"_k, {v_v, v_u0, (v_th + V(0.6)), (v_u1 - v_u0)}) : v_ctx.invoke(L"rect"_k, {v_u0, v_v, (v_u1 - v_u0), (v_th + V(0.6))}));
                });
                v_clipLocal({v_it, formula([=](Arguments args249) mutable -> V {
                    V v_ctx = args249[0];
                    V v_b = args249[1];
                    V v_x = args249[2];
                    V v_env2 = args249[3];
                    V v_ov = (V(1.2) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_env2[L"scale"_k]));
                    auto* state_v_any_1 = pool->make(V{});
                    (*state_v_any_1) = V(false);
                    v_strips({v_x, v_b, formula([=](Arguments args250) mutable -> V {
                        V v_L = args250[0];
                        V v_v = args250[1];
                        V v_th = args250[2];
                        V v_u0 = args250[3];
                        V v_u1 = args250[4];
                        v_rect({v_ctx, (v_v - (v_ov / V(2))), (v_th + v_ov), v_u0, v_u1});
                        ((*state_v_any_1) = V(true));
                        return {};
                    })});
                    if(V(!(*state_v_any_1))){
                        v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                    }
                    return {};
                })});
                if(V(!v_isMain({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args251) mutable -> V {
                    V v_env2 = args251[0];
                    V v_b = args251[1];
                    V v_x = args251[2];
                    V v_A = args251[3];
                    V v_tip = (v_size * V(0.32));
                    v_strips({v_x, v_b, formula([=](Arguments args252) mutable -> V {
                        V v_L = args252[0];
                        V v_v = args252[1];
                        V v_th = args252[2];
                        V v_u0 = args252[3];
                        V v_u1 = args252[4];
                        V v_q = args252[5];
                        V v_a = ((v_A * V(0.9)) * (V(1) - v_sstep({V(0.7), V(0.95), v_q})));
                        if(([&](V t)->V{return bool(t) ? t : V(v_u1 > ((v_L[L"u1"_k] + v_pad) + v_tip));})(V(v_a <= V(0.01)))){
                            return V{};
                        }
                        V v_s0 = maximum({v_u0, (v_u1 - v_tip)});
                        if(v_vert){
                            v_env2.invoke(L"rect"_k, {v_v, v_s0, (v_th * V(0.92)), (v_u1 - v_s0), v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                        }else{
                            v_env2.invoke(L"rect"_k, {v_s0, v_v, (v_u1 - v_s0), (v_th * V(0.92)), v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                        }
                        return {};
                    })});
                    return {};
                })});
                return {};
            })}
        })},
        {L"inkDrop"_k, record({
            {L"name"_k, L"インク滴"_v},
            {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
            {L"w"_k, V(1)},
            {L"ae"_k, L"blur"_v},
            {L"inDur"_k, formula([=](Arguments args253) mutable -> V {
                V v_dur = args253[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.85)});
            })},
            {L"apply"_k, formula([=](Arguments args254) mutable -> V {
                V v_env = args254[0];
                V v_it = args254[1];
                V v_p = args254[2];
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_qf = formula([=](Arguments args255) mutable -> V {
                    V v_i = args255[0];
                    return v_stg({v_p, root[L"r"_k]({v_seed, v_i, V(151)}), V(0.5)});
                });
                V v_drop = formula([=](Arguments args256) mutable -> V {
                    V v_g = args256[0];
                    V item257 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item257[0u];
                    V v_gy = item257[1u];
                    V v_hw = ((v_g[L"w"_k] * v_isx) / V(2));
                    V v_hh = ((v_g[L"h"_k] * v_isy) / V(2));
                    V v_px = (v_gx + ((root[L"rs"_k]({v_seed, v_g[L"i"_k], V(152)}) * v_hw) * V(0.4)));
                    V v_py = (v_gy + ((root[L"rs"_k]({v_seed, v_g[L"i"_k], V(153)}) * v_hh) * V(0.4)));
                    return record({{L"px"_k, v_px}, {L"py"_k, v_py}, {L"R"_k, (V(std::hypot(((v_hw + V(std::abs(((v_px - v_gx)).number())))).number(), ((v_hh + V(std::abs(((v_py - v_gy)).number())))).number())) + (v_size * V(0.08)))}});
                });
                v_clipLocal({v_it, formula([=](Arguments args258) mutable -> V {
                    V v_ctx = args258[0];
                    V v_b = args258[1];
                    V v_n = v_b[L"lay"_k][L"N"_k];
                    V v_any = V(false);
                    V sourceentry259 = v_b[L"lay"_k];
                    for(V entry259 : sourceentry259.each()){
                        verifyBudget();
                        V v_g = entry259;
                        if(v_isBlank({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_qf({v_g[L"i"_k]});
                        if(V(v_q <= V(0.12))){
                            continue;
                        }
                        V v_D = v_drop({v_g});
                        V v_r = (v_D[L"R"_k] * v_oCubic({((v_q - V(0.12)) / V(0.88))}));
                        V v_ph1 = (root[L"r"_k]({v_seed, v_g[L"i"_k], V(154)}) * v_TAU);
                        V v_ph2 = (root[L"r"_k]({v_seed, v_g[L"i"_k], V(155)}) * v_TAU);
                        if(V(v_q >= V(1))){
                            v_ctx.invoke(L"rect"_k, {(v_D[L"px"_k] - (v_D[L"R"_k] * V(1.2))), (v_D[L"py"_k] - (v_D[L"R"_k] * V(1.2))), (v_D[L"R"_k] * V(2.4)), (v_D[L"R"_k] * V(2.4))});
                            (v_any = V(true));
                            continue;
                        }
                        for(V v_k = V(0); V(v_k <= V(20)); (v_k++)){
                            verifyBudget();
                            V v_a = ((v_k / V(20)) * v_TAU);
                            V v_rr = (v_r * ((V(1) + (V(0.1) * V(std::sin((((V(3) * v_a) + v_ph1)).number())))) + (V(0.07) * V(std::sin((((V(5) * v_a) + v_ph2)).number())))));
                            (v_k ? v_ctx.invoke(L"lineTo"_k, {(v_D[L"px"_k] + (V(std::cos((v_a).number())) * v_rr)), (v_D[L"py"_k] + (V(std::sin((v_a).number())) * v_rr))}) : v_ctx.invoke(L"moveTo"_k, {(v_D[L"px"_k] + v_rr), v_D[L"py"_k]}));
                        }
                        v_ctx.invoke(L"closePath"_k);
                        (v_any = V(true));
                    }
                    if(V(!v_any)){
                        v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                    }
                    return {};
                })});
                if(V(!v_isMain({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args260) mutable -> V {
                    V v_env2 = args260[0];
                    V v_b = args260[1];
                    V v_x = args260[2];
                    V v_A = args260[3];
                    V sourceentry261 = v_b[L"lay"_k];
                    for(V entry261 : sourceentry261.each()){
                        verifyBudget();
                        V v_g = entry261;
                        if(v_isBlank({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_qf({v_g[L"i"_k]});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(0.4));})(V(v_q <= V(0)))){
                            continue;
                        }
                        V v_D = v_drop({v_g});
                        V v_t = (v_q / V(0.12));
                        V v_r = ((v_size * V(0.07)) * (V(v_q < V(0.12)) ? v_oBack({v_t, V(2)}) : (V(1) + ((v_q - V(0.12)) * V(4)))));
                        v_env2.invoke(L"circle"_k, {v_D[L"px"_k], v_D[L"py"_k], v_r, v_env2[L"sc"_k][L"accent"_k], V(nullptr), V(1), (v_A * (V(v_q < V(0.12)) ? V(1) : (V(1) - ((v_q - V(0.12)) / V(0.28))))), V(false)});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"quarters"_k, record({
            {L"name"_k, L"四方集結"_v},
            {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"assemble"_v},
            {L"apply"_k, formula([=](Arguments args262) mutable -> V {
                V v_env = args262[0];
                V v_it = args262[1];
                V v_p = args262[2];
                V v_size = v_it[L"size"_k];
                V v_b0 = v_box({v_it});
                V v_D = ((v_size * (V(v_glyphN({v_it}) > V(1)) ? V(1.1) : V(0.5))) + (maximum({v_b0[L"w"_k], v_b0[L"h"_k]}) * V(0.12)));
                V v_big = (v_size * V(30));
                V v_dir = v_dirOf({v_env, V(161)});
                V v_Q = list({list({(-V(1)), (-V(1)), V(0)}), list({V(1), V(1), V(1)}), list({V(1), (-V(1)), V(2)}), list({(-V(1)), V(1), V(3)})});
                V v_ek = formula([=](Arguments args263) mutable -> V {
                    V v_k = args263[0];
                    return v_oQuint({v_stg({v_p, (V(v_k < V(2)) ? V(0) : V(1)), V(0.2)})});
                });
                V v_place = formula([=](Arguments args264) mutable -> V {
                    V v_x = args264[0];
                    V v_k = args264[1];
                    V item265 = v_Q[v_k];
                    V v_sx = item265[0u];
                    V v_sy = item265[1u];
                    V v_e = v_ek({v_k});
                    V v_o = assign({record(), v_x});
                    v_moveLocal({v_o, ((v_sx * v_D) * (V(1) - v_e)), ((v_sy * v_D) * (V(1) - v_e))});
                    (v_o.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_x[L"rot"_k]) + ((((v_dir * v_sx) * v_sy) * V(9)) * (V(1) - v_e))));
                    return v_o;
                });
                V v_quad = formula([=](Arguments args266) mutable -> V {
                    V v_ctx = args266[0];
                    V v_b = args266[1];
                    V v_k = args266[2];
                    V v_ov = fallback(args266[3], V(0));
                    V item267 = v_Q[v_k];
                    V v_sx = item267[0u];
                    V v_sy = item267[1u];
                    v_ctx.invoke(L"rect"_k, {(V(v_sx < V(0)) ? (v_b[L"cx"_k] - v_big) : (v_b[L"cx"_k] - v_ov)), (V(v_sy < V(0)) ? (v_b[L"cy"_k] - v_big) : (v_b[L"cy"_k] - v_ov)), (v_big + v_ov), (v_big + v_ov)});
                    return {};
                });
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(5))})));
                if(([&](V t)->V{return bool(t) ? V(v_ek({V(2)}) > V(0.9995)) : t;})(V(v_ek({V(0)}) > V(0.9995)))){
                    return V{};
                }
                V v_m = v_place({v_it, V(0)});
                V v_dX = (v_m[L"x"_k] - v_it[L"x"_k]);
                V v_dY = (v_m[L"y"_k] - v_it[L"y"_k]);
                V v_dR = (([&](V t)->V{return bool(t) ? t : V(0);})(v_m[L"rot"_k]) - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]));
                (v_it.at(L"x"_k) = v_m[L"x"_k]);
                (v_it.at(L"y"_k) = v_m[L"y"_k]);
                (v_it.at(L"rot"_k) = v_m[L"rot"_k]);
                v_clipLocal({v_it, formula([=](Arguments args268) mutable -> V {
                    V v_ctx = args268[0];
                    V v_b = args268[1];
                    return v_quad({v_ctx, v_b, V(0)});
                })});
                v_addPre({v_it, formula([=](Arguments args269) mutable -> V {
                    V v_env2 = args269[0];
                    V v_x = args269[1];
                    V v_rest = assign({record(), v_x, record({{L"x"_k, (v_x[L"x"_k] - v_dX)}, {L"y"_k, (v_x[L"y"_k] - v_dY)}, {L"rot"_k, (([&](V t)->V{return bool(t) ? t : V(0);})(v_x[L"rot"_k]) - v_dR)}})});
                    for(V v_k = V(1); V(v_k < V(4)); (v_k++)){
                        verifyBudget();
                        V v_o = v_place({v_rest, v_k});
                        V v_ctx = v_env2[L"ctx"_k];
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"save"_k);
                        v_toLocal({v_ctx, v_o});
                        v_quad({v_ctx, v_box({v_o}), v_k, (V(1.2) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_env2[L"scale"_k]))});
                        v_ctx.invoke(L"restore"_k);
                        v_ctx.invoke(L"clip"_k);
                        v_copyDraw({v_env2, v_o, V(nullptr), V(nullptr)});
                        v_ctx.invoke(L"restore"_k);
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"invertBox"_k, record({
            {L"name"_k, L"反転抜け"_v},
            {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"wipe"_v},
            {L"inDur"_k, formula([=](Arguments args270) mutable -> V {
                V v_dur = args270[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
            })},
            {L"apply"_k, formula([=](Arguments args271) mutable -> V {
                V v_env = args271[0];
                V v_it = args271[1];
                V v_p = args271[2];
                V v_size = v_it[L"size"_k];
                V v_m = (v_size * V(0.16));
                V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
                V v_e1 = v_oQuart({(v_p / V(0.34))});
                V v_e2 = v_ioQuart({((v_p - V(0.42)) / V(0.55))});
                V v_blk = formula([=](Arguments args272) mutable -> V {
                    V v_b = args272[0];
                    return record({{L"x0"_k, (v_b[L"x0"_k] - v_m)}, {L"y0"_k, v_lerp({(v_b[L"y0"_k] - v_m), (v_b[L"y1"_k] + v_m), v_e2})}, {L"x1"_k, v_lerp({(v_b[L"x0"_k] - v_m), (v_b[L"x1"_k] + v_m), v_e1})}, {L"y1"_k, (v_b[L"y1"_k] + v_m)}});
                });
                v_clipLocal({v_it, formula([=](Arguments args273) mutable -> V {
                    V v_ctx = args273[0];
                    V v_b = args273[1];
                    V v_B = v_blk({v_b});
                    if(V(v_e2 <= V(0))){
                        v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                        return V{};
                    }
                    v_ctx.invoke(L"rect"_k, {(v_b[L"x0"_k] - (v_size * V(20))), (v_b[L"y0"_k] - (v_size * V(20))), (v_b[L"w"_k] + (v_size * V(40))), (v_B[L"y0"_k] - (v_b[L"y0"_k] - (v_size * V(20))))});
                    return {};
                })});
                v_postLocal({v_it, formula([=](Arguments args274) mutable -> V {
                    V v_env2 = args274[0];
                    V v_b = args274[1];
                    V v_x = args274[2];
                    V v_A = args274[3];
                    V v_B = v_blk({v_b});
                    if(([&](V t)->V{return bool(t) ? t : V((v_B[L"y1"_k] - v_B[L"y0"_k]) < V(0.5));})(V((v_B[L"x1"_k] - v_B[L"x0"_k]) < V(0.5)))){
                        return V{};
                    }
                    V v_fill = (v_isHex({v_x[L"color"_k]}) ? v_x[L"color"_k] : v_pick({v_env2[L"sc"_k][L"fg"_k]}));
                    v_env2.invoke(L"rect"_k, {v_B[L"x0"_k], v_B[L"y0"_k], (v_B[L"x1"_k] - v_B[L"x0"_k]), (v_B[L"y1"_k] - v_B[L"y0"_k]), v_fill, v_A, V(false)});
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    V v_ctx = v_env2[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {v_B[L"x0"_k], v_B[L"y0"_k], (v_B[L"x1"_k] - v_B[L"x0"_k]), (v_B[L"y1"_k] - v_B[L"y0"_k])});
                    v_ctx.invoke(L"clip"_k);
                    v_copyDraw({v_env2, assign({record(), v_x, record({{L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"rot"_k, V(0)}, {L"skew"_k, V(0)}})}), V(nullptr), V(nullptr), record({{L"color"_k, v_bg}, {L"strokeColor"_k, v_bg}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}})});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })}
        })},
        {L"printRegister"_k, record({
            {L"name"_k, L"版ズレ"_v},
            {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"slice"_v},
            {L"inDur"_k, formula([=](Arguments args275) mutable -> V {
                V v_dur = args275[0];
                return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.8)});
            })},
            {L"apply"_k, formula([=](Arguments args276) mutable -> V {
                V v_env = args276[0];
                V v_it = args276[1];
                V v_p = args276[2];
                V v_size = v_it[L"size"_k];
                V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
                V v_plates = list({v_pick({v_env[L"sc"_k][L"accent"_k]}), v_pick({v_env[L"sc"_k][L"accent2"_k], v_env[L"sc"_k][L"ghostA"_k], v_env[L"sc"_k][L"accent"_k]})});
                V v_x4 = (v_clamp({(v_p / V(0.8))}) * V(4));
                V v_k = minimum({V(3), V(std::floor((v_x4).number()))});
                V v_e = (V(v_p >= V(0.8)) ? V(1) : ((v_k + v_oBack({v_clamp({((v_x4 - v_k) / V(0.3))}), V(2.2)})) / V(4)));
                V v_a0 = (root[L"r"_k]({v_seed, V(171)}) * v_TAU);
                V v_D = ((v_size * V(0.42)) * (V(1) - v_e));
                V v_off = formula([=](Arguments args277) mutable -> V {
                    V v_j = args277[0];
                    return list({(V(std::cos(((v_a0 + ((v_j * v_TAU) / V(3)))).number())) * v_D), (V(std::sin(((v_a0 + ((v_j * v_TAU) / V(3)))).number())) * v_D)});
                });
                V item278 = v_off({V(0)});
                V v_mx = item278[0u];
                V v_my = item278[1u];
                (v_it.at(L"x"_k) += v_mx);
                (v_it.at(L"y"_k) += v_my);
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(4))})));
                if(V(v_D < V(0.3))){
                    return V{};
                }
                V v_pa = (V(1) - v_sstep({V(0.8), V(1), v_p}));
                v_addPre({v_it, formula([=](Arguments args279) mutable -> V {
                    V v_env2 = args279[0];
                    V v_x = args279[1];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    for(V v_j = V(1); V(v_j <= V(2)); (v_j++)){
                        verifyBudget();
                        V item280 = v_off({v_j});
                        V v_ox = item280[0u];
                        V v_oy = item280[1u];
                        v_copyDraw({v_env2, assign({record(), v_x, record({{L"x"_k, ((v_x[L"x"_k] - v_mx) + v_ox)}, {L"y"_k, ((v_x[L"y"_k] - v_my) + v_oy)}})}), V(nullptr), V(nullptr), record({{L"color"_k, v_plates[(v_j - V(1))]}, {L"strokeColor"_k, v_plates[(v_j - V(1))]}, {L"alpha"_k, (v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * v_pa)}, {L"pattern"_k, (V(v_j == V(1)) ? L"dots"_v : L"lines"_v)}, {L"patternColor"_k, v_plates[(v_j - V(1))]}, {L"patternBg"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}})});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"echoCount"_k, record({
            {L"name"_k, L"カウントイン"_v},
            {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"zoom"_v},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args281) mutable -> V {
                V v_dur = args281[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args282) mutable -> V {
                V v_env = args282[0];
                V v_it = args282[1];
                V v_p = args282[2];
                V v_size = v_it[L"size"_k];
                V v_dir = v_dirOf({v_env, V(181)});
                V v_x4 = (v_clamp({(v_p / V(0.88))}) * V(4));
                V v_b = minimum({V(3), V(std::floor((v_x4).number()))});
                V v_f = (v_x4 - v_b);
                V v_n = (V(v_p >= V(0.88)) ? V(0) : (V(3) - v_b));
                V v_punch = (V(v_p >= V(1)) ? V(0) : (((V(0.14) * V(std::exp((((-v_f) * V(7))).number()))) * (V(v_p < V(0.88)) ? V(1) : V(0))) + (V(v_p >= V(0.88)) ? ((V(0.1) * V(std::exp((((-(v_p - V(0.88))) * V(40))).number()))) * (V(1) - v_sstep({V(0.9), V(0.99), v_p}))) : V(0))));
                v_scaleAbout({v_it, (V(1) + v_punch)});
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(10))})));
                if(V(v_n > V(0))){
                    (v_it.at(L"echo"_k) = record({{L"n"_k, v_n}, {L"dx"_k, ((v_dir * v_size) * V(0.16))}, {L"dy"_k, (v_size * V(0.11))}, {L"a"_k, V(0.75)}, {L"decay"_k, V(0.72)}, {L"color"_k, v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"sub"_k]})}}));
                }
                return {};
            })}
        })},
        {L"liquidFill"_k, record({
            {L"name"_k, L"水位上昇"_v},
            {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"wipe"_v},
            {L"minDur"_k, V(0.5)},
            {L"inDur"_k, formula([=](Arguments args283) mutable -> V {
                V v_dur = args283[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args284) mutable -> V {
                V v_env = args284[0];
                V v_it = args284[1];
                V v_p = args284[2];
                V v_size = v_it[L"size"_k];
                V v_t = v_env[L"ltb"_k];
                V v_ph = (root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(201)}) * v_TAU);
                V v_col = v_colOf({v_it});
                V v_e = v_E[L"inOutSine"_k]({v_clamp({(v_p / V(0.94))})});
                V v_amp = ((v_size * V(0.08)) * (V(1) - v_sstep({V(0.75), V(1), v_p})));
                V v_kx = (v_TAU / (v_size * V(1.7)));
                V v_surface = formula([=](Arguments args285) mutable -> V {
                    V v_b = args285[0];
                    V v_fn = args285[1];
                    V v_m = (v_size * V(0.3));
                    V v_lvl = v_lerp({(v_b[L"y1"_k] + v_m), ((v_b[L"y0"_k] - v_m) - (v_amp * V(2))), v_e});
                    V v_n = v_clamp({V(std::ceil((((v_b[L"w"_k] + (v_m * V(2))) / (v_size * V(0.12)))).number())), V(8), V(90)});
                    for(V v_k = V(0); V(v_k <= v_n); (v_k++)){
                        verifyBudget();
                        V v_x = ((v_b[L"x0"_k] - v_m) + (((v_b[L"w"_k] + (v_m * V(2))) * v_k) / v_n));
                        v_fn({v_x, ((v_lvl + (v_amp * V(std::sin(((((v_x * v_kx) + (v_t * V(7))) + v_ph)).number())))) + ((v_amp * V(0.45)) * V(std::sin(((((v_x * v_kx) * V(2.3)) - (v_t * V(5)))).number())))), v_k});
                    }
                    return v_m;
                });
                v_clipLocal({v_it, formula([=](Arguments args286) mutable -> V {
                    V v_ctx = args286[0];
                    V v_b = args286[1];
                    auto* state_v_x1_2 = pool->make(V{});
                    (*state_v_x1_2) = V(0);
                    V v_m = v_surface({v_b, formula([=](Arguments args287) mutable -> V {
                        V v_x = args287[0];
                        V v_y = args287[1];
                        V v_k = args287[2];
                        (v_k ? v_ctx.invoke(L"lineTo"_k, {v_x, v_y}) : v_ctx.invoke(L"moveTo"_k, {v_x, v_y}));
                        ((*state_v_x1_2) = v_x);
                        return {};
                    })});
                    v_ctx.invoke(L"lineTo"_k, {(*state_v_x1_2), ((v_b[L"y1"_k] + v_m) + (v_size * V(20)))});
                    v_ctx.invoke(L"lineTo"_k, {(v_b[L"x0"_k] - v_m), ((v_b[L"y1"_k] + v_m) + (v_size * V(20)))});
                    v_ctx.invoke(L"closePath"_k);
                    return {};
                })});
                V v_oa = (v_clamp({(v_p * V(6))}) * (V(1) - v_sstep({V(0.8), V(1), v_p})));
                if(([&](V t)->V{return bool(t) ? t : V(v_oa <= V(0.01));})(V(v_it[L"fill"_k] == V(false)))){
                    return V{};
                }
                v_addPre({v_it, formula([=](Arguments args288) mutable -> V {
                    V v_env2 = args288[0];
                    V v_x = args288[1];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    v_copyDraw({v_env2, v_x, V(nullptr), V(nullptr), record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1), (v_size * V(0.014))})}, {L"strokeColor"_k, (v_isHex({v_x[L"color"_k]}) ? v_x[L"color"_k] : v_col)}, {L"alpha"_k, ((v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * V(0.45)) * v_oa)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}})});
                    return {};
                })});
                if(V(!v_isPrimary({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args289) mutable -> V {
                    V v_env2 = args289[0];
                    V v_b = args289[1];
                    V v_x = args289[2];
                    V v_A = args289[3];
                    V v_pts = list({});
                    v_surface({v_b, formula([=](Arguments args290) mutable -> V {
                        V v_xx = args290[0];
                        V v_y = args290[1];
                        return v_pts.invoke(L"push"_k, {list({v_xx, v_y})});
                    })});
                    v_env2.invoke(L"line"_k, {v_pts, v_env2[L"sc"_k][L"accent"_k], maximum({V(1.5), (v_size * V(0.025))}), ((v_A * v_oa) * (V(v_e > V(0.02)) ? V(1) : V(0))), V(false)});
                    return {};
                })});
                return {};
            })}
        })},
        {L"windBlown"_k, record({
            {L"name"_k, L"風に乗って"_v},
            {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"assemble"_v},
            {L"pieces"_k, V(true)},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args291) mutable -> V {
                V v_dur = args291[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args292) mutable -> V {
                V v_env = args292[0];
                V v_it = args292[1];
                V v_p = args292[2];
                if(V(v_p >= V(1))){
                    return V{};
                }
                V v_dir = v_dirOf({v_env, V(191)});
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_size = v_it[L"size"_k];
                V v_N = maximum({V(1), root[L"layoutText"_k]({v_it})[L"N"_k]});
                V v_D = ((v_env[L"W"_k] * V(0.3)) + (v_size * V(2)));
                if(([&](V t)->V{return bool(t) ? t : v_it[L"gradient"_k];})(V(v_it[L"fill"_k] == V(false)))){
                    v_glyphs({v_it, formula([=](Arguments args293) mutable -> V {
                        V v_i = args293[0];
                        V v_g = args293[1];
                        V v_n = args293[2];
                        V v_q = v_stg({v_p, (V(v_dir > V(0)) ? v_ordRL({v_i, v_n}) : v_ordLR({v_i, v_n})), V(0.5)});
                        if(V(v_q <= V(0))){
                            return v_HIDE;
                        }
                        if(V(v_q >= V(1))){
                            return V(nullptr);
                        }
                        V v_k = (V(1) - v_oCubic({v_q}));
                        V v_ph = (root[L"r"_k]({v_seed, v_i, V(193)}) * v_TAU);
                        return record({{L"dx"_k, (((-v_dir) * v_D) * v_k)}, {L"dy"_k, (((V(std::sin(((v_ph + (v_k * V(6)))).number())) * V(0.5)) * v_size) * v_k)}, {L"rot"_k, ((V(std::sin((((v_ph * V(2)) + (v_k * V(7)))).number())) * V(120)) * v_k)}, {L"a"_k, v_clamp({(v_q * V(4))})}});
                    })});
                    return V{};
                }
                v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args294) mutable -> V {
                    V v_ci = args294[0];
                    V v_pj = args294[1];
                    V v_o = (V(v_N > V(1)) ? (V(v_dir > V(0)) ? (V(1) - (v_ci / (v_N - V(1)))) : (v_ci / (v_N - V(1)))) : V(0));
                    V v_q = v_stg({v_p, ((V(0.55) * v_o) + (V(0.45) * root[L"r"_k]({v_seed, v_ci, v_pj, V(192)}))), V(0.55)});
                    if(V(v_q <= V(0))){
                        return V(nullptr);
                    }
                    if(V(v_q >= V(1))){
                        return root[L"PID"_k];
                    }
                    V v_e = v_oCubic({v_q});
                    V v_k = (V(1) - v_e);
                    V v_ph = (root[L"r"_k]({v_seed, v_ci, v_pj, V(193)}) * v_TAU);
                    V v_dx = ((((-v_dir) * v_D) * v_k) * (V(0.8) + (V(0.4) * root[L"r"_k]({v_seed, v_ci, v_pj, V(194)}))));
                    V v_dy = ((((V(std::sin(((v_ph + (v_k * V(6)))).number())) * V(0.55)) - (V(0.5) * root[L"rs"_k]({v_seed, v_ci, v_pj, V(195)}))) * v_size) * v_k);
                    return root[L"PT"_k]({v_dx, v_dy, ((V(std::sin((((v_ph * V(2)) + (v_k * V(7)))).number())) * V(170)) * v_k), (V(1) - (V(0.3) * v_k)), V(1), V(0), v_clamp({(v_q * V(4))})});
                })});
                return {};
            })}
        })},
        {L"strokeOrder"_k, record({
            {L"name"_k, L"一画ずつ"_v},
            {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"assemble"_v},
            {L"pieces"_k, V(true)},
            {L"minDur"_k, V(0.6)},
            {L"inDur"_k, formula([=](Arguments args295) mutable -> V {
                V v_dur = args295[0];
                V v_n = args295[1];
                return v_clamp({(V(0.3) + (v_n * V(0.06))), V(0.4), maximum({V(0.4), minimum({V(1.2), (v_dur * V(0.6))})})});
            })},
            {L"apply"_k, formula([=](Arguments args296) mutable -> V {
                V v_env = args296[0];
                V v_it = args296[1];
                V v_p = args296[2];
                if(V(v_p >= V(1))){
                    return V{};
                }
                V v_N = maximum({V(1), root[L"layoutText"_k]({v_it})[L"N"_k]});
                V v_size = v_it[L"size"_k];
                if(([&](V t)->V{return bool(t) ? t : v_it[L"gradient"_k];})(V(v_it[L"fill"_k] == V(false)))){
                    v_glyphs({v_it, formula([=](Arguments args297) mutable -> V {
                        V v_i = args297[0];
                        V v_g = args297[1];
                        V v_n = args297[2];
                        V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.6)});
                        if(V(v_q <= V(0))){
                            return v_HIDE;
                        }
                        if(V(v_q >= V(1))){
                            return V(nullptr);
                        }
                        return record({{L"a"_k, v_E[L"inOutSine"_k]({v_q})}, {L"s"_k, v_lerp({V(1.15), V(1), v_oCubic({v_q})})}});
                    })});
                    return V{};
                }
                v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args298) mutable -> V {
                    V v_ci = args298[0];
                    V v_pj = args298[1];
                    V v_pc = args298[2];
                    V v_gq = v_stg({v_p, (V(v_N > V(1)) ? (v_ci / (v_N - V(1))) : V(0)), (V(v_N > V(1)) ? V(0.6) : V(0))});
                    V v_kp = v_clamp({(((v_pc[L"cy"_k] + V(0.5)) * V(0.62)) + ((v_pc[L"cx"_k] + V(0.5)) * V(0.38)))});
                    V v_u = v_clamp({((v_gq - (v_kp * V(0.72))) / V(0.28))});
                    if(V(v_u <= V(0))){
                        return V(nullptr);
                    }
                    if(V(v_u >= V(1))){
                        return root[L"PID"_k];
                    }
                    return root[L"PT"_k]({V(0), (((-(V(1) - v_oCubic({v_u}))) * v_size) * V(0.04)), V(0), v_lerp({V(1.3), V(1), v_oBack({v_u, V(1.8)})}), V(1), V(0), v_clamp({(v_u * V(3))})});
                })});
                return {};
            })}
        })},
        {L"clockWipe"_k, record({
            {L"name"_k, L"時計回り"_v},
            {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"wipe"_v},
            {L"apply"_k, formula([=](Arguments args299) mutable -> V {
                V v_env = args299[0];
                V v_it = args299[1];
                V v_p = args299[2];
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_qf = formula([=](Arguments args300) mutable -> V {
                    V v_i = args300[0];
                    V v_n = args300[1];
                    return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.5)});
                });
                V v_geo = formula([=](Arguments args301) mutable -> V {
                    V v_g = args301[0];
                    V v_q = args301[1];
                    V item302 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item302[0u];
                    V v_gy = item302[1u];
                    return record({{L"gx"_k, v_gx}, {L"gy"_k, v_gy}, {L"R"_k, ((V(std::hypot(((v_g[L"w"_k] * v_isx)).number(), ((v_g[L"h"_k] * v_isy)).number())) * V(0.55)) + (v_size * V(0.05)))}, {L"a0"_k, ((-v_PI) / V(2))}, {L"sw"_k, (v_E[L"inOutSine"_k]({v_q}) * v_TAU)}, {L"cw"_k, V(root[L"r"_k]({v_seed, v_g[L"i"_k], V(211)}) < V(0.5))}});
                });
                v_clipLocal({v_it, formula([=](Arguments args303) mutable -> V {
                    V v_ctx = args303[0];
                    V v_b = args303[1];
                    V v_n = v_b[L"lay"_k][L"N"_k];
                    V v_any = V(false);
                    V sourceentry304 = v_b[L"lay"_k];
                    for(V entry304 : sourceentry304.each()){
                        verifyBudget();
                        V v_g = entry304;
                        if(v_isBlank({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_qf({v_g[L"i"_k], v_n});
                        if(V(v_q <= V(0))){
                            continue;
                        }
                        V v_G = v_geo({v_g, v_q});
                        if(V(v_q >= V(1))){
                            v_ctx.invoke(L"rect"_k, {(v_G[L"gx"_k] - v_G[L"R"_k]), (v_G[L"gy"_k] - v_G[L"R"_k]), (v_G[L"R"_k] * V(2)), (v_G[L"R"_k] * V(2))});
                            (v_any = V(true));
                            continue;
                        }
                        v_ctx.invoke(L"moveTo"_k, {v_G[L"gx"_k], v_G[L"gy"_k]});
                        if(v_G[L"cw"_k]){
                            v_ctx.invoke(L"arc"_k, {v_G[L"gx"_k], v_G[L"gy"_k], v_G[L"R"_k], v_G[L"a0"_k], (v_G[L"a0"_k] + v_G[L"sw"_k])});
                        }else{
                            v_ctx.invoke(L"arc"_k, {v_G[L"gx"_k], v_G[L"gy"_k], v_G[L"R"_k], (v_G[L"a0"_k] - v_G[L"sw"_k]), v_G[L"a0"_k]});
                        }
                        v_ctx.invoke(L"closePath"_k);
                        (v_any = V(true));
                    }
                    if(V(!v_any)){
                        v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                    }
                    return {};
                })});
                if(V(!v_isMain({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args305) mutable -> V {
                    V v_env2 = args305[0];
                    V v_b = args305[1];
                    V v_x = args305[2];
                    V v_A = args305[3];
                    V v_n = v_b[L"lay"_k][L"N"_k];
                    V v_lw = maximum({V(1.5), (v_size * V(0.028))});
                    V sourceentry306 = v_b[L"lay"_k];
                    for(V entry306 : sourceentry306.each()){
                        verifyBudget();
                        V v_g = entry306;
                        if(v_isBlank({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_qf({v_g[L"i"_k], v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                            continue;
                        }
                        V v_G = v_geo({v_g, v_q});
                        V v_an = (v_G[L"a0"_k] + (v_G[L"cw"_k] ? v_G[L"sw"_k] : (-v_G[L"sw"_k])));
                        V v_a = ((v_A * (V(1) - v_sstep({V(0.8), V(1), v_q}))) * v_clamp({(v_q * V(8))}));
                        v_env2.invoke(L"line"_k, {list({list({v_G[L"gx"_k], v_G[L"gy"_k]}), list({(v_G[L"gx"_k] + ((V(std::cos((v_an).number())) * v_G[L"R"_k]) * V(0.9))), (v_G[L"gy"_k] + ((V(std::sin((v_an).number())) * v_G[L"R"_k]) * V(0.9)))})}), v_env2[L"sc"_k][L"accent"_k], v_lw, v_a, V(false)});
                        v_env2.invoke(L"circle"_k, {v_G[L"gx"_k], v_G[L"gy"_k], (v_lw * V(1.3)), v_env2[L"sc"_k][L"accent"_k], V(nullptr), V(1), v_a, V(false)});
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"shadowFirst"_k, record({
            {L"name"_k, L"影落とし"_v},
            {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
            {L"w"_k, V(0.9)},
            {L"ae"_k, L"drop"_v},
            {L"minDur"_k, V(0.5)},
            {L"inDur"_k, formula([=](Arguments args307) mutable -> V {
                V v_dur = args307[0];
                return v_clamp({(v_dur * V(0.48)), V(0.22), V(0.85)});
            })},
            {L"apply"_k, formula([=](Arguments args308) mutable -> V {
                V v_env = args308[0];
                V v_it = args308[1];
                V v_p = args308[2];
                V v_size = v_it[L"size"_k];
                V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
                V v_sh = root[L"mix"_k]({v_bg, (V(root[L"lum"_k]({v_bg}) < V(0.5)) ? v_pick({v_env[L"sc"_k][L"fg"_k]}) : L"#000000"_v), V(0.28)});
                V v_tL = V(0.72);
                V v_qf = formula([=](Arguments args309) mutable -> V {
                    V v_i = args309[0];
                    V v_n = args309[1];
                    return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                });
                V v_main = v_glyphs({v_it, formula([=](Arguments args310) mutable -> V {
                    V v_i = args310[0];
                    V v_g = args310[1];
                    V v_n = args310[2];
                    V v_q = v_qf({v_i, v_n});
                    if(V(v_q <= V(0.12))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    if(V(v_q < v_tL)){
                        V v_e = v_E[L"inQuad"_k]({((v_q - V(0.12)) / (v_tL - V(0.12)))});
                        return record({{L"s"_k, v_lerp({V(1.75), V(1), v_e})}, {L"dx"_k, (((-v_size) * V(0.22)) * (V(1) - v_e))}, {L"dy"_k, (((-v_size) * V(0.34)) * (V(1) - v_e))}, {L"a"_k, v_clamp({((v_q - V(0.12)) * V(4))})}});
                    }
                    V v_u = ((v_q - v_tL) / (V(1) - v_tL));
                    return record({{L"s"_k, (V(1) - ((V(0.07) * V(std::sin(((v_PI * v_u)).number()))) * (V(1) - v_u)))}});
                })});
                v_addPre({v_it, formula([=](Arguments args311) mutable -> V {
                    V v_env2 = args311[0];
                    V v_x = args311[1];
                    v_copyDraw({v_env2, v_x, v_main, formula([=](Arguments args312) mutable -> V {
                        V v_i = args312[0];
                        V v_g = args312[1];
                        V v_n = args312[2];
                        V v_q = v_qf({v_i, v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= (v_tL + V(0.05)));})(V(v_q <= V(0)))){
                            return v_HIDE;
                        }
                        V v_e = v_clamp({(v_q / v_tL)});
                        return record({{L"color"_k, v_sh}, {L"s"_k, v_lerp({V(0.55), V(1), v_E[L"inQuad"_k]({v_e})})}, {L"a"_k, (v_clamp({(v_q * V(5))}) * V(0.85))}, {L"blur"_k, ((v_size * V(0.05)) * (V(1) - v_e))}});
                    }), record({{L"color"_k, v_sh}, {L"strokeColor"_k, v_sh}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}})});
                    return {};
                })});
                return {};
            })}
        })},
        {L"bubbles"_k, record({
            {L"name"_k, L"泡"_v},
            {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
            {L"w"_k, V(0.8)},
            {L"ae"_k, L"pop"_v},
            {L"minDur"_k, V(0.55)},
            {L"inDur"_k, formula([=](Arguments args313) mutable -> V {
                V v_dur = args313[0];
                return v_clamp({(v_dur * V(0.5)), V(0.25), V(0.9)});
            })},
            {L"apply"_k, formula([=](Arguments args314) mutable -> V {
                V v_env = args314[0];
                V v_it = args314[1];
                V v_p = args314[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_seed = (v_it[L"seed"_k] | V(0));
                V v_tP = V(0.68);
                V v_st = formula([=](Arguments args315) mutable -> V {
                    V v_i = args315[0];
                    V v_n = args315[1];
                    V v_q = v_stg({v_p, ((V(0.5) * root[L"r"_k]({v_seed, v_i, V(221)})) + (V(0.5) * v_ordLR({v_i, v_n}))), V(0.45)});
                    V v_f = v_clamp({(v_q / v_tP)});
                    V v_ph = (root[L"r"_k]({v_seed, v_i, V(222)}) * v_TAU);
                    return record({{L"q"_k, v_q}, {L"dx"_k, (((V(std::sin(((v_ph + (v_f * V(9)))).number())) * v_size) * V(0.1)) * (V(1) - v_f))}, {L"dy"_k, ((v_size * V(1.7)) * (V(1) - v_oCubic({v_f})))}});
                });
                v_glyphs({v_it, formula([=](Arguments args316) mutable -> V {
                    V v_i = args316[0];
                    V v_g = args316[1];
                    V v_n = args316[2];
                    V v_S = v_st({v_i, v_n});
                    if(V(v_S[L"q"_k] <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_S[L"q"_k] >= V(1))){
                        return V(nullptr);
                    }
                    if(V(v_S[L"q"_k] < v_tP)){
                        return record({{L"dx"_k, v_S[L"dx"_k]}, {L"dy"_k, v_S[L"dy"_k]}, {L"s"_k, V(0.68)}, {L"a"_k, v_clamp({(v_S[L"q"_k] * V(6))})}});
                    }
                    return record({{L"s"_k, v_lerp({V(0.68), V(1), v_oBack({((v_S[L"q"_k] - v_tP) / (V(1) - v_tP)), V(2.6)})})}});
                })});
                if(V(!v_isMain({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args317) mutable -> V {
                    V v_env2 = args317[0];
                    V v_b = args317[1];
                    V v_x = args317[2];
                    V v_A = args317[3];
                    V v_n = v_b[L"lay"_k][L"N"_k];
                    V v_lw = maximum({V(1.2), (v_size * V(0.018))});
                    V sourceentry318 = v_b[L"lay"_k];
                    for(V entry318 : sourceentry318.each()){
                        verifyBudget();
                        V v_g = entry318;
                        if(v_isBlank({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_S = v_st({v_g[L"i"_k], v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_S[L"q"_k] >= V(1));})(V(v_S[L"q"_k] <= V(0)))){
                            continue;
                        }
                        V item319 = v_glyphPos({v_g, v_isx, v_isy});
                        V v_gx = item319[0u];
                        V v_gy = item319[1u];
                        V v_r = (maximum({(v_g[L"w"_k] * v_isx), (v_g[L"h"_k] * v_isy)}) * V(0.5));
                        if(V(v_S[L"q"_k] < v_tP)){
                            V v_cx = (v_gx + v_S[L"dx"_k]);
                            V v_cy = (v_gy + v_S[L"dy"_k]);
                            V v_a = (v_A * v_clamp({(v_S[L"q"_k] * V(6))}));
                            v_env2.invoke(L"circle"_k, {v_cx, v_cy, v_r, V(nullptr), v_env2[L"sc"_k][L"accent"_k], v_lw, (v_a * V(0.85)), V(false)});
                            v_env2.invoke(L"arc"_k, {v_cx, v_cy, (v_r * V(0.72)), V(200), V(245), v_env2[L"sc"_k][L"fg"_k], (v_lw * V(1.2)), (v_a * V(0.6)), V(false)});
                        }else{
                            V v_u = ((v_S[L"q"_k] - v_tP) / (V(1) - v_tP));
                            if(V(v_u < V(0.5))){
                                v_env2.invoke(L"circle"_k, {v_gx, v_gy, (v_r * (V(1) + (V(0.6) * v_oCubic({(v_u / V(0.5))})))), V(nullptr), v_env2[L"sc"_k][L"accent"_k], (v_lw * (V(1) - v_u)), (v_A * (V(1) - (v_u / V(0.5)))), V(false)});
                            }
                        }
                    }
                    return {};
                })});
                return {};
            })}
        })},
        {L"tokoroten"_k, record({
            {L"name"_k, L"ところてん"_v},
            {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
            {L"w"_k, V(0.7)},
            {L"ae"_k, L"stretch"_v},
            {L"minDur"_k, V(0.5)},
            {L"inDur"_k, formula([=](Arguments args320) mutable -> V {
                V v_dur = args320[0];
                return v_clamp({(v_dur * V(0.48)), V(0.22), V(0.85)});
            })},
            {L"apply"_k, formula([=](Arguments args321) mutable -> V {
                V v_env = args321[0];
                V v_it = args321[1];
                V v_p = args321[2];
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_size = v_it[L"size"_k];
                V v_b0 = v_box({v_it});
                V v_U0 = (v_vert ? v_b0[L"y0"_k] : v_b0[L"x0"_k]);
                V v_U1 = (v_vert ? v_b0[L"y1"_k] : v_b0[L"x1"_k]);
                V v_slit = (v_U0 - (v_size * V(0.12)));
                V v_L = ((v_U1 - v_U0) + (v_size * V(0.3)));
                V v_off = ((-(V(1) - v_E[L"inOutSine"_k]({v_clamp({(v_p / V(0.9))})}))) * v_L);
                V v_rel = (v_size * V(2));
                V v_km = V(0.18);
                V v_c = (V(1) - v_sstep({V(0.55), V(1), v_p}));
                V v_kAt = formula([=](Arguments args322) mutable -> V {
                    V v_e = args322[0];
                    return (V(1) - (v_c * (V(1) - (v_km + ((V(1) - v_km) * v_clamp({(v_e / v_rel)}))))));
                });
                V v_d = formula([=](Arguments args323) mutable -> V {
                    V v_e = args323[0];
                    if(V(v_e <= V(0))){
                        return (v_e * (V(1) - (v_c * (V(1) - v_km))));
                    }
                    V v_r = minimum({v_e, v_rel});
                    V v_k0 = (V(1) - (v_c * (V(1) - v_km)));
                    return (((v_k0 * v_r) + ((((V(1) - v_k0) * v_r) * v_r) / (V(2) * v_rel))) + maximum({V(0), (v_e - v_rel)}));
                });
                v_glyphs({v_it, formula([=](Arguments args324) mutable -> V {
                    V v_i = args324[0];
                    V v_g = args324[1];
                    V item325 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item325[0u];
                    V v_gy = item325[1u];
                    V v_u = (v_vert ? v_gy : v_gx);
                    V v_hu = ((v_vert ? (v_g[L"h"_k] * v_isy) : (v_g[L"w"_k] * v_isx)) / V(2));
                    V v_e = ((v_u + v_off) - v_slit);
                    if(V((v_e + v_hu) < V(0))){
                        return v_HIDE;
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_c <= V(0)) : t;})(V(v_off >= (-V(0.5))))){
                        return V(nullptr);
                    }
                    V v_k = maximum({V(0.05), v_kAt({v_e})});
                    V v_du = ((v_slit + v_d({v_e})) - v_u);
                    V v_st = (V(1) + (V(0.3) * (V(1) - v_k)));
                    return (v_vert ? record({{L"dy"_k, v_du}, {L"sy"_k, v_k}, {L"sx"_k, v_st}}) : record({{L"dx"_k, v_du}, {L"sx"_k, v_k}, {L"sy"_k, v_st}}));
                })});
                V v_m = (v_size * V(0.3));
                v_clipLocal({v_it, formula([=](Arguments args326) mutable -> V {
                    V v_ctx = args326[0];
                    V v_b = args326[1];
                    if(v_vert){
                        v_ctx.invoke(L"rect"_k, {(v_b[L"x0"_k] - (v_m * V(4))), v_slit, (v_b[L"w"_k] + (v_m * V(8))), (v_b[L"h"_k] + (v_size * V(20)))});
                    }else{
                        v_ctx.invoke(L"rect"_k, {v_slit, (v_b[L"y0"_k] - (v_m * V(4))), (v_b[L"w"_k] + (v_size * V(20))), (v_b[L"h"_k] + (v_m * V(8)))});
                    }
                    return {};
                })});
                if(V(!v_isPrimary({v_it}))){
                    return V{};
                }
                v_postLocal({v_it, formula([=](Arguments args327) mutable -> V {
                    V v_env2 = args327[0];
                    V v_b = args327[1];
                    V v_x = args327[2];
                    V v_A = args327[3];
                    V v_a = ((v_A * v_clamp({(v_p * V(8))})) * (V(1) - v_sstep({V(0.85), V(1), v_p})));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V v_t = maximum({V(3), (v_size * V(0.07))});
                    V v_ext = (v_size * V(0.25));
                    if(v_vert){
                        v_env2.invoke(L"rect"_k, {(v_b[L"x0"_k] - v_ext), (v_slit - v_t), (v_b[L"w"_k] + (v_ext * V(2))), v_t, v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                    }else{
                        v_env2.invoke(L"rect"_k, {(v_slit - v_t), (v_b[L"y0"_k] - v_ext), v_t, (v_b[L"h"_k] + (v_ext * V(2))), v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                    }
                    return {};
                })});
                return {};
            })}
        })}
    });
    bindFormula(v_clipHalf, [=](Arguments args328) mutable -> V {
        V v_poly = args328[0];
        V v_f = args328[1];
        V v_out = list({});
        for(V v_k = V(0); V(v_k < v_poly[L"length"_k]); (v_k++)){
            verifyBudget();
            V v_a = v_poly[v_k];
            V v_b = v_poly[((v_k + V(1)) % v_poly[L"length"_k])];
            V v_fa = v_f({v_a});
            V v_fb = v_f({v_b});
            if(V(v_fa >= V(0))){
                v_out.invoke(L"push"_k, {v_a});
            }
            if(V(V(v_fa >= V(0)) != V(v_fb >= V(0)))){
                V v_t = (v_fa / (v_fa - v_fb));
                v_out.invoke(L"push"_k, {list({(v_a[V(0)] + ((v_b[V(0)] - v_a[V(0)]) * v_t)), (v_a[V(1)] + ((v_b[V(1)] - v_a[V(1)]) * v_t))})});
            }
        }
        return v_out;
    });
    bindFormula(v_dRange, [=](Arguments args329) mutable -> V {
        V v_it = args329[0];
        V v_b = args329[1];
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        V v_x0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y0 = V(1000000000);
        V v_y1 = (-V(1000000000));
        V sourceentry330 = list({list({v_b[L"x0"_k], v_b[L"y0"_k]}), list({v_b[L"x1"_k], v_b[L"y0"_k]}), list({v_b[L"x0"_k], v_b[L"y1"_k]}), list({v_b[L"x1"_k], v_b[L"y1"_k]})});
        for(V entry330 : sourceentry330.each()){
            verifyBudget();
            V item331 = entry330;
            V v_u = item331[0u];
            V v_v = item331[1u];
            V v_X = ((v_it[L"x"_k] + (v_c * v_u)) - (v_s * v_v));
            V v_Y = ((v_it[L"y"_k] + (v_s * v_u)) + (v_c * v_v));
            (v_x0 = minimum({v_x0, v_X}));
            (v_x1 = maximum({v_x1, v_X}));
            (v_y0 = minimum({v_y0, v_Y}));
            (v_y1 = maximum({v_y1, v_Y}));
        }
        return record({{L"x0"_k, v_x0}, {L"x1"_k, v_x1}, {L"y0"_k, v_y0}, {L"y1"_k, v_y1}});
    });
    V sourceentry332 = keys(v_DEFS);
    for(V entry332 : sourceentry332.each()){
        verifyBudget();
        V v_k = entry332;
        root[L"register"_k]({L"enter"_v, v_k, v_DEFS[v_k], v_P});
    }
}
}
