// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_looks
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_looks(V root){
    V v_E = root[L"E"_k];
    V v_PK = L"looks"_v;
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
    V v_alive = formula([=](Arguments args13) mutable -> V {
        V v_it = args13[0];
        V v_amin = fallback(args13[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    V v_colOf = formula([=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        V v_it = args14[1];
        return ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"fg"_k];})(v_it[L"color"_k]);
    });
    V v_addPre = formula([=](Arguments args15) mutable -> V {
        V v_it = args15[0];
        V v_f = args15[1];
        V v_p = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_p ? formula([=](Arguments args16) mutable -> V {
            V v_e = args16[0];
            V v_i = args16[1];
            v_p({v_e, v_i});
            v_f({v_e, v_i});
            return {};
        }) : v_f));
        return {};
    });
    V v_addPost = formula([=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_f = args17[1];
        V v_p = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_p ? formula([=](Arguments args18) mutable -> V {
            V v_e = args18[0];
            V v_i = args18[1];
            V v_b = args18[2];
            v_p({v_e, v_i, v_b});
            v_f({v_e, v_i, v_b});
            return {};
        }) : v_f));
        return {};
    });
    V v_sized = formula([=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_env = args19[1];
        V v_f = args19[2];
        v_f({v_it, v_env});
        v_addPre({v_it, formula([=](Arguments args20) mutable -> V {
            V v_e = args20[0];
            V v_i = args20[1];
            return v_f({v_i, v_e});
        })});
        return {};
    });
    V v_inP = formula([=](Arguments args21) mutable -> V {
        V v_env = args21[0];
        V v_it = args21[1];
        V v_d = args21[2];
        V v_len = args21[3];
        return v_clamp({(((v_env[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k])) - v_d) / v_len)});
    });
    V v_glyphN = formula([=](Arguments args22) mutable -> V {
        V v_t = args22[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t))}).invoke(L"filter"_k, {formula([&](Arguments args23) mutable -> V {
            V v_c = args23[0];
            return v_c.invoke(L"trim"_k);
        })})[L"length"_k];
    });
    V v_inPieces = formula([=](Arguments args24) mutable -> V {
        V v_env = args24[0];
        V v_it = args24[1];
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
    V v_withFx = formula([=](Arguments args25) mutable -> V {
        V v_env = args25[0];
        V v_it = args25[1];
        V v_fn = args25[2];
        V v_local = fallback(args25[3], V(true));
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
        {OnExit cleanup31{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            if(([&](V t)->V{return bool(t) ? v_it[L"vbands"_k][L"length"_k] : t;})(v_it[L"vbands"_k])){
                V sourceentry27 = v_it[L"vbands"_k];
                for(V entry27 : sourceentry27.each()){
                    verifyBudget();
                    V item28 = entry27;
                    V v_x0 = item28[0u];
                    V v_x1 = item28[1u];
                    V v_dy = item28[2u];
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
                    V sourceentry29 = v_it[L"bands"_k];
                    for(V entry29 : sourceentry29.each()){
                        verifyBudget();
                        V item30 = entry29;
                        V v_y0 = item30[0u];
                        V v_y1 = item30[1u];
                        V v_dx = item30[2u];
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
    V v_lineSpans = formula([=](Arguments args32) mutable -> V {
        V v_it = args32[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_map = cache();
        V sourceentry33 = v_lay;
        for(V entry33 : sourceentry33.each()){
            verifyBudget();
            V v_g = entry33;
            if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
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
                v_map.invoke(L"set"_k, {v_g[L"li"_k], record({{L"li"_k, v_g[L"li"_k]}, {L"a0"_k, v_a0}, {L"a1"_k, v_a1}, {L"c"_k, (v_it[L"vertical"_k] ? (v_g[L"x"_k] * v_sx) : (v_g[L"y"_k] * v_sy))}})});
            }else{
                (v_L.at(L"a0"_k) = minimum({v_L[L"a0"_k], v_a0}));
                (v_L.at(L"a1"_k) = maximum({v_L[L"a1"_k], v_a1}));
            }
        }
        return flatten({v_map.invoke(L"values"_k)});
    });
    V v_glyphList = formula([=](Arguments args34) mutable -> V {
        V v_it = args34[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry35 = v_lay;
        for(V entry35 : sourceentry35.each()){
            verifyBudget();
            V v_g = entry35;
            if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                continue;
            }
            V v_c = (v_it[L"charFn"_k] ? v_it.invoke(L"charFn"_k, {v_g[L"i"_k], v_g, v_lay[L"N"_k]}) : V(nullptr));
            if(([&](V t)->V{return bool(t) ? v_c[L"hide"_k] : t;})(v_c)){
                continue;
            }
            v_out.invoke(L"push"_k, {record({{L"g"_k, v_g}, {L"x"_k, ((v_g[L"x"_k] * v_sx) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dx"_k] : t;})(v_c)))}, {L"y"_k, ((v_g[L"y"_k] * v_sy) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dy"_k] : t;})(v_c)))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}, {L"s"_k, (([&](V t)->V{return bool(t) ? V((v_c[L"s"_k]).present()) : t;})(v_c) ? v_c[L"s"_k] : V(1))}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"rot"_k] : t;})(v_c))}, {L"a"_k, (([&](V t)->V{return bool(t) ? V((v_c[L"a"_k]).present()) : t;})(v_c) ? v_c[L"a"_k] : V(1))}})});
        }
        return v_out;
    });
    V v_lineFracs = formula([=](Arguments args36) mutable -> V {
        V v_it = args36[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_ext = cache();
        V v_fr = list({});
        V sourceentry37 = v_lay;
        for(V entry37 : sourceentry37.each()){
            verifyBudget();
            V v_g = entry37;
            V v_p = (v_it[L"vertical"_k] ? v_g[L"y"_k] : v_g[L"x"_k]);
            V v_h = ((v_it[L"vertical"_k] ? v_g[L"h"_k] : v_g[L"w"_k]) / V(2));
            V v_e = ([&](V t)->V{return bool(t) ? t : record({{L"a"_k, V(1000000000)}, {L"b"_k, (-V(1000000000))}});})(v_ext.invoke(L"get"_k, {v_g[L"li"_k]}));
            (v_e.at(L"a"_k) = minimum({v_e[L"a"_k], (v_p - v_h)}));
            (v_e.at(L"b"_k) = maximum({v_e[L"b"_k], (v_p + v_h)}));
            v_ext.invoke(L"set"_k, {v_g[L"li"_k], v_e});
        }
        V sourceentry38 = v_lay;
        for(V entry38 : sourceentry38.each()){
            verifyBudget();
            V v_g = entry38;
            V v_e = v_ext.invoke(L"get"_k, {v_g[L"li"_k]});
            V v_p = (v_it[L"vertical"_k] ? v_g[L"y"_k] : v_g[L"x"_k]);
            (v_fr.at(v_g[L"i"_k]) = ((v_p - v_e[L"a"_k]) / maximum({V(1), (v_e[L"b"_k] - v_e[L"a"_k])})));
        }
        return v_fr;
    });
    v_reg({L"treat"_v, L"outline"_v, record({
        {L"name"_k, L"袋文字"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(1.2)},
        {L"plan"_k, formula([=](Arguments args39) mutable -> V {
            V v_rng = args39[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.022), V(0.038)})}});
        })},
        {L"apply"_k, formula([=](Arguments args40) mutable -> V {
            V v_env = args40[0];
            V v_it = args40[1];
            V v_P = args40[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it, V(0.5)})))){
                return V{};
            }
            (v_it.at(L"strokeColor"_k) = v_colOf({v_env, v_it}));
            (v_it.at(L"fill"_k) = V(false));
            v_sized({v_it, v_env, formula([=](Arguments args41) mutable -> V {
                V v_i = args41[0];
                (v_i.at(L"stroke"_k) = maximum({V(1.4), (v_i[L"size"_k] * ([&](V t)->V{return bool(t) ? t : V(0.03);})(v_P[L"k"_k]))}));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"outlineFill"_v, record({
        {L"name"_k, L"縁取り"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args42) mutable -> V {
            V v_rng = args42[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.075), V(0.12)})}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}});
        })},
        {L"apply"_k, formula([=](Arguments args43) mutable -> V {
            V v_env = args43[0];
            V v_it = args43[1];
            V v_P = args43[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            (v_it.at(L"strokeColor"_k) = (V(v_P[L"c"_k] == V(2)) ? v_firstOK({list({v_sc[L"accent2"_k], v_sc[L"accent"_k]}), formula([=](Arguments args44) mutable -> V {
                V v_c = args44[0];
                return V(v_ctr({v_c, v_col}) >= V(1.8));
            }), v_accentFor({v_sc, v_col, V(1.8)})}) : v_accentFor({v_sc, v_col, V(1.8)})));
            (v_it.at(L"strokeUnder"_k) = V(true));
            v_sized({v_it, v_env, formula([=](Arguments args45) mutable -> V {
                V v_i = args45[0];
                (v_i.at(L"stroke"_k) = maximum({V(2), (v_i[L"size"_k] * ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"k"_k]))}));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"doubleOutline"_v, record({
        {L"name"_k, L"二重縁"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args46) mutable -> V {
            V v_rng = args46[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.09)})}, {L"b"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.11)})}});
        })},
        {L"apply"_k, formula([=](Arguments args47) mutable -> V {
            V v_env = args47[0];
            V v_it = args47[1];
            V v_P = args47[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_ring = v_accentFor({v_sc, v_col, V(1.6)});
            V v_gap = (([&](V t)->V{return bool(t) ? V(v_ctr({v_sc[L"bg"_k], v_ring}) >= V(1.3)) : t;})(V(v_ctr({v_sc[L"bg"_k], v_col}) >= V(1.5))) ? v_sc[L"bg"_k] : v_best({list({v_sc[L"ink"_k], v_sc[L"fg"_k], L"#000000"_v, L"#FFFFFF"_v}), v_ring}));
            (v_it.at(L"strokeColor"_k) = v_gap);
            (v_it.at(L"strokeUnder"_k) = V(true));
            v_sized({v_it, v_env, formula([=](Arguments args48) mutable -> V {
                V v_i = args48[0];
                (v_i.at(L"stroke"_k) = maximum({V(2), (v_i[L"size"_k] * v_P[L"a"_k])}));
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args49) mutable -> V {
                V v_e = args49[0];
                V v_i = args49[1];
                V v_c = assign({record(), v_i, record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"fill"_k, V(false)}, {L"strokeUnder"_k, V(false)}, {L"strokeDash"_k, V(nullptr)}, {L"stroke"_k, maximum({V(4), (v_i[L"size"_k] * (v_P[L"a"_k] + v_P[L"b"_k]))})}, {L"strokeColor"_k, v_ring}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}})});
                v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    return root[L"drawItem"_k]({v_e, v_c});
                }), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"extrude"_v, record({
        {L"name"_k, L"立体"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args51) mutable -> V {
            V v_rng = args51[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.09), V(0.13)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), V(0.55)})})})}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}});
        })},
        {L"apply"_k, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_it = args52[1];
            V v_P = args52[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_N = v_glyphN({v_it[L"text"_k]});
            V v_base = (v_P[L"c"_k] ? v_firstOK({list({v_sc[L"ink"_k], v_sc[L"accent2"_k]}), formula([=](Arguments args53) mutable -> V {
                V v_c = args53[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.4)) : t;})(V(v_ctr({v_c, v_col}) >= V(1.6)));
            }), v_accentFor({v_sc, v_col, V(1.6)})}) : v_accentFor({v_sc, v_col, V(1.6)}));
            V v_ec = root[L"mix"_k]({v_base, L"#000000"_v, (v_isDark({v_sc[L"bg"_k]}) ? V(0.3) : V(0.2))});
            v_sized({v_it, v_env, formula([=](Arguments args54) mutable -> V {
                V v_i = args54[0];
                V v_L = (v_i[L"size"_k] * v_P[L"d"_k]);
                (v_i.at(L"extrude"_k) = record({{L"n"_k, v_clamp({round((v_L / V(2.5))), V(4), (V(v_N > V(10)) ? V(12) : V(22))})}, {L"dx"_k, (v_P[L"dir"_k][V(0)] * v_L)}, {L"dy"_k, (v_P[L"dir"_k][V(1)] * v_L)}, {L"color"_k, v_ec}}));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"longShadow"_v, record({
        {L"name"_k, L"長い影"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args55) mutable -> V {
            V v_rng = args55[0];
            return record({{L"L"_k, v_rng.invoke(L"range"_k, {V(0.35), V(0.65)})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(45), V(45), V(35), V(60), V(135)})})}});
        })},
        {L"apply"_k, formula([=](Arguments args56) mutable -> V {
            V v_env = args56[0];
            V v_it = args56[1];
            V v_P = args56[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_N = v_glyphN({v_it[L"text"_k]});
            V v_sh = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_accentFor({v_sc, v_col, V(1.5)}), V(0.5)}) : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.28)}));
            V v_ca = V(std::cos(((v_P[L"ang"_k] * v_DEG)).number()));
            V v_sa = V(std::sin(((v_P[L"ang"_k] * v_DEG)).number()));
            v_sized({v_it, v_env, formula([=](Arguments args57) mutable -> V {
                V v_i = args57[0];
                V v_L = (v_i[L"size"_k] * v_P[L"L"_k]);
                (v_i.at(L"extrude"_k) = record({{L"n"_k, v_clamp({round((v_L / maximum({V(2), (v_i[L"size"_k] * V(0.018))}))), V(10), (V(v_N > V(10)) ? V(14) : V(24))})}, {L"dx"_k, (v_ca * v_L)}, {L"dy"_k, (v_sa * v_L)}, {L"color"_k, v_sh}, {L"fade"_k, V(true)}, {L"a"_k, V(0.9)}}));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hardShadow"_v, record({
        {L"name"_k, L"ずらし影"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args58) mutable -> V {
            V v_rng = args58[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.085)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({list({V(1), V(1)}), list({V(1), V(1)}), list({(-V(1)), V(1)}), list({V(1), (-V(1))}), list({V(0.45), V(1)})})})}});
        })},
        {L"apply"_k, formula([=](Arguments args59) mutable -> V {
            V v_env = args59[0];
            V v_it = args59[1];
            V v_P = args59[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sh = v_accentFor({v_env[L"sc"_k], v_colOf({v_env, v_it}), V(1.6)});
            v_sized({v_it, v_env, formula([=](Arguments args60) mutable -> V {
                V v_i = args60[0];
                V v_L = (v_i[L"size"_k] * v_P[L"d"_k]);
                (v_i.at(L"extrude"_k) = record({{L"n"_k, V(1)}, {L"dx"_k, (v_P[L"dir"_k][V(0)] * v_L)}, {L"dy"_k, (v_P[L"dir"_k][V(1)] * v_L)}, {L"color"_k, v_sh}}));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"softShadow"_v, record({
        {L"name"_k, L"ぼかし影"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args61) mutable -> V {
            V v_rng = args61[0];
            return record({{L"b"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.14)})}, {L"dy"_k, v_rng.invoke(L"range"_k, {V(0.03), V(0.07)})}});
        })},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_P = args62[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_c = (v_isDark({v_sc[L"bg"_k]}) ? root[L"rgba"_k]({root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], V(0.45)}), V(0.75)}) : root[L"rgba"_k]({root[L"mix"_k]({v_sc[L"fg"_k], L"#000000"_v, V(0.5)}), V(0.36)}));
            v_sized({v_it, v_env, formula([=](Arguments args63) mutable -> V {
                V v_i = args63[0];
                (v_i.at(L"shadow"_k) = record({{L"color"_k, v_c}, {L"blur"_k, (v_i[L"size"_k] * v_P[L"b"_k])}, {L"dx"_k, (v_i[L"size"_k] * V(0.02))}, {L"dy"_k, (v_i[L"size"_k] * v_P[L"dy"_k])}}));
                return {};
            })});
            return {};
        })}
    })});
    V v_HALO = record();
    V v_haloCv = formula([=](Arguments args64) mutable -> V {
        V v_k = args64[0];
        V v_w = args64[1];
        V v_h = args64[2];
        V v_c = v_HALO[v_k];
        if(V(!v_c)){
            (v_c = (v_HALO.at(v_k) = makeCanvas()));
            (v_c.at(L"width"_k) = (v_c.at(L"height"_k) = V(64)));
        }
        if(([&](V t)->V{return bool(t) ? t : V(v_c[L"height"_k] < v_h);})(V(v_c[L"width"_k] < v_w))){
            (v_c.at(L"width"_k) = maximum({v_c[L"width"_k], v_w}));
            (v_c.at(L"height"_k) = maximum({v_c[L"height"_k], v_h}));
        }
        return v_c;
    });
    V v_halo = formula([=](Arguments args65) mutable -> V {
        V v_e = args65[0];
        V v_i = args65[1];
        V v_col = args65[2];
        V v_b = args65[3];
        V v_dk = args65[4];
        V v_m = root[L"measure"_k]({v_i});
        V v_s = v_i[L"size"_k];
        V v_hw0 = (v_m[L"w"_k] / V(2));
        V v_hh0 = (v_m[L"h"_k] / V(2));
        V v_cx = v_i[L"x"_k];
        V v_cy = v_i[L"y"_k];
        if(v_i[L"vertical"_k]){
            if(V(v_i[L"align"_k] == L"left"_v)){
                (v_cy += v_hh0);
            }
        }else{
            if(V(v_i[L"align"_k] == L"left"_v)){
                (v_cx += v_hw0);
            }else{
                if(V(v_i[L"align"_k] == L"right"_v)){
                    (v_cx -= v_hw0);
                }
            }
        }
        V v_hw = v_hw0;
        V v_hh = v_hh0;
        if(v_i[L"rot"_k]){
            V v_r = V(std::hypot((v_hw0).number(), (v_hh0).number()));
            V v_a = (v_i[L"rot"_k] * v_DEG);
            V v_dx = (v_cx - v_i[L"x"_k]);
            V v_dy = (v_cy - v_i[L"y"_k]);
            (v_cx = ((v_i[L"x"_k] + (v_dx * V(std::cos((v_a).number())))) - (v_dy * V(std::sin((v_a).number())))));
            (v_cy = ((v_i[L"y"_k] + (v_dx * V(std::sin((v_a).number())))) + (v_dy * V(std::cos((v_a).number())))));
            (v_hw = (v_hh = v_r));
        }
        V v_pad = (((v_s * v_b) * V(2.2)) + (v_s * V(0.1)));
        V v_x0 = ((v_cx - v_hw) - v_pad);
        V v_y0 = ((v_cy - v_hh) - v_pad);
        V v_Wd = ((v_hw + v_pad) * V(2));
        V v_Hd = ((v_hh + v_pad) * V(2));
        V v_q = minimum({(([&](V t)->V{return bool(t) ? t : V(1);})(v_e[L"scale"_k]) * V(0.25)), (V(900) / maximum({v_Wd, v_Hd}))});
        V v_wp = maximum({V(2), V(std::ceil(((v_Wd * v_q)).number()))});
        V v_hp = maximum({V(2), V(std::ceil(((v_Hd * v_q)).number()))});
        V v_A = v_haloCv({L"a"_v, v_wp, v_hp});
        V v_B = v_haloCv({L"b"_v, v_wp, v_hp});
        V v_ax = v_A.invoke(L"getContext"_k, {L"2d"_v});
        V v_bx = v_B.invoke(L"getContext"_k, {L"2d"_v});
        v_ax.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
        v_ax.invoke(L"clearRect"_k, {V(0), V(0), (v_wp + V(2)), (v_hp + V(2))});
        v_ax.invoke(L"setTransform"_k, {v_q, V(0), V(0), v_q, ((-v_x0) * v_q), ((-v_y0) * v_q)});
        V v_c = assign({record(), v_i, record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}, {L"dash"_k, V(nullptr)}, {L"strokeDash"_k, V(nullptr)}, {L"blur"_k, V(0)}, {L"blend"_k, V(nullptr)}, {L"alpha"_k, V(1)}, {L"fill"_k, V(true)}, {L"color"_k, v_col}, {L"strokeColor"_k, v_col}, {L"stroke"_k, (v_s * V(0.07))}, {L"strokeUnder"_k, V(false)}, {L"_lay"_k, V(nullptr)}})});
        root[L"drawItem"_k]({record({{L"ctx"_k, v_ax}, {L"pass"_k, L"main"_v}, {L"scale"_k, v_q}, {L"allowFilter"_k, V(false)}}), v_c});
        v_bx.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
        v_bx.invoke(L"clearRect"_k, {V(0), V(0), (v_wp + V(2)), (v_hp + V(2))});
        (v_bx.at(L"filter"_k) = (L"blur("_v + string(maximum({V(1), (((v_s * v_b) * v_q) * V(0.9))}).invoke(L"toFixed"_k, {V(1)})) + L"px)"_v));
        v_bx.invoke(L"drawImage"_k, {v_A, V(0), V(0), v_wp, v_hp, V(0), V(0), v_wp, v_hp});
        (v_bx.at(L"filter"_k) = L"none"_v);
        V v_ctx = v_e[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * (v_dk ? V(1) : V(0.75))));
        if(v_dk){
            (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
        }
        v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0), v_wp, v_hp, v_x0, v_y0, v_Wd, v_Hd});
        if(v_dk){
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0), v_wp, v_hp, v_x0, v_y0, v_Wd, v_Hd});
        }
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    v_reg({L"treat"_v, L"glow"_v, record({
        {L"name"_k, L"発光"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args66) mutable -> V {
            V v_rng = args66[0];
            return record({{L"b"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.26)})}, {L"self"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args67) mutable -> V {
            V v_env = args67[0];
            V v_it = args67[1];
            V v_P = args67[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_gc = (v_dk ? v_firstOK({(v_P[L"self"_k] ? list({v_col, v_sc[L"accent"_k], v_sc[L"accent2"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_col})), formula([=](Arguments args68) mutable -> V {
                V v_c = args68[0];
                return V(root[L"lum"_k]({v_c}) > (root[L"lum"_k]({v_sc[L"bg"_k]}) + V(0.2)));
            }), v_col}) : v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}), formula([=](Arguments args69) mutable -> V {
                V v_c = args69[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_col}) >= V(1.4)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"lum"_k]({v_c}) > V(0.08)) : t;})(V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2))));
            }), v_col}));
            V v_small = formula([=](Arguments args70) mutable -> V {
                V v_i = args70[0];
                return V(v_i[L"size"_k] < (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.09)));
            });
            v_sized({v_it, v_env, formula([=](Arguments args71) mutable -> V {
                V v_i = args71[0];
                V v_e = args71[1];
                (v_i.at(L"shadow"_k) = (([&](V t)->V{return bool(t) ? V(!v_small({v_i})) : t;})(v_e[L"allowFilter"_k]) ? V(nullptr) : record({{L"color"_k, root[L"rgba"_k]({v_gc, V(0.95)})}, {L"blur"_k, ((v_i[L"size"_k] * v_P[L"b"_k]) * V(0.6))}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}})));
                return {};
            })});
            v_addPre({v_it, formula([=](Arguments args72) mutable -> V {
                V v_e = args72[0];
                V v_i = args72[1];
                if(([&](V t)->V{return bool(t) ? V(!v_small({v_i})) : t;})(([&](V t)->V{return bool(t) ? v_e[L"allowFilter"_k] : t;})(V(v_e[L"pass"_k] == L"main"_v)))){
                    v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                        return v_halo({v_e, v_i, v_gc, (v_P[L"b"_k] * (V(0.9) + (V(0.1) * V(std::sin(((v_e[L"ltb"_k] * V(3.2))).number()))))), v_dk});
                    }), V(false)});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"marker"_v, record({
        {L"name"_k, L"マーカー"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args74) mutable -> V {
            V v_rng = args74[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"box"_v, L"box"_v, L"skew"_v, L"half"_v})})}, {L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(1)})}});
        })},
        {L"apply"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V v_it = args75[1];
            V v_P = args75[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_half = V(v_P[L"v"_k] == L"half"_v);
            V v_box = (v_half ? root[L"fitContrast"_k]({v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), formula([=](Arguments args76) mutable -> V {
                V v_c = args76[0];
                return V(v_ctr({v_c, v_col}) >= V(2));
            }), v_sc[L"accent"_k]}), v_col, V(2.2)}) : v_firstOK({(v_P[L"c"_k] ? list({v_sc[L"accent2"_k], v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]})), formula([=](Arguments args77) mutable -> V {
                V v_c = args77[0];
                return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2.2));
            }), v_sc[L"fg"_k]}));
            V v_tc = (v_half ? v_col : v_textOn({v_box, v_col, v_sc}));
            V v_prog = formula([=](Arguments args78) mutable -> V {
                V v_e = args78[0];
                V v_li = args78[1];
                return list({v_E[L"inCubic"_k]({v_e[L"pOut"_k]}), v_E[L"outExpo"_k]({v_inP({v_e, v_it, (v_li * V(0.07)), V(0.32)})})});
            });
            if(V(v_tc != v_col)){
                V v_fr = v_lineFracs({v_it});
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args79) mutable -> V {
                    V v_gi = args79[0];
                    V v_g = args79[1];
                    V item80 = v_prog({v_env, v_g[L"li"_k]});
                    V v_o = item80[0u];
                    V v_q = item80[1u];
                    V v_f = ([&](V t)->V{return t.present() ? t : V(0.5);})(v_fr[v_gi]);
                    return (([&](V t)->V{return bool(t) ? V(v_f <= v_q) : t;})(V(v_f >= v_o)) ? record({{L"color"_k, v_tc}}) : V(nullptr));
                })});
            }
            v_addPre({v_it, formula([=](Arguments args81) mutable -> V {
                V v_e = args81[0];
                V v_i = args81[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_s = v_i[L"size"_k];
                    V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]);
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V sourceentry83 = v_lineSpans({v_i});
                    for(V entry83 : sourceentry83.each()){
                        verifyBudget();
                        V v_L = entry83;
                        V item84 = v_prog({v_e, v_L[L"li"_k]});
                        V v_o = item84[0u];
                        V v_q = item84[1u];
                        if(([&](V t)->V{return bool(t) ? t : V(v_o >= V(1));})(V(v_q <= V(0)))){
                            continue;
                        }
                        V v_pad = (v_s * V(0.14));
                        V v_a0 = (v_L[L"a0"_k] - v_pad);
                        V v_len = ((v_L[L"a1"_k] + v_pad) - v_a0);
                        V v_p0 = (v_a0 + (v_len * v_o));
                        V v_p1 = (v_a0 + (v_len * v_q));
                        if(V((v_p1 - v_p0) < V(1))){
                            continue;
                        }
                        V v_th = ((v_s * (v_i[L"vertical"_k] ? v_sx : v_sy)) * (v_half ? V(0.52) : V(1.08)));
                        V v_c0 = (v_half ? (v_L[L"c"_k] + ((v_s * (v_i[L"vertical"_k] ? v_sx : v_sy)) * V(0.02))) : (v_L[L"c"_k] - (v_th / V(2))));
                        if(V(!v_i[L"vertical"_k])){
                            if(V(v_P[L"v"_k] == L"skew"_v)){
                                V v_k = (v_th * V(0.22));
                                v_e.invoke(L"poly"_k, {list({list({(v_p0 + v_k), v_c0}), list({(v_p1 + v_k), v_c0}), list({(v_p1 - v_k), (v_c0 + v_th)}), list({(v_p0 - v_k), (v_c0 + v_th)})}), v_box, v_a, V(true)});
                            }else{
                                v_e.invoke(L"rect"_k, {v_p0, v_c0, (v_p1 - v_p0), v_th, v_box, (v_half ? (v_a * V(0.92)) : v_a), V(true)});
                            }
                        }else{
                            if(V(v_P[L"v"_k] == L"skew"_v)){
                                V v_k = (v_th * V(0.22));
                                v_e.invoke(L"poly"_k, {list({list({v_c0, (v_p0 - v_k)}), list({(v_c0 + v_th), (v_p0 + v_k)}), list({(v_c0 + v_th), (v_p1 + v_k)}), list({v_c0, (v_p1 - v_k)})}), v_box, v_a, V(true)});
                            }else{
                                v_e.invoke(L"rect"_k, {v_c0, v_p0, v_th, (v_p1 - v_p0), v_box, (v_half ? (v_a * V(0.92)) : v_a), V(true)});
                            }
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"underline"_v, record({
        {L"name"_k, L"下線"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args85) mutable -> V {
            V v_rng = args85[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"bar"_v, L"double"_v, L"wave"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.075)})}});
        })},
        {L"apply"_k, formula([=](Arguments args86) mutable -> V {
            V v_env = args86[0];
            V v_it = args86[1];
            V v_P = args86[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_glyphN({v_it[L"text"_k]}) < V(2));})(V(!v_alive({v_it, V(0.9)})))){
                return V{};
            }
            V v_lc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            v_addPost({v_it, formula([=](Arguments args87) mutable -> V {
                V v_e = args87[0];
                V v_i = args87[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_s = v_i[L"size"_k];
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_o = v_E[L"inCubic"_k]({v_e[L"pOut"_k]});
                    V v_cross = (v_s * (v_i[L"vertical"_k] ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                    v_lineSpans({v_i}).invoke(L"forEach"_k, {formula([&](Arguments args89) mutable -> V {
                        V v_L = args89[0];
                        V v_k = args89[1];
                        V v_q = v_E[L"outExpo"_k]({v_inP({v_e, v_i, (V(0.08) + (v_k * V(0.08))), V(0.45)})});
                        if(([&](V t)->V{return bool(t) ? t : V(v_o >= V(1));})(V(v_q <= V(0)))){
                            return V{};
                        }
                        V v_a0 = (v_L[L"a0"_k] - (v_s * V(0.04)));
                        V v_len = ((v_L[L"a1"_k] + (v_s * V(0.04))) - v_a0);
                        V v_p0 = (v_a0 + (v_len * v_o));
                        V v_p1 = (v_a0 + (v_len * v_q));
                        if(V((v_p1 - v_p0) < V(1))){
                            return V{};
                        }
                        V v_off = (v_L[L"c"_k] + (v_cross * V(0.6)));
                        V v_th = maximum({V(2), (v_s * v_P[L"k"_k])});
                        V v_pt = formula([=](Arguments args90) mutable -> V {
                            V v_u = args90[0];
                            V v_d = args90[1];
                            return (v_i[L"vertical"_k] ? list({(v_off + v_d), v_u}) : list({v_u, (v_off + v_d)}));
                        });
                        if(V(v_P[L"v"_k] == L"wave"_v)){
                            V v_pts = list({});
                            V v_wl = (v_s * V(0.32));
                            V v_m = minimum({V(160), (V(std::ceil((((v_p1 - v_p0) / (v_wl / V(8)))).number())) + V(1))});
                            for(V v_j = V(0); V(v_j < v_m); (v_j++)){
                                verifyBudget();
                                V v_u = (v_p0 + (((v_p1 - v_p0) * v_j) / (v_m - V(1))));
                                v_pts.invoke(L"push"_k, {v_pt({v_u, ((V(std::sin(((((v_u - v_a0) / v_wl) * v_TAU)).number())) * v_th) * V(0.7))})});
                            }
                            v_e.invoke(L"line"_k, {v_pts, v_lc, (v_th * V(0.75)), v_a, V(false)});
                        }else{
                            if(V(v_P[L"v"_k] == L"double"_v)){
                                v_e.invoke(L"line"_k, {list({v_pt({v_p0, ((-v_th) * V(0.55))}), v_pt({v_p1, ((-v_th) * V(0.55))})}), v_lc, (v_th * V(0.42)), v_a, V(false)});
                                v_e.invoke(L"line"_k, {list({v_pt({v_p0, (v_th * V(0.55))}), v_pt({v_p1, (v_th * V(0.55))})}), v_lc, (v_th * V(0.42)), v_a, V(false)});
                            }else{
                                v_e.invoke(L"line"_k, {list({v_pt({v_p0, V(0)}), v_pt({v_p1, V(0)})}), v_lc, v_th, v_a, V(false)});
                            }
                        }
                        return {};
                    })});
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"strike"_v, record({
        {L"name"_k, L"取り消し線"_v},
        {L"tags"_k, list({L"glitch"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args91) mutable -> V {
            V v_rng = args91[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"one"_v, L"one"_v, L"two"_v})})}, {L"ang"_k, v_rng.invoke(L"range"_k, {(-V(4)), V(4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.085)})}});
        })},
        {L"apply"_k, formula([=](Arguments args92) mutable -> V {
            V v_env = args92[0];
            V v_it = args92[1];
            V v_P = args92[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_lc = v_accentFor({v_sc, v_colOf({v_env, v_it}), V(1.8)});
            v_addPost({v_it, formula([=](Arguments args93) mutable -> V {
                V v_e = args93[0];
                V v_i = args93[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_s = v_i[L"size"_k];
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_o = v_E[L"inCubic"_k]({v_e[L"pOut"_k]});
                    V v_ctx = v_e[L"ctx"_k];
                    v_lineSpans({v_i}).invoke(L"forEach"_k, {formula([&](Arguments args95) mutable -> V {
                        V v_L = args95[0];
                        V v_k = args95[1];
                        V v_q = v_E[L"outExpo"_k]({v_inP({v_e, v_i, ((v_e[L"cut"_k][L"inDur"_k] * V(0.7)) + (v_k * V(0.1))), V(0.3)})});
                        if(([&](V t)->V{return bool(t) ? t : V(v_o >= V(1));})(V(v_q <= V(0)))){
                            return V{};
                        }
                        V v_a0 = (v_L[L"a0"_k] - (v_s * V(0.08)));
                        V v_len = ((v_L[L"a1"_k] + (v_s * V(0.08))) - v_a0);
                        V v_p0 = (v_a0 + (v_len * v_o));
                        V v_p1 = (v_a0 + (v_len * v_q));
                        if(V((v_p1 - v_p0) < V(1))){
                            return V{};
                        }
                        V v_th = maximum({V(2), (v_s * v_P[L"k"_k])});
                        V v_mid = ((v_L[L"a0"_k] + v_L[L"a1"_k]) / V(2));
                        v_ctx.invoke(L"save"_k);
                        if(v_i[L"vertical"_k]){
                            v_ctx.invoke(L"translate"_k, {v_L[L"c"_k], v_mid});
                            v_ctx.invoke(L"rotate"_k, {(v_P[L"ang"_k] * v_DEG)});
                        }else{
                            v_ctx.invoke(L"translate"_k, {v_mid, (v_L[L"c"_k] + (v_s * V(0.02)))});
                            v_ctx.invoke(L"rotate"_k, {(v_P[L"ang"_k] * v_DEG)});
                        }
                        V v_pt = formula([=](Arguments args96) mutable -> V {
                            V v_u = args96[0];
                            V v_d = args96[1];
                            return (v_i[L"vertical"_k] ? list({v_d, (v_u - v_mid)}) : list({(v_u - v_mid), v_d}));
                        });
                        if(V(v_P[L"v"_k] == L"two"_v)){
                            v_e.invoke(L"line"_k, {list({v_pt({v_p0, ((-v_th) * V(0.8))}), v_pt({v_p1, ((-v_th) * V(0.8))})}), v_lc, (v_th * V(0.6)), v_a, V(true)});
                            v_e.invoke(L"line"_k, {list({v_pt({v_p0, (v_th * V(0.8))}), v_pt({v_p1, (v_th * V(0.8))})}), v_lc, (v_th * V(0.6)), v_a, V(true)});
                        }else{
                            v_e.invoke(L"line"_k, {list({v_pt({v_p0, V(0)}), v_pt({v_p1, V(0)})}), v_lc, v_th, v_a, V(true)});
                        }
                        v_ctx.invoke(L"restore"_k);
                        return {};
                    })});
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"boxed"_v, record({
        {L"name"_k, L"箱組"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args97) mutable -> V {
            V v_rng = args97[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"solid"_v, L"solid"_v, L"alt"_v, L"frame"_v})})}});
        })},
        {L"apply"_k, formula([=](Arguments args98) mutable -> V {
            V v_env = args98[0];
            V v_it = args98[1];
            V v_P = args98[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_frame = V(v_P[L"v"_k] == L"frame"_v);
            V v_off = (v_it[L"mi"_k] | V(0));
            V v_boxA = v_firstOK({list({v_sc[L"ink"_k], v_sc[L"fg"_k], v_sc[L"accent"_k]}), formula([=](Arguments args99) mutable -> V {
                V v_c = args99[0];
                return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2.2));
            }), v_sc[L"fg"_k]});
            V v_boxB = (V(v_P[L"v"_k] == L"alt"_v) ? v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), formula([=](Arguments args100) mutable -> V {
                V v_c = args100[0];
                return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.8)) : t;})(V(v_ctr({v_c, v_boxA}) >= V(1.5)));
            }), v_boxA}) : v_boxA);
            V v_tcA = (v_frame ? v_col : v_textOn({v_boxA, v_sc[L"bg"_k], v_sc}));
            V v_tcB = (v_frame ? v_col : v_textOn({v_boxB, v_sc[L"bg"_k], v_sc}));
            V v_qOf = formula([=](Arguments args101) mutable -> V {
                V v_e = args101[0];
                V v_gi = args101[1];
                return (v_E[L"outBack"_k]({v_clamp({(((v_e[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k])) - (v_gi * V(0.035))) / V(0.24))}), V(1.7)}) * (V(1) - v_E[L"inCubic"_k]({v_clamp({((v_e[L"pOut"_k] * V(1.4)) - (v_gi * V(0.03)))})})));
            });
            V v_alt = formula([=](Arguments args102) mutable -> V {
                V v_gi = args102[0];
                return ([&](V t)->V{return bool(t) ? V(((v_gi + v_off) % V(2)) == V(1)) : t;})(V(v_P[L"v"_k] == L"alt"_v));
            });
            if(V(!v_frame)){
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args103) mutable -> V {
                    V v_gi = args103[0];
                    return (V(v_qOf({v_env, v_gi}) > V(0.55)) ? record({{L"color"_k, (v_alt({v_gi}) ? v_tcB : v_tcA)}}) : V(nullptr));
                })});
            }
            v_addPre({v_it, formula([=](Arguments args104) mutable -> V {
                V v_e = args104[0];
                V v_i = args104[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_s = v_i[L"size"_k];
                    V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]);
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_ctx = v_e[L"ctx"_k];
                    V sourceentry106 = v_glyphList({v_i});
                    for(V entry106 : sourceentry106.each()){
                        verifyBudget();
                        V v_G = entry106;
                        V v_q = v_qOf({v_e, v_G[L"g"_k][L"i"_k]});
                        if(V(v_q <= V(0.01))){
                            continue;
                        }
                        V v_w = (v_i[L"vertical"_k] ? ((v_s * v_sx) * V(1.02)) : maximum({(v_G[L"w"_k] * V(0.94)), ((v_s * v_sx) * V(0.42))}));
                        V v_h = (v_i[L"vertical"_k] ? maximum({(v_G[L"h"_k] * V(0.94)), ((v_s * v_sy) * V(0.42))}) : ((v_s * v_sy) * V(1.02)));
                        V v_c = (v_alt({v_G[L"g"_k][L"i"_k]}) ? v_boxB : v_boxA);
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {v_G[L"x"_k], v_G[L"y"_k]});
                        if(v_G[L"rot"_k]){
                            v_ctx.invoke(L"rotate"_k, {(v_G[L"rot"_k] * v_DEG)});
                        }
                        v_ctx.invoke(L"scale"_k, {(v_G[L"s"_k] * v_q), (v_G[L"s"_k] * v_q)});
                        if(v_frame){
                            v_e.invoke(L"rrect"_k, {((-v_w) / V(2)), ((-v_h) / V(2)), v_w, v_h, V(0), V(nullptr), (v_a * v_G[L"a"_k]), V(true), v_c, maximum({V(1.5), (v_s * V(0.035))})});
                        }else{
                            v_e.invoke(L"rect"_k, {((-v_w) / V(2)), ((-v_h) / V(2)), v_w, v_h, v_c, (v_a * v_G[L"a"_k]), V(true)});
                        }
                        v_ctx.invoke(L"restore"_k);
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    V v_twoTone = formula([=](Arguments args107) mutable -> V {
        V v_sc = args107[0];
        V v_col = args107[1];
        return v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}), formula([=](Arguments args108) mutable -> V {
            V v_c = args108[0];
            return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(2)) : t;})(V(v_ctr({v_c, v_col}) >= V(1.5)));
        }), root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.45)})});
    });
    v_reg({L"treat"_v, L"gradientV"_v, record({
        {L"name"_k, L"縦グラデ"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args109) mutable -> V {
            V v_rng = args109[0];
            return record({{L"up"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"g"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args110) mutable -> V {
            V v_env = args110[0];
            V v_it = args110[1];
            V v_P = args110[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_g = (([&](V t)->V{return bool(t) ? v_sc[L"grad"_k].invoke(L"every"_k, {formula([&](Arguments args111) mutable -> V {
                V v_c = args111[0];
                return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.6));
            })}) : t;})(([&](V t)->V{return bool(t) ? v_sc[L"grad"_k] : t;})(v_P[L"g"_k])) ? v_sc[L"grad"_k].invoke(L"slice"_k) : list({v_col, v_twoTone({v_sc, v_col})}));
            if(v_P[L"up"_k]){
                v_g.invoke(L"reverse"_k);
            }
            (v_it.at(L"gradient"_k) = v_g);
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"splitColor"_v, record({
        {L"name"_k, L"上下二色"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args112) mutable -> V {
            V v_rng = args112[0];
            return record({{L"sp"_k, v_rng.invoke(L"range"_k, {V(0.5), V(0.57)})}, {L"top"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}});
        })},
        {L"apply"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V v_it = args113[1];
            V v_P = args113[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_c2 = v_twoTone({v_sc, v_col});
            V v_a = (v_P[L"top"_k] ? v_c2 : v_col);
            V v_b = (v_P[L"top"_k] ? v_col : v_c2);
            (v_it.at(L"gradient"_k) = list({list({V(0), v_a}), list({v_P[L"sp"_k], v_a}), list({v_P[L"sp"_k], v_b}), list({V(1), v_b})}));
            return {};
        })}
    })});
    V v_patternTreat = formula([=](Arguments args114) mutable -> V {
        V v_kind = args114[0];
        V v_alt = args114[1];
        return formula([=](Arguments args115) mutable -> V {
            V v_env = args115[0];
            V v_it = args115[1];
            V v_P = args115[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            (v_it.at(L"pattern"_k) = (([&](V t)->V{return bool(t) ? v_alt : t;})(V(v_P[L"v"_k] == L"lines"_v)) ? v_alt : v_kind));
            (v_it.at(L"patternColor"_k) = v_col);
            if(V(v_P[L"v"_k] == L"duo"_v)){
                (v_it.at(L"patternBg"_k) = v_accentFor({v_sc, v_col, V(1.6)}));
            }else{
                (v_it.at(L"patternBg"_k) = root[L"mix"_k]({v_col, v_sc[L"bg"_k], V(0.62)}));
                (v_it.at(L"strokeColor"_k) = v_col);
                v_sized({v_it, v_env, formula([=](Arguments args116) mutable -> V {
                    V v_i = args116[0];
                    (v_i.at(L"stroke"_k) = maximum({V(1.2), (v_i[L"size"_k] * V(0.018))}));
                    return {};
                })});
            }
            return {};
        });
    });
    v_reg({L"treat"_v, L"halftone"_v, record({
        {L"name"_k, L"網点"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args117) mutable -> V {
            V v_rng = args117[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"tone"_v, L"tone"_v, L"duo"_v})})}});
        })},
        {L"apply"_k, v_patternTreat({L"dots"_v})}
    })});
    v_reg({L"treat"_v, L"stripes"_v, record({
        {L"name"_k, L"ストライプ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args118) mutable -> V {
            V v_rng = args118[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"tone"_v, L"duo"_v, L"lines"_v})})}});
        })},
        {L"apply"_k, v_patternTreat({L"stripes"_v, L"lines"_v})}
    })});
    v_reg({L"treat"_v, L"hatch"_v, record({
        {L"name"_k, L"斜線"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args119) mutable -> V {
            V v_rng = args119[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"tone"_v, L"tone"_v, L"duo"_v})})}});
        })},
        {L"apply"_k, v_patternTreat({L"hatch"_v})}
    })});
    v_reg({L"treat"_v, L"dotted"_v, record({
        {L"name"_k, L"点線輪郭"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args120) mutable -> V {
            V v_rng = args120[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.03), V(0.04)})}, {L"spd"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(1), V(1)})})}});
        })},
        {L"apply"_k, formula([=](Arguments args121) mutable -> V {
            V v_env = args121[0];
            V v_it = args121[1];
            V v_P = args121[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it, V(0.5)})))){
                return V{};
            }
            (v_it.at(L"strokeColor"_k) = v_colOf({v_env, v_it}));
            (v_it.at(L"fill"_k) = V(false));
            v_sized({v_it, v_env, formula([=](Arguments args122) mutable -> V {
                V v_i = args122[0];
                V v_e = args122[1];
                V v_s = v_i[L"size"_k];
                V v_a = (v_s * V(0.05));
                V v_g = (v_s * V(0.036));
                V v_per = (v_a + v_g);
                (v_i.at(L"stroke"_k) = maximum({V(1.6), (v_s * v_P[L"k"_k])}));
                V v_off = (v_P[L"spd"_k] ? (((((v_e[L"ltb"_k] * v_s) * V(0.22)) % v_per) + v_per) % v_per) : V(0));
                (v_i.at(L"strokeDash"_k) = (V(v_off < v_a) ? list({(v_a - v_off), v_g, v_off, V(0)}) : list({V(0), (v_g - (v_off - v_a)), v_a, (v_off - v_a)})));
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"alternate"_v, record({
        {L"name"_k, L"交互色"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args123) mutable -> V {
            V v_rng = args123[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"kanji"_v})})}});
        })},
        {L"apply"_k, formula([=](Arguments args124) mutable -> V {
            V v_env = args124[0];
            V v_it = args124[1];
            V v_P = args124[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = v_colOf({v_env, v_it});
            V v_c2 = v_accentFor({v_sc, v_col, V(1.6)});
            V v_chars = flatten({v_it[L"text"_k]}).invoke(L"filter"_k, {formula([&](Arguments args125) mutable -> V {
                V v_c = args125[0];
                return v_c.invoke(L"trim"_k);
            })});
            V v_isK = formula([=](Arguments args126) mutable -> V {
                V v_c = args126[0];
                return ([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_c});})(root[L"isKanji"_k]({v_c}));
            });
            V v_mixed = ([&](V t)->V{return bool(t) ? v_chars.invoke(L"some"_k, {formula([&](Arguments args127) mutable -> V {
                V v_c = args127[0];
                return V(!v_isK({v_c}));
            })}) : t;})(v_chars.invoke(L"some"_k, {v_isK}));
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_chars[L"length"_k] == V(1));})(v_mixed) : t;})(V(v_P[L"v"_k] == L"kanji"_v))){
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args128) mutable -> V {
                    V v_gi = args128[0];
                    V v_g = args128[1];
                    return (v_isK({v_g[L"ch"_k]}) ? record({{L"color"_k, v_c2}}) : V(nullptr));
                })});
            }else{
                V v_off = (v_it[L"mi"_k] | V(0));
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args129) mutable -> V {
                    V v_gi = args129[0];
                    return (((v_gi + v_off) % V(2)) ? record({{L"color"_k, v_c2}}) : V(nullptr));
                })});
            }
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"italic"_v, record({
        {L"name"_k, L"斜体"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args130) mutable -> V {
            V v_rng = args130[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(10), V(15)})}});
        })},
        {L"apply"_k, formula([=](Arguments args131) mutable -> V {
            V v_env = args131[0];
            V v_it = args131[1];
            V v_P = args131[2];
            if(V(!v_it[L"text"_k])){
                return V{};
            }
            if(v_it[L"vertical"_k]){
                V v_r = (v_P[L"a"_k] * V(0.65));
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return record({{L"rot"_k, v_r}});
                })});
            }else{
                (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) - v_P[L"a"_k]));
            }
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"wide"_v, record({
        {L"name"_k, L"平体"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"safe"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args133) mutable -> V {
            V v_env = args133[0];
            V v_it = args133[1];
            if(V(!v_it[L"text"_k])){
                return V{};
            }
            if(V(!v_it[L"vertical"_k])){
                V v_w0 = root[L"measure"_k]({v_it})[L"w"_k];
                V v_lim = (v_env[L"W"_k] * V(0.9));
                (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * V(1.1)));
                if(([&](V t)->V{return bool(t) ? V((v_w0 * V(1.1)) > v_lim) : t;})(V(v_w0 <= v_lim))){
                    (v_it.at(L"size"_k) *= (v_lim / (v_w0 * V(1.1))));
                }
            }
            (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * V(0.84)));
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"tall"_v, record({
        {L"name"_k, L"長体"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"safe"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args134) mutable -> V {
            V v_env = args134[0];
            V v_it = args134[1];
            if(V(!v_it[L"text"_k])){
                return V{};
            }
            (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * V(0.8)));
            if(v_it[L"vertical"_k]){
                (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * V(1.02)));
            }else{
                (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * V(1.05)));
                (v_it.at(L"size"_k) *= V(1.05));
            }
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"echoOutline"_v, record({
        {L"name"_k, L"輪郭の残響"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args135) mutable -> V {
            V v_rng = args135[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"diag"_v, L"diag"_v, L"zoom"_v, L"rise"_v, L"side"_v})})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"d"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.07)})}});
        })},
        {L"apply"_k, formula([=](Arguments args136) mutable -> V {
            V v_env = args136[0];
            V v_it = args136[1];
            V v_P = args136[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_c = v_accentFor({v_env[L"sc"_k], v_colOf({v_env, v_it}), V(1.4)});
            v_sized({v_it, v_env, formula([=](Arguments args137) mutable -> V {
                V v_i = args137[0];
                V v_e = args137[1];
                V v_amt = ((v_E[L"outCubic"_k]({v_inP({v_e, v_i, V(0.05), V(0.45)})}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]}))) * (V(0.85) + (V(0.15) * V(std::sin(((v_e[L"ltb"_k] * V(3.4))).number())))));
                if(V(v_amt <= V(0.01))){
                    (v_i.at(L"echo"_k) = V(nullptr));
                    return V{};
                }
                V v_d = ((v_i[L"size"_k] * v_P[L"d"_k]) * v_amt);
                V v_o = record({{L"n"_k, v_P[L"n"_k]}, {L"a"_k, V(0.8)}, {L"decay"_k, V(0.72)}, {L"outline"_k, V(true)}, {L"color"_k, v_c}});
                if(V(v_P[L"v"_k] == L"zoom"_v)){
                    (v_o.at(L"scale"_k) = (V(1) + (V(0.035) * v_amt)));
                }else{
                    if(V(v_P[L"v"_k] == L"rise"_v)){
                        (v_o.at(L"dy"_k) = ((-v_d) * V(1.2)));
                    }else{
                        if(V(v_P[L"v"_k] == L"side"_v)){
                            (v_o.at(L"dx"_k) = (v_d * V(1.3)));
                        }else{
                            (v_o.at(L"dx"_k) = v_d);
                            (v_o.at(L"dy"_k) = v_d);
                        }
                    }
                }
                (v_i.at(L"echo"_k) = v_o);
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"emphasisDots"_v, record({
        {L"name"_k, L"傍点"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args138) mutable -> V {
            V v_rng = args138[0];
            return record({{L"v"_k, v_rng.invoke(L"pick"_k, {list({L"dot"_v, L"dot"_v, L"sesame"_v, L"ring"_v})})}});
        })},
        {L"apply"_k, formula([=](Arguments args139) mutable -> V {
            V v_env = args139[0];
            V v_it = args139[1];
            V v_P = args139[2];
            if(V(!v_alive({v_it, V(0.9)}))){
                return V{};
            }
            V v_dc = v_markCol({v_env[L"sc"_k], v_colOf({v_env, v_it})});
            v_addPost({v_it, formula([=](Arguments args140) mutable -> V {
                V v_e = args140[0];
                V v_i = args140[1];
                return v_withFx({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    if(V(v_e[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    V v_s = v_i[L"size"_k];
                    V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]);
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_o = (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]}));
                    V v_ctx = v_e[L"ctx"_k];
                    V sourceentry142 = v_glyphList({v_i});
                    for(V entry142 : sourceentry142.each()){
                        verifyBudget();
                        V v_G = entry142;
                        if(root[L"isPunct"_k]({v_G[L"g"_k][L"ch"_k]})){
                            continue;
                        }
                        V v_q = (v_E[L"outBack"_k]({v_inP({v_e, v_i, ((v_e[L"cut"_k][L"inDur"_k] * V(0.45)) + (v_G[L"g"_k][L"i"_k] * V(0.04))), V(0.22)}), V(2.2)}) * v_o);
                        if(V(v_q <= V(0.01))){
                            continue;
                        }
                        V v_r = ((((v_s * V(0.07)) * v_G[L"s"_k]) * v_q) * minimum({v_sx, v_sy}));
                        V v_x = (v_i[L"vertical"_k] ? (v_G[L"x"_k] + (((v_s * v_sx) * V(0.64)) * v_G[L"s"_k])) : v_G[L"x"_k]);
                        V v_y = (v_i[L"vertical"_k] ? v_G[L"y"_k] : (v_G[L"y"_k] - (((v_s * v_sy) * V(0.64)) * v_G[L"s"_k])));
                        if(V(v_P[L"v"_k] == L"ring"_v)){
                            v_e.invoke(L"circle"_k, {v_x, v_y, (v_r * V(0.85)), V(nullptr), v_dc, maximum({V(1), (v_r * V(0.42))}), (v_a * v_G[L"a"_k]), V(false)});
                        }else{
                            if(V(v_P[L"v"_k] == L"sesame"_v)){
                                v_ctx.invoke(L"save"_k);
                                (v_ctx.at(L"globalAlpha"_k) = (v_a * v_G[L"a"_k]));
                                (v_ctx.at(L"fillStyle"_k) = v_dc);
                                v_ctx.invoke(L"beginPath"_k);
                                v_ctx.invoke(L"ellipse"_k, {v_x, v_y, (v_r * V(1.25)), (v_r * V(0.6)), ((-V(40)) * v_DEG), V(0), v_TAU});
                                v_ctx.invoke(L"fill"_k);
                                v_ctx.invoke(L"restore"_k);
                            }else{
                                v_e.invoke(L"circle"_k, {v_x, v_y, v_r, v_dc, V(nullptr), V(0), (v_a * v_G[L"a"_k]), V(false)});
                            }
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    V v_layC = formula([=](Arguments args143) mutable -> V {
        V v_sc = args143[0];
        V v_k = args143[1];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], v_k});
    });
    V v_tintC = formula([=](Arguments args144) mutable -> V {
        V v_sc = args144[0];
        V v_k = args144[1];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], v_k});
    });
    V v_Umin = formula([=](Arguments args145) mutable -> V {
        V v_env = args145[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_bs = formula([=](Arguments args146) mutable -> V {
        V v_rng = args146[0];
        return v_rng.invoke(L"int"_k, {V(1), V(1000000000)});
    });
    V v_bgRun = cache();
    V v_bgT = formula([=](Arguments args147) mutable -> V {
        V v_env = args147[0];
        V v_c = v_env[L"cut"_k];
        if(V(!v_c)){
            return v_env[L"t"_k];
        }
        V v_s = v_bgRun.invoke(L"get"_k, {v_c});
        if(V(!(v_s).present())){
            (v_s = v_c[L"start"_k]);
            V v_cs = ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"cuts"_k] : t;})(v_env[L"plan"_k]));
            V v_P0 = ([&](V t)->V{return bool(t) ? t : record();})(v_c[L"bgP"_k]);
            for(V v_i = ((v_c[L"index"_k] | V(0)) - V(1)); ([&](V t)->V{return bool(t) ? V(v_i < v_cs[L"length"_k]) : t;})(V(v_i >= V(0))); (v_i--)){
                verifyBudget();
                V v_p = v_cs[v_i];
                if(([&](V t)->V{return bool(t) ? V(V(std::abs(((v_p[L"end"_k] - v_s)).number())) < V(0.06)) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return bool(t) ? t : record();})(v_p[L"bgP"_k])[L"seed"_k] == v_P0[L"seed"_k]) : t;})(V(v_p[L"bg"_k] == v_c[L"bg"_k])))){
                    (v_s = v_p[L"start"_k]);
                }else{
                    break;
                }
            }
            v_bgRun.invoke(L"set"_k, {v_c, v_s});
        }
        return (v_env[L"t"_k] - v_s);
    });
    V v_wrap = formula([=](Arguments args148) mutable -> V {
        V v_v = args148[0];
        V v_m = args148[1];
        return (((v_v % v_m) + v_m) % v_m);
    });
    V v_bgReg = formula([=](Arguments args149) mutable -> V {
        V v_k = args149[0];
        V v_d = args149[1];
        return v_reg({L"bg"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args150) mutable -> V {
                V v_env = args150[0];
                V v_P = args150[1];
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup151{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_env, ([&](V t)->V{return bool(t) ? t : record();})(v_P), v_ctx});
                }}
                return {};
            })}
        })})});
    });
    v_bgReg({L"sunburst"_v, record({
        {L"name"_k, L"放射"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args152) mutable -> V {
            V v_rng = args152[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(12), V(16), V(20), V(24)})})}, {L"cx"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.3), V(0.7)})})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.62), V(1.05)})})}, {L"spd"_k, ([&]()->V{V before28114=v_rng.invoke(L"range"_k, {V(3), V(7)});return before28114 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.1)})}});
        })},
        {L"draw"_k, formula([=](Arguments args153) mutable -> V {
            V v_env = args153[0];
            V v_P = args153[1];
            V v_ctx = args153[2];
            V item154 = v_env;
            V v_W = item154[L"W"_k];
            V v_H = item154[L"H"_k];
            V v_sc = item154[L"sc"_k];
            V v_cx = (v_W * ([&](V t)->V{return t.present() ? t : V(0.5);})(v_P[L"cx"_k]));
            V v_cy = (v_H * ([&](V t)->V{return t.present() ? t : V(0.5);})(v_P[L"cy"_k]));
            V v_n = ([&](V t)->V{return bool(t) ? t : V(16);})(v_P[L"n"_k]);
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.5))})});
            V v_R = ((V(std::hypot((v_W).number(), (v_H).number())) * V(1.1)) * (V(0.25) + (V(0.75) * v_e)));
            V v_rot = (((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(4);})(v_P[L"spd"_k])) + ((V(1) - v_e) * V(25))) * v_DEG);
            V v_w = ((v_TAU / v_n) * V(0.5));
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_a0 = (v_rot + ((v_i / v_n) * v_TAU));
                v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a0).number())) * v_R)), (v_cy + (V(std::sin((v_a0).number())) * v_R))});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos(((v_a0 + v_w)).number())) * v_R)), (v_cy + (V(std::sin(((v_a0 + v_w)).number())) * v_R))});
                v_ctx.invoke(L"closePath"_k);
            }
            v_ctx.invoke(L"fill"_k);
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, (v_Umin({v_env}) * V(0.55))});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_sc[L"bg"_k], V(0.85)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sc[L"bg"_k], V(0)})});
            V v_rr = (v_Umin({v_env}) * V(0.55));
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {(v_cx - v_rr), (v_cy - v_rr), (v_rr * V(2)), (v_rr * V(2))});
            return {};
        })}
    })});
    v_bgReg({L"concentric"_v, record({
        {L"name"_k, L"同心円"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args155) mutable -> V {
            V v_rng = args155[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"gap"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.11)})}, {L"spd"_k, ([&]()->V{V before29204=v_rng.invoke(L"range"_k, {V(0.15), V(0.35)});return before29204 * v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.12)})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.58)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args156) mutable -> V {
            V v_env = args156[0];
            V v_P = args156[1];
            V v_ctx = args156[2];
            V item157 = v_env;
            V v_W = item157[L"W"_k];
            V v_H = item157[L"H"_k];
            V v_sc = item157[L"sc"_k];
            V v_cx = (v_W / V(2));
            V v_cy = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_P[L"cy"_k]));
            V v_gap = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"gap"_k]));
            V v_ph = v_wrap({(v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.2);})(v_P[L"spd"_k])), V(1)});
            V v_pulse = (v_env[L"beat"_k] ? V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(5))).number())) : (V(0.5) + (V(0.5) * V(std::sin((((v_env[L"t"_k] * v_TAU) * V(0.5))).number())))));
            V v_Rm = (V(std::hypot((v_W).number(), (v_H).number())) * V(0.6));
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.6))})});
            (v_ctx.at(L"lineWidth"_k) = (v_gap * (V(0.14) + (V(0.1) * v_pulse))));
            (v_ctx.at(L"strokeStyle"_k) = v_layC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.1);})(v_P[L"k"_k]) * (V(0.8) + (V(0.4) * v_pulse)))}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_r = (v_ph * v_gap); V(v_r < (v_Rm * v_e)); (v_r += v_gap)){
                verifyBudget();
                if(V(v_r < V(2))){
                    continue;
                }
                v_ctx.invoke(L"moveTo"_k, {(v_cx + v_r), v_cy});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    V v_htCache = cache();
    v_bgReg({L"halftoneFade"_v, record({
        {L"name"_k, L"網点グラデ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args158) mutable -> V {
            V v_rng = args158[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(45), V(90), V(135), V(180), V(225), V(270), V(315)})})}, {L"cell"_k, v_rng.invoke(L"range"_k, {V(0.032), V(0.045)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.12), V(0.17)})}});
        })},
        {L"draw"_k, formula([=](Arguments args159) mutable -> V {
            V v_env = args159[0];
            V v_P = args159[1];
            V v_ctx = args159[2];
            V item160 = v_env;
            V v_W = item160[L"W"_k];
            V v_H = item160[L"H"_k];
            V v_sc = item160[L"sc"_k];
            V v_cell = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.032);})(v_P[L"cell"_k]));
            V v_col = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.14);})(v_P[L"k"_k])});
            V v_q = minimum({V(1), ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k])});
            V v_key = list({v_P[L"seed"_k], v_W, v_H, v_q.invoke(L"toFixed"_k, {V(3)}), v_col, v_P[L"dir"_k], v_P[L"cell"_k]}).invoke(L"join"_k, {L"|"_v});
            V v_cv = v_htCache.invoke(L"get"_k, {v_key});
            if(V(!v_cv)){
                if(V(v_htCache[L"size"_k] > V(2))){
                    v_htCache.invoke(L"clear"_k);
                }
                V v_Wc = (v_W + (v_cell * V(2)));
                V v_Hc = (v_H + (v_cell * V(2)));
                (v_cv = makeCanvas());
                (v_cv.at(L"width"_k) = V(std::ceil(((v_Wc * v_q)).number())));
                (v_cv.at(L"height"_k) = V(std::ceil(((v_Hc * v_q)).number())));
                V v_x = v_cv.invoke(L"getContext"_k, {L"2d"_v});
                V v_ang = (([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"dir"_k]) * v_DEG);
                V v_dx = V(std::cos((v_ang).number()));
                V v_dy = V(std::sin((v_ang).number()));
                V v_ext = (((V(std::abs((v_dx).number())) * v_W) / V(2)) + ((V(std::abs((v_dy).number())) * v_H) / V(2)));
                v_x.invoke(L"scale"_k, {v_q, v_q});
                (v_x.at(L"fillStyle"_k) = v_col);
                v_x.invoke(L"beginPath"_k);
                V v_row = V(0);
                for(V v_y = V(0); V(v_y < (v_Hc + v_cell)); ((v_y += (v_cell * V(0.866))), (v_row++))){
                    verifyBudget();
                    for(V v_px = (((v_row & V(1)) * v_cell) / V(2)); V(v_px < (v_Wc + v_cell)); (v_px += v_cell)){
                        verifyBudget();
                        V v_u = (((((v_px - v_cell) - (v_W / V(2))) * v_dx) + (((v_y - v_cell) - (v_H / V(2))) * v_dy)) / v_ext);
                        V v_r = ((v_cell * V(0.52)) * root[L"smooth"_k]({(-V(0.8)), V(1), v_u}));
                        if(V(v_r < (v_cell * V(0.06)))){
                            continue;
                        }
                        v_x.invoke(L"moveTo"_k, {(v_px + v_r), v_y});
                        v_x.invoke(L"arc"_k, {v_px, v_y, v_r, V(0), v_TAU});
                    }
                }
                v_x.invoke(L"fill"_k);
                v_htCache.invoke(L"set"_k, {v_key, v_cv});
            }
            (v_ctx.at(L"globalAlpha"_k) = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.5))})}));
            v_ctx.invoke(L"drawImage"_k, {v_cv, (((-v_cell) * V(2)) + v_wrap({((v_env[L"t"_k] * v_cell) * V(0.35)), v_cell})), (-v_cell), (v_W + (v_cell * V(2))), (v_H + (v_cell * V(2)))});
            return {};
        })}
    })});
    v_bgReg({L"bigStripes"_v, record({
        {L"name"_k, L"大きな斜線"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args161) mutable -> V {
            V v_rng = args161[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(30), V(45), (-V(30)), (-V(45)), V(60)})})}, {L"w"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.11)})}, {L"spd"_k, ([&]()->V{V before31859=v_rng.invoke(L"range"_k, {V(0.03), V(0.08)});return before31859 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"fill"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.3)})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.08)})}});
        })},
        {L"draw"_k, formula([=](Arguments args162) mutable -> V {
            V v_env = args162[0];
            V v_P = args162[1];
            V v_ctx = args162[2];
            V item163 = v_env;
            V v_W = item163[L"W"_k];
            V v_H = item163[L"H"_k];
            V v_sc = item163[L"sc"_k];
            V v_R = ((V(std::hypot((v_W).number(), (v_H).number())) / V(2)) + V(10));
            V v_per = ((v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"w"_k])) * V(2));
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_bgT({v_env}) / V(0.5))})});
            V v_off = v_wrap({((v_env[L"t"_k] * v_Umin({v_env})) * ([&](V t)->V{return bool(t) ? t : V(0.05);})(v_P[L"spd"_k])), v_per});
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {(([&](V t)->V{return bool(t) ? t : V(45);})(v_P[L"ang"_k]) * v_DEG)});
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.06);})(v_P[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_x = (((-v_R) - v_per) + v_off); V(v_x < v_R); (v_x += v_per)){
                verifyBudget();
                v_ctx.invoke(L"rect"_k, {v_x, (-v_R), ((v_per * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_P[L"fill"_k])) * v_e), (V(2) * v_R)});
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    V v_splitCol = formula([=](Arguments args164) mutable -> V {
        V v_sc = args164[0];
        V v_P = args164[1];
        return (V(v_P[L"c"_k] == L"tint"_v) ? v_tintC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"k"_k]) * V(1.8))}) : v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"k"_k])}));
    });
    v_bgReg({L"splitV"_v, record({
        {L"name"_k, L"左右二色"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args165) mutable -> V {
            V v_rng = args165[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"pos"_k, v_rng.invoke(L"range"_k, {V(0.4), V(0.6)})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"lay"_v, L"lay"_v, L"tint"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.12)})}});
        })},
        {L"draw"_k, formula([=](Arguments args166) mutable -> V {
            V v_env = args166[0];
            V v_P = args166[1];
            V v_ctx = args166[2];
            V item167 = v_env;
            V v_W = item167[L"W"_k];
            V v_H = item167[L"H"_k];
            V v_sc = item167[L"sc"_k];
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_bgT({v_env}) / V(0.5))})});
            V v_x = (v_W * (([&](V t)->V{return bool(t) ? t : V(0.5);})(v_P[L"pos"_k]) + (V(0.012) * V(std::sin(((v_env[L"t"_k] * V(0.6))).number())))));
            V v_right = V(([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"side"_k]) > V(0));
            V v_edge = (v_right ? root[L"lerp"_k]({v_W, v_x, v_e}) : root[L"lerp"_k]({V(0), v_x, v_e}));
            (v_ctx.at(L"fillStyle"_k) = v_splitCol({v_sc, v_P}));
            if(v_right){
                v_ctx.invoke(L"fillRect"_k, {v_edge, V(0), ((v_W - v_edge) + V(1)), v_H});
            }else{
                v_ctx.invoke(L"fillRect"_k, {(-V(1)), V(0), (v_edge + V(1)), v_H});
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(0.6) * v_e));
            (v_ctx.at(L"fillStyle"_k) = v_tintC({v_sc, V(0.45)}));
            v_ctx.invoke(L"fillRect"_k, {(v_edge - V(1)), V(0), V(2), v_H});
            return {};
        })}
    })});
    v_bgReg({L"splitH"_v, record({
        {L"name"_k, L"上下二色"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args168) mutable -> V {
            V v_rng = args168[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"pos"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.6)})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"lay"_v, L"lay"_v, L"tint"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.12)})}});
        })},
        {L"draw"_k, formula([=](Arguments args169) mutable -> V {
            V v_env = args169[0];
            V v_P = args169[1];
            V v_ctx = args169[2];
            V item170 = v_env;
            V v_W = item170[L"W"_k];
            V v_H = item170[L"H"_k];
            V v_sc = item170[L"sc"_k];
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_bgT({v_env}) / V(0.5))})});
            V v_y = (v_H * (([&](V t)->V{return bool(t) ? t : V(0.5);})(v_P[L"pos"_k]) + (V(0.012) * V(std::sin(((v_env[L"t"_k] * V(0.5))).number())))));
            V v_low = V(([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"side"_k]) > V(0));
            V v_edge = (v_low ? root[L"lerp"_k]({v_H, v_y, v_e}) : root[L"lerp"_k]({V(0), v_y, v_e}));
            (v_ctx.at(L"fillStyle"_k) = v_splitCol({v_sc, v_P}));
            if(v_low){
                v_ctx.invoke(L"fillRect"_k, {V(0), v_edge, v_W, ((v_H - v_edge) + V(1))});
            }else{
                v_ctx.invoke(L"fillRect"_k, {V(0), (-V(1)), v_W, (v_edge + V(1))});
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(0.6) * v_e));
            (v_ctx.at(L"fillStyle"_k) = v_tintC({v_sc, V(0.45)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_edge - V(1)), v_W, V(2)});
            return {};
        })}
    })});
    v_bgReg({L"splitDiag"_v, record({
        {L"name"_k, L"斜め二色"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args171) mutable -> V {
            V v_rng = args171[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"pos"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.58)})}, {L"ang"_k, ([&]()->V{V before34127=v_rng.invoke(L"range"_k, {V(14), V(30)});return before34127 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"lay"_v, L"lay"_v, L"tint"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.12)})}});
        })},
        {L"draw"_k, formula([=](Arguments args172) mutable -> V {
            V v_env = args172[0];
            V v_P = args172[1];
            V v_ctx = args172[2];
            V item173 = v_env;
            V v_W = item173[L"W"_k];
            V v_H = item173[L"H"_k];
            V v_sc = item173[L"sc"_k];
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_bgT({v_env}) / V(0.5))})});
            V v_side = (V(([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"side"_k]) > V(0)) ? V(1) : (-V(1)));
            V v_tn = V(std::tan(((([&](V t)->V{return bool(t) ? t : V(20);})(v_P[L"ang"_k]) * v_DEG)).number()));
            V v_cx = (((v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_P[L"pos"_k])) + ((((V(1) - v_e) * v_W) * V(0.9)) * v_side)) + ((v_W * V(0.01)) * V(std::sin(((v_env[L"t"_k] * V(0.5))).number()))));
            V v_xt = (v_cx - ((v_tn * v_H) / V(2)));
            V v_xb = (v_cx + ((v_tn * v_H) / V(2)));
            V v_X = (V(v_side > V(0)) ? (v_W + V(10)) : (-V(10)));
            (v_ctx.at(L"fillStyle"_k) = v_splitCol({v_sc, v_P}));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_xt, (-V(1))});
            v_ctx.invoke(L"lineTo"_k, {v_X, (-V(1))});
            v_ctx.invoke(L"lineTo"_k, {v_X, (v_H + V(1))});
            v_ctx.invoke(L"lineTo"_k, {v_xb, (v_H + V(1))});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.6) * v_e));
            (v_ctx.at(L"strokeStyle"_k) = v_tintC({v_sc, V(0.45)}));
            (v_ctx.at(L"lineWidth"_k) = V(2));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_xt, (-V(1))});
            v_ctx.invoke(L"lineTo"_k, {v_xb, (v_H + V(1))});
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bgReg({L"gradientSweep"_v, record({
        {L"name"_k, L"グラデ"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args174) mutable -> V {
            V v_rng = args174[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.5)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.26)})}, {L"c"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"accent2"_v, L"fg"_v})})}, {L"a0"_k, v_rng.invoke(L"range"_k, {V(0), V(6.28)})}});
        })},
        {L"draw"_k, formula([=](Arguments args175) mutable -> V {
            V v_env = args175[0];
            V v_P = args175[1];
            V v_ctx = args175[2];
            V item176 = v_env;
            V v_W = item176[L"W"_k];
            V v_H = item176[L"H"_k];
            V v_sc = item176[L"sc"_k];
            V v_ang = (([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"a0"_k]) + (v_env[L"t"_k] * V(0.12)));
            V v_dx = V(std::cos((v_ang).number()));
            V v_dy = V(std::sin((v_ang).number()));
            V v_L = (V(std::hypot((v_W).number(), (v_H).number())) / V(2));
            V v_tint = root[L"mix"_k]({v_sc[L"bg"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[v_P[L"c"_k]]), ([&](V t)->V{return bool(t) ? t : V(0.2);})(v_P[L"k"_k])});
            V v_p = (V(0.5) + (V(0.32) * V(std::sin(((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.35);})(v_P[L"spd"_k]))).number()))));
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {((v_W / V(2)) - (v_dx * v_L)), ((v_H / V(2)) - (v_dy * v_L)), ((v_W / V(2)) + (v_dx * v_L)), ((v_H / V(2)) + (v_dy * v_L))});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_tint, V(0)})});
            v_g.invoke(L"addColorStop"_k, {v_p, root[L"rgba"_k]({v_tint, V(1)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_tint, V(0)})});
            (v_ctx.at(L"globalAlpha"_k) = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.6))})}));
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            return {};
        })}
    })});
    v_bgReg({L"spotlight"_v, record({
        {L"name"_k, L"スポットライト"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args177) mutable -> V {
            V v_rng = args177[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"beam"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.16)})}});
        })},
        {L"draw"_k, formula([=](Arguments args178) mutable -> V {
            V v_env = args178[0];
            V v_P = args178[1];
            V v_ctx = args178[2];
            V item179 = v_env;
            V v_W = item179[L"W"_k];
            V v_H = item179[L"H"_k];
            V v_sc = item179[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_cx = (v_W * (V(0.5) + (V(0.2) * V(std::sin((((v_t * V(0.31)) + (v_s % V(7)))).number())))));
            V v_cy = (v_H * (V(0.52) + (V(0.08) * V(std::sin((((v_t * V(0.23)) + (v_s % V(5)))).number())))));
            V v_R = (v_U * V(0.62));
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.6))})});
            V v_lc = (v_dk ? v_sc[L"fg"_k] : L"#FFFFFF"_v);
            V v_k = (([&](V t)->V{return bool(t) ? t : V(0.12);})(v_P[L"k"_k]) * v_e);
            V v_g1 = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, (v_R * V(0.3)), v_cx, v_cy, (v_R * V(1.7))});
            v_g1.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0)"_v});
            v_g1.invoke(L"addColorStop"_k, {V(1), (L"rgba(0,0,0,"_v + string(((v_dk ? V(0.35) : V(0.14)) * v_e).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
            (v_ctx.at(L"fillStyle"_k) = v_g1);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            V v_g2 = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, v_R});
            v_g2.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_lc, v_k})});
            v_g2.invoke(L"addColorStop"_k, {V(0.6), root[L"rgba"_k]({v_lc, (v_k * V(0.5))})});
            v_g2.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_lc, V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g2);
            v_ctx.invoke(L"fillRect"_k, {(v_cx - v_R), (v_cy - v_R), (v_R * V(2)), (v_R * V(2))});
            if(v_P[L"beam"_k]){
                V v_tx = (v_cx + (((v_W / V(2)) - v_cx) * V(0.5)));
                V v_g3 = v_ctx.invoke(L"createLinearGradient"_k, {V(0), V(0), V(0), v_cy});
                v_g3.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_lc, (v_k * V(0.7))})});
                v_g3.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_lc, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g3);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(v_tx - (v_U * V(0.04))), (-V(2))});
                v_ctx.invoke(L"lineTo"_k, {(v_tx + (v_U * V(0.04))), (-V(2))});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (v_R * V(0.75))), v_cy});
                v_ctx.invoke(L"lineTo"_k, {(v_cx - (v_R * V(0.75))), v_cy});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_bgReg({L"tvBars"_v, record({
        {L"name"_k, L"テレビの帯"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args180) mutable -> V {
            V v_rng = args180[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(4), V(7)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.14)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.09)})}});
        })},
        {L"draw"_k, formula([=](Arguments args181) mutable -> V {
            V v_env = args181[0];
            V v_P = args181[1];
            V v_ctx = args181[2];
            V item182 = v_env;
            V v_W = item182[L"W"_k];
            V v_H = item182[L"H"_k];
            V v_sc = item182[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"k"_k]);
            for(V v_i = V(0); V(v_i < ([&](V t)->V{return bool(t) ? t : V(5);})(v_P[L"n"_k])); (v_i++)){
                verifyBudget();
                V v_h = (v_H * root[L"rr"_k]({V(0.02), V(0.15), v_s, v_i, V(1)}));
                V v_v = ((v_H * ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"spd"_k])) * (V(0.5) + root[L"r"_k]({v_s, v_i, V(2)})));
                V v_y = (v_wrap({((v_env[L"t"_k] * v_v) + ((root[L"r"_k]({v_s, v_i, V(3)}) * v_H) * V(1.4))), (v_H * V(1.4))}) - (v_H * V(0.2)));
                (v_ctx.at(L"fillStyle"_k) = (V((v_i % V(3)) == V(0)) ? v_tintC({v_sc, (v_k * V(1.7))}) : v_layC({v_sc, (v_k * (V(0.6) + (V(0.8) * root[L"r"_k]({v_s, v_i, V(4)}))))})));
                v_ctx.invoke(L"fillRect"_k, {V(0), v_y, v_W, v_h});
                if(V(root[L"r"_k]({v_s, v_i, V(5)}) < V(0.5))){
                    (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, (v_k * V(1.4))}));
                    v_ctx.invoke(L"fillRect"_k, {V(0), (v_y - (v_H * V(0.012))), v_W, maximum({V(1.5), (v_H * V(0.002))})});
                }
            }
            return {};
        })}
    })});
    v_bgReg({L"checker"_v, record({
        {L"name"_k, L"市松"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args183) mutable -> V {
            V v_rng = args183[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(5), V(8)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.065)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.25)})}, {L"rot"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), V(45)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args184) mutable -> V {
            V v_env = args184[0];
            V v_P = args184[1];
            V v_ctx = args184[2];
            V item185 = v_env;
            V v_W = item185[L"W"_k];
            V v_H = item185[L"H"_k];
            V v_sc = item185[L"sc"_k];
            V v_cell = ((v_Umin({v_env}) / ([&](V t)->V{return bool(t) ? t : V(6);})(v_P[L"n"_k])) * (v_P[L"rot"_k] ? V(1.2) : V(1)));
            V v_R = ((V(std::hypot((v_W).number(), (v_H).number())) / V(2)) + (v_cell * V(2)));
            V v_off = v_wrap({((v_env[L"t"_k] * v_cell) * ([&](V t)->V{return bool(t) ? t : V(0.15);})(v_P[L"spd"_k])), (v_cell * V(2))});
            V v_n = (V(std::ceil(((v_R / v_cell)).number())) + V(2));
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.4))})});
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {(([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"rot"_k]) * v_DEG)});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.05);})(v_P[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = (-v_n); V(v_j <= v_n); (v_j++)){
                verifyBudget();
                for(V v_i = (-v_n); V(v_i <= v_n); (v_i++)){
                    verifyBudget();
                    if(((v_i + v_j) & V(1))){
                        v_ctx.invoke(L"rect"_k, {(((v_i * v_cell) + v_off) - v_cell), (((v_j * v_cell) + v_off) - v_cell), v_cell, v_cell});
                    }
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bgReg({L"bigChar"_v, record({
        {L"name"_k, L"巨大文字"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args186) mutable -> V {
            V v_rng = args186[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"font"_k, v_rng.invoke(L"pick"_k, {list({L"display"_v, L"serif"_v})})}, {L"outline"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.1)})}});
        })},
        {L"draw"_k, formula([=](Arguments args187) mutable -> V {
            V v_env = args187[0];
            V v_P = args187[1];
            V item188 = v_env;
            V v_W = item188[L"W"_k];
            V v_H = item188[L"H"_k];
            V v_sc = item188[L"sc"_k];
            V v_txt = string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"text"_k];})(v_env[L"cut"_k][L"lineText"_k]))).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_arr = flatten({v_txt});
            V v_ch = ([&](V t)->V{return bool(t) ? t : v_arr[V(0)];})(v_arr.invoke(L"find"_k, {formula([&](Arguments args189) mutable -> V {
                V v_c = args189[0];
                return V(!root[L"isPunct"_k]({v_c}));
            })}));
            if(V(!v_ch)){
                return V{};
            }
            V v_font = root[L"fontsOf"_k]({v_env[L"st"_k], list({([&](V t)->V{return bool(t) ? t : L"display"_v;})(v_P[L"font"_k])})})[V(0)];
            V v_side = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"side"_k]);
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.7))})});
            V v_size = ((maximum({v_W, v_H}) * V(0.6)) * ((V(1.06) - (V(0.06) * v_e)) + (V(0.015) * V(std::sin(((v_env[L"t"_k] * V(0.3))).number())))));
            V v_it = record({{L"text"_k, v_ch}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"x"_k, (((v_W / V(2)) + ((v_side * v_W) * V(0.2))) + ((V(std::sin(((v_env[L"t"_k] * V(0.2))).number())) * v_W) * V(0.01)))}, {L"y"_k, (v_H * V(0.53))}, {L"rot"_k, (v_side * V(4))}, {L"color"_k, v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"k"_k])})}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}});
            if(v_P[L"outline"_k]){
                assign({v_it, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(2), (v_size * V(0.006))})}, {L"strokeColor"_k, v_layC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"k"_k]) * V(2.4))})}})});
            }
            v_env.invoke(L"draw"_k, {v_it});
            return {};
        })}
    })});
    v_bgReg({L"speedLines"_v, record({
        {L"name"_k, L"集中線"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args190) mutable -> V {
            V v_rng = args190[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(90), V(140)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.28)})}, {L"clear"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.36)})}});
        })},
        {L"draw"_k, formula([=](Arguments args191) mutable -> V {
            V v_env = args191[0];
            V v_P = args191[1];
            V v_ctx = args191[2];
            V item192 = v_env;
            V v_W = item192[L"W"_k];
            V v_H = item192[L"H"_k];
            V v_sc = item192[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_st = v_env[L"step"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(100);})(v_P[L"n"_k]);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.3))})});
            V v_rx = ((v_W * ([&](V t)->V{return bool(t) ? t : V(0.38);})(v_P[L"clear"_k])) * (V(1) + ((V(1) - v_e) * V(0.6))));
            V v_ry = (((v_H * ([&](V t)->V{return bool(t) ? t : V(0.38);})(v_P[L"clear"_k])) * V(1.05)) * (V(1) + ((V(1) - v_e) * V(0.6))));
            V v_R = (V(std::hypot((v_W).number(), (v_H).number())) * V(0.6));
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.16);})(v_P[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_a = (((v_i + (root[L"r"_k]({v_s, v_i, v_st, V(1)}) * V(0.8))) / v_n) * v_TAU);
                V v_f = (V(1) + (root[L"r"_k]({v_s, v_i, v_st, V(2)}) * V(0.5)));
                V v_w = ((v_TAU / v_n) * (V(0.15) + (V(0.45) * root[L"r"_k]({v_s, v_i, v_st, V(3)}))));
                v_ctx.invoke(L"moveTo"_k, {(v_cx + ((V(std::cos((v_a).number())) * v_rx) * v_f)), (v_cy + ((V(std::sin((v_a).number())) * v_ry) * v_f))});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos(((v_a - (v_w / V(2)))).number())) * v_R)), (v_cy + (V(std::sin(((v_a - (v_w / V(2)))).number())) * v_R))});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos(((v_a + (v_w / V(2)))).number())) * v_R)), (v_cy + (V(std::sin(((v_a + (v_w / V(2)))).number())) * v_R))});
                v_ctx.invoke(L"closePath"_k);
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bgReg({L"scanBars"_v, record({
        {L"name"_k, L"走査線の帯"_v},
        {L"tags"_k, list({L"calm"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args193) mutable -> V {
            V v_rng = args193[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.12)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.08)})}});
        })},
        {L"draw"_k, formula([=](Arguments args194) mutable -> V {
            V v_env = args194[0];
            V v_P = args194[1];
            V v_ctx = args194[2];
            V item195 = v_env;
            V v_W = item195[L"W"_k];
            V v_H = item195[L"H"_k];
            V v_sc = item195[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.06);})(v_P[L"k"_k]);
            for(V v_i = V(0); V(v_i < ([&](V t)->V{return bool(t) ? t : V(2);})(v_P[L"n"_k])); (v_i++)){
                verifyBudget();
                V v_h = (v_H * (V(0.12) + (V(0.12) * root[L"r"_k]({v_s, v_i, V(1)}))));
                V v_y = (v_wrap({((((v_env[L"t"_k] * v_H) * ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"spd"_k])) * (V(0.8) + (V(0.4) * root[L"r"_k]({v_s, v_i, V(2)})))) + ((root[L"r"_k]({v_s, v_i, V(3)}) * v_H) * V(1.5))), (v_H * V(1.5))}) - (v_H * V(0.3)));
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_y, V(0), (v_y + v_h)});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_sc[L"fg"_k], V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(0.85), root[L"rgba"_k]({v_sc[L"fg"_k], v_k})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sc[L"fg"_k], V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {V(0), v_y, v_W, v_h});
                (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_sc[L"fg"_k], (v_k * V(1.6))}));
                v_ctx.invoke(L"fillRect"_k, {V(0), (v_y + (v_h * V(0.86))), v_W, maximum({V(1.5), (v_H * V(0.0018))})});
            }
            return {};
        })}
    })});
    v_bgReg({L"dotGrid"_v, record({
        {L"name"_k, L"ドット格子"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args196) mutable -> V {
            V v_rng = args196[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"sp"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.065)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.22), V(0.3)})}, {L"plus"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"draw"_k, formula([=](Arguments args197) mutable -> V {
            V v_env = args197[0];
            V v_P = args197[1];
            V v_ctx = args197[2];
            V item198 = v_env;
            V v_W = item198[L"W"_k];
            V v_H = item198[L"H"_k];
            V v_sc = item198[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_sp = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.055);})(v_P[L"sp"_k]));
            V v_r = maximum({V(1.5), (v_U * V(0.0036))});
            V v_mx = (v_env[L"t"_k] * V(0.15));
            V v_my = (v_env[L"t"_k] * V(0.08));
            V v_ox = v_wrap({(v_mx * v_sp), v_sp});
            V v_oy = v_wrap({(v_my * v_sp), v_sp});
            V v_bx = V(std::floor((v_mx).number()));
            V v_by = V(std::floor((v_my).number()));
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.5))})});
            V v_tw = V(std::floor(((v_env[L"t"_k] * V(2))).number()));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.2);})(v_P[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            V v_acc = list({});
            for(V v_j = (-V(1)), v_y = (v_oy - v_sp); V(v_y < (v_H + v_sp)); ((v_y += v_sp), (v_j++))){
                verifyBudget();
                for(V v_i = (-V(1)), v_x = (v_ox - v_sp); V(v_x < (v_W + v_sp)); ((v_x += v_sp), (v_i++))){
                    verifyBudget();
                    V v_id = root[L"h"_k]({v_s, (v_i - v_bx), (v_j - v_by)});
                    if(([&](V t)->V{return bool(t) ? V(((v_j - v_by) % V(4)) == V(0)) : t;})(([&](V t)->V{return bool(t) ? V(((v_i - v_bx) % V(4)) == V(0)) : t;})(v_P[L"plus"_k]))){
                        v_ctx.invoke(L"rect"_k, {(v_x - (v_r * V(3))), (v_y - (v_r * V(0.5))), (v_r * V(6)), v_r});
                        v_ctx.invoke(L"rect"_k, {(v_x - (v_r * V(0.5))), (v_y - (v_r * V(3))), v_r, (v_r * V(6))});
                        continue;
                    }
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                    if(V(root[L"r"_k]({v_id, v_tw}) < V(0.012))){
                        v_acc.invoke(L"push"_k, {list({v_x, v_y})});
                    }
                }
            }
            v_ctx.invoke(L"fill"_k);
            if(v_acc[L"length"_k]){
                (v_ctx.at(L"fillStyle"_k) = v_tintC({v_sc, V(0.55)}));
                v_ctx.invoke(L"beginPath"_k);
                V sourceentry199 = v_acc;
                for(V entry199 : sourceentry199.each()){
                    verifyBudget();
                    V item200 = entry199;
                    V v_x = item200[0u];
                    V v_y = item200[1u];
                    v_ctx.invoke(L"moveTo"_k, {(v_x + (v_r * V(2))), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, (v_r * V(2)), V(0), v_TAU});
                }
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_bgReg({L"retroGrid"_v, record({
        {L"name"_k, L"レトロ格子"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args201) mutable -> V {
            V v_rng = args201[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"hz"_k, v_rng.invoke(L"range"_k, {V(0.56), V(0.64)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.4), V(0.8)})}, {L"sun"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.38), V(0.5)})}});
        })},
        {L"draw"_k, formula([=](Arguments args202) mutable -> V {
            V v_env = args202[0];
            V v_P = args202[1];
            V v_ctx = args202[2];
            V item203 = v_env;
            V v_W = item203[L"W"_k];
            V v_H = item203[L"H"_k];
            V v_sc = item203[L"sc"_k];
            V v_yh = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.6);})(v_P[L"hz"_k]));
            V v_col = v_tintC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.35);})(v_P[L"k"_k])});
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.6))})});
            if(v_P[L"sun"_k]){
                V v_R = (minimum({v_W, v_H}) * V(0.2));
                V v_sy = (v_yh - (v_R * V(0.35)));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {V(0), V(0), v_W, v_yh});
                v_ctx.invoke(L"clip"_k);
                (v_ctx.at(L"fillStyle"_k) = v_tintC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.35);})(v_P[L"k"_k]) * V(0.45))}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {(v_W / V(2)), v_sy, (v_R * v_e), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                for(V v_i = V(0); V(v_i < V(5)); (v_i++)){
                    verifyBudget();
                    V v_yy = (v_sy + (v_R * (V(0.1) + (v_i * V(0.18)))));
                    V v_hh = ((v_R * V(0.03)) * (V(1) + (v_i * V(0.6))));
                    v_ctx.invoke(L"fillRect"_k, {((v_W / V(2)) - v_R), v_yy, (v_R * V(2)), v_hh});
                }
                v_ctx.invoke(L"restore"_k);
            }
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_yh, V(0), v_H});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(0.3), root[L"rgba"_k]({v_col, (V(0.55) * v_e)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, v_e})});
            (v_ctx.at(L"strokeStyle"_k) = v_g);
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), (v_Umin({v_env}) * V(0.0025))}));
            v_ctx.invoke(L"beginPath"_k);
            V v_nV = V(12);
            V v_spB = (v_W * V(0.18));
            for(V v_i = (-v_nV); V(v_i <= v_nV); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"moveTo"_k, {((v_W / V(2)) + ((v_i * v_spB) * V(0.06))), v_yh});
                v_ctx.invoke(L"lineTo"_k, {((v_W / V(2)) + ((v_i * v_spB) * V(1.6))), (v_H + (v_H * V(0.3)))});
            }
            V v_ph = v_wrap({(v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.6);})(v_P[L"spd"_k])), V(1)});
            for(V v_j = V(0); V(v_j < V(26)); (v_j++)){
                verifyBudget();
                V v_z = ((v_j + V(1)) - v_ph);
                if(V(v_z <= V(0.2))){
                    continue;
                }
                V v_y = (v_yh + (((v_H - v_yh) * V(0.9)) / v_z));
                if(([&](V t)->V{return bool(t) ? t : V((v_y - v_yh) < V(1.5));})(V(v_y > (v_H + V(2))))){
                    continue;
                }
                v_ctx.invoke(L"moveTo"_k, {V(0), v_y});
                v_ctx.invoke(L"lineTo"_k, {v_W, v_y});
            }
            v_ctx.invoke(L"stroke"_k);
            V v_gh = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_yh - (v_H * V(0.1))), V(0), v_yh});
            v_gh.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, V(0)})});
            v_gh.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, (V(0.35) * v_e)})});
            (v_ctx.at(L"fillStyle"_k) = v_gh);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_yh - (v_H * V(0.1))), v_W, (v_H * V(0.1))});
            (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_col, (V(0.8) * v_e)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_yh - V(1)), v_W, V(2)});
            return {};
        })}
    })});
    v_bgReg({L"bokehBg"_v, record({
        {L"name"_k, L"ボケ玉"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args204) mutable -> V {
            V v_rng = args204[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(12), V(20)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.18), V(0.28)})}});
        })},
        {L"draw"_k, formula([=](Arguments args205) mutable -> V {
            V v_env = args205[0];
            V v_P = args205[1];
            V v_ctx = args205[2];
            V item206 = v_env;
            V v_W = item206[L"W"_k];
            V v_H = item206[L"H"_k];
            V v_sc = item206[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_cols = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]});
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.8))})});
            if(v_dk){
                (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
            }
            for(V v_i = V(0); V(v_i < ([&](V t)->V{return bool(t) ? t : V(12);})(v_P[L"n"_k])); (v_i++)){
                verifyBudget();
                V v_r = (v_U * root[L"rr"_k]({V(0.035), V(0.13), v_s, v_i, V(1)}));
                V v_vx = ((root[L"rs"_k]({v_s, v_i, V(2)}) * v_U) * V(0.03));
                V v_vy = ((-v_U) * root[L"rr"_k]({V(0.01), V(0.04), v_s, v_i, V(3)}));
                V v_x = ((v_wrap({((root[L"r"_k]({v_s, v_i, V(4)}) * v_W) + (v_t * v_vx)), (v_W + (V(2) * v_r))}) - v_r) + ((V(std::sin((((v_t * V(0.4)) + v_i)).number())) * v_U) * V(0.015)));
                V v_y = (v_wrap({((root[L"r"_k]({v_s, v_i, V(5)}) * v_H) + (v_t * v_vy)), (v_H + (V(2) * v_r))}) - v_r);
                V v_c = v_cols[(v_i % v_cols[L"length"_k])];
                V v_a = ((((([&](V t)->V{return bool(t) ? t : V(0.2);})(v_P[L"k"_k]) * v_e) * (V(0.5) + (V(0.5) * root[L"r"_k]({v_s, v_i, V(6)})))) * (V(0.75) + (V(0.25) * V(std::sin((((v_t * (V(0.6) + root[L"r"_k]({v_s, v_i, V(7)}))) + v_i)).number()))))) * (v_dk ? V(1) : V(0.7)));
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_x, v_y, V(0), v_x, v_y, v_r});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_c, (v_a * V(0.7))})});
                v_g.invoke(L"addColorStop"_k, {V(0.8), root[L"rgba"_k]({v_c, v_a})});
                v_g.invoke(L"addColorStop"_k, {V(0.92), root[L"rgba"_k]({v_c, (v_a * V(0.5))})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_c, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_bgReg({L"particlesBg"_v, record({
        {L"name"_k, L"舞い上がる粒"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args207) mutable -> V {
            V v_rng = args207[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(60), V(100)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.65)})}, {L"sq"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"draw"_k, formula([=](Arguments args208) mutable -> V {
            V v_env = args208[0];
            V v_P = args208[1];
            V v_ctx = args208[2];
            V item209 = v_env;
            V v_W = item209[L"W"_k];
            V v_H = item209[L"H"_k];
            V v_sc = item209[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_n = minimum({V(140), round((([&](V t)->V{return bool(t) ? t : V(60);})(v_P[L"n"_k]) * V(std::sqrt((((v_W * v_H) / (V(1920) * V(1080)))).number()))))});
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.6))})});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_v = (v_H * root[L"rr"_k]({V(0.04), V(0.14), v_s, v_i, V(1)}));
                V v_y = ((v_H + V(10)) - v_wrap({((v_t * v_v) + ((root[L"r"_k]({v_s, v_i, V(2)}) * v_H) * V(1.2))), (v_H * V(1.2))}));
                V v_x = ((root[L"r"_k]({v_s, v_i, V(3)}) * v_W) + ((V(std::sin((((v_t * root[L"rr"_k]({V(0.4), V(1.2), v_s, v_i, V(4)})) + v_i)).number())) * v_U) * V(0.02)));
                V v_sz = (v_U * root[L"rr"_k]({V(0.0025), V(0.008), v_s, v_i, V(5)}));
                V v_a = (((([&](V t)->V{return bool(t) ? t : V(0.45);})(v_P[L"k"_k]) * v_e) * v_clamp({(v_y / (v_H * V(0.3)))})) * (V(0.55) + (V(0.45) * root[L"r"_k]({v_s, v_i, V(6)}))));
                if(V(v_a <= V(0.01))){
                    continue;
                }
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                (v_ctx.at(L"fillStyle"_k) = (V(root[L"r"_k]({v_s, v_i, V(7)}) < V(0.22)) ? v_sc[L"accent"_k] : v_layC({v_sc, V(0.6)})));
                if(v_P[L"sq"_k]){
                    v_ctx.invoke(L"fillRect"_k, {(v_x - v_sz), (v_y - v_sz), (v_sz * V(2)), (v_sz * V(2))});
                }else{
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_sz, V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                }
            }
            return {};
        })}
    })});
    v_bgReg({L"ripples"_v, record({
        {L"name"_k, L"波紋"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args210) mutable -> V {
            V v_rng = args210[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"centre"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"life"_k, v_rng.invoke(L"range"_k, {V(1.6), V(2.4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.24), V(0.34)})}});
        })},
        {L"draw"_k, formula([=](Arguments args211) mutable -> V {
            V v_env = args211[0];
            V v_P = args211[1];
            V v_ctx = args211[2];
            V item212 = v_env;
            V v_W = item212[L"W"_k];
            V v_H = item212[L"H"_k];
            V v_sc = item212[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_life = ([&](V t)->V{return bool(t) ? t : V(1.8);})(v_P[L"life"_k]);
            V v_rings = list({});
            if(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k])){
                V v_per = v_env[L"beat"_k][L"len"_k];
                V v_stp = (V(v_per < V(0.4)) ? V(2) : V(1));
                V v_b0 = v_env[L"beat"_k][L"index"_k];
                V v_since = v_env[L"beat"_k][L"since"_k];
                if(([&](V t)->V{return bool(t) ? (v_b0 % V(2)) : t;})(V(v_stp == V(2)))){
                    (v_since += v_per);
                    (v_b0 -= V(1));
                }
                for(V v_j = V(0); V(v_j < V(8)); (v_j++)){
                    verifyBudget();
                    V v_age = (v_since + ((v_j * v_per) * v_stp));
                    if(V(v_age > v_life)){
                        break;
                    }
                    v_rings.invoke(L"push"_k, {list({(v_b0 - (v_j * v_stp)), v_age})});
                }
            }else{
                V v_per = V(0.7);
                V v_idx = V(std::floor(((v_env[L"t"_k] / v_per)).number()));
                for(V v_j = V(0); V(v_j < V(4)); (v_j++)){
                    verifyBudget();
                    V v_age = (v_env[L"t"_k] - ((v_idx - v_j) * v_per));
                    if(V(v_age > v_life)){
                        break;
                    }
                    v_rings.invoke(L"push"_k, {list({(v_idx - v_j), v_age})});
                }
            }
            V sourceentry213 = v_rings;
            for(V entry213 : sourceentry213.each()){
                verifyBudget();
                V item214 = entry213;
                V v_idx = item214[0u];
                V v_age = item214[1u];
                V v_q = v_clamp({(v_age / v_life)});
                V v_r = (v_U * (V(0.05) + (V(0.75) * v_E[L"outCubic"_k]({v_q}))));
                V v_a = (([&](V t)->V{return bool(t) ? t : V(0.2);})(v_P[L"k"_k]) * V(std::pow(((V(1) - v_q)).number(), (V(1.4)).number())));
                V v_x = (v_P[L"centre"_k] ? (v_W / V(2)) : (v_W * root[L"rr"_k]({V(0.15), V(0.85), v_s, v_idx, V(1)})));
                V v_y = (v_P[L"centre"_k] ? (v_H / V(2)) : (v_H * root[L"rr"_k]({V(0.2), V(0.8), v_s, v_idx, V(2)})));
                (v_ctx.at(L"strokeStyle"_k) = root[L"rgba"_k]({v_sc[L"fg"_k], v_a}));
                (v_ctx.at(L"lineWidth"_k) = (v_U * ((V(0.008) * (V(1) - v_q)) + V(0.002))));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
                (v_ctx.at(L"strokeStyle"_k) = root[L"rgba"_k]({v_sc[L"fg"_k], (v_a * V(0.5))}));
                (v_ctx.at(L"lineWidth"_k) = (v_U * V(0.0015)));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_x, v_y, (v_r * V(0.8)), V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_bgReg({L"polka"_v, record({
        {L"name"_k, L"水玉"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args215) mutable -> V {
            V v_rng = args215[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"sp"_k, v_rng.invoke(L"range"_k, {V(0.11), V(0.16)})}, {L"r"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.3)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.09)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args216) mutable -> V {
            V v_env = args216[0];
            V v_P = args216[1];
            V v_ctx = args216[2];
            V item217 = v_env;
            V v_W = item217[L"W"_k];
            V v_H = item217[L"H"_k];
            V v_sc = item217[L"sc"_k];
            V v_sp = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.13);})(v_P[L"sp"_k]));
            V v_r = (v_sp * ([&](V t)->V{return bool(t) ? t : V(0.25);})(v_P[L"r"_k]));
            V v_rh = (v_sp * V(0.866));
            V v_ox = v_wrap({((v_env[L"t"_k] * v_sp) * V(0.25)), v_sp});
            V v_oy = v_wrap({((v_env[L"t"_k] * v_sp) * V(0.15)), (v_rh * V(2))});
            V v_e = v_E[L"outBack"_k]({v_clamp({(v_bgT({v_env}) / V(0.45))}), V(1.5)});
            (v_ctx.at(L"fillStyle"_k) = (v_P[L"acc"_k] ? v_tintC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"k"_k]) * V(1.8))}) : v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"k"_k])})));
            v_ctx.invoke(L"beginPath"_k);
            V v_j = V(0);
            for(V v_y = (v_oy - (v_rh * V(2))); V(v_y < (v_H + v_rh)); ((v_y += v_rh), (v_j++))){
                verifyBudget();
                for(V v_x = ((v_ox - (v_sp * V(2))) + (((v_j & V(1)) * v_sp) / V(2))); V(v_x < (v_W + v_sp)); (v_x += v_sp)){
                    verifyBudget();
                    v_ctx.invoke(L"moveTo"_k, {(v_x + (v_r * v_e)), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, (v_r * v_e), V(0), v_TAU});
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bgReg({L"eqBars"_v, record({
        {L"name"_k, L"背景イコライザー"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args218) mutable -> V {
            V v_rng = args218[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(24), V(32), V(40)})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"bottom"_v, L"bottom"_v, L"mirror"_v, L"center"_v})})}, {L"seg"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.09), V(0.14)})}});
        })},
        {L"draw"_k, formula([=](Arguments args219) mutable -> V {
            V v_env = args219[0];
            V v_P = args219[1];
            V v_ctx = args219[2];
            V item220 = v_env;
            V v_W = item220[L"W"_k];
            V v_H = item220[L"H"_k];
            V v_sc = item220[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_n = ([&](V t)->V{return bool(t) ? t : V(32);})(v_P[L"n"_k]);
            V v_bw = (v_W / v_n);
            V v_t = v_env[L"t"_k];
            V v_en = (V((v_env[L"energy"_k]).present()) ? v_env[L"energy"_k] : (V(0.45) + (V(0.2) * root[L"noise1"_k]({(v_t * V(2)), v_s}))));
            V v_bt = (v_env[L"beat"_k] ? V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(6))).number())) : V(std::exp((((-v_wrap({(v_t * V(2)), V(1)})) * V(4))).number())));
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.4))})});
            V v_mode = ([&](V t)->V{return bool(t) ? t : L"bottom"_v;})(v_P[L"mode"_k]);
            V v_segH = (v_bw * V(0.45));
            V v_main = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.11);})(v_P[L"k"_k])});
            V v_cap = v_tintC({v_sc, V(0.4)});
            V v_bar = formula([=](Arguments args221) mutable -> V {
                V v_x = args221[0];
                V v_y0 = args221[1];
                V v_h = args221[2];
                V v_dir = args221[3];
                if(V(v_h < V(1))){
                    return V{};
                }
                if(v_P[L"seg"_k]){
                    for(V v_y = V(0); V((v_y + (v_segH * V(0.7))) <= v_h); (v_y += v_segH)){
                        verifyBudget();
                        v_ctx.invoke(L"rect"_k, {v_x, (V(v_dir > V(0)) ? (v_y0 + v_y) : ((v_y0 - v_y) - (v_segH * V(0.7)))), (v_bw * V(0.62)), (v_segH * V(0.7))});
                    }
                }else{
                    v_ctx.invoke(L"rect"_k, {v_x, (V(v_dir > V(0)) ? v_y0 : (v_y0 - v_h)), (v_bw * V(0.62)), v_h});
                }
                return {};
            });
            (v_ctx.at(L"fillStyle"_k) = v_main);
            v_ctx.invoke(L"beginPath"_k);
            V v_tops = list({});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_sh = (V(0.55) + (V(0.45) * V(std::sin((((V(3.141592653589793) * (v_i + V(0.5))) / v_n)).number()))));
                V v_nz = (V(0.5) + (V(0.5) * root[L"noise1"_k]({((v_t * V(4)) + (v_i * V(1.7))), (v_s + v_i)})));
                V v_lvl = (v_clamp({(((v_sh * (V(0.25) + (V(0.75) * v_en))) * (V(0.55) + (V(0.45) * v_nz))) + ((v_bt * V(0.18)) * v_nz))}) * v_e);
                V v_h = ((v_H * V(0.32)) * v_lvl);
                V v_x = ((v_i * v_bw) + (v_bw * V(0.19)));
                if(V(v_mode == L"center"_v)){
                    v_bar({v_x, (v_H / V(2)), (v_h * V(0.7)), (-V(1))});
                    v_bar({v_x, (v_H / V(2)), (v_h * V(0.7)), V(1)});
                }else{
                    v_bar({v_x, v_H, v_h, (-V(1))});
                    v_tops.invoke(L"push"_k, {list({v_x, (v_H - v_h)})});
                    if(V(v_mode == L"mirror"_v)){
                        v_bar({v_x, V(0), (v_h * V(0.7)), V(1)});
                    }
                }
            }
            v_ctx.invoke(L"fill"_k);
            if(v_tops[L"length"_k]){
                (v_ctx.at(L"fillStyle"_k) = v_cap);
                v_ctx.invoke(L"beginPath"_k);
                V sourceentry222 = v_tops;
                for(V entry222 : sourceentry222.each()){
                    verifyBudget();
                    V item223 = entry222;
                    V v_x = item223[0u];
                    V v_y = item223[1u];
                    v_ctx.invoke(L"rect"_k, {v_x, (v_y - (v_bw * V(0.3))), (v_bw * V(0.62)), maximum({V(2), (v_bw * V(0.12))})});
                }
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_bgReg({L"borderFrame"_v, record({
        {L"name"_k, L"太枠"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args224) mutable -> V {
            V v_rng = args224[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"th"_k, v_rng.invoke(L"range"_k, {V(0.012), V(0.022)})}, {L"m"_k, v_rng.invoke(L"range"_k, {V(0.03), V(0.05)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"dbl"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"draw"_k, formula([=](Arguments args225) mutable -> V {
            V v_env = args225[0];
            V v_P = args225[1];
            V item226 = v_env;
            V v_W = item226[L"W"_k];
            V v_H = item226[L"H"_k];
            V v_sc = item226[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_m = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_P[L"m"_k]));
            V v_th = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.016);})(v_P[L"th"_k]));
            V v_e = v_E[L"inOutCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.6))})});
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_col = v_firstOK({(v_P[L"acc"_k] ? list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}) : list({v_sc[L"ink"_k], v_sc[L"fg"_k]})), formula([=](Arguments args227) mutable -> V {
                V v_c = args227[0];
                return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.6));
            }), v_sc[L"fg"_k]});
            V v_x0 = (v_m + (v_th / V(2)));
            V v_y0 = (v_m + (v_th / V(2)));
            V v_x1 = ((v_W - v_m) - (v_th / V(2)));
            V v_y1 = ((v_H - v_m) - (v_th / V(2)));
            v_env.invoke(L"polyPartial"_k, {list({list({(v_x0 - (v_th / V(2))), v_y0}), list({v_x1, v_y0}), list({v_x1, (v_y1 + (v_th / V(2)))})}), v_e, v_col, v_th, V(1), V(false)});
            v_env.invoke(L"polyPartial"_k, {list({list({(v_x1 + (v_th / V(2))), v_y1}), list({v_x0, v_y1}), list({v_x0, (v_y0 - (v_th / V(2)))})}), v_e, v_col, v_th, V(1), V(false)});
            if(v_P[L"dbl"_k]){
                V v_m2 = (v_m + (v_th * V(2.4)));
                V v_lw = maximum({V(1), (v_th * V(0.18))});
                v_env.invoke(L"polyPartial"_k, {list({list({v_m2, v_m2}), list({(v_W - v_m2), v_m2}), list({(v_W - v_m2), (v_H - v_m2)}), list({v_m2, (v_H - v_m2)}), list({v_m2, v_m2})}), v_e, v_col, v_lw, V(0.45), V(false)});
            }
            return {};
        })}
    })});
    v_bgReg({L"letterbox"_v, record({
        {L"name"_k, L"シネスコ帯"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args228) mutable -> V {
            V v_rng = args228[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.085), V(0.11)})}, {L"line"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"draw"_k, formula([=](Arguments args229) mutable -> V {
            V v_env = args229[0];
            V v_P = args229[1];
            V v_ctx = args229[2];
            V item230 = v_env;
            V v_W = item230[L"W"_k];
            V v_H = item230[L"H"_k];
            V v_sc = item230[L"sc"_k];
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_bgT({v_env}) / V(0.55))})});
            V v_bh = ((V(v_W >= v_H) ? (v_H * ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_P[L"k"_k])) : (v_H * V(0.05))) * v_e);
            if(V(v_bh < V(0.5))){
                return V{};
            }
            (v_ctx.at(L"fillStyle"_k) = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.85)}) : root[L"mix"_k]({v_sc[L"fg"_k], L"#000000"_v, V(0.3)})));
            v_ctx.invoke(L"fillRect"_k, {V(0), (-V(1)), v_W, (v_bh + V(1))});
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_H - v_bh), v_W, (v_bh + V(1))});
            (v_ctx.at(L"fillStyle"_k) = (v_isDark({v_sc[L"bg"_k]}) ? v_layC({v_sc, V(0.3)}) : v_tintC({v_sc, V(0.6)})));
            if(([&](V t)->V{return bool(t) ? t : v_isDark({v_sc[L"bg"_k]});})(v_P[L"line"_k])){
                v_ctx.invoke(L"fillRect"_k, {V(0), v_bh, v_W, maximum({V(1.2), (v_H * V(0.0015))})});
                v_ctx.invoke(L"fillRect"_k, {V(0), ((v_H - v_bh) - maximum({V(1.2), (v_H * V(0.0015))})), v_W, maximum({V(1.2), (v_H * V(0.0015))})});
            }
            return {};
        })}
    })});
    v_bgReg({L"noiseField"_v, record({
        {L"name"_k, L"ノイズの揺らぎ"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args231) mutable -> V {
            V v_rng = args231[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(14), V(22)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.085)})}, {L"th"_k, v_rng.invoke(L"range"_k, {V(0.56), V(0.66)})}});
        })},
        {L"draw"_k, formula([=](Arguments args232) mutable -> V {
            V v_env = args232[0];
            V v_P = args232[1];
            V v_ctx = args232[2];
            V item233 = v_env;
            V v_W = item233[L"W"_k];
            V v_H = item233[L"H"_k];
            V v_sc = item233[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_cell = (v_Umin({v_env}) / ([&](V t)->V{return bool(t) ? t : V(18);})(v_P[L"n"_k]));
            V v_t = v_env[L"t"_k];
            V v_st = v_env[L"step"_k];
            V v_cols = V(std::ceil(((v_W / v_cell)).number()));
            V v_rows = V(std::ceil(((v_H / v_cell)).number()));
            V v_th = ([&](V t)->V{return bool(t) ? t : V(0.6);})(v_P[L"th"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"k"_k]);
            V v_paths = list({makePath(), makePath(), makePath()});
            V v_acc = makePath();
            V v_e = v_clamp({(v_bgT({v_env}) / V(0.3))});
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                V v_shift = (V(root[L"r"_k]({v_s, v_j, v_st, V(7)}) < V(0.05)) ? (round((root[L"rs"_k]({v_s, v_j, v_st, V(8)}) * V(4))) * v_cell) : V(0));
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_v = (V(0.5) + (V(0.5) * ((root[L"noise1"_k]({((v_i * V(0.23)) + (v_t * V(0.7))), (v_s + (v_j * V(31)))}) * V(0.6)) + (root[L"noise1"_k]({((v_j * V(0.29)) - (v_t * V(0.5))), ((v_s + (v_i * V(17))) + V(999))}) * V(0.4)))));
                    (v_v += ((root[L"r"_k]({v_s, v_i, v_j, v_st}) - V(0.5)) * V(0.12)));
                    if(V(v_v < (v_th + ((V(1) - v_e) * V(0.4))))){
                        continue;
                    }
                    V v_lv = (V(v_v > (v_th + V(0.2))) ? V(2) : (V(v_v > (v_th + V(0.1))) ? V(1) : V(0)));
                    (V(root[L"r"_k]({v_s, v_i, v_j, (v_st >> V(1))}) < V(0.01)) ? v_acc : v_paths[v_lv]).invoke(L"rect"_k, {((v_i * v_cell) + v_shift), (v_j * v_cell), (v_cell - V(1)), (v_cell - V(1))});
                }
            }
            list({V(0.6), V(1), V(1.6)}).invoke(L"forEach"_k, {formula([&](Arguments args234) mutable -> V {
                V v_m = args234[0];
                V v_l = args234[1];
                (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, (v_k * v_m)}));
                v_ctx.invoke(L"fill"_k, {v_paths[v_l]});
                return {};
            })});
            (v_ctx.at(L"fillStyle"_k) = v_tintC({v_sc, V(0.3)}));
            v_ctx.invoke(L"fill"_k, {v_acc});
            return {};
        })}
    })});
    V v_KM = formula([=](Arguments args235) mutable -> V {
        V v_env = args235[0];
        return v_clamp({(([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]) * V(1.25)), V(0), V(1.25)});
    });
    V v_cuOf = formula([=](Arguments args236) mutable -> V {
        V v_env = args236[0];
        return v_clamp({(v_env[L"lt"_k] / maximum({V(0.3), v_env[L"cut"_k][L"dur"_k]}))});
    });
    V v_panP = formula([=](Arguments args237) mutable -> V {
        V v_u = args237[0];
        return ((v_u * V(0.6)) + (v_E[L"inOutSine"_k]({v_u}) * V(0.4)));
    });
    V v_lagOf = formula([=](Arguments args238) mutable -> V {
        V v_env = args238[0];
        return maximum({V(0), (([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]) - v_env[L"lt"_k])});
    });
    v_reg({L"cam"_v, L"pullOut"_v, record({
        {L"name"_k, L"引き"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args239) mutable -> V {
            V v_rng = args239[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.09)})}});
        })},
        {L"get"_k, formula([=](Arguments args240) mutable -> V {
            V v_env = args240[0];
            V v_P = args240[1];
            return record({{L"s"_k, (V(1) + ((([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"a"_k]) * v_KM({v_env})) * (V(1) - v_E[L"outCubic"_k]({v_cuOf({v_env})}))))}});
        })}
    })});
    v_reg({L"cam"_v, L"panL"_v, record({
        {L"name"_k, L"左パン"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args241) mutable -> V {
            V v_rng = args241[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.018), V(0.028)})}});
        })},
        {L"get"_k, formula([=](Arguments args242) mutable -> V {
            V v_env = args242[0];
            V v_P = args242[1];
            return record({{L"x"_k, (((((v_panP({v_cuOf({v_env})}) - V(0.5)) * V(2)) * v_env[L"W"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.022);})(v_P[L"a"_k])) * v_KM({v_env}))}, {L"s"_k, V(1.02)}});
        })}
    })});
    v_reg({L"cam"_v, L"panR"_v, record({
        {L"name"_k, L"右パン"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args243) mutable -> V {
            V v_rng = args243[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.018), V(0.028)})}});
        })},
        {L"get"_k, formula([=](Arguments args244) mutable -> V {
            V v_env = args244[0];
            V v_P = args244[1];
            return record({{L"x"_k, (((((-(v_panP({v_cuOf({v_env})}) - V(0.5))) * V(2)) * v_env[L"W"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.022);})(v_P[L"a"_k])) * v_KM({v_env}))}, {L"s"_k, V(1.02)}});
        })}
    })});
    v_reg({L"cam"_v, L"tiltUp"_v, record({
        {L"name"_k, L"ティルト"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args245) mutable -> V {
            V v_rng = args245[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.02), V(0.03)})}});
        })},
        {L"get"_k, formula([=](Arguments args246) mutable -> V {
            V v_env = args246[0];
            V v_P = args246[1];
            return record({{L"y"_k, (((((v_panP({v_cuOf({v_env})}) - V(0.5)) * V(2)) * v_env[L"H"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.025);})(v_P[L"a"_k])) * v_KM({v_env}))}, {L"s"_k, V(1.02)}});
        })}
    })});
    v_reg({L"cam"_v, L"dutch"_v, record({
        {L"name"_k, L"ダッチ"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args247) mutable -> V {
            V v_rng = args247[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(2.5), V(4.5)})}});
        })},
        {L"get"_k, formula([=](Arguments args248) mutable -> V {
            V v_env = args248[0];
            V v_P = args248[1];
            V v_K = v_KM({v_env});
            return record({{L"rot"_k, ((([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]) * minimum({V(5), (([&](V t)->V{return bool(t) ? t : V(3.5);})(v_P[L"a"_k]) * v_K)})) * v_E[L"inOutSine"_k]({v_clamp({(v_env[L"lt"_k] / maximum({V(0.3), (v_env[L"cut"_k][L"dur"_k] * V(0.8))}))})}))}, {L"s"_k, (V(1) + ((V(0.03) * v_K) * v_cuOf({v_env})))}});
        })}
    })});
    v_reg({L"cam"_v, L"handheld"_v, record({
        {L"name"_k, L"手持ち"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args249) mutable -> V {
            V v_rng = args249[0];
            return record({{L"f"_k, v_rng.invoke(L"range"_k, {V(0.8), V(1.3)})}});
        })},
        {L"get"_k, formula([=](Arguments args250) mutable -> V {
            V v_env = args250[0];
            V v_P = args250[1];
            V v_K = v_KM({v_env});
            V v_f = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"f"_k]);
            V v_t = v_env[L"lt"_k];
            V v_sd = (v_env[L"cut"_k][L"seed"_k] | V(0));
            return record({{L"x"_k, (((((root[L"noise1"_k]({((v_t * v_f) * V(1.1)), v_sd}) * V(0.7)) + (root[L"noise1"_k]({((v_t * v_f) * V(2.9)), (v_sd + V(1))}) * V(0.3))) * v_env[L"W"_k]) * V(0.007)) * v_K)}, {L"y"_k, (((((root[L"noise1"_k]({((v_t * v_f) * V(0.9)), (v_sd + V(2))}) * V(0.7)) + (root[L"noise1"_k]({((v_t * v_f) * V(3.3)), (v_sd + V(3))}) * V(0.3))) * v_env[L"H"_k]) * V(0.009)) * v_K)}, {L"rot"_k, ((root[L"noise1"_k]({((v_t * v_f) * V(0.8)), (v_sd + V(4))}) * V(0.7)) * v_K)}, {L"s"_k, V(1.012)}});
        })}
    })});
    v_reg({L"cam"_v, L"beatPunch"_v, record({
        {L"name"_k, L"拍でズーム"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args251) mutable -> V {
            V v_rng = args251[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.03), V(0.045)})}});
        })},
        {L"get"_k, formula([=](Arguments args252) mutable -> V {
            V v_env = args252[0];
            V v_P = args252[1];
            V v_since;
            V v_len = V(0.5);
            if(v_env[L"beat"_k]){
                (v_len = v_env[L"beat"_k][L"len"_k]);
                (v_since = (v_env[L"beat"_k][L"since"_k] - v_lagOf({v_env})));
                if(V(v_since < V(0))){
                    (v_since += v_len);
                }
            }else{
                (v_since = v_wrap({v_env[L"lt"_k], V(0.5)}));
            }
            V v_k = V(std::exp((((-v_since) * V(9))).number()));
            return record({{L"s"_k, (V(1) + ((([&](V t)->V{return bool(t) ? t : V(0.035);})(v_P[L"a"_k]) * v_KM({v_env})) * v_k))}, {L"y"_k, ((((-v_env[L"H"_k]) * V(0.004)) * v_KM({v_env})) * v_k)}});
        })}
    })});
    v_reg({L"cam"_v, L"whipIn"_v, record({
        {L"name"_k, L"ホイップイン"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"strong"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args253) mutable -> V {
            V v_rng = args253[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({L"L"_v, L"R"_v, L"L"_v, L"R"_v, L"U"_v, L"D"_v})})}, {L"d"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.24)})}});
        })},
        {L"get"_k, formula([=](Arguments args254) mutable -> V {
            V v_env = args254[0];
            V v_P = args254[1];
            V v_K = v_KM({v_env});
            V v_r = (V(1) - v_E[L"outExpo"_k]({v_clamp({(v_env[L"lt"_k] / V(0.3))})}));
            V v_d = ((([&](V t)->V{return bool(t) ? t : V(0.2);})(v_P[L"d"_k]) * v_K) * v_r);
            if(V(v_r <= V(0.001))){
                return record();
            }
            V v_sg = (([&](V t)->V{return bool(t) ? t : V(v_P[L"dir"_k] == L"U"_v);})(V(v_P[L"dir"_k] == L"L"_v)) ? (-V(1)) : V(1));
            V v_hor = ([&](V t)->V{return bool(t) ? t : V(v_P[L"dir"_k] == L"R"_v);})(V(v_P[L"dir"_k] == L"L"_v));
            return record({{L"x"_k, (v_hor ? ((v_sg * v_env[L"W"_k]) * v_d) : V(0))}, {L"y"_k, (v_hor ? V(0) : (((v_sg * v_env[L"H"_k]) * v_d) * V(0.7)))}, {L"skx"_k, (v_hor ? (((v_sg * V(9)) * v_r) * v_K) : V(0))}, {L"s"_k, (V(1) + (V(0.04) * v_r))}, {L"blur"_k, ((V(22) * v_K) * v_r)}});
        })}
    })});
    v_reg({L"cam"_v, L"crashZoom"_v, record({
        {L"name"_k, L"クラッシュズーム"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"strong"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args255) mutable -> V {
            V v_rng = args255[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {V(0.6), V(0.75)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.11)})}});
        })},
        {L"get"_k, formula([=](Arguments args256) mutable -> V {
            V v_env = args256[0];
            V v_P = args256[1];
            V v_K = v_KM({v_env});
            V v_dur = v_env[L"cut"_k][L"dur"_k];
            V v_tc = (V(v_dur < V(0.8)) ? (v_dur * V(0.5)) : maximum({(v_dur * ([&](V t)->V{return bool(t) ? t : V(0.65);})(v_P[L"at"_k])), (v_dur - V(0.6))}));
            V v_dt = (v_env[L"lt"_k] - v_tc);
            if(V(v_dt < V(0))){
                return record({{L"s"_k, (V(1) - ((V(0.008) * v_K) * v_clamp({(((v_env[L"lt"_k] - v_tc) + V(0.25)) / V(0.25))})))}});
            }
            V v_q = v_E[L"outExpo"_k]({v_clamp({(v_dt / V(0.1))})});
            V v_sd = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_sh = (V(std::exp((((-v_dt) * V(6))).number())) * v_q);
            return record({{L"s"_k, (V(1) + (minimum({V(0.12), (([&](V t)->V{return bool(t) ? t : V(0.1);})(v_P[L"a"_k]) * v_K)}) * v_q))}, {L"blur"_k, ((V(12) * v_K) * maximum({V(0), (V(1) - (V(std::abs(((v_dt - V(0.05))).number())) / V(0.08)))}))}, {L"x"_k, ((((root[L"rs"_k]({v_sd, v_env[L"step"_k], V(1)}) * v_env[L"W"_k]) * V(0.004)) * v_sh) * v_K)}, {L"y"_k, ((((root[L"rs"_k]({v_sd, v_env[L"step"_k], V(2)}) * v_env[L"H"_k]) * V(0.004)) * v_sh) * v_K)}});
        })}
    })});
    v_reg({L"cam"_v, L"bounce"_v, record({
        {L"name"_k, L"バウンス"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args257) mutable -> V {
            V v_rng = args257[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.065)})}});
        })},
        {L"get"_k, formula([=](Arguments args258) mutable -> V {
            V v_env = args258[0];
            V v_P = args258[1];
            V v_K = v_KM({v_env});
            V v_t = v_env[L"lt"_k];
            V v_d = V(std::exp((((-v_t) * V(5.5))).number()));
            return record({{L"s"_k, (V(1) - (((([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"a"_k]) * v_K) * v_d) * V(std::cos(((v_t * V(16))).number()))))}, {L"y"_k, (((((-v_env[L"H"_k]) * V(0.012)) * v_K) * v_d) * V(std::sin(((v_t * V(16))).number())))}});
        })}
    })});
    v_reg({L"cam"_v, L"roll"_v, record({
        {L"name"_k, L"ロール"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args259) mutable -> V {
            V v_rng = args259[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(2.5), V(4)})}});
        })},
        {L"get"_k, formula([=](Arguments args260) mutable -> V {
            V v_env = args260[0];
            V v_P = args260[1];
            return record({{L"rot"_k, (((([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]) * (v_cuOf({v_env}) - V(0.5))) * ([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"a"_k])) * v_KM({v_env}))}, {L"s"_k, V(1.025)}});
        })}
    })});
    v_reg({L"cam"_v, L"driftDiag"_v, record({
        {L"name"_k, L"斜めドリフト"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args261) mutable -> V {
            V v_rng = args261[0];
            return record({{L"dx"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"dy"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"get"_k, formula([=](Arguments args262) mutable -> V {
            V v_env = args262[0];
            V v_P = args262[1];
            V v_K = v_KM({v_env});
            V v_u = ((v_E[L"inOutSine"_k]({v_cuOf({v_env})}) * V(0.5)) + (v_cuOf({v_env}) * V(0.5)));
            return record({{L"x"_k, (((((v_u - V(0.5)) * v_env[L"W"_k]) * V(0.035)) * v_K) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dx"_k]))}, {L"y"_k, (((((v_u - V(0.5)) * v_env[L"H"_k]) * V(0.03)) * v_K) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dy"_k]))}, {L"s"_k, (V(1.02) + ((V(0.025) * v_K) * v_u))}});
        })}
    })});
    v_reg({L"cam"_v, L"shakeHard"_v, record({
        {L"name"_k, L"強い揺れ"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"strong"_k, V(true)},
        {L"get"_k, formula([=](Arguments args263) mutable -> V {
            V v_env = args263[0];
            V v_K = v_KM({v_env});
            V v_amp = (V(std::exp((((-v_env[L"lt"_k]) * V(4.5))).number())) * v_K);
            if(V(v_amp < V(0.01))){
                return record();
            }
            V v_sd = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_st = v_env[L"step"_k];
            return record({{L"x"_k, (((root[L"rs"_k]({v_sd, v_st, V(1)}) * v_env[L"W"_k]) * V(0.022)) * v_amp)}, {L"y"_k, (((root[L"rs"_k]({v_sd, v_st, V(2)}) * v_env[L"H"_k]) * V(0.02)) * v_amp)}, {L"rot"_k, ((root[L"rs"_k]({v_sd, v_st, V(3)}) * V(1.6)) * v_amp)}, {L"s"_k, (V(1) + (V(0.03) * v_amp))}, {L"blur"_k, (V(2.5) * v_amp)}});
        })}
    })});
    v_reg({L"cam"_v, L"dollyIn"_v, record({
        {L"name"_k, L"ドリー"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args264) mutable -> V {
            V v_rng = args264[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.11)})}});
        })},
        {L"get"_k, formula([=](Arguments args265) mutable -> V {
            V v_env = args265[0];
            V v_P = args265[1];
            V v_K = v_KM({v_env});
            V v_q = v_E[L"inCubic"_k]({v_cuOf({v_env})});
            return record({{L"s"_k, (V(1) + (minimum({V(0.14), (([&](V t)->V{return bool(t) ? t : V(0.1);})(v_P[L"a"_k]) * v_K)}) * v_q))}, {L"y"_k, ((((-v_env[L"H"_k]) * V(0.008)) * v_K) * v_q)}});
        })}
    })});
    V v_stepCache = cache();
    V v_stepTimes = formula([=](Arguments args266) mutable -> V {
        V v_env = args266[0];
        V v_n = args266[1];
        V v_c = v_env[L"cut"_k];
        V v_ts = v_stepCache.invoke(L"get"_k, {v_c});
        if(([&](V t)->V{return bool(t) ? V(v_ts[L"n"_k] == v_n) : t;})(v_ts)){
            return v_ts[L"v"_k];
        }
        V v_beats = ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"beats"_k] : t;})(v_env[L"plan"_k]));
        V v_v = list({});
        if(v_beats[L"length"_k]){
            V sourceentry267 = v_beats;
            for(V entry267 : sourceentry267.each()){
                verifyBudget();
                V v_b = entry267;
                if(([&](V t)->V{return bool(t) ? t : V(v_b >= (v_c[L"end"_k] - V(0.15)));})(V(v_b <= (v_c[L"start"_k] + V(0.2))))){
                    continue;
                }
                V v_r = (v_b - v_c[L"start"_k]);
                if(([&](V t)->V{return bool(t) ? t : V((v_r - v_v[(v_v[L"length"_k] - V(1))]) >= V(0.3));})(V(!v_v[L"length"_k]))){
                    v_v.invoke(L"push"_k, {v_r});
                }
                if(V(v_v[L"length"_k] >= v_n)){
                    break;
                }
            }
        }
        if(V(!v_v[L"length"_k])){
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_v.invoke(L"push"_k, {((v_c[L"dur"_k] * (v_i + V(1))) / (v_n + V(1)))});
            }
        }
        v_stepCache.invoke(L"set"_k, {v_c, record({{L"n"_k, v_n}, {L"v"_k, v_v}})});
        return v_v;
    });
    v_reg({L"cam"_v, L"stepZoom"_v, record({
        {L"name"_k, L"段階ズーム"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args268) mutable -> V {
            V v_rng = args268[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.045)})}});
        })},
        {L"get"_k, formula([=](Arguments args269) mutable -> V {
            V v_env = args269[0];
            V v_P = args269[1];
            V v_K = v_KM({v_env});
            V v_a = (([&](V t)->V{return bool(t) ? t : V(0.04);})(v_P[L"a"_k]) * v_K);
            V v_s = V(1);
            V v_blur = V(0);
            V sourceentry270 = v_stepTimes({v_env, ([&](V t)->V{return bool(t) ? t : V(2);})(v_P[L"n"_k])});
            for(V entry270 : sourceentry270.each()){
                verifyBudget();
                V v_ti = entry270;
                V v_d = (v_env[L"lt"_k] - v_ti);
                if(V(v_d < V(0))){
                    continue;
                }
                (v_s += (v_a * v_E[L"outExpo"_k]({v_clamp({(v_d / V(0.07))})})));
                (v_blur += ((V(5) * v_K) * (V(1) - v_clamp({(v_d / V(0.06))}))));
            }
            return record({{L"s"_k, minimum({V(1.15), v_s})}, {L"blur"_k, v_blur}});
        })}
    })});
    V v_bell = formula([=](Arguments args271) mutable -> V {
        V v_k = args271[0];
        return V(std::sin(((V(3.141592653589793) * v_clamp({v_k}))).number()));
    });
    V v_evS = formula([=](Arguments args272) mutable -> V {
        V v_ev = args272[0];
        return root[L"h"_k]({round((v_ev[L"t"_k] * V(1000))), V(7331)});
    });
    V v_ampOf = formula([=](Arguments args273) mutable -> V {
        V v_ev = args273[0];
        return v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_ev[L"amp"_k]), V(0.3), V(1.6)});
    });
    V v_cover = formula([=](Arguments args274) mutable -> V {
        V v_k = args274[0];
        V v_b = args274[1];
        V v_inE = fallback(args274[2], v_E[L"inCubic"_k]);
        V v_outE = fallback(args274[3], v_E[L"outCubic"_k]);
        return (V(v_k < v_b) ? v_inE({(v_k / v_b)}) : (V(1) - v_outE({((v_k - v_b) / maximum({V(0.01), (V(1) - v_b)}))})));
    });
    V v_inkOf = formula([=](Arguments args275) mutable -> V {
        V v_sc = args275[0];
        return v_firstOK({list({v_sc[L"ink"_k], v_sc[L"fg"_k]}), formula([=](Arguments args276) mutable -> V {
            V v_c = args276[0];
            return V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.6));
        }), v_sc[L"fg"_k]});
    });
    V v_fxReg = formula([=](Arguments args277) mutable -> V {
        V v_k = args277[0];
        V v_d = args277[1];
        return v_reg({L"fx"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args278) mutable -> V {
                V v_ctx = args278[0];
                V v_ev = args278[1];
                V v_k2 = args278[2];
                V v_I = args278[3];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup279{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_ctx, v_ev, v_k2, v_I});
                }}
                return {};
            })}
        })})});
    });
    v_fxReg({L"panelWipe"_v, record({
        {L"name"_k, L"パネルワイプ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(5)},
        {L"pre"_k, V(2)},
        {L"amp"_k, V(1)},
        {L"draw"_k, formula([=](Arguments args280) mutable -> V {
            V v_ctx = args280[0];
            V v_ev = args280[1];
            V v_k = args280[2];
            V v_I = args280[3];
            V item281 = v_I;
            V v_cw = item281[L"cw"_k];
            V v_ch = item281[L"ch"_k];
            V v_sc = item281[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_b = V(0.4);
            V v_dir = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_vert = V(root[L"r"_k]({v_s, V(2)}) < V(0.28));
            V v_L = (v_vert ? v_ch : v_cw);
            V v_M = (v_vert ? v_cw : v_ch);
            V v_sl = (v_M * V(0.3));
            V v_a0;
            V v_a1;
            if(V(v_k < v_b)){
                (v_a0 = V(0));
                (v_a1 = v_E[L"outCubic"_k]({(v_k / v_b)}));
            }else{
                (v_a0 = v_E[L"inCubic"_k]({((v_k - v_b) / (V(1) - v_b))}));
                (v_a1 = V(1));
            }
            V v_pt = formula([=](Arguments args282) mutable -> V {
                V v_X = args282[0];
                V v_Y = args282[1];
                V v_x = (V(v_dir > V(0)) ? v_X : (v_L - v_X));
                return (v_vert ? list({v_Y, v_x}) : list({v_x, v_Y}));
            });
            V v_band = formula([=](Arguments args283) mutable -> V {
                V v_u0 = args283[0];
                V v_u1 = args283[1];
                V v_col = args283[2];
                if(V((v_u1 - v_u0) <= V(0.0005))){
                    return V{};
                }
                V v_X0 = (v_u0 * (v_L + v_sl));
                V v_X1 = (v_u1 * (v_L + v_sl));
                V v_q = list({v_pt({v_X0, V(0)}), v_pt({v_X1, V(0)}), v_pt({(v_X1 - v_sl), v_M}), v_pt({(v_X0 - v_sl), v_M})});
                (v_ctx.at(L"fillStyle"_k) = v_col);
                v_ctx.invoke(L"beginPath"_k);
                v_q.invoke(L"forEach"_k, {formula([&](Arguments args284) mutable -> V {
                    V v_p = args284[0];
                    V v_i = args284[1];
                    return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
                })});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
                return {};
            });
            V v_second = v_best({list({v_sc[L"ink"_k], v_sc[L"fg"_k], v_sc[L"bg"_k]}), v_sc[L"accent"_k]});
            if(V(v_k < v_b)){
                v_band({v_a1, minimum({V(1), (v_a1 + V(0.06))}), v_second});
            }else{
                v_band({maximum({V(0), (v_a0 - V(0.06))}), v_a0, v_second});
            }
            v_band({v_a0, v_a1, v_sc[L"accent"_k]});
            return {};
        })}
    })});
    v_fxReg({L"irisTrans"_v, record({
        {L"name"_k, L"アイリス"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(8)},
        {L"pre"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"draw"_k, formula([=](Arguments args285) mutable -> V {
            V v_ctx = args285[0];
            V v_ev = args285[1];
            V v_k = args285[2];
            V v_I = args285[3];
            V item286 = v_I;
            V v_cw = item286[L"cw"_k];
            V v_ch = item286[L"ch"_k];
            V v_sc = item286[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_c = v_cover({v_k, V(0.5)});
            V v_cx = ((v_cw / V(2)) + ((root[L"rs"_k]({v_s, V(1)}) * v_cw) * V(0.08)));
            V v_cy = ((v_ch / V(2)) + ((root[L"rs"_k]({v_s, V(2)}) * v_ch) * V(0.06)));
            V v_R = V(std::hypot((maximum({v_cx, (v_cw - v_cx)})).number(), (maximum({v_cy, (v_ch - v_cy)})).number()));
            V v_r = (v_R * (V(1) - v_c));
            (v_ctx.at(L"fillStyle"_k) = (v_isDark({v_sc[L"bg"_k]}) ? L"#000000"_v : (v_isDark({v_sc[L"ink"_k]}) ? v_sc[L"ink"_k] : L"#111111"_v)));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {V(0), V(0), v_cw, v_ch});
            if(V(v_r > V(0.5))){
                v_ctx.invoke(L"moveTo"_k, {(v_cx + v_r), v_cy});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
            }
            v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
            if(([&](V t)->V{return bool(t) ? V(v_c > V(0.02)) : t;})(V(v_r > V(1)))){
                (v_ctx.at(L"strokeStyle"_k) = v_sc[L"accent"_k]);
                (v_ctx.at(L"lineWidth"_k) = maximum({V(2), (v_ch * V(0.008))}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_fxReg({L"doors"_v, record({
        {L"name"_k, L"扉"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(8)},
        {L"pre"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"draw"_k, formula([=](Arguments args287) mutable -> V {
            V v_ctx = args287[0];
            V v_ev = args287[1];
            V v_k = args287[2];
            V v_I = args287[3];
            V item288 = v_I;
            V v_cw = item288[L"cw"_k];
            V v_ch = item288[L"ch"_k];
            V v_sc = item288[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_c = v_cover({v_k, V(0.5), v_E[L"inQuad"_k], v_E[L"outCubic"_k]});
            V v_vert = V(root[L"r"_k]({v_s, V(3)}) < V(0.3));
            if(V(v_c <= V(0.001))){
                return V{};
            }
            V v_L = (v_vert ? v_ch : v_cw);
            V v_half = (((v_L / V(2)) * v_c) + V(1));
            V v_lw = maximum({V(2), (minimum({v_cw, v_ch}) * V(0.008))});
            V v_col = v_inkOf({v_sc});
            V v_R = formula([=](Arguments args289) mutable -> V {
                V v_a = args289[0];
                V v_b = args289[1];
                V v_w = args289[2];
                V v_h = args289[3];
                return (v_vert ? v_ctx.invoke(L"fillRect"_k, {v_b, v_a, v_h, v_w}) : v_ctx.invoke(L"fillRect"_k, {v_a, v_b, v_w, v_h}));
            });
            V v_M = (v_vert ? v_cw : v_ch);
            (v_ctx.at(L"fillStyle"_k) = v_col);
            v_R({V(0), V(0), v_half, v_M});
            v_R({(v_L - v_half), V(0), v_half, v_M});
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"accent"_k]);
            v_R({(v_half - v_lw), V(0), v_lw, v_M});
            v_R({(v_L - v_half), V(0), v_lw, v_M});
            (v_ctx.at(L"globalAlpha"_k) = V(0.35));
            v_R({(v_half - (v_lw * V(4))), V(0), (v_lw * V(0.5)), v_M});
            v_R({((v_L - v_half) + (v_lw * V(3.5))), V(0), (v_lw * V(0.5)), v_M});
            return {};
        })}
    })});
    v_fxReg({L"blindsTrans"_v, record({
        {L"name"_k, L"ブラインド"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(6)},
        {L"pre"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"draw"_k, formula([=](Arguments args290) mutable -> V {
            V v_ctx = args290[0];
            V v_ev = args290[1];
            V v_k = args290[2];
            V v_I = args290[3];
            V item291 = v_I;
            V v_cw = item291[L"cw"_k];
            V v_ch = item291[L"ch"_k];
            V v_sc = item291[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_c = v_cover({v_k, V(0.5)});
            V v_n = (V(7) + (root[L"h"_k]({v_s, V(4)}) % V(6)));
            V v_vert = V(root[L"r"_k]({v_s, V(5)}) < V(0.35));
            if(V(v_c <= V(0.001))){
                return V{};
            }
            V v_L = (v_vert ? v_cw : v_ch);
            V v_M = (v_vert ? v_ch : v_cw);
            V v_slat = (v_L / v_n);
            (v_ctx.at(L"fillStyle"_k) = (V(root[L"r"_k]({v_s, V(6)}) < V(0.5)) ? v_sc[L"accent"_k] : v_inkOf({v_sc})));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_ci = v_clamp({((v_c * V(1.35)) - ((v_i / v_n) * V(0.35)))});
                V v_h = ((v_slat * v_ci) + (V(v_ci >= V(1)) ? V(1) : V(0)));
                if(V(v_h <= V(0.2))){
                    continue;
                }
                if(v_vert){
                    v_ctx.invoke(L"rect"_k, {(v_i * v_slat), V(0), v_h, v_M});
                }else{
                    v_ctx.invoke(L"rect"_k, {V(0), (v_i * v_slat), v_M, v_h});
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_fxReg({L"rgbSplit"_v, record({
        {L"name"_k, L"RGB分離"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args292) mutable -> V {
            V v_ctx = args292[0];
            V v_ev = args292[1];
            V v_k = args292[2];
            V v_I = args292[3];
            V item293 = v_I;
            V v_cw = item293[L"cw"_k];
            V v_ch = item293[L"ch"_k];
            V v_S = item293[L"S"_k];
            V v_sc = item293[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_a = v_ampOf({v_ev});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_st = (v_I[L"step"_k] + v_evS({v_ev}));
            V v_d = maximum({V(2), (((v_cw * (V(0.006) + (V(0.01) * root[L"r"_k]({v_st, V(5)})))) * v_a) * (V(1) - (V(0.6) * v_k)))});
            V v_dy = (((root[L"rs"_k]({v_st, V(6)}) * v_ch) * V(0.004)) * v_a);
            V v_hw = maximum({V(2), round((v_cw / V(2)))});
            V v_hh = maximum({V(2), round((v_ch / V(2)))});
            V v_tint = formula([=](Arguments args294) mutable -> V {
                V v_T = args294[0];
                V v_c = args294[1];
                V v_x = v_T.invoke(L"getContext"_k, {L"2d"_v});
                v_x.invoke(L"save"_k);
                v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
                (v_x.at(L"globalAlpha"_k) = V(1));
                (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
                v_x.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_hw, v_hh});
                (v_x.at(L"globalCompositeOperation"_k) = L"difference"_v);
                (v_x.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                v_x.invoke(L"fillRect"_k, {V(0), V(0), v_hw, v_hh});
                if(v_dk){
                    (v_x.at(L"globalCompositeOperation"_k) = L"multiply"_v);
                    (v_x.at(L"fillStyle"_k) = v_c);
                    v_x.invoke(L"fillRect"_k, {V(0), V(0), v_hw, v_hh});
                }else{
                    (v_x.at(L"fillStyle"_k) = L"#ffffff"_v);
                    v_x.invoke(L"fillRect"_k, {V(0), V(0), v_hw, v_hh});
                    (v_x.at(L"globalCompositeOperation"_k) = L"screen"_v);
                    (v_x.at(L"fillStyle"_k) = v_c);
                    v_x.invoke(L"fillRect"_k, {V(0), V(0), v_hw, v_hh});
                }
                v_x.invoke(L"restore"_k);
                return v_T;
            });
            V v_T1 = v_tint({v_I.invoke(L"tmp"_k, {v_hw, v_hh}), L"#FF2A2A"_v});
            V v_T2 = v_tint({v_I.invoke(L"tmp2"_k, {v_hw, v_hh}), L"#1EE6FF"_v});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            (v_ctx.at(L"globalAlpha"_k) = V(0.9));
            v_ctx.invoke(L"drawImage"_k, {v_T1, V(0), V(0), v_hw, v_hh, (-v_d), (-v_dy), v_cw, v_ch});
            v_ctx.invoke(L"drawImage"_k, {v_T2, V(0), V(0), v_hw, v_hh, v_d, v_dy, v_cw, v_ch});
            return {};
        })}
    })});
    v_fxReg({L"smear"_v, record({
        {L"name"_k, L"横スミア"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args295) mutable -> V {
            V v_ctx = args295[0];
            V v_ev = args295[1];
            V v_k = args295[2];
            V v_I = args295[3];
            V item296 = v_I;
            V v_cw = item296[L"cw"_k];
            V v_ch = item296[L"ch"_k];
            V v_S = item296[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_a = v_ampOf({v_ev});
            V v_st = ((v_I[L"step"_k] * V(13)) + v_evS({v_ev}));
            V v_n = (V(7) + (root[L"h"_k]({v_st, V(2)}) % V(6)));
            V v_sw = maximum({V(1), round((v_cw * V(0.003)))});
            (v_ctx.at(L"globalAlpha"_k) = V(0.92));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_h = maximum({V(2), round((v_ch * root[L"rr"_k]({V(0.008), V(0.06), v_st, v_i, V(2)})))});
                V v_y = round(v_clamp({(v_ch * (V(0.22) + (V(0.56) * root[L"r"_k]({v_st, v_i, V(1)})))), V(0), (v_ch - v_h)}));
                V v_sx = round((v_cw * root[L"rr"_k]({V(0.25), V(0.75), v_st, v_i, V(3)})));
                V v_len = ((v_cw * root[L"rr"_k]({V(0.12), V(0.45), v_st, v_i, V(4)})) * v_a);
                V v_dir = (V(root[L"r"_k]({v_st, v_i, V(5)}) < V(0.5)) ? V(1) : (-V(1)));
                v_ctx.invoke(L"drawImage"_k, {v_S, v_sx, v_y, v_sw, v_h, (V(v_dir > V(0)) ? v_sx : (v_sx - v_len)), v_y, v_len, v_h});
            }
            return {};
        })}
    })});
    v_fxReg({L"vhsRoll"_v, record({
        {L"name"_k, L"VHSロール"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args297) mutable -> V {
            V v_ctx = args297[0];
            V v_ev = args297[1];
            V v_k = args297[2];
            V v_I = args297[3];
            V item298 = v_I;
            V v_cw = item298[L"cw"_k];
            V v_ch = item298[L"ch"_k];
            V v_S = item298[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_a = v_ampOf({v_ev});
            V v_st = ((v_I[L"step"_k] * V(7)) + v_evS({v_ev}));
            V v_oy = round((((v_ch * V(0.2)) * v_a) * v_bell({v_k})));
            V v_dx = round((((root[L"rs"_k]({v_st, V(1)}) * v_cw) * V(0.004)) * v_a));
            if(V(v_oy < V(1))){
                return V{};
            }
            v_ctx.invoke(L"drawImage"_k, {v_S, v_dx, v_oy});
            v_ctx.invoke(L"drawImage"_k, {v_S, v_dx, (v_oy - v_ch)});
            for(V v_i = V(0); V(v_i < V(5)); (v_i++)){
                verifyBudget();
                V v_h = maximum({V(2), round((v_ch * V(0.008)))});
                V v_yy = (v_oy + ((v_i * v_h) * V(1.6)));
                V v_src = (v_yy - v_oy);
                if(([&](V t)->V{return bool(t) ? t : V(v_src < V(0));})(V((v_yy + v_h) > v_ch))){
                    break;
                }
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_src, v_cw, v_h, (((root[L"rs"_k]({v_st, v_i, V(2)}) * v_cw) * V(0.03)) * v_a), v_yy, v_cw, v_h});
            }
            V v_bh = maximum({V(3), (v_ch * V(0.028))});
            (v_ctx.at(L"fillStyle"_k) = L"rgba(0,0,0,0.78)"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_oy - v_bh), v_cw, v_bh});
            (v_ctx.at(L"fillStyle"_k) = L"rgba(255,255,255,0.75)"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), ((v_oy - v_bh) - maximum({V(1), (v_ch * V(0.003))})), v_cw, maximum({V(1), (v_ch * V(0.003))})});
            return {};
        })}
    })});
    auto* state_v_NOISE_1 = pool->make(V{});
    (*state_v_NOISE_1) = V(nullptr);
    V v_noiseTex = formula([=](Arguments ) mutable -> V {
        if((*state_v_NOISE_1)){
            return (*state_v_NOISE_1);
        }
        V v_w = V(256);
        V v_h = V(64);
        V v_c = makeCanvas();
        (v_c.at(L"width"_k) = v_w);
        (v_c.at(L"height"_k) = v_h);
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        V v_id = v_x.invoke(L"createImageData"_k, {v_w, v_h});
        for(V v_y = V(0); V(v_y < v_h); (v_y++)){
            verifyBudget();
            V v_run = (V(1) + (root[L"h"_k]({v_y, V(3)}) % V(7)));
            for(V v_i = V(0); V(v_i < v_w); (v_i++)){
                verifyBudget();
                V v_v = (V(std::pow((root[L"r"_k]({v_y, V(std::floor(((v_i / v_run)).number())), V(11)})).number(), (V(2.2)).number())) * V(255));
                V v_p = (((v_y * v_w) + v_i) * V(4));
                (v_id[L"data"_k].at(v_p) = (v_id[L"data"_k].at((v_p + V(1))) = (v_id[L"data"_k].at((v_p + V(2))) = v_v)));
                (v_id[L"data"_k].at((v_p + V(3))) = V(255));
            }
        }
        v_x.invoke(L"putImageData"_k, {v_id, V(0), V(0)});
        ((*state_v_NOISE_1) = v_c);
        return v_c;
    });
    v_fxReg({L"trackingNoise"_v, record({
        {L"name"_k, L"トラッキングノイズ"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args300) mutable -> V {
            V v_ctx = args300[0];
            V v_ev = args300[1];
            V v_k = args300[2];
            V v_I = args300[3];
            V item301 = v_I;
            V v_cw = item301[L"cw"_k];
            V v_ch = item301[L"ch"_k];
            V v_S = item301[L"S"_k];
            V v_sc = item301[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_a = v_ampOf({v_ev});
            V v_s = v_evS({v_ev});
            V v_st = ((v_I[L"step"_k] * V(5)) + v_s);
            V v_N = v_noiseTex({});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_band = formula([=](Arguments args302) mutable -> V {
                V v_yc = args302[0];
                V v_bh = args302[1];
                V v_rows = args302[2];
                V v_y0 = v_clamp({round((v_yc - (v_bh / V(2)))), V(0), (v_ch - V(2))});
                V v_hh = minimum({(v_ch - v_y0), round(v_bh)});
                for(V v_i = V(0); V(v_i < v_rows); (v_i++)){
                    verifyBudget();
                    V v_y = (v_y0 + V(std::floor((((v_i * v_hh) / v_rows)).number())));
                    V v_h = maximum({V(1), V(std::floor(((v_hh / v_rows)).number()))});
                    v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_y, v_cw, v_h, (((root[L"rs"_k]({v_st, v_i, V(9)}) * v_cw) * V(0.035)) * v_a), v_y, v_cw, v_h});
                }
                (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
                (v_ctx.at(L"globalAlpha"_k) = V(0.75));
                V v_nx = ((root[L"r"_k]({v_st, V(3)}) * v_N[L"width"_k]) * V(0.5));
                v_ctx.invoke(L"drawImage"_k, {v_N, v_nx, (root[L"h"_k]({v_st, V(4)}) % V(32)), (v_N[L"width"_k] * V(0.5)), V(32), V(0), v_y0, v_cw, v_hh});
                (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                (v_ctx.at(L"fillStyle"_k) = (v_dk ? L"rgba(255,255,255,0.8)"_v : L"rgba(0,0,0,0.7)"_v));
                for(V v_j = V(0); V(v_j < V(7)); (v_j++)){
                    verifyBudget();
                    v_ctx.invoke(L"fillRect"_k, {(root[L"r"_k]({v_st, v_j, V(5)}) * v_cw), (v_y0 + (root[L"r"_k]({v_st, v_j, V(6)}) * v_hh)), (v_cw * root[L"rr"_k]({V(0.05), V(0.4), v_st, v_j, V(7)})), maximum({V(1), (v_ch * V(0.0025))})});
                }
                return {};
            });
            v_band({((v_ch * (V(0.25) + (V(0.5) * root[L"r"_k]({v_s, V(1)})))) + (((v_k - V(0.5)) * v_ch) * V(0.12))), ((v_ch * (V(0.05) + (V(0.06) * root[L"r"_k]({v_s, V(2)})))) * v_a), V(6)});
            v_band({((v_ch * (V(0.1) + (V(0.8) * root[L"r"_k]({v_s, V(8)})))) - ((v_k * v_ch) * V(0.08))), ((v_ch * V(0.018)) * v_a), V(2)});
            return {};
        })}
    })});
    v_fxReg({L"mirrorFlash"_v, record({
        {L"name"_k, L"ミラー"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(2)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args303) mutable -> V {
            V v_ctx = args303[0];
            V v_ev = args303[1];
            V v_k = args303[2];
            V v_I = args303[3];
            V item304 = v_I;
            V v_cw = item304[L"cw"_k];
            V v_ch = item304[L"ch"_k];
            V v_S = item304[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_m = (root[L"h"_k]({v_evS({v_ev}), V(9)}) % V(4));
            V v_hw = V(std::floor(((v_cw / V(2))).number()));
            V v_hh = V(std::floor(((v_ch / V(2))).number()));
            if(V(v_m == V(0))){
                v_ctx.invoke(L"setTransform"_k, {(-V(1)), V(0), V(0), V(1), v_cw, V(0)});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_hw, v_ch, V(0), V(0), v_hw, v_ch});
            }else{
                if(V(v_m == V(1))){
                    v_ctx.invoke(L"setTransform"_k, {(-V(1)), V(0), V(0), V(1), v_cw, V(0)});
                    v_ctx.invoke(L"drawImage"_k, {v_S, (v_cw - v_hw), V(0), v_hw, v_ch, (v_cw - v_hw), V(0), v_hw, v_ch});
                }else{
                    if(V(v_m == V(2))){
                        v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), (-V(1)), V(0), v_ch});
                        v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_hh, V(0), V(0), v_cw, v_hh});
                    }else{
                        v_ctx.invoke(L"setTransform"_k, {(-V(1)), V(0), V(0), V(1), v_cw, V(0)});
                        v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_hw, v_hh, V(0), V(0), v_hw, v_hh});
                        v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), (-V(1)), V(0), v_ch});
                        v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_hh, V(0), V(0), v_cw, v_hh});
                        v_ctx.invoke(L"setTransform"_k, {(-V(1)), V(0), V(0), (-V(1)), v_cw, v_ch});
                        v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_hw, v_hh, V(0), V(0), v_hw, v_hh});
                    }
                }
            }
            return {};
        })}
    })});
    v_fxReg({L"strobe"_v, record({
        {L"name"_k, L"ストロボ"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.5)},
        {L"dur"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args305) mutable -> V {
            V v_ctx = args305[0];
            V v_ev = args305[1];
            V v_k = args305[2];
            V v_I = args305[3];
            if((V(std::floor(((v_k * V(4))).number())) % V(2))){
                return V{};
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = L"difference"_v);
            (v_ctx.at(L"fillStyle"_k) = L"#ffffff"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_I[L"cw"_k], v_I[L"ch"_k]});
            return {};
        })}
    })});
    v_fxReg({L"posterize"_v, record({
        {L"name"_k, L"ポスタリゼ"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args306) mutable -> V {
            V v_ctx = args306[0];
            V v_ev = args306[1];
            V v_k = args306[2];
            V v_I = args306[3];
            V item307 = v_I;
            V v_S = item307[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_a = (v_ampOf({v_ev}) * V(std::pow(((V(1) - v_k)).number(), (V(1.2)).number())));
            if(V(v_a < V(0.02))){
                return V{};
            }
            if(v_I[L"allowFilter"_k]){
                (v_ctx.at(L"filter"_k) = (L"contrast("_v + string((V(1) + (V(1.8) * v_a)).invoke(L"toFixed"_k, {V(2)})) + L") saturate("_v + string((V(1) + (V(2.6) * v_a)).invoke(L"toFixed"_k, {V(2)})) + L")"_v));
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0)});
                (v_ctx.at(L"filter"_k) = L"none"_v);
            }else{
                (v_ctx.at(L"globalCompositeOperation"_k) = L"overlay"_v);
                (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0)});
            }
            return {};
        })}
    })});
    v_fxReg({L"hueShift"_v, record({
        {L"name"_k, L"色相シフト"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args308) mutable -> V {
            V v_ctx = args308[0];
            V v_ev = args308[1];
            V v_k = args308[2];
            V v_I = args308[3];
            V item309 = v_I;
            V v_cw = item309[L"cw"_k];
            V v_ch = item309[L"ch"_k];
            V v_S = item309[L"S"_k];
            V v_sc = item309[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_kk = (V(std::isfinite((v_k).number())) ? v_clamp({v_k, V(0), V(1)}) : V(1));
            V v_s = v_evS({v_ev});
            V v_a = (V(std::pow(((V(1) - v_kk)).number(), (V(0.8)).number())) * minimum({V(1), v_ampOf({v_ev})}));
            V v_deg = round((V(90) + (V(180) * root[L"r"_k]({v_s, V(3)}))));
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            if(V(!V(v_a > V(0.002)))){
                return V{};
            }
            if(v_I[L"allowFilter"_k]){
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                (v_ctx.at(L"filter"_k) = (L"hue-rotate("_v + string(v_deg) + L"deg) saturate(1.6)"_v));
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0)});
                (v_ctx.at(L"filter"_k) = L"none"_v);
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_a));
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"multiply"_v : L"screen"_v));
            (v_ctx.at(L"fillStyle"_k) = (V(root[L"r"_k]({v_s, V(4)}) < V(0.5)) ? v_sc[L"ghostA"_k] : v_sc[L"ghostB"_k]));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fxReg({L"tileShift"_v, record({
        {L"name"_k, L"タイルずらし"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args310) mutable -> V {
            V v_ctx = args310[0];
            V v_ev = args310[1];
            V v_k = args310[2];
            V v_I = args310[3];
            V item311 = v_I;
            V v_cw = item311[L"cw"_k];
            V v_ch = item311[L"ch"_k];
            V v_S = item311[L"S"_k];
            V v_sc = item311[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_a = v_ampOf({v_ev});
            V v_s0 = ((v_I[L"step"_k] * V(11)) + v_evS({v_ev}));
            V v_gx = (V(3) + (root[L"h"_k]({v_s0, V(1)}) % V(4)));
            V v_gy = (V(2) + (root[L"h"_k]({v_s0, V(2)}) % V(3)));
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            for(V v_j = V(0); V(v_j < v_gy); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_gx); (v_i++)){
                    verifyBudget();
                    V v_x0 = round(((v_i * v_cw) / v_gx));
                    V v_x1 = round((((v_i + V(1)) * v_cw) / v_gx));
                    V v_y0 = round(((v_j * v_ch) / v_gy));
                    V v_y1 = round((((v_j + V(1)) * v_ch) / v_gy));
                    V v_tw = (v_x1 - v_x0);
                    V v_th = (v_y1 - v_y0);
                    V v_moved = V(root[L"r"_k]({v_s0, v_i, v_j, V(3)}) < V(0.6));
                    V v_dx = (v_moved ? (((root[L"rs"_k]({v_s0, v_i, v_j, V(4)}) * v_tw) * V(0.2)) * v_a) : V(0));
                    V v_dy = (v_moved ? (((root[L"rs"_k]({v_s0, v_i, v_j, V(5)}) * v_th) * V(0.15)) * v_a) : V(0));
                    V v_si = v_i;
                    V v_sj = v_j;
                    if(V(root[L"r"_k]({v_s0, v_i, v_j, V(6)}) < V(0.12))){
                        (v_si = (root[L"h"_k]({v_s0, v_i, v_j, V(7)}) % v_gx));
                        (v_sj = (root[L"h"_k]({v_s0, v_i, v_j, V(8)}) % v_gy));
                    }
                    V v_sx0 = round(((v_si * v_cw) / v_gx));
                    V v_sy0 = round(((v_sj * v_ch) / v_gy));
                    v_ctx.invoke(L"drawImage"_k, {v_S, v_sx0, v_sy0, minimum({v_tw, (v_cw - v_sx0)}), minimum({v_th, (v_ch - v_sy0)}), (v_x0 + v_dx), (v_y0 + v_dy), v_tw, v_th});
                }
            }
            return {};
        })}
    })});
    v_fxReg({L"filmBurn"_v, record({
        {L"name"_k, L"フィルム焼け"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(7)},
        {L"pre"_k, V(2)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args312) mutable -> V {
            V v_ctx = args312[0];
            V v_ev = args312[1];
            V v_k = args312[2];
            V v_I = args312[3];
            V item313 = v_I;
            V v_cw = item313[L"cw"_k];
            V v_ch = item313[L"ch"_k];
            V v_sc = item313[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_b = (V(2) / V(7));
            V v_a = (((V(v_k < v_b) ? v_E[L"outCubic"_k]({(v_k / v_b)}) : (V(1) - v_E[L"inOutCubic"_k]({((v_k - v_b) / (V(1) - v_b))}))) * v_clamp({v_ampOf({v_ev}), V(0.5), V(1.2)})) * (V(0.85) + (V(0.15) * root[L"r"_k]({v_I[L"step"_k], V(3)}))));
            if(V(v_a <= V(0.01))){
                return V{};
            }
            V v_cn = (root[L"h"_k]({v_s, V(5)}) % V(4));
            V v_cx = ((v_cn & V(1)) ? (v_cw * V(1.02)) : ((-v_cw) * V(0.02)));
            V v_cy = ((v_cn & V(2)) ? (v_ch * (V(0.7) + (V(0.3) * root[L"r"_k]({v_s, V(6)})))) : ((v_ch * V(0.3)) * root[L"r"_k]({v_s, V(6)})));
            V v_R = (V(std::hypot((v_cw).number(), (v_ch).number())) * (V(0.55) + (V(0.5) * v_k)));
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, v_R});
            v_g.invoke(L"addColorStop"_k, {V(0), (L"rgba(255,244,214,"_v + string((V(0.95) * v_a).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
            v_g.invoke(L"addColorStop"_k, {V(0.3), (L"rgba(255,170,70,"_v + string((V(0.75) * v_a).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
            v_g.invoke(L"addColorStop"_k, {V(0.62), (L"rgba(255,80,20,"_v + string((V(0.32) * v_a).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
            v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(255,60,0,0)"_v});
            if(V(!v_isDark({v_sc[L"bg"_k]}))){
                V v_g2 = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, v_R});
                v_g2.invoke(L"addColorStop"_k, {V(0), (L"rgba(255,120,40,"_v + string((V(0.45) * v_a).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
                v_g2.invoke(L"addColorStop"_k, {V(1), L"rgba(255,120,40,0)"_v});
                (v_ctx.at(L"globalCompositeOperation"_k) = L"multiply"_v);
                (v_ctx.at(L"fillStyle"_k) = v_g2);
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fxReg({L"whipBlur"_v, record({
        {L"name"_k, L"ホイップブラー"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(5)},
        {L"pre"_k, V(2)},
        {L"amp"_k, V(1)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args314) mutable -> V {
            V v_ctx = args314[0];
            V v_ev = args314[1];
            V v_k = args314[2];
            V v_I = args314[3];
            V item315 = v_I;
            V v_cw = item315[L"cw"_k];
            V v_ch = item315[L"ch"_k];
            V v_S = item315[L"S"_k];
            V v_sc = item315[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_amt = v_cover({v_k, V(0.4)});
            V v_d = (((v_cw * V(0.045)) * v_ampOf({v_ev})) * v_amt);
            V v_vert = V(root[L"r"_k]({v_evS({v_ev}), V(2)}) < V(0.25));
            if(V(v_d < V(1))){
                return V{};
            }
            V v_hw = maximum({V(2), round((v_cw / V(2)))});
            V v_hh = maximum({V(2), round((v_ch / V(2)))});
            V v_T = v_I.invoke(L"tmp2"_k, {v_hw, v_hh});
            V v_x = v_T.invoke(L"getContext"_k, {L"2d"_v});
            v_x.invoke(L"save"_k);
            v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
            (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            (v_x.at(L"globalAlpha"_k) = V(1));
            (v_x.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_hw, v_hh});
            V v_n = V(11);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_o = (((v_i / (v_n - V(1))) - V(0.5)) * v_d);
                (v_x.at(L"globalAlpha"_k) = (V(1) / (v_i + V(1))));
                v_x.invoke(L"drawImage"_k, {v_S, (v_vert ? V(0) : v_o), (v_vert ? v_o : V(0)), v_hw, v_hh});
            }
            v_x.invoke(L"restore"_k);
            v_ctx.invoke(L"drawImage"_k, {v_T, V(0), V(0), v_hw, v_hh, V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    V v_koma = formula([=](Arguments args316) mutable -> V {
        V v_col = args316[0];
        return record({
            {L"tags"_k, (V(v_col == L"#000000"_v) ? list({L"editorial"_v, L"emotional"_v, L"glitch"_v}) : list({L"emotional"_v, L"pop"_v}))},
            {L"dur"_k, V(2)},
            {L"pre"_k, V(1)},
            {L"amp"_k, V(1)},
            {L"mid"_k, V(false)},
            {L"draw"_k, formula([=](Arguments args317) mutable -> V {
                V v_ctx = args317[0];
                V v_ev = args317[1];
                V v_k = args317[2];
                V v_I = args317[3];
                V v_one = V(root[L"r"_k]({v_evS({v_ev}), V(9)}) < V(0.5));
                if(([&](V t)->V{return bool(t) ? V(v_k >= V(0.5)) : t;})(v_one)){
                    return V{};
                }
                (v_ctx.at(L"fillStyle"_k) = v_col);
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_I[L"cw"_k], v_I[L"ch"_k]});
                return {};
            })}
        });
    });
    v_fxReg({L"blackFrame"_v, assign({v_koma({L"#000000"_v}), record({{L"name"_k, L"黒コマ"_v}, {L"w"_k, V(0.6)}})})});
    v_fxReg({L"whiteFrame"_v, assign({v_koma({L"#ffffff"_v}), record({{L"name"_k, L"白コマ"_v}, {L"w"_k, V(0.5)}})})});
    v_fxReg({L"gridRepeat"_v, record({
        {L"name"_k, L"画面分割"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args318) mutable -> V {
            V v_ctx = args318[0];
            V v_ev = args318[1];
            V v_k = args318[2];
            V v_I = args318[3];
            V item319 = v_I;
            V v_cw = item319[L"cw"_k];
            V v_ch = item319[L"ch"_k];
            V v_S = item319[L"S"_k];
            V v_sc = item319[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_f = V(root[L"r"_k]({v_evS({v_ev}), V(1)}) < V(0.5));
            V v_n = (V(V(v_k < V(0.6)) == v_f) ? V(2) : V(3));
            V v_tw = (v_cw / v_n);
            V v_th = (v_ch / v_n);
            V v_g = maximum({V(2), round((v_ch * V(0.006)))});
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_ch, (v_i * v_tw), (v_j * v_th), v_tw, v_th});
                }
            }
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            for(V v_i = V(1); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"fillRect"_k, {((v_i * v_tw) - (v_g / V(2))), V(0), v_g, v_ch});
                v_ctx.invoke(L"fillRect"_k, {V(0), ((v_i * v_th) - (v_g / V(2))), v_cw, v_g});
            }
            return {};
        })}
    })});
    v_fxReg({L"waveWarp"_v, record({
        {L"name"_k, L"波ゆがみ"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(5)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args320) mutable -> V {
            V v_ctx = args320[0];
            V v_ev = args320[1];
            V v_k = args320[2];
            V v_I = args320[3];
            V item321 = v_I;
            V v_cw = item321[L"cw"_k];
            V v_ch = item321[L"ch"_k];
            V v_S = item321[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_A = (((v_cw * V(0.034)) * v_ampOf({v_ev})) * v_bell({v_k}));
            if(V(v_A < V(0.5))){
                return V{};
            }
            V v_n = V(54);
            V v_h = (v_ch / v_n);
            V v_fr = (V(2) + (root[L"r"_k]({v_s, V(1)}) * V(2)));
            V v_ph = ((v_k * V(8)) + (root[L"r"_k]({v_s, V(2)}) * V(6)));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_y = V(std::floor(((v_i * v_h)).number()));
                V v_hh = minimum({(v_ch - v_y), (V(std::ceil((v_h).number())) + V(1))});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_y, v_cw, v_hh, (V(std::sin((((((v_i / v_n) * v_TAU) * v_fr) + v_ph)).number())) * v_A), v_y, v_cw, v_hh});
            }
            return {};
        })}
    })});
    v_fxReg({L"pixelDrift"_v, record({
        {L"name"_k, L"ピクセルずれ"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args322) mutable -> V {
            V v_ctx = args322[0];
            V v_ev = args322[1];
            V v_k = args322[2];
            V v_I = args322[3];
            V item323 = v_I;
            V v_cw = item323[L"cw"_k];
            V v_ch = item323[L"ch"_k];
            V v_S = item323[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_a = v_ampOf({v_ev});
            V v_s0 = ((v_I[L"step"_k] * V(7)) + v_evS({v_ev}));
            V v_m = (V(16) + (root[L"h"_k]({v_s0, V(1)}) % V(14)));
            for(V v_i = V(0); V(v_i < v_m); (v_i++)){
                verifyBudget();
                V v_h = maximum({V(1), round((v_ch * root[L"rr"_k]({V(0.003), V(0.022), v_s0, v_i, V(2)})))});
                V v_y = round(v_clamp({(v_ch * (V(0.2) + (V(0.6) * root[L"r"_k]({v_s0, v_i, V(1)})))), V(0), (v_ch - v_h)}));
                V v_len = round((v_cw * root[L"rr"_k]({V(0.05), V(0.3), v_s0, v_i, V(4)})));
                V v_x0 = round((root[L"r"_k]({v_s0, v_i, V(3)}) * (v_cw - v_len)));
                V v_dx = (((root[L"rs"_k]({v_s0, v_i, V(5)}) * v_cw) * V(0.07)) * v_a);
                if(V(root[L"r"_k]({v_s0, v_i, V(6)}) < V(0.35))){
                    v_ctx.invoke(L"drawImage"_k, {v_S, v_x0, v_y, V(1), v_h, (V(v_dx > V(0)) ? v_x0 : (v_x0 - v_len)), v_y, v_len, v_h});
                }else{
                    v_ctx.invoke(L"drawImage"_k, {v_S, v_x0, v_y, v_len, v_h, (v_x0 + v_dx), v_y, v_len, v_h});
                }
            }
            return {};
        })}
    })});
    v_fxReg({L"zoomPunch"_v, record({
        {L"name"_k, L"ズームパンチ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args324) mutable -> V {
            V v_ctx = args324[0];
            V v_ev = args324[1];
            V v_k = args324[2];
            V v_I = args324[3];
            V item325 = v_I;
            V v_cw = item325[L"cw"_k];
            V v_ch = item325[L"ch"_k];
            V v_S = item325[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_amt = (V(v_k < V(0.25)) ? v_E[L"outExpo"_k]({(v_k / V(0.25))}) : (V(1) - v_E[L"inOutCubic"_k]({((v_k - V(0.25)) / V(0.75))})));
            V v_z = (V(1) + (((V(0.06) + (V(0.04) * root[L"r"_k]({v_evS({v_ev}), V(1)}))) * v_clamp({v_ampOf({v_ev}), V(0.5), V(1.3)})) * v_amt));
            if(V(v_z <= V(1.001))){
                return V{};
            }
            v_ctx.invoke(L"drawImage"_k, {v_S, ((v_cw / V(2)) - ((v_cw * v_z) / V(2))), ((v_ch / V(2)) - ((v_ch * v_z) / V(2))), (v_cw * v_z), (v_ch * v_z)});
            return {};
        })}
    })});
    v_fxReg({L"lightSweep"_v, record({
        {L"name"_k, L"光の筋"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args326) mutable -> V {
            V v_ctx = args326[0];
            V v_ev = args326[1];
            V v_k = args326[2];
            V v_I = args326[3];
            V item327 = v_I;
            V v_cw = item327[L"cw"_k];
            V v_ch = item327[L"ch"_k];
            V v_sc = item327[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_ang = (((V(20) + (V(20) * root[L"r"_k]({v_s, V(1)}))) * v_DEG) * (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1))));
            V v_p = v_E[L"inOutCubic"_k]({v_k});
            V v_dir = (V(root[L"r"_k]({v_s, V(3)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_xc = (V(v_dir > V(0)) ? (root[L"lerp"_k]({(-V(0.3)), V(1.3), v_p}) * v_cw) : (root[L"lerp"_k]({V(1.3), (-V(0.3)), v_p}) * v_cw));
            V v_bw = (v_cw * V(0.11));
            V v_HH = V(std::hypot((v_cw).number(), (v_ch).number()));
            V v_a = (minimum({V(1), v_ampOf({v_ev})}) * V(std::pow((v_bell({v_k})).number(), (V(0.5)).number())));
            V v_col = (v_dk ? v_sc[L"fg"_k] : root[L"mix"_k]({v_sc[L"accent"_k], L"#ffffff"_v, V(0.35)}));
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            v_ctx.invoke(L"translate"_k, {v_xc, (v_ch / V(2))});
            v_ctx.invoke(L"rotate"_k, {v_ang});
            V v_strip = formula([=](Arguments args328) mutable -> V {
                V v_x = args328[0];
                V v_w = args328[1];
                V v_al = args328[2];
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {(v_x - (v_w / V(2))), V(0), (v_x + (v_w / V(2))), V(0)});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_col, v_al})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {(v_x - (v_w / V(2))), (-v_HH), v_w, (v_HH * V(2))});
                return {};
            });
            v_strip({V(0), v_bw, (V(0.6) * v_a)});
            v_strip({(((-v_bw) * V(0.95)) * v_dir), (v_bw * V(0.25)), (V(0.45) * v_a)});
            return {};
        })}
    })});
    v_fxReg({L"crtOff"_v, record({
        {L"name"_k, L"ブラウン管オフ"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.3)},
        {L"dur"_k, V(8)},
        {L"pre"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args329) mutable -> V {
            V v_ctx = args329[0];
            V v_ev = args329[1];
            V v_k = args329[2];
            V v_I = args329[3];
            V item330 = v_I;
            V v_cw = item330[L"cw"_k];
            V v_ch = item330[L"ch"_k];
            V v_S = item330[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_sy;
            V v_sx;
            V v_br;
            if(V(v_k < V(0.5))){
                V v_q = (v_k / V(0.5));
                (v_sy = maximum({V(0.004), (V(1) - v_E[L"inCubic"_k]({minimum({V(1), (v_q * V(1.15))})}))}));
                (v_sx = (V(v_q > V(0.8)) ? maximum({V(0.01), (V(1) - (v_E[L"inCubic"_k]({((v_q - V(0.8)) / V(0.2))}) * V(0.99)))}) : V(1)));
                (v_br = v_E[L"inQuad"_k]({v_q}));
            }else{
                V v_q = ((v_k - V(0.5)) / V(0.5));
                (v_sy = maximum({V(0.004), v_E[L"outExpo"_k]({v_clamp({((v_q * V(1.4)) - V(0.15))})})}));
                (v_sx = (V(v_q < V(0.15)) ? maximum({V(0.01), v_E[L"outCubic"_k]({(v_q / V(0.15))})}) : V(1)));
                (v_br = (V(1) - v_E[L"outCubic"_k]({v_q})));
            }
            V v_w = (v_cw * v_sx);
            V v_h = maximum({V(1), (v_ch * v_sy)});
            V v_x = ((v_cw / V(2)) - (v_w / V(2)));
            V v_y = ((v_ch / V(2)) - (v_h / V(2)));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"drawImage"_k, {v_S, v_x, v_y, v_w, v_h});
            (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
            (v_ctx.at(L"fillStyle"_k) = (L"rgba(255,255,255,"_v + string((v_br * V(0.85)).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
            v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_w, v_h});
            V v_gh = (((v_ch * V(0.05)) * v_br) + V(1));
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), ((v_ch / V(2)) - v_gh), V(0), ((v_ch / V(2)) + v_gh)});
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(255,255,255,0)"_v});
            v_g.invoke(L"addColorStop"_k, {V(0.5), (L"rgba(255,255,255,"_v + string((V(0.6) * v_br).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
            v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(255,255,255,0)"_v});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {(v_x - (v_w * V(0.05))), ((v_ch / V(2)) - v_gh), (v_w * V(1.1)), (v_gh * V(2))});
            return {};
        })}
    })});
    v_fxReg({L"splitSlide"_v, record({
        {L"name"_k, L"上下スライド"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(6)},
        {L"pre"_k, V(2)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args331) mutable -> V {
            V v_ctx = args331[0];
            V v_ev = args331[1];
            V v_k = args331[2];
            V v_I = args331[3];
            V item332 = v_I;
            V v_cw = item332[L"cw"_k];
            V v_ch = item332[L"ch"_k];
            V v_S = item332[L"S"_k];
            V v_sc = item332[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_amt = v_cover({v_k, (V(1) / V(3)), v_E[L"outCubic"_k], v_E[L"inOutCubic"_k]});
            V v_vert = V(root[L"r"_k]({v_s, V(1)}) < V(0.3));
            V v_sp = (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.08)));
            if(V(v_amt <= V(0.002))){
                return V{};
            }
            V v_lw = maximum({V(2), round((minimum({v_cw, v_ch}) * V(0.004)))});
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            if(V(!v_vert)){
                V v_d = (((v_cw * V(0.09)) * v_ampOf({v_ev})) * v_amt);
                V v_ys = round((v_ch * v_sp));
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_ys, (-v_d), V(0), v_cw, v_ys});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_ys, v_cw, (v_ch - v_ys), v_d, v_ys, v_cw, (v_ch - v_ys)});
                (v_ctx.at(L"globalAlpha"_k) = v_amt);
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"accent"_k]);
                v_ctx.invoke(L"fillRect"_k, {V(0), (v_ys - (v_lw / V(2))), v_cw, v_lw});
            }else{
                V v_d = (((v_ch * V(0.1)) * v_ampOf({v_ev})) * v_amt);
                V v_xs = round((v_cw * v_sp));
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_xs, v_ch, V(0), (-v_d), v_xs, v_ch});
                v_ctx.invoke(L"drawImage"_k, {v_S, v_xs, V(0), (v_cw - v_xs), v_ch, v_xs, v_d, (v_cw - v_xs), v_ch});
                (v_ctx.at(L"globalAlpha"_k) = v_amt);
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"accent"_k]);
                v_ctx.invoke(L"fillRect"_k, {(v_xs - (v_lw / V(2))), V(0), v_lw, v_ch});
            }
            return {};
        })}
    })});
}
}
