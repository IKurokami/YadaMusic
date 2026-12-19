// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_waB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_waB(V root){
    V v_addPre=deferred();
    V v_addPost=deferred();
    V v_copyDraw=deferred();
    V v_box=deferred();
    V v_toLocal=deferred();
    V v_clipLocal=deferred();
    V v_hookLocal=deferred();
    V v_uv=deferred();
    V v_scaleAbout=deferred();
    V v_rotAbout=deferred();
    V v_crane=deferred();
    V v_tileOf=deferred();
    V v_patOf=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2waB"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_PI = V(3.141592653589793);
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_BIG = V(9000);
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_k = args1[1];
        V v_d = args1[2];
        return root[L"register"_k]({v_g, v_k, assign({record({{L"wa"_k, V(true)}}), v_d}), v_P});
    });
    V v_oCubic = formula([=](Arguments args2) mutable -> V {
        V v_x = args2[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(3)).number())));
    });
    V v_ioCubic = formula([=](Arguments args3) mutable -> V {
        V v_x = args3[0];
        (v_x = v_clamp({v_x}));
        return (V(v_x < V(0.5)) ? (((V(4) * v_x) * v_x) * v_x) : (V(1) - (V(std::pow(((((-V(2)) * v_x) + V(2))).number(), (V(3)).number())) / V(2))));
    });
    V v_oBack = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        V v_s = fallback(args4[1], V(1.7));
        (v_x = v_clamp({v_x}));
        return (V(v_x <= V(0)) ? V(0) : (V(v_x >= V(1)) ? V(1) : v_E[L"outBack"_k]({v_x, v_s})));
    });
    V v_sstep = formula([=](Arguments args5) mutable -> V {
        V v_a = args5[0];
        V v_b = args5[1];
        V v_x = args5[2];
        return root[L"smooth"_k]({v_a, v_b, v_x});
    });
    V v_bell = formula([=](Arguments args6) mutable -> V {
        V v_k = args6[0];
        return V(std::sin(((v_PI * v_clamp({v_k}))).number()));
    });
    V v_frac = formula([=](Arguments args7) mutable -> V {
        V v_x = args7[0];
        return (v_x - V(std::floor((v_x).number())));
    });
    V v_stg = formula([=](Arguments args8) mutable -> V {
        V v_p = args8[0];
        V v_k = args8[1];
        V v_spread = args8[2];
        return v_clamp({((v_p - (v_spread * v_k)) / (V(1) - v_spread))});
    });
    V v_isHex = formula([=](Arguments args9) mutable -> V {
        V v_c = args9[0];
        return ([&](V t)->V{return bool(t) ? regex(L"^#([0-9a-f]{3}|[0-9a-f]{6})$", L"i").invoke(L"test"_k, {v_c}) : t;})(V(kindOf(v_c) == L"string"_v));
    });
    V v_ctr = formula([=](Arguments args10) mutable -> V {
        V v_a = args10[0];
        V v_b = args10[1];
        return root[L"contrast"_k]({v_a, v_b});
    });
    V v_isDark = formula([=](Arguments args11) mutable -> V {
        V v_c = args11[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_firstOK = formula([=](Arguments args12) mutable -> V {
        V v_list = args12[0];
        V v_test = args12[1];
        V v_fb = args12[2];
        V sourceentry13 = v_list;
        for(V entry13 : sourceentry13.each()){
            verifyBudget();
            V v_c = entry13;
            if(([&](V t)->V{return bool(t) ? v_test({v_c}) : t;})(v_isHex({v_c}))){
                return v_c;
            }
        }
        return v_fb;
    });
    V v_colOf = formula([=](Arguments args14) mutable -> V {
        V v_it = args14[0];
        return (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : L"#ffffff"_v);
    });
    V v_mixC = formula([=](Arguments args15) mutable -> V {
        V v_a = args15[0];
        V v_b = args15[1];
        V v_t = args15[2];
        return (([&](V t)->V{return bool(t) ? v_isHex({v_b}) : t;})(v_isHex({v_a})) ? root[L"mix"_k]({v_a, v_b, v_clamp({v_t})}) : (V(v_t < V(0.5)) ? v_a : v_b));
    });
    V v_hotOf = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_it = args16[1];
        V v_sc = v_env[L"sc"_k];
        return (V(v_it[L"color"_k] == v_sc[L"accent"_k]) ? v_firstOK({list({v_sc[L"accent2"_k], v_sc[L"fg"_k]}), formula([=](Arguments ) mutable -> V {
            return V(true);
        }), L"#ffffff"_v}) : v_firstOK({list({v_sc[L"accent"_k], v_sc[L"fg"_k]}), formula([=](Arguments ) mutable -> V {
            return V(true);
        }), L"#ffffff"_v}));
    });
    V v_sealOf = formula([=](Arguments args19) mutable -> V {
        V v_sc = args19[0];
        V v_col = args19[1];
        return v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), formula([=](Arguments args20) mutable -> V {
            V v_c = args20[0];
            return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.5)) : t;})(V(v_c != v_col));
        }), v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}), formula([=](Arguments args21) mutable -> V {
            V v_c = args21[0];
            return V(v_c != v_col);
        }), v_sc[L"fg"_k]})});
    });
    V v_paperOf = formula([=](Arguments args22) mutable -> V {
        V v_sc = args22[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], (v_isDark({v_sc[L"bg"_k]}) ? V(0.16) : V(0.1))});
    });
    V v_quietOf = formula([=](Arguments args23) mutable -> V {
        V v_sc = args23[0];
        V v_col = args23[1];
        return v_firstOK({list({v_sc[L"sub"_k]}), formula([=](Arguments args24) mutable -> V {
            V v_c = args24[0];
            return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.4));
        }), root[L"mix"_k]({v_sc[L"bg"_k], v_col, V(0.5)})});
    });
    V v_inkOf = formula([=](Arguments args25) mutable -> V {
        V v_sc = args25[0];
        return v_firstOK({list({v_sc[L"ink"_k], v_sc[L"fg"_k]}), formula([=](Arguments args26) mutable -> V {
            V v_c = args26[0];
            return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.6));
        }), v_sc[L"fg"_k]});
    });
    V v_popOf = formula([=](Arguments args27) mutable -> V {
        V v_sc = args27[0];
        return v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}), formula([=](Arguments args28) mutable -> V {
            V v_c = args28[0];
            return V(v_ctr({v_c, v_sc[L"bg"_k]}) > V(1.6));
        }), v_sc[L"fg"_k]});
    });
    V v_shadeOf = formula([=](Arguments args29) mutable -> V {
        V v_sc = args29[0];
        return (v_isDark({v_sc[L"bg"_k]}) ? L"#000000"_v : (v_isDark({v_sc[L"ink"_k]}) ? v_sc[L"ink"_k] : (v_isDark({v_sc[L"fg"_k]}) ? v_sc[L"fg"_k] : L"#111111"_v)));
    });
    V v_lightOf = formula([=](Arguments args30) mutable -> V {
        V v_sc = args30[0];
        return (v_isDark({v_sc[L"bg"_k]}) ? v_sc[L"fg"_k] : L"#ffffff"_v);
    });
    V v_isSp = formula([=](Arguments args31) mutable -> V {
        V v_ch = args31[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_glyphN = formula([=](Arguments args32) mutable -> V {
        V v_t = args32[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s", L"g"), L""_v})})[L"length"_k];
    });
    V v_cutN = formula([=](Arguments args33) mutable -> V {
        V v_env = args33[0];
        return maximum({V(1), v_glyphN({([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])})});
    });
    V v_solid = formula([=](Arguments args34) mutable -> V {
        V v_it = args34[0];
        return ([&](V t)->V{return bool(t) ? V(v_it[L"fill"_k] != V(false)) : t;})(V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= V(0.85)));
    });
    V v_isMain = formula([=](Arguments args35) mutable -> V {
        V v_it = args35[0];
        V v_env = args35[1];
        return ([&](V t)->V{return bool(t) ? V(!([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(2)) : t;})(V(v_glyphN({v_it[L"text"_k]}) <= V(1)))) : t;})(v_solid({v_it}));
    });
    V v_dirOf = formula([=](Arguments args36) mutable -> V {
        V v_env = args36[0];
        V v_salt = args36[1];
        return (V(root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_salt, V(5)}) < V(0.5)) ? (-V(1)) : V(1));
    });
    V v_cphase = formula([=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_m = fallback(args37[1], V(97));
        return (((([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"seed"_k] : t;})(v_env[L"cut"_k]) | V(0)) % v_m) / v_m);
    });
    V v_motionK = formula([=](Arguments args38) mutable -> V {
        V v_env = args38[0];
        return v_clamp({((([&](V t)->V{return bool(t) ? V((v_env[L"fx"_k][L"motion"_k]).present()) : t;})(v_env[L"fx"_k]) ? v_env[L"fx"_k][L"motion"_k] : V(0.7)) / V(0.7)), V(0), V(1.6)});
    });
    V v_seqOf = formula([=](Arguments args39) mutable -> V {
        V v_env = args39[0];
        V v_it = args39[1];
        V v_single = ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_glyphN({v_it[L"text"_k]}) <= V(1)));
        V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
        return formula([=](Arguments args40) mutable -> V {
            V v_i = args40[0];
            return (v_single ? v_mi : v_i);
        });
    });
    V v_gp = formula([=](Arguments args41) mutable -> V {
        V v_g = args41[0];
        V v_x = args41[1];
        return list({((v_g[L"x"_k] + v_g[L"vx"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k])), ((v_g[L"y"_k] + v_g[L"vy"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k]))});
    });
    bindFormula(v_addPre, [=](Arguments args42) mutable -> V {
        V v_it = args42[0];
        V v_fn = args42[1];
        V v_prev = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_prev ? formula([=](Arguments args43) mutable -> V {
            V v_env = args43[0];
            V v_x = args43[1];
            v_prev({v_env, v_x});
            v_fn({v_env, v_x});
            return {};
        }) : v_fn));
        return {};
    });
    bindFormula(v_addPost, [=](Arguments args44) mutable -> V {
        V v_it = args44[0];
        V v_fn = args44[1];
        V v_prev = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_prev ? formula([=](Arguments args45) mutable -> V {
            V v_env = args45[0];
            V v_x = args45[1];
            V v_bb = args45[2];
            v_prev({v_env, v_x, v_bb});
            v_fn({v_env, v_x, v_bb});
            return {};
        }) : v_fn));
        return {};
    });
    V v_STRIP = record({{L"pieceFn"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"clip"_k, V(nullptr)}, {L"clipY"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}});
    bindFormula(v_copyDraw, [=](Arguments args46) mutable -> V {
        V v_env = args46[0];
        V v_x = args46[1];
        V v_extra = args46[2];
        V v_fns = ([&](V t)->V{return bool(t) ? t : list({});})(v_x[L"charFns"_k]);
        return root[L"drawItem"_k]({v_env, assign({record(), v_x, v_STRIP, record({{L"charFn"_k, (v_fns[L"length"_k] ? root[L"combineChar"_k]({v_fns}) : V(nullptr))}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)})});
    });
    bindFormula(v_box, [=](Arguments args47) mutable -> V {
        V v_it = args47[0];
        V v_m = root[L"measure"_k]({v_it});
        V v_x0 = (v_it[L"vertical"_k] ? ((-v_m[L"w"_k]) / V(2)) : (V(v_it[L"align"_k] == L"left"_v) ? V(0) : (V(v_it[L"align"_k] == L"right"_v) ? (-v_m[L"w"_k]) : ((-v_m[L"w"_k]) / V(2)))));
        V v_y0 = (([&](V t)->V{return bool(t) ? V(v_it[L"align"_k] == L"left"_v) : t;})(v_it[L"vertical"_k]) ? V(0) : ((-v_m[L"h"_k]) / V(2)));
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, (v_x0 + v_m[L"w"_k])}, {L"y1"_k, (v_y0 + v_m[L"h"_k])}, {L"w"_k, v_m[L"w"_k]}, {L"h"_k, v_m[L"h"_k]}, {L"cx"_k, (v_x0 + (v_m[L"w"_k] / V(2)))}, {L"cy"_k, (v_y0 + (v_m[L"h"_k] / V(2)))}});
    });
    bindFormula(v_toLocal, [=](Arguments args48) mutable -> V {
        V v_ctx = args48[0];
        V v_it = args48[1];
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        if(v_it[L"skew"_k]){
            v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_it[L"skew"_k] * v_DEG)).number())), V(1), V(0), V(0)});
        }
        return {};
    });
    bindFormula(v_clipLocal, [=](Arguments args49) mutable -> V {
        V v_it = args49[0];
        V v_fn = args49[1];
        (v_it.at(L"clipFn"_k) = formula([=](Arguments args50) mutable -> V {
            V v_ctx = args50[0];
            V v_env = args50[1];
            V v_x = args50[2];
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
    bindFormula(v_hookLocal, [=](Arguments args51) mutable -> V {
        V v_add = args51[0];
        V v_it = args51[1];
        V v_fn = args51[2];
        V v_keep = args51[3];
        v_add({v_it, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_x = args52[1];
            V v_A = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])});
            if(([&](V t)->V{return bool(t) ? V(v_A <= V(0.01)) : t;})(V(!v_keep))){
                return V{};
            }
            V v_b = v_box({v_x});
            V v_ctx = v_env[L"ctx"_k];
            v_ctx.invoke(L"save"_k);
            v_toLocal({v_ctx, v_x});
            {OnExit cleanup53{[&](){
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }}; {
                v_fn({v_env, v_b, v_x, v_A});
            }}
            return {};
        })});
        return {};
    });
    V v_postLocal = formula([=](Arguments args54) mutable -> V {
        V v_it = args54[0];
        V v_fn = args54[1];
        V v_keep = args54[2];
        return v_hookLocal({v_addPost, v_it, v_fn, v_keep});
    });
    V v_preLocal = formula([=](Arguments args55) mutable -> V {
        V v_it = args55[0];
        V v_fn = args55[1];
        V v_keep = args55[2];
        return v_hookLocal({v_addPre, v_it, v_fn, v_keep});
    });
    bindFormula(v_uv, [=](Arguments args56) mutable -> V {
        V v_it = args56[0];
        V v_b = args56[1];
        V v_m = args56[2];
        V v_vert = V(!V(!v_it[L"vertical"_k]));
        (v_m = (V(!(v_m).present()) ? (v_it[L"size"_k] * V(0.2)) : v_m));
        V v_U0 = ((v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]) - v_m);
        V v_U1 = ((v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]) + v_m);
        V v_V0 = ((v_vert ? v_b[L"x0"_k] : v_b[L"y0"_k]) - v_m);
        V v_V1 = ((v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]) + v_m);
        return record({{L"vert"_k, v_vert}, {L"U0"_k, v_U0}, {L"U1"_k, v_U1}, {L"V0"_k, v_V0}, {L"V1"_k, v_V1}, {L"L"_k, (v_U1 - v_U0)}, {L"T"_k, (v_V1 - v_V0)}, {L"uc"_k, ((v_U0 + v_U1) / V(2))}, {L"vc"_k, ((v_V0 + v_V1) / V(2))}});
    });
    V v_P2 = formula([=](Arguments args57) mutable -> V {
        V v_g = args57[0];
        V v_u = args57[1];
        V v_v = args57[2];
        return (v_g[L"vert"_k] ? list({v_v, v_u}) : list({v_u, v_v}));
    });
    V v_rectUV = formula([=](Arguments args58) mutable -> V {
        V v_ctx = args58[0];
        V v_g = args58[1];
        V v_u0 = args58[2];
        V v_v0 = args58[3];
        V v_u1 = args58[4];
        V v_v1 = args58[5];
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
    V v_eRect = formula([=](Arguments args59) mutable -> V {
        V v_env = args59[0];
        V v_g = args59[1];
        V v_u0 = args59[2];
        V v_v0 = args59[3];
        V v_u1 = args59[4];
        V v_v1 = args59[5];
        V v_col = args59[6];
        V v_a = args59[7];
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
    V v_rot2 = formula([=](Arguments args60) mutable -> V {
        V v_x = args60[0];
        V v_y = args60[1];
        V v_r = args60[2];
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        return list({((v_x * v_c) - (v_y * v_s)), ((v_x * v_s) + (v_y * v_c))});
    });
    bindFormula(v_scaleAbout, [=](Arguments args61) mutable -> V {
        V v_it = args61[0];
        V v_k = args61[1];
        V v_b = args61[2];
        V item62 = v_rot2({(v_b[L"cx"_k] * (V(1) - v_k)), (v_b[L"cy"_k] * (V(1) - v_k)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_dx = item62[0u];
        V v_dy = item62[1u];
        (v_it.at(L"x"_k) += v_dx);
        (v_it.at(L"y"_k) += v_dy);
        (v_it.at(L"size"_k) *= v_k);
        (v_it.at(L"_m"_k) = V(nullptr));
        return {};
    });
    bindFormula(v_rotAbout, [=](Arguments args63) mutable -> V {
        V v_it = args63[0];
        V v_deg = args63[1];
        V v_b = args63[2];
        if(V(!v_deg)){
            return V{};
        }
        V v_r0 = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V item64 = v_rot2({v_b[L"cx"_k], v_b[L"cy"_k], v_r0});
        V v_ax = item64[0u];
        V v_ay = item64[1u];
        V item65 = v_rot2({v_b[L"cx"_k], v_b[L"cy"_k], (v_r0 + (v_deg * v_DEG))});
        V v_bx = item65[0u];
        V v_by = item65[1u];
        (v_it.at(L"x"_k) += (v_ax - v_bx));
        (v_it.at(L"y"_k) += (v_ay - v_by));
        (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_deg));
        return {};
    });
    V v_lineW = formula([=](Arguments args66) mutable -> V {
        V v_it = args66[0];
        return maximum({V(2), (v_it[L"size"_k] * V(0.03))});
    });
    v_reg({L"enter"_v, L"wzFusuma"_v, record({
        {L"name"_k, L"襖びらき"_v},
        {L"en"_k, L"Sliding Doors"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args67) mutable -> V {
            V v_dur = args67[0];
            return v_clamp({(v_dur * V(0.45)), V(0.25), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args68) mutable -> V {
            V v_env = args68[0];
            V v_it = args68[1];
            V v_p = args68[2];
            V v_size = v_it[L"size"_k];
            V v_show = v_oCubic({(v_p / V(0.2))});
            V v_e = v_ioCubic({((v_p - V(0.16)) / V(0.72))});
            V v_fade = (V(1) - v_sstep({V(0.8), V(1), v_p}));
            V v_geo = formula([=](Arguments args69) mutable -> V {
                V v_x = args69[0];
                V v_b = args69[1];
                V v_g = v_uv({v_x, v_b, (v_size * V(0.28))});
                return record({{L"g"_k, v_g}, {L"h"_k, ((v_g[L"L"_k] / V(2)) * v_e)}});
            });
            v_clipLocal({v_it, formula([=](Arguments args70) mutable -> V {
                V v_ctx = args70[0];
                V v_b = args70[1];
                V v_x = args70[2];
                V item71 = v_geo({v_x, v_b});
                V v_g = item71[L"g"_k];
                V v_h = item71[L"h"_k];
                v_rectUV({v_ctx, v_g, (v_g[L"uc"_k] - v_h), (v_g[L"V0"_k] - (v_size * V(2))), (v_g[L"uc"_k] + v_h), (v_g[L"V1"_k] + (v_size * V(2)))});
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args72) mutable -> V {
                V v_env2 = args72[0];
                V v_b = args72[1];
                V v_x = args72[2];
                V v_A = args72[3];
                V item73 = v_geo({v_x, v_b});
                V v_g = item73[L"g"_k];
                V v_h = item73[L"h"_k];
                V v_sc = v_env2[L"sc"_k];
                V v_col = v_colOf({v_x});
                V v_paper = v_paperOf({v_sc});
                V v_acc = v_hotOf({v_env2, v_x});
                V v_a = ((v_A * v_fade) * v_clamp({(v_show * V(1.5))}));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_vh = ((v_g[L"T"_k] / V(2)) * v_show);
                V v_v0 = (v_g[L"vc"_k] - v_vh);
                V v_v1 = (v_g[L"vc"_k] + v_vh);
                V v_lw = v_lineW({v_x});
                V sourceentry74 = list({(-V(1)), V(1)});
                for(V entry74 : sourceentry74.each()){
                    verifyBudget();
                    V v_sd = entry74;
                    V v_uIn = (v_g[L"uc"_k] + (v_sd * v_h));
                    V v_uOut = (V(v_sd < V(0)) ? v_g[L"U0"_k] : v_g[L"U1"_k]);
                    V v_u0 = minimum({v_uIn, v_uOut});
                    V v_u1 = maximum({v_uIn, v_uOut});
                    if(V((v_u1 - v_u0) < V(0.5))){
                        continue;
                    }
                    v_eRect({v_env2, v_g, v_u0, v_v0, v_u1, v_v1, v_paper, v_a});
                    v_eRect({v_env2, v_g, v_u0, v_v0, v_u1, (v_v0 + v_lw), v_col, v_a});
                    v_eRect({v_env2, v_g, v_u0, (v_v1 - v_lw), v_u1, v_v1, v_col, v_a});
                    v_eRect({v_env2, v_g, (V(v_sd < V(0)) ? (v_u1 - v_lw) : v_u0), v_v0, (V(v_sd < V(0)) ? v_u1 : (v_u0 + v_lw)), v_v1, v_col, v_a});
                    V v_um = ((v_u0 + v_u1) / V(2));
                    v_eRect({v_env2, v_g, (v_um - (v_lw * V(0.3))), v_v0, (v_um + (v_lw * V(0.3))), v_v1, v_col, (v_a * V(0.55))});
                    if(V((v_u1 - v_u0) > (v_size * V(0.7)))){
                        V item75 = v_P2({v_g, (v_uIn - ((v_sd * v_size) * V(0.36))), v_g[L"vc"_k]});
                        V v_hx = item75[0u];
                        V v_hy = item75[1u];
                        v_env2.invoke(L"circle"_k, {v_hx, v_hy, ((v_size * V(0.085)) * v_show), V(nullptr), v_acc, (v_lw * V(0.75)), v_a, V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"wzKakejiku"_v, record({
        {L"name"_k, L"掛け軸"_v},
        {L"en"_k, L"Hanging Scroll"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args76) mutable -> V {
            V v_dur = args76[0];
            return v_clamp({(v_dur * V(0.48)), V(0.25), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args77) mutable -> V {
            V v_env = args77[0];
            V v_it = args77[1];
            V v_p = args77[2];
            V v_size = v_it[L"size"_k];
            V v_top = v_oCubic({(v_p / V(0.2))});
            V v_e = v_ioCubic({((v_p - V(0.12)) / V(0.72))});
            V v_fade = (V(1) - v_sstep({V(0.84), V(1), v_p}));
            V v_m = (v_size * V(0.3));
            V v_yOf = formula([=](Arguments args78) mutable -> V {
                V v_b = args78[0];
                return v_lerp({(v_b[L"y0"_k] - v_m), (v_b[L"y1"_k] + v_m), v_e});
            });
            v_clipLocal({v_it, formula([=](Arguments args79) mutable -> V {
                V v_ctx = args79[0];
                V v_b = args79[1];
                if(V(v_e > V(0))){
                    v_ctx.invoke(L"rect"_k, {(v_b[L"x0"_k] - (v_size * V(3))), (v_b[L"y0"_k] - (v_size * V(3))), (v_b[L"w"_k] + (v_size * V(6))), (v_yOf({v_b}) - (v_b[L"y0"_k] - (v_size * V(3))))});
                }
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args80) mutable -> V {
                V v_env2 = args80[0];
                V v_b = args80[1];
                V v_x = args80[2];
                V v_A = args80[3];
                V v_a = (v_A * v_fade);
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_col = v_colOf({v_x});
                V v_acc = v_hotOf({v_env2, v_x});
                V v_cx = v_b[L"cx"_k];
                V v_hw = (((v_b[L"w"_k] / V(2)) + v_m) * v_top);
                V v_y0 = (v_b[L"y0"_k] - v_m);
                V v_y = v_yOf({v_b});
                V v_lw = v_lineW({v_x});
                V v_rod = maximum({V(4), (v_size * V(0.085))});
                v_env2.invoke(L"rect"_k, {(v_cx - v_hw), (v_y0 - v_lw), (v_hw * V(2)), v_lw, v_col, v_a, V(false)});
                v_env2.invoke(L"line"_k, {list({list({(v_cx - ((v_size * V(0.32)) * v_top)), (v_y0 - v_lw)}), list({v_cx, ((v_y0 - v_lw) - ((v_size * V(0.26)) * v_top))}), list({(v_cx + ((v_size * V(0.32)) * v_top)), (v_y0 - v_lw)})}), v_col, (v_lw * V(0.5)), (v_a * V(0.8)), V(false)});
                if(V((v_y - v_y0) > V(1))){
                    v_env2.invoke(L"rect"_k, {(v_cx - v_hw), v_y0, (v_lw * V(0.4)), (v_y - v_y0), v_col, (v_a * V(0.45)), V(false)});
                    v_env2.invoke(L"rect"_k, {((v_cx + v_hw) - (v_lw * V(0.4))), v_y0, (v_lw * V(0.4)), (v_y - v_y0), v_col, (v_a * V(0.45)), V(false)});
                }
                v_env2.invoke(L"rrect"_k, {((v_cx - v_hw) - (v_rod * V(0.4))), (v_y - (v_rod / V(2))), ((v_hw * V(2)) + (v_rod * V(0.8))), v_rod, (v_rod / V(2)), v_col, (v_a * v_clamp({(v_top * V(2))})), V(false)});
                v_env2.invoke(L"rect"_k, {((v_cx - v_hw) - (v_rod * V(1.3))), (v_y - (v_rod * V(0.72))), (v_rod * V(0.9)), (v_rod * V(1.44)), v_acc, (v_a * v_top), V(false)});
                v_env2.invoke(L"rect"_k, {((v_cx + v_hw) + (v_rod * V(0.4))), (v_y - (v_rod * V(0.72))), (v_rod * V(0.9)), (v_rod * V(1.44)), v_acc, (v_a * v_top), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"wzMisu"_v, record({
        {L"name"_k, L"御簾上げ"_v},
        {L"en"_k, L"Blind Lifts"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args81) mutable -> V {
            V v_dur = args81[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V v_it = args82[1];
            V v_p = args82[2];
            V v_size = v_it[L"size"_k];
            V v_show = v_clamp({(v_p / V(0.16))});
            V v_e = v_ioCubic({((v_p - V(0.14)) / V(0.66))});
            V v_fade = (V(1) - v_sstep({V(0.8), V(1), v_p}));
            V v_m = (v_size * V(0.22));
            V v_main = v_isMain({v_it, v_env});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_show));
            V v_geo = formula([=](Arguments args83) mutable -> V {
                V v_b = args83[0];
                V v_y0 = (v_b[L"y0"_k] - v_m);
                V v_y1 = (v_b[L"y1"_k] + v_m);
                V v_N = round(v_clamp({((v_y1 - v_y0) / (v_size * V(0.14))), V(6), V(40)}));
                V v_pitch = ((v_y1 - v_y0) / v_N);
                V v_th = (v_pitch * V(0.5));
                V v_bp = (v_th * V(0.4));
                V v_yb = v_lerp({v_y1, v_y0, v_e});
                V v_ys = list({});
                for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                    verifyBudget();
                    v_ys.invoke(L"push"_k, {minimum({(v_y0 + ((v_i + V(0.5)) * v_pitch)), ((v_yb - (((v_N - V(1)) - v_i) * v_bp)) - (v_th / V(2)))})});
                }
                return record({{L"y0"_k, v_y0}, {L"y1"_k, v_y1}, {L"N"_k, v_N}, {L"th"_k, v_th}, {L"yb"_k, v_yb}, {L"ys"_k, v_ys}});
            });
            v_clipLocal({v_it, formula([=](Arguments args84) mutable -> V {
                V v_ctx = args84[0];
                V v_b = args84[1];
                V v_G = v_geo({v_b});
                V v_xa = (v_b[L"x0"_k] - (v_size * V(3)));
                V v_w = (v_b[L"w"_k] + (v_size * V(6)));
                v_ctx.invoke(L"rect"_k, {v_xa, v_G[L"yb"_k], v_w, ((v_G[L"y1"_k] + (v_size * V(3))) - v_G[L"yb"_k])});
                for(V v_i = V(0); V(v_i < (v_G[L"N"_k] - V(1))); (v_i++)){
                    verifyBudget();
                    V v_a0 = (v_G[L"ys"_k][v_i] + (v_G[L"th"_k] / V(2)));
                    V v_a1 = (v_G[L"ys"_k][(v_i + V(1))] - (v_G[L"th"_k] / V(2)));
                    if(V((v_a1 - v_a0) > V(0.3))){
                        v_ctx.invoke(L"rect"_k, {v_xa, v_a0, v_w, (v_a1 - v_a0)});
                    }
                }
                V v_t0 = (v_G[L"ys"_k][V(0)] - (v_G[L"th"_k] / V(2)));
                if(V(v_t0 > (v_G[L"y0"_k] - (v_size * V(3))))){
                    v_ctx.invoke(L"rect"_k, {v_xa, (v_G[L"y0"_k] - (v_size * V(3))), v_w, (v_t0 - (v_G[L"y0"_k] - (v_size * V(3))))});
                }
                return {};
            })});
            if(V(!v_main)){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args85) mutable -> V {
                V v_env2 = args85[0];
                V v_b = args85[1];
                V v_x = args85[2];
                V v_A = args85[3];
                V v_a = (v_A * v_fade);
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_G = v_geo({v_b});
                V v_sc = v_env2[L"sc"_k];
                V v_col = v_colOf({v_x});
                V v_slat = v_quietOf({v_sc, v_col});
                V v_acc = v_hotOf({v_env2, v_x});
                V v_x0 = (v_b[L"x0"_k] - v_m);
                V v_w = (v_b[L"w"_k] + (v_m * V(2)));
                for(V v_i = V(0); V(v_i < v_G[L"N"_k]); (v_i++)){
                    verifyBudget();
                    v_env2.invoke(L"rect"_k, {v_x0, (v_G[L"ys"_k][v_i] - (v_G[L"th"_k] / V(2))), v_w, v_G[L"th"_k], v_slat, (v_a * V(0.9)), V(false)});
                }
                V v_top = (v_G[L"ys"_k][V(0)] - v_G[L"th"_k]);
                V v_cw = maximum({V(2), (v_size * V(0.035))});
                V sourceentry86 = (V(v_w > (v_size * V(2.4))) ? list({V(0.2), V(0.8)}) : list({V(0.5)}));
                for(V entry86 : sourceentry86.each()){
                    verifyBudget();
                    V v_f = entry86;
                    V v_cx = (v_x0 + (v_w * v_f));
                    v_env2.invoke(L"rect"_k, {(v_cx - (v_cw / V(2))), v_top, v_cw, (v_G[L"yb"_k] - v_top), v_acc, v_a, V(false)});
                    v_env2.invoke(L"rect"_k, {(v_cx - (v_cw * V(1.4))), v_G[L"yb"_k], (v_cw * V(2.8)), (v_size * V(0.14)), v_acc, v_a, V(false)});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"wzHanko"_v, record({
        {L"name"_k, L"判子"_v},
        {L"en"_k, L"Seal Press"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"pop"_v},
        {L"inDur"_k, formula([=](Arguments args87) mutable -> V {
            V v_dur = args87[0];
            return v_clamp({(v_dur * V(0.45)), V(0.25), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args88) mutable -> V {
            V v_env = args88[0];
            V v_it = args88[1];
            V v_p = args88[2];
            V v_size = v_it[L"size"_k];
            V v_sc = v_env[L"sc"_k];
            V v_main = v_isMain({v_it, v_env});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_tI = V(0.26);
            V v_dir = v_dirOf({v_env, V(11)});
            V v_down = v_E[L"inQuad"_k]({v_clamp({(v_p / v_tI)})});
            V v_t = v_clamp({((v_p - v_tI) / (V(1) - v_tI))});
            V v_own = v_colOf({v_it});
            v_scaleAbout({v_it, (V(v_p < v_tI) ? v_lerp({V(1.2), V(1), v_down}) : (V(1) - ((V(0.035) * V(std::exp((((-v_t) * V(10))).number()))) * (V(1) - v_t)))), v_box({v_it})});
            v_rotAbout({v_it, ((v_dir * (-V(5))) * (V(1) - v_down)), v_box({v_it})});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p / V(0.1))})));
            if(V(!v_main)){
                return V{};
            }
            V v_seal = v_sealOf({v_sc, v_own});
            V v_knock = (V(v_ctr({v_sc[L"bg"_k], v_seal}) >= V(1.6)) ? v_sc[L"bg"_k] : (v_isDark({v_seal}) ? L"#ffffff"_v : L"#000000"_v));
            V v_lift = v_sstep({V(0.4), V(0.96), v_p});
            if(v_isHex({v_it[L"color"_k]})){
                (v_it.at(L"color"_k) = root[L"mix"_k]({v_knock, v_own, v_sstep({V(0.45), V(0.85), v_p})}));
            }
            v_preLocal({v_it, formula([=](Arguments args89) mutable -> V {
                V v_env2 = args89[0];
                V v_b = args89[1];
                V v_x = args89[2];
                V v_A = args89[3];
                V v_m = (v_size * V(0.2));
                V v_x0 = (v_b[L"x0"_k] - v_m);
                V v_y0 = (v_b[L"y0"_k] - v_m);
                V v_w = (v_b[L"w"_k] + (v_m * V(2)));
                V v_h = (v_b[L"h"_k] + (v_m * V(2)));
                V v_cols = round(v_clamp({(v_w / (v_size * V(0.4))), V(2), V(16)}));
                V v_rows = round(v_clamp({(v_h / (v_size * V(0.4))), V(2), V(7)}));
                V v_cw = (v_w / v_cols);
                V v_chh = (v_h / v_rows);
                for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                    verifyBudget();
                    for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                        verifyBudget();
                        V v_r1 = root[L"r"_k]({v_seed, v_i, v_j, V(201)});
                        V v_a = ((V(0.84) + (V(0.16) * root[L"r"_k]({v_seed, v_i, v_j, V(202)}))) * (V(1) - v_sstep({(v_r1 * V(0.68)), ((v_r1 * V(0.68)) + V(0.3)), v_lift})));
                        if(V(v_a <= V(0.01))){
                            continue;
                        }
                        V v_ex = (v_size * V(0.045));
                        V v_ix0 = (V(v_i == V(0)) ? (root[L"r"_k]({v_seed, v_j, V(203)}) * v_ex) : V(0));
                        V v_ix1 = (V(v_i == (v_cols - V(1))) ? (root[L"r"_k]({v_seed, v_j, V(204)}) * v_ex) : V(0));
                        V v_iy0 = (V(v_j == V(0)) ? (root[L"r"_k]({v_seed, v_i, V(205)}) * v_ex) : V(0));
                        V v_iy1 = (V(v_j == (v_rows - V(1))) ? (root[L"r"_k]({v_seed, v_i, V(206)}) * v_ex) : V(0));
                        v_env2.invoke(L"rect"_k, {((v_x0 + (v_i * v_cw)) + v_ix0), ((v_y0 + (v_j * v_chh)) + v_iy0), (((v_cw - v_ix0) - v_ix1) + V(0.6)), (((v_chh - v_iy0) - v_iy1) + V(0.6)), v_seal, (v_A * v_a), V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"wzChochin"_v, record({
        {L"name"_k, L"提灯ともし"_v},
        {L"en"_k, L"Lanterns Light"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"flicker"_v},
        {L"inDur"_k, formula([=](Arguments args90) mutable -> V {
            V v_dur = args90[0];
            V v_n = args90[1];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args91) mutable -> V {
            V v_env = args91[0];
            V v_it = args91[1];
            V v_p = args91[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_own = v_colOf({v_it});
            V v_warm = v_hotOf({v_env, v_it});
            V v_step = v_env[L"step"_k];
            V v_hex = v_isHex({v_it[L"color"_k]});
            V v_qf = formula([=](Arguments args92) mutable -> V {
                V v_i = args92[0];
                V v_n = args92[1];
                return v_stg({v_p, (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : V(0)), V(0.6)});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args93) mutable -> V {
                V v_i = args93[0];
                V v_g = args93[1];
                V v_n = args93[2];
                V v_q = v_qf({v_i, v_n});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_fl = (V(v_q < V(0.45)) ? (V(0.55) + (V(0.45) * root[L"r"_k]({v_seed, v_i, v_step, V(211)}))) : V(1));
                V v_o = record({{L"a"_k, (v_clamp({(v_q * V(3.5))}) * v_fl)}});
                if(v_hex){
                    (v_o.at(L"color"_k) = root[L"mix"_k]({v_warm, v_own, v_sstep({V(0.45), V(1), v_q})}));
                }
                return v_o;
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_preLocal({v_it, formula([=](Arguments args94) mutable -> V {
                V v_env2 = args94[0];
                V v_b = args94[1];
                V v_x = args94[2];
                V v_A = args94[3];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_ctx = v_env2[L"ctx"_k];
                V v_lay = root[L"layoutText"_k]({v_x});
                V v_n = v_lay[L"N"_k];
                V v_lw = maximum({V(1.5), (v_size * V(0.018))});
                V sourceentry95 = v_lay;
                for(V entry95 : sourceentry95.each()){
                    verifyBudget();
                    V v_g = entry95;
                    if(v_isSp({v_g[L"ch"_k]})){
                        continue;
                    }
                    V v_q = v_qf({v_g[L"i"_k], v_n});
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                        continue;
                    }
                    V v_L = (v_clamp({(v_q * V(4))}) * (V(1) - v_sstep({V(0.5), V(1), v_q})));
                    if(V(v_L <= V(0.01))){
                        continue;
                    }
                    V item96 = v_gp({v_g, v_x});
                    V v_gx = item96[0u];
                    V v_gy = item96[1u];
                    V v_rx = (maximum({(v_g[L"w"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k])), (v_size * V(0.6))}) * V(0.6));
                    V v_ry = (maximum({(v_g[L"h"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k])), (v_size * V(0.6))}) * V(0.7));
                    V v_cap = (v_size * V(0.07));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"ellipse"_k, {v_gx, v_gy, v_rx, v_ry, V(0), V(0), v_TAU});
                    (v_ctx.at(L"globalAlpha"_k) = ((v_A * v_L) * V(0.2)));
                    (v_ctx.at(L"fillStyle"_k) = v_warm);
                    v_ctx.invoke(L"fill"_k);
                    (v_ctx.at(L"globalAlpha"_k) = ((v_A * v_L) * V(0.9)));
                    (v_ctx.at(L"strokeStyle"_k) = v_warm);
                    (v_ctx.at(L"lineWidth"_k) = v_lw);
                    v_ctx.invoke(L"stroke"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    V sourceentry97 = list({(-V(0.5)), V(0), V(0.5)});
                    for(V entry97 : sourceentry97.each()){
                        verifyBudget();
                        V v_k = entry97;
                        V v_hw = (v_rx * V(std::sqrt(((V(1) - (v_k * v_k))).number())));
                        v_ctx.invoke(L"moveTo"_k, {(v_gx - v_hw), (v_gy + (v_k * v_ry))});
                        v_ctx.invoke(L"lineTo"_k, {(v_gx + v_hw), (v_gy + (v_k * v_ry))});
                    }
                    (v_ctx.at(L"globalAlpha"_k) = ((v_A * v_L) * V(0.45)));
                    v_ctx.invoke(L"stroke"_k);
                    (v_ctx.at(L"globalAlpha"_k) = ((v_A * v_L) * V(0.9)));
                    (v_ctx.at(L"fillStyle"_k) = v_warm);
                    v_ctx.invoke(L"fillRect"_k, {(v_gx - (v_rx * V(0.42))), ((v_gy - v_ry) - v_cap), (v_rx * V(0.84)), v_cap});
                    v_ctx.invoke(L"fillRect"_k, {(v_gx - (v_rx * V(0.42))), (v_gy + v_ry), (v_rx * V(0.84)), v_cap});
                }
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"wzKamifubuki"_v, record({
        {L"name"_k, L"紙吹雪"_v},
        {L"en"_k, L"Paper Confetti"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drop"_v},
        {L"inDur"_k, formula([=](Arguments args98) mutable -> V {
            V v_dur = args98[0];
            return v_clamp({(v_dur * V(0.55)), V(0.35), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args99) mutable -> V {
            V v_env = args99[0];
            V v_it = args99[1];
            V v_p = args99[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sc = v_env[L"sc"_k];
            V v_qf = formula([=](Arguments args100) mutable -> V {
                V v_i = args100[0];
                return v_stg({v_p, root[L"r"_k]({v_seed, v_i, V(221)}), V(0.36)});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args101) mutable -> V {
                V v_i = args101[0];
                V v_q = v_qf({v_i});
                if(V(v_q <= V(0.5))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                return record({{L"a"_k, v_sstep({V(0.5), V(0.85), v_q})}, {L"s"_k, v_lerp({V(0.82), V(1), v_oCubic({((v_q - V(0.5)) / V(0.5))})})}});
            })});
            if(V(!v_solid({v_it}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args102) mutable -> V {
                V v_env2 = args102[0];
                V v_b = args102[1];
                V v_x = args102[2];
                V v_A = args102[3];
                V v_lay = root[L"layoutText"_k]({v_x});
                V v_n = maximum({V(1), v_lay[L"N"_k]});
                V v_K = round(v_clamp({(V(90) / v_n), V(2), V(5)}));
                V v_cols = list({v_hotOf({v_env2, v_x}), ([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[L"accent2"_k]), v_colOf({v_x}), v_quietOf({v_sc, v_colOf({v_x})})});
                V sourceentry103 = v_lay;
                for(V entry103 : sourceentry103.each()){
                    verifyBudget();
                    V v_g = entry103;
                    if(v_isSp({v_g[L"ch"_k]})){
                        continue;
                    }
                    V v_q = v_qf({v_g[L"i"_k]});
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                        continue;
                    }
                    V item104 = v_gp({v_g, v_x});
                    V v_gx = item104[0u];
                    V v_gy = item104[1u];
                    V v_out = (V(1) - v_sstep({V(0.68), V(1), v_q}));
                    for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                        verifyBudget();
                        V v_r1 = root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(222)});
                        V v_tf = v_clamp({((v_q / V(0.62)) * (V(0.78) + (V(0.22) * v_r1)))});
                        V v_ef = (V(1) - V(std::pow(((V(1) - v_tf)).number(), (V(1.5)).number())));
                        V v_ph = (root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(223)}) * v_TAU);
                        V v_tx = (v_gx + (((root[L"rs"_k]({v_seed, v_g[L"i"_k], v_k, V(224)}) * v_g[L"w"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k])) * V(0.32)));
                        V v_ty = (v_gy + (((root[L"rs"_k]({v_seed, v_g[L"i"_k], v_k, V(225)}) * v_g[L"h"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k])) * V(0.32)));
                        V v_px = ((v_tx + ((((V(1) - v_ef) * root[L"rs"_k]({v_seed, v_g[L"i"_k], v_k, V(226)})) * v_size) * V(1.5))) + (((V(std::sin((((v_tf * V(9)) + v_ph)).number())) * v_size) * V(0.24)) * (V(1) - v_tf)));
                        V v_py = (v_ty - (((V(1) - v_ef) * v_size) * (V(1.5) + (V(1.7) * root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(227)})))));
                        V v_a = ((v_A * v_clamp({(v_tf * V(5))})) * v_out);
                        if(V(v_a <= V(0.01))){
                            continue;
                        }
                        V v_rot = (v_ph + (v_tf * V(8)));
                        V v_fl = V(std::cos((((v_tf * V(11)) + v_ph)).number()));
                        V v_hw = ((v_size * V(0.075)) * (V(0.25) + (V(0.75) * V(std::abs((v_fl).number())))));
                        V v_hh = (v_size * V(0.048));
                        V v_c = V(std::cos((v_rot).number()));
                        V v_s = V(std::sin((v_rot).number()));
                        v_env2.invoke(L"poly"_k, {list({list({(-v_hw), (-v_hh)}), list({v_hw, (-v_hh)}), list({v_hw, v_hh}), list({(-v_hw), v_hh})}).invoke(L"map"_k, {formula([&](Arguments args105) mutable -> V {
                            V item106 = args105[0];
                            V v_u = item106[0u];
                            V v_v = item106[1u];
                            return list({((v_px + (v_u * v_c)) - (v_v * v_s)), ((v_py + (v_u * v_s)) + (v_v * v_c))});
                        })}), v_cols[((v_g[L"i"_k] + v_k) % V(4))], v_a, V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"wzHanabi"_v, record({
        {L"name"_k, L"打ち上げ花火"_v},
        {L"en"_k, L"Fireworks"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"pop"_v},
        {L"minDur"_k, V(0.7)},
        {L"inDur"_k, formula([=](Arguments args107) mutable -> V {
            V v_dur = args107[0];
            return v_clamp({(v_dur * V(0.55)), V(0.4), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_it = args108[1];
            V v_p = args108[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sc = v_env[L"sc"_k];
            V v_tB = V(0.32);
            V v_qf = formula([=](Arguments args109) mutable -> V {
                V v_i = args109[0];
                V v_n = args109[1];
                return v_stg({v_p, (((V(v_n > V(1)) ? (v_i / (v_n - V(1))) : V(0)) * V(0.65)) + (root[L"r"_k]({v_seed, v_i, V(231)}) * V(0.35))), V(0.42)});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args110) mutable -> V {
                V v_i = args110[0];
                V v_g = args110[1];
                V v_n = args110[2];
                V v_q = v_qf({v_i, v_n});
                if(V(v_q <= v_tB)){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_u = ((v_q - v_tB) / (V(1) - v_tB));
                return record({{L"s"_k, v_lerp({V(0.3), V(1), v_oBack({(v_u / V(0.6)), V(1.9)})})}, {L"a"_k, v_clamp({(v_u * V(4))})}});
            })});
            if(V(!v_solid({v_it}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args111) mutable -> V {
                V v_env2 = args111[0];
                V v_b = args111[1];
                V v_x = args111[2];
                V v_A = args111[3];
                V v_lay = root[L"layoutText"_k]({v_x});
                V v_n = v_lay[L"N"_k];
                V v_R = (V(v_n > V(12)) ? V(8) : V(12));
                V v_c1 = v_hotOf({v_env2, v_x});
                V v_c2 = v_firstOK({list({v_sc[L"accent2"_k]}), formula([=](Arguments args112) mutable -> V {
                    V v_c = args112[0];
                    return V(v_c != v_c1);
                }), v_colOf({v_x})});
                V sourceentry113 = v_lay;
                for(V entry113 : sourceentry113.each()){
                    verifyBudget();
                    V v_g = entry113;
                    if(v_isSp({v_g[L"ch"_k]})){
                        continue;
                    }
                    V v_q = v_qf({v_g[L"i"_k], v_n});
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                        continue;
                    }
                    V item114 = v_gp({v_g, v_x});
                    V v_gx = item114[0u];
                    V v_gy = item114[1u];
                    V v_col = ((v_g[L"i"_k] % V(2)) ? v_c2 : v_c1);
                    if(V(v_q < v_tB)){
                        V v_t = (v_q / v_tB);
                        V v_e = v_oCubic({v_t});
                        V v_y = (v_gy + ((v_size * V(1.5)) * (V(1) - v_e)));
                        V v_a = (v_A * v_clamp({(v_t * V(6))}));
                        v_env2.invoke(L"line"_k, {list({list({v_gx, v_y}), list({v_gx, ((v_y + ((v_size * V(0.4)) * (V(1) - v_t))) + V(2))})}), v_col, maximum({V(1.5), (v_size * V(0.022))}), (v_a * V(0.8)), V(false)});
                        v_env2.invoke(L"circle"_k, {v_gx, v_y, (v_size * V(0.035)), v_col, V(nullptr), V(1), v_a, V(false)});
                    }else{
                        V v_u = ((v_q - v_tB) / (V(1) - v_tB));
                        V v_a = (v_A * (V(1) - v_sstep({V(0.4), V(1), v_u})));
                        if(V(v_a <= V(0.01))){
                            continue;
                        }
                        V v_r0 = (v_size * (V(0.2) + (V(0.72) * v_E[L"outExpo"_k]({v_u}))));
                        V v_len = (((v_size * V(0.24)) * (V(1) - v_u)) + V(1));
                        V v_droop = (((v_size * V(0.16)) * v_u) * v_u);
                        V v_o = (root[L"r"_k]({v_seed, v_g[L"i"_k], V(232)}) * v_TAU);
                        for(V v_k = V(0); V(v_k < v_R); (v_k++)){
                            verifyBudget();
                            V v_an = (v_o + ((v_k / v_R) * v_TAU));
                            V v_c = V(std::cos((v_an).number()));
                            V v_s = V(std::sin((v_an).number()));
                            V v_rr = (v_r0 * ((v_k % V(2)) ? V(0.72) : V(1)));
                            v_env2.invoke(L"line"_k, {list({list({(v_gx + (v_c * v_rr)), ((v_gy + (v_s * v_rr)) + v_droop)}), list({(v_gx + (v_c * (v_rr + v_len))), ((v_gy + (v_s * (v_rr + v_len))) + v_droop)})}), ((v_k % V(2)) ? v_c2 : v_c1), maximum({V(1.5), (v_size * V(0.024))}), v_a, V(false)});
                        }
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"wzOrigami"_v, record({
        {L"name"_k, L"折り紙ひらき"_v},
        {L"en"_k, L"Origami Unfold"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"slice"_v},
        {L"inDur"_k, formula([=](Arguments args115) mutable -> V {
            V v_dur = args115[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args116) mutable -> V {
            V v_env = args116[0];
            V v_it = args116[1];
            V v_p = args116[2];
            V v_size = v_it[L"size"_k];
            V v_sc = v_env[L"sc"_k];
            V v_F = V(0.78);
            V v_qf = formula([=](Arguments args117) mutable -> V {
                V v_i = args117[0];
                V v_n = args117[1];
                return v_stg({v_p, (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : V(0)), V(0.5)});
            });
            V v_st = formula([=](Arguments args118) mutable -> V {
                V v_q = args118[0];
                return record({{L"s"_k, v_lerp({V(0.4), V(1), v_oBack({(v_q / V(0.2)), V(1.6)})})}, {L"x1"_k, v_ioCubic({((v_q - V(0.2)) / V(0.38))})}, {L"y1"_k, v_ioCubic({((v_q - V(0.58)) / V(0.42))})}});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args119) mutable -> V {
                V v_i = args119[0];
                V v_g = args119[1];
                V v_n = args119[2];
                V v_q = v_qf({v_i, v_n});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_S = v_st({v_q});
                return record({{L"s"_k, v_S[L"s"_k]}, {L"a"_k, v_clamp({(v_q * V(8))})}, {L"clipX"_k, list({(-v_F), (v_F * v_S[L"x1"_k])})}, {L"clipY"_k, list({(-v_F), (v_F * v_S[L"y1"_k])})}});
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            V v_papers = list({v_hotOf({v_env, v_it}), v_firstOK({list({v_sc[L"accent2"_k]}), formula([=](Arguments ) mutable -> V {
                return V(true);
            }), v_sc[L"accent"_k]}), v_quietOf({v_sc, v_colOf({v_it})})});
            v_preLocal({v_it, formula([=](Arguments args121) mutable -> V {
                V v_env2 = args121[0];
                V v_b = args121[1];
                V v_x = args121[2];
                V v_A = args121[3];
                V v_lay = root[L"layoutText"_k]({v_x});
                V v_n = v_lay[L"N"_k];
                V v_col = v_colOf({v_x});
                V v_lw = maximum({V(1), (v_size * V(0.012))});
                V sourceentry122 = v_lay;
                for(V entry122 : sourceentry122.each()){
                    verifyBudget();
                    V v_g = entry122;
                    if(v_isSp({v_g[L"ch"_k]})){
                        continue;
                    }
                    V v_q = v_qf({v_g[L"i"_k], v_n});
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                        continue;
                    }
                    V v_S = v_st({v_q});
                    V item123 = v_gp({v_g, v_x});
                    V v_gx = item123[0u];
                    V v_gy = item123[1u];
                    V v_hs = ((maximum({(v_g[L"w"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k])), (v_g[L"h"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k]))}) * V(0.56)) * v_S[L"s"_k]);
                    V v_a = ((v_A * v_clamp({(v_q * V(8))})) * (V(1) - v_sstep({V(0.8), V(1), v_q})));
                    if(V(v_a <= V(0.01))){
                        continue;
                    }
                    V v_X1 = (v_hs * v_S[L"x1"_k]);
                    V v_Y1 = (v_hs * v_S[L"y1"_k]);
                    V v_pc = v_papers[(v_g[L"i"_k] % V(3))];
                    v_env2.invoke(L"rect"_k, {(v_gx - v_hs), (v_gy - v_hs), (v_hs + v_X1), (v_hs + v_Y1), v_pc, (v_a * V(0.3)), V(false)});
                    if(([&](V t)->V{return bool(t) ? V(v_S[L"x1"_k] < V(1)) : t;})(V(v_S[L"x1"_k] > V(0)))){
                        v_env2.invoke(L"rect"_k, {v_gx, (v_gy - v_hs), v_X1, v_hs, v_col, ((v_a * V(0.22)) * (V(1) - v_S[L"x1"_k])), V(false)});
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_S[L"y1"_k] < V(1)) : t;})(V(v_S[L"y1"_k] > V(0)))){
                        v_env2.invoke(L"rect"_k, {(v_gx - v_hs), v_gy, (v_hs * V(2)), v_Y1, v_col, ((v_a * V(0.22)) * (V(1) - v_S[L"y1"_k])), V(false)});
                    }
                    if(V(v_S[L"x1"_k] > V(0))){
                        v_env2.invoke(L"rect"_k, {(v_gx - (v_lw / V(2))), (v_gy - v_hs), v_lw, (v_hs + v_Y1), v_col, (v_a * V(0.5)), V(false)});
                    }
                    if(V(v_S[L"y1"_k] > V(0))){
                        v_env2.invoke(L"rect"_k, {(v_gx - v_hs), (v_gy - (v_lw / V(2))), (v_hs + v_X1), v_lw, v_col, (v_a * V(0.5)), V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"wzSeigaiha"_v, record({
        {L"name"_k, L"青海波"_v},
        {L"en"_k, L"Wave Scales"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args124) mutable -> V {
            V v_dur = args124[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args125) mutable -> V {
            V v_env = args125[0];
            V v_it = args125[1];
            V v_p = args125[2];
            V v_size = v_it[L"size"_k];
            V v_each = formula([=](Arguments args126) mutable -> V {
                V v_b = args126[0];
                V v_fn = args126[1];
                V v_m = (v_size * V(0.25));
                V v_x0 = (v_b[L"x0"_k] - v_m);
                V v_x1 = (v_b[L"x1"_k] + v_m);
                V v_y0 = (v_b[L"y0"_k] - v_m);
                V v_y1 = (v_b[L"y1"_k] + v_m);
                V v_r = maximum({(v_size * V(0.36)), V(std::sqrt(((((v_x1 - v_x0) * (v_y1 - v_y0)) / V(140))).number()))});
                V v_dx = (v_r * V(1.5));
                V v_dy = (v_r * V(0.62));
                V v_rows = (V(std::ceil((((v_y1 - v_y0) / v_dy)).number())) + V(2));
                V v_cols = (V(std::ceil((((v_x1 - v_x0) / v_dx)).number())) + V(2));
                for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                    verifyBudget();
                    for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                        verifyBudget();
                        V v_q = v_stg({v_p, (((v_j / maximum({V(1), (v_rows - V(1))})) * V(0.75)) + ((v_i / maximum({V(1), (v_cols - V(1))})) * V(0.25))), V(0.62)});
                        if(V(v_q > V(0))){
                            v_fn({(v_x0 + (((v_i - V(0.5)) + ((v_j % V(2)) ? V(0.5) : V(0))) * v_dx)), ((v_y1 + (v_r * V(0.4))) - (v_j * v_dy)), ((v_r * V(1.32)) * v_oCubic({v_q})), v_q});
                        }
                    }
                }
                return {};
            });
            v_clipLocal({v_it, formula([=](Arguments args127) mutable -> V {
                V v_ctx = args127[0];
                V v_b = args127[1];
                return v_each({v_b, formula([=](Arguments args128) mutable -> V {
                    V v_cx = args128[0];
                    V v_cy = args128[1];
                    V v_R = args128[2];
                    v_ctx.invoke(L"moveTo"_k, {(v_cx + v_R), v_cy});
                    v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, V(0), v_TAU});
                    return {};
                })});
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args129) mutable -> V {
                V v_env2 = args129[0];
                V v_b = args129[1];
                V v_x = args129[2];
                V v_A = args129[3];
                V v_col = v_hotOf({v_env2, v_x});
                V v_lw = maximum({V(1.5), (v_size * V(0.022))});
                v_each({v_b, formula([=](Arguments args130) mutable -> V {
                    V v_cx = args130[0];
                    V v_cy = args130[1];
                    V v_R = args130[2];
                    V v_q = args130[3];
                    if(V(v_q >= V(1))){
                        return V{};
                    }
                    V v_a = ((v_A * (V(1) - v_q)) * V(0.9));
                    v_env2.invoke(L"arc"_k, {v_cx, v_cy, v_R, V(180), V(360), v_col, v_lw, v_a, V(false)});
                    v_env2.invoke(L"arc"_k, {v_cx, v_cy, (v_R * V(0.62)), V(180), V(360), v_col, (v_lw * V(0.7)), (v_a * V(0.7)), V(false)});
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"wzShojiKage"_v, record({
        {L"name"_k, L"障子の影"_v},
        {L"en"_k, L"Shoji Silhouette"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args131) mutable -> V {
            V v_dur = args131[0];
            return v_clamp({(v_dur * V(0.48)), V(0.45), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args132) mutable -> V {
            V v_env = args132[0];
            V v_it = args132[1];
            V v_p = args132[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(21)});
            V v_main = v_isMain({v_it, v_env});
            V v_e = v_ioCubic({(v_p / (v_main ? V(0.5) : V(0.92)))});
            V v_sil = (V(1) - v_sstep({V(0.42), V(0.8), v_p}));
            V v_pa = (V(1) - v_sstep({V(0.74), V(1), v_p}));
            V v_A0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_edge = formula([=](Arguments args133) mutable -> V {
                V v_g = args133[0];
                return (V(v_dir > V(0)) ? v_lerp({v_g[L"U0"_k], v_g[L"U1"_k], v_e}) : v_lerp({v_g[L"U1"_k], v_g[L"U0"_k], v_e}));
            });
            if(V(v_e >= V(1))){
                (v_it.at(L"alpha"_k) = V(0));
            }else{
                v_clipLocal({v_it, formula([=](Arguments args134) mutable -> V {
                    V v_ctx = args134[0];
                    V v_b = args134[1];
                    V v_x = args134[2];
                    V v_g = v_uv({v_x, v_b, (v_size * V(0.25))});
                    V v_eu = v_edge({v_g});
                    if(V(v_dir > V(0))){
                        v_rectUV({v_ctx, v_g, v_eu, (v_g[L"V0"_k] - v_BIG), (v_g[L"U1"_k] + v_BIG), (v_g[L"V1"_k] + v_BIG)});
                    }else{
                        v_rectUV({v_ctx, v_g, (v_g[L"U0"_k] - v_BIG), (v_g[L"V0"_k] - v_BIG), v_eu, (v_g[L"V1"_k] + v_BIG)});
                    }
                    return {};
                })});
            }
            if(V(!v_main)){
                return V{};
            }
            v_addPost({v_it, formula([=](Arguments args135) mutable -> V {
                V v_env2 = args135[0];
                V v_x = args135[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_pa <= V(0.01));})(V(v_env2[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_ctx = v_env2[L"ctx"_k];
                V v_b = v_box({v_x});
                V v_g = v_uv({v_x, v_b, (v_size * V(0.25))});
                V v_eu = v_edge({v_g});
                V v_c0 = (V(v_dir > V(0)) ? v_g[L"U0"_k] : v_eu);
                V v_c1 = (V(v_dir > V(0)) ? v_eu : v_g[L"U1"_k]);
                if(V((v_c1 - v_c0) < V(0.5))){
                    return V{};
                }
                V v_sc = v_env2[L"sc"_k];
                V v_col = v_colOf({v_x});
                V v_paper = v_paperOf({v_sc});
                V v_lw = maximum({V(1.5), (v_size * V(0.02))});
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, v_x});
                v_eRect({v_env2, v_g, v_c0, v_g[L"V0"_k], v_c1, v_g[L"V1"_k], v_paper, ((v_A0 * v_pa) * V(0.97))});
                v_ctx.invoke(L"restore"_k);
                if(V(v_sil > V(0.01))){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"save"_k);
                    v_toLocal({v_ctx, v_x});
                    v_rectUV({v_ctx, v_g, v_c0, v_g[L"V0"_k], v_c1, v_g[L"V1"_k]});
                    v_ctx.invoke(L"restore"_k);
                    v_ctx.invoke(L"clip"_k);
                    v_copyDraw({v_env2, v_x, record({{L"color"_k, root[L"mix"_k]({v_paper, (v_isDark({v_sc[L"bg"_k]}) ? L"#000000"_v : v_col), V(0.6)})}, {L"alpha"_k, (((v_A0 * v_sil) * v_pa) * V(0.75))}, {L"blur"_k, (v_env2[L"allowFilter"_k] ? (v_size * V(0.03)) : V(0))}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"stroke"_k, V(0)}})});
                    v_ctx.invoke(L"restore"_k);
                }
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, v_x});
                V v_a = ((v_A0 * v_pa) * V(0.85));
                V v_nv = maximum({V(2), round((v_g[L"T"_k] / (v_size * V(0.5))))});
                V v_cu = (v_size * V(0.78));
                for(V v_k = V(1); V(v_k < v_nv); (v_k++)){
                    verifyBudget();
                    V v_v = (v_g[L"V0"_k] + ((v_g[L"T"_k] * v_k) / v_nv));
                    v_eRect({v_env2, v_g, v_c0, (v_v - (v_lw * V(0.35))), v_c1, (v_v + (v_lw * V(0.35))), v_col, (v_a * V(0.7))});
                }
                for(V v_j = V(1); V(v_j < V(60)); (v_j++)){
                    verifyBudget();
                    V v_u = (v_eu - ((v_dir * v_j) * v_cu));
                    if(([&](V t)->V{return bool(t) ? t : V(v_u >= v_c1);})(V(v_u <= v_c0))){
                        break;
                    }
                    v_eRect({v_env2, v_g, (v_u - (v_lw * V(0.35))), v_g[L"V0"_k], (v_u + (v_lw * V(0.35))), v_g[L"V1"_k], v_col, (v_a * V(0.7))});
                }
                v_eRect({v_env2, v_g, v_c0, v_g[L"V0"_k], v_c1, (v_g[L"V0"_k] + v_lw), v_col, v_a});
                v_eRect({v_env2, v_g, v_c0, (v_g[L"V1"_k] - v_lw), v_c1, v_g[L"V1"_k], v_col, v_a});
                v_eRect({v_env2, v_g, maximum({v_c0, minimum({(v_c1 - (v_lw * V(1.6))), (V(v_dir > V(0)) ? (v_eu - (v_lw * V(1.6))) : v_eu)})}), v_g[L"V0"_k], minimum({v_c1, (V(v_dir > V(0)) ? v_eu : (v_eu + (v_lw * V(1.6))))}), v_g[L"V1"_k], v_col, v_a});
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"wzSumiNijimi"_v, record({
        {L"name"_k, L"墨にじみ"_v},
        {L"en"_k, L"Ink Bleeds Away"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"blur"_v},
        {L"outDur"_k, formula([=](Arguments args136) mutable -> V {
            V v_dur = args136[0];
            return v_clamp({(v_dur * V(0.48)), V(0.4), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args137) mutable -> V {
            V v_env = args137[0];
            V v_it = args137[1];
            V v_p = args137[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_col = v_colOf({v_it});
            V v_idx = v_seqOf({v_env, v_it});
            V v_qf = formula([=](Arguments args138) mutable -> V {
                V v_i = args138[0];
                return v_stg({v_p, root[L"r"_k]({v_seed, v_idx({v_i}), V(31)}), V(0.45)});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args139) mutable -> V {
                V v_i = args139[0];
                V v_q = v_qf({v_i});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                return record({{L"a"_k, (V(1) - v_sstep({V(0.05), V(0.5), v_q}))}, {L"s"_k, (V(1) + (V(0.12) * v_q))}});
            })});
            if(V(!v_solid({v_it}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args140) mutable -> V {
                V v_env2 = args140[0];
                V v_b = args140[1];
                V v_x = args140[2];
                V v_A = args140[3];
                V v_lay = root[L"layoutText"_k]({v_x});
                V sourceentry141 = v_lay;
                for(V entry141 : sourceentry141.each()){
                    verifyBudget();
                    V v_g = entry141;
                    if(v_isSp({v_g[L"ch"_k]})){
                        continue;
                    }
                    V v_q = v_qf({v_g[L"i"_k]});
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                        continue;
                    }
                    V item142 = v_gp({v_g, v_x});
                    V v_gx = item142[0u];
                    V v_gy = item142[1u];
                    V v_R = (maximum({(v_g[L"w"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k])), (v_g[L"h"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k]))}) * v_lerp({V(0.2), V(0.72), v_oCubic({v_q})}));
                    V v_a = (((v_A * minimum({V(1), (v_q * V(3.2))})) * V(std::pow(((V(1) - v_q)).number(), (V(1.3)).number()))) * V(0.9));
                    if(V(v_a <= V(0.01))){
                        continue;
                    }
                    V v_pts = list({});
                    for(V v_k = V(0); V(v_k < V(10)); (v_k++)){
                        verifyBudget();
                        V v_an = ((v_k / V(10)) * v_TAU);
                        V v_rr = (v_R * ((V(0.76) + (V(0.34) * root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(32)}))) + ((V(0.12) * v_q) * root[L"rs"_k]({v_seed, v_g[L"i"_k], v_k, V(33)}))));
                        v_pts.invoke(L"push"_k, {list({(v_gx + (V(std::cos((v_an).number())) * v_rr)), (v_gy + (V(std::sin((v_an).number())) * v_rr))})});
                    }
                    v_env2.invoke(L"blob"_k, {v_pts, v_col, v_a, V(false)});
                    for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                        verifyBudget();
                        V v_an = (root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(34)}) * v_TAU);
                        V v_d = (v_R * (V(1.05) + (V(0.5) * root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(35)}))));
                        v_env2.invoke(L"circle"_k, {(v_gx + (V(std::cos((v_an).number())) * v_d)), (v_gy + (V(std::sin((v_an).number())) * v_d)), (v_R * (V(0.07) + (V(0.09) * root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(36)})))), v_col, V(nullptr), V(1), (v_a * V(0.8)), V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    V v_PETAL = list({list({V(0), (-V(1))}), list({V(0.58), (-V(0.3))}), list({V(0.4), V(0.75)}), list({V(0), V(0.5)}), list({(-V(0.4)), V(0.75)}), list({(-V(0.58)), (-V(0.3))})});
    v_reg({L"exit"_v, L"wzHanaChiru"_v, record({
        {L"name"_k, L"花びらに散る"_v},
        {L"en"_k, L"Scatter as Petals"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args143) mutable -> V {
            V v_dur = args143[0];
            return v_clamp({(v_dur * V(0.52)), V(0.45), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args144) mutable -> V {
            V v_env = args144[0];
            V v_it = args144[1];
            V v_p = args144[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sc = v_env[L"sc"_k];
            V v_dir = v_dirOf({v_env, V(41)});
            V v_idx = v_seqOf({v_env, v_it});
            V v_N = (V(v_glyphN({v_it[L"text"_k]}) <= V(1)) ? v_cutN({v_env}) : V(0));
            V v_qf = formula([=](Arguments args145) mutable -> V {
                V v_i = args145[0];
                V v_n = args145[1];
                V v_m = ([&](V t)->V{return bool(t) ? t : v_n;})(v_N);
                V v_o = (V(v_m > V(1)) ? (v_idx({v_i}) / (v_m - V(1))) : V(0));
                return v_stg({v_p, v_clamp({(V(v_dir > V(0)) ? (V(1) - v_o) : v_o)}), V(0.45)});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args146) mutable -> V {
                V v_i = args146[0];
                V v_g = args146[1];
                V v_n = args146[2];
                V v_q = v_qf({v_i, v_n});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                return record({{L"a"_k, (V(1) - v_sstep({V(0.05), V(0.5), v_q}))}, {L"s"_k, (V(1) - (V(0.25) * v_q))}, {L"dx"_k, ((((v_dir * v_size) * V(0.3)) * v_q) * v_q)}, {L"dy"_k, (((-v_size) * V(0.08)) * v_q)}});
            })});
            if(V(!v_solid({v_it}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args147) mutable -> V {
                V v_env2 = args147[0];
                V v_b = args147[1];
                V v_x = args147[2];
                V v_A = args147[3];
                V v_lay = root[L"layoutText"_k]({v_x});
                V v_n = v_lay[L"N"_k];
                V v_K = round(v_clamp({(V(90) / maximum({V(1), v_n})), V(2), V(6)}));
                V v_c1 = v_hotOf({v_env2, v_x});
                V v_c2 = v_mixC({v_c1, v_sc[L"fg"_k], V(0.35)});
                V v_W = v_env2[L"W"_k];
                V sourceentry148 = v_lay;
                for(V entry148 : sourceentry148.each()){
                    verifyBudget();
                    V v_g = entry148;
                    if(v_isSp({v_g[L"ch"_k]})){
                        continue;
                    }
                    V v_q = v_qf({v_g[L"i"_k], v_n});
                    if(V(v_q <= V(0))){
                        continue;
                    }
                    V item149 = v_gp({v_g, v_x});
                    V v_gx = item149[0u];
                    V v_gy = item149[1u];
                    for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                        verifyBudget();
                        V v_r1 = root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(42)});
                        V v_t = v_clamp({((v_q * V(1.28)) - (V(0.28) * root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(43)})))});
                        if(([&](V t)->V{return bool(t) ? t : V(v_t >= V(1));})(V(v_t <= V(0)))){
                            continue;
                        }
                        V v_a = ((v_A * v_sstep({V(0), V(0.12), v_t})) * (V(1) - v_sstep({V(0.55), V(1), v_t})));
                        if(V(v_a <= V(0.01))){
                            continue;
                        }
                        V v_ph = (root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(44)}) * v_TAU);
                        V v_px = (((v_gx + (((root[L"rs"_k]({v_seed, v_g[L"i"_k], v_k, V(45)}) * v_g[L"w"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k])) * V(0.3))) + (((v_dir * ((v_size * V(2)) + (v_W * V(0.1)))) * V(std::pow((v_t).number(), (V(1.4)).number()))) * (V(0.55) + (V(0.8) * v_r1)))) + ((V(std::sin((((v_t * V(7)) + v_ph)).number())) * v_size) * V(0.18)));
                        V v_py = (((v_gy + (((root[L"rs"_k]({v_seed, v_g[L"i"_k], v_k, V(46)}) * v_g[L"h"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k])) * V(0.3))) - (((v_size * V(0.55)) * V(std::sin((((v_t * v_PI) * V(0.9))).number()))) * v_r1)) + ((((v_size * V(0.9)) * v_t) * v_t) * (V(0.4) + root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(47)}))));
                        V v_rot = (v_ph + ((v_t * V(6)) * (V(v_r1 < V(0.5)) ? (-V(1)) : V(1))));
                        V v_fl = (V(0.3) + (V(0.7) * V(std::abs((V(std::cos((((v_t * V(9)) + v_ph)).number()))).number()))));
                        V v_s = ((v_size * V(0.12)) * (V(0.7) + (V(0.6) * root[L"r"_k]({v_seed, v_g[L"i"_k], v_k, V(48)}))));
                        V v_c = V(std::cos((v_rot).number()));
                        V v_sn = V(std::sin((v_rot).number()));
                        v_env2.invoke(L"poly"_k, {v_PETAL.invoke(L"map"_k, {formula([&](Arguments args150) mutable -> V {
                            V item151 = args150[0];
                            V v_u = item151[0u];
                            V v_v = item151[1u];
                            return list({(v_px + ((((v_u * v_fl) * v_c) - (v_v * v_sn)) * v_s)), (v_py + ((((v_u * v_fl) * v_sn) + (v_v * v_c)) * v_s))});
                        })}), ((v_k % V(2)) ? v_c2 : v_c1), v_a, V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"wzKasumi"_v, record({
        {L"name"_k, L"霞に隠れる"_v},
        {L"en"_k, L"Veiled by Mist"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args152) mutable -> V {
            V v_dur = args152[0];
            return v_clamp({(v_dur * V(0.5)), V(0.42), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args153) mutable -> V {
            V v_env = args153[0];
            V v_it = args153[1];
            V v_p = args153[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_m = (v_size * V(0.3));
            V v_rowsOf = formula([=](Arguments args154) mutable -> V {
                V v_b = args154[0];
                V v_Y0 = (v_b[L"y0"_k] - v_m);
                V v_Y1 = (v_b[L"y1"_k] + v_m);
                V v_R = round(v_clamp({((v_Y1 - v_Y0) / (v_size * V(0.36))), V(4), V(18)}));
                V v_h = ((v_Y1 - v_Y0) / v_R);
                V v_r = (v_h / V(2));
                V v_X0 = (v_b[L"x0"_k] - v_m);
                V v_X1 = (v_b[L"x1"_k] + v_m);
                V v_out = list({});
                for(V v_j = V(0); V(v_j < v_R); (v_j++)){
                    verifyBudget();
                    V v_sd = (((v_j + (v_seed & V(1))) % V(2)) ? V(1) : (-V(1)));
                    V v_e = v_ioCubic({v_stg({v_p, v_frac({((v_j * V(0.618)) + root[L"r"_k]({v_seed, V(51)}))}), V(0.42)})});
                    v_out.invoke(L"push"_k, {record({{L"y0"_k, (v_Y0 + (v_j * v_h))}, {L"y1"_k, (v_Y0 + ((v_j + V(1)) * v_h))}, {L"r"_k, v_r}, {L"sd"_k, v_sd}, {L"e"_k, v_e}, {L"hx"_k, (V(v_sd > V(0)) ? v_lerp({(v_X0 - (v_r * V(2))), (v_X1 + V(1)), v_e}) : v_lerp({(v_X1 + (v_r * V(2))), (v_X0 - V(1)), v_e}))}, {L"first"_k, V(v_j == V(0))}, {L"last"_k, V(v_j == (v_R - V(1)))}})});
                }
                return v_out;
            });
            v_clipLocal({v_it, formula([=](Arguments args155) mutable -> V {
                V v_ctx = args155[0];
                V v_b = args155[1];
                V v_x = args155[2];
                V v_env2 = args155[3];
                V v_ov = (V(0.6) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_env2[L"scale"_k]));
                V sourceentry156 = v_rowsOf({v_b});
                for(V entry156 : sourceentry156.each()){
                    verifyBudget();
                    V v_L = entry156;
                    V v_yT = (v_L[L"first"_k] ? (-v_BIG) : (v_L[L"y0"_k] - v_ov));
                    V v_yB = (v_L[L"last"_k] ? v_BIG : (v_L[L"y1"_k] + v_ov));
                    V v_yc = ((v_L[L"y0"_k] + v_L[L"y1"_k]) / V(2));
                    if(V(v_L[L"e"_k] <= V(0))){
                        v_ctx.invoke(L"rect"_k, {(-v_BIG), v_yT, (v_BIG * V(2)), (v_yB - v_yT)});
                        continue;
                    }
                    if(V(v_L[L"e"_k] >= V(1))){
                        continue;
                    }
                    if(V(v_L[L"sd"_k] > V(0))){
                        v_ctx.invoke(L"moveTo"_k, {v_L[L"hx"_k], v_yT});
                        v_ctx.invoke(L"lineTo"_k, {v_BIG, v_yT});
                        v_ctx.invoke(L"lineTo"_k, {v_BIG, v_yB});
                        v_ctx.invoke(L"lineTo"_k, {v_L[L"hx"_k], v_yB});
                        v_ctx.invoke(L"lineTo"_k, {v_L[L"hx"_k], v_L[L"y1"_k]});
                        v_ctx.invoke(L"arc"_k, {v_L[L"hx"_k], v_yc, v_L[L"r"_k], (v_PI / V(2)), ((-v_PI) / V(2)), V(true)});
                        v_ctx.invoke(L"closePath"_k);
                    }else{
                        v_ctx.invoke(L"moveTo"_k, {(-v_BIG), v_yT});
                        v_ctx.invoke(L"lineTo"_k, {v_L[L"hx"_k], v_yT});
                        v_ctx.invoke(L"lineTo"_k, {v_L[L"hx"_k], v_L[L"y0"_k]});
                        v_ctx.invoke(L"arc"_k, {v_L[L"hx"_k], v_yc, v_L[L"r"_k], ((-v_PI) / V(2)), (v_PI / V(2)), V(true)});
                        v_ctx.invoke(L"lineTo"_k, {v_L[L"hx"_k], v_yB});
                        v_ctx.invoke(L"lineTo"_k, {(-v_BIG), v_yB});
                        v_ctx.invoke(L"closePath"_k);
                    }
                }
                return {};
            })});
            if(V(!v_isMain({v_it, v_env}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args157) mutable -> V {
                V v_env2 = args157[0];
                V v_b = args157[1];
                V v_x = args157[2];
                V v_A = args157[3];
                V v_lc = v_quietOf({v_env2[L"sc"_k], v_colOf({v_x})});
                V v_lw = maximum({V(2), (v_size * V(0.026))});
                V v_tail = (v_size * V(2.6));
                V sourceentry158 = v_rowsOf({v_b});
                for(V entry158 : sourceentry158.each()){
                    verifyBudget();
                    V v_L = entry158;
                    if(([&](V t)->V{return bool(t) ? t : V(v_L[L"e"_k] >= V(1));})(V(v_L[L"e"_k] <= V(0)))){
                        continue;
                    }
                    V v_a = ((v_A * v_sstep({V(0), V(0.12), v_L[L"e"_k]})) * (V(1) - v_sstep({V(0.82), V(1), v_L[L"e"_k]})));
                    V v_yc = ((v_L[L"y0"_k] + v_L[L"y1"_k]) / V(2));
                    V v_rr = (v_L[L"r"_k] - (v_lw / V(2)));
                    if(V(v_L[L"sd"_k] > V(0))){
                        v_env2.invoke(L"arc"_k, {v_L[L"hx"_k], v_yc, v_rr, (-V(90)), V(90), v_lc, v_lw, v_a, V(false)});
                    }else{
                        v_env2.invoke(L"arc"_k, {v_L[L"hx"_k], v_yc, v_rr, V(90), V(270), v_lc, v_lw, v_a, V(false)});
                    }
                    v_env2.invoke(L"line"_k, {list({list({v_L[L"hx"_k], (v_yc - v_rr)}), list({(v_L[L"hx"_k] - (v_L[L"sd"_k] * v_tail)), (v_yc - v_rr)})}), v_lc, v_lw, v_a, V(false)});
                    v_env2.invoke(L"line"_k, {list({list({v_L[L"hx"_k], (v_yc + v_rr)}), list({(v_L[L"hx"_k] - ((v_L[L"sd"_k] * v_tail) * V(0.6))), (v_yc + v_rr)})}), v_lc, v_lw, v_a, V(false)});
                }
                return {};
            }), V(true)});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"wzFuroshiki"_v, record({
        {L"name"_k, L"風呂敷包み"_v},
        {L"en"_k, L"Wrapping Cloth"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args159) mutable -> V {
            V v_dur = args159[0];
            return v_clamp({(v_dur * V(0.5)), V(0.45), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args160) mutable -> V {
            V v_env = args160[0];
            V v_it = args160[1];
            V v_p = args160[2];
            V v_size = v_it[L"size"_k];
            V v_A0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_tW = V(0.64);
            V v_dir = v_dirOf({v_env, V(61)});
            if(V(!v_isMain({v_it, v_env}))){
                (v_it.at(L"alpha"_k) = (v_A0 * (V(1) - v_sstep({V(0.25), v_tW, v_p}))));
                if(V(v_p >= v_tW)){
                    (v_it.at(L"alpha"_k) = V(0));
                }
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_cloth = v_sealOf({v_sc, v_colOf({v_it})});
            V v_cloth2 = root[L"mix"_k]({v_cloth, v_sc[L"bg"_k], V(0.24)});
            V v_seam = root[L"mix"_k]({v_cloth, v_shadeOf({v_sc}), V(0.35)});
            V v_fold = formula([=](Arguments args161) mutable -> V {
                V v_k = args161[0];
                return v_ioCubic({v_stg({v_clamp({(v_p / v_tW)}), (v_k / V(3)), V(0.5)})});
            });
            V v_wrap = v_clamp({((v_p - v_tW) / (V(1) - v_tW))});
            V v_s = (V(1) - v_E[L"inCubic"_k]({v_wrap}));
            if(V(v_p >= v_tW)){
                (v_it.at(L"alpha"_k) = V(0));
            }
            v_addPost({v_it, formula([=](Arguments args162) mutable -> V {
                V v_env2 = args162[0];
                V v_x = args162[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_s <= V(0.003));})(V(v_env2[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_ctx = v_env2[L"ctx"_k];
                V v_b = v_box({v_x});
                V v_mg = (v_size * V(0.28));
                V v_hw = ((v_b[L"w"_k] / V(2)) + v_mg);
                V v_hh = ((v_b[L"h"_k] / V(2)) + v_mg);
                V v_lw = maximum({V(1.5), (v_size * V(0.02))});
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, v_x});
                v_ctx.invoke(L"translate"_k, {v_b[L"cx"_k], (v_b[L"cy"_k] - ((v_size * V(0.7)) * V(std::sin((((v_wrap * v_PI) / V(2))).number()))))});
                v_ctx.invoke(L"rotate"_k, {((v_dir * V(0.3)) * v_wrap)});
                v_ctx.invoke(L"scale"_k, {v_s, v_s});
                V v_flaps = list({list({list({(-v_hw), (-v_hh)}), list({(-v_hw), v_hh}), list({(-v_hw), V(0)})}), list({list({v_hw, (-v_hh)}), list({v_hw, v_hh}), list({v_hw, V(0)})}), list({list({(-v_hw), (-v_hh)}), list({v_hw, (-v_hh)}), list({V(0), (-v_hh)})}), list({list({(-v_hw), v_hh}), list({v_hw, v_hh}), list({V(0), v_hh})})});
                v_flaps.invoke(L"forEach"_k, {formula([&](Arguments args163) mutable -> V {
                    V item164 = args163[0];
                    V v_p0 = item164[0u];
                    V v_p1 = item164[1u];
                    V v_mid = item164[2u];
                    V v_k = args163[1];
                    V v_f = v_fold({v_k});
                    if(V(v_f <= V(0.002))){
                        return V{};
                    }
                    V v_ap = list({(v_mid[V(0)] * (V(1) - v_f)), (v_mid[V(1)] * (V(1) - v_f))});
                    v_env2.invoke(L"poly"_k, {list({v_p0, v_p1, v_ap}), ((v_k % V(2)) ? v_cloth2 : v_cloth), v_A0, V(false)});
                    v_env2.invoke(L"line"_k, {list({v_p0, v_ap, v_p1}), v_seam, v_lw, (v_A0 * V(0.8)), V(false)});
                    return {};
                })});
                if(V(v_wrap > V(0))){
                    V v_kk = minimum({V(1), (v_wrap * V(4))});
                    V v_e = ((v_size * V(0.34)) * v_kk);
                    v_env2.invoke(L"poly"_k, {list({list({V(0), ((-v_hh) * V(0.1))}), list({((-v_e) * V(1.3)), (((-v_hh) * V(0.1)) - v_e)}), list({((-v_e) * V(0.3)), (((-v_hh) * V(0.1)) - (v_e * V(0.2)))})}), v_cloth2, v_A0, V(false)});
                    v_env2.invoke(L"poly"_k, {list({list({V(0), ((-v_hh) * V(0.1))}), list({(v_e * V(1.3)), (((-v_hh) * V(0.1)) - v_e)}), list({(v_e * V(0.3)), (((-v_hh) * V(0.1)) - (v_e * V(0.2)))})}), v_cloth2, v_A0, V(false)});
                    v_env2.invoke(L"circle"_k, {V(0), ((-v_hh) * V(0.1)), (v_e * V(0.3)), v_seam, V(nullptr), V(1), v_A0, V(false)});
                }
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                return {};
            })});
            return {};
        })}
    })});
    bindFormula(v_crane, [=](Arguments args165) mutable -> V {
        V v_env = args165[0];
        V v_cx = args165[1];
        V v_cy = args165[2];
        V v_S = args165[3];
        V v_dir = args165[4];
        V v_flap = args165[5];
        V v_rot = args165[6];
        V v_c1 = args165[7];
        V v_c2 = args165[8];
        V v_a = args165[9];
        V v_c = V(std::cos((v_rot).number()));
        V v_s = V(std::sin((v_rot).number()));
        V v_T = formula([=](Arguments args166) mutable -> V {
            V v_pts = args166[0];
            return v_pts.invoke(L"map"_k, {formula([&](Arguments args167) mutable -> V {
                V item168 = args167[0];
                V v_u = item168[0u];
                V v_v = item168[1u];
                (v_u *= (v_dir * v_S));
                (v_v *= v_S);
                return list({((v_cx + (v_u * v_c)) - (v_v * v_s)), ((v_cy + (v_u * v_s)) + (v_v * v_c))});
            })});
        });
        V v_f = (V(0.25) + (V(0.75) * v_flap));
        v_env.invoke(L"poly"_k, {v_T({list({list({(-V(0.12)), V(0)}), list({V(0.2), V(0)}), list({(-V(0.02)), ((-V(0.72)) * v_f)})})}), v_c2, v_a, V(false)});
        v_env.invoke(L"poly"_k, {v_T({list({list({(-V(0.2)), V(0)}), list({(-V(0.72)), (-V(0.3))}), list({(-V(0.3)), V(0.1)})})}), v_c1, v_a, V(false)});
        v_env.invoke(L"poly"_k, {v_T({list({list({V(0.2), V(0.02)}), list({V(0.62), (-V(0.4))}), list({V(0.3), V(0.12)})})}), v_c1, v_a, V(false)});
        v_env.invoke(L"poly"_k, {v_T({list({list({V(0.62), (-V(0.4))}), list({V(0.8), (-V(0.28))}), list({V(0.58), (-V(0.3))})})}), v_c1, v_a, V(false)});
        v_env.invoke(L"poly"_k, {v_T({list({list({(-V(0.34)), V(0)}), list({V(0.34), V(0)}), list({V(0), V(0.26)})})}), v_c1, v_a, V(false)});
        v_env.invoke(L"poly"_k, {v_T({list({list({(-V(0.2)), V(0.02)}), list({V(0.14), V(0.02)}), list({V(0.1), (((-V(0.62)) * v_f) + V(0.06))})})}), v_c1, v_a, V(false)});
        return {};
    });
    v_reg({L"exit"_v, L"wzOrizuru"_v, record({
        {L"name"_k, L"折り鶴"_v},
        {L"en"_k, L"Paper Cranes"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"scatter"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args169) mutable -> V {
            V v_dur = args169[0];
            return v_clamp({(v_dur * V(0.55)), V(0.5), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args170) mutable -> V {
            V v_env = args170[0];
            V v_it = args170[1];
            V v_p = args170[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(71)});
            V v_idx = v_seqOf({v_env, v_it});
            V v_N = (V(v_glyphN({v_it[L"text"_k]}) <= V(1)) ? v_cutN({v_env}) : V(0));
            V v_qf = formula([=](Arguments args171) mutable -> V {
                V v_i = args171[0];
                V v_n = args171[1];
                V v_m = ([&](V t)->V{return bool(t) ? t : v_n;})(v_N);
                return v_stg({v_p, (V(v_m > V(1)) ? v_clamp({(v_idx({v_i}) / (v_m - V(1)))}) : V(0)), V(0.42)});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args172) mutable -> V {
                V v_i = args172[0];
                V v_g = args172[1];
                V v_n = args172[2];
                V v_q = v_qf({v_i, v_n});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(0.3))){
                    return v_HIDE;
                }
                return record({{L"s"_k, v_lerp({V(1), V(0.3), v_oCubic({(v_q / V(0.3))})})}, {L"a"_k, (V(1) - v_sstep({V(0.1), V(0.3), v_q}))}});
            })});
            if(V(!v_solid({v_it}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args173) mutable -> V {
                V v_env2 = args173[0];
                V v_b = args173[1];
                V v_x = args173[2];
                V v_A = args173[3];
                V v_lay = root[L"layoutText"_k]({v_x});
                V v_n = v_lay[L"N"_k];
                V v_every = maximum({V(1), V(std::ceil(((v_n / V(16))).number()))});
                V v_c1 = v_colOf({v_x});
                V v_c2 = v_mixC({v_c1, v_hotOf({v_env2, v_x}), V(0.55)});
                V sourceentry174 = v_lay;
                for(V entry174 : sourceentry174.each()){
                    verifyBudget();
                    V v_g = entry174;
                    if(([&](V t)->V{return bool(t) ? t : (v_g[L"i"_k] % v_every);})(v_isSp({v_g[L"ch"_k]}))){
                        continue;
                    }
                    V v_q = v_qf({v_g[L"i"_k], v_n});
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0.06)))){
                        continue;
                    }
                    V v_k1 = v_sstep({V(0.06), V(0.3), v_q});
                    V v_t = v_clamp({((v_q - V(0.22)) / V(0.78))});
                    V v_a = ((v_A * v_k1) * (V(1) - v_sstep({V(0.7), V(1), v_t})));
                    if(V(v_a <= V(0.01))){
                        continue;
                    }
                    V item175 = v_gp({v_g, v_x});
                    V v_gx = item175[0u];
                    V v_gy = item175[1u];
                    V v_r1 = root[L"r"_k]({(v_it[L"seed"_k] | V(0)), v_g[L"i"_k], V(72)});
                    V v_px = (v_gx + (((v_dir * ((v_size * V(0.6)) + (v_env2[L"W"_k] * V(0.3)))) * V(std::pow((v_t).number(), (V(1.8)).number()))) * (V(0.7) + (V(0.6) * v_r1))));
                    V v_py = ((v_gy - (((v_size * V(0.5)) + (v_env2[L"H"_k] * V(0.2))) * V(std::pow((v_t).number(), (V(1.4)).number())))) + ((V(std::sin((((v_t * V(10)) + v_g[L"i"_k])).number())) * v_size) * V(0.07)));
                    v_crane({v_env2, v_px, v_py, (((v_size * V(0.56)) * v_k1) * (V(1) - (V(0.3) * v_t))), v_dir, (V(0.5) + (V(0.5) * V(std::sin((((v_q * V(40)) + (v_g[L"i"_k] * V(1.7)))).number())))), (((-v_dir) * V(0.22)) * v_t), v_c1, v_c2, v_a});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"wzDoron"_v, record({
        {L"name"_k, L"煙玉"_v},
        {L"en"_k, L"Smoke Bomb"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"explode"_v},
        {L"outDur"_k, formula([=](Arguments args176) mutable -> V {
            V v_dur = args176[0];
            return v_clamp({(v_dur * V(0.45)), V(0.4), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args177) mutable -> V {
            V v_env = args177[0];
            V v_it = args177[1];
            V v_p = args177[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_A0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_tH = V(0.2);
            if(V(!v_solid({v_it}))){
                (v_it.at(L"alpha"_k) = (v_A0 * (V(1) - v_sstep({V(0), v_tH, v_p}))));
                if(V(v_p >= v_tH)){
                    (v_it.at(L"alpha"_k) = V(0));
                }
                return V{};
            }
            V v_grow = v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.3))})});
            V v_dis = v_clamp({((v_p - V(0.3)) / V(0.7))});
            V v_col = v_colOf({v_it});
            V v_sc = v_env[L"sc"_k];
            if(V(v_p < v_tH)){
                v_scaleAbout({v_it, (V(1) - (V(0.08) * v_E[L"inQuad"_k]({(v_p / v_tH)}))), v_box({v_it})});
            }else{
                (v_it.at(L"alpha"_k) = V(0));
            }
            V v_smoke = root[L"mix"_k]({v_sc[L"bg"_k], v_col, V(0.2)});
            v_addPost({v_it, formula([=](Arguments args178) mutable -> V {
                V v_env2 = args178[0];
                V v_x = args178[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_b = v_box({v_x});
                V v_tall = V(v_b[L"h"_k] > v_b[L"w"_k]);
                V v_len = maximum({v_b[L"w"_k], v_b[L"h"_k]});
                V v_th = minimum({v_b[L"w"_k], v_b[L"h"_k]});
                V v_n = round(v_clamp({((v_len / (v_size * V(0.7))) + V(2)), V(4), V(14)}));
                V v_lw = maximum({V(1.5), (v_size * V(0.022))});
                V v_a = (v_A0 * (V(1) - v_sstep({V(0.4), V(1), v_dis})));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_ctx = v_env2[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, v_x});
                V v_puffs = list({});
                V v_R0 = maximum({(v_size * V(0.62)), (v_th * V(0.62))});
                for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                    verifyBudget();
                    V v_r = (((v_R0 * (V(0.8) + (V(0.45) * root[L"r"_k]({v_seed, v_k, V(81)})))) * v_grow) * (V(1) - v_E[L"inCubic"_k]({v_dis})));
                    if(V(v_r < V(0.5))){
                        continue;
                    }
                    V v_al = ((((-v_size) * V(0.15)) + (((v_k + V(0.5)) / v_n) * (v_len + (v_size * V(0.3))))) + ((root[L"rs"_k]({v_seed, v_k, V(82)}) * v_size) * (V(0.15) + (V(0.5) * v_dis))));
                    V v_cr = ((root[L"rs"_k]({v_seed, v_k, V(83)}) * v_th) * V(0.2));
                    V v_up = (((v_size * V(0.7)) * v_dis) * (V(0.4) + root[L"r"_k]({v_seed, v_k, V(84)})));
                    v_puffs.invoke(L"push"_k, {(v_tall ? list({(v_b[L"cx"_k] + v_cr), ((v_b[L"y0"_k] + v_al) - v_up), v_r}) : list({(v_b[L"x0"_k] + v_al), ((v_b[L"cy"_k] + v_cr) - v_up), v_r}))});
                }
                V sourceentry179 = v_puffs;
                for(V entry179 : sourceentry179.each()){
                    verifyBudget();
                    V item180 = entry179;
                    V v_px = item180[0u];
                    V v_py = item180[1u];
                    V v_r = item180[2u];
                    v_env2.invoke(L"circle"_k, {v_px, v_py, (v_r + v_lw), v_col, V(nullptr), V(1), v_a, V(false)});
                }
                V sourceentry181 = v_puffs;
                for(V entry181 : sourceentry181.each()){
                    verifyBudget();
                    V item182 = entry181;
                    V v_px = item182[0u];
                    V v_py = item182[1u];
                    V v_r = item182[2u];
                    v_env2.invoke(L"circle"_k, {v_px, v_py, v_r, v_smoke, V(nullptr), V(1), v_a, V(false)});
                }
                V sourceentry183 = v_puffs;
                for(V entry183 : sourceentry183.each()){
                    verifyBudget();
                    V item184 = entry183;
                    V v_px = item184[0u];
                    V v_py = item184[1u];
                    V v_r = item184[2u];
                    v_env2.invoke(L"arc"_k, {(v_px - (v_r * V(0.1))), (v_py + (v_r * V(0.05))), (v_r * V(0.55)), V(200), V(320), v_col, (v_lw * V(0.7)), (v_a * V(0.6)), V(false)});
                }
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"wzToro"_v, record({
        {L"name"_k, L"灯籠流し"_v},
        {L"en"_k, L"Floating Lanterns"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args185) mutable -> V {
            V v_dur = args185[0];
            return v_clamp({(v_dur * V(0.55)), V(0.5), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args186) mutable -> V {
            V v_env = args186[0];
            V v_it = args186[1];
            V v_p = args186[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(91)});
            V v_own = v_colOf({v_it});
            V v_warm = v_hotOf({v_env, v_it});
            V v_hex = v_isHex({v_it[L"color"_k]});
            V v_idx = v_seqOf({v_env, v_it});
            V v_N = (V(v_glyphN({v_it[L"text"_k]}) <= V(1)) ? v_cutN({v_env}) : V(0));
            V v_W = v_env[L"W"_k];
            V v_qf = formula([=](Arguments args187) mutable -> V {
                V v_i = args187[0];
                V v_n = args187[1];
                V v_m = ([&](V t)->V{return bool(t) ? t : v_n;})(v_N);
                V v_o = (V(v_m > V(1)) ? v_clamp({(v_idx({v_i}) / (v_m - V(1)))}) : V(0));
                return v_stg({v_p, (V(v_dir > V(0)) ? (V(1) - v_o) : v_o), V(0.4)});
            });
            V v_mv = formula([=](Arguments args188) mutable -> V {
                V v_q = args188[0];
                V v_i = args188[1];
                return record({{L"dx"_k, ((v_dir * ((v_size * V(0.8)) + (v_W * V(0.12)))) * V(std::pow((v_q).number(), (V(1.5)).number())))}, {L"dy"_k, ((((-v_size) * V(0.35)) * v_q) + (((V(std::sin((((v_q * V(9)) + v_i)).number())) * v_size) * V(0.045)) * minimum({V(1), (v_q * V(4))})))}, {L"s"_k, (V(1) - (V(0.5) * v_q))}});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args189) mutable -> V {
                V v_i = args189[0];
                V v_g = args189[1];
                V v_n = args189[2];
                V v_q = v_qf({v_i, v_n});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_M = v_mv({v_q, v_i});
                V v_o = record({{L"dx"_k, v_M[L"dx"_k]}, {L"dy"_k, v_M[L"dy"_k]}, {L"s"_k, v_M[L"s"_k]}, {L"a"_k, (V(1) - v_sstep({V(0.45), V(1), v_q}))}});
                if(v_hex){
                    (v_o.at(L"color"_k) = root[L"mix"_k]({v_own, v_warm, (V(0.7) * V(std::sin(((v_q * v_PI)).number())))}));
                }
                return v_o;
            })});
            if(V(!v_solid({v_it}))){
                return V{};
            }
            v_postLocal({v_it, formula([=](Arguments args190) mutable -> V {
                V v_env2 = args190[0];
                V v_b = args190[1];
                V v_x = args190[2];
                V v_A = args190[3];
                V v_lay = root[L"layoutText"_k]({v_x});
                V v_n = v_lay[L"N"_k];
                V v_lc = v_quietOf({v_env2[L"sc"_k], v_own});
                V v_lw = maximum({V(1.5), (v_size * V(0.018))});
                V sourceentry191 = v_lay;
                for(V entry191 : sourceentry191.each()){
                    verifyBudget();
                    V v_g = entry191;
                    if(v_isSp({v_g[L"ch"_k]})){
                        continue;
                    }
                    V v_q = v_qf({v_g[L"i"_k], v_n});
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                        continue;
                    }
                    V v_M = v_mv({v_q, v_g[L"i"_k]});
                    V item192 = v_gp({v_g, v_x});
                    V v_gx = item192[0u];
                    V v_gy = item192[1u];
                    V v_a = (((v_A * minimum({V(1), (v_q * V(5))})) * (V(1) - v_sstep({V(0.5), V(1), v_q}))) * V(0.8));
                    if(V(v_a <= V(0.01))){
                        continue;
                    }
                    V v_cx = (v_gx + v_M[L"dx"_k]);
                    V v_y = ((v_gy + v_M[L"dy"_k]) + (((v_g[L"h"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k])) * v_M[L"s"_k]) * V(0.6)));
                    V v_w = ((v_g[L"w"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k])) * (V(0.5) + (V(0.7) * v_q)));
                    v_env2.invoke(L"line"_k, {list({list({(v_cx - (v_w / V(2))), v_y}), list({(v_cx + (v_w / V(2))), v_y})}), v_lc, v_lw, v_a, V(false)});
                    v_env2.invoke(L"line"_k, {list({list({((v_cx - (v_w * V(0.3))) - ((v_dir * v_size) * V(0.1))), (v_y + (v_size * V(0.08)))}), list({((v_cx + (v_w * V(0.3))) - ((v_dir * v_size) * V(0.1))), (v_y + (v_size * V(0.08)))})}), v_lc, v_lw, (v_a * V(0.6)), V(false)});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"wzFurin"_v, record({
        {L"name"_k, L"風鈴"_v},
        {L"en"_k, L"Wind Chime"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args193) mutable -> V {
            V v_env = args193[0];
            V v_it = args193[1];
            V v_amt = args193[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_T = V(2.3);
            V v_ph = ((V(0.75) + (V(0.2) * v_cphase({v_env}))) * v_T);
            V v_L = (v_it[L"size"_k] * V(0.85));
            V v_idx = v_seqOf({v_env, v_it});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args194) mutable -> V {
                V v_i = args194[0];
                V v_j = v_idx({v_i});
                V v_tt = (v_frac({(((v_t + v_ph) - (v_j * V(0.08))) / v_T)}) * v_T);
                V v_w = (V(7.5) + (V(3) * root[L"r"_k]({v_seed, v_j, V(301)})));
                V v_th = (((((((V(10) * v_k) * V(std::exp((((-V(1.2)) * v_tt)).number()))) * V(std::sin(((v_tt * v_w)).number()))) * minimum({V(1), (v_tt * V(8))})) * (V(1) - v_sstep({V(0.8), V(1), (v_tt / v_T)}))) * (V(0.7) + (V(0.6) * root[L"r"_k]({v_seed, v_j, V(302)})))) * v_DEG);
                return record({{L"rot"_k, (v_th / v_DEG)}, {L"dx"_k, ((-v_L) * V(std::sin((v_th).number())))}, {L"dy"_k, (v_L * (V(std::cos((v_th).number())) - V(1)))}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"wzShishiodoshi"_v, record({
        {L"name"_k, L"鹿威し"_v},
        {L"en"_k, L"Bamboo Tipper"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args195) mutable -> V {
            V v_env = args195[0];
            V v_it = args195[1];
            V v_amt = args195[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_T = V(3.4);
            V v_u = v_frac({((v_env[L"ltb"_k] / v_T) + v_cphase({v_env}))});
            V v_dir = v_dirOf({v_env, V(311)});
            V v_a;
            if(V(v_u < V(0.7))){
                (v_a = v_E[L"inQuad"_k]({(v_u / V(0.7))}));
            }else{
                if(V(v_u < V(0.76))){
                    (v_a = v_lerp({V(1), (-V(0.45)), v_E[L"inCubic"_k]({((v_u - V(0.7)) / V(0.06))})}));
                }else{
                    V v_v = ((v_u - V(0.76)) / V(0.24));
                    (v_a = ((((-V(0.45)) * V(std::exp((((-V(5)) * v_v)).number()))) * V(std::cos((((v_v * v_TAU) * V(1.5))).number()))) * (V(1) - v_v)));
                }
            }
            v_rotAbout({v_it, (((v_dir * V(2.4)) * v_k) * v_a), v_box({v_it})});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"wzMikoshi"_v, record({
        {L"name"_k, L"神輿"_v},
        {L"en"_k, L"Festival Bounce"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args196) mutable -> V {
            V v_env = args196[0];
            V v_it = args196[1];
            V v_amt = args196[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_u;
            if(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k])){
                V v_lag = maximum({V(0), (([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]) - v_env[L"lt"_k])});
                V v_s = (v_env[L"beat"_k][L"since"_k] - v_lag);
                V v_i = (v_env[L"beat"_k][L"index"_k] | V(0));
                if(V(v_s < V(0))){
                    (v_s += v_env[L"beat"_k][L"len"_k]);
                    (v_i -= V(1));
                }
                (v_u = v_clamp({(((((v_i % V(2)) + V(2)) % V(2)) + (v_s / v_env[L"beat"_k][L"len"_k])) / V(2))}));
            }else{
                (v_u = v_frac({((v_env[L"ltb"_k] / V(1.1)) + v_cphase({v_env}))}));
            }
            V v_h1 = (V(v_u < V(0.3)) ? V(std::sin((((v_PI * v_u) / V(0.3))).number())) : V(0));
            V v_h2 = (([&](V t)->V{return bool(t) ? V(v_u < V(0.64)) : t;})(V(v_u > V(0.34))) ? V(std::sin((((v_PI * (v_u - V(0.34))) / V(0.3))).number())) : V(0));
            (v_it.at(L"y"_k) -= (((v_it[L"size"_k] * V(0.08)) * v_k) * (v_h1 + (v_h2 * V(0.8)))));
            v_rotAbout({v_it, ((V(1.3) * v_k) * (v_h1 - v_h2)), v_box({v_it})});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"wzTanzaku"_v, record({
        {L"name"_k, L"短冊ゆれ"_v},
        {L"en"_k, L"Paper Strip Twist"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args197) mutable -> V {
            V v_env = args197[0];
            V v_it = args197[1];
            V v_amt = args197[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_ph = (v_cphase({v_env}) * v_TAU);
            V v_size = v_it[L"size"_k];
            V v_idx = v_seqOf({v_env, v_it});
            V v_kk = minimum({V(1.2), v_k});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args198) mutable -> V {
                V v_i = args198[0];
                V v_g = args198[1];
                V v_f = (((v_t * V(1.9)) - (v_idx({v_i}) * V(0.6))) + v_ph);
                V v_tw = V(std::pow((maximum({V(0), V(std::sin((v_f).number()))})).number(), (V(2)).number()));
                V v_n = (V(1) - ((V(0.34) * v_kk) * v_tw));
                V v_o = record({{L"rot"_k, ((V(2.2) * v_k) * V(std::sin(((v_f + V(0.9))).number())))}, {L"dy"_k, ((((-v_size) * V(0.015)) * v_k) * v_tw)}});
                if(v_g[L"r90"_k]){
                    (v_o.at(L"sy"_k) = v_n);
                }else{
                    (v_o.at(L"sx"_k) = v_n);
                }
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"wzNotan"_v, record({
        {L"name"_k, L"墨の濃淡"_v},
        {L"en"_k, L"Ink Wash Wave"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args199) mutable -> V {
            V v_env = args199[0];
            V v_it = args199[1];
            V v_amt = args199[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_ph = (v_cphase({v_env}) * v_TAU);
            V v_idx = v_seqOf({v_env, v_it});
            V v_kk = minimum({V(1), v_k});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args200) mutable -> V {
                V v_i = args200[0];
                V v_w = (V(0.5) + (V(0.5) * V(std::sin(((((v_t * V(1.3)) - (v_idx({v_i}) * V(0.7))) + v_ph)).number()))));
                V v_d = (v_w * v_w);
                return record({{L"a"_k, (V(1) - ((V(0.45) * v_kk) * v_d))}, {L"s"_k, (V(1) - ((V(0.02) * v_k) * v_d))}});
            })});
            return {};
        })}
    })});
    V v_alive = formula([=](Arguments args201) mutable -> V {
        V v_it = args201[0];
        V v_amin = fallback(args201[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    V v_lineLike = formula([=](Arguments args202) mutable -> V {
        V v_env = args202[0];
        V v_it = args202[1];
        return ([&](V t)->V{return bool(t) ? t : V(v_cutN({v_env}) <= V(1));})(V(v_glyphN({v_it[L"text"_k]}) >= V(2)));
    });
    V v_onPlate = formula([=](Arguments args203) mutable -> V {
        V v_sc = args203[0];
        V v_col = args203[1];
        return V(v_ctr({v_col, v_sc[L"bg"_k]}) < V(1.5));
    });
    V v_inP = formula([=](Arguments args204) mutable -> V {
        V v_env = args204[0];
        V v_it = args204[1];
        V v_d = args204[2];
        V v_len = args204[3];
        return v_clamp({(((v_env[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k])) - v_d) / v_len)});
    });
    V v_markOf = formula([=](Arguments args205) mutable -> V {
        V v_sc = args205[0];
        V v_col = args205[1];
        return v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), formula([=](Arguments args206) mutable -> V {
            V v_c = args206[0];
            return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.8));
        }), v_col});
    });
    V v_inPieces = formula([=](Arguments args207) mutable -> V {
        V v_env = args207[0];
        V v_it = args207[1];
        V v_c = v_env[L"cut"_k];
        V v_en = root[L"ENTER"_k][([&](V t)->V{return bool(t) ? t : v_c[L"enter"_k];})(v_it[L"enter"_k])];
        V v_ex = root[L"EXIT"_k][([&](V t)->V{return bool(t) ? t : v_c[L"exit"_k];})(v_it[L"exit"_k])];
        if(([&](V t)->V{return bool(t) ? V((v_env[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k])) < ((v_c[L"inDur"_k] * V(1.3)) + V(0.05))) : t;})(([&](V t)->V{return bool(t) ? v_en[L"pieces"_k] : t;})(v_en))){
            return V(true);
        }
        if(([&](V t)->V{return bool(t) ? V(v_env[L"lt"_k] > ((v_c[L"dur"_k] - v_c[L"outDur"_k]) - V(0.3))) : t;})(([&](V t)->V{return bool(t) ? V(v_c[L"outDur"_k] > V(0)) : t;})(([&](V t)->V{return bool(t) ? v_ex[L"pieces"_k] : t;})(v_ex)))){
            return V(true);
        }
        return V(false);
    });
    V v_spans = formula([=](Arguments args208) mutable -> V {
        V v_x = args208[0];
        V v_lay = root[L"layoutText"_k]({v_x});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k]);
        V v_v = V(!V(!v_x[L"vertical"_k]));
        V v_m = cache();
        V sourceentry209 = v_lay;
        for(V entry209 : sourceentry209.each()){
            verifyBudget();
            V v_g = entry209;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            V v_a0 = (v_v ? ((v_g[L"y"_k] - (v_g[L"h"_k] / V(2))) * v_sy) : ((v_g[L"x"_k] - (v_g[L"w"_k] / V(2))) * v_sx));
            V v_a1 = (v_v ? ((v_g[L"y"_k] + (v_g[L"h"_k] / V(2))) * v_sy) : ((v_g[L"x"_k] + (v_g[L"w"_k] / V(2))) * v_sx));
            V v_L = v_m.invoke(L"get"_k, {v_g[L"li"_k]});
            if(V(!v_L)){
                v_m.invoke(L"set"_k, {v_g[L"li"_k], record({{L"li"_k, v_g[L"li"_k]}, {L"a0"_k, v_a0}, {L"a1"_k, v_a1}, {L"c"_k, (v_v ? (v_g[L"x"_k] * v_sx) : ((v_g[L"y"_k] - (((V(1) - ([&](V t)->V{return bool(t) ? t : V(1);})(v_g[L"fs"_k])) * v_x[L"size"_k]) * V(0.36))) * v_sy))}})});
            }else{
                (v_L.at(L"a0"_k) = minimum({v_L[L"a0"_k], v_a0}));
                (v_L.at(L"a1"_k) = maximum({v_L[L"a1"_k], v_a1}));
            }
        }
        return flatten({v_m.invoke(L"values"_k)}).invoke(L"sort"_k, {formula([&](Arguments args210) mutable -> V {
            V v_a = args210[0];
            V v_b = args210[1];
            return (v_a[L"li"_k] - v_b[L"li"_k]);
        })});
    });
    V v_TILE = V(256);
    V v_TILES = cache();
    V v_PATS = cache();
    bindFormula(v_tileOf, [=](Arguments args211) mutable -> V {
        V v_key = args211[0];
        V v_make = args211[1];
        V v_c = v_TILES.invoke(L"get"_k, {v_key});
        if(V(!v_c)){
            if(V(v_TILES[L"size"_k] > V(24))){
                v_TILES.invoke(L"clear"_k);
                v_PATS.invoke(L"clear"_k);
            }
            (v_c = makeCanvas());
            (v_c.at(L"width"_k) = (v_c.at(L"height"_k) = v_TILE));
            v_make({v_c.invoke(L"getContext"_k, {L"2d"_v})});
            v_TILES.invoke(L"set"_k, {v_key, v_c});
        }
        return v_c;
    });
    bindFormula(v_patOf, [=](Arguments args212) mutable -> V {
        V v_ctx = args212[0];
        V v_key = args212[1];
        V v_cv = args212[2];
        V v_k = args212[3];
        V v_v = args212[4];
        V v_turn = args212[5];
        V v_kq = V(std::pow((V(1.06)).number(), (round((V(std::log((maximum({V(0.001), v_k})).number())) / V(std::log((V(1.06)).number()))))).number()));
        V v_pk = (((((v_key + L"|"_v) + v_kq.invoke(L"toFixed"_k, {V(4)})) + L"|"_v) + v_v) + (v_turn ? L"t"_v : L""_v));
        V v_p = v_PATS.invoke(L"get"_k, {v_pk});
        if(V(!v_p)){
            if(V(v_PATS[L"size"_k] > V(200))){
                v_PATS.invoke(L"clear"_k);
            }
            (v_p = v_ctx.invoke(L"createPattern"_k, {v_cv, L"repeat"_v}));
            try{
                V v_M = makeMatrix(V{}).invoke(L"translate"_k, {((v_v * V(67)) * v_kq), ((v_v * V(41)) * v_kq)});
                if(v_turn){
                    (v_M = v_M.invoke(L"rotate"_k, {V(90)}));
                }
                v_p.invoke(L"setTransform"_k, {v_M.invoke(L"scale"_k, {v_kq})});
            }catch(const std::exception&){
            }
            v_PATS.invoke(L"set"_k, {v_pk, v_p});
        }
        return v_p;
    });
    V v_wrap9 = formula([=](Arguments args213) mutable -> V {
        V v_fn = args213[0];
        for(V v_a = (-V(1)); V(v_a <= V(1)); (v_a++)){
            verifyBudget();
            for(V v_b = (-V(1)); V(v_b <= V(1)); (v_b++)){
                verifyBudget();
                v_fn({(v_a * v_TILE), (v_b * v_TILE)});
            }
        }
        return {};
    });
    v_reg({L"treat"_v, L"wzRakkan"_v, record({
        {L"name"_k, L"落款"_v},
        {L"en"_k, L"Artist Seal"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args214) mutable -> V {
            V v_rng = args214[0];
            return record({{L"v"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}, {L"r"_k, v_rng.invoke(L"range"_k, {(-V(5)), V(5)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.36), V(0.44)})}});
        })},
        {L"apply"_k, formula([=](Arguments args215) mutable -> V {
            V v_env = args215[0];
            V v_it = args215[1];
            V v_Q = args215[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_seal = v_sealOf({v_sc, v_col});
            V v_knock = (V(v_ctr({v_sc[L"bg"_k], v_seal}) >= V(1.6)) ? v_sc[L"bg"_k] : (v_isDark({v_seal}) ? L"#ffffff"_v : L"#000000"_v));
            (v_it.at(L"size"_k) *= V(0.94));
            V v_wait = (([&](V t)->V{return bool(t) ? t : V(0.3);})(v_env[L"cut"_k][L"inDur"_k]) * V(0.75));
            v_addPost({v_it, formula([=](Arguments args216) mutable -> V {
                V v_e = args216[0];
                V v_x = args216[1];
                V v_A = (v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                V v_q = v_inP({v_e, v_x, v_wait, V(0.26)});
                if(([&](V t)->V{return bool(t) ? t : V(v_q <= V(0));})(V(v_A <= V(0.01)))){
                    return V{};
                }
                V v_b = v_box({v_x});
                V v_s = (v_x[L"size"_k] * ([&](V t)->V{return bool(t) ? t : V(0.4);})(v_Q[L"k"_k]));
                V v_vert = V(!V(!v_x[L"vertical"_k]));
                V v_ctx = v_e[L"ctx"_k];
                V v_cx = (v_vert ? (v_b[L"x0"_k] - (v_s * V(0.72))) : (v_b[L"x1"_k] + (v_s * V(0.72))));
                V v_cy = (v_b[L"y1"_k] - (v_s * V(0.5)));
                V v_pop = v_lerp({V(1.45), V(1), v_oCubic({v_q})});
                V v_a = (v_A * v_clamp({(v_q * V(3))}));
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, v_x});
                v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
                v_ctx.invoke(L"rotate"_k, {(([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"r"_k]) * v_DEG)});
                v_ctx.invoke(L"scale"_k, {v_pop, v_pop});
                v_e.invoke(L"rrect"_k, {((-v_s) / V(2)), ((-v_s) / V(2)), v_s, v_s, (v_s * V(0.1)), v_seal, v_a, V(false)});
                V v_i = (v_s * V(0.3));
                V v_lw = (v_s * V(0.085));
                V v_R = formula([=](Arguments args217) mutable -> V {
                    V v_x0 = args217[0];
                    V v_y0 = args217[1];
                    V v_w = args217[2];
                    V v_h = args217[3];
                    return v_e.invoke(L"rect"_k, {v_x0, v_y0, v_w, v_h, v_knock, v_a, V(false)});
                });
                if(V((v_Q[L"v"_k] | V(0)) == V(1))){
                    V sourceentry218 = list({(-v_i), V(0), v_i});
                    for(V entry218 : sourceentry218.each()){
                        verifyBudget();
                        V v_y = entry218;
                        v_R({(-v_i), (v_y - (v_lw / V(2))), (v_i * V(2)), v_lw});
                    }
                    v_R({((-v_lw) / V(2)), (-v_i), v_lw, (v_i * V(2))});
                }else{
                    v_R({(-v_i), (-v_i), (v_i * V(2)), v_lw});
                    v_R({(-v_i), (v_i - v_lw), (v_i * V(2)), v_lw});
                    v_R({(-v_i), (-v_i), v_lw, (v_i * V(2))});
                    v_R({(v_i - v_lw), (-v_i), v_lw, (v_i * V(2))});
                    if(V((v_Q[L"v"_k] | V(0)) == V(0))){
                        v_R({(-v_i), ((-v_lw) / V(2)), (v_i * V(2)), v_lw});
                        v_R({((-v_lw) / V(2)), (-v_i), v_lw, (v_i * V(2))});
                    }else{
                        v_R({((-v_i) * V(0.42)), ((-v_i) * V(0.42)), (v_i * V(0.84)), (v_i * V(0.84))});
                    }
                }
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"wzKinpaku"_v, record({
        {L"name"_k, L"金箔ちらし"_v},
        {L"en"_k, L"Gold Leaf Flecks"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args219) mutable -> V {
            V v_rng = args219[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.4), V(1)})}, {L"s"_k, v_rng.invoke(L"int"_k, {V(1), V(9999)})}});
        })},
        {L"apply"_k, formula([=](Arguments args220) mutable -> V {
            V v_env = args220[0];
            V v_it = args220[1];
            V v_Q = args220[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(([&](V t)->V{return bool(t) ? t : V(!v_isHex({v_it[L"color"_k]}));})(([&](V t)->V{return bool(t) ? t : v_it[L"pattern"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"gradient"_k];})(V(!v_alive({v_it}))))))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_it[L"color"_k];
            V v_gold = v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), formula([=](Arguments args221) mutable -> V {
                V v_c = args221[0];
                return V(v_ctr({v_c, v_col}) >= V(1.35));
            }), root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.5)})});
            V v_gold2 = root[L"mix"_k]({v_gold, v_col, V(0.45)});
            V v_seed = (v_Q[L"s"_k] | V(0));
            V v_cnt = round((V(20) + (V(18) * ([&](V t)->V{return t.present() ? t : V(0.7);})(v_Q[L"d"_k]))));
            V v_key = (((((L"kin|"_v + v_col) + v_gold) + v_seed) + L"|"_v) + v_cnt);
            V v_cv = v_tileOf({v_key, formula([=](Arguments args222) mutable -> V {
                V v_c = args222[0];
                (v_c.at(L"fillStyle"_k) = v_col);
                v_c.invoke(L"fillRect"_k, {V(0), V(0), v_TILE, v_TILE});
                for(V v_i = V(0); V(v_i < v_cnt); (v_i++)){
                    verifyBudget();
                    V v_cx = (root[L"r"_k]({v_seed, v_i, V(401)}) * v_TILE);
                    V v_cy = (root[L"r"_k]({v_seed, v_i, V(402)}) * v_TILE);
                    V v_R = (V(5) + (V(15) * V(std::pow((root[L"r"_k]({v_seed, v_i, V(403)})).number(), (V(1.6)).number()))));
                    V v_a0 = (root[L"r"_k]({v_seed, v_i, V(404)}) * v_TAU);
                    (v_c.at(L"fillStyle"_k) = (V(root[L"r"_k]({v_seed, v_i, V(405)}) < V(0.7)) ? v_gold : v_gold2));
                    v_wrap9({formula([=](Arguments args223) mutable -> V {
                        V v_ox = args223[0];
                        V v_oy = args223[1];
                        v_c.invoke(L"beginPath"_k);
                        for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                            verifyBudget();
                            V v_an = ((v_a0 + ((v_k * v_TAU) / V(4))) + (root[L"rs"_k]({v_seed, v_i, v_k, V(406)}) * V(0.5)));
                            V v_rr = (v_R * (V(0.55) + (V(0.6) * root[L"r"_k]({v_seed, v_i, v_k, V(407)}))));
                            V v_X = ((v_cx + v_ox) + (V(std::cos((v_an).number())) * v_rr));
                            V v_Y = ((v_cy + v_oy) + (V(std::sin((v_an).number())) * v_rr));
                            if(v_k){
                                v_c.invoke(L"lineTo"_k, {v_X, v_Y});
                            }else{
                                v_c.invoke(L"moveTo"_k, {v_X, v_Y});
                            }
                        }
                        v_c.invoke(L"closePath"_k);
                        v_c.invoke(L"fill"_k);
                        return {};
                    })});
                }
                return {};
            })});
            V v_ctx = v_env[L"ctx"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args224) mutable -> V {
                V v_i = args224[0];
                return record({{L"color"_k, v_patOf({v_ctx, v_key, v_cv, ((v_it[L"size"_k] * V(1.5)) / v_TILE), (v_i % V(4)), V(false)})}});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"wzKasure"_v, record({
        {L"name"_k, L"墨のかすれ"_v},
        {L"en"_k, L"Dry Brush"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args225) mutable -> V {
            V v_rng = args225[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.55), V(1)})}, {L"s"_k, v_rng.invoke(L"int"_k, {V(1), V(9999)})}});
        })},
        {L"apply"_k, formula([=](Arguments args226) mutable -> V {
            V v_env = args226[0];
            V v_it = args226[1];
            V v_Q = args226[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(([&](V t)->V{return bool(t) ? t : V(!v_isHex({v_it[L"color"_k]}));})(([&](V t)->V{return bool(t) ? t : v_it[L"pattern"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"gradient"_k];})(V(!v_alive({v_it}))))))){
                return V{};
            }
            V v_col = v_it[L"color"_k];
            V v_seed = (v_Q[L"s"_k] | V(0));
            V v_cnt = round((V(52) + (V(40) * ([&](V t)->V{return t.present() ? t : V(0.8);})(v_Q[L"d"_k]))));
            V v_key = ((((L"kas|"_v + v_col) + v_seed) + L"|"_v) + v_cnt);
            V v_cv = v_tileOf({v_key, formula([=](Arguments args227) mutable -> V {
                V v_c = args227[0];
                (v_c.at(L"fillStyle"_k) = v_col);
                v_c.invoke(L"fillRect"_k, {V(0), V(0), v_TILE, v_TILE});
                (v_c.at(L"globalCompositeOperation"_k) = L"destination-out"_v);
                (v_c.at(L"fillStyle"_k) = L"#000000"_v);
                for(V v_i = V(0); V(v_i < v_cnt); (v_i++)){
                    verifyBudget();
                    V v_band = ((((v_i % V(8)) + root[L"r"_k]({v_seed, (v_i % V(8)), V(411)})) * v_TILE) / V(8));
                    V v_y = (v_band + (root[L"rs"_k]({v_seed, v_i, V(412)}) * V(14)));
                    V v_h = (V(3) + (V(8) * V(std::pow((root[L"r"_k]({v_seed, v_i, V(413)})).number(), (V(2)).number()))));
                    V v_x = (root[L"r"_k]({v_seed, v_i, V(414)}) * v_TILE);
                    V v_len = (V(40) + (V(150) * root[L"r"_k]({v_seed, v_i, V(415)})));
                    v_wrap9({formula([=](Arguments args228) mutable -> V {
                        V v_ox = args228[0];
                        V v_oy = args228[1];
                        v_c.invoke(L"beginPath"_k);
                        v_c.invoke(L"moveTo"_k, {(v_x + v_ox), (v_y + v_oy)});
                        v_c.invoke(L"lineTo"_k, {((v_x + v_ox) + (v_len * V(0.5))), ((v_y + v_oy) - (v_h / V(2)))});
                        v_c.invoke(L"lineTo"_k, {((v_x + v_ox) + v_len), (v_y + v_oy)});
                        v_c.invoke(L"lineTo"_k, {((v_x + v_ox) + (v_len * V(0.5))), ((v_y + v_oy) + (v_h / V(2)))});
                        v_c.invoke(L"closePath"_k);
                        v_c.invoke(L"fill"_k);
                        return {};
                    })});
                }
                (v_c.at(L"globalCompositeOperation"_k) = L"source-over"_v);
                return {};
            })});
            V v_ctx = v_env[L"ctx"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args229) mutable -> V {
                V v_i = args229[0];
                V v_g = args229[1];
                return record({{L"color"_k, v_patOf({v_ctx, v_key, v_cv, ((v_it[L"size"_k] * V(1.5)) / v_TILE), (v_i % V(4)), V(v_vert != V(!V(!v_g[L"r90"_k])))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"wzObi"_v, record({
        {L"name"_k, L"和柄の帯"_v},
        {L"en"_k, L"Pattern Sash"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args230) mutable -> V {
            V v_rng = args230[0];
            return record({{L"v"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"h"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.26)})}});
        })},
        {L"apply"_k, formula([=](Arguments args231) mutable -> V {
            V v_env = args231[0];
            V v_it = args231[1];
            V v_Q = args231[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_mc = v_markOf({v_sc, v_col});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_v = (v_Q[L"v"_k] | V(0));
            if(v_vert){
                (v_it.at(L"x"_k) -= (v_it[L"size"_k] * V(0.14)));
            }else{
                (v_it.at(L"y"_k) -= (v_it[L"size"_k] * V(0.14)));
            }
            v_addPre({v_it, formula([=](Arguments args232) mutable -> V {
                V v_e = args232[0];
                V v_x = args232[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_A = (v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                V v_q = v_oCubic({v_inP({v_e, v_x, V(0.05), V(0.5)})});
                if(([&](V t)->V{return bool(t) ? t : V(v_q <= V(0.005));})(V(v_A <= V(0.01)))){
                    return V{};
                }
                V v_b = v_box({v_x});
                V v_S = v_x[L"size"_k];
                V v_hb = (v_S * ([&](V t)->V{return bool(t) ? t : V(0.22);})(v_Q[L"h"_k]));
                V v_ctx = v_e[L"ctx"_k];
                V v_U0 = ((v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]) - (v_S * V(0.08)));
                V v_U1 = ((v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]) + (v_S * V(0.08)));
                V v_V0 = ((v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]) + (v_S * V(0.14)));
                V v_L = (v_U1 - v_U0);
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, v_x});
                if(v_vert){
                    v_ctx.invoke(L"transform"_k, {V(0), V(1), V(1), V(0), V(0), V(0)});
                }
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_U0, (v_V0 - V(2)), (v_L * v_q), (v_hb + V(4))});
                v_ctx.invoke(L"clip"_k);
                (v_ctx.at(L"globalAlpha"_k) = v_A);
                (v_ctx.at(L"fillStyle"_k) = v_mc);
                (v_ctx.at(L"strokeStyle"_k) = v_mc);
                v_ctx.invoke(L"beginPath"_k);
                if(V(v_v == V(0))){
                    V v_c = (v_hb / V(2));
                    V v_n = minimum({V(600), V(std::ceil(((v_L / v_c)).number()))});
                    for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                        verifyBudget();
                        v_ctx.invoke(L"rect"_k, {(v_U0 + (v_i * v_c)), (v_V0 + ((v_i % V(2)) ? v_c : V(0))), (v_c + V(0.4)), v_c});
                    }
                    v_ctx.invoke(L"fill"_k);
                }else{
                    if(V(v_v == V(1))){
                        V v_n = minimum({V(400), V(std::ceil(((v_L / v_hb)).number()))});
                        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                            verifyBudget();
                            v_ctx.invoke(L"moveTo"_k, {(v_U0 + (v_i * v_hb)), (v_V0 + v_hb)});
                            v_ctx.invoke(L"lineTo"_k, {(v_U0 + ((v_i + V(0.5)) * v_hb)), v_V0});
                            v_ctx.invoke(L"lineTo"_k, {(v_U0 + ((v_i + V(1)) * v_hb)), (v_V0 + v_hb)});
                            v_ctx.invoke(L"closePath"_k);
                        }
                        v_ctx.invoke(L"fill"_k);
                    }else{
                        if(V(v_v == V(2))){
                            V v_n = minimum({V(300), (V(std::ceil(((v_L / (v_hb * V(2)))).number())) + V(1))});
                            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_hb * V(0.1))}));
                            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                                verifyBudget();
                                V sourceentry233 = list({V(1), V(0.66), V(0.33)});
                                for(V entry233 : sourceentry233.each()){
                                    verifyBudget();
                                    V v_rr = entry233;
                                    V v_cx = (v_U0 + (((v_i + V(0.5)) * v_hb) * V(2)));
                                    v_ctx.invoke(L"moveTo"_k, {(v_cx - (v_hb * v_rr)), (v_V0 + v_hb)});
                                    v_ctx.invoke(L"arc"_k, {v_cx, (v_V0 + v_hb), (v_hb * v_rr), v_PI, v_TAU});
                                }
                            }
                            v_ctx.invoke(L"stroke"_k);
                        }else{
                            V v_w = (v_hb * V(1.3));
                            V v_n = minimum({V(400), V(std::ceil(((v_L / v_w)).number()))});
                            v_ctx.invoke(L"rect"_k, {v_U0, v_V0, v_L, (v_hb * V(0.1))});
                            v_ctx.invoke(L"rect"_k, {v_U0, (v_V0 + (v_hb * V(0.9))), v_L, (v_hb * V(0.1))});
                            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                                verifyBudget();
                                V v_cx = (v_U0 + ((v_i + V(0.5)) * v_w));
                                V v_cy = (v_V0 + (v_hb / V(2)));
                                v_ctx.invoke(L"moveTo"_k, {(v_cx - (v_w * V(0.38))), v_cy});
                                v_ctx.invoke(L"lineTo"_k, {v_cx, (v_cy - (v_hb * V(0.27)))});
                                v_ctx.invoke(L"lineTo"_k, {(v_cx + (v_w * V(0.38))), v_cy});
                                v_ctx.invoke(L"lineTo"_k, {v_cx, (v_cy + (v_hb * V(0.27)))});
                                v_ctx.invoke(L"closePath"_k);
                            }
                            v_ctx.invoke(L"fill"_k);
                        }
                    }
                }
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"wzBinsen"_v, record({
        {L"name"_k, L"便箋の罫"_v},
        {L"en"_k, L"Letter Paper Rules"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args234) mutable -> V {
            V v_rng = args234[0];
            return record({{L"n"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), V(2)})})}, {L"d"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args235) mutable -> V {
            V v_env = args235[0];
            V v_it = args235[1];
            V v_Q = args235[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_rule = v_quietOf({v_sc, v_col});
            V v_head = v_markOf({v_sc, v_col});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_sg = (v_vert ? (-V(1)) : V(1));
            V v_extra = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"n"_k]);
            V v_lead0 = ((([&](V t)->V{return bool(t) ? t : V(1.3);})(v_it[L"lead"_k]) * v_it[L"size"_k]) * (v_vert ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k])));
            if(v_vert){
                (v_it.at(L"x"_k) += ((v_lead0 * V(0.25)) * v_extra));
            }else{
                (v_it.at(L"y"_k) -= ((v_lead0 * V(0.25)) * v_extra));
            }
            v_addPre({v_it, formula([=](Arguments args236) mutable -> V {
                V v_e = args236[0];
                V v_x = args236[1];
                V v_A = (v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                if(V(v_A <= V(0.01))){
                    return V{};
                }
                V v_Ls = v_spans({v_x});
                if(V(!v_Ls[L"length"_k])){
                    return V{};
                }
                V v_b = v_box({v_x});
                V v_S = v_x[L"size"_k];
                V v_lead = ((([&](V t)->V{return bool(t) ? t : V(1.3);})(v_x[L"lead"_k]) * v_S) * (v_vert ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k])));
                V v_lw = maximum({V(1.5), (v_S * V(0.014))});
                V v_ctx = v_e[L"ctx"_k];
                V v_U0 = ((v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]) - (v_S * V(0.3)));
                V v_U1 = ((v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]) + (v_S * V(0.3)));
                V v_R = formula([=](Arguments args237) mutable -> V {
                    V v_u0 = args237[0];
                    V v_v0 = args237[1];
                    V v_u1 = args237[2];
                    V v_v1 = args237[3];
                    V v_c = args237[4];
                    V v_a = args237[5];
                    if(([&](V t)->V{return bool(t) ? V(v_a > V(0.004)) : t;})(V((v_u1 - v_u0) > V(0.3)))){
                        if(v_vert){
                            v_e.invoke(L"rect"_k, {v_v0, v_u0, (v_v1 - v_v0), (v_u1 - v_u0), v_c, v_a, V(false)});
                        }else{
                            v_e.invoke(L"rect"_k, {v_u0, v_v0, (v_u1 - v_u0), (v_v1 - v_v0), v_c, v_a, V(false)});
                        }
                    }
                    return {};
                });
                v_ctx.invoke(L"save"_k);
                v_toLocal({v_ctx, v_x});
                V v_vs = v_Ls.invoke(L"map"_k, {formula([&](Arguments args238) mutable -> V {
                    V v_L = args238[0];
                    return (v_L[L"c"_k] + ((v_sg * v_lead) / V(2)));
                })});
                V v_last = v_vs[(v_vs[L"length"_k] - V(1))];
                for(V v_j = V(1); V(v_j <= v_extra); (v_j++)){
                    verifyBudget();
                    v_vs.invoke(L"push"_k, {(v_last + ((v_sg * v_lead) * v_j))});
                }
                v_vs.invoke(L"forEach"_k, {formula([&](Arguments args239) mutable -> V {
                    V v_v = args239[0];
                    V v_j = args239[1];
                    V v_q = v_oCubic({v_inP({v_e, v_x, (V(0.04) * (v_j + V(1))), V(0.45)})});
                    v_R({v_U0, (v_v - (v_lw / V(2))), v_lerp({v_U0, v_U1, v_q}), (v_v + (v_lw / V(2))), v_rule, (v_A * V(0.75))});
                    return {};
                })});
                V v_hv = (v_Ls[V(0)][L"c"_k] - ((v_sg * v_lead) / V(2)));
                V v_q = v_oCubic({v_inP({v_e, v_x, V(0), V(0.45)})});
                v_R({v_U0, (v_hv - v_lw), v_lerp({v_U0, v_U1, v_q}), (v_hv + v_lw), v_head, v_A});
                if(v_Q[L"d"_k]){
                    v_R({v_U0, ((v_hv - ((v_sg * v_lw) * V(4))) - (v_lw / V(2))), v_lerp({v_U0, v_U1, v_q}), ((v_hv - ((v_sg * v_lw) * V(4))) + (v_lw / V(2))), v_head, (v_A * V(0.8))});
                }
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                return {};
            })});
            return {};
        })}
    })});
    V v_KM = formula([=](Arguments args240) mutable -> V {
        V v_env = args240[0];
        return v_clamp({(([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]) * V(1.25)), V(0), V(1.25)});
    });
    v_reg({L"cam"_v, L"wzKakejikuView"_v, record({
        {L"name"_k, L"掛け軸を眺める"_v},
        {L"en"_k, L"Scroll Viewing"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"pullOut"_v},
        {L"plan"_k, formula([=](Arguments args241) mutable -> V {
            V v_rng = args241[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.085)})}, {L"y"_k, v_rng.invoke(L"range"_k, {V(0.026), V(0.036)})}});
        })},
        {L"get"_k, formula([=](Arguments args242) mutable -> V {
            V v_env = args242[0];
            V v_Q = args242[1];
            V v_K = v_KM({v_env});
            V v_e = v_E[L"inOutSine"_k]({v_clamp({(v_env[L"lt"_k] / maximum({V(0.6), (v_env[L"cut"_k][L"dur"_k] * V(0.72))}))})});
            return record({{L"s"_k, (V(1) + ((([&](V t)->V{return bool(t) ? t : V(0.07);})(v_Q[L"a"_k]) * v_K) * (V(1) - v_e)))}, {L"y"_k, ((((v_env[L"H"_k] * ([&](V t)->V{return bool(t) ? t : V(0.03);})(v_Q[L"y"_k])) * v_K) * V(std::cos(((v_e * v_PI)).number()))) * (V(1) - v_e))}});
        })}
    })});
    v_reg({L"cam"_v, L"wzByobuPan"_v, record({
        {L"name"_k, L"屏風送り"_v},
        {L"en"_k, L"Folding Screen Pan"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"panL"_v},
        {L"plan"_k, formula([=](Arguments args243) mutable -> V {
            V v_rng = args243[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(3), V(4)})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.024), V(0.032)})}});
        })},
        {L"get"_k, formula([=](Arguments args244) mutable -> V {
            V v_env = args244[0];
            V v_Q = args244[1];
            V v_K = v_KM({v_env});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(3);})(v_Q[L"n"_k]);
            V v_u = (v_clamp({(v_env[L"lt"_k] / maximum({V(0.5), v_env[L"cut"_k][L"dur"_k]}))}) * v_n);
            V v_i = minimum({(v_n - V(1)), V(std::floor((v_u).number()))});
            V v_f = v_ioCubic({v_clamp({((v_u - v_i) / V(0.55))})});
            V v_pos = ((((v_i + v_f) / v_n) * V(2)) - V(1));
            V v_faceAt = formula([=](Arguments args245) mutable -> V {
                V v_j = args245[0];
                return (([&](V t)->V{return bool(t) ? t : V(v_j >= (v_n - V(1)));})(V(v_j < V(0))) ? V(0) : ((v_j % V(2)) ? V(1) : (-V(1))));
            });
            V v_face = v_lerp({v_faceAt({(v_i - V(1))}), v_faceAt({v_i}), v_f});
            return record({{L"x"_k, ((((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]) * v_pos) * v_env[L"W"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.028);})(v_Q[L"a"_k])) * v_K)}, {L"skx"_k, ((v_face * V(1.1)) * v_K)}, {L"sx"_k, (V(1) - ((V(0.014) * v_K) * v_bell({v_f})))}, {L"s"_k, V(1.03)}});
        })}
    })});
    v_reg({L"cam"_v, L"wzOjigi"_v, record({
        {L"name"_k, L"お辞儀"_v},
        {L"en"_k, L"Small Bow"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"bounce"_v},
        {L"plan"_k, formula([=](Arguments args246) mutable -> V {
            V v_rng = args246[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.026), V(0.036)})}, {L"h"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.26)})}});
        })},
        {L"get"_k, formula([=](Arguments args247) mutable -> V {
            V v_env = args247[0];
            V v_Q = args247[1];
            V v_K = v_KM({v_env});
            V v_T = v_clamp({(v_env[L"cut"_k][L"dur"_k] * V(0.6)), V(0.5), V(1.25)});
            V v_u = (v_env[L"lt"_k] / v_T);
            V v_h = ([&](V t)->V{return bool(t) ? t : V(0.2);})(v_Q[L"h"_k]);
            V v_b = (v_ioCubic({(v_u / V(0.3))}) * (V(1) - v_ioCubic({(((v_u - V(0.3)) - v_h) / (V(0.7) - v_h))})));
            return record({{L"y"_k, (((v_env[L"H"_k] * ([&](V t)->V{return bool(t) ? t : V(0.03);})(v_Q[L"a"_k])) * v_K) * v_b)}, {L"sy"_k, (V(1) - ((V(0.04) * v_K) * v_b))}, {L"s"_k, (V(1) + ((V(0.008) * v_K) * v_b))}});
        })}
    })});
    V v_evS = formula([=](Arguments args248) mutable -> V {
        V v_ev = args248[0];
        return root[L"h"_k]({round((v_ev[L"t"_k] * V(1000))), V(6143)});
    });
    V v_ampOf = formula([=](Arguments args249) mutable -> V {
        V v_ev = args249[0];
        return v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_ev[L"amp"_k]), V(0.3), V(1.6)});
    });
    V v_amp1 = formula([=](Arguments args250) mutable -> V {
        V v_ev = args250[0];
        return v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_ev[L"amp"_k]), V(0.5), V(1.3)});
    });
    V v_ahr = formula([=](Arguments args251) mutable -> V {
        V v_k = args251[0];
        V v_a = args251[1];
        V v_b = args251[2];
        return (V(v_k < v_a) ? v_oCubic({(v_k / v_a)}) : (V(v_k > v_b) ? (V(1) - v_E[L"inCubic"_k]({((v_k - v_b) / maximum({V(0.001), (V(1) - v_b)}))})) : V(1)));
    });
    V v_fxReg = formula([=](Arguments args252) mutable -> V {
        V v_k = args252[0];
        V v_d = args252[1];
        return v_reg({L"fx"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args253) mutable -> V {
                V v_ctx = args253[0];
                V v_ev = args253[1];
                V v_k2 = args253[2];
                V v_I = args253[3];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup254{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_ctx, v_ev, v_clamp({(V(std::isfinite((v_k2).number())) ? v_k2 : V(1))}), v_I});
                }}
                return {};
            })}
        })})});
    });
    v_fxReg({L"wzHyoshigi"_v, record({
        {L"name"_k, L"拍子木"_v},
        {L"en"_k, L"Wooden Clappers"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args255) mutable -> V {
            V v_ctx = args255[0];
            V v_ev = args255[1];
            V v_k = args255[2];
            V v_I = args255[3];
            V item256 = v_I;
            V v_cw = item256[L"cw"_k];
            V v_ch = item256[L"ch"_k];
            V v_sc = item256[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_mn = minimum({v_cw, v_ch});
            V v_tS = V(0.3);
            V v_L = (v_mn * V(0.5));
            V v_th = (v_mn * V(0.065));
            V v_cx = ((v_cw / V(2)) + ((root[L"rs"_k]({v_s, V(1)}) * v_cw) * V(0.14)));
            V v_cy = ((v_ch / V(2)) + ((root[L"rs"_k]({v_s, V(2)}) * v_ch) * V(0.1)));
            V v_tilt = (((V(root[L"r"_k]({v_s, V(3)}) < V(0.5)) ? V(1) : (-V(1))) * (V(10) + (V(14) * root[L"r"_k]({v_s, V(4)})))) * v_DEG);
            V v_col = v_inkOf({v_sc});
            V v_band = v_popOf({v_sc});
            V v_u = v_clamp({((v_k - v_tS) / (V(1) - v_tS))});
            V v_d = (V(v_k < v_tS) ? v_lerp({(v_mn * V(0.8)), (v_th / V(2)), v_E[L"inCubic"_k]({(v_k / v_tS)})}) : ((v_th / V(2)) + ((v_mn * V(0.1)) * v_oCubic({v_u}))));
            V v_al = (V(v_k < v_tS) ? v_clamp({((v_k / v_tS) * V(4))}) : (V(1) - v_E[L"inQuad"_k]({v_u})));
            if(V(v_k >= v_tS)){
                V v_f = ((V(1) - v_oCubic({(v_u / V(0.5))})) * v_amp1({v_ev}));
                if(V(v_f > V(0.01))){
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.2) * v_f));
                    (v_ctx.at(L"fillStyle"_k) = v_band);
                    v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
                }
            }
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {v_tilt});
            V sourceentry257 = list({(-V(1)), V(1)});
            for(V entry257 : sourceentry257.each()){
                verifyBudget();
                V v_sd = entry257;
                (v_ctx.at(L"globalAlpha"_k) = v_al);
                (v_ctx.at(L"fillStyle"_k) = v_col);
                v_ctx.invoke(L"fillRect"_k, {((v_sd * v_d) - (v_th / V(2))), ((-v_L) / V(2)), v_th, v_L});
                (v_ctx.at(L"fillStyle"_k) = v_band);
                v_ctx.invoke(L"fillRect"_k, {((v_sd * v_d) - (v_th / V(2))), (((-v_L) / V(2)) + (v_L * V(0.1))), v_th, (v_L * V(0.045))});
            }
            if(V(v_k >= v_tS)){
                V v_f = (V(1) - v_sstep({V(0.1), V(0.75), v_u}));
                if(V(v_f <= V(0.01))){
                    return V{};
                }
                (v_ctx.at(L"globalAlpha"_k) = v_f);
                (v_ctx.at(L"strokeStyle"_k) = v_band);
                (v_ctx.at(L"lineWidth"_k) = maximum({V(2), (v_mn * V(0.009))}));
                (v_ctx.at(L"lineCap"_k) = L"butt"_v);
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i < V(12)); (v_i++)){
                    verifyBudget();
                    V v_an = (((v_i / V(12)) * v_TAU) + V(0.26));
                    V v_c = V(std::cos((v_an).number()));
                    V v_sn = V(std::sin((v_an).number()));
                    V v_r0 = ((v_mn * (V(0.09) + (V(0.26) * v_E[L"outExpo"_k]({v_u})))) * ((v_i % V(2)) ? V(0.8) : V(1)));
                    V v_len = (((v_mn * V(0.11)) * (V(1) - v_u)) * v_amp1({v_ev}));
                    v_ctx.invoke(L"moveTo"_k, {(v_c * v_r0), ((v_sn * v_r0) * V(1.6))});
                    v_ctx.invoke(L"lineTo"_k, {(v_c * (v_r0 + v_len)), ((v_sn * (v_r0 + v_len)) * V(1.6))});
                }
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_fxReg({L"wzShojiPass"_v, record({
        {L"name"_k, L"障子の影"_v},
        {L"en"_k, L"Lattice Shadow"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(14)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args258) mutable -> V {
            V v_ctx = args258[0];
            V v_ev = args258[1];
            V v_k = args258[2];
            V v_I = args258[3];
            V item259 = v_I;
            V v_cw = item259[L"cw"_k];
            V v_ch = item259[L"ch"_k];
            V v_sc = item259[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_mn = minimum({v_cw, v_ch});
            V v_dir = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_a = ((V(0.3) * v_ahr({v_k, V(0.25), V(0.7)})) * v_clamp({v_ampOf({v_ev}), V(0.6), V(1.1)}));
            if(V(v_a < V(0.01))){
                return V{};
            }
            V v_cu = (v_mn * V(0.21));
            V v_cv = (v_mn * V(0.15));
            V v_lw = maximum({V(2), (v_mn * V(0.012))});
            V v_sk = (V(0.32) * v_dir);
            V v_sh = (v_dir * v_lerp({((-v_cw) * V(0.14)), (v_cw * V(0.14)), v_k}));
            v_ctx.invoke(L"transform"_k, {V(1), V(0), v_sk, V(1), ((((-v_sk) * v_ch) / V(2)) + v_sh), V(0)});
            (v_ctx.at(L"fillStyle"_k) = v_shadeOf({v_sc}));
            V sourceentry260 = list({list({V(2.6), V(0.35)}), list({V(1), V(1)})});
            for(V entry260 : sourceentry260.each()){
                verifyBudget();
                V item261 = entry260;
                V v_w = item261[0u];
                V v_al = item261[1u];
                (v_ctx.at(L"globalAlpha"_k) = (v_a * v_al));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_x = ((-v_cw) * V(0.5)), v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(80)) : t;})(V(v_x < (v_cw * V(1.5)))); ((v_x += v_cu), (v_i++))){
                    verifyBudget();
                    V v_t = (((V((v_i % V(3)) == V(0)) ? V(2.2) : V(1)) * v_lw) * v_w);
                    v_ctx.invoke(L"rect"_k, {(v_x - (v_t / V(2))), (-V(10)), v_t, (v_ch + V(20))});
                }
                for(V v_y = (v_cv * V(0.5)), v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(60)) : t;})(V(v_y < v_ch)); ((v_y += v_cv), (v_i++))){
                    verifyBudget();
                    v_ctx.invoke(L"rect"_k, {(-v_cw), (v_y - ((v_lw * v_w) / V(2))), (v_cw * V(3)), (v_lw * v_w)});
                }
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_fxReg({L"wzSumiShibuki"_v, record({
        {L"name"_k, L"墨しぶき"_v},
        {L"en"_k, L"Ink Splash"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args262) mutable -> V {
            V v_ctx = args262[0];
            V v_ev = args262[1];
            V v_k = args262[2];
            V v_I = args262[3];
            V item263 = v_I;
            V v_cw = item263[L"cw"_k];
            V v_ch = item263[L"ch"_k];
            V v_sc = item263[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_mn = minimum({v_cw, v_ch});
            V v_a0 = v_amp1({v_ev});
            V v_g = v_E[L"outExpo"_k]({v_clamp({(v_k / V(0.3))})});
            V v_al = (V(1) - v_E[L"inQuad"_k]({v_clamp({((v_k - V(0.42)) / V(0.58))})}));
            if(V(v_al <= V(0.01))){
                return V{};
            }
            V v_left = V(root[L"r"_k]({v_s, V(1)}) < V(0.5));
            V v_ox = (v_cw * (v_left ? (V(0.1) + (V(0.1) * root[L"r"_k]({v_s, V(2)}))) : (V(0.9) - (V(0.1) * root[L"r"_k]({v_s, V(2)})))));
            V v_oy = (v_ch * (V(0.2) + (V(0.6) * root[L"r"_k]({v_s, V(3)}))));
            V v_base = V(std::atan2((((v_ch / V(2)) - v_oy)).number(), (((v_cw / V(2)) - v_ox)).number()));
            (v_ctx.at(L"fillStyle"_k) = v_inkOf({v_sc}));
            (v_ctx.at(L"globalAlpha"_k) = v_al);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < V(7)); (v_i++)){
                verifyBudget();
                V v_an = (root[L"r"_k]({v_s, v_i, V(4)}) * v_TAU);
                V v_d = (((v_mn * V(0.035)) * root[L"r"_k]({v_s, v_i, V(5)})) * v_g);
                V v_r = (((v_mn * (V(0.03) + (V(0.035) * root[L"r"_k]({v_s, v_i, V(6)})))) * v_g) * v_a0);
                v_ctx.invoke(L"moveTo"_k, {((v_ox + (V(std::cos((v_an).number())) * v_d)) + v_r), (v_oy + (V(std::sin((v_an).number())) * v_d))});
                v_ctx.invoke(L"arc"_k, {(v_ox + (V(std::cos((v_an).number())) * v_d)), (v_oy + (V(std::sin((v_an).number())) * v_d)), v_r, V(0), v_TAU});
            }
            v_ctx.invoke(L"fill"_k);
            for(V v_i = V(0); V(v_i < V(34)); (v_i++)){
                verifyBudget();
                V v_r1 = root[L"r"_k]({v_s, v_i, V(7)});
                V v_an = (v_base + (root[L"rs"_k]({v_s, v_i, V(8)}) * V(0.95)));
                V v_d = (((v_mn * (V(0.09) + ((V(0.85) * v_r1) * v_r1))) * v_g) * v_a0);
                V v_r = ((((v_mn * V(0.02)) * (V(1) - (v_r1 * V(0.8)))) * (V(0.4) + (V(0.6) * root[L"r"_k]({v_s, v_i, V(9)})))) * v_a0);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {(v_ox + (V(std::cos((v_an).number())) * v_d)), (v_oy + (V(std::sin((v_an).number())) * v_d)), (v_r * (V(1.4) + (V(2.2) * v_r1))), v_r, v_an, V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_fxReg({L"wzOrime"_v, record({
        {L"name"_k, L"紙の折り目"_v},
        {L"en"_k, L"Paper Creases"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(9)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args264) mutable -> V {
            V v_ctx = args264[0];
            V v_ev = args264[1];
            V v_k = args264[2];
            V v_I = args264[3];
            V item265 = v_I;
            V v_cw = item265[L"cw"_k];
            V v_ch = item265[L"ch"_k];
            V v_sc = item265[L"sc"_k];
            V v_e = (v_ahr({v_k, V(0.14), V(0.55)}) * v_clamp({v_ampOf({v_ev}), V(0.6), V(1.1)}));
            if(V(v_e < V(0.01))){
                return V{};
            }
            V v_mn = minimum({v_cw, v_ch});
            V v_nx = (V(v_cw >= v_ch) ? V(3) : V(2));
            V v_ny = (V(v_cw >= v_ch) ? V(2) : V(3));
            V v_dk = v_shadeOf({v_sc});
            V v_lt = v_lightOf({v_sc});
            V v_wB = (v_mn * V(0.2));
            V v_lw = maximum({V(1), (v_mn * V(0.003))});
            for(V v_i = V(0); V(v_i < v_nx); (v_i++)){
                verifyBudget();
                for(V v_j = V(0); V(v_j < v_ny); (v_j++)){
                    verifyBudget();
                    if(((v_i + v_j) % V(2))){
                        (v_ctx.at(L"globalAlpha"_k) = (V(0.09) * v_e));
                        (v_ctx.at(L"fillStyle"_k) = v_dk);
                        v_ctx.invoke(L"fillRect"_k, {((v_cw * v_i) / v_nx), ((v_ch * v_j) / v_ny), (v_cw / v_nx), (v_ch / v_ny)});
                    }
                }
            }
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            V v_crease = formula([=](Arguments args266) mutable -> V {
                V v_vert = args266[0];
                V v_pos = args266[1];
                V v_flip = args266[2];
                V v_g = formula([=](Arguments args267) mutable -> V {
                    V v_c = args267[0];
                    V v_G = (v_vert ? v_ctx.invoke(L"createLinearGradient"_k, {v_pos, V(0), (v_pos + (v_c * v_wB)), V(0)}) : v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_pos, V(0), (v_pos + (v_c * v_wB))}));
                    return v_G;
                });
                V sourceentry268 = list({(-V(1)), V(1)});
                for(V entry268 : sourceentry268.each()){
                    verifyBudget();
                    V v_sd = entry268;
                    V v_G = v_g({v_sd});
                    V v_c = (V((v_sd * v_flip) > V(0)) ? v_dk : v_lt);
                    V v_a = ((V((v_sd * v_flip) > V(0)) ? V(0.3) : V(0.2)) * v_e);
                    v_G.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_c, v_a})});
                    v_G.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_c, V(0)})});
                    (v_ctx.at(L"fillStyle"_k) = v_G);
                    if(v_vert){
                        v_ctx.invoke(L"fillRect"_k, {(V(v_sd > V(0)) ? v_pos : (v_pos - v_wB)), V(0), v_wB, v_ch});
                    }else{
                        v_ctx.invoke(L"fillRect"_k, {V(0), (V(v_sd > V(0)) ? v_pos : (v_pos - v_wB)), v_cw, v_wB});
                    }
                }
                (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_dk, (V(0.45) * v_e)}));
                if(v_vert){
                    v_ctx.invoke(L"fillRect"_k, {(v_pos - (v_lw / V(2))), V(0), v_lw, v_ch});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {V(0), (v_pos - (v_lw / V(2))), v_cw, v_lw});
                }
                return {};
            });
            for(V v_i = V(1); V(v_i < v_nx); (v_i++)){
                verifyBudget();
                v_crease({V(true), ((v_cw * v_i) / v_nx), ((v_i % V(2)) ? V(1) : (-V(1)))});
            }
            for(V v_j = V(1); V(v_j < v_ny); (v_j++)){
                verifyBudget();
                v_crease({V(false), ((v_ch * v_j) / v_ny), ((v_j % V(2)) ? (-V(1)) : V(1))});
            }
            return {};
        })}
    })});
    v_fxReg({L"wzHanafubuki"_v, record({
        {L"name"_k, L"花吹雪"_v},
        {L"en"_k, L"Petal Gust"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(14)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args269) mutable -> V {
            V v_ctx = args269[0];
            V v_ev = args269[1];
            V v_k = args269[2];
            V v_I = args269[3];
            V item270 = v_I;
            V v_cw = item270[L"cw"_k];
            V v_ch = item270[L"ch"_k];
            V v_sc = item270[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_mn = minimum({v_cw, v_ch});
            V v_dir = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_N = round((V(34) + (V(16) * v_clamp({v_ampOf({v_ev}), V(0.5), V(1.3)}))));
            V v_c1 = v_popOf({v_sc});
            V v_cols = list({v_c1, v_firstOK({list({v_sc[L"accent2"_k]}), formula([=](Arguments args271) mutable -> V {
                V v_c = args271[0];
                return V(v_ctr({v_c, v_sc[L"bg"_k]}) > V(1.4));
            }), v_c1}), root[L"mix"_k]({v_c1, v_lightOf({v_sc}), V(0.45)})});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_kk = v_clamp({((v_k * V(1.4)) - (V(0.4) * root[L"r"_k]({v_s, v_i, V(2)})))});
                if(([&](V t)->V{return bool(t) ? t : V(v_kk >= V(1));})(V(v_kk <= V(0)))){
                    continue;
                }
                V v_a = ((v_sstep({V(0), V(0.1), v_kk}) * (V(1) - v_sstep({V(0.85), V(1), v_kk}))) * V(0.92));
                V v_ph = (root[L"r"_k]({v_s, v_i, V(3)}) * v_TAU);
                V v_y0 = (v_ch * ((-V(0.25)) + (V(1.05) * root[L"r"_k]({v_s, v_i, V(4)}))));
                V v_x = (((V(v_dir > V(0)) ? (-V(0.08)) : V(1.08)) * v_cw) + (((v_dir * v_cw) * V(1.16)) * v_kk));
                V v_y = ((v_y0 + ((v_ch * V(0.36)) * v_kk)) + ((V(std::sin((((v_kk * V(9)) + v_ph)).number())) * v_mn) * V(0.035)));
                V v_sp = (v_mn * (V(0.016) + (V(0.022) * root[L"r"_k]({v_s, v_i, V(5)}))));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"rotate"_k, {(v_ph + ((v_kk * V(8)) * ((v_i % V(2)) ? V(1) : (-V(1)))))});
                v_ctx.invoke(L"scale"_k, {(V(0.3) + (V(0.7) * V(std::abs((V(std::cos((((v_kk * V(12)) + v_ph)).number()))).number())))), V(1)});
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                (v_ctx.at(L"fillStyle"_k) = v_cols[(v_i % V(3))]);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {V(0), (-v_sp)});
                v_ctx.invoke(L"quadraticCurveTo"_k, {(v_sp * V(0.95)), ((-v_sp) * V(0.1)), (v_sp * V(0.22)), v_sp});
                v_ctx.invoke(L"lineTo"_k, {V(0), (v_sp * V(0.72))});
                v_ctx.invoke(L"lineTo"_k, {((-v_sp) * V(0.22)), v_sp});
                v_ctx.invoke(L"quadraticCurveTo"_k, {((-v_sp) * V(0.95)), ((-v_sp) * V(0.1)), V(0), (-v_sp)});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })});
    v_fxReg({L"wzMaku"_v, record({
        {L"name"_k, L"定式幕"_v},
        {L"en"_k, L"Stage Curtain"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(10)},
        {L"pre"_k, V(5)},
        {L"amp"_k, V(1)},
        {L"draw"_k, formula([=](Arguments args272) mutable -> V {
            V v_ctx = args272[0];
            V v_ev = args272[1];
            V v_k = args272[2];
            V v_I = args272[3];
            V item273 = v_I;
            V v_cw = item273[L"cw"_k];
            V v_ch = item273[L"ch"_k];
            V v_sc = item273[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_b = V(0.5);
            V v_dir = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_sw = maximum({V(8), (v_cw / V(13))});
            V v_c1 = v_inkOf({v_sc});
            V v_c2 = v_popOf({v_sc});
            V v_c3 = v_firstOK({list({v_sc[L"accent2"_k], v_sc[L"sub"_k], v_sc[L"fg"_k]}), formula([=](Arguments args274) mutable -> V {
                V v_c = args274[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) > V(1.3)) : t;})(([&](V t)->V{return bool(t) ? V(v_c != v_c2) : t;})(V(v_c != v_c1)));
            }), root[L"mix"_k]({v_c1, v_c2, V(0.5)})});
            V v_cols = list({v_c1, v_c2, v_c3});
            V v_x0 = (V(v_k < v_b) ? V(0) : (v_cw * v_ioCubic({((v_k - v_b) / (V(1) - v_b))})));
            V v_x1 = (V(v_k < v_b) ? (v_cw * v_ioCubic({(v_k / v_b)})) : v_cw);
            if(V((v_x1 - v_x0) < V(0.5))){
                return V{};
            }
            if(V(v_dir < V(0))){
                v_ctx.invoke(L"translate"_k, {v_cw, V(0)});
                v_ctx.invoke(L"scale"_k, {(-V(1)), V(1)});
            }
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_x0, V(0), (v_x1 - v_x0), v_ch});
            v_ctx.invoke(L"clip"_k);
            V v_an = (V(v_k < v_b) ? v_x1 : (v_x0 + v_cw));
            for(V v_i = V(0), v_x = (v_an - v_sw); ([&](V t)->V{return bool(t) ? V(v_i < V(40)) : t;})(V(v_x > (v_x0 - v_sw))); ((v_i++), (v_x -= v_sw))){
                verifyBudget();
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                (v_ctx.at(L"fillStyle"_k) = v_cols[(v_i % V(3))]);
                v_ctx.invoke(L"fillRect"_k, {v_x, V(0), (v_sw + V(0.6)), v_ch});
                (v_ctx.at(L"globalAlpha"_k) = V(0.16));
                (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
                v_ctx.invoke(L"fillRect"_k, {v_x, V(0), (v_sw * V(0.14)), v_ch});
            }
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            (v_ctx.at(L"fillStyle"_k) = v_c1);
            v_ctx.invoke(L"fillRect"_k, {v_x0, V(0), (v_x1 - v_x0), maximum({V(3), (v_ch * V(0.03))})});
            (v_ctx.at(L"globalAlpha"_k) = V(0.3));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            v_ctx.invoke(L"fillRect"_k, {(V(v_k < v_b) ? (v_x1 - (v_sw * V(0.2))) : v_x0), V(0), (v_sw * V(0.2)), v_ch});
            return {};
        })}
    })});
    V v_trReg = formula([=](Arguments args275) mutable -> V {
        V v_k = args275[0];
        V v_d = args275[1];
        return v_reg({L"trans"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args276) mutable -> V {
                V v_ctx = args276[0];
                V v_A = args276[1];
                V v_B = args276[2];
                V v_p = args276[3];
                V v_I = args276[4];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup277{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    if(V(!V(v_p > V(0)))){
                        v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
                    }else{
                        if(V(v_p >= V(1))){
                            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
                        }else{
                            v_d.invoke(L"draw"_k, {v_ctx, v_A, v_B, v_p, v_I, ([&](V t)->V{return bool(t) ? t : record();})(v_I[L"P"_k])});
                        }
                    }
                }}
                return {};
            })}
        })})});
    });
    v_trReg({L"wzFusumaPass"_v, record({
        {L"name"_k, L"襖渡し"_v},
        {L"en"_k, L"Sliding Door Handover"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.55)},
        {L"ae"_k, L"doorsOpen"_v},
        {L"plan"_k, formula([=](Arguments args278) mutable -> V {
            V v_rng = args278[0];
            return record({{L"n"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(2)})})}, {L"k"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"draw"_k, formula([=](Arguments args279) mutable -> V {
            V v_ctx = args279[0];
            V v_A = args279[1];
            V v_B = args279[2];
            V v_p = args279[3];
            V v_I = args279[4];
            V v_Q = args279[5];
            V item280 = v_I;
            V v_cw = item280[L"cw"_k];
            V v_ch = item280[L"ch"_k];
            V v_sc = item280[L"sc"_k];
            V v_mn = minimum({v_cw, v_ch});
            V v_c = (V(v_p < V(0.44)) ? v_ioCubic({(v_p / V(0.44))}) : (V(v_p < V(0.56)) ? V(1) : (V(1) - v_ioCubic({((v_p - V(0.56)) / V(0.44))}))));
            v_ctx.invoke(L"drawImage"_k, {(V(v_p < V(0.5)) ? v_A : v_B), V(0), V(0)});
            if(V(v_c <= V(0.001))){
                return V{};
            }
            V v_paper = v_paperOf({v_sc});
            V v_frame = v_inkOf({v_sc});
            V v_acc = v_popOf({v_sc});
            V v_lw = maximum({V(2), (v_mn * V(0.012))});
            V v_pw = (v_cw / V(2));
            V v_half = (v_pw * v_c);
            V sourceentry281 = list({(-V(1)), V(1)});
            for(V entry281 : sourceentry281.each()){
                verifyBudget();
                V v_sd = entry281;
                V v_x0 = (V(v_sd < V(0)) ? (v_half - v_pw) : (v_cw - v_half));
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                (v_ctx.at(L"fillStyle"_k) = v_paper);
                v_ctx.invoke(L"fillRect"_k, {v_x0, V(0), (v_pw + V(0.5)), v_ch});
                if(v_Q[L"k"_k]){
                    (v_ctx.at(L"globalAlpha"_k) = V(0.16));
                    (v_ctx.at(L"fillStyle"_k) = v_acc);
                    V sourceentry282 = list({list({V(0.24), V(0.1), V(0.7)}), list({V(0.3), V(0.35), V(0.95)}), list({V(0.72), V(0.05), V(0.55)})});
                    for(V entry282 : sourceentry282.each()){
                        verifyBudget();
                        V item283 = entry282;
                        V v_fy = item283[0u];
                        V v_f0 = item283[1u];
                        V v_f1 = item283[2u];
                        V v_y = (v_ch * v_fy);
                        V v_h = (v_ch * V(0.035));
                        V v_xa = (v_x0 + (v_pw * (V(v_sd < V(0)) ? v_f0 : (V(1) - v_f1))));
                        V v_w = (v_pw * (v_f1 - v_f0));
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"moveTo"_k, {(v_xa + (v_h / V(2))), v_y});
                        v_ctx.invoke(L"lineTo"_k, {((v_xa + v_w) - (v_h / V(2))), v_y});
                        v_ctx.invoke(L"arc"_k, {((v_xa + v_w) - (v_h / V(2))), (v_y + (v_h / V(2))), (v_h / V(2)), ((-v_PI) / V(2)), (v_PI / V(2))});
                        v_ctx.invoke(L"lineTo"_k, {(v_xa + (v_h / V(2))), (v_y + v_h)});
                        v_ctx.invoke(L"arc"_k, {(v_xa + (v_h / V(2))), (v_y + (v_h / V(2))), (v_h / V(2)), (v_PI / V(2)), (v_PI * V(1.5))});
                        v_ctx.invoke(L"fill"_k);
                    }
                }
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                (v_ctx.at(L"fillStyle"_k) = v_frame);
                v_ctx.invoke(L"fillRect"_k, {v_x0, V(0), v_pw, (v_lw * V(2.2))});
                v_ctx.invoke(L"fillRect"_k, {v_x0, (v_ch - (v_lw * V(2.2))), v_pw, (v_lw * V(2.2))});
                v_ctx.invoke(L"fillRect"_k, {v_x0, V(0), (v_lw * V(1.6)), v_ch});
                v_ctx.invoke(L"fillRect"_k, {((v_x0 + v_pw) - (v_lw * V(1.6))), V(0), (v_lw * V(1.6)), v_ch});
                if(V(([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"n"_k]) > V(1))){
                    v_ctx.invoke(L"fillRect"_k, {((v_x0 + (v_pw / V(2))) - (v_lw * V(0.6))), V(0), (v_lw * V(1.2)), v_ch});
                }
                V v_hx = (V(v_sd < V(0)) ? ((v_x0 + v_pw) - (v_mn * V(0.075))) : (v_x0 + (v_mn * V(0.075))));
                V v_r = (v_mn * V(0.024));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_hx, (v_ch / V(2)), v_r, V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"strokeStyle"_k) = v_acc);
                (v_ctx.at(L"lineWidth"_k) = (v_lw * V(0.7)));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_hx, (v_ch / V(2)), v_r, V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_trReg({L"wzMakimonoRoll"_v, record({
        {L"name"_k, L"巻物送り"_v},
        {L"en"_k, L"Scroll Roll"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.55)},
        {L"ae"_k, L"wipe"_v},
        {L"plan"_k, formula([=](Arguments args284) mutable -> V {
            V v_rng = args284[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"draw"_k, formula([=](Arguments args285) mutable -> V {
            V v_ctx = args285[0];
            V v_A = args285[1];
            V v_B = args285[2];
            V v_p = args285[3];
            V v_I = args285[4];
            V v_Q = args285[5];
            V item286 = v_I;
            V v_cw = item286[L"cw"_k];
            V v_ch = item286[L"ch"_k];
            V v_sc = item286[L"sc"_k];
            V v_mn = minimum({v_cw, v_ch});
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            V v_d = maximum({V(12), (v_mn * V(0.09))});
            V v_e = v_ioCubic({v_p});
            V v_X = (V(v_dir > V(0)) ? v_lerp({(-v_d), (v_cw + v_d), v_e}) : v_lerp({(v_cw + v_d), (-v_d), v_e}));
            V v_xa = (v_X - (v_d / V(2)));
            V v_xb = (v_X + (v_d / V(2)));
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            if(V(v_dir > V(0))){
                v_ctx.invoke(L"rect"_k, {V(0), V(0), maximum({V(0), v_xa}), v_ch});
            }else{
                v_ctx.invoke(L"rect"_k, {v_xb, V(0), maximum({V(0), (v_cw - v_xb)}), v_ch});
            }
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            V v_sw = (v_d * V(1.3));
            V v_G0 = (V(v_dir > V(0)) ? v_ctx.invoke(L"createLinearGradient"_k, {v_xa, V(0), (v_xa - v_sw), V(0)}) : v_ctx.invoke(L"createLinearGradient"_k, {v_xb, V(0), (v_xb + v_sw), V(0)}));
            v_G0.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.32)"_v});
            v_G0.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0)"_v});
            (v_ctx.at(L"fillStyle"_k) = v_G0);
            v_ctx.invoke(L"fillRect"_k, {(V(v_dir > V(0)) ? (v_xa - v_sw) : v_xb), V(0), v_sw, v_ch});
            (v_ctx.at(L"fillStyle"_k) = v_paperOf({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {v_xa, V(0), v_d, v_ch});
            V v_sx0 = (V(v_dir > V(0)) ? v_xb : (v_xa - (v_d * V(1.6))));
            V v_s0 = v_clamp({v_sx0, V(0), (v_cw - V(1))});
            V v_s1 = v_clamp({(v_sx0 + (v_d * V(1.6))), V(1), v_cw});
            if(V((v_s1 - v_s0) > V(1))){
                (v_ctx.at(L"globalAlpha"_k) = V(0.85));
                v_ctx.invoke(L"drawImage"_k, {v_A, v_s0, V(0), (v_s1 - v_s0), v_ch, v_xa, V(0), v_d, v_ch});
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            V v_G = v_ctx.invoke(L"createLinearGradient"_k, {v_xa, V(0), v_xb, V(0)});
            v_G.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.62)"_v});
            v_G.invoke(L"addColorStop"_k, {V(0.3), L"rgba(0,0,0,0.08)"_v});
            v_G.invoke(L"addColorStop"_k, {V(0.55), L"rgba(0,0,0,0.12)"_v});
            v_G.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0.66)"_v});
            (v_ctx.at(L"fillStyle"_k) = v_G);
            v_ctx.invoke(L"fillRect"_k, {v_xa, V(0), v_d, v_ch});
            V v_capH = maximum({V(4), (v_ch * V(0.035))});
            (v_ctx.at(L"fillStyle"_k) = v_inkOf({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {(v_xa - (v_d * V(0.12))), V(0), (v_d * V(1.24)), v_capH});
            v_ctx.invoke(L"fillRect"_k, {(v_xa - (v_d * V(0.12))), (v_ch - v_capH), (v_d * V(1.24)), v_capH});
            (v_ctx.at(L"fillStyle"_k) = v_popOf({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {(v_xa - (v_d * V(0.12))), v_capH, (v_d * V(1.24)), (v_capH * V(0.22))});
            v_ctx.invoke(L"fillRect"_k, {(v_xa - (v_d * V(0.12))), (v_ch - (v_capH * V(1.22))), (v_d * V(1.24)), (v_capH * V(0.22))});
            return {};
        })}
    })});
    v_trReg({L"wzMawariButai"_v, record({
        {L"name"_k, L"回り舞台"_v},
        {L"en"_k, L"Revolving Stage"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.6)},
        {L"ae"_k, L"spinOut"_v},
        {L"plan"_k, formula([=](Arguments args287) mutable -> V {
            V v_rng = args287[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"draw"_k, formula([=](Arguments args288) mutable -> V {
            V v_ctx = args288[0];
            V v_A = args288[1];
            V v_B = args288[2];
            V v_p = args288[3];
            V v_I = args288[4];
            V v_Q = args288[5];
            V item289 = v_I;
            V v_cw = item289[L"cw"_k];
            V v_ch = item289[L"ch"_k];
            V v_sc = item289[L"sc"_k];
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            V v_e = v_ioCubic({v_p});
            V v_R = (maximum({v_cw, v_ch}) * V(1.9));
            V v_px = (v_cw / V(2));
            V v_py = ((v_ch / V(2)) + v_R);
            V v_al = ((V(2) * V(std::atan((((v_cw / V(2)) / (v_R - (v_ch / V(2))))).number()))) * V(1.32));
            (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({root[L"mix"_k]({([&](V t)->V{return bool(t) ? t : v_sc;})(v_I[L"scPrev"_k])[L"bg"_k], v_sc[L"bg"_k], v_p}), L"#000000"_v, V(0.55)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            V v_put = formula([=](Arguments args290) mutable -> V {
                V v_C = args290[0];
                V v_ang = args290[1];
                V v_dimA = args290[2];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_px, v_py});
                v_ctx.invoke(L"rotate"_k, {v_ang});
                v_ctx.invoke(L"translate"_k, {(-v_px), (-v_py)});
                v_ctx.invoke(L"drawImage"_k, {v_C, V(0), V(0)});
                if(V(v_dimA > V(0.003))){
                    (v_ctx.at(L"globalAlpha"_k) = v_dimA);
                    (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
                    v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
                }
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            v_put({v_A, (((-v_dir) * v_al) * v_e), (V(0.4) * v_e)});
            v_put({v_B, ((v_dir * v_al) * (V(1) - v_e)), (V(0.4) * (V(1) - v_e))});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_px, v_py});
            v_ctx.invoke(L"rotate"_k, {((v_dir * v_al) * (V(0.5) - v_e))});
            (v_ctx.at(L"fillStyle"_k) = v_inkOf({v_sc}));
            (v_ctx.at(L"globalAlpha"_k) = v_bell({v_p}));
            V v_lw = maximum({V(2), (minimum({v_cw, v_ch}) * V(0.008))});
            v_ctx.invoke(L"fillRect"_k, {((-v_lw) / V(2)), ((-v_R) - v_ch), v_lw, (v_ch * V(2))});
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
}
}
