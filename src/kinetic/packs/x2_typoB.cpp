// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_typoB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_typoB(V root){
    V v_addPost=deferred();
    V v_addPre=deferred();
    V v_orders=deferred();
    V v_spansOf=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2typoB"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_key = args1[1];
        V v_def = args1[2];
        return root[L"register"_k]({v_g, v_key, v_def, v_P});
    });
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_DEG = root[L"DEG"_k];
    V v_ioc = v_E[L"inOutCubic"_k];
    V v_isSp = formula([=](Arguments args2) mutable -> V {
        V v_c = args2[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
    });
    V v_isHex = formula([=](Arguments args3) mutable -> V {
        V v_c = args3[0];
        return ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c[L"length"_k] == V(4));})(V(v_c[L"length"_k] == V(7))) : t;})(([&](V t)->V{return bool(t) ? V(v_c[V(0)] == L"#"_v) : t;})(V(kindOf(v_c) == L"string"_v)));
    });
    V v_layOf = formula([=](Arguments args4) mutable -> V {
        V v_it = args4[0];
        return ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k])[L"lay"_k];
    });
    V v_plainOf = formula([=](Arguments args5) mutable -> V {
        V v_it = args5[0];
        return v_layOf({v_it}).invoke(L"filter"_k, {formula([&](Arguments args6) mutable -> V {
            V v_g = args6[0];
            return V(!v_isSp({v_g[L"ch"_k]}));
        })});
    });
    V v_motionK = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        return v_clamp({((([&](V t)->V{return bool(t) ? V((v_env[L"fx"_k][L"motion"_k]).present()) : t;})(v_env[L"fx"_k]) ? v_env[L"fx"_k][L"motion"_k] : V(0.7)) / V(0.7)), V(0), V(1.6)});
    });
    V v_cutN = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return maximum({V(1), root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])))})});
    });
    V v_soloOf = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        V v_it = args9[1];
        return ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_plainOf({v_it})[L"length"_k] <= V(1)));
    });
    V v_accentOf = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        V v_sc = v_env[L"sc"_k];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.8)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
    });
    V v_subOf = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_sc = v_env[L"sc"_k];
        return (V(root[L"contrast"_k]({v_sc[L"sub"_k], v_sc[L"bg"_k]}) >= V(1.5)) ? v_sc[L"sub"_k] : v_sc[L"fg"_k]);
    });
    V v_U = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) / V(1080));
    });
    V v_MG = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        return round((minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.05)));
    });
    V v_monoF = formula([=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_pad2 = formula([=](Arguments args15) mutable -> V {
        V v_n = args15[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_lineNo = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        return ((([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"line"_k] : t;})(v_env[L"cut"_k]) | V(0)) + V(1));
    });
    bindFormula(v_addPost, [=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_fn = args17[1];
        V v_prev = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_prev ? formula([=](Arguments args18) mutable -> V {
            V v_env = args18[0];
            V v_x = args18[1];
            V v_bb = args18[2];
            v_prev({v_env, v_x, v_bb});
            v_fn({v_env, v_x, v_bb});
            return {};
        }) : v_fn));
        return {};
    });
    bindFormula(v_addPre, [=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_fn = args19[1];
        V v_prev = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_prev ? formula([=](Arguments args20) mutable -> V {
            V v_env = args20[0];
            V v_x = args20[1];
            v_prev({v_env, v_x});
            v_fn({v_env, v_x});
            return {};
        }) : v_fn));
        return {};
    });
    V v_pt = formula([=](Arguments args21) mutable -> V {
        V v_V = args21[0];
        V v_a = args21[1];
        V v_c = args21[2];
        return (v_V ? list({v_c, v_a}) : list({v_a, v_c}));
    });
    V v_crossK = formula([=](Arguments args22) mutable -> V {
        V v_it = args22[0];
        return (v_it[L"size"_k] * (v_it[L"vertical"_k] ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k])));
    });
    V v_gA = formula([=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_g = args23[1];
        return (v_it[L"vertical"_k] ? (v_g[L"y"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k])) : (v_g[L"x"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])));
    });
    V v_gC = formula([=](Arguments args24) mutable -> V {
        V v_it = args24[0];
        V v_g = args24[1];
        return (v_it[L"vertical"_k] ? (v_g[L"x"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])) : (v_g[L"y"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k])));
    });
    V v_gLen = formula([=](Arguments args25) mutable -> V {
        V v_it = args25[0];
        V v_g = args25[1];
        return (v_it[L"vertical"_k] ? (v_g[L"h"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k])) : (v_g[L"w"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])));
    });
    V v_under = formula([=](Arguments args26) mutable -> V {
        V v_it = args26[0];
        V v_L = args26[1];
        V v_k = args26[2];
        return (v_L[L"c"_k] + (((v_it[L"vertical"_k] ? (-V(1)) : V(1)) * v_crossK({v_it})) * v_k));
    });
    V v_over = formula([=](Arguments args27) mutable -> V {
        V v_it = args27[0];
        V v_L = args27[1];
        V v_k = args27[2];
        return (v_L[L"c"_k] - (((v_it[L"vertical"_k] ? (-V(1)) : V(1)) * v_crossK({v_it})) * v_k));
    });
    bindFormula(v_orders, [=](Arguments args28) mutable -> V {
        V v_env = args28[0];
        V v_it = args28[1];
        V v_lay = v_layOf({v_it});
        V v_out = array(v_lay[L"N"_k]).invoke(L"fill"_k, {V(0)});
        V v_idx = list({});
        V sourceentry29 = v_lay;
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V v_g = entry29;
            if(V(!v_isSp({v_g[L"ch"_k]}))){
                v_idx.invoke(L"push"_k, {v_g[L"i"_k]});
            }
        }
        V v_n = v_idx[L"length"_k];
        if(V(v_n <= V(1))){
            V v_N = v_cutN({v_env});
            V v_o = (V(v_N > V(1)) ? v_clamp({(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])) / (v_N - V(1)))}) : V(0));
            v_idx.invoke(L"forEach"_k, {formula([&](Arguments args30) mutable -> V {
                V v_i = args30[0];
                (v_out.at(v_i) = v_o);
                return {};
            })});
            return v_out;
        }
        v_idx.invoke(L"forEach"_k, {formula([&](Arguments args31) mutable -> V {
            V v_i = args31[0];
            V v_k = args31[1];
            (v_out.at(v_i) = (v_k / (v_n - V(1))));
            return {};
        })});
        return v_out;
    });
    bindFormula(v_spansOf, [=](Arguments args32) mutable -> V {
        V v_it = args32[0];
        V v_lay = args32[1];
        V v_skipHidden = args32[2];
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_map = cache();
        V sourceentry33 = v_lay;
        for(V entry33 : sourceentry33.each()){
            verifyBudget();
            V v_g = entry33;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            if(([&](V t)->V{return bool(t) ? v_it[L"charFn"_k] : t;})(v_skipHidden)){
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
        return flatten({v_map.invoke(L"values"_k)}).invoke(L"sort"_k, {formula([&](Arguments args34) mutable -> V {
            V v_a = args34[0];
            V v_b = args34[1];
            return (v_a[L"li"_k] - v_b[L"li"_k]);
        })});
    });
    V v_lineInfo = formula([=](Arguments args35) mutable -> V {
        V v_it = args35[0];
        return v_spansOf({v_it, v_layOf({v_it}), V(false)});
    });
    V v_lineSpans = formula([=](Arguments args36) mutable -> V {
        V v_it = args36[0];
        return v_spansOf({v_it, root[L"layoutText"_k]({v_it}), V(true)});
    });
    V v_inItem = formula([=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_it = args37[1];
        V v_fn = args37[2];
        if(V(v_env[L"pass"_k] != L"main"_v)){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        {OnExit cleanup38{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({});
        }}
        return {};
    });
    V v_itemSpace = formula([=](Arguments args39) mutable -> V {
        V v_env = args39[0];
        V v_it = args39[1];
        V v_fn = args39[2];
        if(V(v_env[L"pass"_k] != L"main"_v)){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        if(v_it[L"clip"_k]){
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_it[L"clip"_k][V(0)], (-v_env[L"H"_k]), (v_it[L"clip"_k][V(1)] - v_it[L"clip"_k][V(0)]), (v_env[L"H"_k] * V(3))});
            v_ctx.invoke(L"clip"_k);
        }
        if(v_it[L"clipY"_k]){
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(-v_env[L"W"_k]), v_it[L"clipY"_k][V(0)], (v_env[L"W"_k] * V(3)), (v_it[L"clipY"_k][V(1)] - v_it[L"clipY"_k][V(0)])});
            v_ctx.invoke(L"clip"_k);
        }
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        if(v_it[L"skew"_k]){
            v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_it[L"skew"_k] * v_DEG)).number())), V(1), V(0), V(0)});
        }
        {OnExit cleanup40{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({});
        }}
        return {};
    });
    V v_boxOf = formula([=](Arguments args41) mutable -> V {
        V v_it = args41[0];
        (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));
        return root[L"itemBox"_k]({v_it});
    });
    V v_resized = formula([=](Arguments args42) mutable -> V {
        V v_it = args42[0];
        (v_it.at(L"_m"_k) = V(nullptr));
        (v_it.at(L"_lay"_k) = V(nullptr));
        return {};
    });
    V v_sync = formula([=](Arguments args43) mutable -> V {
        V v_env = args43[0];
        V v_p = args43[1];
        V v_cx = args43[2];
        return (V(v_env[L"pass"_k] == L"main"_v) ? v_p : v_clamp({(v_p + (maximum({V(0), (([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]) - v_env[L"lt"_k])}) / maximum({V(0.01), ([&](V t)->V{return bool(t) ? t : V(0.3);})(([&](V t)->V{return bool(t) ? v_cx[L"outDur"_k] : t;})(v_cx))})))}));
    });
    V v_label = formula([=](Arguments args44) mutable -> V {
        V v_env = args44[0];
        V v_text = args44[1];
        V v_x = args44[2];
        V v_y = args44[3];
        V v_size = args44[4];
        V v_color = args44[5];
        V v_alpha = args44[6];
        V v_align = args44[7];
        return v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"left"_v;})(v_align)}, {L"color"_k, v_color}, {L"alpha"_k, v_alpha}, {L"track"_k, V(0.04)}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}})});
    });
    v_reg({L"enter"_v, L"tzCaretSet"_v, record({
        {L"name"_k, L"植字キャレット"_v},
        {L"en"_k, L"Caret Compose"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(1.1)},
        {L"minDur"_k, V(0.9)},
        {L"inDur"_k, formula([=](Arguments args45) mutable -> V {
            V v_dur = args45[0];
            V v_n = args45[1];
            return v_clamp({((V(0.075) * v_n) + V(0.3)), V(0.4), minimum({V(1.4), (v_dur * V(0.55))})});
        })},
        {L"apply"_k, formula([=](Arguments args46) mutable -> V {
            V v_env = args46[0];
            V v_it = args46[1];
            V v_p = args46[2];
            V v_plain = v_plainOf({v_it});
            V v_nn = v_plain[L"length"_k];
            if(V(!v_nn)){
                return V{};
            }
            if(v_soloOf({v_env, v_it})){
                V v_o = v_orders({v_env, v_it});
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args47) mutable -> V {
                    V v_i = args47[0];
                    V v_q = ((v_p - (v_o[v_i] * V(0.6))) / V(0.4));
                    return (V(v_q <= V(0)) ? v_HIDE : (V(v_q < V(0.45)) ? record({{L"outline"_k, V(true)}}) : V(nullptr)));
                })});
                return V{};
            }
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_ac = v_accentOf({v_env});
            V v_k = (v_clamp({v_p}) * (v_nn + V(1.2)));
            V v_shown = minimum({v_nn, V(std::floor((v_k).number()))});
            V v_rank = mapOf(v_plain.invoke(L"map"_k, {formula([&](Arguments args48) mutable -> V {
                V v_g = args48[0];
                V v_j = args48[1];
                return list({v_g[L"i"_k], v_j});
            })}));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args49) mutable -> V {
                V v_i = args49[0];
                V v_r = v_rank.invoke(L"get"_k, {v_i});
                if(V(!(v_r).present())){
                    return V(nullptr);
                }
                if(V(v_r >= v_shown)){
                    return v_HIDE;
                }
                return (([&](V t)->V{return bool(t) ? V(v_k < (v_r + V(1.6))) : t;})(V(v_r == (v_shown - V(1)))) ? record({{L"outline"_k, V(true)}}) : V(nullptr));
            })});
            v_addPost({v_it, formula([=](Arguments args50) mutable -> V {
                V v_e = args50[0];
                V v_i = args50[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_g = (V(v_shown > V(0)) ? v_plain[(v_shown - V(1))] : v_plain[V(0)]);
                    V v_s = (V(v_shown > V(0)) ? V(1) : (-V(1)));
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_ca = (v_gA({v_i, v_g}) + (v_s * ((v_gLen({v_i, v_g}) / V(2)) + (v_i[L"size"_k] * V(0.07)))));
                    V v_c = v_gC({v_i, v_g});
                    V v_hh = (v_crossK({v_i}) * V(0.56));
                    v_e.invoke(L"line"_k, {list({v_pt({v_V, v_ca, (v_c - v_hh)}), v_pt({v_V, v_ca, (v_c + v_hh)})}), v_ac, maximum({V(2), (v_i[L"size"_k] * V(0.03))}), v_a, V(false)});
                    if(([&](V t)->V{return bool(t) ? V(v_k < (v_shown + V(0.6))) : t;})(V(v_shown > V(0)))){
                        V v_ha = (v_gLen({v_i, v_g}) / V(2));
                        V v_hc = (v_crossK({v_i}) * V(0.5));
                        V v_m = v_gA({v_i, v_g});
                        v_e.invoke(L"line"_k, {list({v_pt({v_V, (v_m - v_ha), (v_c - v_hc)}), v_pt({v_V, (v_m + v_ha), (v_c - v_hc)}), v_pt({v_V, (v_m + v_ha), (v_c + v_hc)}), v_pt({v_V, (v_m - v_ha), (v_c + v_hc)}), v_pt({v_V, (v_m - v_ha), (v_c - v_hc)})}), v_ac, maximum({V(1), (v_i[L"size"_k] * V(0.012))}), (v_a * V(0.7)), V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tzRuleSlide"_v, record({
        {L"name"_k, L"罫上スライド"_v},
        {L"en"_k, L"Slide To Tick"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"stretch"_v},
        {L"w"_k, V(1.2)},
        {L"apply"_k, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_it = args52[1];
            V v_p = args52[2];
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lines = v_lineInfo({v_it});
            V v_solo = v_soloOf({v_env, v_it});
            V v_dir = ((root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(61)}) & V(1)) ? V(1) : (-V(1)));
            V v_dist = minimum({((v_V ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.3)), (v_it[L"size"_k] * V(4))});
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.72))})});
            V v_off = (((-v_dir) * v_dist) * (V(1) - v_e));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                return (v_V ? record({{L"dy"_k, v_off}}) : record({{L"dx"_k, v_off}}));
            })});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(7))})));
            if(([&](V t)->V{return bool(t) ? t : V(!v_lines[L"length"_k]);})(v_solo)){
                return V{};
            }
            V v_qb = v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.3))})});
            V v_qr = v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.76)) / V(0.24))})});
            V v_ac = v_accentOf({v_env});
            v_addPost({v_it, formula([=](Arguments args54) mutable -> V {
                V v_en = args54[0];
                V v_i = args54[1];
                return v_inItem({v_en, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(1.5), (v_i[L"size"_k] * V(0.022))});
                    V v_pad = (v_i[L"size"_k] * V(0.14));
                    V sourceentry56 = v_lines.invoke(L"slice"_k, {V(0), V(6)});
                    for(V entry56 : sourceentry56.each()){
                        verifyBudget();
                        V v_L = entry56;
                        V v_tick = (V(v_dir > V(0)) ? (v_L[L"a1"_k] + v_pad) : (v_L[L"a0"_k] - v_pad));
                        V v_far = (v_tick - (v_dir * (((v_L[L"a1"_k] - v_L[L"a0"_k]) + (v_pad * V(2))) + (v_dist * V(0.6)))));
                        V v_a = v_lerp({v_far, v_tick, v_qr});
                        V v_b = v_lerp({v_far, v_tick, v_qb});
                        V v_c = v_under({v_i, v_L, V(0.6)});
                        if(V(V(std::abs(((v_b - v_a)).number())) > V(1))){
                            v_en.invoke(L"line"_k, {list({v_pt({v_V, v_a, v_c}), v_pt({v_V, v_b, v_c})}), v_ac, v_lw, V(1), V(false)});
                        }
                        if(([&](V t)->V{return bool(t) ? V(v_qr < V(1)) : t;})(V(v_qb > V(0.9)))){
                            V v_th = ((v_crossK({v_i}) * V(0.16)) * (V(1) - v_qr));
                            v_en.invoke(L"line"_k, {list({v_pt({v_V, v_tick, (v_c - v_th)}), v_pt({v_V, v_tick, (v_c + v_th)})}), v_ac, (v_lw * V(1.4)), V(1), V(false)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tzCountSet"_v, record({
        {L"name"_k, L"計数から組む"_v},
        {L"en"_k, L"Figures To Type"_v},
        {L"tags"_k, list({L"editorial"_v, L"glitch"_v, L"graphic"_v})},
        {L"ae"_k, L"scramble"_v},
        {L"w"_k, V(0.9)},
        {L"minDur"_k, V(0.8)},
        {L"inDur"_k, formula([=](Arguments args57) mutable -> V {
            V v_dur = args57[0];
            V v_n = args57[1];
            return v_clamp({((V(0.05) * v_n) + V(0.4)), V(0.45), minimum({V(1.2), (v_dur * V(0.5))})});
        })},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_p = args58[2];
            V v_ord = v_orders({v_env, v_it});
            V v_sub = v_subOf({v_env});
            V v_ac = v_accentOf({v_env});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_tick = (v_env[L"step"_k] >> V(1));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args59) mutable -> V {
                V v_i = args59[0];
                V v_g = args59[1];
                V v_o = v_ord[v_i];
                V v_t0 = (v_o * V(0.2));
                V v_tl = (V(0.38) + (v_o * V(0.52)));
                if(V(v_p < v_t0)){
                    return v_HIDE;
                }
                if(V(v_p < v_tl)){
                    if(([&](V t)->V{return bool(t) ? t : root[L"isSmallKana"_k]({v_g[L"ch"_k]});})(root[L"isPunct"_k]({v_g[L"ch"_k]}))){
                        return v_HIDE;
                    }
                    return record({{L"ch"_k, string(((root[L"h"_k]({v_seed, v_i, V(3)}) + v_tick) % V(10)))}, {L"s"_k, V(0.5)}, {L"color"_k, v_sub}, {L"a"_k, v_clamp({((v_p - v_t0) / V(0.06))})}});
                }
                return (V(v_p < (v_tl + V(0.07))) ? record({{L"color"_k, v_ac}}) : V(nullptr));
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tzCloseUp"_v, record({
        {L"name"_k, L"詰め組み"_v},
        {L"en"_k, L"Close Up"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"stretch"_v},
        {L"w"_k, V(1.1)},
        {L"apply"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_it = args60[1];
            V v_p = args60[2];
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_plain = v_plainOf({v_it});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(8))})));
            if(V(v_plain[L"length"_k] <= V(1))){
                if(V(v_cutN({v_env}) <= V(1))){
                    return V{};
                }
                V v_e = v_E[L"outExpo"_k]({v_clamp({((v_p - V(0.2)) / V(0.6))})});
                V v_c = (v_V ? (v_env[L"H"_k] / V(2)) : (v_env[L"W"_k] / V(2)));
                if(v_V){
                    (v_it.at(L"y"_k) = (v_c + ((v_it[L"y"_k] - v_c) * (V(1) + (V(0.3) * (V(1) - v_e))))));
                }else{
                    (v_it.at(L"x"_k) = (v_c + ((v_it[L"x"_k] - v_c) * (V(1) + (V(0.3) * (V(1) - v_e))))));
                }
                return V{};
            }
            V v_byLine = cache();
            V sourceentry61 = v_plain;
            for(V entry61 : sourceentry61.each()){
                verifyBudget();
                V v_g = entry61;
                V v_a = v_byLine.invoke(L"get"_k, {v_g[L"li"_k]});
                if(v_a){
                    v_a.invoke(L"push"_k, {v_g});
                }else{
                    v_byLine.invoke(L"set"_k, {v_g[L"li"_k], list({v_g})});
                }
            }
            V v_info = cache();
            V v_al = v_it[L"align"_k];
            V sourceentry62 = v_byLine.invoke(L"values"_k);
            for(V entry62 : sourceentry62.each()){
                verifyBudget();
                V v_gs = entry62;
                V v_n = v_gs[L"length"_k];
                if(V(v_n < V(2))){
                    continue;
                }
                V v_ext = ((v_gA({v_it, v_gs[(v_n - V(1))]}) - v_gA({v_it, v_gs[V(0)]})) + v_gLen({v_it, v_gs[V(0)]}));
                V v_gap = v_clamp({((((v_V ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.92)) - v_ext) / (v_n - V(1))), (v_it[L"size"_k] * V(0.22)), (v_it[L"size"_k] * V(0.55))});
                V v_cum = list({V(0)});
                V v_tot = V(0);
                for(V v_j = V(1); V(v_j < v_n); (v_j++)){
                    verifyBudget();
                    (v_tot += (v_gap * (V(1) - v_E[L"outExpo"_k]({v_clamp({((v_p - (V(0.12) + (((v_j - V(1)) / (v_n - V(1))) * V(0.58)))) / V(0.26))})}))));
                    v_cum.invoke(L"push"_k, {v_tot});
                }
                V v_base = (v_V ? (V(v_al == L"left"_v) ? V(0) : ((-v_tot) / V(2))) : (V(v_al == L"left"_v) ? V(0) : (V(v_al == L"right"_v) ? (-v_tot) : ((-v_tot) / V(2)))));
                v_gs.invoke(L"forEach"_k, {formula([&](Arguments args63) mutable -> V {
                    V v_g = args63[0];
                    V v_k = args63[1];
                    return v_info.invoke(L"set"_k, {v_g[L"i"_k], (v_base + v_cum[v_k])});
                })});
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args64) mutable -> V {
                V v_i = args64[0];
                V v_d = v_info.invoke(L"get"_k, {v_i});
                return (v_d ? (v_V ? record({{L"dy"_k, v_d}}) : record({{L"dx"_k, v_d}})) : V(nullptr));
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tzWeightUp"_v, record({
        {L"name"_k, L"細字から太字"_v},
        {L"en"_k, L"Light To Bold"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"ae"_k, L"blur"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V v_it = args65[1];
            V v_p = args65[2];
            V v_e = v_E[L"outCubic"_k]({v_clamp({((v_p - V(0.06)) / V(0.94))})});
            if(([&](V t)->V{return bool(t) ? t : V(v_it[L"stroke"_k] > V(0));})(V(v_it[L"fill"_k] == V(false)))){
                (v_it.at(L"dash"_k) = minimum({V(0.999), (v_p / V(0.75))}));
                if(V(v_it[L"fill"_k] != V(false))){
                    (v_it.at(L"fillAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"fillAlpha"_k]) * v_clamp({((v_p - V(0.45)) / V(0.5))})));
                }
                return V{};
            }
            if(V(v_env[L"pass"_k] != L"main"_v)){
                (v_it.at(L"alpha"_k) = ((([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_e) * v_e));
                return V{};
            }
            (v_it.at(L"stroke"_k) = ((v_it[L"size"_k] * V(0.1)) * (V(1) - v_e)));
            (v_it.at(L"strokeColor"_k) = v_env[L"sc"_k][L"bg"_k]);
            (v_it.at(L"strokeUnder"_k) = V(false));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(6))})));
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tzBaseAlign"_v, record({
        {L"name"_k, L"基線合わせ"_v},
        {L"en"_k, L"Baseline Align"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"drop"_v},
        {L"w"_k, V(1.1)},
        {L"apply"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V v_it = args66[1];
            V v_p = args66[2];
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lines = v_lineInfo({v_it});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_solo = v_soloOf({v_env, v_it});
            V v_ord = v_orders({v_env, v_it});
            V v_s = (v_E[L"inOutCubic"_k]({v_clamp({((v_p - V(0.14)) / V(0.66))})}) * V(1.14));
            V v_Lm = mapOf(v_lines.invoke(L"map"_k, {formula([&](Arguments args67) mutable -> V {
                V v_L = args67[0];
                return list({v_L[L"li"_k], v_L});
            })}));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(8))})));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args68) mutable -> V {
                V v_i = args68[0];
                V v_g = args68[1];
                V v_L = v_Lm.invoke(L"get"_k, {v_g[L"li"_k]});
                if(V(!v_L)){
                    return V(nullptr);
                }
                V v_f = (v_solo ? v_ord[v_i] : (V((v_L[L"a1"_k] - v_L[L"a0"_k]) > V(1)) ? ((v_gA({v_it, v_g}) - v_L[L"a0"_k]) / (v_L[L"a1"_k] - v_L[L"a0"_k])) : V(0)));
                V v_u = v_clamp({((v_s - v_f) / V(0.12))});
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_off = (((((root[L"h"_k]({v_seed, v_i, V(5)}) & V(1)) ? V(1) : (-V(1))) * v_lerp({V(0.16), V(0.4), root[L"r"_k]({v_seed, v_i, V(6)})})) * v_crossK({v_it})) * (V(1) - v_E[L"outExpo"_k]({v_u})));
                return (v_V ? record({{L"dx"_k, v_off}}) : record({{L"dy"_k, v_off}}));
            })});
            if(v_solo){
                return V{};
            }
            V v_ac = v_accentOf({v_env});
            V v_ga = (v_clamp({(v_p / V(0.1))}) * (V(1) - v_clamp({((v_p - V(0.84)) / V(0.16))})));
            v_addPost({v_it, formula([=](Arguments args69) mutable -> V {
                V v_e = args69[0];
                V v_i = args69[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(1.5), (v_i[L"size"_k] * V(0.02))});
                    V v_pad = (v_i[L"size"_k] * V(0.12));
                    V sourceentry71 = v_lines.invoke(L"slice"_k, {V(0), V(6)});
                    for(V entry71 : sourceentry71.each()){
                        verifyBudget();
                        V v_L = entry71;
                        V v_pos = minimum({(v_L[L"a1"_k] + v_pad), (v_L[L"a0"_k] + ((v_L[L"a1"_k] - v_L[L"a0"_k]) * (v_s - V(0.04))))});
                        V v_c = v_under({v_i, v_L, V(0.56)});
                        V v_hh = (v_crossK({v_i}) * V(0.8));
                        if(V(v_pos > ((v_L[L"a0"_k] - v_pad) + V(1)))){
                            v_e.invoke(L"line"_k, {list({v_pt({v_V, (v_L[L"a0"_k] - v_pad), v_c}), v_pt({v_V, v_pos, v_c})}), v_ac, v_lw, v_ga, V(false)});
                        }
                        v_e.invoke(L"line"_k, {list({v_pt({v_V, v_pos, (v_L[L"c"_k] - v_hh)}), v_pt({v_V, v_pos, (v_L[L"c"_k] + v_hh)})}), v_ac, v_lw, (v_ga * (V(v_s < V(1.14)) ? V(1) : V(0.5))), V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tzPointSize"_v, record({
        {L"name"_k, L"級数上げ"_v},
        {L"en"_k, L"Point Size Up"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"zoom"_v},
        {L"w"_k, V(1)},
        {L"minDur"_k, V(0.7)},
        {L"inDur"_k, formula([=](Arguments args72) mutable -> V {
            V v_dur = args72[0];
            return v_clamp({(v_dur * V(0.34)), V(0.32), V(0.6)});
        })},
        {L"apply"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V v_it = args73[1];
            V v_p = args73[2];
            V v_solo = v_soloOf({v_env, v_it});
            V v_b = v_boxOf({v_it});
            V v_S = list({V(0.34), V(0.52), V(0.76), V(1)});
            V v_k = minimum({V(3), V(std::floor(((v_clamp({v_p}) * V(4))).number()))});
            V v_s = v_S[v_k];
            V v_size0 = v_it[L"size"_k];
            (v_it.at(L"size"_k) = (v_size0 * v_s));
            v_resized({v_it});
            if(V(v_it[L"stroke"_k] > V(0))){
                (v_it.at(L"stroke"_k) *= maximum({V(0.5), v_s}));
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(10))})));
            if(([&](V t)->V{return bool(t) ? t : v_it[L"rot"_k];})(v_solo)){
                return V{};
            }
            V v_sub = v_subOf({v_env});
            V v_a = (V(1) - v_clamp({((v_p - V(0.86)) / V(0.14))}));
            V v_txt = (maximum({V(1), round((((v_size0 * v_s) / v_U({v_env})) / V(4)))}) + L"Q"_v);
            v_addPost({v_it, formula([=](Arguments args74) mutable -> V {
                V v_e = args74[0];
                V v_i = args74[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_fs = maximum({V(11), (V(16) * v_U({v_e}))});
                V v_x = v_b[L"x0"_k];
                V v_y = maximum({(v_MG({v_e}) + (v_fs * V(0.6))), (v_b[L"y0"_k] - (v_fs * V(1.1)))});
                V v_al = (v_a * ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]));
                v_label({v_e, v_txt, v_x, v_y, v_fs, v_sub, v_al, L"left"_v});
                v_e.invoke(L"line"_k, {list({list({v_x, (v_y + (v_fs * V(0.78)))}), list({(v_x + (v_b[L"w"_k] * v_s)), (v_y + (v_fs * V(0.78)))})}), v_sub, maximum({V(1), (V(1.5) * v_U({v_e}))}), v_al, V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tzIndexLead"_v, record({
        {L"name"_k, L"番号が導く"_v},
        {L"en"_k, L"Index Leads"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"wipe"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V v_it = args75[1];
            V v_p = args75[2];
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lines = v_lineInfo({v_it});
            V v_solo = v_soloOf({v_env, v_it});
            V v_ord = v_orders({v_env, v_it});
            V v_ac = v_accentOf({v_env});
            V v_sub = v_subOf({v_env});
            V v_nL = maximum({V(1), v_lines[L"length"_k]});
            V v_st = minimum({V(0.06), (V(0.3) / v_nL)});
            V v_span = (V(0.62) - ((v_nL - V(1)) * v_st));
            V v_qs = v_lines.invoke(L"map"_k, {formula([&](Arguments args76) mutable -> V {
                V v_L = args76[0];
                V v_k = args76[1];
                return v_E[L"inOutCubic"_k]({v_clamp({(((v_p - V(0.14)) - (v_k * v_st)) / v_span)})});
            })});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args77) mutable -> V {
                V v_i = args77[0];
                V v_g = args77[1];
                if(v_solo){
                    return (V(v_p < (V(0.15) + (v_ord[v_i] * V(0.6)))) ? v_HIDE : V(nullptr));
                }
                V v_k = v_lines.invoke(L"findIndex"_k, {formula([&](Arguments args78) mutable -> V {
                    V v_L = args78[0];
                    return V(v_L[L"li"_k] == v_g[L"li"_k]);
                })});
                if(V(v_k < V(0))){
                    return V(nullptr);
                }
                V v_L = v_lines[v_k];
                V v_q = v_qs[v_k];
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_d = (v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_q}) - v_gA({v_it, v_g}));
                if(V(v_d < V(0))){
                    return v_HIDE;
                }
                return (V(v_d < (v_it[L"size"_k] * V(0.6))) ? record({{L"color"_k, v_ac}}) : V(nullptr));
            })});
            if(([&](V t)->V{return bool(t) ? t : V(!v_lines[L"length"_k]);})(v_solo)){
                return V{};
            }
            V v_qr = v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.8)) / V(0.2))})});
            V v_na = ((V(v_p > V(0.03)) ? V(1) : V(0)) * (V(1) - v_clamp({((v_p - V(0.82)) / V(0.18))})));
            V v_txt = v_pad2({(v_lineNo({v_env}) % V(100))});
            v_addPost({v_it, formula([=](Arguments args79) mutable -> V {
                V v_e = args79[0];
                V v_i = args79[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(1.5), (v_i[L"size"_k] * V(0.02))});
                    V v_fs = maximum({V(12), (v_i[L"size"_k] * V(0.2))});
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    v_lines.invoke(L"slice"_k, {V(0), V(6)}).invoke(L"forEach"_k, {formula([&](Arguments args81) mutable -> V {
                        V v_L = args81[0];
                        V v_k = args81[1];
                        V v_h0 = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_qr});
                        V v_h1 = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_qs[v_k]});
                        V v_c = v_over({v_i, v_L, V(0.62)});
                        if(V((v_h1 - v_h0) > V(1))){
                            v_e.invoke(L"line"_k, {list({v_pt({v_V, v_h0, v_c}), v_pt({v_V, v_h1, v_c})}), v_ac, v_lw, v_a, V(false)});
                        }
                        return {};
                    })});
                    V v_L0 = v_lines[V(0)];
                    if(V(v_na > V(0.01))){
                        if(v_V){
                            v_label({v_e, v_txt, v_L0[L"c"_k], (v_L0[L"a0"_k] - (v_fs * V(0.9))), v_fs, v_sub, (v_na * v_a), L"center"_v});
                        }else{
                            v_label({v_e, v_txt, v_L0[L"a0"_k], (v_over({v_i, v_L0, V(0.62)}) - (v_fs * V(0.8))), v_fs, v_sub, (v_na * v_a), L"left"_v});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tzTextFrame"_v, record({
        {L"name"_k, L"テキスト枠"_v},
        {L"en"_k, L"Text Frame"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(1)},
        {L"minDur"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V v_it = args82[1];
            V v_p = args82[2];
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lines = v_lineInfo({v_it});
            V v_ord = v_orders({v_env, v_it});
            V v_solo = v_soloOf({v_env, v_it});
            V v_ac = v_accentOf({v_env});
            if(V(!v_lines[L"length"_k])){
                return V{};
            }
            if(v_solo){
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args83) mutable -> V {
                    V v_i = args83[0];
                    V v_q = ((v_p - (v_ord[v_i] * V(0.55))) / V(0.45));
                    return (V(v_q <= V(0)) ? v_HIDE : (V(v_q < V(0.5)) ? record({{L"outline"_k, V(true)}}) : V(nullptr)));
                })});
                return V{};
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args84) mutable -> V {
                V v_i = args84[0];
                return (V(v_p < (V(0.3) + (v_ord[v_i] * V(0.42)))) ? v_HIDE : V(nullptr));
            })});
            V v_a0 = V(1000000000);
            V v_a1 = (-V(1000000000));
            V v_c0 = V(1000000000);
            V v_c1 = (-V(1000000000));
            V v_ck = (v_crossK({v_it}) * V(0.5));
            V sourceentry85 = v_lines;
            for(V entry85 : sourceentry85.each()){
                verifyBudget();
                V v_L = entry85;
                (v_a0 = minimum({v_a0, v_L[L"a0"_k]}));
                (v_a1 = maximum({v_a1, v_L[L"a1"_k]}));
                (v_c0 = minimum({v_c0, (v_L[L"c"_k] - v_ck)}));
                (v_c1 = maximum({v_c1, (v_L[L"c"_k] + v_ck)}));
            }
            V v_qd = v_E[L"inOutCubic"_k]({v_clamp({(v_p / V(0.38))})});
            V v_qr = v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.8)) / V(0.2))})});
            v_addPost({v_it, formula([=](Arguments args86) mutable -> V {
                V v_e = args86[0];
                V v_i = args86[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_pad = (v_i[L"size"_k] * V(0.16));
                    V v_lw = maximum({V(1.5), (v_i[L"size"_k] * V(0.018))});
                    V v_A0 = (v_a0 - v_pad);
                    V v_A1 = (v_a1 + v_pad);
                    V v_C0 = (v_c0 - v_pad);
                    V v_C1 = (v_c1 + v_pad);
                    V v_pts = list({v_pt({v_V, v_A0, v_C0}), v_pt({v_V, v_A1, v_C0}), v_pt({v_V, v_A1, v_C1}), v_pt({v_V, v_A0, v_C1}), v_pt({v_V, v_A0, v_C0})});
                    if(V(v_qr <= V(0))){
                        v_e.invoke(L"polyPartial"_k, {v_pts, v_qd, v_ac, v_lw, V(1), V(false)});
                    }else{
                        v_e.invoke(L"polyPartial"_k, {v_pts.invoke(L"slice"_k).invoke(L"reverse"_k), (V(1) - v_qr), v_ac, v_lw, V(1), V(false)});
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_p < V(0.8)) : t;})(V(v_p > V(0.36)))){
                        V v_hs = maximum({V(4), (v_i[L"size"_k] * V(0.05))});
                        V v_am = ((v_A0 + v_A1) / V(2));
                        V v_cm = ((v_C0 + v_C1) / V(2));
                        V sourceentry88 = list({list({v_A0, v_C0}), list({v_am, v_C0}), list({v_A1, v_C0}), list({v_A1, v_cm}), list({v_A1, v_C1}), list({v_am, v_C1}), list({v_A0, v_C1}), list({v_A0, v_cm})});
                        for(V entry88 : sourceentry88.each()){
                            verifyBudget();
                            V item89 = entry88;
                            V v_a = item89[0u];
                            V v_c = item89[1u];
                            V v_q = v_pt({v_V, v_a, v_c});
                            v_e.invoke(L"rect"_k, {(v_q[V(0)] - (v_hs / V(2))), (v_q[V(1)] - (v_hs / V(2))), v_hs, v_hs, v_ac, V(1), V(false)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tzCondense"_v, record({
        {L"name"_k, L"縦罫に畳む"_v},
        {L"en"_k, L"Condense To Rule"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"shrink"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V v_it = args90[1];
            V v_p = args90[2];
            V v_cx = args90[3];
            (v_p = v_sync({v_env, v_p, v_cx}));
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lines = v_lineInfo({v_it});
            V v_Lm = mapOf(v_lines.invoke(L"map"_k, {formula([&](Arguments args91) mutable -> V {
                V v_L = args91[0];
                return list({v_L[L"li"_k], v_L});
            })}));
            V v_ac = v_accentOf({v_env});
            V v_e = v_E[L"inOutCubic"_k]({v_clamp({(v_p / V(0.55))})});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args92) mutable -> V {
                V v_i = args92[0];
                V v_g = args92[1];
                if(V(v_p >= V(0.55))){
                    return v_HIDE;
                }
                V v_L = v_Lm.invoke(L"get"_k, {v_g[L"li"_k]});
                if(V(!v_L)){
                    return V(nullptr);
                }
                V v_d = ((((v_L[L"a0"_k] + v_L[L"a1"_k]) / V(2)) - v_gA({v_it, v_g})) * v_e);
                V v_k = maximum({V(0.04), (V(1) - (V(0.96) * v_e))});
                return (v_V ? record({{L"dy"_k, v_d}, {L"sy"_k, v_k}}) : record({{L"dx"_k, v_d}, {L"sx"_k, v_k}}));
            })});
            V v_ra = v_clamp({((v_p - V(0.28)) / V(0.2))});
            V v_sh = (V(1) - v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.6)) / V(0.4))})}));
            v_addPost({v_it, formula([=](Arguments args93) mutable -> V {
                V v_en = args93[0];
                V v_i = args93[1];
                return v_inItem({v_en, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(2), (v_i[L"size"_k] * V(0.028))});
                    V sourceentry95 = v_lines.invoke(L"slice"_k, {V(0), V(6)});
                    for(V entry95 : sourceentry95.each()){
                        verifyBudget();
                        V v_L = entry95;
                        V v_mid = ((v_L[L"a0"_k] + v_L[L"a1"_k]) / V(2));
                        V v_hh = ((v_crossK({v_i}) * V(0.58)) * v_sh);
                        if(V(v_hh > V(0.5))){
                            v_en.invoke(L"line"_k, {list({v_pt({v_V, v_mid, (v_L[L"c"_k] - v_hh)}), v_pt({v_V, v_mid, (v_L[L"c"_k] + v_hh)})}), v_ac, v_lw, v_ra, V(false)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tzProofDelete"_v, record({
        {L"name"_k, L"校正で削る"_v},
        {L"en"_k, L"Proof Delete"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"scatter"_v},
        {L"w"_k, V(1)},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args96) mutable -> V {
            V v_dur = args96[0];
            V v_n = args96[1];
            return v_clamp({((V(0.04) * v_n) + V(0.35)), V(0.4), minimum({V(0.9), (v_dur * V(0.4))})});
        })},
        {L"apply"_k, formula([=](Arguments args97) mutable -> V {
            V v_env = args97[0];
            V v_it = args97[1];
            V v_p = args97[2];
            V v_cx = args97[3];
            (v_p = v_sync({v_env, v_p, v_cx}));
            V v_ord = v_orders({v_env, v_it});
            V v_plain = v_plainOf({v_it});
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_ac = v_accentOf({v_env});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args98) mutable -> V {
                V v_i = args98[0];
                return (V(v_p >= ((v_ord[v_i] * V(0.5)) + V(0.16))) ? v_HIDE : V(nullptr));
            })});
            v_addPost({v_it, formula([=](Arguments args99) mutable -> V {
                V v_e = args99[0];
                V v_i = args99[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(2), (v_i[L"size"_k] * V(0.035))});
                    V sourceentry101 = v_plain.invoke(L"slice"_k, {V(0), V(40)});
                    for(V entry101 : sourceentry101.each()){
                        verifyBudget();
                        V v_g = entry101;
                        V v_t = (v_ord[v_g[L"i"_k]] * V(0.5));
                        if(([&](V t)->V{return bool(t) ? t : V(v_p >= (v_t + V(0.42)));})(V(v_p <= v_t))){
                            continue;
                        }
                        V v_d = v_clamp({((v_p - v_t) / V(0.09))});
                        V v_r = v_clamp({(((v_p - v_t) - V(0.32)) / V(0.1))});
                        V v_cx = (v_g[L"x"_k] * v_sx);
                        V v_cy = (v_g[L"y"_k] * v_sy);
                        V v_hw = ((v_g[L"w"_k] * v_sx) * V(0.5));
                        V v_hh = ((v_g[L"h"_k] * v_sy) * V(0.56));
                        v_e.invoke(L"line"_k, {list({list({((v_cx - v_hw) + ((V(2) * v_hw) * v_r)), ((v_cy + v_hh) - ((V(2) * v_hh) * v_r))}), list({((v_cx - v_hw) + ((V(2) * v_hw) * v_d)), ((v_cy + v_hh) - ((V(2) * v_hh) * v_d))})}), v_ac, v_lw, V(1), V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tzHalfCut"_v, record({
        {L"name"_k, L"半分ずつ断つ"_v},
        {L"en"_k, L"Cut By Halves"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"ae"_k, L"slice"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args102) mutable -> V {
            V v_env = args102[0];
            V v_it = args102[1];
            V v_p = args102[2];
            V v_cx = args102[3];
            (v_p = v_sync({v_env, v_p, v_cx}));
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lines = v_lineInfo({v_it});
            V v_plain = v_plainOf({v_it});
            V v_solo = v_soloOf({v_env, v_it});
            V v_ac = v_accentOf({v_env});
            V v_rank = mapOf(v_plain.invoke(L"map"_k, {formula([&](Arguments args103) mutable -> V {
                V v_g = args103[0];
                V v_j = args103[1];
                return list({v_g[L"i"_k], (v_solo ? round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) : v_j)});
            })}));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args104) mutable -> V {
                V v_i = args104[0];
                if(V(v_p < V(0.26))){
                    return V(nullptr);
                }
                if(V(v_p >= V(0.54))){
                    return v_HIDE;
                }
                V v_top = V((([&](V t)->V{return bool(t) ? t : V(0);})(v_rank.invoke(L"get"_k, {v_i})) & V(1)) == V(0));
                return (v_V ? record({{L"clipX"_k, (v_top ? list({V(0), V(0.7)}) : list({(-V(0.7)), V(0)}))}}) : record({{L"clipY"_k, (v_top ? list({V(0), V(0.7)}) : list({(-V(0.7)), V(0)}))}}));
            })});
            if(v_solo){
                return V{};
            }
            V v_qb = v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.24))})});
            V v_sh = (V(1) - v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.56)) / V(0.44))})}));
            v_addPost({v_it, formula([=](Arguments args105) mutable -> V {
                V v_e = args105[0];
                V v_i = args105[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(1.5), (v_i[L"size"_k] * V(0.022))});
                    V v_pad = (v_i[L"size"_k] * V(0.14));
                    V sourceentry107 = v_lines.invoke(L"slice"_k, {V(0), V(6)});
                    for(V entry107 : sourceentry107.each()){
                        verifyBudget();
                        V v_L = entry107;
                        V v_a0 = (v_L[L"a0"_k] - v_pad);
                        V v_a1 = (v_L[L"a1"_k] + v_pad);
                        V v_mid = ((v_a0 + v_a1) / V(2));
                        V v_a = (V(v_p < V(0.56)) ? v_a0 : (v_mid - ((v_mid - v_a0) * v_sh)));
                        V v_b = (V(v_p < V(0.56)) ? v_lerp({v_a0, v_a1, v_qb}) : (v_mid + ((v_a1 - v_mid) * v_sh)));
                        if(V((v_b - v_a) > V(1))){
                            v_e.invoke(L"line"_k, {list({v_pt({v_V, v_a, v_L[L"c"_k]}), v_pt({v_V, v_b, v_L[L"c"_k]})}), v_ac, v_lw, V(1), V(false)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tzSelectDelete"_v, record({
        {L"name"_k, L"選択して削除"_v},
        {L"en"_k, L"Select & Delete"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"glitch"_v})},
        {L"ae"_k, L"wipe"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_it = args108[1];
            V v_p = args108[2];
            V v_cx = args108[3];
            (v_p = v_sync({v_env, v_p, v_cx}));
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lines = v_lineInfo({v_it});
            V v_nL = maximum({V(1), v_lines[L"length"_k]});
            V v_solo = v_soloOf({v_env, v_it});
            V v_ac = v_accentOf({v_env});
            V v_q = v_E[L"inOutCubic"_k]({v_clamp({(v_p / V(0.5))})});
            V v_gone = V(v_p >= V(0.62));
            if(v_gone){
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return v_HIDE;
                })});
            }
            v_addPre({v_it, formula([=](Arguments args110) mutable -> V {
                V v_e = args110[0];
                V v_i = args110[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    if(v_gone){
                        return V{};
                    }
                    v_lines.invoke(L"slice"_k, {V(0), V(8)}).invoke(L"forEach"_k, {formula([&](Arguments args112) mutable -> V {
                        V v_L = args112[0];
                        V v_k = args112[1];
                        V v_u = v_clamp({((v_q * v_nL) - v_k)});
                        if(V(v_u <= V(0))){
                            return V{};
                        }
                        V v_pad = (v_i[L"size"_k] * V(0.08));
                        V v_a = (v_L[L"a0"_k] - v_pad);
                        V v_b = v_lerp({v_a, (v_L[L"a1"_k] + v_pad), v_u});
                        V v_hh = (v_crossK({v_i}) * V(0.6));
                        if(v_V){
                            v_e.invoke(L"rect"_k, {(v_L[L"c"_k] - v_hh), v_a, (v_hh * V(2)), (v_b - v_a), v_ac, V(0.42), V(false)});
                        }else{
                            v_e.invoke(L"rect"_k, {v_a, (v_L[L"c"_k] - v_hh), (v_b - v_a), (v_hh * V(2)), v_ac, V(0.42), V(false)});
                        }
                        return {};
                    })});
                    return {};
                })});
            })});
            if(([&](V t)->V{return bool(t) ? t : V(!v_lines[L"length"_k]);})(v_solo)){
                return V{};
            }
            v_addPost({v_it, formula([=](Arguments args113) mutable -> V {
                V v_e = args113[0];
                V v_i = args113[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_p < V(0.86)) : t;})(V(v_p >= V(0.76)));})(([&](V t)->V{return bool(t) ? t : V(v_p >= V(0.96));})(V(!v_gone)))){
                        return V{};
                    }
                    V v_L = v_lines[V(0)];
                    V v_a = (v_L[L"a0"_k] - (v_i[L"size"_k] * V(0.08)));
                    V v_hh = (v_crossK({v_i}) * V(0.56));
                    v_e.invoke(L"line"_k, {list({v_pt({v_V, v_a, (v_L[L"c"_k] - v_hh)}), v_pt({v_V, v_a, (v_L[L"c"_k] + v_hh)})}), v_ac, maximum({V(2), (v_i[L"size"_k] * V(0.03))}), V(1), V(false)});
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tzOverset"_v, record({
        {L"name"_k, L"あふれ送り"_v},
        {L"en"_k, L"Overset"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"wipe"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args115) mutable -> V {
            V v_env = args115[0];
            V v_it = args115[1];
            V v_p = args115[2];
            V v_cx = args115[3];
            (v_p = v_sync({v_env, v_p, v_cx}));
            V v_solo = v_soloOf({v_env, v_it});
            V v_b = v_boxOf({v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_pad = (v_it[L"size"_k] * V(0.1));
            V v_ac = v_accentOf({v_env});
            if(v_solo){
                V v_o = v_orders({v_env, v_it})[v_plainOf({v_it})[V(0)][L"i"_k]];
                V v_q = v_clamp({((v_p - ((V(1) - v_o) * V(0.6))) / V(0.3))});
                if(V(v_q >= V(1))){
                    (v_it.at(L"alpha"_k) = V(0));
                    return V{};
                }
                V v_d = ((v_it[L"size"_k] * V(0.45)) * (V(v_q <= V(0)) ? V(0) : (V(v_q < V(0.5)) ? V(0.5) : V(1))));
                if(v_V){
                    (v_it.at(L"y"_k) += v_d);
                }else{
                    (v_it.at(L"x"_k) += v_d);
                }
                return V{};
            }
            V v_steps = v_clamp({root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k]))}), V(2), V(7)});
            V v_k = (v_clamp({(v_p / V(0.9))}) * v_steps);
            V v_st = minimum({v_steps, V(std::floor((v_k).number()))});
            V v_f = (v_k - v_st);
            V v_step = minimum({V(1), ((v_st + v_E[L"outExpo"_k]({v_clamp({(v_f * V(2.4))})})) / v_steps)});
            V v_dist = ((v_V ? v_b[L"h"_k] : v_b[L"w"_k]) + (v_it[L"size"_k] * V(0.2)));
            if(v_V){
                (v_it.at(L"clipY"_k) = list({(v_b[L"y0"_k] - v_pad), (v_b[L"y1"_k] + v_pad)}));
                (v_it.at(L"y"_k) += (v_dist * v_step));
            }else{
                (v_it.at(L"clip"_k) = list({(v_b[L"x0"_k] - v_pad), (v_b[L"x1"_k] + v_pad)}));
                (v_it.at(L"x"_k) += (v_dist * v_step));
            }
            if(V(v_p >= V(0.9))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            V v_qa = v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.12))})});
            V v_qr = v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.88)) / V(0.12))})});
            v_addPost({v_it, formula([=](Arguments args116) mutable -> V {
                V v_e = args116[0];
                V v_i = args116[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_s = v_i[L"size"_k];
                V v_lw = maximum({V(1.5), (v_s * V(0.022))});
                V v_ex = (v_s * V(0.15));
                V v_hs = maximum({V(6), (v_s * V(0.16))});
                if(V(!v_V)){
                    V v_x = (v_b[L"x1"_k] + v_pad);
                    V v_y0 = (v_b[L"y0"_k] - v_ex);
                    V v_y1 = (v_b[L"y1"_k] + v_ex);
                    if(V(v_qa > v_qr)){
                        v_e.invoke(L"line"_k, {list({list({v_x, v_lerp({v_y0, v_y1, v_qr})}), list({v_x, v_lerp({v_y0, v_y1, v_qa})})}), v_ac, v_lw, V(1), V(false)});
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_p < V(0.9)) : t;})(V(v_p > V(0.1)))){
                        V v_cy = (v_y1 + (v_hs * V(0.8)));
                        v_e.invoke(L"line"_k, {list({list({(v_x - (v_hs / V(2))), (v_cy - (v_hs / V(2)))}), list({(v_x + (v_hs / V(2))), (v_cy - (v_hs / V(2)))}), list({(v_x + (v_hs / V(2))), (v_cy + (v_hs / V(2)))}), list({(v_x - (v_hs / V(2))), (v_cy + (v_hs / V(2)))}), list({(v_x - (v_hs / V(2))), (v_cy - (v_hs / V(2)))})}), v_ac, v_lw, V(1), V(false)});
                        v_e.invoke(L"line"_k, {list({list({(v_x - (v_hs * V(0.28))), v_cy}), list({(v_x + (v_hs * V(0.28))), v_cy})}), v_ac, v_lw, V(1), V(false)});
                        v_e.invoke(L"line"_k, {list({list({v_x, (v_cy - (v_hs * V(0.28)))}), list({v_x, (v_cy + (v_hs * V(0.28)))})}), v_ac, v_lw, V(1), V(false)});
                    }
                }else{
                    V v_y = (v_b[L"y1"_k] + v_pad);
                    V v_x0 = (v_b[L"x0"_k] - v_ex);
                    V v_x1 = (v_b[L"x1"_k] + v_ex);
                    if(V(v_qa > v_qr)){
                        v_e.invoke(L"line"_k, {list({list({v_lerp({v_x1, v_x0, v_qr}), v_y}), list({v_lerp({v_x1, v_x0, v_qa}), v_y})}), v_ac, v_lw, V(1), V(false)});
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_p < V(0.9)) : t;})(V(v_p > V(0.1)))){
                        V v_cx = (v_x0 - (v_hs * V(0.8)));
                        v_e.invoke(L"line"_k, {list({list({(v_cx - (v_hs / V(2))), (v_y - (v_hs / V(2)))}), list({(v_cx + (v_hs / V(2))), (v_y - (v_hs / V(2)))}), list({(v_cx + (v_hs / V(2))), (v_y + (v_hs / V(2)))}), list({(v_cx - (v_hs / V(2))), (v_y + (v_hs / V(2)))}), list({(v_cx - (v_hs / V(2))), (v_y - (v_hs / V(2)))})}), v_ac, v_lw, V(1), V(false)});
                        v_e.invoke(L"line"_k, {list({list({(v_cx - (v_hs * V(0.28))), v_y}), list({(v_cx + (v_hs * V(0.28))), v_y})}), v_ac, v_lw, V(1), V(false)});
                        v_e.invoke(L"line"_k, {list({list({v_cx, (v_y - (v_hs * V(0.28)))}), list({v_cx, (v_y + (v_hs * V(0.28)))})}), v_ac, v_lw, V(1), V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tzRulesClose"_v, record({
        {L"name"_k, L"罫が閉じる"_v},
        {L"en"_k, L"Rules Close"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"wipe"_v},
        {L"w"_k, V(1.1)},
        {L"apply"_k, formula([=](Arguments args117) mutable -> V {
            V v_env = args117[0];
            V v_it = args117[1];
            V v_p = args117[2];
            V v_cx = args117[3];
            (v_p = v_sync({v_env, v_p, v_cx}));
            V v_solo = v_soloOf({v_env, v_it});
            V v_b = v_boxOf({v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_pad = (v_it[L"size"_k] * V(0.14));
            V v_ac = v_accentOf({v_env});
            V v_e = v_E[L"inOutCubic"_k]({v_clamp({((v_p - V(0.16)) / V(0.5))})});
            V v_lo = (v_V ? v_lerp({(v_b[L"x0"_k] - v_pad), v_b[L"cx"_k], v_e}) : v_lerp({(v_b[L"y0"_k] - v_pad), v_b[L"cy"_k], v_e}));
            V v_hi = (v_V ? v_lerp({(v_b[L"x1"_k] + v_pad), v_b[L"cx"_k], v_e}) : v_lerp({(v_b[L"y1"_k] + v_pad), v_b[L"cy"_k], v_e}));
            if(v_V){
                (v_it.at(L"clip"_k) = list({v_lo, v_hi}));
            }else{
                (v_it.at(L"clipY"_k) = list({v_lo, v_hi}));
            }
            if(V(v_e >= V(1))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            if(v_solo){
                return V{};
            }
            V v_half = (((((v_V ? v_b[L"h"_k] : v_b[L"w"_k]) / V(2)) + v_pad) * v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.2))})})) * (V(1) - v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.7)) / V(0.3))})})));
            v_addPost({v_it, formula([=](Arguments args118) mutable -> V {
                V v_en = args118[0];
                V v_i = args118[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_half < V(0.5));})(V(v_en[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_lw = maximum({V(1.5), (v_i[L"size"_k] * V(0.022))});
                V sourceentry119 = (V(v_e >= V(1)) ? list({v_lo}) : list({v_lo, v_hi}));
                for(V entry119 : sourceentry119.each()){
                    verifyBudget();
                    V v_c = entry119;
                    if(v_V){
                        v_en.invoke(L"line"_k, {list({list({v_c, (v_b[L"cy"_k] - v_half)}), list({v_c, (v_b[L"cy"_k] + v_half)})}), v_ac, v_lw, V(1), V(false)});
                    }else{
                        v_en.invoke(L"line"_k, {list({list({(v_b[L"cx"_k] - v_half), v_c}), list({(v_b[L"cx"_k] + v_half), v_c})}), v_ac, v_lw, V(1), V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tzToFootnote"_v, record({
        {L"name"_k, L"脚注になる"_v},
        {L"en"_k, L"To Footnote"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"shrink"_v},
        {L"w"_k, V(0.9)},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args120) mutable -> V {
            V v_dur = args120[0];
            return v_clamp({(v_dur * V(0.36)), V(0.4), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args121) mutable -> V {
            V v_env = args121[0];
            V v_it = args121[1];
            V v_p = args121[2];
            V v_cx = args121[3];
            (v_p = v_sync({v_env, v_p, v_cx}));
            V v_solo = v_soloOf({v_env, v_it});
            V v_b = v_boxOf({v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_sub = v_subOf({v_env});
            V v_al = v_it[L"align"_k];
            V v_size0 = v_it[L"size"_k];
            V v_e = v_E[L"inOutCubic"_k]({v_clamp({(v_p / V(0.45))})});
            V v_s = v_lerp({V(1), V(0.3), v_e});
            if(V(!v_V)){
                (v_it.at(L"x"_k) += (V(v_al == L"left"_v) ? V(0) : (V(v_al == L"right"_v) ? ((-v_b[L"w"_k]) * (V(1) - v_s)) : (((-v_b[L"w"_k]) * (V(1) - v_s)) / V(2)))));
                (v_it.at(L"y"_k) += ((v_b[L"h"_k] * (V(1) - v_s)) / V(2)));
            }else{
                (v_it.at(L"x"_k) += ((v_b[L"w"_k] * (V(1) - v_s)) / V(2)));
                (v_it.at(L"y"_k) += (V(v_al == L"left"_v) ? V(0) : (((-v_b[L"h"_k]) * (V(1) - v_s)) / V(2))));
            }
            (v_it.at(L"size"_k) = (v_size0 * v_s));
            v_resized({v_it});
            if(V(v_it[L"stroke"_k] > V(0))){
                (v_it.at(L"stroke"_k) *= maximum({V(0.4), v_s}));
            }
            if(v_isHex({v_it[L"color"_k]})){
                (v_it.at(L"color"_k) = root[L"mix"_k]({v_it[L"color"_k], v_sub, (v_e * V(0.7))}));
            }
            if(V(v_p >= V(0.8))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            if(([&](V t)->V{return bool(t) ? t : v_it[L"rot"_k];})(v_solo)){
                return V{};
            }
            V v_qd = v_E[L"outExpo"_k]({v_clamp({((v_p - V(0.25)) / V(0.3))})});
            V v_qr = v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.8)) / V(0.2))})});
            v_addPost({v_it, formula([=](Arguments args122) mutable -> V {
                V v_en = args122[0];
                if(([&](V t)->V{return bool(t) ? t : V(v_qd <= v_qr);})(V(v_en[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_lw = maximum({V(1.5), (v_size0 * V(0.02))});
                V v_g = (v_size0 * V(0.12));
                if(V(!v_V)){
                    V v_y = ((v_b[L"y1"_k] - (v_b[L"h"_k] * V(0.3))) - v_g);
                    V v_len = minimum({(v_b[L"w"_k] * V(0.5)), (v_size0 * V(2.4))});
                    v_en.invoke(L"line"_k, {list({list({(v_b[L"x0"_k] + (v_len * v_qr)), v_y}), list({(v_b[L"x0"_k] + (v_len * v_qd)), v_y})}), v_sub, v_lw, V(1), V(false)});
                }else{
                    V v_x = ((v_b[L"x1"_k] - (v_b[L"w"_k] * V(0.3))) - v_g);
                    V v_len = minimum({(v_b[L"h"_k] * V(0.5)), (v_size0 * V(2.4))});
                    v_en.invoke(L"line"_k, {list({list({v_x, (v_b[L"y0"_k] + (v_len * v_qr))}), list({v_x, (v_b[L"y0"_k] + (v_len * v_qd))})}), v_sub, v_lw, V(1), V(false)});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tzToTofu"_v, record({
        {L"name"_k, L"字枠に還る"_v},
        {L"en"_k, L"Back To Boxes"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"ae"_k, L"scatter"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args123) mutable -> V {
            V v_env = args123[0];
            V v_it = args123[1];
            V v_p = args123[2];
            V v_cx = args123[3];
            (v_p = v_sync({v_env, v_p, v_cx}));
            V v_ord = v_orders({v_env, v_it});
            V v_plain = v_plainOf({v_it});
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_col = (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : v_env[L"sc"_k][L"fg"_k]);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args124) mutable -> V {
                V v_i = args124[0];
                return (V(v_p >= ((v_ord[v_i] * V(0.45)) + V(0.05))) ? v_HIDE : V(nullptr));
            })});
            v_addPost({v_it, formula([=](Arguments args125) mutable -> V {
                V v_e = args125[0];
                V v_i = args125[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(1.5), (v_i[L"size"_k] * V(0.022))});
                    V sourceentry127 = v_plain.invoke(L"slice"_k, {V(0), V(40)});
                    for(V entry127 : sourceentry127.each()){
                        verifyBudget();
                        V v_g = entry127;
                        V v_t = (v_ord[v_g[L"i"_k]] * V(0.45));
                        if(([&](V t)->V{return bool(t) ? t : V(v_p >= (v_t + V(0.42)));})(V(v_p < v_t))){
                            continue;
                        }
                        V v_u = ((v_p - v_t) / V(0.42));
                        V v_k = (V(v_u > V(0.8)) ? (V(1) - (v_E[L"inCubic"_k]({((v_u - V(0.8)) / V(0.2))}) * V(0.6))) : V(1));
                        V v_cx = (v_g[L"x"_k] * v_sx);
                        V v_cy = (v_g[L"y"_k] * v_sy);
                        V v_hw = (((v_g[L"w"_k] * v_sx) * V(0.42)) * v_k);
                        V v_hh = (((v_g[L"h"_k] * v_sy) * V(0.42)) * v_k);
                        v_e.invoke(L"line"_k, {list({list({(v_cx - v_hw), (v_cy - v_hh)}), list({(v_cx + v_hw), (v_cy - v_hh)}), list({(v_cx + v_hw), (v_cy + v_hh)}), list({(v_cx - v_hw), (v_cy + v_hh)}), list({(v_cx - v_hw), (v_cy - v_hh)})}), v_col, v_lw, V(1), V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"tzCaretBlink"_v, record({
        {L"name"_k, L"末尾キャレット"_v},
        {L"en"_k, L"End Caret"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"ae"_k, L"still"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args128) mutable -> V {
            V v_env = args128[0];
            V v_it = args128[1];
            V v_amt = args128[2];
            V v_plain = v_plainOf({v_it});
            if(V(!v_plain[L"length"_k])){
                return V{};
            }
            V v_mk = v_clamp({(v_motionK({v_env}) * V(2))});
            V v_N = v_cutN({v_env});
            if(V((v_amt * v_mk) < V(0.05))){
                return V{};
            }
            if(([&](V t)->V{return bool(t) ? V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) != (v_N - V(1))) : t;})(([&](V t)->V{return bool(t) ? V(v_N > V(1)) : t;})(V(v_plain[L"length"_k] <= V(1))))){
                return V{};
            }
            if(V((v_env[L"lt"_k] % V(1.06)) >= V(0.6))){
                return V{};
            }
            V v_g = v_plain[(v_plain[L"length"_k] - V(1))];
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_ac = v_accentOf({v_env});
            v_addPost({v_it, formula([=](Arguments args129) mutable -> V {
                V v_e = args129[0];
                V v_i = args129[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_a = ((v_gA({v_i, v_g}) + (v_gLen({v_i, v_g}) / V(2))) + (v_i[L"size"_k] * V(0.09)));
                    V v_c = v_gC({v_i, v_g});
                    V v_hh = (v_crossK({v_i}) * V(0.54));
                    v_e.invoke(L"line"_k, {list({v_pt({v_V, v_a, (v_c - v_hh)}), v_pt({v_V, v_a, (v_c + v_hh)})}), v_ac, maximum({V(2), (v_i[L"size"_k] * V(0.03))}), ((v_amt * v_mk) * ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k])), V(false)});
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"tzUnderGrow"_v, record({
        {L"name"_k, L"伸びる下線"_v},
        {L"en"_k, L"Growing Underline"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"ae"_k, L"still"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args131) mutable -> V {
            V v_env = args131[0];
            V v_it = args131[1];
            V v_amt = args131[2];
            V v_cx = args131[3];
            V v_lines = v_lineInfo({v_it});
            if(V(!v_lines[L"length"_k])){
                return V{};
            }
            V v_mk = v_clamp({(v_motionK({v_env}) * V(2))});
            V v_al = (v_amt * v_mk);
            if(V(v_al < V(0.03))){
                return V{};
            }
            V v_L = v_lines[(v_lines[L"length"_k] - V(1))];
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_solo = v_soloOf({v_env, v_it});
            V v_ac = v_accentOf({v_env});
            V v_span = maximum({V(0.8), ((([&](V t)->V{return bool(t) ? t : V(2);})(v_cx[L"dur"_k]) - ([&](V t)->V{return bool(t) ? t : V(0);})(v_cx[L"inDur"_k])) - ([&](V t)->V{return bool(t) ? t : V(0);})(v_cx[L"outDur"_k]))});
            V v_g = v_clamp({((v_env[L"lt"_k] - (([&](V t)->V{return bool(t) ? t : V(0);})(v_cx[L"inDur"_k]) * V(0.85))) / v_span)});
            V v_e = (V(0.1) + (V(0.9) * (V(1) - V(std::pow(((V(1) - v_g)).number(), (V(1.5)).number())))));
            v_addPost({v_it, formula([=](Arguments args132) mutable -> V {
                V v_en = args132[0];
                V v_i = args132[1];
                return v_inItem({v_en, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(1.5), (v_i[L"size"_k] * V(0.02))});
                    V v_b = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_e});
                    V v_c = v_under({v_i, v_L, V(0.6)});
                    V v_a = (v_al * ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]));
                    v_en.invoke(L"line"_k, {list({v_pt({v_V, v_L[L"a0"_k], v_c}), v_pt({v_V, v_b, v_c})}), v_ac, v_lw, v_a, V(false)});
                    if(V(!v_solo)){
                        V v_th = (v_crossK({v_i}) * V(0.09));
                        v_en.invoke(L"line"_k, {list({v_pt({v_V, v_b, (v_c - v_th)}), v_pt({v_V, v_b, (v_c + v_th)})}), v_ac, v_lw, v_a, V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"tzIndexCount"_v, record({
        {L"name"_k, L"数える番号"_v},
        {L"en"_k, L"Running Index"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"still"_v},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args134) mutable -> V {
            V v_env = args134[0];
            V v_it = args134[1];
            V v_amt = args134[2];
            V v_cx = args134[3];
            V v_lines = v_lineInfo({v_it});
            if(V(!v_lines[L"length"_k])){
                return V{};
            }
            V v_mk = v_clamp({(v_motionK({v_env}) * V(2))});
            V v_al = (v_amt * v_mk);
            if(V(v_al < V(0.03))){
                return V{};
            }
            if(([&](V t)->V{return bool(t) ? V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) != V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_plainOf({v_it})[L"length"_k] <= V(1))))){
                return V{};
            }
            V v_per = (v_env[L"beat"_k] ? maximum({V(0.3), v_env[L"beat"_k][L"len"_k]}) : V(0.5));
            V v_txt = v_pad2({((V(1) + V(std::floor(((maximum({V(0), (v_env[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_cx[L"inDur"_k]))}) / v_per)).number()))) % V(100))});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_sub = v_subOf({v_env});
            V v_L = v_lines[V(0)];
            v_addPost({v_it, formula([=](Arguments args135) mutable -> V {
                V v_e = args135[0];
                V v_i = args135[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_fs = maximum({(V(14) * v_U({v_e})), (v_i[L"size"_k] * V(0.24))});
                    V v_a = (v_al * ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]));
                    if(v_V){
                        v_label({v_e, v_txt, v_L[L"c"_k], (v_L[L"a1"_k] + (v_fs * V(0.9))), v_fs, v_sub, v_a, L"center"_v});
                    }else{
                        V v_y = (v_over({v_i, v_L, V(0.5)}) - (v_fs * V(0.8)));
                        if(V(!v_i[L"rot"_k])){
                            (v_y = maximum({v_y, ((v_MG({v_e}) + (v_fs * V(0.5))) - v_i[L"y"_k])}));
                        }
                        v_label({v_e, v_txt, v_L[L"a1"_k], v_y, v_fs, v_sub, v_a, L"right"_v});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"tzKernNudge"_v, record({
        {L"name"_k, L"字詰めの手直し"_v},
        {L"en"_k, L"Kerning Nudge"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"ae"_k, L"breathe"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args137) mutable -> V {
            V v_env = args137[0];
            V v_it = args137[1];
            V v_amt = args137[2];
            V v_plain = v_plainOf({v_it});
            V v_lines = v_lineInfo({v_it});
            if(([&](V t)->V{return bool(t) ? t : V(!v_lines[L"length"_k]);})(V(v_plain[L"length"_k] < V(3)))){
                return V{};
            }
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_ac = v_accentOf({v_env});
            V v_per = (v_env[L"beat"_k] ? maximum({V(0.9), (v_env[L"beat"_k][L"len"_k] * V(2))}) : V(1.3));
            V v_t = (v_env[L"ltb"_k] / v_per);
            V v_cyc = V(std::floor((v_t).number()));
            V v_f = (v_t - v_cyc);
            V v_L = v_lines[(root[L"h"_k]({v_seed, v_cyc, V(70)}) % v_lines[L"length"_k])];
            V v_gs = v_plain.invoke(L"filter"_k, {formula([&](Arguments args138) mutable -> V {
                V v_g = args138[0];
                return V(v_g[L"li"_k] == v_L[L"li"_k]);
            })});
            V v_n = v_gs[L"length"_k];
            if(V(v_n < V(3))){
                return V{};
            }
            V v_j = (V(1) + (root[L"h"_k]({v_seed, v_cyc, V(71)}) % (v_n - V(1))));
            V v_sg = ((root[L"h"_k]({v_seed, v_cyc, V(72)}) & V(1)) ? V(1) : (-V(1)));
            V v_prof = (v_E[L"outExpo"_k]({v_clamp({((v_f - V(0.12)) / V(0.1))})}) * (V(1) - v_E[L"inOutCubic"_k]({v_clamp({((v_f - V(0.68)) / V(0.2))})})));
            V v_d = (((((v_sg * v_it[L"size"_k]) * V(0.09)) * v_amt) * minimum({V(1.3), v_motionK({v_env})})) * v_prof);
            if(V(V(std::abs((v_d).number())) < V(0.2))){
                return V{};
            }
            V v_idx = mapOf(v_gs.invoke(L"map"_k, {formula([&](Arguments args139) mutable -> V {
                V v_g = args139[0];
                V v_k = args139[1];
                return list({v_g[L"i"_k], v_k});
            })}));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args140) mutable -> V {
                V v_i = args140[0];
                V v_k = v_idx.invoke(L"get"_k, {v_i});
                if(V(!(v_k).present())){
                    return V(nullptr);
                }
                V v_o = (V(v_k >= v_j) ? (v_d / V(2)) : ((-v_d) / V(2)));
                return (v_V ? record({{L"dy"_k, v_o}}) : record({{L"dx"_k, v_o}}));
            })});
            v_addPost({v_it, formula([=](Arguments args141) mutable -> V {
                V v_e = args141[0];
                V v_i = args141[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_ga = ((((v_gA({v_i, v_gs[(v_j - V(1))]}) + (v_gLen({v_i, v_gs[(v_j - V(1))]}) / V(2))) + v_gA({v_i, v_gs[v_j]})) - (v_gLen({v_i, v_gs[v_j]}) / V(2))) / V(2));
                    v_e.invoke(L"line"_k, {list({v_pt({v_V, v_ga, v_under({v_i, v_L, V(0.56)})}), v_pt({v_V, v_ga, v_under({v_i, v_L, V(0.74)})})}), v_ac, maximum({V(1.5), (v_i[L"size"_k] * V(0.02))}), (v_clamp({(v_prof * v_amt)}) * ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k])), V(false)});
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"tzCounterRules"_v, record({
        {L"name"_k, L"行き違う罫"_v},
        {L"en"_k, L"Passing Rules"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"ae"_k, L"drift"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args143) mutable -> V {
            V v_env = args143[0];
            V v_it = args143[1];
            V v_amt = args143[2];
            V v_lines = v_lineInfo({v_it});
            if(([&](V t)->V{return bool(t) ? t : v_soloOf({v_env, v_it});})(V(!v_lines[L"length"_k]))){
                return V{};
            }
            V v_mk = minimum({V(1.3), v_motionK({v_env})});
            if(V((v_amt * v_mk) < V(0.03))){
                return V{};
            }
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_ac = v_accentOf({v_env});
            V v_u = (V(0.5) - (V(0.5) * V(std::cos(((((v_env[L"lt"_k] * V(1.4)) * v_mk) + ((v_it[L"seed"_k] | V(0)) % V(7)))).number()))));
            v_addPost({v_it, formula([=](Arguments args144) mutable -> V {
                V v_e = args144[0];
                V v_i = args144[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(1.5), (v_i[L"size"_k] * V(0.02))});
                    V v_a = (minimum({V(1), ((v_amt * v_mk) * V(1.5))}) * ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]));
                    V sourceentry146 = v_lines.invoke(L"slice"_k, {V(0), V(4)});
                    for(V entry146 : sourceentry146.each()){
                        verifyBudget();
                        V v_L = entry146;
                        V v_len = (v_L[L"a1"_k] - v_L[L"a0"_k]);
                        V v_seg = (v_len * V(0.3));
                        V v_p1 = (v_L[L"a0"_k] + ((v_len - v_seg) * v_u));
                        V v_p2 = (v_L[L"a0"_k] + ((v_len - v_seg) * (V(1) - v_u)));
                        v_e.invoke(L"line"_k, {list({v_pt({v_V, v_p1, v_over({v_i, v_L, V(0.64)})}), v_pt({v_V, (v_p1 + v_seg), v_over({v_i, v_L, V(0.64)})})}), v_ac, v_lw, v_a, V(false)});
                        v_e.invoke(L"line"_k, {list({v_pt({v_V, v_p2, v_under({v_i, v_L, V(0.64)})}), v_pt({v_V, (v_p2 + v_seg), v_under({v_i, v_L, V(0.64)})})}), v_ac, v_lw, v_a, V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    V v_alive = formula([=](Arguments args147) mutable -> V {
        V v_it = args147[0];
        V v_amin = fallback(args147[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    V v_nonSp = formula([=](Arguments args148) mutable -> V {
        V v_it = args148[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k]))}).invoke(L"filter"_k, {formula([&](Arguments args149) mutable -> V {
            V v_c = args149[0];
            return V(!regex(L"\\s", L"").invoke(L"test"_k, {v_c}));
        })})[L"length"_k];
    });
    V v_qIn = formula([=](Arguments args150) mutable -> V {
        V v_e = args150[0];
        V v_i = args150[1];
        V v_d = fallback(args150[2], V(0.05));
        V v_dur = fallback(args150[3], V(0.5));
        return v_E[L"outExpo"_k]({v_clamp({(((v_e[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_i[L"delay"_k])) - v_d) / v_dur)})});
    });
    v_reg({L"treat"_v, L"tzLineNo"_v, record({
        {L"name"_k, L"行番号"_v},
        {L"en"_k, L"Line Number"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"underline"_v},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args151) mutable -> V {
            V v_rng = args151[0];
            return record({{L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args152) mutable -> V {
            V v_env = args152[0];
            V v_it = args152[1];
            V v_Pt = args152[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_nonSp({v_it}) < V(2));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_col = (v_Pt[L"acc"_k] ? v_accentOf({v_env}) : v_subOf({v_env}));
            V v_txt = v_pad2({(v_lineNo({v_env}) % V(100))});
            v_addPost({v_it, formula([=](Arguments args153) mutable -> V {
                V v_e = args153[0];
                V v_i = args153[1];
                return v_itemSpace({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_Ls = v_lineSpans({v_i});
                    if(V(!v_Ls[L"length"_k])){
                        return V{};
                    }
                    V v_L = v_Ls[V(0)];
                    V v_q = v_qIn({v_e, v_i, V(0.1), V(0.45)});
                    V v_a = ((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_clamp({(v_q * V(1.5))})) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V v_s = v_i[L"size"_k];
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                    V v_fs = maximum({V(12), (v_s * V(0.24))});
                    V v_gap = (v_s * V(0.16));
                    V v_lw = maximum({V(1), (v_s * V(0.014))});
                    V v_mg = (v_MG({v_e}) * V(0.8));
                    V v_nw = (v_fs * V(1.35));
                    if(v_i[L"vertical"_k]){
                        V v_y = (v_L[L"a0"_k] - (v_fs * V(0.95)));
                        if(([&](V t)->V{return bool(t) ? V((v_i[L"y"_k] + v_y) < (v_mg + (v_fs * V(0.5)))) : t;})(V(!v_i[L"rot"_k]))){
                            return V{};
                        }
                        v_label({v_e, v_txt, v_L[L"c"_k], v_y, v_fs, v_col, v_a, L"center"_v});
                        v_e.invoke(L"line"_k, {list({list({(v_L[L"c"_k] - ((v_fs * V(0.6)) * v_q)), (v_L[L"a0"_k] - (v_fs * V(0.3)))}), list({(v_L[L"c"_k] + ((v_fs * V(0.6)) * v_q)), (v_L[L"a0"_k] - (v_fs * V(0.3)))})}), v_col, v_lw, v_a, V(false)});
                    }else{
                        if(([&](V t)->V{return bool(t) ? V(((v_i[L"x"_k] + v_L[L"a0"_k]) - v_mg) >= (v_nw + (v_gap * V(2)))) : t;})(V(!v_i[L"rot"_k]))){
                            v_label({v_e, v_txt, (v_L[L"a0"_k] - (v_gap * V(2))), ((v_L[L"c"_k] + ((v_s * v_sy) * V(0.36))) - (v_fs * V(0.36))), v_fs, v_col, v_a, L"right"_v});
                            V v_hh = (((v_s * v_sy) * V(0.42)) * v_q);
                            v_e.invoke(L"line"_k, {list({list({(v_L[L"a0"_k] - v_gap), (v_L[L"c"_k] - v_hh)}), list({(v_L[L"a0"_k] - v_gap), (v_L[L"c"_k] + v_hh)})}), v_col, v_lw, v_a, V(false)});
                        }else{
                            V v_y = ((v_L[L"c"_k] - ((v_s * v_sy) * V(0.5))) - (v_fs * V(0.85)));
                            if(([&](V t)->V{return bool(t) ? V((v_i[L"y"_k] + v_y) < (v_mg + (v_fs * V(0.5)))) : t;})(V(!v_i[L"rot"_k]))){
                                return V{};
                            }
                            v_label({v_e, v_txt, (v_L[L"a0"_k] + (v_fs * V(0.05))), v_y, v_fs, v_col, v_a, L"left"_v});
                            v_e.invoke(L"line"_k, {list({list({v_L[L"a0"_k], (v_y + (v_fs * V(0.62)))}), list({(v_L[L"a0"_k] + (v_nw * v_q)), (v_y + (v_fs * V(0.62)))})}), v_col, v_lw, v_a, V(false)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"tzSuperNote"_v, record({
        {L"name"_k, L"注番号"_v},
        {L"en"_k, L"Note Mark"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"emphasisDots"_v},
        {L"w"_k, V(0.8)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args155) mutable -> V {
            V v_rng = args155[0];
            return record({{L"star"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"apply"_k, formula([=](Arguments args156) mutable -> V {
            V v_env = args156[0];
            V v_it = args156[1];
            V v_Pt = args156[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_nonSp({v_it}) < V(2));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_col = (v_Pt[L"acc"_k] ? v_accentOf({v_env}) : (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : v_env[L"sc"_k][L"fg"_k]));
            V v_txt = (v_Pt[L"star"_k] ? L"＊"_v : string((((v_lineNo({v_env}) - V(1)) % V(9)) + V(1))));
            v_addPost({v_it, formula([=](Arguments args157) mutable -> V {
                V v_e = args157[0];
                V v_i = args157[1];
                return v_itemSpace({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_Ls = v_lineSpans({v_i});
                    if(V(!v_Ls[L"length"_k])){
                        return V{};
                    }
                    V v_L = v_Ls[(v_Ls[L"length"_k] - V(1))];
                    V v_q = v_qIn({v_e, v_i, V(0.2), V(0.4)});
                    V v_a = ((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_clamp({(v_q * V(2))})) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V v_s = v_i[L"size"_k];
                    V v_fs = maximum({V(12), (v_s * V(0.3))});
                    V v_mg = (v_MG({v_e}) * V(0.6));
                    V v_rise = (((V(1) - v_q) * v_fs) * V(0.3));
                    if(v_i[L"vertical"_k]){
                        V v_x = ((v_L[L"c"_k] + ((v_s * ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k])) * V(0.5))) + (v_fs * V(0.5)));
                        if(([&](V t)->V{return bool(t) ? V(((v_i[L"x"_k] + v_x) + (v_fs * V(0.5))) > (v_e[L"W"_k] - v_mg)) : t;})(V(!v_i[L"rot"_k]))){
                            return V{};
                        }
                        v_label({v_e, v_txt, v_x, ((v_L[L"a1"_k] - (v_fs * V(0.4))) + v_rise), v_fs, v_col, v_a, L"center"_v});
                    }else{
                        V v_x = (v_L[L"a1"_k] + (v_fs * V(0.12)));
                        V v_yT = (v_L[L"c"_k] - ((v_s * ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])) * V(0.36)));
                        if(([&](V t)->V{return bool(t) ? t : V(((v_i[L"x"_k] + v_x) + (v_fs * V(0.75))) <= (v_e[L"W"_k] - v_mg));})(v_i[L"rot"_k])){
                            v_label({v_e, v_txt, v_x, (v_yT + v_rise), v_fs, v_col, v_a, L"left"_v});
                        }else{
                            V v_y = ((v_L[L"c"_k] - ((v_s * ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])) * V(0.5))) - (v_fs * V(0.7)));
                            if(V((v_i[L"y"_k] + v_y) < (v_mg + (v_fs * V(0.5))))){
                                return V{};
                            }
                            v_label({v_e, v_txt, v_L[L"a1"_k], (v_y + v_rise), v_fs, v_col, v_a, L"right"_v});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"tzTypeGuides"_v, record({
        {L"name"_k, L"字面ガイド"_v},
        {L"en"_k, L"Type Guides"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"underline"_v},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args159) mutable -> V {
            V v_rng = args159[0];
            return record({{L"mid"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"ext"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.55)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"apply"_k, formula([=](Arguments args160) mutable -> V {
            V v_env = args160[0];
            V v_it = args160[1];
            V v_Pt = args160[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_nonSp({v_it}) < V(2));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_col = (v_Pt[L"acc"_k] ? v_accentOf({v_env}) : v_subOf({v_env}));
            v_addPre({v_it, formula([=](Arguments args161) mutable -> V {
                V v_e = args161[0];
                V v_i = args161[1];
                return v_itemSpace({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_Ls = v_lineSpans({v_i});
                    if(V(!v_Ls[L"length"_k])){
                        return V{};
                    }
                    V v_s = v_i[L"size"_k];
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_ck = v_crossK({v_i});
                    V v_lw = maximum({V(1.5), (v_s * V(0.015))});
                    V v_ext = (v_s * ([&](V t)->V{return bool(t) ? t : V(0.4);})(v_Pt[L"ext"_k]));
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_o = v_E[L"inCubic"_k]({v_e[L"pOut"_k]});
                    v_Ls.invoke(L"slice"_k, {V(0), V(6)}).invoke(L"forEach"_k, {formula([&](Arguments args163) mutable -> V {
                        V v_L = args163[0];
                        V v_k = args163[1];
                        V v_q = v_qIn({v_e, v_i, (V(0.02) + (v_k * V(0.06))), V(0.55)});
                        V v_a0 = (v_L[L"a0"_k] - v_ext);
                        V v_a1 = (v_L[L"a1"_k] + v_ext);
                        V v_mid = ((v_a0 + v_a1) / V(2));
                        V v_half = ((((v_a1 - v_a0) / V(2)) * v_q) * (V(1) - v_o));
                        if(V(v_half < V(1))){
                            return V{};
                        }
                        V sourceentry164 = list({(-V(0.56)), V(0.56)});
                        for(V entry164 : sourceentry164.each()){
                            verifyBudget();
                            V v_c = entry164;
                            v_e.invoke(L"line"_k, {list({v_pt({v_V, (v_mid - v_half), (v_L[L"c"_k] + (v_ck * v_c))}), v_pt({v_V, (v_mid + v_half), (v_L[L"c"_k] + (v_ck * v_c))})}), v_col, v_lw, (V(0.8) * v_a), V(false)});
                        }
                        if(v_Pt[L"mid"_k]){
                            v_e[L"ctx"_k].invoke(L"save"_k);
                            v_e[L"ctx"_k].invoke(L"setLineDash"_k, {list({(v_s * V(0.07)), (v_s * V(0.07))})});
                            v_e.invoke(L"line"_k, {list({v_pt({v_V, (v_mid - v_half), v_L[L"c"_k]}), v_pt({v_V, (v_mid + v_half), v_L[L"c"_k]})}), v_col, v_lw, (V(0.42) * v_a), V(false)});
                            v_e[L"ctx"_k].invoke(L"restore"_k);
                        }
                        if(([&](V t)->V{return bool(t) ? V(v_o < V(0.4)) : t;})(V(v_q > V(0.6)))){
                            V sourceentry165 = list({v_L[L"a0"_k], v_L[L"a1"_k]});
                            for(V entry165 : sourceentry165.each()){
                                verifyBudget();
                                V v_x = entry165;
                                v_e.invoke(L"line"_k, {list({v_pt({v_V, v_x, ((v_L[L"c"_k] - (v_ck * V(0.56))) - (v_s * V(0.1)))}), v_pt({v_V, v_x, (v_L[L"c"_k] - (v_ck * V(0.56)))})}), v_col, v_lw, (V(0.8) * v_a), V(false)});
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
    v_reg({L"treat"_v, L"tzTocLeader"_v, record({
        {L"name"_k, L"目次リーダー"_v},
        {L"en"_k, L"Contents Leader"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"emphasisDots"_v},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args166) mutable -> V {
            V v_rng = args166[0];
            return record({{L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args167) mutable -> V {
            V v_env = args167[0];
            V v_it = args167[1];
            V v_Pt = args167[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_nonSp({v_it}) < V(3));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_col = (v_Pt[L"acc"_k] ? v_accentOf({v_env}) : v_subOf({v_env}));
            V v_txt = v_pad2({(v_lineNo({v_env}) % V(100))});
            v_addPost({v_it, formula([=](Arguments args168) mutable -> V {
                V v_e = args168[0];
                V v_i = args168[1];
                return v_itemSpace({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_Ls = v_lineSpans({v_i});
                    if(V(!v_Ls[L"length"_k])){
                        return V{};
                    }
                    V v_L = v_Ls[(v_Ls[L"length"_k] - V(1))];
                    V v_q = (v_qIn({v_e, v_i, V(0.15), V(0.6)}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_q <= V(0.01)))){
                        return V{};
                    }
                    V v_s = v_i[L"size"_k];
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_ck = v_crossK({v_i});
                    V v_fs = maximum({V(12), (v_s * V(0.26))});
                    V v_mg = (v_MG({v_e}) * V(0.9));
                    V v_pitch = (v_s * V(0.2));
                    V v_r = maximum({V(1.2), (v_s * V(0.024))});
                    V v_nw = (v_fs * V(1.4));
                    V v_room = (v_i[L"rot"_k] ? V(0) : (v_V ? (((v_e[L"H"_k] - v_mg) - ((v_i[L"y"_k] + v_L[L"a1"_k]) + (v_s * V(0.2)))) - v_nw) : ((((v_e[L"W"_k] - v_mg) - ((v_i[L"x"_k] + v_L[L"a1"_k]) + (v_s * V(0.2)))) - v_nw) - (v_s * V(0.1)))));
                    V v_start;
                    V v_len;
                    V v_c;
                    V v_nc;
                    if(V(v_room >= (v_s * V(0.8)))){
                        (v_start = (v_L[L"a1"_k] + (v_s * V(0.2))));
                        (v_len = minimum({v_room, (v_s * V(1.8))}));
                        (v_c = (v_V ? v_L[L"c"_k] : (v_L[L"c"_k] + (v_ck * V(0.3)))));
                        (v_nc = (v_V ? v_L[L"c"_k] : ((v_L[L"c"_k] + (v_ck * V(0.36))) - (v_fs * V(0.36)))));
                    }else{
                        (v_start = v_L[L"a0"_k]);
                        (v_len = (((v_L[L"a1"_k] - v_L[L"a0"_k]) - v_nw) - (v_s * V(0.08))));
                        (v_c = v_under({v_i, v_L, V(0.7)}));
                        (v_nc = (v_c + (v_V ? V(0) : ((-v_fs) * V(0.06)))));
                    }
                    if(V(v_len < (v_s * V(0.5)))){
                        return V{};
                    }
                    V v_cnt = minimum({V(40), V(std::floor(((v_len / v_pitch)).number()))});
                    V v_shown = V(std::ceil(((v_cnt * v_clamp({(v_q * V(1.4))}))).number()));
                    for(V v_k = V(0); V(v_k < v_shown); (v_k++)){
                        verifyBudget();
                        V v_d = v_pt({v_V, (v_start + (v_pitch * (v_k + V(0.5)))), v_c});
                        v_e.invoke(L"circle"_k, {v_d[V(0)], v_d[V(1)], v_r, v_col, V(nullptr), V(1), v_a, V(false)});
                    }
                    V v_na = (v_a * v_clamp({((v_q * V(3)) - V(2))}));
                    if(V(v_na <= V(0.01))){
                        return V{};
                    }
                    if(v_V){
                        v_label({v_e, v_txt, v_nc, ((v_start + (v_cnt * v_pitch)) + (v_fs * V(0.7))), v_fs, v_col, v_na, L"center"_v});
                    }else{
                        v_label({v_e, v_txt, ((v_start + (v_cnt * v_pitch)) + (v_s * V(0.08))), v_nc, v_fs, v_col, v_na, L"left"_v});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"tzKanaSmall"_v, record({
        {L"name"_k, L"かな小組み"_v},
        {L"en"_k, L"Small Kana"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"ae"_k, L"sizeWave"_v},
        {L"w"_k, V(1)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args170) mutable -> V {
            V v_rng = args170[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.76), V(0.84)})}});
        })},
        {L"apply"_k, formula([=](Arguments args171) mutable -> V {
            V v_env = args171[0];
            V v_it = args171[1];
            V v_Pt = args171[2];
            if(V(!v_alive({v_it, V(0.5)}))){
                return V{};
            }
            V v_lay = root[L"layoutText"_k]({v_it});
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args172) mutable -> V {
                V v_g = args172[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(!v_plain[L"length"_k])){
                return V{};
            }
            V v_ref = flatten({(V(v_plain[L"length"_k] <= V(1)) ? string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k])) : string(v_it[L"text"_k]))});
            V v_big = formula([=](Arguments args173) mutable -> V {
                V v_ch = args173[0];
                return ([&](V t)->V{return bool(t) ? t : regex(L"[A-Za-z0-9]", L"").invoke(L"test"_k, {v_ch});})(([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_ch});})(root[L"isKanji"_k]({v_ch})));
            });
            V v_small = formula([=](Arguments args174) mutable -> V {
                V v_ch = args174[0];
                return root[L"isHira"_k]({v_ch});
            });
            if(([&](V t)->V{return bool(t) ? t : V(!v_ref.invoke(L"some"_k, {v_small}));})(V(!v_ref.invoke(L"some"_k, {v_big})))){
                return V{};
            }
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.8);})(v_Pt[L"k"_k]);
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_al = v_it[L"align"_k];
            V v_sh = cache();
            V v_byLine = cache();
            V sourceentry175 = v_plain;
            for(V entry175 : sourceentry175.each()){
                verifyBudget();
                V v_g = entry175;
                V v_a = v_byLine.invoke(L"get"_k, {v_g[L"li"_k]});
                if(v_a){
                    v_a.invoke(L"push"_k, {v_g});
                }else{
                    v_byLine.invoke(L"set"_k, {v_g[L"li"_k], list({v_g})});
                }
            }
            V sourceentry176 = v_byLine.invoke(L"values"_k);
            for(V entry176 : sourceentry176.each()){
                verifyBudget();
                V v_gs = entry176;
                V v_cum = V(0);
                V v_tmp = list({});
                V sourceentry177 = v_gs;
                for(V entry177 : sourceentry177.each()){
                    verifyBudget();
                    V v_g = entry177;
                    if(root[L"isHira"_k]({v_g[L"ch"_k]})){
                        V v_free = ((V(1) - v_k) * v_gLen({v_it, v_g}));
                        v_tmp.invoke(L"push"_k, {list({v_g[L"i"_k], (-(v_cum + (v_free / V(2))))})});
                        (v_cum += v_free);
                    }else{
                        v_tmp.invoke(L"push"_k, {list({v_g[L"i"_k], (-v_cum)})});
                    }
                }
                V v_base = (v_V ? (V(v_al == L"left"_v) ? V(0) : (v_cum / V(2))) : (V(v_al == L"left"_v) ? V(0) : (V(v_al == L"right"_v) ? v_cum : (v_cum / V(2)))));
                V sourceentry178 = v_tmp;
                for(V entry178 : sourceentry178.each()){
                    verifyBudget();
                    V item179 = entry178;
                    V v_i = item179[0u];
                    V v_d = item179[1u];
                    v_sh.invoke(L"set"_k, {v_i, (v_d + v_base)});
                }
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args180) mutable -> V {
                V v_i = args180[0];
                V v_g = args180[1];
                V v_d = v_sh.invoke(L"get"_k, {v_i});
                if(V(!(v_d).present())){
                    return V(nullptr);
                }
                if(root[L"isHira"_k]({v_g[L"ch"_k]})){
                    return (v_V ? record({{L"s"_k, v_k}, {L"dy"_k, v_d}}) : record({{L"s"_k, v_k}, {L"dx"_k, v_d}, {L"dy"_k, ((((V(1) - v_k) * v_g[L"h"_k]) * v_sy) * V(0.36))}}));
                }
                return (v_d ? (v_V ? record({{L"dy"_k, v_d}}) : record({{L"dx"_k, v_d}})) : V(nullptr));
            })});
            return {};
        })}
    })});
    V v_KM = formula([=](Arguments args181) mutable -> V {
        V v_env = args181[0];
        return v_clamp({(([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]) * V(1.25)), V(0), V(1.25)});
    });
    V v_cuOf = formula([=](Arguments args182) mutable -> V {
        V v_env = args182[0];
        return v_clamp({(v_env[L"lt"_k] / maximum({V(0.3), v_env[L"cut"_k][L"dur"_k]}))});
    });
    v_reg({L"cam"_v, L"tzTabStep"_v, record({
        {L"name"_k, L"タブ送り"_v},
        {L"en"_k, L"Tab Step"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"snapPan"_v},
        {L"plan"_k, formula([=](Arguments args183) mutable -> V {
            V v_rng = args183[0];
            return record({{L"ax"_k, (v_rng.invoke(L"chance"_k, {V(0.7)}) ? V(0) : V(1))}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.014), V(0.02)})}});
        })},
        {L"get"_k, formula([=](Arguments args184) mutable -> V {
            V v_env = args184[0];
            V v_Q = args184[1];
            V v_K = v_KM({v_env});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(2);})(v_Q[L"n"_k]);
            V v_dur = v_env[L"cut"_k][L"dur"_k];
            V v_gap = minimum({V(0.6), maximum({V(0.2), ((v_dur * V(0.6)) / v_n)})});
            V v_done = V(0);
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                (v_done += v_ioc({v_clamp({(((v_env[L"lt"_k] - V(0.18)) - (v_k * v_gap)) / V(0.16))})}));
            }
            V v_d = ((((-([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k])) * ([&](V t)->V{return bool(t) ? t : V(0.016);})(v_Q[L"a"_k])) * (v_n - v_done)) * v_K);
            return (v_Q[L"ax"_k] ? record({{L"y"_k, (v_d * v_env[L"H"_k])}, {L"s"_k, V(1.02)}}) : record({{L"x"_k, (v_d * v_env[L"W"_k])}, {L"s"_k, V(1.02)}}));
        })}
    })});
    v_reg({L"cam"_v, L"tzItalicSet"_v, record({
        {L"name"_k, L"斜体から正体"_v},
        {L"en"_k, L"Italic To Roman"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"dutch"_v},
        {L"plan"_k, formula([=](Arguments args185) mutable -> V {
            V v_rng = args185[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(5.5), V(8)})}});
        })},
        {L"get"_k, formula([=](Arguments args186) mutable -> V {
            V v_env = args186[0];
            V v_Q = args186[1];
            V v_K = v_KM({v_env});
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_env[L"lt"_k] / minimum({V(0.55), maximum({V(0.25), (v_env[L"cut"_k][L"dur"_k] * V(0.4))})}))})});
            return record({{L"skx"_k, (((((-v_d) * ([&](V t)->V{return bool(t) ? t : V(6.5);})(v_Q[L"a"_k])) * v_K) * (V(1) - v_e)) + ((((v_d * V(0.9)) * v_K) * v_cuOf({v_env})) * v_e))}, {L"s"_k, V(1.02)}});
        })}
    })});
    v_reg({L"cam"_v, L"tzMeasureZoom"_v, record({
        {L"name"_k, L"行長合わせ"_v},
        {L"en"_k, L"Measure Set"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"push"_v},
        {L"plan"_k, formula([=](Arguments args187) mutable -> V {
            V v_rng = args187[0];
            return record({{L"wide"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.06)})}});
        })},
        {L"get"_k, formula([=](Arguments args188) mutable -> V {
            V v_env = args188[0];
            V v_Q = args188[1];
            V v_K = v_KM({v_env});
            V v_u = v_E[L"inOutSine"_k]({v_cuOf({v_env})});
            V v_a = ((([&](V t)->V{return bool(t) ? t : V(0.05);})(v_Q[L"a"_k]) * v_K) * (V(1) - v_u));
            return record({{L"sx"_k, (V(v_Q[L"wide"_k] == V(false)) ? (V(1) - (v_a * V(0.7))) : (V(1) + v_a))}, {L"sy"_k, V(1)}, {L"s"_k, V(1.015)}});
        })}
    })});
    v_reg({L"cam"_v, L"tzGridStep"_v, record({
        {L"name"_k, L"方眼ステップ"_v},
        {L"en"_k, L"Grid Step"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"snapPan"_v},
        {L"plan"_k, formula([=](Arguments args189) mutable -> V {
            V v_rng = args189[0];
            return record({{L"per"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.6)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.01), V(0.014)})}, {L"cw"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"s0"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}});
        })},
        {L"get"_k, formula([=](Arguments args190) mutable -> V {
            V v_env = args190[0];
            V v_Q = args190[1];
            V v_K = v_KM({v_env});
            V v_C = list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})});
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"cw"_k]);
            V v_s0 = (v_Q[L"s0"_k] | V(0));
            V v_per = (([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.25)) : t;})(v_env[L"beat"_k]) ? v_env[L"beat"_k][L"len"_k] : ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"per"_k]));
            V v_k = V(std::floor(((v_env[L"lt"_k] / v_per)).number()));
            V v_e = v_ioc({v_clamp({((v_env[L"lt"_k] - (v_k * v_per)) / V(0.14))})});
            V v_at = formula([=](Arguments args191) mutable -> V {
                V v_i = args191[0];
                return v_C[((((v_s0 + (v_dir * v_i)) % V(4)) + V(4)) % V(4))];
            });
            V v_A = v_at({maximum({V(0), (v_k - V(1))})});
            V v_B = v_at({v_k});
            V v_a = (([&](V t)->V{return bool(t) ? t : V(0.012);})(v_Q[L"a"_k]) * v_K);
            return record({{L"x"_k, ((v_lerp({v_A[V(0)], v_B[V(0)], v_e}) * v_env[L"W"_k]) * v_a)}, {L"y"_k, (((v_lerp({v_A[V(1)], v_B[V(1)], v_e}) * v_env[L"H"_k]) * v_a) * V(0.9))}, {L"s"_k, V(1.03)}});
        })}
    })});
    V v_isDark = formula([=](Arguments args192) mutable -> V {
        V v_c = args192[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_evS = formula([=](Arguments args193) mutable -> V {
        V v_ev = args193[0];
        return root[L"h"_k]({round((v_ev[L"t"_k] * V(1000))), V(7717)});
    });
    V v_amp1 = formula([=](Arguments args194) mutable -> V {
        V v_ev = args194[0];
        return v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_ev[L"amp"_k]), V(0.5), V(1.3)});
    });
    V v_popC = formula([=](Arguments args195) mutable -> V {
        V v_sc = args195[0];
        return ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}).invoke(L"find"_k, {formula([&](Arguments args196) mutable -> V {
            V v_c = args196[0];
            return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) > V(1.8)) : t;})(v_c);
        })}));
    });
    V v_hairPx = formula([=](Arguments args197) mutable -> V {
        V v_I = args197[0];
        return maximum({V(1), round((minimum({v_I[L"cw"_k], v_I[L"ch"_k]}) * V(0.0024)))});
    });
    V v_cx2 = formula([=](Arguments args198) mutable -> V {
        V v_c = args198[0];
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
        (v_x.at(L"globalAlpha"_k) = V(1));
        (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
        (v_x.at(L"filter"_k) = L"none"_v);
        return v_x;
    });
    V v_fx = formula([=](Arguments args199) mutable -> V {
        V v_k = args199[0];
        V v_d = args199[1];
        return v_reg({L"fx"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args200) mutable -> V {
                V v_ctx = args200[0];
                V v_ev = args200[1];
                V v_k2 = args200[2];
                V v_I = args200[3];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup201{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_ctx, v_ev, v_clamp({(V(std::isfinite((v_k2).number())) ? v_k2 : V(1))}), v_I});
                }}
                return {};
            })}
        })})});
    });
    v_fx({L"tzRuleFlash"_v, record({
        {L"name"_k, L"罫線フラッシュ"_v},
        {L"en"_k, L"Rule Flash"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1.1)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args202) mutable -> V {
            V v_ctx = args202[0];
            V v_ev = args202[1];
            V v_k = args202[2];
            V v_I = args202[3];
            V item203 = v_I;
            V v_cw = item203[L"cw"_k];
            V v_ch = item203[L"ch"_k];
            V v_sc = item203[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_n = (V(2) + (root[L"h"_k]({v_s, V(1)}) % V(2)));
            V v_w = v_hairPx({v_I});
            V v_vert = V(root[L"r"_k]({v_s, V(2)}) < V(0.2));
            V v_L = (v_vert ? v_cw : v_ch);
            V v_M = (v_vert ? v_ch : v_cw);
            (v_ctx.at(L"fillStyle"_k) = v_popC({v_sc}));
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({v_amp1({v_ev})}));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_pos = round(((v_L * (V(1) + (((root[L"h"_k]({v_s, V(3)}) % V(3)) + (v_i * V(4))) % V(11)))) / V(12)));
                V v_u = v_clamp({((v_k * V(1.25)) - (v_i * V(0.1)))});
                V v_head = v_E[L"outExpo"_k]({v_clamp({(v_u / V(0.45))})});
                V v_tail = v_E[L"inCubic"_k]({v_clamp({((v_u - V(0.5)) / V(0.5))})});
                V v_len = (v_M * (v_head - v_tail));
                if(V(v_len < V(1))){
                    continue;
                }
                V v_x0 = (((v_i + (v_s & V(1))) & V(1)) ? (v_M - (v_M * v_head)) : (v_M * v_tail));
                V v_th = (V(v_i == V(0)) ? (v_w * V(3)) : v_w);
                if(v_vert){
                    v_ctx.invoke(L"fillRect"_k, {(v_pos - (v_th / V(2))), v_x0, v_th, v_len});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {v_x0, (v_pos - (v_th / V(2))), v_len, v_th});
                }
            }
            return {};
        })}
    })});
    v_fx({L"tzKnockBand"_v, record({
        {L"name"_k, L"字抜き帯"_v},
        {L"en"_k, L"Knockout Band"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"invert"_v},
        {L"draw"_k, formula([=](Arguments args204) mutable -> V {
            V v_ctx = args204[0];
            V v_ev = args204[1];
            V v_k = args204[2];
            V v_I = args204[3];
            V item205 = v_I;
            V v_cw = item205[L"cw"_k];
            V v_ch = item205[L"ch"_k];
            V v_S = item205[L"S"_k];
            V v_sc = item205[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_bh = maximum({V(4), round((((v_ch * (V(0.14) + (V(0.1) * root[L"r"_k]({v_s, V(1)})))) * v_amp1({v_ev})) * (V(v_k < V(0.55)) ? V(1) : V(0.34))))});
            V v_y0 = round(v_clamp({((v_ch * (V(0.5) + (V(0.14) * root[L"rs"_k]({v_s, V(2)})))) - (v_bh / V(2))), V(0), (v_ch - v_bh)}));
            V v_T = v_I.invoke(L"tmp"_k, {v_cw, v_bh});
            V v_x = v_cx2({v_T});
            (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
            v_x.invoke(L"drawImage"_k, {v_S, V(0), v_y0, v_cw, v_bh, V(0), V(0), v_cw, v_bh});
            (v_x.at(L"globalCompositeOperation"_k) = L"difference"_v);
            (v_x.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_bh});
            (v_x.at(L"globalCompositeOperation"_k) = L"saturation"_v);
            (v_x.at(L"fillStyle"_k) = L"#808080"_v);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_bh});
            (v_x.at(L"globalCompositeOperation"_k) = L"multiply"_v);
            v_x.invoke(L"drawImage"_k, {v_T, V(0), V(0)});
            (v_x.at(L"globalCompositeOperation"_k) = L"color-dodge"_v);
            (v_x.at(L"fillStyle"_k) = L"#d0d0d0"_v);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_bh});
            if(v_dk){
                (v_x.at(L"globalCompositeOperation"_k) = L"difference"_v);
                (v_x.at(L"fillStyle"_k) = L"#ffffff"_v);
                v_x.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_bh});
            }
            (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"fg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), v_y0, v_cw, v_bh});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"multiply"_v : L"screen"_v));
            v_ctx.invoke(L"drawImage"_k, {v_T, V(0), v_y0});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"lighten"_v : L"darken"_v));
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), v_y0, v_cw, v_bh});
            return {};
        })}
    })});
    v_fx({L"tzColumnShift"_v, record({
        {L"name"_k, L"段ずらし"_v},
        {L"en"_k, L"Column Shift"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args206) mutable -> V {
            V v_ctx = args206[0];
            V v_ev = args206[1];
            V v_k = args206[2];
            V v_I = args206[3];
            V item207 = v_I;
            V v_cw = item207[L"cw"_k];
            V v_ch = item207[L"ch"_k];
            V v_S = item207[L"S"_k];
            V v_sc = item207[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_n = (V(4) + (root[L"h"_k]({v_s, V(1)}) % V(3)));
            V v_sg = ((v_s & V(1)) ? V(1) : (-V(1)));
            V v_d = ((v_ch * V(0.04)) * v_amp1({v_ev}));
            V v_lvl = (V(v_k < V(0.18)) ? V(0.5) : (V(v_k < V(0.5)) ? V(1) : (V(1) - v_ioc({((v_k - V(0.5)) / V(0.5))}))));
            if(V(v_lvl < V(0.004))){
                return V{};
            }
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x0 = round(((v_i * v_cw) / v_n));
                V v_x1 = round((((v_i + V(1)) * v_cw) / v_n));
                v_ctx.invoke(L"drawImage"_k, {v_S, v_x0, V(0), (v_x1 - v_x0), v_ch, v_x0, round((((((v_i & V(1)) ? V(1) : (-V(1))) * v_sg) * v_d) * v_lvl)), (v_x1 - v_x0), v_ch});
            }
            V v_w = v_hairPx({v_I});
            (v_ctx.at(L"globalAlpha"_k) = (V(0.7) * minimum({V(1), (v_lvl * V(2))})));
            (v_ctx.at(L"fillStyle"_k) = v_popC({v_sc}));
            for(V v_i = V(1); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"fillRect"_k, {(round(((v_i * v_cw) / v_n)) - (v_w / V(2))), V(0), v_w, v_ch});
            }
            return {};
        })}
    })});
    v_fx({L"tzRegTicks"_v, record({
        {L"name"_k, L"トンボ点滅"_v},
        {L"en"_k, L"Register Marks"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args208) mutable -> V {
            V v_ctx = args208[0];
            V v_ev = args208[1];
            V v_k = args208[2];
            V v_I = args208[3];
            if(V(!([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_k < V(0.82)) : t;})(V(v_k >= V(0.45)));})(V(v_k < V(0.3))))){
                return V{};
            }
            V item209 = v_I;
            V v_cw = item209[L"cw"_k];
            V v_ch = item209[L"ch"_k];
            V v_sc = item209[L"sc"_k];
            V v_m = minimum({v_cw, v_ch});
            V v_w = v_hairPx({v_I});
            V v_ins = (v_m * V(0.07));
            V v_len = (v_m * V(0.04));
            V v_gap = (v_m * V(0.012));
            (v_ctx.at(L"fillStyle"_k) = (v_ctx.at(L"strokeStyle"_k) = v_popC({v_sc})));
            (v_ctx.at(L"lineWidth"_k) = v_w);
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({v_amp1({v_ev})}));
            V sourceentry210 = list({(-V(1)), V(1)});
            for(V entry210 : sourceentry210.each()){
                verifyBudget();
                V v_sx = entry210;
                V sourceentry211 = list({(-V(1)), V(1)});
                for(V entry211 : sourceentry211.each()){
                    verifyBudget();
                    V v_sy = entry211;
                    V v_x = (V(v_sx < V(0)) ? v_ins : (v_cw - v_ins));
                    V v_y = (V(v_sy < V(0)) ? v_ins : (v_ch - v_ins));
                    v_ctx.invoke(L"fillRect"_k, {(V(v_sx < V(0)) ? ((v_x - v_gap) - v_len) : (v_x + v_gap)), (v_y - (v_w / V(2))), v_len, v_w});
                    v_ctx.invoke(L"fillRect"_k, {(v_x - (v_w / V(2))), (V(v_sy < V(0)) ? ((v_y - v_gap) - v_len) : (v_y + v_gap)), v_w, v_len});
                }
            }
            V v_r = (v_len * V(0.32));
            V v_c = (v_ins * V(0.55));
            V sourceentry212 = list({list({(v_cw / V(2)), v_c}), list({(v_cw / V(2)), (v_ch - v_c)}), list({v_c, (v_ch / V(2))}), list({(v_cw - v_c), (v_ch / V(2))})});
            for(V entry212 : sourceentry212.each()){
                verifyBudget();
                V item213 = entry212;
                V v_x = item213[0u];
                V v_y = item213[1u];
                v_ctx.invoke(L"fillRect"_k, {(v_x - (v_len * V(0.6))), (v_y - (v_w / V(2))), (v_len * V(1.2)), v_w});
                v_ctx.invoke(L"fillRect"_k, {(v_x - (v_w / V(2))), (v_y - (v_len * V(0.6))), v_w, (v_len * V(1.2))});
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), root[L"TAU"_k]});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_fx({L"tzGridFlash"_v, record({
        {L"name"_k, L"方眼フラッシュ"_v},
        {L"en"_k, L"Grid Flash"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args214) mutable -> V {
            V v_ctx = args214[0];
            V v_ev = args214[1];
            V v_k = args214[2];
            V v_I = args214[3];
            V item215 = v_I;
            V v_cw = item215[L"cw"_k];
            V v_ch = item215[L"ch"_k];
            V v_sc = item215[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_w = v_hairPx({v_I});
            V v_rows = (V(v_cw > v_ch) ? V(12) : V(18));
            V v_cols = (V(v_cw > v_ch) ? V(6) : V(4));
            V v_rev = V((v_s & V(1)) == V(1));
            (v_ctx.at(L"fillStyle"_k) = v_popC({v_sc}));
            (v_ctx.at(L"globalAlpha"_k) = ((V(0.5) * v_clamp({v_amp1({v_ev})})) * (V(v_k < V(0.65)) ? V(1) : (V(1) - v_E[L"inCubic"_k]({((v_k - V(0.65)) / V(0.35))})))));
            for(V v_r = V(1); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                V v_len = (v_cw * v_E[L"outExpo"_k]({v_clamp({((v_k - ((v_r / v_rows) * V(0.3))) / V(0.3))})}));
                if(V(v_len < V(1))){
                    continue;
                }
                v_ctx.invoke(L"fillRect"_k, {(v_rev ? (v_cw - v_len) : V(0)), (round(((v_r * v_ch) / v_rows)) - (v_w / V(2))), v_len, v_w});
            }
            for(V v_c = V(1); V(v_c < v_cols); (v_c++)){
                verifyBudget();
                V v_len = (v_ch * v_E[L"outExpo"_k]({v_clamp({(((v_k - V(0.12)) - ((v_c / v_cols) * V(0.2))) / V(0.3))})}));
                if(V(v_len < V(1))){
                    continue;
                }
                v_ctx.invoke(L"fillRect"_k, {(round(((v_c * v_cw) / v_cols)) - (v_w / V(2))), V(0), v_w, v_len});
            }
            return {};
        })}
    })});
    v_fx({L"tzFrameStep"_v, record({
        {L"name"_k, L"コマ位置送り"_v},
        {L"en"_k, L"Frame Step"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args216) mutable -> V {
            V v_ctx = args216[0];
            V v_ev = args216[1];
            V v_k = args216[2];
            V v_I = args216[3];
            V item217 = v_I;
            V v_cw = item217[L"cw"_k];
            V v_ch = item217[L"ch"_k];
            V v_S = item217[L"S"_k];
            V v_sc = item217[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_a = ((minimum({v_cw, v_ch}) * V(0.024)) * v_amp1({v_ev}));
            V v_i = minimum({V(3), V(std::floor(((v_k * V(4))).number()))});
            if(V(v_i >= V(3))){
                return V{};
            }
            V v_path = list({list({V(1), V(0)}), list({V(1), V(1)}), list({V(0), V(1)})});
            V v_sx = ((v_s & V(1)) ? V(1) : (-V(1)));
            V v_sy = ((v_s & V(2)) ? V(1) : (-V(1)));
            V v_q = ((v_s & V(4)) ? list({v_path[v_i][V(1)], v_path[v_i][V(0)]}) : v_path[v_i]);
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"drawImage"_k, {v_S, round(((v_q[V(0)] * v_sx) * v_a)), round(((v_q[V(1)] * v_sy) * v_a))});
            return {};
        })}
    })});
    V v_bell = formula([=](Arguments args218) mutable -> V {
        V v_k = args218[0];
        return V(std::sin(((V(3.141592653589793) * v_clamp({v_k}))).number()));
    });
    V v_part = formula([=](Arguments args219) mutable -> V {
        V v_ctx = args219[0];
        V v_C = args219[1];
        V v_x = args219[2];
        V v_y = args219[3];
        V v_w = args219[4];
        V v_h = args219[5];
        V v_x0 = maximum({V(0), V(std::floor((v_x).number()))});
        V v_y0 = maximum({V(0), V(std::floor((v_y).number()))});
        V v_x1 = minimum({v_C[L"width"_k], V(std::ceil(((v_x + v_w)).number()))});
        V v_y1 = minimum({v_C[L"height"_k], V(std::ceil(((v_y + v_h)).number()))});
        if(([&](V t)->V{return bool(t) ? t : V((v_y1 - v_y0) < V(1));})(V((v_x1 - v_x0) < V(1)))){
            return V{};
        }
        v_ctx.invoke(L"drawImage"_k, {v_C, v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0)});
        return {};
    });
    V v_tAcc = formula([=](Arguments args220) mutable -> V {
        V v_I = args220[0];
        V v_sc = v_I[L"sc"_k];
        V v_pb = ([&](V t)->V{return bool(t) ? t : v_sc;})(v_I[L"scPrev"_k])[L"bg"_k];
        V sourceentry221 = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]});
        for(V entry221 : sourceentry221.each()){
            verifyBudget();
            V v_c = entry221;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_pb}) >= V(1.4)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.8)) : t;})(v_c))){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_trReg = formula([=](Arguments args222) mutable -> V {
        V v_k = args222[0];
        V v_d = args222[1];
        return v_reg({L"trans"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args223) mutable -> V {
                V v_ctx = args223[0];
                V v_A = args223[1];
                V v_B = args223[2];
                V v_p = args223[3];
                V v_I = args223[4];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup224{[&](){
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
    v_trReg({L"tzRuleSplit"_v, record({
        {L"name"_k, L"罫割り"_v},
        {L"en"_k, L"Rule Split"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"doorsOpen"_v},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args225) mutable -> V {
            V v_rng = args225[0];
            return record({{L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.58)})}});
        })},
        {L"draw"_k, formula([=](Arguments args226) mutable -> V {
            V v_ctx = args226[0];
            V v_A = args226[1];
            V v_B = args226[2];
            V v_p = args226[3];
            V v_I = args226[4];
            V v_Pt = args226[5];
            V item227 = v_I;
            V v_cw = item227[L"cw"_k];
            V v_ch = item227[L"ch"_k];
            V v_V = V(!V(!v_Pt[L"vert"_k]));
            V v_L = (v_V ? v_cw : v_ch);
            V v_M = (v_V ? v_ch : v_cw);
            V v_c = round((v_L * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Pt[L"at"_k])));
            V v_ac = v_tAcc({v_I});
            V v_lw = maximum({V(2), round((minimum({v_cw, v_ch}) * V(0.003)))});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            V v_q1 = v_E[L"inOutCubic"_k]({v_clamp({(v_p / V(0.3))})});
            V v_q2 = v_E[L"inOutCubic"_k]({v_clamp({((v_p - V(0.24)) / V(0.76))})});
            V v_lo = v_lerp({v_c, V(0), v_q2});
            V v_hi = v_lerp({v_c, v_L, v_q2});
            if(V((v_hi - v_lo) >= V(1))){
                if(v_V){
                    v_part({v_ctx, v_B, v_lo, V(0), (v_hi - v_lo), v_ch});
                }else{
                    v_part({v_ctx, v_B, V(0), v_lo, v_cw, (v_hi - v_lo)});
                }
            }
            (v_ctx.at(L"fillStyle"_k) = v_ac);
            (v_ctx.at(L"globalAlpha"_k) = (V(1) - v_clamp({((v_q2 - V(0.85)) / V(0.15))})));
            V v_half = ((v_M / V(2)) * v_q1);
            V sourceentry228 = (V(v_q2 > V(0)) ? list({v_lo, v_hi}) : list({v_c}));
            for(V entry228 : sourceentry228.each()){
                verifyBudget();
                V v_y = entry228;
                if(v_V){
                    v_ctx.invoke(L"fillRect"_k, {(v_y - (v_lw / V(2))), ((v_M / V(2)) - v_half), v_lw, (v_half * V(2))});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {((v_M / V(2)) - v_half), (v_y - (v_lw / V(2))), (v_half * V(2)), v_lw});
                }
            }
            return {};
        })}
    })});
    v_trReg({L"tzColumnReplace"_v, record({
        {L"name"_k, L"段ごと差し替え"_v},
        {L"en"_k, L"Column Replace"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"blinds"_v},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args229) mutable -> V {
            V v_rng = args229[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(4), V(7)})}, {L"rtl"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"draw"_k, formula([=](Arguments args230) mutable -> V {
            V v_ctx = args230[0];
            V v_A = args230[1];
            V v_B = args230[2];
            V v_p = args230[3];
            V v_I = args230[4];
            V v_Pt = args230[5];
            V item231 = v_I;
            V v_cw = item231[L"cw"_k];
            V v_ch = item231[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(5);})(v_Pt[L"n"_k]);
            V v_ac = v_tAcc({v_I});
            V v_lw = maximum({V(2), round((minimum({v_cw, v_ch}) * V(0.0028)))});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_j = (v_Pt[L"rtl"_k] ? ((v_n - V(1)) - v_i) : v_i);
                V v_u = v_clamp({((v_p - ((v_i / v_n) * V(0.78))) / V(0.22))});
                if(V(v_u <= V(0))){
                    continue;
                }
                V v_x0 = round(((v_j * v_cw) / v_n));
                V v_x1 = round((((v_j + V(1)) * v_cw) / v_n));
                v_part({v_ctx, v_B, v_x0, V(0), (v_x1 - v_x0), v_ch});
                if(V(v_u < V(1))){
                    (v_ctx.at(L"fillStyle"_k) = v_ac);
                    v_ctx.invoke(L"fillRect"_k, {v_x0, (round((v_ch * v_E[L"outCubic"_k]({v_u}))) - (v_lw / V(2))), (v_x1 - v_x0), v_lw});
                    v_ctx.invoke(L"fillRect"_k, {v_x0, V(0), v_lw, v_ch});
                    v_ctx.invoke(L"fillRect"_k, {(v_x1 - v_lw), V(0), v_lw, v_ch});
                }
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_bell({v_p})));
            (v_ctx.at(L"fillStyle"_k) = v_ac);
            for(V v_i = V(1); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"fillRect"_k, {(round(((v_i * v_cw) / v_n)) - (v_lw / V(4))), V(0), (v_lw / V(2)), v_ch});
            }
            return {};
        })}
    })});
    v_trReg({L"tzBaselineFold"_v, record({
        {L"name"_k, L"基線に畳む"_v},
        {L"en"_k, L"Baseline Fold"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"cubeTurn"_v},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args232) mutable -> V {
            V v_rng = args232[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {V(0.5), V(0.66)})}});
        })},
        {L"draw"_k, formula([=](Arguments args233) mutable -> V {
            V v_ctx = args233[0];
            V v_A = args233[1];
            V v_B = args233[2];
            V v_p = args233[3];
            V v_I = args233[4];
            V v_Pt = args233[5];
            V item234 = v_I;
            V v_cw = item234[L"cw"_k];
            V v_ch = item234[L"ch"_k];
            V v_sc = item234[L"sc"_k];
            V v_yb = round((v_ch * ([&](V t)->V{return bool(t) ? t : V(0.58);})(v_Pt[L"at"_k])));
            V v_ac = v_tAcc({v_I});
            V v_lw = maximum({V(2), round((minimum({v_cw, v_ch}) * V(0.003)))});
            V v_first = V(v_p < V(0.5));
            V v_sy = maximum({V(0.002), (v_first ? (V(1) - v_E[L"inCubic"_k]({(v_p / V(0.5))})) : v_E[L"outCubic"_k]({((v_p - V(0.5)) / V(0.5))}))});
            (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({([&](V t)->V{return bool(t) ? t : v_sc;})(v_I[L"scPrev"_k])[L"bg"_k], v_sc[L"bg"_k], v_clamp({v_p})}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), v_sy, V(0), (v_yb * (V(1) - v_sy))});
            v_ctx.invoke(L"drawImage"_k, {(v_first ? v_A : v_B), V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            (v_ctx.at(L"globalAlpha"_k) = (v_clamp({(v_p / V(0.2))}) * (V(1) - v_clamp({((v_p - V(0.8)) / V(0.2))}))));
            (v_ctx.at(L"fillStyle"_k) = v_ac);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_yb - (v_lw / V(2))), v_cw, v_lw});
            return {};
        })}
    })});
}
}
