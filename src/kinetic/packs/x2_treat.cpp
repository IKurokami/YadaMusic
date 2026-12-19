// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_treat
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_treat(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2treat"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_k = args1[0];
        V v_d = args1[1];
        return root[L"register"_k]({L"treat"_v, v_k, v_d, v_P});
    });
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
    V v_ctr = formula([=](Arguments args2) mutable -> V {
        V v_a = args2[0];
        V v_b = args2[1];
        return root[L"contrast"_k]({v_a, v_b});
    });
    V v_isDark = formula([=](Arguments args3) mutable -> V {
        V v_c = args3[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_firstOK = formula([=](Arguments args4) mutable -> V {
        V v_list = args4[0];
        V v_test = args4[1];
        V v_fb = args4[2];
        V sourceentry5 = v_list;
        for(V entry5 : sourceentry5.each()){
            verifyBudget();
            V v_c = entry5;
            if(([&](V t)->V{return bool(t) ? v_test({v_c}) : t;})(v_c)){
                return v_c;
            }
        }
        return v_fb;
    });
    V v_best = formula([=](Arguments args6) mutable -> V {
        V v_list = args6[0];
        V v_against = args6[1];
        V v_b = v_list[V(0)];
        V v_bv = (-V(1));
        V sourceentry7 = v_list;
        for(V entry7 : sourceentry7.each()){
            verifyBudget();
            V v_c = entry7;
            if(V(!v_c)){
                continue;
            }
            V v_v = v_ctr({v_c, v_against});
            if(V(v_v > v_bv)){
                (v_bv = v_v);
                (v_b = v_c);
            }
        }
        return v_b;
    });
    V v_accentFor = formula([=](Arguments args8) mutable -> V {
        V v_sc = args8[0];
        V v_col = args8[1];
        V v_min = fallback(args8[2], V(1.6));
        return v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}), formula([=](Arguments args9) mutable -> V {
            V v_c = args9[0];
            return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.5)) : t;})(V(v_ctr({v_c, v_col}) >= v_min));
        }), root[L"fitContrast"_k]({v_sc[L"accent"_k], v_col, (v_min + V(0.3))})});
    });
    V v_twoTone = formula([=](Arguments args10) mutable -> V {
        V v_sc = args10[0];
        V v_col = args10[1];
        return v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}), formula([=](Arguments args11) mutable -> V {
            V v_c = args11[0];
            return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2)) : t;})(V(v_ctr({v_c, v_col}) >= V(1.5)));
        }), root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.45)})});
    });
    V v_textOn = formula([=](Arguments args12) mutable -> V {
        V v_box = args12[0];
        V v_pref = args12[1];
        V v_sc = args12[2];
        return (V(v_ctr({v_pref, v_box}) >= V(3)) ? v_pref : v_best({list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], L"#111111"_v, L"#FFFFFF"_v}), v_box}));
    });
    V v_markCol = formula([=](Arguments args13) mutable -> V {
        V v_sc = args13[0];
        V v_col = args13[1];
        return v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_col}), formula([=](Arguments args14) mutable -> V {
            V v_c = args14[0];
            return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2));
        }), v_col});
    });
    V v_shadeCol = formula([=](Arguments args15) mutable -> V {
        V v_sc = args15[0];
        V v_col = args15[1];
        return (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_accentFor({v_sc, v_col, V(1.5)}), V(0.5)}) : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.32)}));
    });
    V v_TR = L"rgba(0,0,0,0)"_v;
    V v_onPlate = formula([=](Arguments args16) mutable -> V {
        V v_sc = args16[0];
        V v_col = args16[1];
        return V(v_ctr({v_col, v_sc[L"bg"_k]}) < V(1.5));
    });
    V v_alive = formula([=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_amin = fallback(args17[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    V v_colOf = formula([=](Arguments args18) mutable -> V {
        V v_env = args18[0];
        V v_it = args18[1];
        return ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"fg"_k];})(v_it[L"color"_k]);
    });
    V v_addPre = formula([=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_f = args19[1];
        V v_p = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_p ? formula([=](Arguments args20) mutable -> V {
            V v_e = args20[0];
            V v_i = args20[1];
            v_p({v_e, v_i});
            v_f({v_e, v_i});
            return {};
        }) : v_f));
        return {};
    });
    V v_addPost = formula([=](Arguments args21) mutable -> V {
        V v_it = args21[0];
        V v_f = args21[1];
        V v_p = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_p ? formula([=](Arguments args22) mutable -> V {
            V v_e = args22[0];
            V v_i = args22[1];
            V v_b = args22[2];
            v_p({v_e, v_i, v_b});
            v_f({v_e, v_i, v_b});
            return {};
        }) : v_f));
        return {};
    });
    V v_sized = formula([=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_env = args23[1];
        V v_f = args23[2];
        v_f({v_it, v_env});
        v_addPre({v_it, formula([=](Arguments args24) mutable -> V {
            V v_e = args24[0];
            V v_i = args24[1];
            return v_f({v_i, v_e});
        })});
        return {};
    });
    V v_inP = formula([=](Arguments args25) mutable -> V {
        V v_env = args25[0];
        V v_it = args25[1];
        V v_d = args25[2];
        V v_len = args25[3];
        return v_clamp({(((v_env[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k])) - v_d) / v_len)});
    });
    V v_outK = formula([=](Arguments args26) mutable -> V {
        V v_e = args26[0];
        return (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]}));
    });
    V v_isSp = formula([=](Arguments args27) mutable -> V {
        V v_ch = args27[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_glyphN = formula([=](Arguments args28) mutable -> V {
        V v_t = args28[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t))}).invoke(L"filter"_k, {formula([&](Arguments args29) mutable -> V {
            V v_c = args29[0];
            return v_c.invoke(L"trim"_k);
        })})[L"length"_k];
    });
    V v_lineLike = formula([=](Arguments args30) mutable -> V {
        V v_env = args30[0];
        V v_it = args30[1];
        return ([&](V t)->V{return bool(t) ? t : V(v_glyphN({v_env[L"cut"_k][L"text"_k]}) <= V(1));})(V(v_glyphN({v_it[L"text"_k]}) >= V(2)));
    });
    V v_altIx = formula([=](Arguments args31) mutable -> V {
        V v_it = args31[0];
        V v_one = V(v_glyphN({v_it[L"text"_k]}) < V(2));
        V v_off = (v_it[L"mi"_k] | V(0));
        return formula([=](Arguments args32) mutable -> V {
            V v_gi = args32[0];
            V v_g = args32[1];
            return (v_one ? v_off : (v_g[L"ci"_k] + v_g[L"li"_k]));
        });
    });
    V v_inPieces = formula([=](Arguments args33) mutable -> V {
        V v_env = args33[0];
        V v_it = args33[1];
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
    V v_pieceLag = formula([=](Arguments args34) mutable -> V {
        V v_env = args34[0];
        V v_it = args34[1];
        V v_c = v_env[L"cut"_k];
        V v_en = root[L"ENTER"_k][([&](V t)->V{return bool(t) ? t : v_c[L"enter"_k];})(v_it[L"enter"_k])];
        return (([&](V t)->V{return bool(t) ? v_en[L"pieces"_k] : t;})(v_en) ? ((v_c[L"inDur"_k] * V(1.3)) + V(0.05)) : V(0));
    });
    V v_tracing = formula([=](Arguments args35) mutable -> V {
        V v_i = args35[0];
        return ([&](V t)->V{return bool(t) ? V(v_i[L"dash"_k] < V(1)) : t;})(V((v_i[L"dash"_k]).present()));
    });
    V v_withFx = formula([=](Arguments args36) mutable -> V {
        V v_env = args36[0];
        V v_it = args36[1];
        V v_fn = args36[2];
        V v_local = fallback(args36[3], V(true));
        V v_ctx = v_env[L"ctx"_k];
        V v_W = v_env[L"W"_k];
        V v_H = v_env[L"H"_k];
        v_ctx.invoke(L"save"_k);
        if(([&](V t)->V{return bool(t) ? v_env[L"allowFilter"_k] : t;})(V(v_it[L"blur"_k] > V(0.4)))){
            (v_ctx.at(L"filter"_k) = (L"blur("_v + string((v_it[L"blur"_k] * v_env[L"scale"_k]).invoke(L"toFixed"_k, {V(1)})) + L"px)"_v));
        }
        if(v_it[L"clip"_k]){
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_it[L"clip"_k][V(0)], (-v_H), (v_it[L"clip"_k][V(1)] - v_it[L"clip"_k][V(0)]), (v_H * V(3))});
            v_ctx.invoke(L"clip"_k);
        }
        if(v_it[L"clipY"_k]){
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(-v_W), v_it[L"clipY"_k][V(0)], (v_W * V(3)), (v_it[L"clipY"_k][V(1)] - v_it[L"clipY"_k][V(0)])});
            v_ctx.invoke(L"clip"_k);
        }
        if(v_it[L"clipFn"_k]){
            v_ctx.invoke(L"beginPath"_k);
            v_it.invoke(L"clipFn"_k, {v_ctx, v_env, v_it});
            v_ctx.invoke(L"clip"_k);
        }
        V v_run = formula([=](Arguments ) mutable -> V {
            if(V(!v_local)){
                v_fn({});
                return V{};
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
            if(v_it[L"rot"_k]){
                v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
            }
            if(v_it[L"skew"_k]){
                v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_it[L"skew"_k] * v_DEG)).number())), V(1), V(0), V(0)});
            }
            v_fn({});
            v_ctx.invoke(L"restore"_k);
            return {};
        });
        {OnExit cleanup42{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            if(([&](V t)->V{return bool(t) ? v_it[L"vbands"_k][L"length"_k] : t;})(v_it[L"vbands"_k])){
                V sourceentry38 = v_it[L"vbands"_k];
                for(V entry38 : sourceentry38.each()){
                    verifyBudget();
                    V item39 = entry38;
                    V v_x0 = item39[0u];
                    V v_x1 = item39[1u];
                    V v_dy = item39[2u];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {v_x0, ((-v_H) * V(2)), (v_x1 - v_x0), (v_H * V(5))});
                    v_ctx.invoke(L"clip"_k);
                    v_ctx.invoke(L"translate"_k, {V(0), v_dy});
                    v_run({});
                    v_ctx.invoke(L"restore"_k);
                }
            }else{
                if(([&](V t)->V{return bool(t) ? v_it[L"bands"_k][L"length"_k] : t;})(v_it[L"bands"_k])){
                    V sourceentry40 = v_it[L"bands"_k];
                    for(V entry40 : sourceentry40.each()){
                        verifyBudget();
                        V item41 = entry40;
                        V v_y0 = item41[0u];
                        V v_y1 = item41[1u];
                        V v_dx = item41[2u];
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"rect"_k, {((-v_W) * V(2)), v_y0, (v_W * V(5)), (v_y1 - v_y0)});
                        v_ctx.invoke(L"clip"_k);
                        v_ctx.invoke(L"translate"_k, {v_dx, V(0)});
                        v_run({});
                        v_ctx.invoke(L"restore"_k);
                    }
                    V v_lo = v_it[L"bands"_k][V(0)][V(0)];
                    V v_hi = v_it[L"bands"_k][(v_it[L"bands"_k][L"length"_k] - V(1))][V(1)];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {((-v_W) * V(2)), ((-v_H) * V(3)), (v_W * V(5)), (v_lo + (v_H * V(3)))});
                    v_ctx.invoke(L"rect"_k, {((-v_W) * V(2)), v_hi, (v_W * V(5)), (v_H * V(4))});
                    v_ctx.invoke(L"clip"_k);
                    v_run({});
                    v_ctx.invoke(L"restore"_k);
                }else{
                    v_run({});
                }
            }
        }}
        return {};
    });
    V v_lineSpans = formula([=](Arguments args43) mutable -> V {
        V v_it = args43[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_map = cache();
        V sourceentry44 = v_lay;
        for(V entry44 : sourceentry44.each()){
            verifyBudget();
            V v_g = entry44;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            if(v_it[L"charFn"_k]){
                V v_c = v_it.invoke(L"charFn"_k, {v_g[L"i"_k], v_g, v_lay[L"N"_k]});
                if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_c[L"a"_k] < V(0.05)) : t;})(V((v_c[L"a"_k]).present()));})(v_c[L"hide"_k]) : t;})(v_c)){
                    continue;
                }
            }
            V v_a0 = (v_it[L"vertical"_k] ? ((v_g[L"y"_k] - (v_g[L"h"_k] / V(2))) * v_sy) : ((v_g[L"x"_k] - (v_g[L"w"_k] / V(2))) * v_sx));
            V v_a1 = (v_it[L"vertical"_k] ? ((v_g[L"y"_k] + (v_g[L"h"_k] / V(2))) * v_sy) : ((v_g[L"x"_k] + (v_g[L"w"_k] / V(2))) * v_sx));
            V v_L = v_map.invoke(L"get"_k, {v_g[L"li"_k]});
            if(V(!v_L)){
                v_map.invoke(L"set"_k, {v_g[L"li"_k], record({{L"li"_k, v_g[L"li"_k]}, {L"a0"_k, v_a0}, {L"a1"_k, v_a1}, {L"c"_k, (v_it[L"vertical"_k] ? (v_g[L"x"_k] * v_sx) : (v_g[L"y"_k] * v_sy))}, {L"n"_k, V(1)}})});
            }else{
                (v_L.at(L"a0"_k) = minimum({v_L[L"a0"_k], v_a0}));
                (v_L.at(L"a1"_k) = maximum({v_L[L"a1"_k], v_a1}));
                (v_L.at(L"n"_k)++);
            }
        }
        return flatten({v_map.invoke(L"values"_k)}).invoke(L"sort"_k, {formula([&](Arguments args45) mutable -> V {
            V v_a = args45[0];
            V v_b = args45[1];
            return (v_a[L"li"_k] - v_b[L"li"_k]);
        })});
    });
    V v_glyphList = formula([=](Arguments args46) mutable -> V {
        V v_it = args46[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry47 = v_lay;
        for(V entry47 : sourceentry47.each()){
            verifyBudget();
            V v_g = entry47;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            V v_c = (v_it[L"charFn"_k] ? v_it.invoke(L"charFn"_k, {v_g[L"i"_k], v_g, v_lay[L"N"_k]}) : V(nullptr));
            if(([&](V t)->V{return bool(t) ? v_c[L"hide"_k] : t;})(v_c)){
                continue;
            }
            v_out.invoke(L"push"_k, {record({{L"g"_k, v_g}, {L"x"_k, (((v_g[L"x"_k] * v_sx) + (v_g[L"vx"_k] * v_sx)) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dx"_k] : t;})(v_c)))}, {L"y"_k, (((v_g[L"y"_k] * v_sy) + (v_g[L"vy"_k] * v_sy)) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dy"_k] : t;})(v_c)))}, {L"y0"_k, ((v_g[L"y"_k] * v_sy) + (v_g[L"vy"_k] * v_sy))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}, {L"s"_k, (([&](V t)->V{return bool(t) ? V((v_c[L"s"_k]).present()) : t;})(v_c) ? v_c[L"s"_k] : V(1))}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"rot"_k] : t;})(v_c))}, {L"a"_k, (([&](V t)->V{return bool(t) ? V((v_c[L"a"_k]).present()) : t;})(v_c) ? v_c[L"a"_k] : V(1))}})});
        }
        return v_out;
    });
    V v_bare = formula([=](Arguments args48) mutable -> V {
        V v_i = args48[0];
        V v_extra = args48[1];
        return assign({record(), v_i, record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"patternBg"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}, {L"strokeDash"_k, V(nullptr)}, {L"strokeUnder"_k, V(false)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"clip"_k, V(nullptr)}, {L"clipY"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"blend"_k, V(nullptr)}, {L"_lay"_k, V(nullptr)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)});
    });
    V v_itemBox = formula([=](Arguments args49) mutable -> V {
        V v_i = args49[0];
        V v_m = root[L"measure"_k]({v_i});
        V v_cx = V(0);
        V v_cy = V(0);
        if(v_i[L"vertical"_k]){
            if(V(v_i[L"align"_k] == L"left"_v)){
                (v_cy = (v_m[L"h"_k] / V(2)));
            }
        }else{
            if(V(v_i[L"align"_k] == L"left"_v)){
                (v_cx = (v_m[L"w"_k] / V(2)));
            }else{
                if(V(v_i[L"align"_k] == L"right"_v)){
                    (v_cx = ((-v_m[L"w"_k]) / V(2)));
                }
            }
        }
        return record({{L"cx"_k, v_cx}, {L"cy"_k, v_cy}, {L"hw"_k, (v_m[L"w"_k] / V(2))}, {L"hh"_k, (v_m[L"h"_k] / V(2))}});
    });
    V v_rotOff = formula([=](Arguments args50) mutable -> V {
        V v_i = args50[0];
        V v_dx = args50[1];
        V v_dy = args50[2];
        if(V(!v_i[L"rot"_k])){
            return list({v_dx, v_dy});
        }
        V v_a = (v_i[L"rot"_k] * v_DEG);
        V v_c = V(std::cos((v_a).number()));
        V v_s = V(std::sin((v_a).number()));
        return list({((v_dx * v_c) - (v_dy * v_s)), ((v_dx * v_s) + (v_dy * v_c))});
    });
    V v_uv = formula([=](Arguments args51) mutable -> V {
        V v_V = args51[0];
        V v_u = args51[1];
        V v_v = args51[2];
        return (v_V ? list({v_v, v_u}) : list({v_u, v_v}));
    });
    v_reg({L"xoRampAcross"_v, record({
        {L"name"_k, L"横流し色"_v},
        {L"en"_k, L"Colour Ramp"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"gradientV"_v},
        {L"plan"_k, formula([=](Arguments args52) mutable -> V {
            V v_rng = args52[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"ramp"_v, L"ramp"_v, L"mid"_v})})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"apply"_k, formula([=](Arguments args53) mutable -> V {
            V v_env = args53[0];
            V v_it = args53[1];
            V v_Pt = args53[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_c2 = v_twoTone({v_sc, v_col});
            V v_n = v_glyphN({v_it[L"text"_k]});
            V v_whole = v_glyphN({v_env[L"cut"_k][L"text"_k]});
            V v_mi = v_it[L"mi"_k];
            V v_uOf;
            if(V(v_n >= V(2))){
                (v_uOf = formula([=](Arguments args54) mutable -> V {
                    V v_g = args54[0];
                    return (V(v_g[L"n"_k] > V(1)) ? (v_g[L"ci"_k] / (v_g[L"n"_k] - V(1))) : V(0.5));
                }));
            }else{
                if(([&](V t)->V{return bool(t) ? V(v_mi < v_whole) : t;})(([&](V t)->V{return bool(t) ? V(v_mi == round(v_mi)) : t;})(([&](V t)->V{return bool(t) ? V((v_mi).present()) : t;})(V(v_whole >= V(2)))))){
                    V v_u = (v_mi / (v_whole - V(1)));
                    (v_uOf = formula([=](Arguments ) mutable -> V {
                        return v_u;
                    }));
                }else{
                    return V{};
                }
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args56) mutable -> V {
                V v_gi = args56[0];
                V v_g = args56[1];
                V v_u = v_uOf({v_g});
                if(v_Pt[L"rev"_k]){
                    (v_u = (V(1) - v_u));
                }
                V v_f = (V(v_Pt[L"v"_k] == L"mid"_v) ? (V(1) - V(std::abs((((v_u * V(2)) - V(1))).number()))) : v_u);
                return (V(v_f <= V(0.01)) ? V(nullptr) : record({{L"color"_k, root[L"mix"_k]({v_col, v_c2, v_f})}}));
            })});
            return {};
        })}
    })});
    v_reg({L"xoBeltBand"_v, record({
        {L"name"_k, L"中帯色"_v},
        {L"en"_k, L"Belt Band"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"splitColor"_v},
        {L"plan"_k, formula([=](Arguments args57) mutable -> V {
            V v_rng = args57[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {V(0.36), V(0.43)})}, {L"h"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.26)})}});
        })},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_Pt = args58[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_c2 = v_twoTone({v_sc, v_col});
            V v_a = v_Pt[L"at"_k];
            V v_b = (v_Pt[L"at"_k] + v_Pt[L"h"_k]);
            V v_g = (v_onPlate({v_sc, v_col}) ? V(0) : V(0.02));
            V v_gc = v_sc[L"bg"_k];
            (v_it.at(L"gradient"_k) = list({list({V(0), v_col}), list({v_a, v_col}), list({v_a, v_gc}), list({(v_a + v_g), v_gc}), list({(v_a + v_g), v_c2}), list({(v_b - v_g), v_c2}), list({(v_b - v_g), v_gc}), list({v_b, v_gc}), list({v_b, v_col}), list({V(1), v_col})}));
            return {};
        })}
    })});
    v_reg({L"xoFoldHalf"_v, record({
        {L"name"_k, L"折り目"_v},
        {L"en"_k, L"Folded Halves"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"splitColor"_v},
        {L"plan"_k, formula([=](Arguments args59) mutable -> V {
            V v_rng = args59[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"tone"_v, L"tone"_v, L"acc"_v})})}, {L"at"_k, v_rng.invoke(L"range"_k, {(-V(0.04)), V(0.04)})}});
        })},
        {L"apply"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_it = args60[1];
            V v_Pt = args60[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_c2 = (V(v_Pt[L"v"_k] == L"acc"_v) ? v_twoTone({v_sc, v_col}) : (V(root[L"lum"_k]({v_col}) < V(0.5)) ? root[L"mix"_k]({v_col, L"#FFFFFF"_v, V(0.42)}) : root[L"mix"_k]({v_col, L"#000000"_v, V(0.36)})));
            if(([&](V t)->V{return bool(t) ? t : V(v_ctr({v_c2, v_col}) < V(1.25));})(V(v_ctr({v_c2, v_sc[L"bg"_k]}) < V(1.6)))){
                (v_c2 = root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.5)}));
            }
            V v_fnA = formula([=](Arguments ) mutable -> V {
                return record({{L"clipX"_k, list({(-V(0.8)), v_Pt[L"at"_k]})}});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {v_fnA});
            v_addPre({v_it, formula([=](Arguments args62) mutable -> V {
                V v_e = args62[0];
                V v_i = args62[1];
                if(v_tracing({v_i})){
                    return V{};
                }
                V v_rest = v_i[L"charFns"_k].invoke(L"filter"_k, {formula([&](Arguments args63) mutable -> V {
                    V v_f = args63[0];
                    return V(v_f != v_fnA);
                })});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"color"_k, v_c2}, {L"strokeColor"_k, v_c2}, {L"charFn"_k, root[L"combineChar"_k]({v_rest})}})})});
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoDiagSplit"_v, record({
        {L"name"_k, L"斜め二色"_v},
        {L"en"_k, L"Diagonal Split"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"splitColor"_v},
        {L"plan"_k, formula([=](Arguments args65) mutable -> V {
            V v_rng = args65[0];
            return record({{L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(24), V(32), V(40), V(148), V(156)})})}, {L"at"_k, v_rng.invoke(L"range"_k, {(-V(0.12)), V(0.12)})}});
        })},
        {L"apply"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V v_it = args66[1];
            V v_Pt = args66[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_c2 = v_twoTone({v_sc, v_col});
            v_addPost({v_it, formula([=](Arguments args67) mutable -> V {
                V v_e = args67[0];
                V v_i = args67[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_q = (v_E[L"outCubic"_k]({v_inP({v_e, v_i, (v_e[L"cut"_k][L"inDur"_k] * V(0.3)), V(0.5)})}) * v_outK({v_e}));
                if(V(v_q <= V(0.01))){
                    return V{};
                }
                V v_B = v_itemBox({v_i});
                V v_R = (V(std::hypot((v_B[L"hw"_k]).number(), (v_B[L"hh"_k]).number())) + v_i[L"size"_k]);
                V v_a = (v_Pt[L"ang"_k] * v_DEG);
                V v_nx = V(std::cos((v_a).number()));
                V v_ny = V(std::sin((v_a).number()));
                V v_off = ((v_R * (V(1) - v_q)) + ((v_Pt[L"at"_k] * (v_i[L"vertical"_k] ? v_B[L"hh"_k] : v_B[L"hw"_k])) * V(2)));
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_px = (v_B[L"cx"_k] + (v_nx * v_off));
                    V v_py = (v_B[L"cy"_k] + (v_ny * v_off));
                    V v_tx = (-v_ny);
                    V v_ty = v_nx;
                    V v_Lg = (v_R * V(4));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {(v_px + (v_tx * v_Lg)), (v_py + (v_ty * v_Lg))});
                    v_ctx.invoke(L"lineTo"_k, {(v_px - (v_tx * v_Lg)), (v_py - (v_ty * v_Lg))});
                    v_ctx.invoke(L"lineTo"_k, {((v_px - (v_tx * v_Lg)) + (v_nx * v_Lg)), ((v_py - (v_ty * v_Lg)) + (v_ny * v_Lg))});
                    v_ctx.invoke(L"lineTo"_k, {((v_px + (v_tx * v_Lg)) + (v_nx * v_Lg)), ((v_py + (v_ty * v_Lg)) + (v_ny * v_Lg))});
                    v_ctx.invoke(L"closePath"_k);
                    v_ctx.invoke(L"clip"_k);
                    root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"rot"_k, V(0)}, {L"skew"_k, V(0)}, {L"blur"_k, V(0)}, {L"color"_k, v_c2}, {L"strokeColor"_k, v_c2}})})});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoGraphFill"_v, record({
        {L"name"_k, L"方眼塗り"_v},
        {L"en"_k, L"Graph Fill"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"hatch"_v},
        {L"plan"_k, formula([=](Arguments args69) mutable -> V {
            V v_rng = args69[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"tone"_v, L"tone"_v, L"duo"_v})})}});
        })},
        {L"apply"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V v_it = args70[1];
            V v_Pt = args70[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            (v_it.at(L"pattern"_k) = L"grid"_v);
            (v_it.at(L"patternColor"_k) = v_col);
            (v_it.at(L"patternBg"_k) = (V(v_Pt[L"v"_k] == L"duo"_v) ? v_accentFor({v_sc, v_col, V(1.6)}) : root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.7)})));
            (v_it.at(L"strokeColor"_k) = v_col);
            v_sized({v_it, v_env, formula([=](Arguments args71) mutable -> V {
                V v_i = args71[0];
                (v_i.at(L"stroke"_k) = maximum({V(1.3), (v_i[L"size"_k] * V(0.022))}));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoFadeHem"_v, record({
        {L"name"_k, L"裾ぼかし"_v},
        {L"en"_k, L"Faded Hem"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"safe"_k, V(true)},
        {L"ae"_k, L"gradientV"_v},
        {L"plan"_k, formula([=](Arguments args72) mutable -> V {
            V v_rng = args72[0];
            return record({{L"up"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.34), V(0.46)})}, {L"lo"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.14)})}});
        })},
        {L"apply"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V v_it = args73[1];
            V v_Pt = args73[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_col = v_colOf({v_env, v_it});
            V v_end = root[L"rgba"_k]({v_col, v_Pt[L"lo"_k]});
            (v_it.at(L"gradient"_k) = (v_Pt[L"up"_k] ? list({list({V(0.08), v_end}), list({(V(1) - v_Pt[L"k"_k]), v_col}), list({V(1), v_col})}) : list({list({V(0), v_col}), list({v_Pt[L"k"_k], v_col}), list({V(0.92), v_end})})));
            if(V(v_env[L"pass"_k] != L"main"_v)){
                V v_cl = (v_Pt[L"up"_k] ? list({(V(0.5) - v_Pt[L"k"_k]), V(0.8)}) : list({(-V(0.8)), (v_Pt[L"k"_k] - V(0.5))}));
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return record({{L"clipY"_k, v_cl}});
                })});
            }
            return {};
        })}
    })});
    v_reg({L"xoHalfScreen"_v, record({
        {L"name"_k, L"半分網点"_v},
        {L"en"_k, L"Half Screen"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"halftone"_v},
        {L"plan"_k, formula([=](Arguments args75) mutable -> V {
            V v_rng = args75[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {(-V(0.02)), V(0.09)})}, {L"pat"_k, v_rng.invoke(L"pick"_k, {list({L"dots"_v, L"dots"_v, L"lines"_v})})}});
        })},
        {L"apply"_k, formula([=](Arguments args76) mutable -> V {
            V v_env = args76[0];
            V v_it = args76[1];
            V v_Pt = args76[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_col = v_colOf({v_env, v_it});
            V v_fnA = formula([=](Arguments ) mutable -> V {
                return record({{L"clipY"_k, list({(-V(0.8)), v_Pt[L"at"_k]})}});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {v_fnA});
            v_addPre({v_it, formula([=](Arguments args78) mutable -> V {
                V v_e = args78[0];
                V v_i = args78[1];
                if(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_rest = v_i[L"charFns"_k].invoke(L"filter"_k, {formula([&](Arguments args79) mutable -> V {
                    V v_f = args79[0];
                    return V(v_f != v_fnA);
                })});
                V v_s = v_i[L"size"_k];
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"pattern"_k, v_Pt[L"pat"_k]}, {L"patternColor"_k, v_col}, {L"patternBg"_k, V(nullptr)}, {L"stroke"_k, maximum({V(1.2), (v_s * V(0.016))})}, {L"strokeColor"_k, v_col}, {L"charFn"_k, root[L"combineChar"_k]({v_rest})}})})});
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoBorderBands"_v, record({
        {L"name"_k, L"ボーダー柄"_v},
        {L"en"_k, L"Border Stripes"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"stripes"_v},
        {L"plan"_k, formula([=](Arguments args81) mutable -> V {
            V v_rng = args81[0];
            return record({{L"n"_k, v_rng.invoke(L"pick"_k, {list({V(5), V(5), V(6), V(7)})})}, {L"first"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V v_it = args82[1];
            V v_Pt = args82[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_c2 = v_twoTone({v_sc, v_col});
            V v_g = list({});
            V v_n = v_Pt[L"n"_k];
            V v_lo = V(0.07);
            V v_span = V(0.86);
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_c = (V(V((v_k % V(2)) == V(0)) == V(!V(!v_Pt[L"first"_k]))) ? v_col : v_c2);
                v_g.invoke(L"push"_k, {list({v_clamp({(v_lo + ((v_span * v_k) / v_n))}), v_c}), list({v_clamp({(v_lo + ((v_span * (v_k + V(1))) / v_n))}), v_c})});
            }
            (v_it.at(L"gradient"_k) = v_g);
            return {};
        })}
    })});
    v_reg({L"xoContour"_v, record({
        {L"name"_k, L"等高線"_v},
        {L"en"_k, L"Contour Lines"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"doubleOutline"_v},
        {L"plan"_k, formula([=](Arguments args83) mutable -> V {
            V v_rng = args83[0];
            return record({{L"u"_k, v_rng.invoke(L"range"_k, {V(0.016), V(0.02)})}, {L"c"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"apply"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V v_it = args84[1];
            V v_Pt = args84[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it, V(0.5)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_outer = (v_Pt[L"c"_k] ? v_accentFor({v_sc, v_col, V(1.4)}) : v_col);
            V v_unit = formula([=](Arguments args85) mutable -> V {
                V v_i = args85[0];
                return maximum({V(1.3), (v_i[L"size"_k] * v_Pt[L"u"_k])});
            });
            (v_it.at(L"fill"_k) = V(false));
            (v_it.at(L"strokeColor"_k) = v_col);
            v_sized({v_it, v_env, formula([=](Arguments args86) mutable -> V {
                V v_i = args86[0];
                (v_i.at(L"stroke"_k) = (v_unit({v_i}) * V(1.15)));
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args87) mutable -> V {
                V v_e = args87[0];
                V v_i = args87[1];
                if(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_u = v_unit({v_i});
                V v_cp = formula([=](Arguments args88) mutable -> V {
                    V v_w = args88[0];
                    V v_c = args88[1];
                    return v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, (v_u * v_w)}, {L"strokeColor"_k, v_c}})});
                });
                V v_small = V(v_i[L"size"_k] < (minimum({v_e[L"W"_k], v_e[L"H"_k]}) * V(0.085)));
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    if(V(!v_small)){
                        root[L"drawItem"_k]({v_e, v_cp({V(9), v_outer})});
                        root[L"drawItem"_k]({v_e, v_cp({V(7), v_sc[L"bg"_k]})});
                    }
                    root[L"drawItem"_k]({v_e, v_cp({V(5), (v_small ? v_outer : v_col)})});
                    root[L"drawItem"_k]({v_e, v_cp({V(3), v_sc[L"bg"_k]})});
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoCutLine"_v, record({
        {L"name"_k, L"切り取り線"_v},
        {L"en"_k, L"Cut Line"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"dotted"_v},
        {L"plan"_k, formula([=](Arguments args90) mutable -> V {
            V v_rng = args90[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.15), V(0.19)})}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}});
        })},
        {L"apply"_k, formula([=](Arguments args91) mutable -> V {
            V v_env = args91[0];
            V v_it = args91[1];
            V v_Pt = args91[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_rc = (v_Pt[L"c"_k] ? v_markCol({v_sc, v_col}) : v_accentFor({v_sc, v_col, V(1.3)}));
            v_addPre({v_it, formula([=](Arguments args92) mutable -> V {
                V v_e = args92[0];
                V v_i = args92[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_s = v_i[L"size"_k];
                V v_q = (v_E[L"outCubic"_k]({v_inP({v_e, v_i, V(0.05), V(0.4)})}) * v_outK({v_e}));
                if(V(v_q <= V(0.02))){
                    return V{};
                }
                V v_d = ((v_s * v_Pt[L"d"_k]) * (V(0.55) + (V(0.45) * v_q)));
                V v_lw = maximum({V(1.6), (v_s * V(0.022))});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, (v_d + (v_lw * V(2)))}, {L"strokeColor"_k, v_rc}, {L"strokeDash"_k, list({(v_s * V(0.085)), (v_s * V(0.065))})}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_q)}})})});
                    root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, v_d}, {L"strokeColor"_k, v_sc[L"bg"_k]}})})});
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoAltHollow"_v, record({
        {L"name"_k, L"交互袋"_v},
        {L"en"_k, L"Alternating Hollow"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"safe"_k, V(true)},
        {L"ae"_k, L"outline"_v},
        {L"plan"_k, formula([=](Arguments args94) mutable -> V {
            V v_rng = args94[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"kana"_v})})}, {L"first"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args95) mutable -> V {
            V v_env = args95[0];
            V v_it = args95[1];
            V v_Pt = args95[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it, V(0.5)})))){
                return V{};
            }
            V v_chars = flatten({v_it[L"text"_k]}).invoke(L"filter"_k, {formula([&](Arguments args96) mutable -> V {
                V v_c = args96[0];
                return v_c.invoke(L"trim"_k);
            })});
            V v_isK = formula([=](Arguments args97) mutable -> V {
                V v_c = args97[0];
                return ([&](V t)->V{return bool(t) ? t : root[L"isLatin"_k]({v_c});})(([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_c});})(root[L"isKanji"_k]({v_c})));
            });
            (v_it.at(L"strokeColor"_k) = v_colOf({v_env, v_it}));
            v_sized({v_it, v_env, formula([=](Arguments args98) mutable -> V {
                V v_i = args98[0];
                (v_i.at(L"stroke"_k) = maximum({V(1.3), (v_i[L"size"_k] * V(0.024))}));
                return {};
            })});
            if(([&](V t)->V{return bool(t) ? v_chars.invoke(L"some"_k, {formula([&](Arguments args99) mutable -> V {
                V v_c = args99[0];
                return ([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(V(!v_isK({v_c})));
            })}) : t;})(([&](V t)->V{return bool(t) ? v_chars.invoke(L"some"_k, {v_isK}) : t;})(V(v_Pt[L"v"_k] == L"kana"_v)))){
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args100) mutable -> V {
                    V v_gi = args100[0];
                    V v_g = args100[1];
                    return (([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_g[L"ch"_k]});})(v_isK({v_g[L"ch"_k]})) ? V(nullptr) : record({{L"outline"_k, V(true)}}));
                })});
            }else{
                V v_ix = v_altIx({v_it});
                V v_o = (v_Pt[L"first"_k] ? V(0) : V(1));
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args101) mutable -> V {
                    V v_gi = args101[0];
                    V v_g = args101[1];
                    return (((v_ix({v_gi, v_g}) + v_o) % V(2)) ? record({{L"outline"_k, V(true)}}) : V(nullptr));
                })});
            }
            return {};
        })}
    })});
    v_reg({L"xoTwinOutline"_v, record({
        {L"name"_k, L"二重線字"_v},
        {L"en"_k, L"Twin Outline"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"outline"_v},
        {L"plan"_k, formula([=](Arguments args102) mutable -> V {
            V v_rng = args102[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.065)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), V(0)}), list({V(0.5), (-V(1))})})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.024), V(0.03)})}});
        })},
        {L"apply"_k, formula([=](Arguments args103) mutable -> V {
            V v_env = args103[0];
            V v_it = args103[1];
            V v_Pt = args103[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it, V(0.5)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_c2 = v_accentFor({v_sc, v_col, V(1.3)});
            (v_it.at(L"fill"_k) = V(false));
            (v_it.at(L"strokeColor"_k) = v_col);
            v_sized({v_it, v_env, formula([=](Arguments args104) mutable -> V {
                V v_i = args104[0];
                (v_i.at(L"stroke"_k) = maximum({V(1.5), (v_i[L"size"_k] * v_Pt[L"k"_k])}));
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args105) mutable -> V {
                V v_e = args105[0];
                V v_i = args105[1];
                if(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_d = (((v_i[L"size"_k] * v_Pt[L"d"_k]) * v_E[L"outCubic"_k]({v_inP({v_e, v_i, V(0.02), V(0.4)})})) * v_outK({v_e}));
                V v_o = v_rotOff({v_i, (v_Pt[L"dir"_k][V(0)] * v_d), (v_Pt[L"dir"_k][V(1)] * v_d)});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"fill"_k, V(false)}, {L"x"_k, (v_i[L"x"_k] + v_o[V(0)])}, {L"y"_k, (v_i[L"y"_k] + v_o[V(1)])}, {L"stroke"_k, maximum({V(1.5), (v_i[L"size"_k] * v_Pt[L"k"_k])})}, {L"strokeColor"_k, v_c2}})})});
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoBlobKnock"_v, record({
        {L"name"_k, L"塊抜き"_v},
        {L"en"_k, L"Blob Knockout"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"sticker"_v},
        {L"plan"_k, formula([=](Arguments args107) mutable -> V {
            V v_rng = args107[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.26), V(0.34)})}});
        })},
        {L"apply"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_it = args108[1];
            V v_Pt = args108[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_tc = v_textOn({v_col, v_sc[L"bg"_k], v_sc});
            V v_lag = v_pieceLag({v_env, v_it});
            V v_grow = (v_lag ? v_E[L"outCubic"_k]({v_inP({v_env, v_it, v_lag, V(0.22)})}) : V(1));
            V v_fnC = formula([=](Arguments ) mutable -> V {
                return (([&](V t)->V{return bool(t) ? t : V(v_grow < V(0.5));})(v_tracing({v_it})) ? V(nullptr) : record({{L"color"_k, v_tc}}));
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {v_fnC});
            v_addPre({v_it, formula([=](Arguments args110) mutable -> V {
                V v_e = args110[0];
                V v_i = args110[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_grow <= V(0.01));})(v_tracing({v_i}))){
                    return V{};
                }
                V v_rest = v_i[L"charFns"_k].invoke(L"filter"_k, {formula([&](Arguments args111) mutable -> V {
                    V v_f = args111[0];
                    return V(v_f != v_fnC);
                })});
                V v_s = v_i[L"size"_k];
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, ((v_s * v_Pt[L"k"_k]) * v_grow)}, {L"strokeColor"_k, v_col}, {L"charFn"_k, root[L"combineChar"_k]({v_rest})}})})});
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoEmboss"_v, record({
        {L"name"_k, L"浮き彫り"_v},
        {L"en"_k, L"Emboss"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"hardShadow"_v},
        {L"plan"_k, formula([=](Arguments args113) mutable -> V {
            V v_rng = args113[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.028), V(0.038)})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"apply"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V v_it = args114[1];
            V v_Pt = args114[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_hi = root[L"mix"_k]({v_col, L"#FFFFFF"_v, V(0.7)});
            V v_lo = root[L"mix"_k]({v_col, L"#000000"_v, V(0.62)});
            if(V(v_ctr({v_hi, v_col}) < V(1.3))){
                (v_hi = v_accentFor({v_sc, v_col, V(1.3)}));
            }
            if(V(v_ctr({v_lo, v_col}) < V(1.3))){
                (v_lo = v_accentFor({v_sc, v_col, V(1.3)}));
            }
            if(V(v_ctr({v_lo, v_sc[L"bg"_k]}) < V(1.15))){
                (v_lo = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.35)}));
            }
            if(V(v_ctr({v_hi, v_sc[L"bg"_k]}) < V(1.15))){
                (v_hi = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.3)}));
            }
            v_addPre({v_it, formula([=](Arguments args115) mutable -> V {
                V v_e = args115[0];
                V v_i = args115[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_d = ((v_i[L"size"_k] * v_Pt[L"d"_k]) * (v_Pt[L"flip"_k] ? (-V(1)) : V(1)));
                V v_a = v_rotOff({v_i, (-v_d), (-v_d)});
                V v_b = v_rotOff({v_i, v_d, v_d});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + v_b[V(0)])}, {L"y"_k, (v_i[L"y"_k] + v_b[V(1)])}, {L"color"_k, v_lo}, {L"strokeColor"_k, v_lo}})})});
                    root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + v_a[V(0)])}, {L"y"_k, (v_i[L"y"_k] + v_a[V(1)])}, {L"color"_k, v_hi}, {L"strokeColor"_k, v_hi}})})});
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoBandExtrude"_v, record({
        {L"name"_k, L"縞立体"_v},
        {L"en"_k, L"Banded Extrude"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"extrude"_v},
        {L"plan"_k, formula([=](Arguments args117) mutable -> V {
            V v_rng = args117[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.15), V(0.2)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), V(0.5)})})})}});
        })},
        {L"apply"_k, formula([=](Arguments args118) mutable -> V {
            V v_env = args118[0];
            V v_it = args118[1];
            V v_Pt = args118[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_N = v_glyphN({v_it[L"text"_k]});
            V v_A = v_accentFor({v_sc, v_col, V(1.6)});
            V v_B = v_firstOK({list({v_sc[L"accent2"_k], v_sc[L"ink"_k], v_sc[L"ghostB"_k], v_sc[L"fg"_k], v_sc[L"sub"_k]}), formula([=](Arguments args119) mutable -> V {
                V v_c = args119[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.3)) : t;})(([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.3)) : t;})(V(v_ctr({v_c, v_A}) >= V(1.4))));
            }), root[L"mix"_k]({v_A, (v_isDark({v_A}) ? L"#FFFFFF"_v : L"#000000"_v), V(0.45)})});
            V v_seg = formula([=](Arguments args120) mutable -> V {
                V v_i = args120[0];
                V v_L = ((v_i[L"size"_k] * v_Pt[L"d"_k]) / V(3));
                return record({{L"n"_k, v_clamp({round((v_L / V(2.5))), V(2), (V(v_N > V(10)) ? V(4) : V(7))})}, {L"dx"_k, (v_Pt[L"dir"_k][V(0)] * v_L)}, {L"dy"_k, (v_Pt[L"dir"_k][V(1)] * v_L)}});
            });
            v_sized({v_it, v_env, formula([=](Arguments args121) mutable -> V {
                V v_i = args121[0];
                (v_i.at(L"extrude"_k) = assign({v_seg({v_i}), record({{L"color"_k, v_A}})}));
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args122) mutable -> V {
                V v_e = args122[0];
                V v_i = args122[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_S = v_seg({v_i});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    for(V v_k = V(2); V(v_k >= V(1)); (v_k--)){
                        verifyBudget();
                        V v_c = (V(v_k == V(1)) ? v_B : v_A);
                        V v_o = v_rotOff({v_i, (v_S[L"dx"_k] * v_k), (v_S[L"dy"_k] * v_k)});
                        root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + v_o[V(0)])}, {L"y"_k, (v_i[L"y"_k] + v_o[V(1)])}, {L"color"_k, v_c}, {L"stroke"_k, V(0)}, {L"extrude"_k, assign({record(), v_S, record({{L"color"_k, v_c}})})}})})});
                    }
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoFloorShadow"_v, record({
        {L"name"_k, L"床影"_v},
        {L"en"_k, L"Floor Shadow"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"longShadow"_v},
        {L"plan"_k, formula([=](Arguments args124) mutable -> V {
            V v_rng = args124[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.56)})}, {L"sk"_k, ([&]()->V{V before23562=v_rng.invoke(L"range"_k, {V(0.55), V(0.9)});return before23562 * (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(1) : (-V(1)));}())}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.7), V(0.9)})}});
        })},
        {L"apply"_k, formula([=](Arguments args125) mutable -> V {
            V v_env = args125[0];
            V v_it = args125[1];
            V v_Pt = args125[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_sh = v_shadeCol({v_sc, v_col});
            v_addPre({v_it, formula([=](Arguments args126) mutable -> V {
                V v_e = args126[0];
                V v_i = args126[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_q = (v_E[L"outCubic"_k]({v_inP({v_e, v_i, V(0.04), V(0.45)})}) * v_outK({v_e}));
                if(V(v_q <= V(0.01))){
                    return V{};
                }
                V v_m = root[L"measure"_k]({v_i});
                V v_s = v_i[L"size"_k];
                V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                V v_k = (v_Pt[L"k"_k] * v_q);
                V v_yb = ((([&](V t)->V{return bool(t) ? V(v_i[L"align"_k] == L"left"_v) : t;})(v_i[L"vertical"_k]) ? v_m[L"h"_k] : (v_m[L"h"_k] / V(2))) - ((v_s * v_sy) * V(0.075)));
                V v_cf = v_i[L"charFn"_k];
                V v_c = v_bare({v_i, record({{L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"rot"_k, V(0)}, {L"skew"_k, V(0)}, {L"blur"_k, V(0)}, {L"stroke"_k, V(0)}, {L"alpha"_k, ((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_Pt[L"a"_k]) * v_q)}, {L"gradient"_k, list({list({V(0.05), root[L"rgba"_k]({v_sh, V(0)})}), list({V(0.45), root[L"rgba"_k]({v_sh, V(0.4)})}), list({V(1), root[L"rgba"_k]({v_sh, V(1)})})})}, {L"charFn"_k, (v_cf ? formula([=](Arguments args127) mutable -> V {
                    V v_gi = args127[0];
                    V v_g = args127[1];
                    V v_n = args127[2];
                    V v_r = v_cf({v_gi, v_g, v_n});
                    return (v_r ? assign({record(), v_r, record({{L"color"_k, V(nullptr)}})}) : v_r);
                }) : V(nullptr))}})});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {((-v_e[L"W"_k]) * V(3)), v_yb, (v_e[L"W"_k] * V(6)), (((v_s * v_sy) * maximum({V(0.05), v_k})) * V(1.05))});
                    v_ctx.invoke(L"clip"_k);
                    v_ctx.invoke(L"translate"_k, {V(0), v_yb});
                    v_ctx.invoke(L"transform"_k, {V(1), V(0), v_Pt[L"sk"_k], V(1), V(0), V(0)});
                    v_ctx.invoke(L"scale"_k, {V(1), (-maximum({V(0.02), v_k}))});
                    v_ctx.invoke(L"translate"_k, {V(0), (-v_yb)});
                    root[L"drawItem"_k]({v_e, v_c});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoGroundDots"_v, record({
        {L"name"_k, L"接地影"_v},
        {L"en"_k, L"Ground Shadows"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"softShadow"_v},
        {L"plan"_k, formula([=](Arguments args129) mutable -> V {
            V v_rng = args129[0];
            return record({{L"w"_k, v_rng.invoke(L"range"_k, {V(0.4), V(0.48)})}, {L"h"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.065)})}});
        })},
        {L"apply"_k, formula([=](Arguments args130) mutable -> V {
            V v_env = args130[0];
            V v_it = args130[1];
            V v_Pt = args130[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_sh = v_shadeCol({v_sc, v_col});
            v_addPre({v_it, formula([=](Arguments args131) mutable -> V {
                V v_e = args131[0];
                V v_i = args131[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_q = (v_E[L"outCubic"_k]({v_inP({v_e, v_i, V(0.02), V(0.3)})}) * v_outK({v_e}));
                if(V(v_q <= V(0.01))){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_s = v_i[L"size"_k];
                    V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]);
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                    V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_q);
                    V v_Gs = v_glyphList({v_i});
                    (v_ctx.at(L"fillStyle"_k) = v_sh);
                    for(V v_k = V(0); V(v_k < v_Gs[L"length"_k]); (v_k++)){
                        verifyBudget();
                        V v_G = v_Gs[v_k];
                        if(root[L"isPunct"_k]({v_G[L"g"_k][L"ch"_k]})){
                            continue;
                        }
                        if(v_i[L"vertical"_k]){
                            V v_nx = v_Gs[(v_k + V(1))];
                            if(([&](V t)->V{return bool(t) ? V(v_nx[L"g"_k][L"li"_k] == v_G[L"g"_k][L"li"_k]) : t;})(v_nx)){
                                continue;
                            }
                        }
                        V v_lift = v_clamp({(maximum({V(0), (v_G[L"y0"_k] - v_G[L"y"_k])}) / ((v_s * v_sy) * V(0.9)))});
                        V v_f = ((V(1) - (V(0.55) * v_lift)) * (V(0.5) + (V(0.5) * minimum({V(1), V(std::abs((v_G[L"s"_k]).number()))}))));
                        V v_rx = ((maximum({v_G[L"w"_k], ((v_s * v_sx) * V(0.5))}) * v_Pt[L"w"_k]) * v_f);
                        V v_ry = (((v_s * minimum({v_sx, v_sy})) * v_Pt[L"h"_k]) * v_f);
                        (v_ctx.at(L"globalAlpha"_k) = ((v_a * v_G[L"a"_k]) * (V(0.85) - (V(0.45) * v_lift))));
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"ellipse"_k, {v_G[L"x"_k], ((v_G[L"y0"_k] + (v_G[L"h"_k] * V(0.5))) + (v_ry * V(0.9))), v_rx, v_ry, V(0), V(0), v_TAU});
                        v_ctx.invoke(L"fill"_k);
                    }
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoHollowBlock"_v, record({
        {L"name"_k, L"白抜き立体"_v},
        {L"en"_k, L"Hollow Block"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"extrude"_v},
        {L"plan"_k, formula([=](Arguments args133) mutable -> V {
            V v_rng = args133[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.09), V(0.13)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), V(0.5)})})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.026), V(0.034)})}});
        })},
        {L"apply"_k, formula([=](Arguments args134) mutable -> V {
            V v_env = args134[0];
            V v_it = args134[1];
            V v_Pt = args134[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_N = v_glyphN({v_it[L"text"_k]});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            (v_it.at(L"gradient"_k) = list({v_sc[L"bg"_k], v_sc[L"bg"_k]}));
            (v_it.at(L"strokeColor"_k) = v_col);
            v_sized({v_it, v_env, formula([=](Arguments args135) mutable -> V {
                V v_i = args135[0];
                V v_L = (v_i[L"size"_k] * v_Pt[L"d"_k]);
                (v_i.at(L"stroke"_k) = maximum({V(1.5), (v_i[L"size"_k] * v_Pt[L"k"_k])}));
                (v_i.at(L"extrude"_k) = record({{L"n"_k, v_clamp({round((v_L / V(2.5))), V(4), (V(v_N > V(10)) ? V(10) : V(18))})}, {L"dx"_k, (v_Pt[L"dir"_k][V(0)] * v_L)}, {L"dy"_k, (v_Pt[L"dir"_k][V(1)] * v_L)}, {L"color"_k, v_col}}));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoBlowUp"_v, record({
        {L"name"_k, L"拡大写し"_v},
        {L"en"_k, L"Blow-Up Ghost"_v},
        {L"tags"_k, list({L"emotional"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.5)},
        {L"safe"_k, V(true)},
        {L"ae"_k, L"echoOutline"_v},
        {L"plan"_k, formula([=](Arguments args136) mutable -> V {
            V v_rng = args136[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(1.24), V(1.4)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.15)})}});
        })},
        {L"apply"_k, formula([=](Arguments args137) mutable -> V {
            V v_env = args137[0];
            V v_it = args137[1];
            V v_Pt = args137[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            v_addPre({v_it, formula([=](Arguments args138) mutable -> V {
                V v_e = args138[0];
                V v_i = args138[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                if(V(v_i[L"size"_k] > (minimum({v_e[L"W"_k], v_e[L"H"_k]}) * V(0.5)))){
                    return V{};
                }
                V v_q = (v_E[L"outCubic"_k]({v_inP({v_e, v_i, V(0), V(0.7)})}) * v_outK({v_e}));
                if(V(v_q <= V(0.02))){
                    return V{};
                }
                V v_k = (V(1) + (((v_Pt[L"k"_k] - V(1)) * v_q) * (V(1) + (V(0.04) * V(std::sin(((v_e[L"ltb"_k] * V(1.7))).number()))))));
                V v_B = v_itemBox({v_i});
                V v_o = v_rotOff({v_i, ((-v_B[L"cx"_k]) * (v_k - V(1))), ((-v_B[L"cy"_k]) * (v_k - V(1)))});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + v_o[V(0)])}, {L"y"_k, (v_i[L"y"_k] + v_o[V(1)])}, {L"size"_k, (v_i[L"size"_k] * v_k)}, {L"stroke"_k, V(0)}, {L"alpha"_k, ((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_Pt[L"a"_k]) * v_q)}})})});
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoLeadBar"_v, record({
        {L"name"_k, L"頭バー"_v},
        {L"en"_k, L"Lead Bar"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"underline"_v},
        {L"plan"_k, formula([=](Arguments args140) mutable -> V {
            V v_rng = args140[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"bar"_v, L"tri"_v, L"sq"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.15)})}});
        })},
        {L"apply"_k, formula([=](Arguments args141) mutable -> V {
            V v_env = args141[0];
            V v_it = args141[1];
            V v_Pt = args141[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            v_addPre({v_it, formula([=](Arguments args142) mutable -> V {
                V v_e = args142[0];
                V v_i = args142[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_spans = v_lineSpans({v_i});
                    if(V(!v_spans[L"length"_k])){
                        return V{};
                    }
                    V v_q = (v_E[L"outExpo"_k]({v_inP({v_e, v_i, V(0.04), V(0.4)})}) * v_outK({v_e}));
                    if(V(v_q <= V(0.01))){
                        return V{};
                    }
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_s = v_i[L"size"_k];
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_cross = (v_s * (v_V ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                    V v_a0 = V(1000000000);
                    V v_c0 = V(1000000000);
                    V v_c1 = (-V(1000000000));
                    V sourceentry144 = v_spans;
                    for(V entry144 : sourceentry144.each()){
                        verifyBudget();
                        V v_L = entry144;
                        (v_a0 = minimum({v_a0, v_L[L"a0"_k]}));
                        (v_c0 = minimum({v_c0, v_L[L"c"_k]}));
                        (v_c1 = maximum({v_c1, v_L[L"c"_k]}));
                    }
                    V v_p = (v_a0 - (v_s * V(0.2)));
                    V v_cm = ((v_c0 + v_c1) / V(2));
                    V v_half = ((((v_c1 - v_c0) + (v_cross * V(0.96))) / V(2)) * v_q);
                    if(V(v_Pt[L"v"_k] == L"tri"_v)){
                        V v_t = ((v_cross * V(0.4)) * v_q);
                        v_e.invoke(L"poly"_k, {list({v_uv({v_V, (v_p - (v_t * V(0.95))), (v_cm - v_t)}), v_uv({v_V, v_p, v_cm}), v_uv({v_V, (v_p - (v_t * V(0.95))), (v_cm + v_t)})}), v_lc, v_a, V(true)});
                    }else{
                        if(V(v_Pt[L"v"_k] == L"sq"_v)){
                            V v_t = ((v_cross * V(0.17)) * v_q);
                            v_e.invoke(L"poly"_k, {list({v_uv({v_V, (v_p - (v_t * V(2))), (v_cm - v_t)}), v_uv({v_V, v_p, (v_cm - v_t)}), v_uv({v_V, v_p, (v_cm + v_t)}), v_uv({v_V, (v_p - (v_t * V(2))), (v_cm + v_t)})}), v_lc, v_a, V(true)});
                        }else{
                            V v_bw = (v_s * v_Pt[L"k"_k]);
                            v_e.invoke(L"poly"_k, {list({v_uv({v_V, (v_p - v_bw), (v_cm - v_half)}), v_uv({v_V, v_p, (v_cm - v_half)}), v_uv({v_V, v_p, (v_cm + v_half)}), v_uv({v_V, (v_p - v_bw), (v_cm + v_half)})}), v_lc, v_a, V(true)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"xoDimLine"_v, record({
        {L"name"_k, L"寸法線"_v},
        {L"en"_k, L"Dimension Line"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"underline"_v},
        {L"plan"_k, formula([=](Arguments args145) mutable -> V {
            V v_rng = args145[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"tick"_v, L"tick"_v, L"dot"_v, L"arrow"_v})})}});
        })},
        {L"apply"_k, formula([=](Arguments args146) mutable -> V {
            V v_env = args146[0];
            V v_it = args146[1];
            V v_Pt = args146[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_glyphN({v_it[L"text"_k]}) < V(2));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            v_addPost({v_it, formula([=](Arguments args147) mutable -> V {
                V v_e = args147[0];
                V v_i = args147[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_s = v_i[L"size"_k];
                    V v_cross = (v_s * (v_V ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                    V v_lw = maximum({V(1.5), (v_s * V(0.022))});
                    V v_ctx = v_e[L"ctx"_k];
                    v_lineSpans({v_i}).invoke(L"forEach"_k, {formula([&](Arguments args149) mutable -> V {
                        V v_L = args149[0];
                        V v_k = args149[1];
                        V v_q = v_E[L"outExpo"_k]({v_inP({v_e, v_i, (V(0.1) + (v_k * V(0.08))), V(0.5)})});
                        V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_outK({v_e}));
                        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_q <= V(0.01)))){
                            return V{};
                        }
                        V v_mid = ((v_L[L"a0"_k] + v_L[L"a1"_k]) / V(2));
                        V v_half = (((v_L[L"a1"_k] - v_L[L"a0"_k]) / V(2)) * v_q);
                        V v_off = (v_L[L"c"_k] + (v_cross * V(0.64)));
                        V v_u0 = (v_mid - v_half);
                        V v_u1 = (v_mid + v_half);
                        v_e.invoke(L"line"_k, {list({v_uv({v_V, v_u0, v_off}), v_uv({v_V, v_u1, v_off})}), v_lc, v_lw, v_a, V(false)});
                        V v_t = (v_s * V(0.1));
                        V sourceentry150 = list({list({v_u0, (-V(1))}), list({v_u1, V(1)})});
                        for(V entry150 : sourceentry150.each()){
                            verifyBudget();
                            V item151 = entry150;
                            V v_u = item151[0u];
                            V v_d = item151[1u];
                            if(V(v_Pt[L"v"_k] == L"dot"_v)){
                                v_e.call(L"circle"_k, flatten({v_uv({v_V, v_u, v_off}), list({(v_s * V(0.045))}), list({v_lc}), list({V(nullptr)}), list({V(0)}), list({v_a}), list({V(false)})}).items());
                            }else{
                                if(V(v_Pt[L"v"_k] == L"arrow"_v)){
                                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                                    (v_ctx.at(L"fillStyle"_k) = v_lc);
                                    v_ctx.invoke(L"beginPath"_k);
                                    V v_A = v_uv({v_V, (v_u + ((v_d * v_t) * V(0.5))), v_off});
                                    V v_B = v_uv({v_V, (v_u - ((v_d * v_t) * V(0.9))), (v_off - (v_t * V(0.55)))});
                                    V v_C = v_uv({v_V, (v_u - ((v_d * v_t) * V(0.9))), (v_off + (v_t * V(0.55)))});
                                    v_ctx.invoke(L"moveTo"_k, {v_A[V(0)], v_A[V(1)]});
                                    v_ctx.invoke(L"lineTo"_k, {v_B[V(0)], v_B[V(1)]});
                                    v_ctx.invoke(L"lineTo"_k, {v_C[V(0)], v_C[V(1)]});
                                    v_ctx.invoke(L"closePath"_k);
                                    v_ctx.invoke(L"fill"_k);
                                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                                }else{
                                    v_e.invoke(L"line"_k, {list({v_uv({v_V, v_u, (v_off - v_t)}), v_uv({v_V, v_u, (v_off + v_t)})}), v_lc, v_lw, v_a, V(false)});
                                }
                            }
                        }
                        return {};
                    })});
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoCropMarks"_v, record({
        {L"name"_k, L"トンボ"_v},
        {L"en"_k, L"Crop Marks"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"bracketsQuote"_v},
        {L"plan"_k, formula([=](Arguments args152) mutable -> V {
            V v_rng = args152[0];
            return record({{L"len"_k, v_rng.invoke(L"range"_k, {V(0.24), V(0.32)})}, {L"reg"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"apply"_k, formula([=](Arguments args153) mutable -> V {
            V v_env = args153[0];
            V v_it = args153[1];
            V v_Pt = args153[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_lc = v_firstOK({list({v_sc[L"sub"_k], v_sc[L"fg"_k], v_colOf({v_env, v_it})}), formula([=](Arguments args154) mutable -> V {
                V v_c = args154[0];
                return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2.2));
            }), v_colOf({v_env, v_it})});
            v_addPost({v_it, formula([=](Arguments args155) mutable -> V {
                V v_e = args155[0];
                V v_i = args155[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_q = v_E[L"outCubic"_k]({v_inP({v_e, v_i, (v_e[L"cut"_k][L"inDur"_k] * V(0.4)), V(0.4)})});
                V v_a = ((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_q) * v_outK({v_e}));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_B = v_itemBox({v_i});
                    V v_s = (v_i[L"size"_k] * minimum({([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])}));
                    V v_pad = (v_s * V(0.12));
                    V v_gap = (v_s * (V(0.1) + (V(0.25) * (V(1) - v_q))));
                    V v_len = (v_s * v_Pt[L"len"_k]);
                    V v_lw = maximum({V(1.2), (v_s * V(0.013))});
                    V v_x0 = ((v_B[L"cx"_k] - v_B[L"hw"_k]) - v_pad);
                    V v_x1 = ((v_B[L"cx"_k] + v_B[L"hw"_k]) + v_pad);
                    V v_y0 = ((v_B[L"cy"_k] - v_B[L"hh"_k]) - v_pad);
                    V v_y1 = ((v_B[L"cy"_k] + v_B[L"hh"_k]) + v_pad);
                    V sourceentry157 = list({list({v_x0, v_y0, (-V(1)), (-V(1))}), list({v_x1, v_y0, V(1), (-V(1))}), list({v_x1, v_y1, V(1), V(1)}), list({v_x0, v_y1, (-V(1)), V(1)})});
                    for(V entry157 : sourceentry157.each()){
                        verifyBudget();
                        V item158 = entry157;
                        V v_x = item158[0u];
                        V v_y = item158[1u];
                        V v_dx = item158[2u];
                        V v_dy = item158[3u];
                        v_e.invoke(L"line"_k, {list({list({(v_x + (v_dx * v_gap)), v_y}), list({(v_x + (v_dx * (v_gap + v_len))), v_y})}), v_lc, v_lw, v_a, V(false)});
                        v_e.invoke(L"line"_k, {list({list({v_x, (v_y + (v_dy * v_gap))}), list({v_x, (v_y + (v_dy * (v_gap + v_len)))})}), v_lc, v_lw, v_a, V(false)});
                    }
                    if(v_Pt[L"reg"_k]){
                        V v_r = (v_s * V(0.085));
                        V v_V = V(!V(!v_i[L"vertical"_k]));
                        V v_tx = (v_V ? v_B[L"cx"_k] : ((v_x0 - v_gap) - (v_len * V(0.5))));
                        V v_ty = (v_V ? ((v_y0 - v_gap) - (v_len * V(0.5))) : v_B[L"cy"_k]);
                        v_e.invoke(L"circle"_k, {v_tx, v_ty, v_r, V(nullptr), v_lc, v_lw, v_a, V(false)});
                        v_e.invoke(L"line"_k, {list({list({(v_tx - (v_r * V(1.7))), v_ty}), list({(v_tx + (v_r * V(1.7))), v_ty})}), v_lc, v_lw, v_a, V(false)});
                        v_e.invoke(L"line"_k, {list({list({v_tx, (v_ty - (v_r * V(1.7)))}), list({v_tx, (v_ty + (v_r * V(1.7)))})}), v_lc, v_lw, v_a, V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoSeparators"_v, record({
        {L"name"_k, L"区切り点"_v},
        {L"en"_k, L"Separators"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"kerningWide"_v},
        {L"plan"_k, formula([=](Arguments args159) mutable -> V {
            V v_rng = args159[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"dot"_v, L"dot"_v, L"slash"_v, L"rule"_v})})}, {L"t"_k, v_rng.invoke(L"range"_k, {V(0.26), V(0.34)})}});
        })},
        {L"apply"_k, formula([=](Arguments args160) mutable -> V {
            V v_env = args160[0];
            V v_it = args160[1];
            V v_Pt = args160[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_glyphN({v_it[L"text"_k]}) < V(2));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            V v_m0 = root[L"measure"_k]({v_it});
            V v_a0 = (v_V ? v_m0[L"h"_k] : v_m0[L"w"_k]);
            (v_it.at(L"track"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) + v_Pt[L"t"_k]));
            V v_m1 = root[L"measure"_k]({v_it});
            V v_a1 = (v_V ? v_m1[L"h"_k] : v_m1[L"w"_k]);
            (v_it.at(L"size"_k) *= maximum({V(0.6), minimum({V(1), ((v_a0 * V(1.05)) / maximum({V(1), v_a1}))})}));
            v_addPost({v_it, formula([=](Arguments args161) mutable -> V {
                V v_e = args161[0];
                V v_i = args161[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_Gs = v_glyphList({v_i});
                    V v_s = v_i[L"size"_k];
                    V v_cross = (v_s * (v_V ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                    V v_o = v_outK({v_e});
                    V v_lw = maximum({V(1.3), (v_s * V(0.02))});
                    for(V v_k = V(0); ([&](V t)->V{return bool(t) ? V(v_k < V(60)) : t;})(V((v_k + V(1)) < v_Gs[L"length"_k])); (v_k++)){
                        verifyBudget();
                        V v_A = v_Gs[v_k];
                        V v_B = v_Gs[(v_k + V(1))];
                        if(([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_B[L"g"_k][L"ch"_k]});})(([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_A[L"g"_k][L"ch"_k]});})(([&](V t)->V{return bool(t) ? t : V(v_B[L"g"_k][L"ci"_k] != (v_A[L"g"_k][L"ci"_k] + V(1)));})(V(v_A[L"g"_k][L"li"_k] != v_B[L"g"_k][L"li"_k]))))){
                            continue;
                        }
                        V v_q = (v_E[L"outBack"_k]({v_inP({v_e, v_i, ((v_e[L"cut"_k][L"inDur"_k] * V(0.4)) + (v_k * V(0.03))), V(0.24)}), V(1.8)}) * v_o);
                        V v_a = ((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * minimum({v_A[L"a"_k], v_B[L"a"_k]})) * minimum({V(1), v_q}));
                        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_q <= V(0.01)))){
                            continue;
                        }
                        V v_x = (v_V ? ((v_A[L"x"_k] + v_B[L"x"_k]) / V(2)) : ((((v_A[L"x"_k] + (v_A[L"w"_k] / V(2))) + v_B[L"x"_k]) - (v_B[L"w"_k] / V(2))) / V(2)));
                        V v_y = (v_V ? ((((v_A[L"y"_k] + (v_A[L"h"_k] / V(2))) + v_B[L"y"_k]) - (v_B[L"h"_k] / V(2))) / V(2)) : ((v_A[L"y"_k] + v_B[L"y"_k]) / V(2)));
                        if(V(v_Pt[L"v"_k] == L"dot"_v)){
                            v_e.invoke(L"circle"_k, {v_x, v_y, ((v_s * V(0.05)) * v_q), v_lc, V(nullptr), V(0), v_a, V(false)});
                        }else{
                            if(V(v_Pt[L"v"_k] == L"slash"_v)){
                                V v_h = ((v_cross * V(0.34)) * v_q);
                                V v_w = ((v_cross * V(0.09)) * v_q);
                                v_e.invoke(L"line"_k, {(v_V ? list({list({(v_x - v_h), (v_y + v_w)}), list({(v_x + v_h), (v_y - v_w)})}) : list({list({(v_x - v_w), (v_y + v_h)}), list({(v_x + v_w), (v_y - v_h)})})), v_lc, (v_lw * V(1.2)), v_a, V(false)});
                            }else{
                                V v_h = ((v_cross * V(0.46)) * v_q);
                                v_e.invoke(L"line"_k, {(v_V ? list({list({(v_x - v_h), v_y}), list({(v_x + v_h), v_y})}) : list({list({v_x, (v_y - v_h)}), list({v_x, (v_y + v_h)})})), v_lc, (v_lw * V(0.8)), v_a, V(false)});
                            }
                        }
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoGlyphUnders"_v, record({
        {L"name"_k, L"字ごと下線"_v},
        {L"en"_k, L"Glyph Underscores"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"underline"_v},
        {L"plan"_k, formula([=](Arguments args163) mutable -> V {
            V v_rng = args163[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.06)})}, {L"w"_k, v_rng.invoke(L"range"_k, {V(0.74), V(0.84)})}});
        })},
        {L"apply"_k, formula([=](Arguments args164) mutable -> V {
            V v_env = args164[0];
            V v_it = args164[1];
            V v_Pt = args164[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            v_addPost({v_it, formula([=](Arguments args165) mutable -> V {
                V v_e = args165[0];
                V v_i = args165[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_s = v_i[L"size"_k];
                    V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]);
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                    V v_o = v_outK({v_e});
                    V v_th = maximum({V(2), (v_s * v_Pt[L"k"_k])});
                    (v_ctx.at(L"fillStyle"_k) = v_lc);
                    V sourceentry167 = v_glyphList({v_i});
                    for(V entry167 : sourceentry167.each()){
                        verifyBudget();
                        V v_G = entry167;
                        if(root[L"isPunct"_k]({v_G[L"g"_k][L"ch"_k]})){
                            continue;
                        }
                        V v_q = (v_E[L"outExpo"_k]({v_inP({v_e, v_i, (V(0.06) + (v_G[L"g"_k][L"i"_k] * V(0.035))), V(0.3)})}) * v_o);
                        if(V(v_q <= V(0.01))){
                            continue;
                        }
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {v_G[L"x"_k], v_G[L"y"_k]});
                        if(v_G[L"rot"_k]){
                            v_ctx.invoke(L"rotate"_k, {(v_G[L"rot"_k] * v_DEG)});
                        }
                        (v_ctx.at(L"globalAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_G[L"a"_k]));
                        if(v_V){
                            V v_len = (((maximum({v_G[L"h"_k], ((v_s * v_sy) * V(0.45))}) * v_Pt[L"w"_k]) * v_G[L"s"_k]) * v_q);
                            v_ctx.invoke(L"fillRect"_k, {((((v_s * v_sx) * V(0.6)) * v_G[L"s"_k]) - (v_th / V(2))), ((-v_len) / V(2)), v_th, v_len});
                        }else{
                            V v_len = (((maximum({v_G[L"w"_k], ((v_s * v_sx) * V(0.45))}) * v_Pt[L"w"_k]) * v_G[L"s"_k]) * v_q);
                            v_ctx.invoke(L"fillRect"_k, {((-v_len) / V(2)), ((((v_s * v_sy) * V(0.6)) * v_G[L"s"_k]) - (v_th / V(2))), v_len, v_th});
                        }
                        v_ctx.invoke(L"restore"_k);
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoOffsetFrame"_v, record({
        {L"name"_k, L"ずらし枠"_v},
        {L"en"_k, L"Offset Frame"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"boxed"_v},
        {L"plan"_k, formula([=](Arguments args168) mutable -> V {
            V v_rng = args168[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.15)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), (-V(1))})})})}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}});
        })},
        {L"apply"_k, formula([=](Arguments args169) mutable -> V {
            V v_env = args169[0];
            V v_it = args169[1];
            V v_Pt = args169[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_base = (v_Pt[L"c"_k] ? ([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[L"accent2"_k]) : v_sc[L"accent"_k]);
            V v_tone = root[L"mix"_k]({v_sc[L"bg"_k], v_base, V(0.34)});
            if(V(v_ctr({v_col, v_tone}) < V(3))){
                (v_tone = root[L"mix"_k]({v_sc[L"bg"_k], v_base, V(0.16)}));
            }
            V v_lc = (V(v_ctr({v_col, v_sc[L"bg"_k]}) >= V(2)) ? v_col : v_markCol({v_sc, v_col}));
            v_addPre({v_it, formula([=](Arguments args170) mutable -> V {
                V v_e = args170[0];
                V v_i = args170[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_q = v_E[L"outExpo"_k]({v_inP({v_e, v_i, V(0), V(0.5)})});
                V v_q2 = v_E[L"inOutCubic"_k]({v_inP({v_e, v_i, V(0.08), V(0.6)})});
                V v_o = v_outK({v_e});
                if(([&](V t)->V{return bool(t) ? t : V(v_q <= V(0.005));})(V(v_o <= V(0.01)))){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_B = v_itemBox({v_i});
                    V v_s = (v_i[L"size"_k] * minimum({([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])}));
                    V v_pad = (v_s * V(0.2));
                    V v_d = (v_s * v_Pt[L"d"_k]);
                    V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_o);
                    V v_x0 = ((v_B[L"cx"_k] - v_B[L"hw"_k]) - v_pad);
                    V v_y0 = ((v_B[L"cy"_k] - v_B[L"hh"_k]) - v_pad);
                    V v_w = ((v_B[L"hw"_k] + v_pad) * V(2));
                    V v_h = ((v_B[L"hh"_k] + v_pad) * V(2));
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    (v_ctx.at(L"fillStyle"_k) = v_tone);
                    if(v_i[L"vertical"_k]){
                        v_ctx.invoke(L"fillRect"_k, {(v_x0 + (v_d * v_Pt[L"dir"_k][V(0)])), (v_y0 + (v_d * v_Pt[L"dir"_k][V(1)])), v_w, (v_h * v_q)});
                    }else{
                        v_ctx.invoke(L"fillRect"_k, {(v_x0 + (v_d * v_Pt[L"dir"_k][V(0)])), (v_y0 + (v_d * v_Pt[L"dir"_k][V(1)])), (v_w * v_q), v_h});
                    }
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    v_e.invoke(L"polyPartial"_k, {list({list({v_x0, v_y0}), list({(v_x0 + v_w), v_y0}), list({(v_x0 + v_w), (v_y0 + v_h)}), list({v_x0, (v_y0 + v_h)}), list({v_x0, v_y0}), list({(v_x0 + (v_w * V(0.02))), v_y0})}), v_q2, v_lc, maximum({V(1.5), (v_s * V(0.022))}), v_a, V(false)});
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoGlyphCorners"_v, record({
        {L"name"_k, L"字の角印"_v},
        {L"en"_k, L"Glyph Corners"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"boxed"_v},
        {L"plan"_k, formula([=](Arguments args172) mutable -> V {
            V v_rng = args172[0];
            return record({{L"t"_k, v_rng.invoke(L"range"_k, {V(0.15), V(0.2)})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args173) mutable -> V {
            V v_env = args173[0];
            V v_it = args173[1];
            V v_Pt = args173[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            v_addPost({v_it, formula([=](Arguments args174) mutable -> V {
                V v_e = args174[0];
                V v_i = args174[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_s = v_i[L"size"_k];
                    V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]);
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                    V v_o = v_outK({v_e});
                    V v_lw = maximum({V(1.3), (v_s * V(0.02))});
                    V v_t = (v_s * v_Pt[L"t"_k]);
                    V v_f = (v_Pt[L"flip"_k] ? (-V(1)) : V(1));
                    V sourceentry176 = v_glyphList({v_i});
                    for(V entry176 : sourceentry176.each()){
                        verifyBudget();
                        V v_G = entry176;
                        if(root[L"isPunct"_k]({v_G[L"g"_k][L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_E[L"outCubic"_k]({v_inP({v_e, v_i, (V(0.05) + (v_G[L"g"_k][L"i"_k] * V(0.04))), V(0.3)})});
                        if(([&](V t)->V{return bool(t) ? t : V(v_o <= V(0.01));})(V(v_q <= V(0.01)))){
                            continue;
                        }
                        V v_hw = ((v_i[L"vertical"_k] ? (v_s * v_sx) : maximum({v_G[L"w"_k], ((v_s * v_sx) * V(0.5))})) * V(0.5));
                        V v_hh = ((v_i[L"vertical"_k] ? maximum({v_G[L"h"_k], ((v_s * v_sy) * V(0.5))}) : (v_s * v_sy)) * V(0.5));
                        V v_k = (V(1) + ((V(1) - v_q) * V(0.45)));
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {v_G[L"x"_k], v_G[L"y"_k]});
                        if(v_G[L"rot"_k]){
                            v_ctx.invoke(L"rotate"_k, {(v_G[L"rot"_k] * v_DEG)});
                        }
                        v_ctx.invoke(L"scale"_k, {(v_G[L"s"_k] * v_k), (v_G[L"s"_k] * v_k)});
                        V v_a = (((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_G[L"a"_k]) * v_q) * v_o);
                        v_e.invoke(L"line"_k, {list({list({((-v_hw) * v_f), ((-v_hh) + v_t)}), list({((-v_hw) * v_f), (-v_hh)}), list({(((-v_hw) + v_t) * v_f), (-v_hh)})}), v_lc, v_lw, v_a, V(false)});
                        v_e.invoke(L"line"_k, {list({list({(v_hw * v_f), (v_hh - v_t)}), list({(v_hw * v_f), v_hh}), list({((v_hw - v_t) * v_f), v_hh})}), v_lc, v_lw, v_a, V(false)});
                        v_ctx.invoke(L"restore"_k);
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoRuler"_v, record({
        {L"name"_k, L"目盛り"_v},
        {L"en"_k, L"Ruler Ticks"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"glitch"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"underline"_v},
        {L"plan"_k, formula([=](Arguments args177) mutable -> V {
            V v_rng = args177[0];
            return record({{L"p"_k, v_rng.invoke(L"range"_k, {V(0.09), V(0.12)})}, {L"up"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"apply"_k, formula([=](Arguments args178) mutable -> V {
            V v_env = args178[0];
            V v_it = args178[1];
            V v_Pt = args178[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_glyphN({v_it[L"text"_k]}) < V(2));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            v_addPost({v_it, formula([=](Arguments args179) mutable -> V {
                V v_e = args179[0];
                V v_i = args179[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_s = v_i[L"size"_k];
                    V v_cross = (v_s * (v_V ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                    V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_outK({v_e}));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V v_sgn = (v_Pt[L"up"_k] ? (-V(1)) : V(1));
                    (v_ctx.at(L"strokeStyle"_k) = v_lc);
                    (v_ctx.at(L"lineWidth"_k) = maximum({V(1.2), (v_s * V(0.014))}));
                    (v_ctx.at(L"lineCap"_k) = L"butt"_v);
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    v_lineSpans({v_i}).invoke(L"forEach"_k, {formula([&](Arguments args181) mutable -> V {
                        V v_L = args181[0];
                        V v_k = args181[1];
                        V v_q = v_E[L"outCubic"_k]({v_inP({v_e, v_i, (V(0.08) + (v_k * V(0.08))), V(0.6)})});
                        if(V(v_q <= V(0.01))){
                            return V{};
                        }
                        V v_pitch = maximum({V(4), (v_s * v_Pt[L"p"_k])});
                        V v_u0 = (v_L[L"a0"_k] - (v_s * V(0.05)));
                        V v_len = ((v_L[L"a1"_k] + (v_s * V(0.05))) - v_u0);
                        V v_m = minimum({V(160), V(std::floor(((v_len / v_pitch)).number()))});
                        V v_off = (v_L[L"c"_k] + ((v_sgn * v_cross) * V(0.62)));
                        V v_step = (v_len / maximum({V(1), v_m}));
                        V v_shown = V(std::floor(((v_m * v_q)).number()));
                        v_ctx.invoke(L"beginPath"_k);
                        V v_A = v_uv({v_V, v_u0, v_off});
                        V v_B = v_uv({v_V, (v_u0 + (v_step * v_shown)), v_off});
                        v_ctx.invoke(L"moveTo"_k, {v_A[V(0)], v_A[V(1)]});
                        v_ctx.invoke(L"lineTo"_k, {v_B[V(0)], v_B[V(1)]});
                        for(V v_j = V(0); V(v_j <= v_shown); (v_j++)){
                            verifyBudget();
                            V v_u = (v_u0 + (v_step * v_j));
                            V v_h = (v_s * (V((v_j % V(5)) == V(0)) ? V(0.13) : V(0.065)));
                            (v_A = v_uv({v_V, v_u, v_off}));
                            (v_B = v_uv({v_V, v_u, (v_off + (v_sgn * v_h))}));
                            v_ctx.invoke(L"moveTo"_k, {v_A[V(0)], v_A[V(1)]});
                            v_ctx.invoke(L"lineTo"_k, {v_B[V(0)], v_B[V(1)]});
                        }
                        v_ctx.invoke(L"stroke"_k);
                        return {};
                    })});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoThread"_v, record({
        {L"name"_k, L"貫き線"_v},
        {L"en"_k, L"Thread Line"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"strike"_v},
        {L"plan"_k, formula([=](Arguments args182) mutable -> V {
            V v_rng = args182[0];
            return record({{L"ext"_k, v_rng.invoke(L"range"_k, {V(0.4), V(0.7)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.022), V(0.03)})}, {L"dots"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"apply"_k, formula([=](Arguments args183) mutable -> V {
            V v_env = args183[0];
            V v_it = args183[1];
            V v_Pt = args183[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_lc = v_markCol({v_sc, v_col});
            (v_it.at(L"strokeColor"_k) = v_sc[L"bg"_k]);
            (v_it.at(L"strokeUnder"_k) = V(true));
            v_sized({v_it, v_env, formula([=](Arguments args184) mutable -> V {
                V v_i = args184[0];
                V v_e = args184[1];
                (v_i.at(L"stroke"_k) = (v_inPieces({v_e, v_i}) ? V(0) : maximum({V(2), (v_i[L"size"_k] * V(0.1))})));
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args185) mutable -> V {
                V v_e = args185[0];
                V v_i = args185[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_s = v_i[L"size"_k];
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_o = v_E[L"inCubic"_k]({v_e[L"pOut"_k]});
                    V v_lw = maximum({V(1.5), (v_s * v_Pt[L"k"_k])});
                    v_lineSpans({v_i}).invoke(L"forEach"_k, {formula([&](Arguments args187) mutable -> V {
                        V v_L = args187[0];
                        V v_k = args187[1];
                        V v_q = v_E[L"outExpo"_k]({v_inP({v_e, v_i, (v_k * V(0.08)), V(0.55)})});
                        if(([&](V t)->V{return bool(t) ? t : V(v_o >= V(1));})(V(v_q <= V(0.005)))){
                            return V{};
                        }
                        V v_u0 = (v_L[L"a0"_k] - (v_s * v_Pt[L"ext"_k]));
                        V v_len = ((v_L[L"a1"_k] + (v_s * v_Pt[L"ext"_k])) - v_u0);
                        V v_p0 = (v_u0 + (v_len * v_o));
                        V v_p1 = (v_u0 + (v_len * v_q));
                        V v_c = (v_L[L"c"_k] + (v_V ? V(0) : (v_s * V(0.02))));
                        if(V((v_p1 - v_p0) < V(1))){
                            return V{};
                        }
                        v_e.invoke(L"line"_k, {list({v_uv({v_V, v_p0, v_c}), v_uv({v_V, v_p1, v_c})}), v_lc, v_lw, v_a, V(false)});
                        if(v_Pt[L"dots"_k]){
                            v_e.call(L"circle"_k, flatten({v_uv({v_V, v_p0, v_c}), list({(v_lw * V(1.9))}), list({v_lc}), list({V(nullptr)}), list({V(0)}), list({v_a}), list({V(false)})}).items());
                            v_e.call(L"circle"_k, flatten({v_uv({v_V, v_p1, v_c}), list({(v_lw * V(1.9))}), list({v_lc}), list({V(nullptr)}), list({V(0)}), list({v_a}), list({V(false)})}).items());
                        }
                        return {};
                    })});
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoSwoosh"_v, record({
        {L"name"_k, L"払い下線"_v},
        {L"en"_k, L"Swoosh Underline"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"underline"_v},
        {L"plan"_k, formula([=](Arguments args188) mutable -> V {
            V v_rng = args188[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.11), V(0.15)})}, {L"bow"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.1)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"apply"_k, formula([=](Arguments args189) mutable -> V {
            V v_env = args189[0];
            V v_it = args189[1];
            V v_Pt = args189[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_glyphN({v_it[L"text"_k]}) < V(2));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            v_addPost({v_it, formula([=](Arguments args190) mutable -> V {
                V v_e = args190[0];
                V v_i = args190[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_s = v_i[L"size"_k];
                    V v_cross = (v_s * (v_V ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                    V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_outK({v_e}));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    v_lineSpans({v_i}).invoke(L"forEach"_k, {formula([&](Arguments args192) mutable -> V {
                        V v_L = args192[0];
                        V v_k = args192[1];
                        V v_q = v_E[L"outCubic"_k]({v_inP({v_e, v_i, (V(0.1) + (v_k * V(0.1))), V(0.45)})});
                        if(V(v_q <= V(0.01))){
                            return V{};
                        }
                        V v_u0 = (v_L[L"a0"_k] - (v_s * V(0.08)));
                        V v_len = ((v_L[L"a1"_k] + (v_s * V(0.14))) - v_u0);
                        V v_off = (v_L[L"c"_k] + (v_cross * V(0.66)));
                        V v_M = V(22);
                        V v_top = list({});
                        V v_bot = list({});
                        for(V v_j = V(0); V(v_j <= v_M); (v_j++)){
                            verifyBudget();
                            V v_t = ((v_j / v_M) * v_q);
                            V v_tt = (v_Pt[L"rev"_k] ? (V(1) - v_t) : v_t);
                            V v_th = (((v_s * v_Pt[L"k"_k]) * (V(0.08) + (V(0.92) * V(std::pow(((V(1) - v_t)).number(), (V(0.8)).number()))))) * V(std::sqrt((minimum({V(1), ((v_t / V(0.05)) + V(0.15))})).number())));
                            V v_v = ((v_off + ((v_s * v_Pt[L"bow"_k]) * (V(1) - V(std::sin((((v_t * V(3.141592653589793)) * V(0.85))).number()))))) - ((v_s * v_Pt[L"bow"_k]) * V(0.5)));
                            v_top.invoke(L"push"_k, {v_uv({v_V, (v_u0 + (v_len * v_tt)), (v_v - (v_th / V(2)))})});
                            v_bot.invoke(L"push"_k, {v_uv({v_V, (v_u0 + (v_len * v_tt)), (v_v + (v_th / V(2)))})});
                        }
                        v_e.invoke(L"poly"_k, {v_top.invoke(L"concat"_k, {v_bot.invoke(L"reverse"_k)}), v_lc, v_a, V(false)});
                        return {};
                    })});
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoTapedNote"_v, record({
        {L"name"_k, L"貼り紙"_v},
        {L"en"_k, L"Taped Note"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"boxed"_v},
        {L"plan"_k, formula([=](Arguments args193) mutable -> V {
            V v_rng = args193[0];
            return record({{L"tilt"_k, ([&]()->V{V before44491=v_rng.invoke(L"range"_k, {V(1), V(2.4)});return before44491 * (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(1) : (-V(1)));}())}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}, {L"one"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"apply"_k, formula([=](Arguments args194) mutable -> V {
            V v_env = args194[0];
            V v_it = args194[1];
            V v_Pt = args194[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_paper = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.16)});
            if(V(v_ctr({v_col, v_paper}) < V(2.6))){
                (v_paper = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.08)}));
            }
            V v_tape = root[L"mix"_k]({(v_Pt[L"c"_k] ? ([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[L"accent2"_k]) : v_sc[L"accent"_k]), v_sc[L"bg"_k], V(0.25)});
            v_addPre({v_it, formula([=](Arguments args195) mutable -> V {
                V v_e = args195[0];
                V v_i = args195[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_q = v_E[L"outBack"_k]({v_inP({v_e, v_i, V(0), V(0.36)}), V(1.3)});
                V v_o = v_outK({v_e});
                if(([&](V t)->V{return bool(t) ? t : V(v_o <= V(0.01));})(V(v_q <= V(0.01)))){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_B = v_itemBox({v_i});
                    V v_s = (v_i[L"size"_k] * minimum({([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])}));
                    V v_pad = (v_s * V(0.24));
                    V v_a = ((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_o) * minimum({V(1), (v_q * V(1.4))}));
                    V v_hw = (v_B[L"hw"_k] + v_pad);
                    V v_hh = (v_B[L"hh"_k] + (v_pad * V(0.8)));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_B[L"cx"_k], v_B[L"cy"_k]});
                    v_ctx.invoke(L"rotate"_k, {((v_Pt[L"tilt"_k] * v_DEG) * (V(1) + ((V(1) - v_q) * V(3))))});
                    v_ctx.invoke(L"scale"_k, {(V(0.9) + (V(0.1) * v_q)), (V(0.9) + (V(0.1) * v_q))});
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    (v_ctx.at(L"fillStyle"_k) = v_paper);
                    v_ctx.invoke(L"fillRect"_k, {(-v_hw), (-v_hh), (v_hw * V(2)), (v_hh * V(2))});
                    V v_tw = minimum({(v_s * V(0.62)), (v_hw * V(0.9))});
                    V v_th = (v_s * V(0.19));
                    V v_tq = v_E[L"outCubic"_k]({v_inP({v_e, v_i, V(0.18), V(0.25)})});
                    (v_ctx.at(L"globalAlpha"_k) = ((v_a * V(0.82)) * v_tq));
                    (v_ctx.at(L"fillStyle"_k) = v_tape);
                    V v_strips = (v_Pt[L"one"_k] ? list({list({V(0), (-v_hh), (-V(3))})}) : list({list({(-v_hw), (-v_hh), (-V(40))}), list({v_hw, (-v_hh), V(40)})}));
                    V sourceentry197 = v_strips;
                    for(V entry197 : sourceentry197.each()){
                        verifyBudget();
                        V item198 = entry197;
                        V v_x = item198[0u];
                        V v_y = item198[1u];
                        V v_r = item198[2u];
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {v_x, v_y});
                        v_ctx.invoke(L"rotate"_k, {(v_r * v_DEG)});
                        v_ctx.invoke(L"fillRect"_k, {((-v_tw) / V(2)), ((-v_th) / V(2)), v_tw, v_th});
                        v_ctx.invoke(L"restore"_k);
                    }
                    v_ctx.invoke(L"restore"_k);
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoHiliter"_v, record({
        {L"name"_k, L"蛍光ペン"_v},
        {L"en"_k, L"Highlighter"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"marker"_v},
        {L"plan"_k, formula([=](Arguments args199) mutable -> V {
            V v_rng = args199[0];
            return record({{L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(0.035)), V(0.035)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.46), V(0.56)})}});
        })},
        {L"apply"_k, formula([=](Arguments args200) mutable -> V {
            V v_env = args200[0];
            V v_it = args200[1];
            V v_Pt = args200[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_hc = root[L"fitContrast"_k]({v_firstOK({(v_Pt[L"c"_k] ? list({v_sc[L"accent2"_k], v_sc[L"accent"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k]})), formula([=](Arguments args201) mutable -> V {
                V v_c = args201[0];
                return V(v_ctr({v_c, v_col}) >= V(2));
            }), v_sc[L"accent"_k]}), v_col, V(2.4)});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            v_addPre({v_it, formula([=](Arguments args202) mutable -> V {
                V v_e = args202[0];
                V v_i = args202[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_s = v_i[L"size"_k];
                    V v_cross = (v_s * (v_V ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                    V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_outK({v_e}));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    (v_ctx.at(L"strokeStyle"_k) = v_hc);
                    (v_ctx.at(L"lineCap"_k) = L"round"_v);
                    v_lineSpans({v_i}).invoke(L"forEach"_k, {formula([&](Arguments args204) mutable -> V {
                        V v_L = args204[0];
                        V v_k = args204[1];
                        V v_len = (v_L[L"a1"_k] - v_L[L"a0"_k]);
                        V v_stroke = formula([=](Arguments args205) mutable -> V {
                            V v_d = args205[0];
                            V v_u0 = args205[1];
                            V v_u1 = args205[2];
                            V v_v0 = args205[3];
                            V v_v1 = args205[4];
                            V v_w = args205[5];
                            V v_q = v_E[L"outCubic"_k]({v_inP({v_e, v_i, (v_d + (v_k * V(0.1))), V(0.3)})});
                            if(V(v_q <= V(0.01))){
                                return V{};
                            }
                            V v_A = v_uv({v_V, v_u0, v_v0});
                            V v_B = v_uv({v_V, (v_u0 + ((v_u1 - v_u0) * v_q)), (v_v0 + ((v_v1 - v_v0) * v_q))});
                            (v_ctx.at(L"globalAlpha"_k) = (v_a * (v_dk ? V(0.8) : V(0.62))));
                            (v_ctx.at(L"lineWidth"_k) = v_w);
                            v_ctx.invoke(L"beginPath"_k);
                            v_ctx.invoke(L"moveTo"_k, {v_A[V(0)], v_A[V(1)]});
                            v_ctx.invoke(L"lineTo"_k, {v_B[V(0)], v_B[V(1)]});
                            v_ctx.invoke(L"stroke"_k);
                            return {};
                        });
                        V v_w1 = (v_cross * v_Pt[L"k"_k]);
                        V v_w2 = ((v_cross * v_Pt[L"k"_k]) * V(0.8));
                        V v_t = (v_len * v_Pt[L"tilt"_k]);
                        v_stroke({V(0.06), (v_L[L"a0"_k] + (v_w1 * V(0.2))), (v_L[L"a1"_k] + (v_s * V(0.06))), ((v_L[L"c"_k] - (v_cross * V(0.06))) + v_t), ((v_L[L"c"_k] - (v_cross * V(0.06))) - v_t), v_w1});
                        v_stroke({V(0.22), (v_L[L"a1"_k] - (v_w2 * V(0.1))), (v_L[L"a0"_k] + (v_len * V(0.12))), ((v_L[L"c"_k] + (v_cross * V(0.26))) - (v_t * V(0.6))), ((v_L[L"c"_k] + (v_cross * V(0.3))) + (v_t * V(0.6))), v_w2});
                        return {};
                    })});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    (v_ctx.at(L"lineCap"_k) = L"butt"_v);
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoAccentTicks"_v, record({
        {L"name"_k, L"強調線"_v},
        {L"en"_k, L"Accent Ticks"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"emphasisDots"_v},
        {L"plan"_k, formula([=](Arguments args206) mutable -> V {
            V v_rng = args206[0];
            return record({{L"left"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(3), V(2)})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.56)})}});
        })},
        {L"apply"_k, formula([=](Arguments args207) mutable -> V {
            V v_env = args207[0];
            V v_it = args207[1];
            V v_Pt = args207[2];
            if(([&](V t)->V{return bool(t) ? t : V(!v_lineLike({v_env, v_it}));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            v_addPost({v_it, formula([=](Arguments args208) mutable -> V {
                V v_e = args208[0];
                V v_i = args208[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_q = v_E[L"outBack"_k]({v_inP({v_e, v_i, (v_e[L"cut"_k][L"inDur"_k] * V(0.6)), V(0.28)}), V(2.2)});
                V v_o = v_outK({v_e});
                if(([&](V t)->V{return bool(t) ? t : V(v_o <= V(0.01));})(V(v_q <= V(0.01)))){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_B = v_itemBox({v_i});
                    V v_s = (v_i[L"size"_k] * minimum({([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])}));
                    V v_sg = (v_Pt[L"left"_k] ? (-V(1)) : V(1));
                    V v_ox = (v_B[L"cx"_k] + (v_sg * (v_B[L"hw"_k] + (v_s * V(0.02)))));
                    V v_oy = ((v_B[L"cy"_k] - v_B[L"hh"_k]) + (v_s * V(0.04)));
                    V v_n = v_Pt[L"n"_k];
                    V v_pulse = (V(1) + (V(0.07) * V(std::sin(((v_e[L"ltb"_k] * V(5))).number()))));
                    (v_ctx.at(L"strokeStyle"_k) = v_lc);
                    (v_ctx.at(L"lineCap"_k) = L"round"_v);
                    (v_ctx.at(L"lineWidth"_k) = maximum({V(2.5), (v_s * V(0.065))}));
                    (v_ctx.at(L"globalAlpha"_k) = ((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_o) * minimum({V(1), v_q})));
                    v_ctx.invoke(L"beginPath"_k);
                    for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                        verifyBudget();
                        V v_ang = ((V(v_n == V(2)) ? list({(-V(62)), (-V(28))}) : list({(-V(76)), (-V(45)), (-V(14))}))[v_k] * v_DEG);
                        V v_r0 = (v_s * V(0.22));
                        V v_r1 = (v_r0 + ((((v_s * v_Pt[L"k"_k]) * (([&](V t)->V{return bool(t) ? t : V(v_n == V(2));})(V(v_k == V(1))) ? V(1) : V(0.7))) * v_q) * v_pulse));
                        v_ctx.invoke(L"moveTo"_k, {(v_ox + ((v_sg * V(std::cos((v_ang).number()))) * v_r0)), (v_oy + (V(std::sin((v_ang).number())) * v_r0))});
                        v_ctx.invoke(L"lineTo"_k, {(v_ox + ((v_sg * V(std::cos((v_ang).number()))) * v_r1)), (v_oy + (V(std::sin((v_ang).number())) * v_r1))});
                    }
                    v_ctx.invoke(L"stroke"_k);
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    (v_ctx.at(L"lineCap"_k) = L"butt"_v);
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoAltWeight"_v, record({
        {L"name"_k, L"太細交互"_v},
        {L"en"_k, L"Alternating Weight"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"fauxBold"_v},
        {L"plan"_k, formula([=](Arguments args210) mutable -> V {
            V v_rng = args210[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.9), V(1.15)})}, {L"first"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args211) mutable -> V {
            V v_env = args211[0];
            V v_it = args211[1];
            V v_Pt = args211[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_ix = v_altIx({v_it});
            V v_o = (v_Pt[L"first"_k] ? V(0) : V(1));
            V v_plate = v_onPlate({v_sc, v_col});
            V v_heavy = formula([=](Arguments args212) mutable -> V {
                V v_gi = args212[0];
                V v_g = args212[1];
                return V(((v_ix({v_gi, v_g}) + v_o) % V(2)) == V(0));
            });
            V v_onlyHeavy = formula([=](Arguments args213) mutable -> V {
                V v_gi = args213[0];
                V v_g = args213[1];
                return (([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_g[L"ch"_k]})) : t;})(v_heavy({v_gi, v_g})) ? V(nullptr) : record({{L"hide"_k, V(true)}}));
            });
            V v_onlyLight = formula([=](Arguments args214) mutable -> V {
                V v_gi = args214[0];
                V v_g = args214[1];
                return (([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_g[L"ch"_k]})) : t;})(V(!v_heavy({v_gi, v_g}))) ? V(nullptr) : record({{L"hide"_k, V(true)}}));
            });
            V v_f = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"font"_k]));
            V v_black = regex(L"black|dela|reggae|potta|pop|brush|rampart", L"").invoke(L"test"_k, {v_f});
            V v_fine = regex(L"light|^mincho$|mincho_bold|klee|tokumin|shippori|mono|kiwi|sansui|med", L"").invoke(L"test"_k, {v_f});
            V v_kB = ((v_black ? V(0.026) : (v_fine ? V(0.062) : V(0.045))) * v_Pt[L"k"_k]);
            V v_kT = ((v_black ? V(0.046) : (v_fine ? V(0) : V(0.022))) * v_Pt[L"k"_k]);
            v_addPre({v_it, formula([=](Arguments args215) mutable -> V {
                V v_e = args215[0];
                V v_i = args215[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(v_tracing({v_i}))){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, (v_i[L"size"_k] * v_kB)}, {L"strokeColor"_k, v_col}, {L"charFn"_k, root[L"combineChar"_k]({v_i[L"charFns"_k].invoke(L"concat"_k, {list({v_onlyHeavy})})})}})})});
                }), V(false)});
                return {};
            })});
            if(([&](V t)->V{return bool(t) ? V(v_kT > V(0)) : t;})(V(!v_plate))){
                v_addPost({v_it, formula([=](Arguments args217) mutable -> V {
                    V v_e = args217[0];
                    V v_i = args217[1];
                    if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                        return V{};
                    }
                    v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                        return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, (v_i[L"size"_k] * v_kT)}, {L"strokeColor"_k, v_sc[L"bg"_k]}, {L"charFn"_k, root[L"combineChar"_k]({v_i[L"charFns"_k].invoke(L"concat"_k, {list({v_onlyLight})})})}})})});
                    }), V(false)});
                    return {};
                })});
            }
            return {};
        })}
    })});
    v_reg({L"xoTallWide"_v, record({
        {L"name"_k, L"長平交互"_v},
        {L"en"_k, L"Tall & Wide"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"safe"_k, V(true)},
        {L"ae"_k, L"sizeWave"_v},
        {L"plan"_k, formula([=](Arguments args219) mutable -> V {
            V v_rng = args219[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.76), V(0.82)})}, {L"first"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args220) mutable -> V {
            V v_env = args220[0];
            V v_it = args220[1];
            V v_Pt = args220[2];
            if(V(!v_alive({v_it, V(0.5)}))){
                return V{};
            }
            V v_ix = v_altIx({v_it});
            V v_o = (v_Pt[L"first"_k] ? V(0) : V(1));
            V v_k = v_Pt[L"k"_k];
            V v_K = V(1.13);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args221) mutable -> V {
                V v_gi = args221[0];
                V v_g = args221[1];
                if(root[L"isPunct"_k]({v_g[L"ch"_k]})){
                    return V(nullptr);
                }
                V v_tall = V(((v_ix({v_gi, v_g}) + v_o) % V(2)) == V(0));
                return (v_tall ? record({{L"sx"_k, v_k}, {L"sy"_k, v_K}}) : record({{L"sx"_k, v_K}, {L"sy"_k, v_k}}));
            })});
            return {};
        })}
    })});
    v_reg({L"xoMixedFills"_v, record({
        {L"name"_k, L"柄違い"_v},
        {L"en"_k, L"Mixed Fills"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"halftone"_v},
        {L"plan"_k, formula([=](Arguments args222) mutable -> V {
            V v_rng = args222[0];
            return record({{L"a"_k, v_rng.invoke(L"pick"_k, {list({L"dots"_v, L"dots"_v, L"grid"_v})})}, {L"b"_k, v_rng.invoke(L"pick"_k, {list({L"lines"_v, L"stripes"_v, L"hatch"_v})})}, {L"o"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}});
        })},
        {L"apply"_k, formula([=](Arguments args223) mutable -> V {
            V v_env = args223[0];
            V v_it = args223[1];
            V v_Pt = args223[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_ix = v_altIx({v_it});
            V v_tone = root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.72)});
            V v_only = formula([=](Arguments args224) mutable -> V {
                V v_m = args224[0];
                return formula([=](Arguments args225) mutable -> V {
                    V v_gi = args225[0];
                    V v_g = args225[1];
                    return (([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_g[L"ch"_k]})) : t;})(V(((v_ix({v_gi, v_g}) + v_Pt[L"o"_k]) % V(3)) == v_m)) ? V(nullptr) : record({{L"hide"_k, V(true)}}));
                });
            });
            V v_fA = v_only({V(1)});
            V v_fB = v_only({V(2)});
            v_addPost({v_it, formula([=](Arguments args226) mutable -> V {
                V v_e = args226[0];
                V v_i = args226[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_st = maximum({V(1.2), (v_i[L"size"_k] * V(0.02))});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"pattern"_k, v_Pt[L"a"_k]}, {L"patternColor"_k, v_col}, {L"patternBg"_k, v_tone}, {L"stroke"_k, v_st}, {L"strokeColor"_k, v_col}, {L"charFn"_k, root[L"combineChar"_k]({v_i[L"charFns"_k].invoke(L"concat"_k, {list({v_fA})})})}})})});
                    root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"pattern"_k, v_Pt[L"b"_k]}, {L"patternColor"_k, v_col}, {L"patternBg"_k, v_tone}, {L"stroke"_k, v_st}, {L"strokeColor"_k, v_col}, {L"charFn"_k, root[L"combineChar"_k]({v_i[L"charFns"_k].invoke(L"concat"_k, {list({v_fB})})})}})})});
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoTrackRamp"_v, record({
        {L"name"_k, L"字間漸増"_v},
        {L"en"_k, L"Tracking Ramp"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"safe"_k, V(true)},
        {L"ae"_k, L"kerningWide"_v},
        {L"plan"_k, formula([=](Arguments args228) mutable -> V {
            V v_rng = args228[0];
            return record({{L"t"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.44)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}});
        })},
        {L"apply"_k, formula([=](Arguments args229) mutable -> V {
            V v_env = args229[0];
            V v_it = args229[1];
            V v_Pt = args229[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_it[L"size"_k] <= V(1));})(V(!v_it[L"text"_k]))){
                return V{};
            }
            V v_lay = root[L"layoutText"_k]({v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_size0 = v_it[L"size"_k];
            V v_byLine = cache();
            V sourceentry230 = v_lay;
            for(V entry230 : sourceentry230.each()){
                verifyBudget();
                V v_g = entry230;
                if(V(!v_byLine.invoke(L"has"_k, {v_g[L"li"_k]}))){
                    v_byLine.invoke(L"set"_k, {v_g[L"li"_k], list({})});
                }
                v_byLine.invoke(L"get"_k, {v_g[L"li"_k]}).invoke(L"push"_k, {v_g});
            }
            V v_ok = V(false);
            V sourceentry231 = v_byLine.invoke(L"values"_k);
            for(V entry231 : sourceentry231.each()){
                verifyBudget();
                V v_gs = entry231;
                if(V(v_gs[L"length"_k] >= V(3))){
                    (v_ok = V(true));
                }
            }
            if(V(!v_ok)){
                return V{};
            }
            V v_sh = (V(1) / (V(1) + v_Pt[L"t"_k]));
            V v_F = list({});
            V v_ext = formula([=](Arguments args232) mutable -> V {
                V v_g = args232[0];
                return (v_V ? v_g[L"h"_k] : v_g[L"w"_k]);
            });
            V v_pos = formula([=](Arguments args233) mutable -> V {
                V v_g = args233[0];
                return (v_V ? v_g[L"y"_k] : v_g[L"x"_k]);
            });
            V sourceentry234 = v_byLine.invoke(L"values"_k);
            for(V entry234 : sourceentry234.each()){
                verifyBudget();
                V v_gs = entry234;
                V v_n = v_gs[L"length"_k];
                V v_old0 = (v_pos({v_gs[V(0)]}) - (v_ext({v_gs[V(0)]}) / V(2)));
                V v_old1 = (v_pos({v_gs[(v_n - V(1))]}) + (v_ext({v_gs[(v_n - V(1))]}) / V(2)));
                V v_len = (v_old1 - v_old0);
                V v_T = (v_Pt[L"t"_k] * v_len);
                V v_Wsum = maximum({V(1), (((v_n - V(1)) * (v_n - V(2))) / V(2))});
                V v_cum = V(0);
                for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                    verifyBudget();
                    V v_g = v_gs[v_k];
                    V v_xp = (v_pos({v_g}) + v_cum);
                    V v_x2;
                    if(V(v_it[L"align"_k] == L"left"_v)){
                        (v_x2 = (v_old0 + ((v_xp - v_old0) * v_sh)));
                    }else{
                        if(([&](V t)->V{return bool(t) ? V(!v_V) : t;})(V(v_it[L"align"_k] == L"right"_v))){
                            (v_x2 = (v_old1 + ((v_xp - (v_old1 + v_T)) * v_sh)));
                        }else{
                            V v_c = ((v_old0 + v_old1) / V(2));
                            (v_x2 = (v_c + ((v_xp - (v_c + (v_T / V(2)))) * v_sh)));
                        }
                    }
                    (v_F.at(v_g[L"i"_k]) = ((v_x2 - v_pos({v_g})) / v_size0));
                    if(V(v_k < (v_n - V(1)))){
                        (v_cum += (V(v_n >= V(3)) ? ((v_T * (v_Pt[L"rev"_k] ? ((v_n - V(2)) - v_k) : v_k)) / v_Wsum) : v_T));
                    }
                }
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args235) mutable -> V {
                V v_gi = args235[0];
                V v_g = args235[1];
                V v_f = v_F[v_gi];
                if(V(!(v_f).present())){
                    return V(nullptr);
                }
                return (v_V ? record({{L"s"_k, v_sh}, {L"dy"_k, (((v_f * v_g[L"w"_k]) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_g[L"fs"_k])) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))}}) : record({{L"s"_k, v_sh}, {L"dx"_k, (((v_f * v_g[L"h"_k]) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_g[L"fs"_k])) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]))}}));
            })});
            return {};
        })}
    })});
    v_reg({L"xoDoublePrint"_v, record({
        {L"name"_k, L"二度刷り"_v},
        {L"en"_k, L"Double Print"_v},
        {L"tags"_k, list({L"glitch"_v, L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"safe"_k, V(true)},
        {L"ae"_k, L"glitchSplit"_v},
        {L"plan"_k, formula([=](Arguments args236) mutable -> V {
            V v_rng = args236[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.075)})}, {L"r"_k, ([&]()->V{V before55257=v_rng.invoke(L"range"_k, {V(0.7), V(1.5)});return before55257 * (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(1) : (-V(1)));}())}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.34), V(0.44)})}, {L"up"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args237) mutable -> V {
            V v_env = args237[0];
            V v_it = args237[1];
            V v_Pt = args237[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            v_addPre({v_it, formula([=](Arguments args238) mutable -> V {
                V v_e = args238[0];
                V v_i = args238[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_q = (v_E[L"outCubic"_k]({v_inP({v_e, v_i, V(0.02), V(0.35)})}) * v_outK({v_e}));
                if(V(v_q <= V(0.02))){
                    return V{};
                }
                V v_m = root[L"measure"_k]({v_i});
                V v_along = maximum({v_m[L"w"_k], v_m[L"h"_k]});
                V v_d = ((v_i[L"size"_k] * v_Pt[L"d"_k]) * v_q);
                V v_o = v_rotOff({v_i, v_d, (v_d * (v_Pt[L"up"_k] ? (-V(0.45)) : V(0.45)))});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + v_o[V(0)])}, {L"y"_k, (v_i[L"y"_k] + v_o[V(1)])}, {L"rot"_k, (([&](V t)->V{return bool(t) ? t : V(0);})(v_i[L"rot"_k]) + ((v_Pt[L"r"_k] * v_q) * minimum({V(1), (V(700) / maximum({V(1), v_along}))})))}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_Pt[L"a"_k])}})})});
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoHalfKnock"_v, record({
        {L"name"_k, L"半抜き"_v},
        {L"en"_k, L"Half Knockout"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"marker"_v},
        {L"plan"_k, formula([=](Arguments args240) mutable -> V {
            V v_rng = args240[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {(-V(0.04)), V(0.1)})}, {L"top"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"apply"_k, formula([=](Arguments args241) mutable -> V {
            V v_env = args241[0];
            V v_it = args241[1];
            V v_Pt = args241[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_tc = v_textOn({v_col, v_sc[L"bg"_k], v_sc});
            V v_lag = v_pieceLag({v_env, v_it});
            V v_rects = formula([=](Arguments args242) mutable -> V {
                V v_e = args242[0];
                V v_i = args242[1];
                V v_out = list({});
                V v_V = V(!V(!v_i[L"vertical"_k]));
                V v_s = v_i[L"size"_k];
                V v_cross = (v_s * (v_V ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                V v_o = v_E[L"inCubic"_k]({v_e[L"pOut"_k]});
                V sourceentry243 = v_lineSpans({v_i});
                for(V entry243 : sourceentry243.each()){
                    verifyBudget();
                    V v_L = entry243;
                    V v_q = v_E[L"outExpo"_k]({v_inP({v_e, v_i, ((V(0.03) + v_lag) + (v_L[L"li"_k] * V(0.07))), V(0.4)})});
                    if(([&](V t)->V{return bool(t) ? t : V(v_o >= V(1));})(V(v_q <= V(0)))){
                        continue;
                    }
                    V v_pad = (v_s * V(0.16));
                    V v_a0 = (v_L[L"a0"_k] - v_pad);
                    V v_len = ((v_L[L"a1"_k] + v_pad) - v_a0);
                    V v_p0 = (v_a0 + (v_len * v_o));
                    V v_p1 = (v_a0 + (v_len * v_q));
                    if(V((v_p1 - v_p0) < V(1))){
                        continue;
                    }
                    V v_v0 = (v_L[L"c"_k] + (v_cross * v_Pt[L"at"_k]));
                    V v_v1 = (v_L[L"c"_k] + (v_cross * V(0.62)));
                    if(v_Pt[L"top"_k]){
                        (v_v0 = (v_L[L"c"_k] - (v_cross * V(0.62))));
                        (v_v1 = (v_L[L"c"_k] - (v_cross * v_Pt[L"at"_k])));
                    }
                    v_out.invoke(L"push"_k, {(v_V ? list({v_v0, v_p0, (v_v1 - v_v0), (v_p1 - v_p0)}) : list({v_p0, v_v0, (v_p1 - v_p0), (v_v1 - v_v0)}))});
                }
                return v_out;
            });
            v_addPre({v_it, formula([=](Arguments args244) mutable -> V {
                V v_e = args244[0];
                V v_i = args244[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V sourceentry246 = v_rects({v_e, v_i});
                    for(V entry246 : sourceentry246.each()){
                        verifyBudget();
                        V v_r = entry246;
                        v_e.invoke(L"rect"_k, {v_r[V(0)], v_r[V(1)], v_r[V(2)], v_r[V(3)], v_col, ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]), V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            v_addPost({v_it, formula([=](Arguments args247) mutable -> V {
                V v_e = args247[0];
                V v_i = args247[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_R = v_rects({v_e, v_i});
                if(V(!v_R[L"length"_k])){
                    return V{};
                }
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    V sourceentry249 = v_R;
                    for(V entry249 : sourceentry249.each()){
                        verifyBudget();
                        V v_r = entry249;
                        v_ctx.invoke(L"rect"_k, {v_r[V(0)], v_r[V(1)], v_r[V(2)], v_r[V(3)]});
                    }
                    v_ctx.invoke(L"clip"_k);
                    root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"rot"_k, V(0)}, {L"skew"_k, V(0)}, {L"blur"_k, V(0)}, {L"color"_k, v_tc}, {L"strokeColor"_k, v_tc}})})});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"xoTopCrop"_v, record({
        {L"name"_k, L"頭切り"_v},
        {L"en"_k, L"Cropped Top"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"cutShift"_v},
        {L"plan"_k, formula([=](Arguments args250) mutable -> V {
            V v_rng = args250[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.19), V(0.24)})}, {L"foot"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"apply"_k, formula([=](Arguments args251) mutable -> V {
            V v_env = args251[0];
            V v_it = args251[1];
            V v_Pt = args251[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            V v_g = ((v_Pt[L"k"_k] * v_E[L"outCubic"_k]({v_inP({v_env, v_it, (v_env[L"cut"_k][L"inDur"_k] * V(0.5)), V(0.35)})})) * v_outK({v_env}));
            if(V(v_g < V(0.004))){
                return V{};
            }
            V v_side = (V(v_Pt[L"foot"_k] != v_V) ? V(1) : (-V(1)));
            V v_cl = (V(v_side > V(0)) ? list({(-V(0.8)), (V(0.5) - v_g)}) : list({((-V(0.5)) + v_g), V(0.8)}));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                return (v_V ? record({{L"clipX"_k, v_cl}}) : record({{L"clipY"_k, v_cl}}));
            })});
            if(v_lineLike({v_env, v_it})){
                v_addPost({v_it, formula([=](Arguments args253) mutable -> V {
                    V v_e = args253[0];
                    V v_i = args253[1];
                    if(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                        return V{};
                    }
                    v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                        V v_s = v_i[L"size"_k];
                        V v_cross = (v_s * (v_V ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                        V v_lw = maximum({V(1.4), (v_s * V(0.018))});
                        V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * minimum({V(1), ((v_g / v_Pt[L"k"_k]) * V(1.5))}));
                        v_lineSpans({v_i}).invoke(L"forEach"_k, {formula([&](Arguments args255) mutable -> V {
                            V v_L = args255[0];
                            V v_k = args255[1];
                            V v_q = v_E[L"outExpo"_k]({v_inP({v_e, v_i, ((v_e[L"cut"_k][L"inDur"_k] * V(0.5)) + (v_k * V(0.06))), V(0.4)})});
                            if(V(v_q <= V(0.01))){
                                return V{};
                            }
                            V v_u0 = (v_L[L"a0"_k] - (v_s * V(0.3)));
                            V v_len = ((v_L[L"a1"_k] + (v_s * V(0.3))) - v_u0);
                            V v_v = (v_L[L"c"_k] + ((v_side * (V(0.5) - v_g)) * v_cross));
                            v_e.invoke(L"line"_k, {list({v_uv({v_V, v_u0, v_v}), v_uv({v_V, (v_u0 + (v_len * v_q)), v_v})}), v_lc, v_lw, v_a, V(false)});
                            return {};
                        })});
                        return {};
                    })});
                    return {};
                })});
            }
            return {};
        })}
    })});
    v_reg({L"xoOverlapKern"_v, record({
        {L"name"_k, L"重ね詰め"_v},
        {L"en"_k, L"Overlap Kerning"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"outlineFill"_v},
        {L"plan"_k, formula([=](Arguments args256) mutable -> V {
            V v_rng = args256[0];
            return record({{L"t"_k, v_rng.invoke(L"range"_k, {V(0.13), V(0.17)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.065)})}});
        })},
        {L"apply"_k, formula([=](Arguments args257) mutable -> V {
            V v_env = args257[0];
            V v_it = args257[1];
            V v_Pt = args257[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_glyphN({v_it[L"text"_k]}) < V(2));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_latin = regex(L"[A-Za-z0-9]", L"").invoke(L"test"_k, {v_it[L"text"_k]});
            V v_m0 = root[L"measure"_k]({v_it});
            V v_a0 = (v_V ? v_m0[L"h"_k] : v_m0[L"w"_k]);
            (v_it.at(L"track"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) - (v_Pt[L"t"_k] * (v_latin ? V(0.4) : (v_V ? V(0.8) : V(1))))));
            V v_m1 = root[L"measure"_k]({v_it});
            V v_a1 = (v_V ? v_m1[L"h"_k] : v_m1[L"w"_k]);
            (v_it.at(L"size"_k) *= v_clamp({(v_a0 / maximum({V(1), v_a1})), V(1), V(1.16)}));
            (v_it.at(L"strokeColor"_k) = v_sc[L"bg"_k]);
            (v_it.at(L"strokeUnder"_k) = V(true));
            v_sized({v_it, v_env, formula([=](Arguments args258) mutable -> V {
                V v_i = args258[0];
                V v_e = args258[1];
                (v_i.at(L"stroke"_k) = (v_inPieces({v_e, v_i}) ? V(0) : maximum({V(2), (v_i[L"size"_k] * v_Pt[L"k"_k])})));
                return {};
            })});
            return {};
        })}
    })});
}
}
