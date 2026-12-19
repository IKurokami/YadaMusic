// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_treattrans
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_treattrans(V root){
    V v_E = root[L"E"_k];
    V v_PK = L"treattrans"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_k = args1[1];
        V v_d = args1[2];
        return root[L"register"_k]({v_g, v_k, v_d, v_PK});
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
    V v_textOn = formula([=](Arguments args10) mutable -> V {
        V v_box = args10[0];
        V v_pref = args10[1];
        V v_sc = args10[2];
        return (V(v_ctr({v_pref, v_box}) >= V(3)) ? v_pref : v_best({list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], L"#111111"_v, L"#FFFFFF"_v}), v_box}));
    });
    V v_markCol = formula([=](Arguments args11) mutable -> V {
        V v_sc = args11[0];
        V v_col = args11[1];
        return v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_col}), formula([=](Arguments args12) mutable -> V {
            V v_c = args12[0];
            return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2));
        }), v_col});
    });
    V v_TR = L"rgba(0,0,0,0)"_v;
    V v_onPlate = formula([=](Arguments args13) mutable -> V {
        V v_sc = args13[0];
        V v_col = args13[1];
        return V(v_ctr({v_col, v_sc[L"bg"_k]}) < V(1.5));
    });
    V v_alive = formula([=](Arguments args14) mutable -> V {
        V v_it = args14[0];
        V v_amin = fallback(args14[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    V v_colOf = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        V v_it = args15[1];
        return ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"fg"_k];})(v_it[L"color"_k]);
    });
    V v_addPre = formula([=](Arguments args16) mutable -> V {
        V v_it = args16[0];
        V v_f = args16[1];
        V v_p = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_p ? formula([=](Arguments args17) mutable -> V {
            V v_e = args17[0];
            V v_i = args17[1];
            v_p({v_e, v_i});
            v_f({v_e, v_i});
            return {};
        }) : v_f));
        return {};
    });
    V v_addPost = formula([=](Arguments args18) mutable -> V {
        V v_it = args18[0];
        V v_f = args18[1];
        V v_p = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_p ? formula([=](Arguments args19) mutable -> V {
            V v_e = args19[0];
            V v_i = args19[1];
            V v_b = args19[2];
            v_p({v_e, v_i, v_b});
            v_f({v_e, v_i, v_b});
            return {};
        }) : v_f));
        return {};
    });
    V v_sized = formula([=](Arguments args20) mutable -> V {
        V v_it = args20[0];
        V v_env = args20[1];
        V v_f = args20[2];
        v_f({v_it, v_env});
        v_addPre({v_it, formula([=](Arguments args21) mutable -> V {
            V v_e = args21[0];
            V v_i = args21[1];
            return v_f({v_i, v_e});
        })});
        return {};
    });
    V v_inP = formula([=](Arguments args22) mutable -> V {
        V v_env = args22[0];
        V v_it = args22[1];
        V v_d = args22[2];
        V v_len = args22[3];
        return v_clamp({(((v_env[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k])) - v_d) / v_len)});
    });
    V v_glyphN = formula([=](Arguments args23) mutable -> V {
        V v_t = args23[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t))}).invoke(L"filter"_k, {formula([&](Arguments args24) mutable -> V {
            V v_c = args24[0];
            return v_c.invoke(L"trim"_k);
        })})[L"length"_k];
    });
    V v_isSp = formula([=](Arguments args25) mutable -> V {
        V v_ch = args25[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_inPieces = formula([=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        V v_it = args26[1];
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
    V v_withFx = formula([=](Arguments args27) mutable -> V {
        V v_env = args27[0];
        V v_it = args27[1];
        V v_fn = args27[2];
        V v_local = fallback(args27[3], V(true));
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
        {OnExit cleanup33{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            if(([&](V t)->V{return bool(t) ? v_it[L"vbands"_k][L"length"_k] : t;})(v_it[L"vbands"_k])){
                V sourceentry29 = v_it[L"vbands"_k];
                for(V entry29 : sourceentry29.each()){
                    verifyBudget();
                    V item30 = entry29;
                    V v_x0 = item30[0u];
                    V v_x1 = item30[1u];
                    V v_dy = item30[2u];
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
                    V sourceentry31 = v_it[L"bands"_k];
                    for(V entry31 : sourceentry31.each()){
                        verifyBudget();
                        V item32 = entry31;
                        V v_y0 = item32[0u];
                        V v_y1 = item32[1u];
                        V v_dx = item32[2u];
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
    V v_lineSpans = formula([=](Arguments args34) mutable -> V {
        V v_it = args34[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_map = cache();
        V sourceentry35 = v_lay;
        for(V entry35 : sourceentry35.each()){
            verifyBudget();
            V v_g = entry35;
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
        return flatten({v_map.invoke(L"values"_k)}).invoke(L"sort"_k, {formula([&](Arguments args36) mutable -> V {
            V v_a = args36[0];
            V v_b = args36[1];
            return (v_a[L"li"_k] - v_b[L"li"_k]);
        })});
    });
    V v_glyphList = formula([=](Arguments args37) mutable -> V {
        V v_it = args37[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry38 = v_lay;
        for(V entry38 : sourceentry38.each()){
            verifyBudget();
            V v_g = entry38;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            V v_c = (v_it[L"charFn"_k] ? v_it.invoke(L"charFn"_k, {v_g[L"i"_k], v_g, v_lay[L"N"_k]}) : V(nullptr));
            if(([&](V t)->V{return bool(t) ? v_c[L"hide"_k] : t;})(v_c)){
                continue;
            }
            v_out.invoke(L"push"_k, {record({{L"g"_k, v_g}, {L"x"_k, (((v_g[L"x"_k] * v_sx) + (v_g[L"vx"_k] * v_sx)) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dx"_k] : t;})(v_c)))}, {L"y"_k, (((v_g[L"y"_k] * v_sy) + (v_g[L"vy"_k] * v_sy)) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dy"_k] : t;})(v_c)))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}, {L"s"_k, (([&](V t)->V{return bool(t) ? V((v_c[L"s"_k]).present()) : t;})(v_c) ? v_c[L"s"_k] : V(1))}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"rot"_k] : t;})(v_c))}, {L"a"_k, (([&](V t)->V{return bool(t) ? V((v_c[L"a"_k]).present()) : t;})(v_c) ? v_c[L"a"_k] : V(1))}})});
        }
        return v_out;
    });
    V v_bare = formula([=](Arguments args39) mutable -> V {
        V v_i = args39[0];
        V v_extra = args39[1];
        return assign({record(), v_i, record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"patternBg"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}, {L"strokeDash"_k, V(nullptr)}, {L"strokeUnder"_k, V(false)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"clip"_k, V(nullptr)}, {L"clipY"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"blend"_k, V(nullptr)}, {L"_lay"_k, V(nullptr)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)});
    });
    V v_tracing = formula([=](Arguments args40) mutable -> V {
        V v_i = args40[0];
        return ([&](V t)->V{return bool(t) ? V(v_i[L"dash"_k] < V(1)) : t;})(V((v_i[L"dash"_k]).present()));
    });
    v_reg({L"treat"_v, L"neonOutline"_v, record({
        {L"name"_k, L"ネオン管"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args41) mutable -> V {
            V v_rng = args41[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.024), V(0.032)})}, {L"fl"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"apply"_k, formula([=](Arguments args42) mutable -> V {
            V v_env = args42[0];
            V v_it = args42[1];
            V v_P = args42[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it, V(0.5)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_gc = (v_dk ? v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}), formula([=](Arguments args43) mutable -> V {
                V v_c = args43[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.2)) : t;})(V(root[L"lum"_k]({v_c}) > (root[L"lum"_k]({v_sc[L"bg"_k]}) + V(0.15))));
            }), v_col}) : v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}), formula([=](Arguments args44) mutable -> V {
                V v_c = args44[0];
                return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.8));
            }), v_col}));
            V v_tube = (v_dk ? root[L"mix"_k]({v_col, L"#FFFFFF"_v, V(0.4)}) : v_col);
            (v_it.at(L"fill"_k) = V(false));
            (v_it.at(L"strokeColor"_k) = v_tube);
            v_sized({v_it, v_env, formula([=](Arguments args45) mutable -> V {
                V v_i = args45[0];
                (v_i.at(L"stroke"_k) = maximum({V(1.4), (v_i[L"size"_k] * v_P[L"k"_k])}));
                (v_i.at(L"shadow"_k) = record({{L"color"_k, root[L"rgba"_k]({v_gc, (v_dk ? V(1) : V(0.7))})}, {L"blur"_k, (v_i[L"size"_k] * V(0.07))}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}}));
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args46) mutable -> V {
                V v_e = args46[0];
                V v_i = args46[1];
                if(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_s = v_i[L"size"_k];
                V v_c = v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, ((v_s * v_P[L"k"_k]) * V(4.5))}, {L"strokeColor"_k, v_gc}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * (v_dk ? V(0.22) : V(0.16)))}, {L"shadow"_k, record({{L"color"_k, root[L"rgba"_k]({v_gc, V(0.9)})}, {L"blur"_k, (v_s * V(0.16))}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}})}})});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_c});
                }), V(false)});
                return {};
            })});
            if(v_P[L"fl"_k]){
                V v_s0 = root[L"h"_k]({v_env[L"cut"_k][L"seed"_k], ((v_it[L"mi"_k] | V(0)) + V(3)), V(41)});
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args48) mutable -> V {
                    V v_gi = args48[0];
                    V v_r = root[L"r"_k]({v_s0, v_gi, v_env[L"step"_k]});
                    return (V(v_r < V(0.03)) ? record({{L"a"_k, V(0.22)}}) : (V(v_r < V(0.05)) ? record({{L"a"_k, V(0.6)}}) : V(nullptr)));
                })});
            }
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"chrome"_v, record({
        {L"name"_k, L"クローム"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args49) mutable -> V {
            V v_rng = args49[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"silver"_v, L"silver"_v, L"sunset"_v})})}, {L"h"_k, v_rng.invoke(L"range"_k, {V(0.5), V(0.56)})}});
        })},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_P = args50[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_light = V(root[L"lum"_k]({v_col}) > V(0.42));
            V v_h = v_P[L"h"_k];
            V v_acc = v_accentFor({v_sc, v_col, V(1.3)});
            V v_top0 = (v_light ? L"#FFFFFF"_v : root[L"mix"_k]({v_col, L"#FFFFFF"_v, V(0.55)}));
            V v_top1 = (v_light ? root[L"mix"_k]({v_col, L"#000000"_v, V(0.42)}) : v_col);
            V v_band = root[L"mix"_k]({v_col, L"#000000"_v, (v_light ? V(0.62) : V(0.45))});
            V v_low0 = (V(v_P[L"v"_k] == L"sunset"_v) ? root[L"mix"_k]({v_acc, L"#FFFFFF"_v, V(0.5)}) : root[L"mix"_k]({v_col, L"#FFFFFF"_v, (v_light ? V(0.75) : V(0.42))}));
            V v_low1 = (V(v_P[L"v"_k] == L"sunset"_v) ? v_acc : root[L"mix"_k]({v_col, L"#000000"_v, (v_light ? V(0.12) : V(0.25))}));
            (v_it.at(L"gradient"_k) = list({list({V(0.08), v_top0}), list({v_h, v_top1}), list({v_h, v_band}), list({(v_h + V(0.03)), v_band}), list({(v_h + V(0.03)), v_low0}), list({V(0.94), v_low1})}));
            (v_it.at(L"strokeColor"_k) = (v_light ? root[L"mix"_k]({v_col, L"#000000"_v, V(0.7)}) : root[L"mix"_k]({v_col, L"#000000"_v, V(0.35)})));
            v_sized({v_it, v_env, formula([=](Arguments args51) mutable -> V {
                V v_i = args51[0];
                (v_i.at(L"stroke"_k) = maximum({V(1.2), (v_i[L"size"_k] * V(0.022))}));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"rainbow"_v, record({
        {L"name"_k, L"虹色"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args52) mutable -> V {
            V v_rng = args52[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"drift"_v, L"drift"_v, L"steps"_v})})}, {L"sp"_k, v_rng.invoke(L"range"_k, {V(0.28), V(0.45)})}, {L"dir"_k, (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(1) : (-V(1)))}});
        })},
        {L"apply"_k, formula([=](Arguments args53) mutable -> V {
            V v_env = args53[0];
            V v_it = args53[1];
            V v_P = args53[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_pal = list({v_col});
            V sourceentry54 = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"sub"_k]});
            for(V entry54 : sourceentry54.each()){
                verifyBudget();
                V v_c = entry54;
                if(([&](V t)->V{return bool(t) ? v_pal.invoke(L"every"_k, {formula([&](Arguments args55) mutable -> V {
                    V v_p = args55[0];
                    return V(v_ctr({v_p, v_c}) >= V(1.25));
                })}) : t;})(([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.8)) : t;})(v_c))){
                    v_pal.invoke(L"push"_k, {v_c});
                }
            }
            if(V(v_pal[L"length"_k] < V(3))){
                v_pal.invoke(L"push"_k, {root[L"fitContrast"_k]({root[L"mix"_k]({v_sc[L"accent"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"accent2"_k]), V(0.5)}), v_sc[L"bg"_k], V(2)})});
            }
            V v_L = v_pal[L"length"_k];
            V v_off = (v_it[L"mi"_k] | V(0));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args56) mutable -> V {
                V v_gi = args56[0];
                if(V(v_P[L"v"_k] == L"steps"_v)){
                    V v_k = (((((v_gi + v_off) + (V(std::floor(((v_env[L"ltb"_k] * V(2.2))).number())) * v_P[L"dir"_k])) % v_L) + v_L) % v_L);
                    return record({{L"color"_k, v_pal[v_k]}});
                }
                V v_u = (((v_gi + v_off) * v_P[L"sp"_k]) - ((v_env[L"ltb"_k] * V(0.75)) * v_P[L"dir"_k]));
                V v_k = (((v_u % v_L) + v_L) % v_L);
                V v_a = V(std::floor((v_k).number()));
                V v_f = root[L"smooth"_k]({V(0.3), V(0.7), (v_k - v_a)});
                return record({{L"color"_k, root[L"mix"_k]({v_pal[v_a], v_pal[((v_a + V(1)) % v_L)], v_f})}});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"glitchSplit"_v, record({
        {L"name"_k, L"色版ズレ"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args57) mutable -> V {
            V v_rng = args57[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.08)})}, {L"up"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_P = args58[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_cands = list({v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"accent"_k], v_sc[L"accent2"_k]}).invoke(L"filter"_k, {formula([&](Arguments args59) mutable -> V {
                V v_c = args59[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.15)) : t;})(([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.4)) : t;})(v_c));
            })});
            V v_cA = ([&](V t)->V{return bool(t) ? t : v_accentFor({v_sc, v_col, V(1.4)});})(v_cands[V(0)]);
            V v_cB = ([&](V t)->V{return bool(t) ? t : root[L"mix"_k]({v_cA, v_sc[L"bg"_k], V(0.4)});})(v_cands.invoke(L"find"_k, {formula([&](Arguments args60) mutable -> V {
                V v_c = args60[0];
                return V(v_ctr({v_c, v_cA}) >= V(1.3));
            })}));
            V v_s0 = root[L"h"_k]({v_env[L"cut"_k][L"seed"_k], ((v_it[L"mi"_k] | V(0)) + V(5)), V(43)});
            v_addPre({v_it, formula([=](Arguments args61) mutable -> V {
                V v_e = args61[0];
                V v_i = args61[1];
                V v_r = root[L"r"_k]({v_s0, v_e[L"step"_k]});
                V v_hit = ([&](V t)->V{return bool(t) ? V(v_e[L"lt"_k] > (v_e[L"cut"_k][L"inDur"_k] * V(0.5))) : t;})(V(v_r < V(0.2)));
                if(([&](V t)->V{return bool(t) ? V(v_e[L"pass"_k] == L"main"_v) : t;})(([&](V t)->V{return bool(t) ? V(!v_i[L"vbands"_k]) : t;})(([&](V t)->V{return bool(t) ? V(!v_i[L"bands"_k]) : t;})(v_hit)))){
                    V v_s = v_i[L"size"_k];
                    (v_i.at(L"bands"_k) = root[L"itemBands"_k]({v_e, v_i, V(4), formula([=](Arguments args62) mutable -> V {
                        V v_k = args62[0];
                        return (V(root[L"r"_k]({v_s0, v_e[L"step"_k], v_k, V(7)}) < V(0.55)) ? ((root[L"rs"_k]({v_s0, v_e[L"step"_k], v_k, V(8)}) * v_s) * V(0.16)) : V(0));
                    })}));
                }
                if(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_s = v_i[L"size"_k];
                V v_d = ((v_s * v_P[L"d"_k]) * (v_hit ? (V(1.8) + root[L"r"_k]({v_s0, v_e[L"step"_k], V(2)})) : V(1)));
                V v_dy = ((v_P[L"up"_k] ? (v_d * V(0.45)) : V(0)) + (v_hit ? ((root[L"rs"_k]({v_s0, v_e[L"step"_k], V(3)}) * v_s) * V(0.02)) : V(0)));
                V v_cp = formula([=](Arguments args63) mutable -> V {
                    V v_c = args63[0];
                    V v_k = args63[1];
                    return v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + (v_d * v_k))}, {L"y"_k, (v_i[L"y"_k] + (v_dy * v_k))}, {L"color"_k, v_c}, {L"strokeColor"_k, v_c}, {L"stroke"_k, V(0)}, {L"blend"_k, (v_dk ? L"screen"_v : L"multiply"_v)}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * V(0.95))}})});
                });
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    root[L"drawItem"_k]({v_e, v_cp({v_cA, (-V(1))})});
                    root[L"drawItem"_k]({v_e, v_cp({v_cB, V(1)})});
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"shadowStack"_v, record({
        {L"name"_k, L"多重影"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args65) mutable -> V {
            V v_rng = args65[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.055)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), V(0.5)}), list({V(0), V(1)})})})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(3), V(4)})})}});
        })},
        {L"apply"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V v_it = args66[1];
            V v_P = args66[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_cols = list({});
            V sourceentry67 = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostB"_k], v_sc[L"ghostA"_k], v_sc[L"ink"_k], v_sc[L"sub"_k], v_sc[L"fg"_k]});
            for(V entry67 : sourceentry67.each()){
                verifyBudget();
                V v_c = entry67;
                if(([&](V t)->V{return bool(t) ? v_cols.invoke(L"every"_k, {formula([&](Arguments args68) mutable -> V {
                    V v_p = args68[0];
                    return V(v_ctr({v_p, v_c}) >= V(1.12));
                })}) : t;})(([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.12)) : t;})(([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.4)) : t;})(v_c)))){
                    v_cols.invoke(L"push"_k, {v_c});
                }
            }
            while(V(v_cols[L"length"_k] < v_P[L"n"_k])){
                verifyBudget();
                v_cols.invoke(L"push"_k, {root[L"mix"_k]({(v_cols[L"length"_k] ? v_cols[(v_cols[L"length"_k] - V(1))] : v_accentFor({v_sc, v_col})), v_sc[L"bg"_k], V(0.35)})});
            }
            (v_it.at(L"strokeColor"_k) = v_sc[L"bg"_k]);
            (v_it.at(L"strokeUnder"_k) = V(true));
            v_sized({v_it, v_env, formula([=](Arguments args69) mutable -> V {
                V v_i = args69[0];
                (v_i.at(L"stroke"_k) = maximum({V(1.5), (v_i[L"size"_k] * V(0.028))}));
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args70) mutable -> V {
                V v_e = args70[0];
                V v_i = args70[1];
                if(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_s = v_i[L"size"_k];
                V v_d = (v_s * v_P[L"d"_k]);
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    for(V v_k = v_P[L"n"_k]; V(v_k >= V(1)); (v_k--)){
                        verifyBudget();
                        root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + ((v_P[L"dir"_k][V(0)] * v_d) * v_k))}, {L"y"_k, (v_i[L"y"_k] + ((v_P[L"dir"_k][V(1)] * v_d) * v_k))}, {L"color"_k, v_cols[(v_k - V(1))]}, {L"stroke"_k, maximum({V(1.5), (v_s * V(0.028))})}, {L"strokeColor"_k, v_sc[L"bg"_k]}, {L"strokeUnder"_k, V(true)}})})});
                    }
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"stencilGap"_v, record({
        {L"name"_k, L"ステンシル字"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args72) mutable -> V {
            V v_rng = args72[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"one"_v, L"one"_v, L"two"_v})})}, {L"at"_k, v_rng.invoke(L"range"_k, {(-V(0.05)), V(0.06)})}, {L"g"_k, v_rng.invoke(L"range"_k, {V(0.034), V(0.048)})}});
        })},
        {L"apply"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V v_it = args73[1];
            V v_P = args73[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_g = ((v_P[L"g"_k] * v_E[L"outCubic"_k]({v_inP({v_env, v_it, V(0.04), V(0.4)})})) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_g < V(0.003))){
                return V{};
            }
            V v_cuts = (V(v_P[L"v"_k] == L"two"_v) ? list({(-V(0.13)), V(0.13)}) : list({v_P[L"at"_k]}));
            V v_vert = V(false);
            V v_parts = list({});
            V v_lo = (-V(0.8));
            V sourceentry74 = v_cuts;
            for(V entry74 : sourceentry74.each()){
                verifyBudget();
                V v_c = entry74;
                v_parts.invoke(L"push"_k, {list({v_lo, (v_c - v_g)})});
                (v_lo = (v_c + v_g));
            }
            v_parts.invoke(L"push"_k, {list({v_lo, V(0.8)})});
            V v_fns = v_parts.invoke(L"map"_k, {formula([&](Arguments args75) mutable -> V {
                V v_pr = args75[0];
                return formula([=](Arguments ) mutable -> V {
                    return (v_vert ? record({{L"clipX"_k, v_pr}}) : record({{L"clipY"_k, v_pr}}));
                });
            })});
            v_it[L"charFns"_k].invoke(L"push"_k, {v_fns[V(0)]});
            v_addPre({v_it, formula([=](Arguments args77) mutable -> V {
                V v_e = args77[0];
                V v_i = args77[1];
                if(v_tracing({v_i})){
                    return V{};
                }
                V v_rest = v_i[L"charFns"_k].invoke(L"filter"_k, {formula([&](Arguments args78) mutable -> V {
                    V v_f = args78[0];
                    return V(v_f != v_fns[V(0)]);
                })});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    for(V v_k = V(1); V(v_k < v_fns[L"length"_k]); (v_k++)){
                        verifyBudget();
                        root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"charFn"_k, root[L"combineChar"_k]({v_rest.invoke(L"concat"_k, {list({v_fns[v_k]})})})}})})});
                    }
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"waterline"_v, record({
        {L"name"_k, L"水位"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args80) mutable -> V {
            V v_rng = args80[0];
            return record({{L"lvl"_k, v_rng.invoke(L"range"_k, {V(0.46), V(0.58)})}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.02), V(0.026)})}});
        })},
        {L"apply"_k, formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V v_it = args81[1];
            V v_P = args81[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it, V(0.5)})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_liq = (v_P[L"c"_k] ? v_accentFor({v_sc, v_col, V(1.3)}) : v_col);
            V v_q = (v_E[L"inOutCubic"_k]({v_inP({v_env, v_it, V(0.05), V(0.8)})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_L = (root[L"lerp"_k]({V(1.02), v_P[L"lvl"_k], v_q}) + ((V(std::sin((((v_env[L"ltb"_k] * V(2.6)) + (v_it[L"mi"_k] | V(0)))).number())) * V(0.022)) * v_q));
            V v_surf = root[L"mix"_k]({v_liq, L"#FFFFFF"_v, (v_isDark({v_liq}) ? V(0.35) : V(0.5))});
            (v_it.at(L"gradient"_k) = list({list({V(0), v_TR}), list({v_clamp({(v_L - V(0.001))}), v_TR}), list({v_clamp({v_L}), v_surf}), list({v_clamp({(v_L + V(0.025))}), v_surf}), list({v_clamp({(v_L + V(0.025))}), v_liq}), list({V(1), v_liq})}));
            (v_it.at(L"strokeColor"_k) = v_col);
            v_sized({v_it, v_env, formula([=](Arguments args82) mutable -> V {
                V v_i = args82[0];
                V v_e = args82[1];
                (v_i.at(L"stroke"_k) = maximum({V(1.3), (v_i[L"size"_k] * v_P[L"k"_k])}));
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    (v_i.at(L"fill"_k) = V(false));
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"karaoke"_v, record({
        {L"name"_k, L"カラオケ"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args83) mutable -> V {
            V v_rng = args83[0];
            return record({{L"sp"_k, v_rng.invoke(L"range"_k, {V(0.7), V(0.85)})}, {L"ol"_k, v_rng.invoke(L"chance"_k, {V(0.55)})}});
        })},
        {L"apply"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V v_it = args84[1];
            V v_P = args84[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_hot = v_accentFor({v_sc, v_col, V(1.8)});
            V v_cut = v_env[L"cut"_k];
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            if(v_P[L"ol"_k]){
                V v_oc = v_best({list({v_sc[L"bg"_k], v_sc[L"ink"_k], L"#111111"_v, L"#FFFFFF"_v}), v_col});
                (v_it.at(L"strokeColor"_k) = v_oc);
                (v_it.at(L"strokeUnder"_k) = V(true));
                v_sized({v_it, v_env, formula([=](Arguments args85) mutable -> V {
                    V v_i = args85[0];
                    (v_i.at(L"stroke"_k) = maximum({V(1.5), (v_i[L"size"_k] * V(0.06))}));
                    return {};
                })});
            }
            v_addPost({v_it, formula([=](Arguments args86) mutable -> V {
                V v_e = args86[0];
                V v_i = args86[1];
                if(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_t0 = (v_cut[L"inDur"_k] * V(0.6));
                V v_T = maximum({V(0.3), (((v_cut[L"dur"_k] - v_cut[L"outDur"_k]) - v_t0) * v_P[L"sp"_k])});
                V v_q = v_E[L"inOutSine"_k]({v_clamp({(((v_e[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_i[L"delay"_k])) - v_t0) / v_T)})});
                if(V(v_q <= V(0))){
                    return V{};
                }
                V v_spans = v_lineSpans({v_i});
                if(V(!v_spans[L"length"_k])){
                    return V{};
                }
                V v_s = v_i[L"size"_k];
                V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]);
                V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                V v_pad = (v_s * V(0.12));
                V v_tot = v_spans.invoke(L"reduce"_k, {formula([&](Arguments args87) mutable -> V {
                    V v_a = args87[0];
                    V v_L = args87[1];
                    return (v_a + (v_L[L"a1"_k] - v_L[L"a0"_k]));
                }), V(0)});
                auto* state_v_rem_1 = pool->make(V{});
                (*state_v_rem_1) = (v_q * v_tot);
                V v_c = v_bare({v_i, record({{L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"rot"_k, V(0)}, {L"skew"_k, V(0)}, {L"color"_k, v_hot}, {L"blur"_k, V(0)}, {L"strokeUnder"_k, v_i[L"strokeUnder"_k]}})});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    V sourceentry89 = v_spans;
                    for(V entry89 : sourceentry89.each()){
                        verifyBudget();
                        V v_L = entry89;
                        if(V((*state_v_rem_1) <= V(0))){
                            break;
                        }
                        V v_len = (v_L[L"a1"_k] - v_L[L"a0"_k]);
                        V v_take = minimum({v_len, (*state_v_rem_1)});
                        ((*state_v_rem_1) -= v_take);
                        V v_a0 = (v_L[L"a0"_k] - v_pad);
                        V v_a1 = ((v_L[L"a0"_k] + v_take) + (V(v_take >= (v_len - V(0.01))) ? v_pad : V(0)));
                        V v_cr = ((v_s * (v_i[L"vertical"_k] ? v_sx : v_sy)) * V(0.72));
                        if(v_i[L"vertical"_k]){
                            v_ctx.invoke(L"rect"_k, {(v_L[L"c"_k] - v_cr), v_a0, (v_cr * V(2)), (v_a1 - v_a0)});
                        }else{
                            v_ctx.invoke(L"rect"_k, {v_a0, (v_L[L"c"_k] - v_cr), (v_a1 - v_a0), (v_cr * V(2))});
                        }
                    }
                    v_ctx.invoke(L"clip"_k);
                    root[L"drawItem"_k]({v_e, v_c});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"sizeWave"_v, record({
        {L"name"_k, L"大小リズム"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args90) mutable -> V {
            V v_rng = args90[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"kanji"_v, L"kanji"_v, L"ramp"_v, L"wave"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.64), V(0.74)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"apply"_k, formula([=](Arguments args91) mutable -> V {
            V v_env = args91[0];
            V v_it = args91[1];
            V v_P = args91[2];
            if(V(!v_alive({v_it, V(0.5)}))){
                return V{};
            }
            V v_lay = root[L"layoutText"_k]({v_it});
            V v_N = v_lay[L"N"_k];
            V v_off = (v_it[L"mi"_k] | V(0));
            if(V(!v_N)){
                return V{};
            }
            V v_chars = v_lay.invoke(L"map"_k, {formula([&](Arguments args92) mutable -> V {
                V v_g = args92[0];
                return v_g[L"ch"_k];
            })}).invoke(L"filter"_k, {formula([&](Arguments args93) mutable -> V {
                V v_c = args93[0];
                return v_c.invoke(L"trim"_k);
            })});
            V v_isK = formula([=](Arguments args94) mutable -> V {
                V v_c = args94[0];
                return ([&](V t)->V{return bool(t) ? t : root[L"isLatin"_k]({v_c});})(([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_c});})(root[L"isKanji"_k]({v_c})));
            });
            V v_v = v_P[L"v"_k];
            if(([&](V t)->V{return bool(t) ? V(!([&](V t)->V{return bool(t) ? v_chars.invoke(L"some"_k, {formula([&](Arguments args95) mutable -> V {
                V v_c = args95[0];
                return V(!v_isK({v_c}));
            })}) : t;})(v_chars.invoke(L"some"_k, {v_isK}))) : t;})(V(v_v == L"kanji"_v))){
                (v_v = L"alt"_v);
            }
            if(([&](V t)->V{return bool(t) ? V(v_chars[L"length"_k] < V(3)) : t;})(([&](V t)->V{return bool(t) ? t : V(v_v == L"wave"_v);})(V(v_v == L"ramp"_v)))){
                (v_v = L"alt"_v);
            }
            V v_S = array(v_N).invoke(L"fill"_k, {V(1)});
            V sourceentry96 = v_lay;
            for(V entry96 : sourceentry96.each()){
                verifyBudget();
                V v_g = entry96;
                V v_u = (V(v_g[L"n"_k] > V(1)) ? (v_g[L"ci"_k] / (v_g[L"n"_k] - V(1))) : V(0.5));
                V v_s = V(1);
                if(V(v_v == L"alt"_v)){
                    (v_s = ((((v_g[L"ci"_k] + v_g[L"li"_k]) + v_off) % V(2)) ? v_P[L"k"_k] : V(1.04)));
                }else{
                    if(V(v_v == L"kanji"_v)){
                        (v_s = (v_isK({v_g[L"ch"_k]}) ? V(1.08) : (v_P[L"k"_k] + V(0.04))));
                    }else{
                        if(V(v_v == L"ramp"_v)){
                            (v_s = root[L"lerp"_k]({V(1.1), v_P[L"k"_k], (v_P[L"rev"_k] ? (V(1) - v_u) : v_u)}));
                        }else{
                            (v_s = (V(0.87) + (V(0.17) * V(std::sin((((v_g[L"ci"_k] * V(1.25)) + v_off)).number())))));
                        }
                    }
                }
                if(root[L"isPunct"_k]({v_g[L"ch"_k]})){
                    (v_s = minimum({v_s, V(0.9)}));
                }
                (v_S.at(v_g[L"i"_k]) = v_s);
            }
            V v_F = array(v_N).invoke(L"fill"_k, {V(0)});
            V v_size0 = v_it[L"size"_k];
            V v_tr = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) * v_size0);
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_byLine = cache();
            V sourceentry97 = v_lay;
            for(V entry97 : sourceentry97.each()){
                verifyBudget();
                V v_g = entry97;
                if(V(!v_byLine.invoke(L"has"_k, {v_g[L"li"_k]}))){
                    v_byLine.invoke(L"set"_k, {v_g[L"li"_k], list({})});
                }
                v_byLine.invoke(L"get"_k, {v_g[L"li"_k]}).invoke(L"push"_k, {v_g});
            }
            V sourceentry98 = v_byLine.invoke(L"values"_k);
            for(V entry98 : sourceentry98.each()){
                verifyBudget();
                V v_gs = entry98;
                V v_ext = formula([=](Arguments args99) mutable -> V {
                    V v_g = args99[0];
                    return (v_vert ? v_g[L"h"_k] : v_g[L"w"_k]);
                });
                V v_pos = formula([=](Arguments args100) mutable -> V {
                    V v_g = args100[0];
                    return (v_vert ? v_g[L"y"_k] : v_g[L"x"_k]);
                });
                V v_tot = (v_gs.invoke(L"reduce"_k, {formula([&](Arguments args101) mutable -> V {
                    V v_a = args101[0];
                    V v_g = args101[1];
                    return (v_a + (v_ext({v_g}) * v_S[v_g[L"i"_k]]));
                }), V(0)}) + (v_tr * (v_gs[L"length"_k] - V(1))));
                V v_old0 = (v_pos({v_gs[V(0)]}) - (v_ext({v_gs[V(0)]}) / V(2)));
                V v_old1 = (v_pos({v_gs[(v_gs[L"length"_k] - V(1))]}) + (v_ext({v_gs[(v_gs[L"length"_k] - V(1))]}) / V(2)));
                V v_p = (V(v_it[L"align"_k] == L"left"_v) ? v_old0 : (([&](V t)->V{return bool(t) ? V(!v_vert) : t;})(V(v_it[L"align"_k] == L"right"_v)) ? (v_old1 - v_tot) : (((v_old0 + v_old1) / V(2)) - (v_tot / V(2)))));
                V sourceentry102 = v_gs;
                for(V entry102 : sourceentry102.each()){
                    verifyBudget();
                    V v_g = entry102;
                    V v_w = (v_ext({v_g}) * v_S[v_g[L"i"_k]]);
                    (v_F.at(v_g[L"i"_k]) = (((v_p + (v_w / V(2))) - v_pos({v_g})) / v_size0));
                    (v_p += (v_w + v_tr));
                }
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args103) mutable -> V {
                V v_gi = args103[0];
                V v_g = args103[1];
                V v_s = v_S[v_gi];
                if(V(!(v_s).present())){
                    return V(nullptr);
                }
                if(v_vert){
                    return record({{L"s"_k, v_s}, {L"dy"_k, ((v_F[v_gi] * v_g[L"w"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))}});
                }
                return record({{L"s"_k, v_s}, {L"dx"_k, ((v_F[v_gi] * v_g[L"h"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]))}, {L"dy"_k, ((((V(1) - v_s) * V(0.4)) * v_g[L"h"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))}});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"rotateAlt"_v, record({
        {L"name"_k, L"揺れ字"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args104) mutable -> V {
            V v_rng = args104[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(9), V(14)})}, {L"v"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"rand"_v})})}});
        })},
        {L"apply"_k, formula([=](Arguments args105) mutable -> V {
            V v_env = args105[0];
            V v_it = args105[1];
            V v_P = args105[2];
            if(V(!v_alive({v_it, V(0.5)}))){
                return V{};
            }
            V v_off = (v_it[L"mi"_k] | V(0));
            V v_s0 = root[L"h"_k]({v_env[L"cut"_k][L"seed"_k], (v_off + V(9)), V(47)});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args106) mutable -> V {
                V v_gi = args106[0];
                V v_g = args106[1];
                if(root[L"isPunct"_k]({v_g[L"ch"_k]})){
                    return V(nullptr);
                }
                V v_sg = (((v_gi + v_off) % V(2)) ? V(1) : (-V(1)));
                V v_r = (V(v_P[L"v"_k] == L"rand"_v) ? ((v_sg * v_P[L"a"_k]) * root[L"rr"_k]({V(0.45), V(1.25), v_s0, v_gi})) : (v_sg * v_P[L"a"_k]));
                return record({{L"rot"_k, v_r}, {L"s"_k, V(0.94)}});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"baselineShift"_v, record({
        {L"name"_k, L"段違い"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args107) mutable -> V {
            V v_rng = args107[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"stairs"_v, L"arc"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.11)})}, {L"dir"_k, (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(1) : (-V(1)))}});
        })},
        {L"apply"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_it = args108[1];
            V v_P = args108[2];
            if(V(!v_alive({v_it, V(0.5)}))){
                return V{};
            }
            V v_off = (v_it[L"mi"_k] | V(0));
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_kk = (string(v_it[L"text"_k]).invoke(L"includes"_k, {L"\n"_v}) ? V(0.7) : V(1));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args109) mutable -> V {
                V v_gi = args109[0];
                V v_g = args109[1];
                V v_u = (V(v_g[L"n"_k] > V(1)) ? (v_g[L"ci"_k] / (v_g[L"n"_k] - V(1))) : V(0.5));
                V v_o;
                if(V(v_P[L"v"_k] == L"stairs"_v)){
                    (v_o = ((((v_u - V(0.5)) * v_P[L"k"_k]) * minimum({V(3.2), (v_g[L"n"_k] * V(0.55))})) * v_P[L"dir"_k]));
                }else{
                    if(V(v_P[L"v"_k] == L"arc"_v)){
                        (v_o = (((V(std::sin(((V(3.141592653589793) * v_u)).number())) - V(0.6)) * v_P[L"k"_k]) * V(2.2)));
                    }else{
                        (v_o = ((((v_g[L"ci"_k] + v_off) % V(2)) ? V(1) : (-V(1))) * v_P[L"k"_k]));
                    }
                }
                return (v_vert ? record({{L"dx"_k, (((v_o * v_kk) * v_g[L"w"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]))}}) : record({{L"dy"_k, ((((-v_o) * v_kk) * v_g[L"h"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))}}));
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"fauxBold"_v, record({
        {L"name"_k, L"極太"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.5)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args110) mutable -> V {
            V v_rng = args110[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.05)})}});
        })},
        {L"apply"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V v_it = args111[1];
            V v_P = args111[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            (v_it.at(L"strokeColor"_k) = v_colOf({v_env, v_it}));
            (v_it.at(L"track"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) + v_P[L"k"_k]));
            v_sized({v_it, v_env, formula([=](Arguments args112) mutable -> V {
                V v_i = args112[0];
                V v_e = args112[1];
                (v_i.at(L"stroke"_k) = (v_inPieces({v_e, v_i}) ? V(0) : maximum({V(1), (v_i[L"size"_k] * v_P[L"k"_k])})));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"circled"_v, record({
        {L"name"_k, L"丸囲み"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args113) mutable -> V {
            V v_rng = args113[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"ring"_v, L"ring"_v, L"disc"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.68), V(0.74)})}});
        })},
        {L"apply"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V v_it = args114[1];
            V v_P = args114[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_disc = V(v_P[L"v"_k] == L"disc"_v);
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_rc = (v_disc ? v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}), formula([=](Arguments args115) mutable -> V {
                V v_c = args115[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.3)) : t;})(V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2)));
            }), v_sc[L"fg"_k]}) : v_markCol({v_sc, v_col}));
            V v_tc = (v_disc ? v_textOn({v_rc, v_col, v_sc}) : v_col);
            V v_qOf = formula([=](Arguments args116) mutable -> V {
                V v_e = args116[0];
                V v_gi = args116[1];
                return (v_E[L"outBack"_k]({v_clamp({(((v_e[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k])) - (v_gi * V(0.04))) / V(0.26))}), V(1.6)}) * (V(1) - v_E[L"inCubic"_k]({v_clamp({((v_e[L"pOut"_k] * V(1.4)) - (v_gi * V(0.03)))})})));
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args117) mutable -> V {
                V v_gi = args117[0];
                V v_g = args117[1];
                return (root[L"isPunct"_k]({v_g[L"ch"_k]}) ? V(nullptr) : (([&](V t)->V{return bool(t) ? V(v_qOf({v_env, v_gi}) > V(0.55)) : t;})(([&](V t)->V{return bool(t) ? V(v_tc != v_col) : t;})(v_disc)) ? record({{L"s"_k, v_P[L"k"_k]}, {L"color"_k, v_tc}}) : record({{L"s"_k, v_P[L"k"_k]}})));
            })});
            v_addPre({v_it, formula([=](Arguments args118) mutable -> V {
                V v_e = args118[0];
                V v_i = args118[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_s = v_i[L"size"_k];
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_m = minimum({([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])});
                    V sourceentry120 = v_glyphList({v_i});
                    for(V entry120 : sourceentry120.each()){
                        verifyBudget();
                        V v_G = entry120;
                        if(root[L"isPunct"_k]({v_G[L"g"_k][L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_qOf({v_e, v_G[L"g"_k][L"i"_k]});
                        if(V(v_q <= V(0.01))){
                            continue;
                        }
                        V v_r = ((((v_s * V(0.49)) * v_m) * (v_G[L"s"_k] / v_P[L"k"_k])) * v_q);
                        if(v_disc){
                            v_e.invoke(L"circle"_k, {v_G[L"x"_k], v_G[L"y"_k], v_r, v_rc, V(nullptr), V(0), (v_a * v_G[L"a"_k]), V(true)});
                        }else{
                            v_e.invoke(L"circle"_k, {v_G[L"x"_k], v_G[L"y"_k], (v_r * V(0.97)), V(nullptr), v_rc, maximum({V(1.5), (v_s * V(0.045))}), (v_a * v_G[L"a"_k]), V(true)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    V v_QUOTED = cache();
    v_reg({L"treat"_v, L"bracketsQuote"_v, record({
        {L"name"_k, L"かぎ括弧"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args121) mutable -> V {
            V v_rng = args121[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"single"_v, L"single"_v, L"double"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.065)})}});
        })},
        {L"apply"_k, formula([=](Arguments args122) mutable -> V {
            V v_env = args122[0];
            V v_it = args122[1];
            V v_P = args122[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_norm = formula([=](Arguments args123) mutable -> V {
                V v_t = args123[0];
                return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"[\\s\\u3000]", L"g"), L""_v});
            });
            V v_whole = v_norm({v_env[L"cut"_k][L"text"_k]});
            V v_mine = v_norm({v_it[L"text"_k]});
            if(([&](V t)->V{return bool(t) ? t : V(!v_whole);})(V(!v_mine))){
                return V{};
            }
            V v_open = v_whole.invoke(L"startsWith"_k, {v_mine});
            V v_close = v_whole.invoke(L"endsWith"_k, {v_mine});
            if(([&](V t)->V{return bool(t) ? V(!v_close) : t;})(V(!v_open))){
                return V{};
            }
            if(V(v_mine == v_whole)){
                v_QUOTED.invoke(L"set"_k, {v_env, V(true)});
            }else{
                if(V(flatten({v_mine})[L"length"_k] == V(1))){
                    V v_n = flatten({v_whole})[L"length"_k];
                    V v_mi = v_it[L"mi"_k];
                    if(([&](V t)->V{return bool(t) ? t : V(v_mi != round(v_mi));})(([&](V t)->V{return bool(t) ? t : V(!(v_mi).present());})(v_QUOTED.invoke(L"get"_k, {v_env})))){
                        return V{};
                    }
                    (v_open = ([&](V t)->V{return bool(t) ? V(v_mi == V(0)) : t;})(v_open));
                    (v_close = ([&](V t)->V{return bool(t) ? V(v_mi == (v_n - V(1))) : t;})(v_close));
                    if(([&](V t)->V{return bool(t) ? V(!v_close) : t;})(V(!v_open))){
                        return V{};
                    }
                }
            }
            V v_sc = v_env[L"sc"_k];
            V v_lc = v_markCol({v_sc, v_colOf({v_env, v_it})});
            V v_m = root[L"measure"_k]({v_it});
            V v_along = (v_it[L"vertical"_k] ? v_m[L"h"_k] : v_m[L"w"_k]);
            V v_room = (v_it[L"size"_k] * V(1.1));
            V v_cap = ((v_it[L"vertical"_k] ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.92));
            if(([&](V t)->V{return bool(t) ? V(v_along < (v_cap * V(1.05))) : t;})(V((v_along + v_room) > v_cap))){
                (v_it.at(L"size"_k) *= maximum({V(0.72), (v_cap / (v_along + v_room))}));
            }
            v_addPost({v_it, formula([=](Arguments args124) mutable -> V {
                V v_e = args124[0];
                V v_i = args124[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_spans = v_lineSpans({v_i});
                    if(V(!v_spans[L"length"_k])){
                        return V{};
                    }
                    V v_s = (v_i[L"size"_k] * minimum({([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])}));
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_q = (v_E[L"outCubic"_k]({v_inP({v_e, v_i, (v_e[L"cut"_k][L"inDur"_k] * V(0.45)), V(0.35)})}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                    if(V(v_q <= V(0.01))){
                        return V{};
                    }
                    V v_L0 = v_spans[V(0)];
                    V v_L1 = v_spans[(v_spans[L"length"_k] - V(1))];
                    V v_lw = maximum({V(1.5), (v_s * v_P[L"k"_k])});
                    V v_g = (v_s * V(0.3));
                    V v_arm = (v_s * V(0.36));
                    V v_leg = (v_s * V(0.74));
                    V v_draw = formula([=](Arguments args126) mutable -> V {
                        V v_pts = args126[0];
                        return v_e.invoke(L"polyPartial"_k, {v_pts, v_q, v_lc, v_lw, v_a, V(false)});
                    });
                    V v_one = formula([=](Arguments args127) mutable -> V {
                        V v_d = args127[0];
                        if(V(!v_i[L"vertical"_k])){
                            V v_xL = ((v_L0[L"a0"_k] - v_g) - v_d);
                            V v_yT = ((v_L0[L"c"_k] - (v_s * V(0.52))) - v_d);
                            V v_xR = ((v_L1[L"a1"_k] + v_g) + v_d);
                            V v_yB = ((v_L1[L"c"_k] + (v_s * V(0.52))) + v_d);
                            if(v_open){
                                v_draw({list({list({(v_xL + v_arm), v_yT}), list({v_xL, v_yT}), list({v_xL, (v_yT + v_leg)})})});
                            }
                            if(v_close){
                                v_draw({list({list({(v_xR - v_arm), v_yB}), list({v_xR, v_yB}), list({v_xR, (v_yB - v_leg)})})});
                            }
                        }else{
                            V v_xR = ((v_L0[L"c"_k] + (v_s * V(0.52))) + v_d);
                            V v_yT = ((v_L0[L"a0"_k] - v_g) - v_d);
                            V v_xL = ((v_L1[L"c"_k] - (v_s * V(0.52))) - v_d);
                            V v_yB = ((v_L1[L"a1"_k] + v_g) + v_d);
                            if(v_open){
                                v_draw({list({list({v_xR, (v_yT + v_arm)}), list({v_xR, v_yT}), list({(v_xR - v_leg), v_yT})})});
                            }
                            if(v_close){
                                v_draw({list({list({v_xL, (v_yB - v_arm)}), list({v_xL, v_yB}), list({(v_xL + v_leg), v_yB})})});
                            }
                        }
                        return {};
                    });
                    v_one({V(0)});
                    if(V(v_P[L"v"_k] == L"double"_v)){
                        v_one({((-v_lw) * V(2.2))});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"reflection"_v, record({
        {L"name"_k, L"映り込み"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args128) mutable -> V {
            V v_rng = args128[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.6), V(0.78)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.34), V(0.46)})}, {L"gap"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.09)})}});
        })},
        {L"apply"_k, formula([=](Arguments args129) mutable -> V {
            V v_env = args129[0];
            V v_it = args129[1];
            V v_P = args129[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_col = v_colOf({v_env, v_it});
            v_addPre({v_it, formula([=](Arguments args130) mutable -> V {
                V v_e = args130[0];
                V v_i = args130[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_m = root[L"measure"_k]({v_i});
                V v_s = v_i[L"size"_k];
                V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                V v_k = v_P[L"k"_k];
                V v_yb = (([&](V t)->V{return bool(t) ? V(v_i[L"align"_k] == L"left"_v) : t;})(v_i[L"vertical"_k]) ? v_m[L"h"_k] : (v_m[L"h"_k] / V(2)));
                V v_gap = ((v_s * v_sy) * v_P[L"gap"_k]);
                V v_cf = v_i[L"charFn"_k];
                V v_c = v_bare({v_i, record({{L"x"_k, V(0)}, {L"y"_k, ((v_yb + v_gap) + (v_yb * v_k))}, {L"rot"_k, V(0)}, {L"skew"_k, V(0)}, {L"sy"_k, ((-v_sy) * v_k)}, {L"blur"_k, V(0)}, {L"gradient"_k, list({list({V(0), v_TR}), list({V(0.42), root[L"rgba"_k]({v_col, V(0.12)})}), list({V(1), root[L"rgba"_k]({v_col, V(1)})})})}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_P[L"a"_k])}, {L"charFn"_k, (v_cf ? formula([=](Arguments args131) mutable -> V {
                    V v_gi = args131[0];
                    V v_g = args131[1];
                    V v_n = args131[2];
                    V v_r = v_cf({v_gi, v_g, v_n});
                    return (v_r ? assign({record(), v_r, record({{L"dy"_k, ((-([&](V t)->V{return bool(t) ? t : V(0);})(v_r[L"dy"_k])) * v_k)}, {L"rot"_k, (-([&](V t)->V{return bool(t) ? t : V(0);})(v_r[L"rot"_k]))}, {L"color"_k, V(nullptr)}})}) : v_r);
                }) : V(nullptr))}})});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {((-v_e[L"W"_k]) * V(3)), (v_yb + (v_gap * V(0.5))), (v_e[L"W"_k] * V(6)), ((v_gap * V(0.5)) + (((v_s * v_sy) * v_k) * V(1.05)))});
                    v_ctx.invoke(L"clip"_k);
                    root[L"drawItem"_k]({v_e, v_c});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"inline"_v, record({
        {L"name"_k, L"インライン"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args133) mutable -> V {
            V v_rng = args133[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.017), V(0.022)})}, {L"b"_k, v_rng.invoke(L"range"_k, {V(0.016), V(0.021)})}, {L"c"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"apply"_k, formula([=](Arguments args134) mutable -> V {
            V v_env = args134[0];
            V v_it = args134[1];
            V v_P = args134[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_line = (v_P[L"c"_k] ? v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), formula([=](Arguments args135) mutable -> V {
                V v_c = args135[0];
                return V(v_ctr({v_c, v_col}) >= V(2));
            }), v_sc[L"bg"_k]}) : v_sc[L"bg"_k]);
            v_addPost({v_it, formula([=](Arguments args136) mutable -> V {
                V v_e = args136[0];
                V v_i = args136[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_s = v_i[L"size"_k];
                V v_cut = v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, ((v_s * (v_P[L"a"_k] + v_P[L"b"_k])) * V(2))}, {L"strokeColor"_k, v_line}})});
                V v_rim = v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, ((v_s * v_P[L"a"_k]) * V(2))}, {L"strokeColor"_k, v_col}})});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    root[L"drawItem"_k]({v_e, v_cut});
                    root[L"drawItem"_k]({v_e, v_rim});
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"sticker"_v, record({
        {L"name"_k, L"シール縁"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args138) mutable -> V {
            V v_rng = args138[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.13), V(0.17)})}, {L"rot"_k, ([&]()->V{V before27872=v_rng.invoke(L"range"_k, {V(2), V(4)});return before27872 * (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(1) : (-V(1)));}())}, {L"sh"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.05)})}});
        })},
        {L"apply"_k, formula([=](Arguments args139) mutable -> V {
            V v_env = args139[0];
            V v_it = args139[1];
            V v_P = args139[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_paper = v_firstOK({list({v_sc[L"ink"_k], v_sc[L"fg"_k], v_sc[L"sub"_k]}), formula([=](Arguments args140) mutable -> V {
                V v_c = args140[0];
                return V(root[L"lum"_k]({v_c}) > V(0.78));
            }), L"#FFFFFF"_v});
            V v_key = (V(v_ctr({v_col, v_paper}) < V(2.5)) ? v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostB"_k], v_sc[L"ghostA"_k]}), formula([=](Arguments args141) mutable -> V {
                V v_c = args141[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.8)) : t;})(V(v_ctr({v_c, v_paper}) >= V(2.2)));
            }), L"#111111"_v}) : V(nullptr));
            V v_edge = root[L"mix"_k]({v_paper, L"#000000"_v, V(0.16)});
            if(([&](V t)->V{return bool(t) ? t : V(v_glyphN({v_it[L"text"_k]}) <= V(4));})(V(!v_it[L"vertical"_k]))){
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + (v_P[L"rot"_k] * (((v_it[L"mi"_k] | V(0)) % V(2)) ? (-V(0.7)) : V(1)))));
            }
            v_addPre({v_it, formula([=](Arguments args142) mutable -> V {
                V v_e = args142[0];
                V v_i = args142[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_s = v_i[L"size"_k];
                V v_rim = v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, (v_s * (v_P[L"k"_k] + V(0.016)))}, {L"strokeColor"_k, v_edge}, {L"shadow"_k, record({{L"color"_k, (L"rgba(0,0,0,"_v + string((v_dk ? V(0.6) : V(0.32))) + L")"_v)}, {L"blur"_k, (v_s * V(0.05))}, {L"dx"_k, (v_s * V(0.015))}, {L"dy"_k, (v_s * v_P[L"sh"_k])}})}})});
                V v_pap = v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, (v_s * v_P[L"k"_k])}, {L"strokeColor"_k, v_paper}})});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    root[L"drawItem"_k]({v_e, v_rim});
                    root[L"drawItem"_k]({v_e, v_pap});
                    if(v_key){
                        root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"fill"_k, V(false)}, {L"stroke"_k, (v_s * V(0.07))}, {L"strokeColor"_k, v_key}})})});
                    }
                    return {};
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"gradientSweep"_v, record({
        {L"name"_k, L"光沢スイープ"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args144) mutable -> V {
            V v_rng = args144[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"glint"_v, L"glint"_v, L"tide"_v})})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(1.5), V(2.3)})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(1)})}});
        })},
        {L"apply"_k, formula([=](Arguments args145) mutable -> V {
            V v_env = args145[0];
            V v_it = args145[1];
            V v_P = args145[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_t = ((v_env[L"ltb"_k] / v_P[L"per"_k]) + v_P[L"ph"_k]);
            if(V(v_P[L"v"_k] == L"tide"_v)){
                V v_c2 = v_accentFor({v_sc, v_col, V(1.5)});
                V v_u = (V(0.52) + (V(0.3) * V(std::sin(((v_t * v_TAU)).number()))));
                V v_line = root[L"mix"_k]({v_c2, L"#FFFFFF"_v, V(0.45)});
                (v_it.at(L"gradient"_k) = list({list({V(0), v_col}), list({(v_u - V(0.02)), v_col}), list({(v_u - V(0.02)), v_line}), list({(v_u + V(0.01)), v_line}), list({(v_u + V(0.01)), v_c2}), list({V(1), v_c2})}));
                return V{};
            }
            V v_hl = (V(root[L"lum"_k]({v_col}) > V(0.6)) ? v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}), formula([=](Arguments args146) mutable -> V {
                V v_c = args146[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.3)) : t;})(V(root[L"lum"_k]({v_c}) > V(0.3)));
            }), root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.45)})}) : root[L"mix"_k]({v_col, L"#FFFFFF"_v, V(0.72)}));
            V v_u = (((v_t % V(1)) * V(1.7)) - V(0.35));
            V v_w = V(0.13);
            (v_it.at(L"gradient"_k) = list({list({V(0), v_col}), list({v_clamp({(v_u - v_w)}), v_col}), list({v_clamp({v_u}), v_hl}), list({v_clamp({(v_u + (v_w * V(0.35)))}), v_hl}), list({v_clamp({(v_u + (v_w * V(1.2)))}), v_col}), list({V(1), v_col})}));
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"kerningWide"_v, record({
        {L"name"_k, L"字間広め"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args147) mutable -> V {
            V v_rng = args147[0];
            return record({{L"t"_k, v_rng.invoke(L"range"_k, {V(0.32), V(0.55)})}, {L"grow"_k, v_rng.invoke(L"range"_k, {V(1.04), V(1.14)})}});
        })},
        {L"apply"_k, formula([=](Arguments args148) mutable -> V {
            V v_env = args148[0];
            V v_it = args148[1];
            V v_P = args148[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_glyphN({v_it[L"text"_k]}) < V(2));})(V(!v_it[L"text"_k]))){
                return V{};
            }
            V v_m0 = root[L"measure"_k]({v_it});
            V v_a0 = (v_it[L"vertical"_k] ? v_m0[L"h"_k] : v_m0[L"w"_k]);
            (v_it.at(L"track"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) + (v_it[L"vertical"_k] ? (v_P[L"t"_k] * V(0.7)) : v_P[L"t"_k])));
            V v_m1 = root[L"measure"_k]({v_it});
            V v_a1 = (v_it[L"vertical"_k] ? v_m1[L"h"_k] : v_m1[L"w"_k]);
            V v_cap = ((v_it[L"vertical"_k] ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.9));
            V v_k = minimum({V(1), ((v_a0 * v_P[L"grow"_k]) / maximum({V(1), v_a1}))});
            if(([&](V t)->V{return bool(t) ? V(v_a0 <= v_cap) : t;})(V((v_a1 * v_k) > v_cap))){
                (v_k = minimum({v_k, (v_cap / v_a1)}));
            }
            (v_it.at(L"size"_k) *= maximum({V(0.55), v_k}));
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"monoGrid"_v, record({
        {L"name"_k, L"原稿用紙風"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args149) mutable -> V {
            V v_rng = args149[0];
            return record({{L"pitch"_k, v_rng.invoke(L"range"_k, {V(1.18), V(1.26)})}, {L"c"_k, (v_rng.invoke(L"chance"_k, {V(0.65)}) ? V(1) : V(0))}});
        })},
        {L"apply"_k, formula([=](Arguments args150) mutable -> V {
            V v_env = args150[0];
            V v_it = args150[1];
            V v_P = args150[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_lc = (v_P[L"c"_k] ? v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), formula([=](Arguments args151) mutable -> V {
                V v_c = args151[0];
                return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.5));
            }), v_sc[L"sub"_k]}) : v_sc[L"sub"_k]);
            V v_lines = string(v_it[L"text"_k]).invoke(L"split"_k, {L"\n"_v});
            V v_nMax = maximum(flatten({list({V(1)}), v_lines.invoke(L"map"_k, {formula([&](Arguments args152) mutable -> V {
                V v_l = args152[0];
                return flatten({v_l})[L"length"_k];
            })})}).items());
            V v_m0 = root[L"measure"_k]({v_it});
            V v_along0 = (v_vert ? v_m0[L"h"_k] : v_m0[L"w"_k]);
            V v_along1 = (((v_nMax * v_P[L"pitch"_k]) * v_it[L"size"_k]) * (v_vert ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])));
            if(V(v_along1 > (v_along0 * V(1.06)))){
                (v_it.at(L"size"_k) *= ((v_along0 * V(1.06)) / v_along1));
            }
            (v_it.at(L"lead"_k) = maximum({([&](V t)->V{return bool(t) ? t : V(1.3);})(v_it[L"lead"_k]), (v_P[L"pitch"_k] + V(0.16))}));
            V v_tgt = formula([=](Arguments args153) mutable -> V {
                V v_g = args153[0];
                V v_sz = args153[1];
                V v_p = (v_P[L"pitch"_k] * v_sz);
                if(V(v_it[L"align"_k] == L"left"_v)){
                    return ((v_g[L"ci"_k] + V(0.5)) * v_p);
                }
                if(([&](V t)->V{return bool(t) ? V(!v_vert) : t;})(V(v_it[L"align"_k] == L"right"_v))){
                    return ((-((v_g[L"n"_k] - v_g[L"ci"_k]) - V(0.5))) * v_p);
                }
                return ((v_g[L"ci"_k] - ((v_g[L"n"_k] - V(1)) / V(2))) * v_p);
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args154) mutable -> V {
                V v_gi = args154[0];
                V v_g = args154[1];
                return (v_vert ? record({{L"dy"_k, ((v_tgt({v_g, v_g[L"w"_k]}) - v_g[L"y"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))}, {L"s"_k, V(0.86)}}) : record({{L"dx"_k, ((v_tgt({v_g, v_g[L"h"_k]}) - v_g[L"x"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]))}, {L"s"_k, V(0.86)}}));
            })});
            if(([&](V t)->V{return bool(t) ? t : v_onPlate({v_sc, v_col});})(V(v_glyphN({v_it[L"text"_k]}) < V(2)))){
                return V{};
            }
            V v_tint = root[L"mix"_k]({v_sc[L"bg"_k], v_lc, (v_isDark({v_sc[L"bg"_k]}) ? V(0.1) : V(0.08))});
            v_addPre({v_it, formula([=](Arguments args155) mutable -> V {
                V v_e = args155[0];
                V v_i = args155[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_q = (v_E[L"outCubic"_k]({v_inP({v_e, v_i, V(0), V(0.45)})}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                    if(V(v_q <= V(0.01))){
                        return V{};
                    }
                    V v_lay = root[L"layoutText"_k]({v_i});
                    V v_s = v_i[L"size"_k];
                    V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]);
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                    V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_q);
                    V v_ctx = v_e[L"ctx"_k];
                    V v_main = V(v_e[L"pass"_k] == L"main"_v);
                    V v_cell = (v_P[L"pitch"_k] * v_s);
                    V v_lw = maximum({V(1), (v_s * V(0.013))});
                    V v_gut = (v_cell * V(0.24));
                    V v_rows = cache();
                    V sourceentry157 = v_lay;
                    for(V entry157 : sourceentry157.each()){
                        verifyBudget();
                        V v_g = entry157;
                        if(V(!v_rows.invoke(L"has"_k, {v_g[L"li"_k]}))){
                            v_rows.invoke(L"set"_k, {v_g[L"li"_k], v_g});
                        }
                    }
                    V v_R = formula([=](Arguments args158) mutable -> V {
                        V v_u0 = args158[0];
                        V v_u1 = args158[1];
                        V v_v0 = args158[2];
                        V v_v1 = args158[3];
                        return (v_vert ? list({(v_v0 * v_sx), (v_u0 * v_sy), ((v_v1 - v_v0) * v_sx), ((v_u1 - v_u0) * v_sy)}) : list({(v_u0 * v_sx), (v_v0 * v_sy), ((v_u1 - v_u0) * v_sx), ((v_v1 - v_v0) * v_sy)}));
                    });
                    V v_L = formula([=](Arguments args159) mutable -> V {
                        V v_u0 = args159[0];
                        V v_u1 = args159[1];
                        V v_v = args159[2];
                        return (v_vert ? list({list({(v_v * v_sx), (v_u0 * v_sy)}), list({(v_v * v_sx), (v_u1 * v_sy)})}) : list({list({(v_u0 * v_sx), (v_v * v_sy)}), list({(v_u1 * v_sx), (v_v * v_sy)})}));
                    });
                    V sourceentry160 = v_rows.invoke(L"values"_k);
                    for(V entry160 : sourceentry160.each()){
                        verifyBudget();
                        V v_g = entry160;
                        V v_n = v_g[L"n"_k];
                        if(V(!v_n)){
                            continue;
                        }
                        V v_c0 = (v_tgt({record({{L"ci"_k, V(0)}, {L"n"_k, v_n}}), v_s}) - (v_cell / V(2)));
                        V v_len = ((v_n * v_cell) * v_q);
                        V v_cross = (v_vert ? v_g[L"x"_k] : v_g[L"y"_k]);
                        V v_v0 = (v_cross - (v_cell / V(2)));
                        V v_v1 = (v_cross + (v_cell / V(2)));
                        if(v_main){
                            V v_r = v_R({v_c0, (v_c0 + v_len), v_v0, v_v1});
                            (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.9)));
                            (v_ctx.at(L"fillStyle"_k) = v_tint);
                            v_ctx.invoke(L"fillRect"_k, {v_r[V(0)], v_r[V(1)], v_r[V(2)], v_r[V(3)]});
                            (v_ctx.at(L"globalAlpha"_k) = V(1));
                        }
                        v_e.invoke(L"line"_k, {v_L({v_c0, (v_c0 + v_len), v_v0}), v_lc, v_lw, (v_a * V(0.85)), V(false)});
                        v_e.invoke(L"line"_k, {v_L({v_c0, (v_c0 + v_len), v_v1}), v_lc, v_lw, (v_a * V(0.85)), V(false)});
                        v_e.invoke(L"line"_k, {v_L({(v_c0 - (v_cell * V(0.1))), ((v_c0 + v_len) + (v_cell * V(0.1))), (v_vert ? (v_v1 + v_gut) : (v_v0 - v_gut))}), v_lc, v_lw, (v_a * V(0.55)), V(false)});
                        for(V v_k = V(0); V(v_k <= v_n); (v_k++)){
                            verifyBudget();
                            V v_p = (v_c0 + (v_k * v_cell));
                            if(V((v_p - v_c0) > (v_len + V(0.5)))){
                                break;
                            }
                            v_e.invoke(L"line"_k, {(v_vert ? list({list({(v_v0 * v_sx), (v_p * v_sy)}), list({(v_v1 * v_sx), (v_p * v_sy)})}) : list({list({(v_p * v_sx), (v_v0 * v_sy)}), list({(v_p * v_sx), (v_v1 * v_sy)})})), v_lc, v_lw, (v_a * V(0.85)), V(false)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"outlineOffset"_v, record({
        {L"name"_k, L"版ズレ袋文字"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args161) mutable -> V {
            V v_rng = args161[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.055), V(0.08)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), V(0.35)}), list({V(0.4), V(1)})})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.022), V(0.03)})}});
        })},
        {L"apply"_k, formula([=](Arguments args162) mutable -> V {
            V v_env = args162[0];
            V v_it = args162[1];
            V v_P = args162[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_fc = v_accentFor({v_sc, v_col, V(1.4)});
            (v_it.at(L"fill"_k) = V(false));
            (v_it.at(L"strokeColor"_k) = v_col);
            v_sized({v_it, v_env, formula([=](Arguments args163) mutable -> V {
                V v_i = args163[0];
                (v_i.at(L"stroke"_k) = maximum({V(1.4), (v_i[L"size"_k] * v_P[L"k"_k])}));
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args164) mutable -> V {
                V v_e = args164[0];
                V v_i = args164[1];
                if(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_d = (v_i[L"size"_k] * v_P[L"d"_k]);
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"fill"_k, V(true)}, {L"stroke"_k, V(0)}, {L"color"_k, v_fc}, {L"x"_k, (v_i[L"x"_k] + (v_P[L"dir"_k][V(0)] * v_d))}, {L"y"_k, (v_i[L"y"_k] + (v_P[L"dir"_k][V(1)] * v_d))}})})});
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"toneShadow"_v, record({
        {L"name"_k, L"トーン影"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args166) mutable -> V {
            V v_rng = args166[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"dots"_v, L"dots"_v, L"hatch"_v, L"stripes"_v})})}, {L"d"_k, v_rng.invoke(L"range"_k, {V(0.09), V(0.12)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), V(0.6)})})})}});
        })},
        {L"apply"_k, formula([=](Arguments args167) mutable -> V {
            V v_env = args167[0];
            V v_it = args167[1];
            V v_P = args167[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_tc = v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k], v_sc[L"ink"_k]}), formula([=](Arguments args168) mutable -> V {
                V v_c = args168[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.3)) : t;})(V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2.2)));
            }), v_markCol({v_sc, v_col})});
            v_addPre({v_it, formula([=](Arguments args169) mutable -> V {
                V v_e = args169[0];
                V v_i = args169[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_tracing({v_i});})(V(v_e[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_d = (v_i[L"size"_k] * v_P[L"d"_k]);
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + (v_P[L"dir"_k][V(0)] * v_d))}, {L"y"_k, (v_i[L"y"_k] + (v_P[L"dir"_k][V(1)] * v_d))}, {L"color"_k, v_tc}, {L"stroke"_k, V(0)}, {L"pattern"_k, v_P[L"v"_k]}, {L"patternColor"_k, v_tc}, {L"patternBg"_k, V(nullptr)}})})});
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"fadeChars"_v, record({
        {L"name"_k, L"余韻"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.5)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args171) mutable -> V {
            V v_rng = args171[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"tail"_v, L"tail"_v, L"both"_v, L"head"_v})})}, {L"lo"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.4)})}});
        })},
        {L"apply"_k, formula([=](Arguments args172) mutable -> V {
            V v_env = args172[0];
            V v_it = args172[1];
            V v_P = args172[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args173) mutable -> V {
                V v_gi = args173[0];
                V v_g = args173[1];
                if(V(v_g[L"n"_k] < V(3))){
                    return V(nullptr);
                }
                V v_u = (v_g[L"ci"_k] / (v_g[L"n"_k] - V(1)));
                V v_f = (V(v_P[L"v"_k] == L"both"_v) ? V(std::pow(((V(std::abs(((v_u - V(0.5))).number())) * V(2))).number(), (V(1.4)).number())) : (V(v_P[L"v"_k] == L"head"_v) ? v_E[L"inQuad"_k]({(V(1) - v_u)}) : v_E[L"inQuad"_k]({v_u})));
                return record({{L"a"_k, (V(1) - ((V(1) - v_P[L"lo"_k]) * v_f))}});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"cutShift"_v, record({
        {L"name"_k, L"断ち切り"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args174) mutable -> V {
            V v_rng = args174[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {(-V(0.08)), V(0.06)})}, {L"d"_k, ([&]()->V{V before36792=v_rng.invoke(L"range"_k, {V(0.11), V(0.16)});return before36792 * (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(1) : (-V(1)));}())}, {L"line"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"apply"_k, formula([=](Arguments args175) mutable -> V {
            V v_env = args175[0];
            V v_it = args175[1];
            V v_P = args175[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_lc = v_accentFor({v_sc, v_colOf({v_env, v_it}), V(1.6)});
            V v_topFn = formula([=](Arguments ) mutable -> V {
                return (v_vert ? record({{L"clipX"_k, list({(-V(0.75)), v_P[L"at"_k]})}}) : record({{L"clipY"_k, list({(-V(0.75)), v_P[L"at"_k]})}}));
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {v_topFn});
            V v_amt = formula([=](Arguments args177) mutable -> V {
                V v_e = args177[0];
                return (v_E[L"outBack"_k]({v_inP({v_e, v_it, (v_e[L"cut"_k][L"inDur"_k] * V(0.55)), V(0.3)}), V(2.2)}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
            });
            v_addPre({v_it, formula([=](Arguments args178) mutable -> V {
                V v_e = args178[0];
                V v_i = args178[1];
                if(v_tracing({v_i})){
                    return V{};
                }
                V v_q = v_amt({v_e});
                V v_s = v_i[L"size"_k];
                V v_d = ((v_s * v_P[L"d"_k]) * v_q);
                V v_botFn = formula([=](Arguments args179) mutable -> V {
                    V v_gi = args179[0];
                    V v_g = args179[1];
                    return (v_vert ? record({{L"clipX"_k, list({v_P[L"at"_k], V(0.75)})}, {L"dy"_k, v_d}}) : record({{L"clipY"_k, list({v_P[L"at"_k], V(0.75)})}, {L"dx"_k, v_d}}));
                });
                V v_c = v_bare({v_i, record({{L"charFn"_k, root[L"combineChar"_k]({v_i[L"charFns"_k].invoke(L"filter"_k, {formula([&](Arguments args180) mutable -> V {
                    V v_f = args180[0];
                    return V(v_f != v_topFn);
                })}).invoke(L"concat"_k, {list({v_botFn})})})}})});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_c});
                }), V(false)});
                if(([&](V t)->V{return bool(t) ? V(v_q > V(0.02)) : t;})(([&](V t)->V{return bool(t) ? V(v_e[L"pass"_k] == L"main"_v) : t;})(v_P[L"line"_k]))){
                    v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                        V v_lw = maximum({V(1.2), (v_s * V(0.012))});
                        V v_ex = ((v_s * V(0.35)) * v_q);
                        V sourceentry183 = v_lineSpans({v_i});
                        for(V entry183 : sourceentry183.each()){
                            verifyBudget();
                            V v_L = entry183;
                            V v_cp = (v_L[L"c"_k] + ((v_P[L"at"_k] * v_s) * (v_vert ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]))));
                            if(v_vert){
                                v_e.invoke(L"line"_k, {list({list({v_cp, (v_L[L"a0"_k] - v_ex)}), list({v_cp, ((v_L[L"a1"_k] + v_ex) + v_d)})}), v_lc, v_lw, (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * minimum({V(1), v_q})), V(false)});
                            }else{
                                v_e.invoke(L"line"_k, {list({list({(v_L[L"a0"_k] - v_ex), v_cp}), list({((v_L[L"a1"_k] + v_ex) + v_d), v_cp})}), v_lc, v_lw, (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * minimum({V(1), v_q})), V(false)});
                            }
                        }
                        return {};
                    })});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"focusPull"_v, record({
        {L"name"_k, L"ぼかし送り"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args184) mutable -> V {
            V v_rng = args184[0];
            return record({{L"b"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.05)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"apply"_k, formula([=](Arguments args185) mutable -> V {
            V v_env = args185[0];
            V v_it = args185[1];
            V v_P = args185[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_cut = v_env[L"cut"_k];
            V v_lay = root[L"layoutText"_k]({v_it});
            V v_N = v_lay[L"N"_k];
            V v_whole = v_glyphN({v_cut[L"text"_k]});
            V v_mi = v_it[L"mi"_k];
            V v_pos;
            if(V(v_N >= V(3))){
                (v_pos = formula([=](Arguments args186) mutable -> V {
                    V v_gi = args186[0];
                    return (v_gi / (v_N - V(1)));
                }));
            }else{
                if(([&](V t)->V{return bool(t) ? V(v_mi < v_whole) : t;})(([&](V t)->V{return bool(t) ? V(v_mi == round(v_mi)) : t;})(([&](V t)->V{return bool(t) ? V((v_mi).present()) : t;})(V(v_whole >= V(3)))))){
                    (v_pos = formula([=](Arguments ) mutable -> V {
                        return (v_mi / (v_whole - V(1)));
                    }));
                }else{
                    return V{};
                }
            }
            V v_f0 = v_clamp({((v_env[L"lt"_k] - (v_cut[L"inDur"_k] * V(0.4))) / maximum({V(0.4), ((v_cut[L"dur"_k] - v_cut[L"outDur"_k]) - (v_cut[L"inDur"_k] * V(0.4)))}))});
            V v_f = root[L"lerp"_k]({(-V(0.15)), V(1.15), (v_P[L"rev"_k] ? (V(1) - v_f0) : v_f0)});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args188) mutable -> V {
                V v_gi = args188[0];
                V v_g = args188[1];
                V v_d = v_clamp({((V(std::abs(((v_pos({v_gi}) - v_f)).number())) * V(2.4)) - V(0.2))});
                if(V(v_d <= V(0.02))){
                    return V(nullptr);
                }
                return record({{L"blur"_k, ((minimum({v_g[L"w"_k], v_g[L"h"_k]}) * v_P[L"b"_k]) * v_d)}, {L"a"_k, (V(1) - (V(0.35) * v_d))}});
            })});
            return {};
        })}
    })});
    V v_SPOT = cache();
    v_reg({L"treat"_v, L"spotChar"_v, record({
        {L"name"_k, L"一字マーク"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args189) mutable -> V {
            V v_rng = args189[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"disc"_v, L"disc"_v, L"square"_v, L"diamond"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(1.06), V(1.14)})}, {L"r"_k, v_rng.invoke(L"range"_k, {V(0), V(1)})}});
        })},
        {L"apply"_k, formula([=](Arguments args190) mutable -> V {
            V v_env = args190[0];
            V v_it = args190[1];
            V v_P = args190[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            if(v_SPOT.invoke(L"get"_k, {v_env})){
                return V{};
            }
            V v_lay = root[L"layoutText"_k]({v_it});
            V v_gs = v_lay.invoke(L"filter"_k, {formula([&](Arguments args191) mutable -> V {
                V v_g = args191[0];
                return ([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_g[L"ch"_k]})) : t;})(V(!v_isSp({v_g[L"ch"_k]})));
            })});
            if(V(!v_gs[L"length"_k])){
                return V{};
            }
            V v_choose = formula([=](Arguments args192) mutable -> V {
                V v_list = args192[0];
                V v_k = v_list.invoke(L"filter"_k, {formula([&](Arguments args193) mutable -> V {
                    V v_g = args193[0];
                    return root[L"isKanji"_k]({v_g[L"ch"_k]});
                })});
                V v_t = v_list.invoke(L"filter"_k, {formula([&](Arguments args194) mutable -> V {
                    V v_g = args194[0];
                    return root[L"isKata"_k]({v_g[L"ch"_k]});
                })});
                V v_pool = (v_k[L"length"_k] ? v_k : (v_t[L"length"_k] ? v_t : v_list));
                return v_pool[(V(std::floor(((v_P[L"r"_k] * v_pool[L"length"_k])).number())) % v_pool[L"length"_k])];
            });
            V v_T;
            if(V(v_gs[L"length"_k] == V(1))){
                V v_all = flatten({string(v_env[L"cut"_k][L"text"_k])}).invoke(L"filter"_k, {formula([&](Arguments args195) mutable -> V {
                    V v_c = args195[0];
                    return V(!v_isSp({v_c}));
                })}).invoke(L"map"_k, {formula([&](Arguments args196) mutable -> V {
                    V v_ch = args196[0];
                    V v_i = args196[1];
                    return record({{L"ch"_k, v_ch}, {L"i"_k, v_i}});
                })}).invoke(L"filter"_k, {formula([&](Arguments args197) mutable -> V {
                    V v_g = args197[0];
                    return V(!root[L"isPunct"_k]({v_g[L"ch"_k]}));
                })});
                if(V(!v_all[L"length"_k])){
                    return V{};
                }
                V v_pick = v_choose({v_all});
                if(([&](V t)->V{return bool(t) ? t : V(v_gs[V(0)][L"ch"_k] != v_pick[L"ch"_k]);})(V(v_it[L"mi"_k] != v_pick[L"i"_k]))){
                    return V{};
                }
                (v_T = v_gs[V(0)][L"i"_k]);
            }else{
                (v_T = v_choose({v_gs})[L"i"_k]);
            }
            v_SPOT.invoke(L"set"_k, {v_env, V(true)});
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_pc = v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}), formula([=](Arguments args198) mutable -> V {
                V v_c = args198[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.4)) : t;})(V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2)));
            }), v_accentFor({v_sc, v_col, V(1.6)})});
            V v_tc = v_textOn({v_pc, v_col, v_sc});
            V v_qOf = formula([=](Arguments args199) mutable -> V {
                V v_e = args199[0];
                return (v_E[L"outBack"_k]({v_inP({v_e, v_it, (v_e[L"cut"_k][L"inDur"_k] * V(0.5)), V(0.3)}), V(1.8)}) * (V(1) - v_E[L"inCubic"_k]({v_clamp({(v_e[L"pOut"_k] * V(1.3))})})));
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args200) mutable -> V {
                V v_gi = args200[0];
                return (V(v_gi != v_T) ? V(nullptr) : (([&](V t)->V{return bool(t) ? V(v_tc != v_col) : t;})(V(v_qOf({v_env}) > V(0.5))) ? record({{L"s"_k, v_P[L"k"_k]}, {L"color"_k, v_tc}}) : record({{L"s"_k, v_P[L"k"_k]}})));
            })});
            v_addPre({v_it, formula([=](Arguments args201) mutable -> V {
                V v_e = args201[0];
                V v_i = args201[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_G = v_glyphList({v_i}).invoke(L"find"_k, {formula([&](Arguments args203) mutable -> V {
                        V v_x = args203[0];
                        return V(v_x[L"g"_k][L"i"_k] == v_T);
                    })});
                    if(V(!v_G)){
                        return V{};
                    }
                    V v_q = v_qOf({v_e});
                    if(V(v_q <= V(0.01))){
                        return V{};
                    }
                    V v_s = (((v_i[L"size"_k] * minimum({([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])})) * (v_G[L"s"_k] / v_P[L"k"_k])) * v_P[L"k"_k]);
                    V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_G[L"a"_k]);
                    V v_ctx = v_e[L"ctx"_k];
                    if(V(v_P[L"v"_k] == L"disc"_v)){
                        v_e.invoke(L"circle"_k, {v_G[L"x"_k], v_G[L"y"_k], ((v_s * V(0.64)) * v_q), v_pc, V(nullptr), V(0), v_a, V(true)});
                        return V{};
                    }
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_G[L"x"_k], v_G[L"y"_k]});
                    v_ctx.invoke(L"rotate"_k, {((((V(v_P[L"v"_k] == L"diamond"_v) ? V(45) : (-V(6))) + v_G[L"rot"_k]) + ((V(1) - v_q) * V(40))) * v_DEG)});
                    V v_h = ((v_s * (V(v_P[L"v"_k] == L"diamond"_v) ? V(0.68) : V(0.6))) * v_q);
                    v_e.invoke(L"rect"_k, {(-v_h), (-v_h), (v_h * V(2)), (v_h * V(2)), v_pc, v_a, V(true)});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"ransom"_v, record({
        {L"name"_k, L"切り貼り文字"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args204) mutable -> V {
            V v_rng = args204[0];
            return record({{L"s"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000)})}});
        })},
        {L"apply"_k, formula([=](Arguments args205) mutable -> V {
            V v_env = args205[0];
            V v_it = args205[1];
            V v_P = args205[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_s0 = root[L"h"_k]({v_P[L"s"_k], (v_it[L"mi"_k] | V(0)), V(53)});
            if(v_onPlate({v_sc, v_col})){
                return V{};
            }
            V v_plates = list({});
            V sourceentry206 = list({v_sc[L"ink"_k], v_sc[L"fg"_k], v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"sub"_k], v_sc[L"ghostB"_k]});
            for(V entry206 : sourceentry206.each()){
                verifyBudget();
                V v_c = entry206;
                if(([&](V t)->V{return bool(t) ? v_plates.invoke(L"every"_k, {formula([&](Arguments args207) mutable -> V {
                    V v_p = args207[0];
                    return V(v_ctr({v_p, v_c}) >= V(1.2));
                })}) : t;})(([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.5)) : t;})(v_c))){
                    v_plates.invoke(L"push"_k, {v_c});
                }
            }
            if(V(!v_plates[L"length"_k])){
                v_plates.invoke(L"push"_k, {root[L"fitContrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k], V(2)})});
            }
            V v_lay = root[L"layoutText"_k]({v_it});
            V v_N = v_lay[L"N"_k];
            V v_R = list({});
            for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                verifyBudget();
                V v_pc = v_plates[(root[L"h"_k]({v_s0, v_k, V(1)}) % v_plates[L"length"_k])];
                V v_alt = v_best({list({v_sc[L"bg"_k], v_col, v_sc[L"fg"_k], v_sc[L"ink"_k], L"#111111"_v, L"#FFFFFF"_v}).invoke(L"filter"_k, {formula([&](Arguments args208) mutable -> V {
                    V v_c = args208[0];
                    return V(v_c != v_pc);
                })}), v_pc});
                v_R.invoke(L"push"_k, {record({{L"pc"_k, v_pc}, {L"tc"_k, (([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s0, v_k, V(2)}) < V(0.5)) : t;})(V(v_ctr({v_col, v_pc}) >= V(3))) ? v_col : v_alt)}, {L"rot"_k, (root[L"rs"_k]({v_s0, v_k, V(3)}) * V(8))}, {L"s"_k, root[L"rr"_k]({V(0.84), V(1.02), v_s0, v_k, V(4)})}, {L"dy"_k, (root[L"rs"_k]({v_s0, v_k, V(5)}) * V(0.05))}, {L"pad"_k, list({root[L"rr"_k]({V(0.06), V(0.16), v_s0, v_k, V(6)}), root[L"rr"_k]({V(0.06), V(0.16), v_s0, v_k, V(7)}), root[L"rr"_k]({V(0.06), V(0.16), v_s0, v_k, V(8)}), root[L"rr"_k]({V(0.06), V(0.16), v_s0, v_k, V(9)})})}, {L"j"_k, list({V(0), V(1), V(2), V(3)}).invoke(L"map"_k, {formula([&](Arguments args209) mutable -> V {
                    V v_q = args209[0];
                    return (root[L"rs"_k]({v_s0, v_k, (V(10) + v_q)}) * V(0.06));
                })})}})});
            }
            V v_qOf = formula([=](Arguments args210) mutable -> V {
                V v_e = args210[0];
                V v_gi = args210[1];
                return (v_E[L"outBack"_k]({v_clamp({(((v_e[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k])) - (v_gi * V(0.03))) / V(0.22))}), V(1.5)}) * (V(1) - v_E[L"inCubic"_k]({v_clamp({((v_e[L"pOut"_k] * V(1.4)) - (v_gi * V(0.03)))})})));
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args211) mutable -> V {
                V v_gi = args211[0];
                V v_g = args211[1];
                V v_r = v_R[v_gi];
                if(([&](V t)->V{return bool(t) ? t : v_isSp({v_g[L"ch"_k]});})(V(!v_r))){
                    return V(nullptr);
                }
                return record({{L"rot"_k, v_r[L"rot"_k]}, {L"s"_k, v_r[L"s"_k]}, {L"dy"_k, (v_r[L"dy"_k] * v_g[L"h"_k])}, {L"color"_k, (V(v_qOf({v_env, v_gi}) > V(0.5)) ? v_r[L"tc"_k] : V(nullptr))}});
            })});
            v_addPre({v_it, formula([=](Arguments args212) mutable -> V {
                V v_e = args212[0];
                V v_i = args212[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ctx = v_e[L"ctx"_k];
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V sourceentry214 = v_glyphList({v_i});
                    for(V entry214 : sourceentry214.each()){
                        verifyBudget();
                        V v_G = entry214;
                        V v_r = v_R[v_G[L"g"_k][L"i"_k]];
                        if(V(!v_r)){
                            continue;
                        }
                        V v_q = v_qOf({v_e, v_G[L"g"_k][L"i"_k]});
                        if(V(v_q <= V(0.01))){
                            continue;
                        }
                        V v_w = (maximum({v_G[L"w"_k], ((v_i[L"size"_k] * V(0.55)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]))}) / V(2));
                        V v_h = ((v_i[L"size"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])) / V(2));
                        V v_p = v_r[L"pad"_k];
                        V v_jj = v_r[L"j"_k];
                        V v_S = v_i[L"size"_k];
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {v_G[L"x"_k], v_G[L"y"_k]});
                        v_ctx.invoke(L"rotate"_k, {(v_G[L"rot"_k] * v_DEG)});
                        v_ctx.invoke(L"scale"_k, {(v_G[L"s"_k] * v_q), (v_G[L"s"_k] * v_q)});
                        v_e.invoke(L"poly"_k, {list({list({((-v_w) - (v_p[V(0)] * v_S)), (((-v_h) - (v_p[V(1)] * v_S)) + (v_jj[V(0)] * v_S))}), list({(v_w + (v_p[V(2)] * v_S)), (((-v_h) - (v_p[V(1)] * v_S)) + (v_jj[V(1)] * v_S))}), list({((v_w + (v_p[V(2)] * v_S)) + (v_jj[V(2)] * v_S)), (v_h + (v_p[V(3)] * v_S))}), list({(((-v_w) - (v_p[V(0)] * v_S)) + (v_jj[V(3)] * v_S)), (v_h + (v_p[V(3)] * v_S))})}), v_r[L"pc"_k], (v_a * v_G[L"a"_k]), V(true)});
                        v_ctx.invoke(L"restore"_k);
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    V v_bell = formula([=](Arguments args215) mutable -> V {
        V v_k = args215[0];
        return V(std::sin(((V(3.141592653589793) * v_clamp({v_k}))).number()));
    });
    V v_ioQuart = formula([=](Arguments args216) mutable -> V {
        V v_k = args216[0];
        return (V(v_k < V(0.5)) ? ((((V(8) * v_k) * v_k) * v_k) * v_k) : (V(1) - (V(8) * V(std::pow(((V(1) - v_k)).number(), (V(4)).number())))));
    });
    V v_minD = formula([=](Arguments args217) mutable -> V {
        V v_I = args217[0];
        return minimum({v_I[L"cw"_k], v_I[L"ch"_k]});
    });
    V v_lwOf = formula([=](Arguments args218) mutable -> V {
        V v_I = args218[0];
        V v_k = fallback(args218[1], V(0.006));
        return maximum({V(2), (v_minD({v_I}) * v_k)});
    });
    V v_tAcc = formula([=](Arguments args219) mutable -> V {
        V v_I = args219[0];
        V v_second = args219[1];
        V v_sc = v_I[L"sc"_k];
        V v_pb = ([&](V t)->V{return bool(t) ? t : v_sc;})(v_I[L"scPrev"_k])[L"bg"_k];
        V v_list = (v_second ? list({v_sc[L"accent2"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}));
        return v_firstOK({v_list, formula([=](Arguments args220) mutable -> V {
            V v_c = args220[0];
            return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_pb}) >= V(1.4)) : t;})(V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.8)));
        }), v_sc[L"fg"_k]});
    });
    V v_part = formula([=](Arguments args221) mutable -> V {
        V v_ctx = args221[0];
        V v_C = args221[1];
        V v_x = args221[2];
        V v_y = args221[3];
        V v_w = args221[4];
        V v_h = args221[5];
        V v_dx = fallback(args221[6], V(0));
        V v_dy = fallback(args221[7], V(0));
        V v_x0 = maximum({V(0), V(std::floor((v_x).number()))});
        V v_y0 = maximum({V(0), V(std::floor((v_y).number()))});
        V v_x1 = minimum({v_C[L"width"_k], V(std::ceil(((v_x + v_w)).number()))});
        V v_y1 = minimum({v_C[L"height"_k], V(std::ceil(((v_y + v_h)).number()))});
        if(([&](V t)->V{return bool(t) ? t : V((v_y1 - v_y0) < V(1));})(V((v_x1 - v_x0) < V(1)))){
            return V{};
        }
        v_ctx.invoke(L"drawImage"_k, {v_C, v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), (v_x0 + v_dx), (v_y0 + v_dy), (v_x1 - v_x0), (v_y1 - v_y0)});
        return {};
    });
    V v_scaled = formula([=](Arguments args222) mutable -> V {
        V v_ctx = args222[0];
        V v_C = args222[1];
        V v_cw = args222[2];
        V v_ch = args222[3];
        V v_s = args222[4];
        V v_cx = fallback(args222[5], (v_cw / V(2)));
        V v_cy = fallback(args222[6], (v_ch / V(2)));
        return v_ctx.invoke(L"drawImage"_k, {v_C, (v_cx - (v_cx * v_s)), (v_cy - (v_cy * v_s)), (v_cw * v_s), (v_ch * v_s)});
    });
    V v_trReg = formula([=](Arguments args223) mutable -> V {
        V v_k = args223[0];
        V v_d = args223[1];
        return v_reg({L"trans"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args224) mutable -> V {
                V v_ctx = args224[0];
                V v_A = args224[1];
                V v_B = args224[2];
                V v_p = args224[3];
                V v_I = args224[4];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup225{[&](){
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
    V v_dirPick = formula([=](Arguments args226) mutable -> V {
        V v_rng = args226[0];
        V v_list = fallback(args226[1], list({L"L"_v, L"R"_v, L"U"_v, L"D"_v}));
        V v_w = args226[2];
        return (v_w ? v_rng.invoke(L"wpick"_k, {v_list.invoke(L"map"_k, {formula([&](Arguments args227) mutable -> V {
            V v_k = args227[0];
            V v_i = args227[1];
            return list({v_k, v_w[v_i]});
        })})}) : v_rng.invoke(L"pick"_k, {v_list}));
    });
    v_trReg({L"wipe"_v, record({
        {L"name"_k, L"エッジワイプ"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1.2)},
        {L"dur"_k, V(0.35)},
        {L"plan"_k, formula([=](Arguments args228) mutable -> V {
            V v_rng = args228[0];
            return record({{L"dir"_k, v_dirPick({v_rng, list({L"L"_v, L"R"_v, L"U"_v, L"D"_v}), list({V(3), V(2), V(1.4), V(0.8)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args229) mutable -> V {
            V v_ctx = args229[0];
            V v_A = args229[1];
            V v_B = args229[2];
            V v_p = args229[3];
            V v_I = args229[4];
            V v_P = args229[5];
            V item230 = v_I;
            V v_cw = item230[L"cw"_k];
            V v_ch = item230[L"ch"_k];
            V v_e = v_E[L"inOutCubic"_k]({v_p});
            V v_lw = v_lwOf({v_I, V(0.007)});
            V v_ac = v_tAcc({v_I});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            V v_bar;
            if(V(v_P[L"dir"_k] == L"R"_v)){
                V v_x = (v_cw * v_e);
                v_part({v_ctx, v_B, V(0), V(0), v_x, v_ch});
                (v_bar = list({(v_x - (v_lw / V(2))), V(0), v_lw, v_ch, (-V(1))}));
            }else{
                if(V(v_P[L"dir"_k] == L"U"_v)){
                    V v_y = (v_ch * (V(1) - v_e));
                    v_part({v_ctx, v_B, V(0), v_y, v_cw, (v_ch - v_y)});
                    (v_bar = list({V(0), (v_y - (v_lw / V(2))), v_cw, v_lw, V(1)}));
                }else{
                    if(V(v_P[L"dir"_k] == L"D"_v)){
                        V v_y = (v_ch * v_e);
                        v_part({v_ctx, v_B, V(0), V(0), v_cw, v_y});
                        (v_bar = list({V(0), (v_y - (v_lw / V(2))), v_cw, v_lw, (-V(1))}));
                    }else{
                        V v_x = (v_cw * (V(1) - v_e));
                        v_part({v_ctx, v_B, v_x, V(0), (v_cw - v_x), v_ch});
                        (v_bar = list({(v_x - (v_lw / V(2))), V(0), v_lw, v_ch, V(1)}));
                    }
                }
            }
            V v_a = V(std::pow((v_bell({v_p})).number(), (V(0.6)).number()));
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"fillStyle"_k) = v_ac);
            v_ctx.invoke(L"fillRect"_k, {v_bar[V(0)], v_bar[V(1)], v_bar[V(2)], v_bar[V(3)]});
            V v_off = ((v_lw * V(3.2)) * v_bar[V(4)]);
            (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.5)));
            if(V(v_bar[V(2)] == v_lw)){
                v_ctx.invoke(L"fillRect"_k, {(v_bar[V(0)] + v_off), V(0), maximum({V(1), (v_lw * V(0.35))}), v_ch});
            }else{
                v_ctx.invoke(L"fillRect"_k, {V(0), (v_bar[V(1)] + v_off), v_cw, maximum({V(1), (v_lw * V(0.35))})});
            }
            return {};
        })}
    })});
    v_trReg({L"diagonalWipe"_v, record({
        {L"name"_k, L"斜め帯ワイプ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.35)},
        {L"plan"_k, formula([=](Arguments args231) mutable -> V {
            V v_rng = args231[0];
            return record({{L"k"_k, ([&]()->V{V before47306=v_rng.invoke(L"range"_k, {V(0.3), V(0.55)});return before47306 * (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(1) : (-V(1)));}())}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"draw"_k, formula([=](Arguments args232) mutable -> V {
            V v_ctx = args232[0];
            V v_A = args232[1];
            V v_B = args232[2];
            V v_p = args232[3];
            V v_I = args232[4];
            V v_P = args232[5];
            V item233 = v_I;
            V v_cw = item233[L"cw"_k];
            V v_ch = item233[L"ch"_k];
            V v_e = v_E[L"inOutCubic"_k]({v_p});
            V v_sl = (v_P[L"k"_k] * v_ch);
            V v_band = ((v_minD({v_I}) * V(0.07)) * v_bell({v_p}));
            V v_span = (((v_cw + V(std::abs((v_sl).number()))) + (v_band * V(2))) + V(4));
            V v_X = (((((-V(std::abs((v_sl).number()))) / V(2)) - v_band) - V(2)) + (v_span * v_e));
            V v_poly = formula([=](Arguments args234) mutable -> V {
                V v_x0 = args234[0];
                V v_x1 = args234[1];
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(v_x0 - (v_sl / V(2))), V(0)});
                v_ctx.invoke(L"lineTo"_k, {(v_x1 - (v_sl / V(2))), V(0)});
                v_ctx.invoke(L"lineTo"_k, {(v_x1 + (v_sl / V(2))), v_ch});
                v_ctx.invoke(L"lineTo"_k, {(v_x0 + (v_sl / V(2))), v_ch});
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            if(v_P[L"rev"_k]){
                v_ctx.invoke(L"translate"_k, {v_cw, V(0)});
                v_ctx.invoke(L"scale"_k, {(-V(1)), V(1)});
            }
            v_ctx.invoke(L"save"_k);
            v_poly({((-v_cw) * V(2)), v_X});
            v_ctx.invoke(L"clip"_k);
            if(v_P[L"rev"_k]){
                v_ctx.invoke(L"translate"_k, {v_cw, V(0)});
                v_ctx.invoke(L"scale"_k, {(-V(1)), V(1)});
            }
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            if(V(v_band > V(0.5))){
                (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
                v_poly({v_X, (v_X + v_band)});
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I, V(true)}));
                (v_ctx.at(L"globalAlpha"_k) = V(0.85));
                v_poly({(v_X + (v_band * V(1.35))), (v_X + (v_band * V(1.6)))});
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_trReg({L"clockWipe"_v, record({
        {L"name"_k, L"クロックワイプ"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(0.45)},
        {L"plan"_k, formula([=](Arguments args235) mutable -> V {
            V v_rng = args235[0];
            return record({{L"dir"_k, (v_rng.invoke(L"chance"_k, {V(0.7)}) ? V(1) : (-V(1)))}, {L"a0"_k, v_rng.invoke(L"pick"_k, {list({(-V(90)), (-V(90)), V(0), V(180)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args236) mutable -> V {
            V v_ctx = args236[0];
            V v_A = args236[1];
            V v_B = args236[2];
            V v_p = args236[3];
            V v_I = args236[4];
            V v_P = args236[5];
            V item237 = v_I;
            V v_cw = item237[L"cw"_k];
            V v_ch = item237[L"ch"_k];
            V v_e = v_E[L"inOutCubic"_k]({v_p});
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            V v_R = ((V(std::hypot((v_cw).number(), (v_ch).number())) / V(2)) + V(4));
            V v_a0 = (v_P[L"a0"_k] * v_DEG);
            V v_a1 = (v_a0 + ((v_e * v_TAU) * v_P[L"dir"_k]));
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, v_a0, v_a1, V(v_P[L"dir"_k] < V(0))});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            V v_a = V(std::pow((v_bell({v_p})).number(), (V(0.5)).number()));
            V v_lw = v_lwOf({v_I, V(0.006)});
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I}));
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
            v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a1).number())) * v_R)), (v_cy + (V(std::sin((v_a1).number())) * v_R))});
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_lw * V(2.2)), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_trReg({L"irisOpen"_v, record({
        {L"name"_k, L"アイリスイン"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.4)},
        {L"plan"_k, formula([=](Arguments args238) mutable -> V {
            V v_rng = args238[0];
            return record({{L"x"_k, (V(0.5) + v_rng.invoke(L"range"_k, {(-V(0.12)), V(0.12)}))}, {L"y"_k, (V(0.5) + v_rng.invoke(L"range"_k, {(-V(0.1)), V(0.1)}))}});
        })},
        {L"draw"_k, formula([=](Arguments args239) mutable -> V {
            V v_ctx = args239[0];
            V v_A = args239[1];
            V v_B = args239[2];
            V v_p = args239[3];
            V v_I = args239[4];
            V v_P = args239[5];
            V item240 = v_I;
            V v_cw = item240[L"cw"_k];
            V v_ch = item240[L"ch"_k];
            V v_cx = (v_cw * v_P[L"x"_k]);
            V v_cy = (v_ch * v_P[L"y"_k]);
            V v_e = v_E[L"inOutCubic"_k]({v_p});
            V v_R = (V(std::hypot((maximum({v_cx, (v_cw - v_cx)})).number(), (maximum({v_cy, (v_ch - v_cy)})).number())) + V(4));
            V v_r = (v_R * v_e);
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            if(V(v_r > V(0.5))){
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
                v_ctx.invoke(L"restore"_k);
            }
            V v_a = V(std::pow((v_bell({v_p})).number(), (V(0.6)).number()));
            V v_lw = v_lwOf({v_I, V(0.009)});
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I}));
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_r + (v_lw / V(2))), V(0), v_TAU});
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.6)));
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I, V(true)}));
            (v_ctx.at(L"lineWidth"_k) = (v_lw * V(0.4)));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, ((v_r * V(1.06)) + (v_lw * V(2.5))), V(0), v_TAU});
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_trReg({L"pushSlide"_v, record({
        {L"name"_k, L"プッシュ"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.35)},
        {L"plan"_k, formula([=](Arguments args241) mutable -> V {
            V v_rng = args241[0];
            return record({{L"dir"_k, v_dirPick({v_rng, list({L"L"_v, L"R"_v, L"U"_v, L"D"_v}), list({V(3), V(1.6), V(1.4), V(0.6)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args242) mutable -> V {
            V v_ctx = args242[0];
            V v_A = args242[1];
            V v_B = args242[2];
            V v_p = args242[3];
            V v_I = args242[4];
            V v_P = args242[5];
            V item243 = v_I;
            V v_cw = item243[L"cw"_k];
            V v_ch = item243[L"ch"_k];
            V v_e = v_E[L"inOutCubic"_k]({v_p});
            V v_h = ([&](V t)->V{return bool(t) ? t : V(v_P[L"dir"_k] == L"R"_v);})(V(v_P[L"dir"_k] == L"L"_v));
            V v_L = (v_h ? v_cw : v_ch);
            V v_sg = (([&](V t)->V{return bool(t) ? t : V(v_P[L"dir"_k] == L"U"_v);})(V(v_P[L"dir"_k] == L"L"_v)) ? (-V(1)) : V(1));
            V v_off = (round((v_e * v_L)) * v_sg);
            if(v_h){
                v_ctx.invoke(L"drawImage"_k, {v_A, v_off, V(0)});
                v_ctx.invoke(L"drawImage"_k, {v_B, (v_off - (v_sg * v_cw)), V(0)});
            }else{
                v_ctx.invoke(L"drawImage"_k, {v_A, V(0), v_off});
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), (v_off - (v_sg * v_ch))});
            }
            V v_lw = v_lwOf({v_I, V(0.005)});
            V v_q = (v_h ? (V(v_sg < V(0)) ? (v_cw + v_off) : v_off) : (V(v_sg < V(0)) ? (v_ch + v_off) : v_off));
            (v_ctx.at(L"globalAlpha"_k) = V(std::pow((v_bell({v_p})).number(), (V(0.6)).number())));
            (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
            if(v_h){
                v_ctx.invoke(L"fillRect"_k, {(v_q - (v_lw / V(2))), V(0), v_lw, v_ch});
            }else{
                v_ctx.invoke(L"fillRect"_k, {V(0), (v_q - (v_lw / V(2))), v_cw, v_lw});
            }
            return {};
        })}
    })});
    v_trReg({L"cover"_v, record({
        {L"name"_k, L"カバー"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.35)},
        {L"plan"_k, formula([=](Arguments args244) mutable -> V {
            V v_rng = args244[0];
            return record({{L"dir"_k, v_dirPick({v_rng, list({L"L"_v, L"R"_v, L"U"_v, L"D"_v}), list({V(2), V(2), V(1.5), V(1)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args245) mutable -> V {
            V v_ctx = args245[0];
            V v_A = args245[1];
            V v_B = args245[2];
            V v_p = args245[3];
            V v_I = args245[4];
            V v_P = args245[5];
            V item246 = v_I;
            V v_cw = item246[L"cw"_k];
            V v_ch = item246[L"ch"_k];
            V v_e = v_E[L"inOutCubic"_k]({v_p});
            V v_h = ([&](V t)->V{return bool(t) ? t : V(v_P[L"dir"_k] == L"R"_v);})(V(v_P[L"dir"_k] == L"L"_v));
            V v_sg = (([&](V t)->V{return bool(t) ? t : V(v_P[L"dir"_k] == L"U"_v);})(V(v_P[L"dir"_k] == L"L"_v)) ? (-V(1)) : V(1));
            V v_L = (v_h ? v_cw : v_ch);
            V v_bo = (round(((V(1) - v_e) * v_L)) * (-v_sg));
            V v_ao = (round(((v_e * v_L) * V(0.18))) * v_sg);
            if(v_h){
                v_ctx.invoke(L"drawImage"_k, {v_A, v_ao, V(0)});
            }else{
                v_ctx.invoke(L"drawImage"_k, {v_A, V(0), v_ao});
            }
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.45) * v_e));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            V v_sw = (v_minD({v_I}) * V(0.06));
            V v_edge = (v_h ? (V(v_sg > V(0)) ? (v_cw + v_bo) : v_bo) : (V(v_sg > V(0)) ? (v_ch + v_bo) : v_bo));
            V v_g = (v_h ? v_ctx.invoke(L"createLinearGradient"_k, {v_edge, V(0), (v_edge + (v_sg * v_sw)), V(0)}) : v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_edge, V(0), (v_edge + (v_sg * v_sw))}));
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.45)"_v});
            v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0)"_v});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            (v_ctx.at(L"globalAlpha"_k) = v_bell({v_p}));
            if(v_h){
                v_ctx.invoke(L"fillRect"_k, {(V(v_sg > V(0)) ? v_edge : (v_edge - v_sw)), V(0), v_sw, v_ch});
            }else{
                v_ctx.invoke(L"fillRect"_k, {V(0), (V(v_sg > V(0)) ? v_edge : (v_edge - v_sw)), v_cw, v_sw});
            }
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            if(v_h){
                v_ctx.invoke(L"drawImage"_k, {v_B, v_bo, V(0)});
            }else{
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), v_bo});
            }
            return {};
        })}
    })});
    v_trReg({L"uncover"_v, record({
        {L"name"_k, L"アンカバー"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.35)},
        {L"plan"_k, formula([=](Arguments args247) mutable -> V {
            V v_rng = args247[0];
            return record({{L"dir"_k, v_dirPick({v_rng, list({L"L"_v, L"R"_v, L"U"_v, L"D"_v}), list({V(2), V(2), V(1.6), V(1)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args248) mutable -> V {
            V v_ctx = args248[0];
            V v_A = args248[1];
            V v_B = args248[2];
            V v_p = args248[3];
            V v_I = args248[4];
            V v_P = args248[5];
            V item249 = v_I;
            V v_cw = item249[L"cw"_k];
            V v_ch = item249[L"ch"_k];
            V v_e = v_E[L"inOutCubic"_k]({v_p});
            V v_h = ([&](V t)->V{return bool(t) ? t : V(v_P[L"dir"_k] == L"R"_v);})(V(v_P[L"dir"_k] == L"L"_v));
            V v_sg = (([&](V t)->V{return bool(t) ? t : V(v_P[L"dir"_k] == L"U"_v);})(V(v_P[L"dir"_k] == L"L"_v)) ? (-V(1)) : V(1));
            V v_s = (V(1.05) - (V(0.05) * v_E[L"outCubic"_k]({v_p})));
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_scaled({v_ctx, v_B, v_cw, v_ch, v_s});
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.4) * (V(1) - v_e)));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            V v_L = (v_h ? v_cw : v_ch);
            V v_ao = (round((v_e * v_L)) * v_sg);
            V v_edge = (v_h ? (V(v_sg > V(0)) ? v_ao : (v_cw + v_ao)) : (V(v_sg > V(0)) ? v_ao : (v_ch + v_ao)));
            V v_sw = (v_minD({v_I}) * V(0.07));
            V v_g = (v_h ? v_ctx.invoke(L"createLinearGradient"_k, {v_edge, V(0), (v_edge - (v_sg * v_sw)), V(0)}) : v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_edge, V(0), (v_edge - (v_sg * v_sw))}));
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.5)"_v});
            v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0)"_v});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            (v_ctx.at(L"globalAlpha"_k) = v_bell({v_p}));
            if(v_h){
                v_ctx.invoke(L"fillRect"_k, {(V(v_sg > V(0)) ? (v_edge - v_sw) : v_edge), V(0), v_sw, v_ch});
            }else{
                v_ctx.invoke(L"fillRect"_k, {V(0), (V(v_sg > V(0)) ? (v_edge - v_sw) : v_edge), v_cw, v_sw});
            }
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            if(v_h){
                v_ctx.invoke(L"drawImage"_k, {v_A, v_ao, V(0)});
            }else{
                v_ctx.invoke(L"drawImage"_k, {v_A, V(0), v_ao});
            }
            return {};
        })}
    })});
    v_trReg({L"zoomThrough"_v, record({
        {L"name"_k, L"ズームスルー"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.35)},
        {L"plan"_k, formula([=](Arguments args250) mutable -> V {
            V v_rng = args250[0];
            return record({{L"z"_k, v_rng.invoke(L"range"_k, {V(1.5), V(2.2)})}});
        })},
        {L"draw"_k, formula([=](Arguments args251) mutable -> V {
            V v_ctx = args251[0];
            V v_A = args251[1];
            V v_B = args251[2];
            V v_p = args251[3];
            V v_I = args251[4];
            V v_P = args251[5];
            V item252 = v_I;
            V v_cw = item252[L"cw"_k];
            V v_ch = item252[L"ch"_k];
            V v_sa = (V(1) + ((v_P[L"z"_k] - V(1)) * V(std::pow((v_p).number(), (V(1.4)).number()))));
            V v_aa = (V(1) - v_E[L"inCubic"_k]({v_clamp({(v_p * V(1.12))})}));
            V v_sb = (V(0.86) + (V(0.14) * v_E[L"outCubic"_k]({v_p})));
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_scaled({v_ctx, v_B, v_cw, v_ch, v_sb});
            if(V(v_aa > V(0.003))){
                (v_ctx.at(L"globalAlpha"_k) = v_aa);
                v_scaled({v_ctx, v_A, v_cw, v_ch, v_sa});
                if(([&](V t)->V{return bool(t) ? V(v_aa > V(0.15)) : t;})(([&](V t)->V{return bool(t) ? V(v_p > V(0.08)) : t;})(v_I[L"allowFilter"_k]))){
                    (v_ctx.at(L"globalAlpha"_k) = (v_aa * V(0.35)));
                    v_scaled({v_ctx, v_A, v_cw, v_ch, (v_sa * (V(1) + (V(0.08) * v_p)))});
                }
            }
            return {};
        })}
    })});
    v_trReg({L"doorsOpen"_v, record({
        {L"name"_k, L"観音開き"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(0.4)},
        {L"plan"_k, formula([=](Arguments args253) mutable -> V {
            V v_rng = args253[0];
            return record({{L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args254) mutable -> V {
            V v_ctx = args254[0];
            V v_A = args254[1];
            V v_B = args254[2];
            V v_p = args254[3];
            V v_I = args254[4];
            V v_P = args254[5];
            V item255 = v_I;
            V v_cw = item255[L"cw"_k];
            V v_ch = item255[L"ch"_k];
            V v_e = v_E[L"inOutCubic"_k]({v_p});
            V v_lw = v_lwOf({v_I, V(0.005)});
            V v_ac = v_tAcc({v_I});
            V v_sb = (V(0.93) + (V(0.07) * v_E[L"outCubic"_k]({v_p})));
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_scaled({v_ctx, v_B, v_cw, v_ch, v_sb});
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.35) * (V(1) - v_e)));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            V v_a = V(std::pow((v_bell({v_p})).number(), (V(0.5)).number()));
            if(V(!v_P[L"vert"_k])){
                V v_hw = V(std::floor(((v_cw / V(2))).number()));
                V v_off = round((v_e * ((v_cw - v_hw) + (v_lw * V(2)))));
                v_part({v_ctx, v_A, V(0), V(0), v_hw, v_ch, (-v_off), V(0)});
                v_part({v_ctx, v_A, v_hw, V(0), (v_cw - v_hw), v_ch, v_off, V(0)});
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                (v_ctx.at(L"fillStyle"_k) = v_ac);
                v_ctx.invoke(L"fillRect"_k, {((v_hw - v_off) - v_lw), V(0), v_lw, v_ch});
                v_ctx.invoke(L"fillRect"_k, {(v_hw + v_off), V(0), v_lw, v_ch});
            }else{
                V v_hh = V(std::floor(((v_ch / V(2))).number()));
                V v_off = round((v_e * ((v_ch - v_hh) + (v_lw * V(2)))));
                v_part({v_ctx, v_A, V(0), V(0), v_cw, v_hh, V(0), (-v_off)});
                v_part({v_ctx, v_A, V(0), v_hh, v_cw, (v_ch - v_hh), V(0), v_off});
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                (v_ctx.at(L"fillStyle"_k) = v_ac);
                v_ctx.invoke(L"fillRect"_k, {V(0), ((v_hh - v_off) - v_lw), v_cw, v_lw});
                v_ctx.invoke(L"fillRect"_k, {V(0), (v_hh + v_off), v_cw, v_lw});
            }
            return {};
        })}
    })});
    v_trReg({L"blinds"_v, record({
        {L"name"_k, L"ブラインド転換"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(0.4)},
        {L"plan"_k, formula([=](Arguments args256) mutable -> V {
            V v_rng = args256[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(7), V(12)})}, {L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"draw"_k, formula([=](Arguments args257) mutable -> V {
            V v_ctx = args257[0];
            V v_A = args257[1];
            V v_B = args257[2];
            V v_p = args257[3];
            V v_I = args257[4];
            V v_P = args257[5];
            V item258 = v_I;
            V v_cw = item258[L"cw"_k];
            V v_ch = item258[L"ch"_k];
            V v_n = v_P[L"n"_k];
            V v_L = (v_P[L"vert"_k] ? v_cw : v_ch);
            V v_lw = maximum({V(1), v_lwOf({v_I, V(0.003)})});
            V v_ac = v_tAcc({v_I});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            (v_ctx.at(L"fillStyle"_k) = v_ac);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_k = (v_P[L"rev"_k] ? ((v_n - V(1)) - v_i) : v_i);
                V v_q = v_E[L"inOutCubic"_k]({v_clamp({((v_p * V(1.55)) - ((v_k / v_n) * V(0.55)))})});
                V v_a0 = round(((v_i * v_L) / v_n));
                V v_a1 = round((((v_i + V(1)) * v_L) / v_n));
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_len = (V(v_q >= V(1)) ? (v_a1 - v_a0) : ((v_a1 - v_a0) * v_q));
                if(v_P[L"vert"_k]){
                    v_part({v_ctx, v_B, v_a0, V(0), v_len, v_ch});
                }else{
                    v_part({v_ctx, v_B, V(0), v_a0, v_cw, v_len});
                }
                if(V(v_q < V(1))){
                    (v_ctx.at(L"globalAlpha"_k) = (V(1) - v_q));
                    if(v_P[L"vert"_k]){
                        v_ctx.invoke(L"fillRect"_k, {(v_a0 + v_len), V(0), v_lw, v_ch});
                    }else{
                        v_ctx.invoke(L"fillRect"_k, {V(0), (v_a0 + v_len), v_cw, v_lw});
                    }
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                }
            }
            return {};
        })}
    })});
    v_trReg({L"checker"_v, record({
        {L"name"_k, L"市松転換"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(0.45)},
        {L"plan"_k, formula([=](Arguments args259) mutable -> V {
            V v_rng = args259[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"draw"_k, formula([=](Arguments args260) mutable -> V {
            V v_ctx = args260[0];
            V v_A = args260[1];
            V v_B = args260[2];
            V v_p = args260[3];
            V v_I = args260[4];
            V v_P = args260[5];
            V item261 = v_I;
            V v_cw = item261[L"cw"_k];
            V v_ch = item261[L"ch"_k];
            V v_cell = (v_minD({v_I}) / v_P[L"n"_k]);
            V v_cols = V(std::ceil(((v_cw / v_cell)).number()));
            V v_rows = V(std::ceil(((v_ch / v_cell)).number()));
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_d = ((((v_i + v_j) % V(2)) * V(0.32)) + ((V(0.18) * ((v_P[L"rev"_k] ? ((v_cols - V(1)) - v_i) : v_i) + v_j)) / maximum({V(1), ((v_cols + v_rows) - V(2))})));
                    V v_t = v_clamp({((v_p - v_d) / V(0.5))});
                    if(V(v_t <= V(0))){
                        continue;
                    }
                    V v_x0 = round(((v_i * v_cw) / v_cols));
                    V v_x1 = round((((v_i + V(1)) * v_cw) / v_cols));
                    V v_y0 = round(((v_j * v_ch) / v_rows));
                    V v_y1 = round((((v_j + V(1)) * v_ch) / v_rows));
                    if(V(v_t >= V(1))){
                        v_part({v_ctx, v_B, v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0)});
                        continue;
                    }
                    V v_q = v_E[L"outCubic"_k]({v_t});
                    if(V(v_q > V(0.97))){
                        v_part({v_ctx, v_B, v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0)});
                        continue;
                    }
                    V v_w = ((v_x1 - v_x0) * v_q);
                    V v_h = ((v_y1 - v_y0) * v_q);
                    v_part({v_ctx, v_B, (((v_x0 + v_x1) / V(2)) - (v_w / V(2))), (((v_y0 + v_y1) / V(2)) - (v_h / V(2))), v_w, v_h});
                }
            }
            return {};
        })}
    })});
    v_trReg({L"blockDissolve"_v, record({
        {L"name"_k, L"ブロック崩し"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.4)},
        {L"plan"_k, formula([=](Arguments args262) mutable -> V {
            V v_rng = args262[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(7), V(11)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), V(1), V(2)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args263) mutable -> V {
            V v_ctx = args263[0];
            V v_A = args263[1];
            V v_B = args263[2];
            V v_p = args263[3];
            V v_I = args263[4];
            V v_P = args263[5];
            V item264 = v_I;
            V v_cw = item264[L"cw"_k];
            V v_ch = item264[L"ch"_k];
            V v_cell = (v_minD({v_I}) / v_P[L"n"_k]);
            V v_cols = V(std::ceil(((v_cw / v_cell)).number()));
            V v_rows = V(std::ceil(((v_ch / v_cell)).number()));
            V v_s0 = (v_I[L"seed"_k] | V(0));
            V v_ac = v_tAcc({v_I});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            (v_ctx.at(L"fillStyle"_k) = v_ac);
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_bias = (V(v_P[L"side"_k] == V(1)) ? (v_i / maximum({V(1), (v_cols - V(1))})) : (V(v_P[L"side"_k] == V(2)) ? (v_j / maximum({V(1), (v_rows - V(1))})) : V(0.5)));
                    V v_r = (V(0.02) + (V(0.84) * (v_P[L"side"_k] ? ((V(0.55) * root[L"r"_k]({v_s0, v_i, v_j, V(5)})) + (V(0.45) * v_bias)) : root[L"r"_k]({v_s0, v_i, v_j, V(5)}))));
                    if(V(v_p < v_r)){
                        continue;
                    }
                    V v_x0 = round(((v_i * v_cw) / v_cols));
                    V v_x1 = round((((v_i + V(1)) * v_cw) / v_cols));
                    V v_y0 = round(((v_j * v_ch) / v_rows));
                    V v_y1 = round((((v_j + V(1)) * v_ch) / v_rows));
                    v_part({v_ctx, v_B, v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0)});
                    V v_f = (V(1) - ((v_p - v_r) / V(0.1)));
                    if(V(v_f > V(0))){
                        (v_ctx.at(L"globalAlpha"_k) = (v_f * V(0.75)));
                        v_ctx.invoke(L"fillRect"_k, {v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0)});
                        (v_ctx.at(L"globalAlpha"_k) = V(1));
                    }
                }
            }
            return {};
        })}
    })});
    v_trReg({L"whipPan"_v, record({
        {L"name"_k, L"ホイップパン"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.3)},
        {L"plan"_k, formula([=](Arguments args265) mutable -> V {
            V v_rng = args265[0];
            return record({{L"dir"_k, (v_rng.invoke(L"chance"_k, {V(0.65)}) ? (-V(1)) : V(1))}, {L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.2)})}});
        })},
        {L"draw"_k, formula([=](Arguments args266) mutable -> V {
            V v_ctx = args266[0];
            V v_A = args266[1];
            V v_B = args266[2];
            V v_p = args266[3];
            V v_I = args266[4];
            V v_P = args266[5];
            V item267 = v_I;
            V v_cw = item267[L"cw"_k];
            V v_ch = item267[L"ch"_k];
            V v_e = v_ioQuart({v_p});
            V v_L = (v_P[L"vert"_k] ? v_ch : v_cw);
            V v_off = ((v_e * v_L) * v_P[L"dir"_k]);
            V v_blur = ((v_L * V(0.13)) * V(std::pow((v_bell({v_p})).number(), (V(2)).number())));
            V v_put = formula([=](Arguments args268) mutable -> V {
                V v_x2 = args268[0];
                V v_C = args268[1];
                V v_o = args268[2];
                V v_k = args268[3];
                if(v_P[L"vert"_k]){
                    v_x2.invoke(L"drawImage"_k, {v_C, V(0), (v_o * v_k), (v_cw * v_k), (v_ch * v_k)});
                }else{
                    v_x2.invoke(L"drawImage"_k, {v_C, (v_o * v_k), V(0), (v_cw * v_k), (v_ch * v_k)});
                }
                return {};
            });
            if(V(v_blur < V(3))){
                (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
                v_put({v_ctx, v_A, v_off, V(1)});
                v_put({v_ctx, v_B, (v_off - (v_L * v_P[L"dir"_k])), V(1)});
                return V{};
            }
            V v_k = (V(1) / V(3));
            V v_w = maximum({V(2), round((v_cw * v_k))});
            V v_h = maximum({V(2), round((v_ch * v_k))});
            V v_T = v_I.invoke(L"tmp"_k, {v_w, v_h});
            V v_x = v_T.invoke(L"getContext"_k, {L"2d"_v});
            v_x.invoke(L"save"_k);
            v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
            (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            (v_x.at(L"globalAlpha"_k) = V(1));
            (v_x.at(L"filter"_k) = L"none"_v);
            (v_x.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            V v_n = (v_I[L"allowFilter"_k] ? V(12) : V(6));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_o = (((v_i / (v_n - V(1))) - V(0.5)) * v_blur);
                (v_x.at(L"globalAlpha"_k) = (V(1) / (v_i + V(1))));
                v_put({v_x, v_A, (v_off + v_o), v_k});
                v_put({v_x, v_B, ((v_off - (v_L * v_P[L"dir"_k])) + v_o), v_k});
            }
            v_x.invoke(L"restore"_k);
            (v_ctx.at(L"imageSmoothingEnabled"_k) = V(true));
            v_ctx.invoke(L"drawImage"_k, {v_T, V(0), V(0), v_w, v_h, V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_trReg({L"spinOut"_v, record({
        {L"name"_k, L"回転アウト"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(0.45)},
        {L"plan"_k, formula([=](Arguments args269) mutable -> V {
            V v_rng = args269[0];
            return record({{L"rot"_k, ([&]()->V{V before60657=v_rng.invoke(L"range"_k, {V(100), V(200)});return before60657 * (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(1) : (-V(1)));}())}});
        })},
        {L"draw"_k, formula([=](Arguments args270) mutable -> V {
            V v_ctx = args270[0];
            V v_A = args270[1];
            V v_B = args270[2];
            V v_p = args270[3];
            V v_I = args270[4];
            V v_P = args270[5];
            V item271 = v_I;
            V v_cw = item271[L"cw"_k];
            V v_ch = item271[L"ch"_k];
            V v_e = v_E[L"inCubic"_k]({v_p});
            V v_s = (V(1) - v_e);
            V v_sb = (V(1.08) - (V(0.08) * v_E[L"outCubic"_k]({v_p})));
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_scaled({v_ctx, v_B, v_cw, v_ch, v_sb});
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.4) * (V(1) - v_E[L"outCubic"_k]({v_p}))));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            if(V(v_s < V(0.004))){
                return V{};
            }
            v_ctx.invoke(L"translate"_k, {(v_cw / V(2)), (v_ch / V(2))});
            v_ctx.invoke(L"rotate"_k, {((v_P[L"rot"_k] * v_e) * v_DEG)});
            v_ctx.invoke(L"scale"_k, {v_s, v_s});
            (v_ctx.at(L"fillStyle"_k) = L"rgba(0,0,0,0.35)"_v);
            v_ctx.invoke(L"fillRect"_k, {(((-v_cw) / V(2)) + (v_minD({v_I}) * V(0.02))), (((-v_ch) / V(2)) + (v_minD({v_I}) * V(0.03))), v_cw, v_ch});
            v_ctx.invoke(L"drawImage"_k, {v_A, ((-v_cw) / V(2)), ((-v_ch) / V(2))});
            V v_lw = (v_lwOf({v_I, V(0.008)}) / v_s);
            (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), (v_p * V(6))}));
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I}));
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_ctx.invoke(L"strokeRect"_k, {(((-v_cw) / V(2)) + (v_lw / V(2))), (((-v_ch) / V(2)) + (v_lw / V(2))), (v_cw - v_lw), (v_ch - v_lw)});
            return {};
        })}
    })});
    V v_blobPath = formula([=](Arguments args272) mutable -> V {
        V v_ctx = args272[0];
        V v_cx = args272[1];
        V v_cy = args272[2];
        V v_r = args272[3];
        V v_s0 = args272[4];
        V v_ph = args272[5];
        V v_n = fallback(args272[6], V(56));
        V v_pts = list({});
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_a = ((v_i / v_n) * v_TAU);
            V v_w = (((V(1) + (V(0.13) * V(std::sin(((((v_a * V(3)) + (root[L"r"_k]({v_s0, V(1)}) * V(6))) + v_ph)).number())))) + (V(0.08) * V(std::sin(((((v_a * V(5)) + (root[L"r"_k]({v_s0, V(2)}) * V(6))) - (v_ph * V(1.3)))).number())))) + (V(0.05) * V(std::sin(((((v_a * V(9)) + (root[L"r"_k]({v_s0, V(3)}) * V(6))) + (v_ph * V(0.7)))).number()))));
            v_pts.invoke(L"push"_k, {list({(v_cx + ((V(std::cos((v_a).number())) * v_r) * v_w)), (v_cy + ((V(std::sin((v_a).number())) * v_r) * v_w))})});
        }
        v_ctx.invoke(L"beginPath"_k);
        V v_mid = formula([=](Arguments args273) mutable -> V {
            V v_i = args273[0];
            return list({((v_pts[(v_i % v_n)][V(0)] + v_pts[((v_i + V(1)) % v_n)][V(0)]) / V(2)), ((v_pts[(v_i % v_n)][V(1)] + v_pts[((v_i + V(1)) % v_n)][V(1)]) / V(2))});
        });
        V v_m0 = v_mid({V(0)});
        v_ctx.invoke(L"moveTo"_k, {v_m0[V(0)], v_m0[V(1)]});
        for(V v_i = V(1); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_q = v_pts[(v_i % v_n)];
            V v_m = v_mid({v_i});
            v_ctx.invoke(L"quadraticCurveTo"_k, {v_q[V(0)], v_q[V(1)], v_m[V(0)], v_m[V(1)]});
        }
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    v_trReg({L"inkBlob"_v, record({
        {L"name"_k, L"インク"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args274) mutable -> V {
            V v_rng = args274[0];
            return record({{L"x"_k, ([&]()->V{V before62414=v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.15), V(0.85)})});return before62414 + v_rng.invoke(L"range"_k, {(-V(0.08)), V(0.08)});}())}, {L"y"_k, ([&]()->V{V before62476=v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.25), V(0.8)})});return before62476 + v_rng.invoke(L"range"_k, {(-V(0.06)), V(0.06)});}())}});
        })},
        {L"draw"_k, formula([=](Arguments args275) mutable -> V {
            V v_ctx = args275[0];
            V v_A = args275[1];
            V v_B = args275[2];
            V v_p = args275[3];
            V v_I = args275[4];
            V v_P = args275[5];
            V item276 = v_I;
            V v_cw = item276[L"cw"_k];
            V v_ch = item276[L"ch"_k];
            V v_cx = (v_cw * v_P[L"x"_k]);
            V v_cy = (v_ch * v_P[L"y"_k]);
            V v_s0 = (v_I[L"seed"_k] | V(0));
            V v_R = (V(std::hypot((maximum({v_cx, (v_cw - v_cx)})).number(), (maximum({v_cy, (v_ch - v_cy)})).number())) * V(1.36));
            V v_e = v_E[L"inOutSine"_k]({v_p});
            V v_r = (v_R * v_e);
            V v_ph = (v_p * V(2.4));
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            V v_rimA = (V(1) - root[L"smooth"_k]({V(0.75), V(0.98), v_p}));
            V v_rim = ((v_minD({v_I}) * V(0.035)) * (V(0.4) + v_e));
            if(V(v_rimA > V(0.01))){
                (v_ctx.at(L"globalAlpha"_k) = v_rimA);
                (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
                v_blobPath({v_ctx, v_cx, v_cy, (v_r + v_rim), v_s0, v_ph});
                v_ctx.invoke(L"fill"_k);
                for(V v_k = V(0); V(v_k < V(6)); (v_k++)){
                    verifyBudget();
                    V v_a = (root[L"r"_k]({v_s0, v_k, V(7)}) * v_TAU);
                    V v_d = ((v_r * (V(1.12) + (V(0.3) * root[L"r"_k]({v_s0, v_k, V(8)})))) + v_rim);
                    V v_rr = ((v_minD({v_I}) * (V(0.008) + (V(0.02) * root[L"r"_k]({v_s0, v_k, V(9)})))) * v_clamp({(v_p * V(4))}));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"arc"_k, {(v_cx + (V(std::cos((v_a).number())) * v_d)), (v_cy + (V(std::sin((v_a).number())) * v_d)), v_rr, V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                }
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            if(V(v_r > V(0.5))){
                v_ctx.invoke(L"save"_k);
                v_blobPath({v_ctx, v_cx, v_cy, v_r, v_s0, v_ph});
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })});
    v_trReg({L"shatterTiles"_v, record({
        {L"name"_k, L"タイル崩落"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args277) mutable -> V {
            V v_rng = args277[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(6), V(9)})}, {L"x"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.7)})}, {L"y"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.6)})}});
        })},
        {L"draw"_k, formula([=](Arguments args278) mutable -> V {
            V v_ctx = args278[0];
            V v_A = args278[1];
            V v_B = args278[2];
            V v_p = args278[3];
            V v_I = args278[4];
            V v_P = args278[5];
            V item279 = v_I;
            V v_cw = item279[L"cw"_k];
            V v_ch = item279[L"ch"_k];
            V v_cell = (maximum({v_cw, v_ch}) / v_P[L"n"_k]);
            V v_cols = V(std::ceil(((v_cw / v_cell)).number()));
            V v_rows = V(std::ceil(((v_ch / v_cell)).number()));
            V v_s0 = (v_I[L"seed"_k] | V(0));
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.3) * (V(1) - v_E[L"outCubic"_k]({v_p}))));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            V v_cx = (v_cw * v_P[L"x"_k]);
            V v_cy = (v_ch * v_P[L"y"_k]);
            V v_D = V(std::hypot((v_cw).number(), (v_ch).number()));
            V v_moving = list({});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            V v_any = V(false);
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_x0 = round(((v_i * v_cw) / v_cols));
                    V v_x1 = round((((v_i + V(1)) * v_cw) / v_cols));
                    V v_y0 = round(((v_j * v_ch) / v_rows));
                    V v_y1 = round((((v_j + V(1)) * v_ch) / v_rows));
                    V v_d = ((((V(0.5) * V(std::hypot(((((v_x0 + v_x1) / V(2)) - v_cx)).number(), ((((v_y0 + v_y1) / V(2)) - v_cy)).number()))) / v_D) * V(1.4)) + (V(0.08) * root[L"r"_k]({v_s0, v_i, v_j, V(3)})));
                    V v_t = v_clamp({((v_p - minimum({V(0.55), v_d})) / V(0.45))});
                    if(V(v_t <= V(0))){
                        v_ctx.invoke(L"rect"_k, {v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0)});
                        (v_any = V(true));
                    }else{
                        v_moving.invoke(L"push"_k, {record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"t"_k, v_t}, {L"i"_k, v_i}, {L"j"_k, v_j}})});
                    }
                }
            }
            if(v_any){
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            }
            v_ctx.invoke(L"restore"_k);
            V v_lw = maximum({V(1), v_lwOf({v_I, V(0.002)})});
            V sourceentry280 = v_moving;
            for(V entry280 : sourceentry280.each()){
                verifyBudget();
                V v_m = entry280;
                V item281 = v_m;
                V v_x0 = item281[L"x0"_k];
                V v_y0 = item281[L"y0"_k];
                V v_x1 = item281[L"x1"_k];
                V v_y1 = item281[L"y1"_k];
                V v_t = item281[L"t"_k];
                V v_i = item281[L"i"_k];
                V v_j = item281[L"j"_k];
                V v_w = (v_x1 - v_x0);
                V v_h = (v_y1 - v_y0);
                V v_a = (V(1) - root[L"smooth"_k]({V(0.7), V(1), v_t}));
                if(V(v_a <= V(0.003))){
                    continue;
                }
                V v_dx = (((root[L"rs"_k]({v_s0, v_i, v_j, V(4)}) * v_cw) * V(0.12)) * v_t);
                V v_dy = ((((v_t * v_t) * V(1.25)) - ((root[L"r"_k]({v_s0, v_i, v_j, V(6)}) * V(0.08)) * v_t)) * v_ch);
                V v_rot = ((root[L"rs"_k]({v_s0, v_i, v_j, V(5)}) * V(70)) * v_t);
                V v_s = (V(1) - (V(0.25) * v_t));
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                v_ctx.invoke(L"translate"_k, {((v_x0 + (v_w / V(2))) + v_dx), ((v_y0 + (v_h / V(2))) + v_dy)});
                v_ctx.invoke(L"rotate"_k, {(v_rot * v_DEG)});
                v_ctx.invoke(L"scale"_k, {v_s, v_s});
                v_ctx.invoke(L"drawImage"_k, {v_A, v_x0, v_y0, v_w, v_h, ((-v_w) / V(2)), ((-v_h) / V(2)), v_w, v_h});
                (v_ctx.at(L"strokeStyle"_k) = L"rgba(0,0,0,0.35)"_v);
                (v_ctx.at(L"lineWidth"_k) = v_lw);
                v_ctx.invoke(L"strokeRect"_k, {((-v_w) / V(2)), ((-v_h) / V(2)), v_w, v_h});
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })});
    v_trReg({L"sliceShift"_v, record({
        {L"name"_k, L"短冊ずらし"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.35)},
        {L"plan"_k, formula([=](Arguments args282) mutable -> V {
            V v_rng = args282[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(5), V(9)})}, {L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"draw"_k, formula([=](Arguments args283) mutable -> V {
            V v_ctx = args283[0];
            V v_A = args283[1];
            V v_B = args283[2];
            V v_p = args283[3];
            V v_I = args283[4];
            V v_P = args283[5];
            V item284 = v_I;
            V v_cw = item284[L"cw"_k];
            V v_ch = item284[L"ch"_k];
            V v_n = v_P[L"n"_k];
            V v_L = (v_P[L"vert"_k] ? v_cw : v_ch);
            V v_M = (v_P[L"vert"_k] ? v_ch : v_cw);
            V v_lw = maximum({V(1), v_lwOf({v_I, V(0.003)})});
            V v_ac = v_tAcc({v_I});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_a0 = round(((v_i * v_L) / v_n));
                V v_a1 = round((((v_i + V(1)) * v_L) / v_n));
                V v_sg = ((v_i % V(2)) ? V(1) : (-V(1)));
                V v_t = v_E[L"inOutCubic"_k]({v_clamp({((v_p - ((v_i / maximum({V(1), (v_n - V(1))})) * V(0.3))) / V(0.7))})});
                V v_o = (round((v_t * v_M)) * v_sg);
                if(v_P[L"vert"_k]){
                    v_part({v_ctx, v_A, v_a0, V(0), (v_a1 - v_a0), v_ch, V(0), v_o});
                    v_part({v_ctx, v_B, v_a0, V(0), (v_a1 - v_a0), v_ch, V(0), (v_o - (v_sg * v_ch))});
                }else{
                    v_part({v_ctx, v_A, V(0), v_a0, v_cw, (v_a1 - v_a0), v_o, V(0)});
                    v_part({v_ctx, v_B, V(0), v_a0, v_cw, (v_a1 - v_a0), (v_o - (v_sg * v_cw)), V(0)});
                }
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(std::pow((v_bell({v_p})).number(), (V(0.7)).number())) * V(0.9)));
            (v_ctx.at(L"fillStyle"_k) = v_ac);
            for(V v_i = V(1); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_a = round(((v_i * v_L) / v_n));
                if(v_P[L"vert"_k]){
                    v_ctx.invoke(L"fillRect"_k, {(v_a - (v_lw / V(2))), V(0), v_lw, v_ch});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {V(0), (v_a - (v_lw / V(2))), v_cw, v_lw});
                }
            }
            return {};
        })}
    })});
    v_trReg({L"cubeTurn"_v, record({
        {L"name"_k, L"キューブ"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(0.45)},
        {L"plan"_k, formula([=](Arguments args285) mutable -> V {
            V v_rng = args285[0];
            return record({{L"dir"_k, (v_rng.invoke(L"chance"_k, {V(0.6)}) ? V(1) : (-V(1)))}});
        })},
        {L"draw"_k, formula([=](Arguments args286) mutable -> V {
            V v_ctx = args286[0];
            V v_A = args286[1];
            V v_B = args286[2];
            V v_p = args286[3];
            V v_I = args286[4];
            V v_P = args286[5];
            V item287 = v_I;
            V v_cw = item287[L"cw"_k];
            V v_ch = item287[L"ch"_k];
            V v_phi = ((v_E[L"inOutCubic"_k]({v_p}) * V(3.141592653589793)) / V(2));
            V v_D = V(3.4);
            V v_f = (v_D - V(1));
            V v_cs = V(std::cos((v_phi).number()));
            V v_sn = V(std::sin((v_phi).number()));
            V v_back = root[L"mix"_k]({root[L"mix"_k]({([&](V t)->V{return bool(t) ? t : v_I[L"sc"_k];})(v_I[L"scPrev"_k])[L"bg"_k], v_I[L"sc"_k][L"bg"_k], v_p}), L"#000000"_v, V(0.55)});
            (v_ctx.at(L"fillStyle"_k) = v_back);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            V v_prj = formula([=](Arguments args288) mutable -> V {
                V v_x = args288[0];
                V v_z = args288[1];
                V v_xr = (((v_x * v_cs) - (v_z * v_sn)) * v_P[L"dir"_k]);
                V v_zr = ((v_x * v_sn) + (v_z * v_cs));
                V v_k = (v_f / (v_D - v_zr));
                return list({((v_cw / V(2)) + (((v_xr * v_k) * v_cw) / V(2))), ((v_k * v_ch) / V(2))});
            });
            V v_face = formula([=](Arguments args289) mutable -> V {
                V v_C = args289[0];
                V v_e0 = args289[1];
                V v_e1 = args289[2];
                V v_shade = args289[3];
                V v_N = (v_I[L"allowFilter"_k] ? V(28) : V(14));
                V v_q0 = v_prj({v_e0[V(0)], v_e0[V(1)]});
                V v_q1 = v_prj({v_e1[V(0)], v_e1[V(1)]});
                if(V(((v_q1[V(0)] - v_q0[V(0)]) * v_P[L"dir"_k]) <= V(0.5))){
                    return V{};
                }
                V v_prev = v_q0;
                for(V v_k = V(1); V(v_k <= v_N); (v_k++)){
                    verifyBudget();
                    V v_u = (v_k / v_N);
                    V v_q = v_prj({root[L"lerp"_k]({v_e0[V(0)], v_e1[V(0)], v_u}), root[L"lerp"_k]({v_e0[V(1)], v_e1[V(1)], v_u})});
                    V v_xa = minimum({v_prev[V(0)], v_q[V(0)]});
                    V v_xb = maximum({v_prev[V(0)], v_q[V(0)]});
                    V v_hh = ((v_prev[V(1)] + v_q[V(1)]) / V(2));
                    V v_su = (V(v_P[L"dir"_k] > V(0)) ? ((v_k - V(1)) / v_N) : (V(1) - (v_k / v_N)));
                    v_ctx.invoke(L"drawImage"_k, {v_C, (v_su * v_cw), V(0), (v_cw / v_N), v_ch, V(std::floor((v_xa).number())), ((v_ch / V(2)) - v_hh), ((V(std::ceil((v_xb).number())) - V(std::floor((v_xa).number()))) + V(1)), (v_hh * V(2))});
                    (v_prev = v_q);
                }
                if(V(v_shade > V(0.005))){
                    (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
                    (v_ctx.at(L"globalAlpha"_k) = v_shade);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {v_q0[V(0)], ((v_ch / V(2)) - v_q0[V(1)])});
                    v_ctx.invoke(L"lineTo"_k, {v_q1[V(0)], ((v_ch / V(2)) - v_q1[V(1)])});
                    v_ctx.invoke(L"lineTo"_k, {v_q1[V(0)], ((v_ch / V(2)) + v_q1[V(1)])});
                    v_ctx.invoke(L"lineTo"_k, {v_q0[V(0)], ((v_ch / V(2)) + v_q0[V(1)])});
                    v_ctx.invoke(L"closePath"_k);
                    v_ctx.invoke(L"fill"_k);
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                }
                return {};
            });
            v_face({v_A, list({(-V(1)), V(1)}), list({V(1), V(1)}), (V(0.55) * (V(1) - v_cs))});
            v_face({v_B, list({V(1), V(1)}), list({V(1), (-V(1))}), (V(0.55) * (V(1) - v_sn))});
            return {};
        })}
    })});
    v_trReg({L"flashCross"_v, record({
        {L"name"_k, L"フラッシュ転換"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.3)},
        {L"plan"_k, formula([=](Arguments args290) mutable -> V {
            V v_rng = args290[0];
            return record({{L"c"_k, (v_rng.invoke(L"chance"_k, {V(0.3)}) ? L"accent"_v : L"white"_v)}});
        })},
        {L"draw"_k, formula([=](Arguments args291) mutable -> V {
            V v_ctx = args291[0];
            V v_A = args291[1];
            V v_B = args291[2];
            V v_p = args291[3];
            V v_I = args291[4];
            V v_P = args291[5];
            V item292 = v_I;
            V v_cw = item292[L"cw"_k];
            V v_ch = item292[L"ch"_k];
            V v_pb = ([&](V t)->V{return bool(t) ? t : v_I[L"sc"_k];})(v_I[L"scPrev"_k])[L"bg"_k];
            V v_light = ([&](V t)->V{return bool(t) ? V(root[L"lum"_k]({v_I[L"sc"_k][L"bg"_k]}) > V(0.62)) : t;})(V(root[L"lum"_k]({v_pb}) > V(0.62)));
            V v_fl = (([&](V t)->V{return bool(t) ? t : v_light;})(V(v_P[L"c"_k] == L"accent"_v)) ? v_tAcc({v_I}) : L"#FFFFFF"_v);
            V v_x = root[L"smooth"_k]({V(0.3), V(0.62), v_p});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            if(V(v_x > V(0))){
                (v_ctx.at(L"globalAlpha"_k) = v_x);
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            V v_a = (V(v_p < V(0.45)) ? v_E[L"inQuad"_k]({(v_p / V(0.45))}) : (V(1) - v_E[L"outCubic"_k]({((v_p - V(0.45)) / V(0.55))})));
            if(V(v_a > V(0.003))){
                (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.92)));
                (v_ctx.at(L"fillStyle"_k) = v_fl);
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            }
            return {};
        })}
    })});
    v_trReg({L"pixelate"_v, record({
        {L"name"_k, L"モザイク転換"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(0.4)},
        {L"plan"_k, formula([=](Arguments args293) mutable -> V {
            V v_rng = args293[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(11), V(17)})}});
        })},
        {L"draw"_k, formula([=](Arguments args294) mutable -> V {
            V v_ctx = args294[0];
            V v_A = args294[1];
            V v_B = args294[2];
            V v_p = args294[3];
            V v_I = args294[4];
            V v_P = args294[5];
            V item295 = v_I;
            V v_cw = item295[L"cw"_k];
            V v_ch = item295[L"ch"_k];
            V v_maxB = (v_minD({v_I}) / v_P[L"k"_k]);
            V v_pix = formula([=](Arguments args296) mutable -> V {
                V v_C = args296[0];
                V v_t = args296[1];
                V v_alpha = args296[2];
                V v_bs = (V(1) + ((v_maxB - V(1)) * v_t));
                if(V(v_alpha <= V(0.003))){
                    return V{};
                }
                (v_ctx.at(L"globalAlpha"_k) = v_alpha);
                if(V(v_bs < V(1.6))){
                    v_ctx.invoke(L"drawImage"_k, {v_C, V(0), V(0)});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    return V{};
                }
                V v_w = maximum({V(1), V(std::ceil(((v_cw / v_bs)).number()))});
                V v_h = maximum({V(1), V(std::ceil(((v_ch / v_bs)).number()))});
                V v_T = v_I.invoke(L"tmp"_k, {v_w, v_h});
                V v_x = v_T.invoke(L"getContext"_k, {L"2d"_v});
                v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
                (v_x.at(L"globalAlpha"_k) = V(1));
                (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
                (v_x.at(L"imageSmoothingEnabled"_k) = V(true));
                v_x.invoke(L"drawImage"_k, {v_C, V(0), V(0), v_w, v_h});
                (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
                (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
                v_ctx.invoke(L"drawImage"_k, {v_T, V(0), V(0), v_w, v_h, V(0), V(0), (v_w * v_bs), (v_h * v_bs)});
                (v_ctx.at(L"imageSmoothingEnabled"_k) = V(true));
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                return {};
            });
            V v_ta = v_E[L"inCubic"_k]({v_clamp({(v_p / V(0.55))})});
            V v_tb = v_E[L"inCubic"_k]({v_clamp({((V(1) - v_p) / V(0.55))})});
            V v_x = root[L"smooth"_k]({V(0.4), V(0.6), v_p});
            v_pix({v_A, v_ta, V(1)});
            v_pix({v_B, v_tb, v_x});
            return {};
        })}
    })});
}
}
