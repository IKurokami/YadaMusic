// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_typoA
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_typoA(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2typoA"_v;
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_regL = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, v_def, v_P});
    });
    V v_regD = formula([=](Arguments args2) mutable -> V {
        V v_key = args2[0];
        V v_def = args2[1];
        return root[L"register"_k]({L"decor"_v, v_key, v_def, v_P});
    });
    V v_clean = formula([=](Arguments args3) mutable -> V {
        V v_t = args3[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_slotsOf = formula([=](Arguments args4) mutable -> V {
        V v_t = args4[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s　]+", L"g"), L" "_v})});
    });
    V v_isSp = formula([=](Arguments args5) mutable -> V {
        V v_c = args5[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
    });
    V v_fontsOf = formula([=](Arguments args6) mutable -> V {
        V v_st = args6[0];
        V v_roles = args6[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_monoF = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_bodyF = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_serifF = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return ([&](V t)->V{return bool(t) ? t : L"mincho"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"serif"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"serif"_k]));
    });
    V v_outK = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_pad2 = formula([=](Arguments args11) mutable -> V {
        V v_n = args11[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_hair = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        return maximum({V(1), (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.0014))});
    });
    V v_UB = root[L"unionBB"_k];
    V v_isLatinT = formula([=](Arguments args13) mutable -> V {
        V v_t = args13[0];
        return ([&](V t)->V{return bool(t) ? V(!regex(L"[぀-ヿ㐀-鿿＀-￯]", L"").invoke(L"test"_k, {v_t})) : t;})(regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_t}));
    });
    V v_labelSize = formula([=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        return v_clamp({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.018)), V(11), V(22)});
    });
    V v_accentOn = formula([=](Arguments args15) mutable -> V {
        V v_sc = args15[0];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.8)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
    });
    V v_label = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_text = args16[1];
        V v_x = args16[2];
        V v_y = args16[3];
        V v_o = fallback(args16[4], record());
        return v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_o[L"font"_k])}, {L"size"_k, ([&](V t)->V{return bool(t) ? t : v_labelSize({v_env});})(v_o[L"size"_k])}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"left"_v;})(v_o[L"align"_k])}, {L"track"_k, ([&](V t)->V{return t.present() ? t : V(0.12);})(v_o[L"track"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"sub"_k];})(v_o[L"color"_k])}, {L"alpha"_k, ([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k])}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"rot"_k])}, {L"ghost"_k, V(false)}})});
    });
    V v_tw = formula([=](Arguments args17) mutable -> V {
        V v_text = args17[0];
        V v_font = args17[1];
        V v_size = args17[2];
        V v_track = fallback(args17[3], V(0.12));
        return root[L"measure"_k]({record({{L"text"_k, string(v_text)}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"track"_k, v_track}})})[L"w"_k];
    });
    V v_splitL = formula([=](Arguments args18) mutable -> V {
        V v_t = args18[0];
        V v_per = args18[1];
        V v_ls = root[L"splitLines"_k]({v_t, maximum({V(1), v_per})}).invoke(L"split"_k, {L"\n"_v});
        V v_out = list({});
        V sourceentry19 = v_ls;
        for(V entry19 : sourceentry19.each()){
            verifyBudget();
            V v_l = entry19;
            if(([&](V t)->V{return bool(t) ? flatten({v_l}).invoke(L"every"_k, {formula([&](Arguments args20) mutable -> V {
                V v_c = args20[0];
                return ([&](V t)->V{return bool(t) ? t : V(v_c == L" "_v);})(root[L"isPunct"_k]({v_c}));
            })}) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_l);
            }else{
                v_out.invoke(L"push"_k, {v_l});
            }
        }
        return v_out.invoke(L"join"_k, {L"\n"_v});
    });
    V v_mainLines = formula([=](Arguments args21) mutable -> V {
        V v_text = args21[0];
        V v_W = args21[1];
        V v_H = args21[2];
        V v_perL = fallback(args21[3], V(11));
        V v_perP = fallback(args21[4], V(5));
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        V v_n = root[L"glyphCount"_k]({v_t});
        V v_per = (V(v_W < v_H) ? v_perP : v_perL);
        if(V(v_n <= v_per)){
            return v_t;
        }
        return v_splitL({v_t, V(std::ceil(((v_n / V(std::ceil(((v_n / v_per)).number())))).number()))});
    });
    V v_glyphPts = formula([=](Arguments args22) mutable -> V {
        V v_it = args22[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry23 = v_lay;
        for(V entry23 : sourceentry23.each()){
            verifyBudget();
            V v_g = entry23;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            v_out.invoke(L"push"_k, {record({{L"ch"_k, v_g[L"ch"_k]}, {L"x"_k, (v_it[L"x"_k] + (v_g[L"x"_k] * v_sx))}, {L"y"_k, (v_it[L"y"_k] + (v_g[L"y"_k] * v_sy))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}, {L"li"_k, v_g[L"li"_k]}, {L"i"_k, v_out[L"length"_k]}})});
        }
        return v_out;
    });
    V v_okKey = formula([=](Arguments args24) mutable -> V {
        V v_c = args24[0];
        return ([&](V t)->V{return bool(t) ? V(!root[L"isSmallKana"_k]({v_c})) : t;})(([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(([&](V t)->V{return bool(t) ? V(!v_isSp({v_c})) : t;})(v_c)));
    });
    V v_keyIndex = formula([=](Arguments args25) mutable -> V {
        V v_arr = args25[0];
        V v_mode = args25[1];
        if(V(v_mode == L"mid"_v)){
            V v_mid = V(std::floor((((v_arr[L"length"_k] - V(1)) / V(2))).number()));
            for(V v_d = V(0); V(v_d < v_arr[L"length"_k]); (v_d++)){
                verifyBudget();
                if(v_okKey({v_arr[(v_mid + v_d)]})){
                    return (v_mid + v_d);
                }
                if(v_okKey({v_arr[(v_mid - v_d)]})){
                    return (v_mid - v_d);
                }
            }
        }
        V v_best = (-V(1));
        V v_bl = V(0);
        for(V v_i = V(0); V(v_i < v_arr[L"length"_k]); (v_i++)){
            verifyBudget();
            if(V(!root[L"isKanji"_k]({v_arr[v_i]}))){
                continue;
            }
            V v_j = v_i;
            while(([&](V t)->V{return bool(t) ? root[L"isKanji"_k]({v_arr[v_j]}) : t;})(V(v_j < v_arr[L"length"_k]))){
                verifyBudget();
                (v_j++);
            }
            if(V((v_j - v_i) > v_bl)){
                (v_bl = (v_j - v_i));
                (v_best = v_i);
            }
            (v_i = v_j);
        }
        if(V(v_best >= V(0))){
            return v_best;
        }
        for(V v_i = V(0); V(v_i < v_arr[L"length"_k]); (v_i++)){
            verifyBudget();
            if(v_okKey({v_arr[v_i]})){
                return v_i;
            }
        }
        return V(0);
    });
    V v_glue = formula([=](Arguments args26) mutable -> V {
        V v_u = args26[0];
        V v_out = list({});
        V sourceentry27 = v_u;
        for(V entry27 : sourceentry27.each()){
            verifyBudget();
            V v_w = entry27;
            V v_a = flatten({v_w.invoke(L"trim"_k)});
            V v_c0 = v_a[V(0)];
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? L"はがをにでとのへもてだねよ"_v.invoke(L"includes"_k, {v_c0}) : t;})(V(v_a[L"length"_k] == V(1)));})(([&](V t)->V{return bool(t) ? t : V(v_c0 == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isSmallKana"_k]({v_c0});})(root[L"isPunct"_k]({v_c0})))) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_w);
            }else{
                v_out.invoke(L"push"_k, {v_w});
            }
        }
        return v_out;
    });
    V v_charUnits = formula([=](Arguments args28) mutable -> V {
        V v_txt = args28[0];
        V v_out = list({});
        V sourceentry29 = flatten({v_clean({v_txt})});
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V v_c = entry29;
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isSmallKana"_k]({v_c});})(root[L"isPunct"_k]({v_c}))) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_c);
            }else{
                v_out.invoke(L"push"_k, {v_c});
            }
        }
        return v_out;
    });
    V v_unitsOf = formula([=](Arguments args30) mutable -> V {
        V v_cut = args30[0];
        V v_want = fallback(args30[1], V(2));
        V v_txt = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k])).invoke(L"trim"_k);
        if(v_isLatinT({v_txt})){
            return v_txt.invoke(L"split"_k, {regex(L"\\s+", L"")}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}).invoke(L"map"_k, {formula([&](Arguments args31) mutable -> V {
                V v_w = args31[0];
                V v_i = args31[1];
                return ((v_i ? L" "_v : L""_v) + v_w);
            })});
        }
        V v_a = v_glue({([&](V t)->V{return bool(t) ? t : list({});})(v_cut[L"words"_k]).invoke(L"map"_k, {formula([](Arguments args)->V{return string(args[0]);})}).invoke(L"filter"_k, {formula([&](Arguments args32) mutable -> V {
            V v_w = args32[0];
            return v_w.invoke(L"trim"_k);
        })})});
        if(V(v_a[L"length"_k] >= v_want)){
            return v_a;
        }
        V v_b = v_glue({([&](V t)->V{return bool(t) ? t : list({});})(root[L"segments"_k]({v_txt})).invoke(L"filter"_k, {formula([&](Arguments args33) mutable -> V {
            V v_w = args33[0];
            return v_w.invoke(L"trim"_k);
        })})});
        if(V(v_b[L"length"_k] >= v_want)){
            return v_b;
        }
        V v_c = v_charUnits({v_txt});
        return (V(v_c[L"length"_k] >= maximum({v_a[L"length"_k], v_b[L"length"_k]})) ? v_c : (V(v_b[L"length"_k] > v_a[L"length"_k]) ? v_b : v_a));
    });
    V v_groupFr = formula([=](Arguments args34) mutable -> V {
        V v_units = args34[0];
        V v_fr = args34[1];
        V v_lens = v_units.invoke(L"map"_k, {formula([&](Arguments args35) mutable -> V {
            V v_u = args35[0];
            return root[L"glyphCount"_k]({v_u});
        })});
        V v_tot = v_lens.invoke(L"reduce"_k, {formula([&](Arguments args36) mutable -> V {
            V v_a = args36[0];
            V v_b = args36[1];
            return (v_a + v_b);
        }), V(0)});
        V v_out = list({});
        V v_cur = L""_v;
        V v_acc = V(0);
        v_units.invoke(L"forEach"_k, {formula([&](Arguments args37) mutable -> V {
            V v_u = args37[0];
            V v_i = args37[1];
            (v_cur += v_u);
            (v_acc += v_lens[v_i]);
            if(([&](V t)->V{return bool(t) ? V(v_acc >= ((v_tot * v_fr[v_out[L"length"_k]]) - (v_lens[(v_i + V(1))] * V(0.5)))) : t;})(([&](V t)->V{return bool(t) ? V(v_i < (v_units[L"length"_k] - V(1))) : t;})(V(v_out[L"length"_k] < (v_fr[L"length"_k] - V(1)))))){
                v_out.invoke(L"push"_k, {v_cur.invoke(L"trim"_k)});
                (v_cur = L""_v);
            }
            return {};
        })});
        if(v_cur.invoke(L"trim"_k)){
            v_out.invoke(L"push"_k, {v_cur.invoke(L"trim"_k)});
        }
        return v_out;
    });
    V v_evenFr = formula([=](Arguments args38) mutable -> V {
        V v_L = args38[0];
        return from(record({{L"length"_k, v_L}}), formula([=](Arguments args39) mutable -> V {
            V v__ = args39[0];
            V v_i = args39[1];
            return ((v_i + V(1)) / v_L);
        }));
    });
    V v_rectPts = formula([=](Arguments args40) mutable -> V {
        V v_x0 = args40[0];
        V v_y0 = args40[1];
        V v_x1 = args40[2];
        V v_y1 = args40[3];
        return list({list({v_x0, v_y0}), list({v_x1, v_y0}), list({v_x1, v_y1}), list({v_x0, v_y1}), list({v_x0, v_y0})});
    });
    V v_dashLine = formula([=](Arguments args41) mutable -> V {
        V v_env = args41[0];
        V v_a = args41[1];
        V v_b = args41[2];
        V v_col = args41[3];
        V v_lw = args41[4];
        V v_alpha = args41[5];
        V v_on = args41[6];
        V v_off = args41[7];
        if(([&](V t)->V{return bool(t) ? t : V(v_alpha <= V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"setLineDash"_k, {list({v_on, v_off})});
        v_env.invoke(L"line"_k, {list({v_a, v_b}), v_col, v_lw, v_alpha, V(false)});
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    v_regL({L"tzWarichu"_v, record({
        {L"name"_k, L"割り書き"_v},
        {L"en"_k, L"Split-line Note"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"mixed"_v},
        {L"w"_k, V(1)},
        {L"portrait"_k, V(0.5)},
        {L"fits"_k, formula([=](Arguments args42) mutable -> V {
            V v_n = args42[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args43) mutable -> V {
            V v_rng = args43[0];
            V v_cut = args43[1];
            V v_st = args43[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fs"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"lead"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"paren"_v, L"paren"_v, L"rule"_v, L"none"_v})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"ratio"_k, v_rng.invoke(L"range"_k, {V(0.38), V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args44) mutable -> V {
            V v_env = args44[0];
            V item45 = v_env;
            V v_W = item45[L"W"_k];
            V v_H = item45[L"H"_k];
            V v_sc = item45[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_units = v_unitsOf({v_cut});
            V v_tot = v_units.invoke(L"reduce"_k, {formula([&](Arguments args46) mutable -> V {
                V v_a = args46[0];
                V v_u = args46[1];
                return (v_a + root[L"glyphCount"_k]({v_u}));
            }), V(0)});
            V v_parts = v_groupFr({v_units, list({(v_Pm[L"lead"_k] ? (V(1) - v_Pm[L"ratio"_k]) : v_Pm[L"ratio"_k]), V(1)})});
            if(V(v_parts[L"length"_k] < V(2))){
                V v_t = string(v_cut[L"text"_k]).invoke(L"trim"_k);
                return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_t}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * V(0.5))}), (v_M * V(0.3))})}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}})});
            }
            V v_big = (v_Pm[L"lead"_k] ? v_parts[V(1)] : v_parts[V(0)]);
            V v_small = (v_Pm[L"lead"_k] ? v_parts[V(0)] : v_parts[V(1)]);
            V v_nS = root[L"glyphCount"_k]({v_small});
            V v_st2 = v_small;
            if(v_isLatinT({v_small})){
                V v_ws = v_small.invoke(L"split"_k, {regex(L"\\s+", L"")});
                if(V(v_ws[L"length"_k] >= V(2))){
                    (v_st2 = v_groupFr({v_ws.invoke(L"map"_k, {formula([&](Arguments args47) mutable -> V {
                        V v_w = args47[0];
                        V v_i = args47[1];
                        return ((v_i ? L" "_v : L""_v) + v_w);
                    })}), list({V(0.5), V(1)})}).invoke(L"join"_k, {L"\n"_v}));
                }
            }else{
                if(V(v_nS >= V(2))){
                    (v_st2 = v_splitL({v_small, V(std::ceil(((v_nS / V(2))).number()))}));
                }
            }
            V v_two = V(v_st2.invoke(L"indexOf"_k, {L"\n"_v}) >= V(0));
            V v_kS = (v_two ? V(0.44) : V(0.5));
            V v_oS = record({{L"lead"_k, V(1.14)}, {L"track"_k, V(0.04)}});
            V v_wb = root[L"measure"_k]({record({{L"text"_k, v_big}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, V(0.02)}})})[L"w"_k];
            V v_ms = root[L"measure"_k]({assign({record({{L"text"_k, v_st2}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, (V(100) * v_kS)}}), v_oS})});
            V v_gap = V(16);
            V v_padB = (V(v_Pm[L"mark"_k] == L"paren"_v) ? V(12) : V(0));
            V v_total = (((v_wb + v_gap) + v_ms[L"w"_k]) + (v_padB * V(2)));
            V v_S = minimum({(v_M * V(0.32)), (((v_W * V(0.86)) / v_total) * V(100)), (v_H * V(0.5))});
            V v_k = (v_S / V(100));
            V v_x0 = ((v_W / V(2)) - ((v_total * v_k) / V(2)));
            V v_cy = (v_H / V(2));
            V v_xBig = (v_Pm[L"lead"_k] ? (v_x0 + (((v_ms[L"w"_k] + (v_padB * V(2))) + v_gap) * v_k)) : v_x0);
            V v_xS = (v_Pm[L"lead"_k] ? (v_x0 + (v_padB * v_k)) : (v_x0 + (((v_wb + v_gap) + v_padB) * v_k)));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = v_labelSize({v_env});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_big}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_S}, {L"align"_k, L"left"_v}, {L"x"_k, v_xBig}, {L"y"_k, v_cy}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_Pm[L"lead"_k] ? V(3) : V(0))}})});
            (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_st2}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, (v_S * v_kS)}, {L"align"_k, L"left"_v}, {L"x"_k, v_xS}, {L"y"_k, (v_two ? (v_cy + (v_S * V(0.01))) : (v_cy + (v_S * V(0.2))))}, {L"color"_k, (v_Pm[L"acc"_k] ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, (v_Pm[L"lead"_k] ? V(0) : V(3))}}), v_oS})})}));
            V v_e = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.18)) / V(0.6))})}) * v_out);
            if(V(v_e > V(0))){
                V v_xa = (v_xS - ((v_padB * V(0.55)) * v_k));
                V v_xb = ((v_xS + (v_ms[L"w"_k] * v_k)) + ((v_padB * V(0.55)) * v_k));
                V v_t = (v_S * V(0.07));
                V v_hh = ((v_S * V(0.47)) * v_e);
                if(V(v_Pm[L"mark"_k] == L"paren"_v)){
                    v_env.invoke(L"line"_k, {list({list({(v_xa + v_t), (v_cy - v_hh)}), list({v_xa, (v_cy - v_hh)}), list({v_xa, (v_cy + v_hh)}), list({(v_xa + v_t), (v_cy + v_hh)})}), v_sc[L"sub"_k], v_lw, V(0.85), V(false)});
                    v_env.invoke(L"line"_k, {list({list({(v_xb - v_t), (v_cy - v_hh)}), list({v_xb, (v_cy - v_hh)}), list({v_xb, (v_cy + v_hh)}), list({(v_xb - v_t), (v_cy + v_hh)})}), v_sc[L"sub"_k], v_lw, V(0.85), V(false)});
                }else{
                    if(V(v_Pm[L"mark"_k] == L"rule"_v)){
                        V v_y = (v_cy + (v_S * V(0.62)));
                        v_env.invoke(L"line"_k, {list({list({v_x0, v_y}), list({v_lerp({v_x0, (v_x0 + (v_total * v_k)), v_e}), v_y})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                        V v_xm = (v_Pm[L"lead"_k] ? (v_xBig - ((v_gap * v_k) / V(2))) : (v_xS - ((v_gap * v_k) / V(2))));
                        v_env.invoke(L"line"_k, {list({list({v_xm, v_y}), list({v_xm, (v_y - ((v_S * V(0.12)) * v_e))})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                    }
                }
                V v_nB = (v_tot - v_nS);
                v_label({v_env, (v_Pm[L"lead"_k] ? (L""_v + string(v_pad2({v_nS})) + L" : "_v + string(v_pad2({v_nB}))) : (L""_v + string(v_pad2({v_nB})) + L" : "_v + string(v_pad2({v_nS})))), v_xS, ((v_cy + (v_S * V(0.62))) + (v_ls * V(1.2))), record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, (v_ls * V(0.85))}})});
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzHook"_v, record({
        {L"name"_k, L"鉤組"_v},
        {L"en"_k, L"Hook Setting"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"ae"_k, L"vcols"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args48) mutable -> V {
            V v_n = args48[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(13)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args49) mutable -> V {
            V v_rng = args49[0];
            V v_cut = args49[1];
            V v_st = args49[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"kanji"_v, L"mid"_v, L"mid"_v})})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"key"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"fg"_v})})}, {L"ext"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V item51 = v_env;
            V v_W = item51[L"W"_k];
            V v_H = item51[L"H"_k];
            V v_sc = item51[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_arr = v_slotsOf({v_cut[L"text"_k]});
            V v_n = v_arr[L"length"_k];
            if(V(v_n < V(2))){
                return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_arr.invoke(L"join"_k, {L""_v})}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_M * V(0.3))}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}})});
            }
            if(v_isLatinT({v_cut[L"text"_k]})){
                V v_ws = v_unitsOf({v_cut});
                V v_tr = V(0.04);
                V v_flip = V(!V(!v_Pm[L"flip"_k]));
                V v_port = V(v_W < v_H);
                V v_parts = v_groupFr({v_ws, list({(V(V(v_W >= v_H) != v_flip) ? V(0.62) : V(0.4)), V(1)})});
                if(V(v_parts[L"length"_k] < V(2))){
                    V v_t = ([&](V t)->V{return bool(t) ? t : L""_v;})(v_parts[V(0)]);
                    return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_t}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * V(0.5)), record({{L"track"_k, v_tr}})}), (v_M * V(0.24))})}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}})});
                }
                V v_hT = (v_flip ? v_parts[V(1)] : v_parts[V(0)]);
                V v_vT = (v_flip ? v_parts[V(0)] : v_parts[V(1)]);
                V v_wH = root[L"measure"_k]({record({{L"text"_k, v_hT}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}})})[L"w"_k];
                V v_wV = root[L"measure"_k]({record({{L"text"_k, v_vT}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}})})[L"w"_k];
                V v_g = V(34);
                V v_totW = ((v_wH + v_g) + V(100));
                V v_totH = maximum({V(100), v_wV});
                V v_size = minimum({(((v_W * V(0.84)) / v_totW) * V(100)), (((v_H * V(0.82)) / v_totH) * V(100)), (v_M * V(0.2))});
                V v_k = (v_size / V(100));
                V v_left = ((v_W / V(2)) - ((v_totW * v_k) / V(2)));
                V v_top = ((v_H / V(2)) - ((v_totH * v_k) / V(2)));
                V v_vx = (v_flip ? (v_left + (v_size / V(2))) : ((v_left + (v_totW * v_k)) - (v_size / V(2))));
                V v_vy = (v_top + ((v_wV * v_k) / V(2)));
                V v_hy = (v_flip ? ((v_top + (v_wV * v_k)) - (v_size / V(2))) : (v_top + (v_size / V(2))));
                V v_hx = (v_flip ? ((v_left + v_size) + (v_g * v_k)) : v_left);
                V v_out = v_outK({v_env});
                V v_lw = v_hair({v_env});
                V v_e = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.12)) / V(0.7))})}) * v_out);
                V v_cx = (v_flip ? v_vx : v_vx);
                V v_cy = v_hy;
                if(([&](V t)->V{return bool(t) ? v_Pm[L"ext"_k] : t;})(V(v_e > V(0)))){
                    if(V(!v_flip)){
                        v_env.invoke(L"line"_k, {list({list({(v_vx + (v_size * V(0.6))), v_cy}), list({v_lerp({(v_vx + (v_size * V(0.6))), (v_W * V(0.96)), v_e}), v_cy})}), v_sc[L"sub"_k], v_lw, V(0.32), V(false)});
                        v_env.invoke(L"line"_k, {list({list({(v_vx - (v_size * V(0.62))), (v_top - (v_size * V(0.1)))}), list({(v_vx - (v_size * V(0.62))), ((v_top - (v_size * V(0.1))) + (((v_wV * v_k) + (v_size * V(0.2))) * v_e))})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                    }else{
                        v_env.invoke(L"line"_k, {list({list({v_vx, ((v_top + (v_wV * v_k)) + (v_size * V(0.15)))}), list({v_vx, v_lerp({((v_top + (v_wV * v_k)) + (v_size * V(0.15))), (v_H * V(0.96)), v_e})})}), v_sc[L"sub"_k], v_lw, V(0.32), V(false)});
                        v_env.invoke(L"line"_k, {list({list({v_hx, (v_hy - (v_size * V(0.66)))}), list({(v_hx + ((v_wH * v_k) * v_e)), (v_hy - (v_size * V(0.66)))})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                    }
                }
                if(V(v_e > V(0))){
                    v_label({v_env, L"90°"_v, (v_flip ? (v_vx + (v_size * V(0.7))) : (v_vx - (v_size * V(0.75)))), (v_flip ? (v_top + (v_labelSize({v_env}) * V(0.6))) : ((v_top + (v_wV * v_k)) - (v_labelSize({v_env}) * V(0.3)))), record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, (v_labelSize({v_env}) * V(0.85))}, {L"align"_k, (v_flip ? L"left"_v : L"right"_v)}})});
                }
                V v_kc = (V(v_Pm[L"key"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k]);
                V v_bH = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_hT}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"align"_k, L"left"_v}, {L"x"_k, v_hx}, {L"y"_k, v_hy}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_flip ? V(3) : V(0))}})});
                root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_vT}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"x"_k, v_vx}, {L"y"_k, v_vy}, {L"rot"_k, V(90)}, {L"color"_k, (v_flip ? v_sc[L"fg"_k] : v_kc)}, {L"mi"_k, (v_flip ? V(0) : V(3))}})});
                return v_UB({v_bH, record({{L"x0"_k, (v_vx - (v_size / V(2)))}, {L"x1"_k, (v_vx + (v_size / V(2)))}, {L"y0"_k, v_top}, {L"y1"_k, (v_top + (v_wV * v_k))}, {L"cx"_k, v_vx}, {L"cy"_k, v_vy}, {L"boxes"_k, list({})}})});
            }
            V v_ki = v_keyIndex({v_arr, v_Pm[L"mode"_k]});
            V v_want = v_clamp({round(((v_n - V(1)) * (V(v_W >= v_H) ? (v_Pm[L"flip"_k] ? V(0.3) : V(0.62)) : (v_Pm[L"flip"_k] ? V(0.6) : V(0.34))))), V(1), maximum({V(1), (v_n - V(2))})});
            if(([&](V t)->V{return bool(t) ? t : V(V(std::abs(((v_ki - v_want)).number())) > maximum({V(1), (v_n * V(0.25))}));})(([&](V t)->V{return bool(t) ? t : V(v_ki > (v_n - V(2)));})(V(v_ki < V(1))))){
                (v_ki = (-V(1)));
                for(V v_d = V(0); ([&](V t)->V{return bool(t) ? V(v_ki < V(0)) : t;})(V(v_d < v_n)); (v_d++)){
                    verifyBudget();
                    V sourceentry52 = list({(v_want + v_d), (v_want - v_d)});
                    for(V entry52 : sourceentry52.each()){
                        verifyBudget();
                        V v_c = entry52;
                        if(([&](V t)->V{return bool(t) ? v_okKey({v_arr[v_c]}) : t;})(([&](V t)->V{return bool(t) ? V(v_c <= (v_n - V(2))) : t;})(([&](V t)->V{return bool(t) ? V(v_c >= V(1)) : t;})(V(v_ki < V(0)))))){
                            (v_ki = v_c);
                        }
                    }
                }
                if(V(v_ki < V(0))){
                    (v_ki = minimum({(v_n - V(1)), maximum({V(1), v_want})}));
                }
            }
            V v_tr = V(0.06);
            V v_A = v_arr.invoke(L"slice"_k, {V(0), v_ki}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k);
            V v_K = v_arr[v_ki];
            V v_B = v_arr.invoke(L"slice"_k, {(v_ki + V(1))}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k);
            V v_vA = v_A.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L"　"_v});
            V v_vB = v_B.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L"　"_v});
            V v_wOf = formula([=](Arguments args53) mutable -> V {
                V v_s = args53[0];
                return (v_s ? root[L"measure"_k]({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}})})[L"w"_k] : V(0));
            });
            V v_hOf = formula([=](Arguments args54) mutable -> V {
                V v_s = args54[0];
                return (v_s ? root[L"measure"_k]({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}, {L"vertical"_k, V(true)}})})[L"h"_k] : V(0));
            });
            V v_kw = maximum({V(60), v_wOf({v_K})});
            V v_g = ((V(100) * v_tr) + V(6));
            V v_flip = V(!V(!v_Pm[L"flip"_k]));
            V v_armW = (v_flip ? v_wOf({v_B}) : v_wOf({v_A}));
            V v_armH = (v_flip ? v_hOf({v_vA}) : v_hOf({v_vB}));
            V v_totW = (v_kw + (v_armW ? (v_armW + v_g) : V(0)));
            V v_totH = (V(100) + (v_armH ? (v_armH + v_g) : V(0)));
            V v_size = minimum({(((v_W * V(0.84)) / v_totW) * V(100)), (((v_H * V(0.84)) / v_totH) * V(100)), (v_M * V(0.22))});
            V v_k = (v_size / V(100));
            V v_left = ((v_W / V(2)) - ((v_totW * v_k) / V(2)));
            V v_top = ((v_H / V(2)) - ((v_totH * v_k) / V(2)));
            V v_kx = (v_flip ? (v_left + ((v_kw * v_k) / V(2))) : ((v_left + (v_totW * v_k)) - ((v_kw * v_k) / V(2))));
            V v_ky = (v_flip ? ((v_top + (v_totH * v_k)) - (v_size / V(2))) : (v_top + (v_size / V(2))));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_base = record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_e = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.12)) / V(0.7))})}) * v_out);
            V v_hb = (v_size * V(0.58));
            if(V(v_e > V(0))){
                if(v_Pm[L"ext"_k]){
                    if(V(!v_flip)){
                        v_env.invoke(L"line"_k, {list({list({(v_kx + v_hb), v_ky}), list({v_lerp({(v_kx + v_hb), (v_W * V(0.96)), v_e}), v_ky})}), v_sc[L"sub"_k], v_lw, V(0.32), V(false)});
                        v_env.invoke(L"line"_k, {list({list({v_kx, (v_ky - v_hb)}), list({v_kx, v_lerp({(v_ky - v_hb), (v_H * V(0.04)), v_e})})}), v_sc[L"sub"_k], v_lw, V(0.32), V(false)});
                    }else{
                        v_env.invoke(L"line"_k, {list({list({(v_kx - v_hb), v_ky}), list({v_lerp({(v_kx - v_hb), (v_W * V(0.04)), v_e}), v_ky})}), v_sc[L"sub"_k], v_lw, V(0.32), V(false)});
                        v_env.invoke(L"line"_k, {list({list({v_kx, (v_ky + v_hb)}), list({v_kx, v_lerp({(v_ky + v_hb), (v_H * V(0.96)), v_e})})}), v_sc[L"sub"_k], v_lw, V(0.32), V(false)});
                    }
                }
                v_env.invoke(L"polyPartial"_k, {v_rectPts({(v_kx - v_hb), (v_ky - v_hb), (v_kx + v_hb), (v_ky + v_hb)}), v_e, v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                v_label({v_env, (L""_v + string(v_pad2({(v_ki + V(1))})) + L" ⁄ 90°"_v), (v_flip ? (v_kx - v_hb) : (v_kx + v_hb)), (v_flip ? ((v_ky + v_hb) + v_labelSize({v_env})) : ((v_ky - v_hb) - v_labelSize({v_env}))), record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, (v_labelSize({v_env}) * V(0.85))}, {L"align"_k, (v_flip ? L"left"_v : L"right"_v)}})});
            }
            V v_bb = V(nullptr);
            if(V(!v_flip)){
                if(v_A){
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_A}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_kx - ((v_kw * v_k) / V(2))) - (v_g * v_k))}, {L"y"_k, v_ky}, {L"mi"_k, V(0)}})})})}));
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_K}, {L"x"_k, v_kx}, {L"y"_k, v_ky}, {L"color"_k, (V(v_Pm[L"key"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, V(2)}})})})}));
                if(v_vB){
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_vB}, {L"vertical"_k, V(true)}, {L"x"_k, v_kx}, {L"y"_k, (((v_ky + (v_size / V(2))) + (v_g * v_k)) + ((v_armH * v_k) / V(2)))}, {L"mi"_k, V(4)}})})})}));
                }
            }else{
                if(v_vA){
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_vA}, {L"vertical"_k, V(true)}, {L"x"_k, v_kx}, {L"y"_k, (v_top + ((v_armH * v_k) / V(2)))}, {L"mi"_k, V(0)}})})})}));
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_K}, {L"x"_k, v_kx}, {L"y"_k, v_ky}, {L"color"_k, (V(v_Pm[L"key"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, V(2)}})})})}));
                if(v_B){
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_B}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_kx + ((v_kw * v_k) / V(2))) + (v_g * v_k))}, {L"y"_k, v_ky}, {L"mi"_k, V(4)}})})})}));
                }
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzDetail"_v, record({
        {L"name"_k, L"部分拡大"_v},
        {L"en"_k, L"Detail Crop"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"huge"_v},
        {L"w"_k, V(1.1)},
        {L"emph"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args55) mutable -> V {
            V v_n = args55[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args56) mutable -> V {
            V v_rng = args56[0];
            V v_cut = args56[1];
            V v_st = args56[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fm"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"a"_v, L"b"_v})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"solid"_v, L"solid"_v, L"accent"_v, L"outline"_v})})}, {L"drift"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args57) mutable -> V {
            V v_env = args57[0];
            V item58 = v_env;
            V v_W = item58[L"W"_k];
            V v_H = item58[L"H"_k];
            V v_sc = item58[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_arr = flatten({v_clean({v_txt})});
            V v_K = ([&](V t)->V{return bool(t) ? t : L"・"_v;})(v_arr[v_keyIndex({v_arr, L"kanji"_v})]);
            V v_a = V(v_Pm[L"side"_k] == L"a"_v);
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.8))})});
            V v_og = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_u = (v_clamp({(v_lt / maximum({V(0.5), v_cut[L"dur"_k]}))}) * ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]));
            V v_G;
            V v_gx;
            V v_gy;
            V v_it;
            V v_o = record({{L"lead"_k, V(1.24)}, {L"track"_k, V(0.04)}});
            if(V(!v_port)){
                (v_G = minimum({(v_H * V(1.3)), (v_W * V(0.72))}));
                (v_gx = (v_a ? ((v_W * V(0.47)) - (v_G / V(2))) : ((v_W * V(0.53)) + (v_G / V(2)))));
                (v_gy = ((v_H * V(0.5)) + (((v_Pm[L"drift"_k] * v_G) * V(0.02)) * (v_u - V(0.5)))));
                (v_gx += ((((v_a ? (-V(1)) : V(1)) * ((V(1) - v_e) + v_og)) * v_G) * V(0.14)));
                V v_mt = v_mainLines({v_txt, v_W, v_H, V(6), V(6)});
                V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"fm"_k], (v_W * V(0.38)), (v_H * V(0.56)), v_o}), (v_M * V(0.125))});
                (v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"fm"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_a ? (v_W * V(0.55)) : (v_W * V(0.07)))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
            }else{
                (v_G = minimum({(v_W * V(1.2)), (v_H * V(0.6))}));
                (v_gy = (v_a ? ((v_H * V(0.5)) - (v_G / V(2))) : ((v_H * V(0.5)) + (v_G / V(2)))));
                (v_gx = (((v_W * V(0.5)) + (((v_Pm[L"drift"_k] * v_G) * V(0.02)) * (v_u - V(0.5)))) - ((v_Pm[L"drift"_k] * v_W) * V(0.06))));
                (v_gy += ((((v_a ? (-V(1)) : V(1)) * ((V(1) - v_e) + v_og)) * v_G) * V(0.14)));
                V v_mt = v_mainLines({v_txt, v_W, v_H, V(6), V(6)});
                V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"fm"_k], (v_W * V(0.84)), (v_H * V(0.3)), v_o}), (v_W * V(0.15))});
                (v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"fm"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.08))}, {L"y"_k, (v_a ? (v_H * V(0.74)) : (v_H * V(0.26)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
            }
            V v_gi = record({{L"text"_k, v_K}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_G}, {L"x"_k, v_gx}, {L"y"_k, v_gy}, {L"ghost"_k, V(false)}, {L"alpha"_k, (v_clamp({(v_e * V(1.4))}) * (V(1) - v_og))}, {L"color"_k, (V(v_Pm[L"style"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}});
            if(V(v_Pm[L"style"_k] == L"outline"_v)){
                assign({v_gi, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(2), (v_G * V(0.009))})}, {L"strokeColor"_k, v_sc[L"fg"_k]}})});
            }
            v_env.invoke(L"draw"_k, {v_gi});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_m = root[L"measure"_k]({v_it});
            V v_la = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.3)) / V(0.35))})}) * v_outK({v_env}));
            V v_ls = v_labelSize({v_env});
            if(V(v_la > V(0))){
                V v_ty = ((v_it[L"y"_k] - (v_m[L"h"_k] / V(2))) - (v_ls * V(1.7)));
                v_label({v_env, (L"×"_v + string((v_G / v_it[L"size"_k]).invoke(L"toFixed"_k, {V(1)}))), v_it[L"x"_k], v_ty, record({{L"alpha"_k, v_la}, {L"color"_k, v_accentOn({v_sc})}})});
                V v_xa = (v_it[L"x"_k] + (v_ls * V(4.2)));
                v_env.invoke(L"line"_k, {list({list({v_xa, v_ty}), list({(v_xa + (maximum({(v_ls * V(2)), minimum({(v_m[L"w"_k] - (v_ls * V(4.2))), (v_W * V(0.3))})}) * v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.3)) / V(0.6))})}))), v_ty})}), v_sc[L"sub"_k], v_hair({v_env}), (V(0.7) * v_la), V(false)});
                v_label({v_env, (L"U+"_v + v_K.invoke(L"codePointAt"_k, {V(0)}).invoke(L"toString"_k, {V(16)}).invoke(L"toUpperCase"_k).invoke(L"padStart"_k, {V(4), L"0"_v})), v_it[L"x"_k], ((v_it[L"y"_k] + (v_m[L"h"_k] / V(2))) + (v_ls * V(1.5))), record({{L"alpha"_k, (v_la * V(0.8))}, {L"size"_k, (v_ls * V(0.85))}})});
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzAlignSpec"_v, record({
        {L"name"_k, L"揃え見本"_v},
        {L"en"_k, L"Alignment Specimen"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args59) mutable -> V {
            V v_n = args59[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(10)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args60) mutable -> V {
            V v_rng = args60[0];
            V v_cut = args60[1];
            V v_st = args60[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"row"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}, {L"other"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"dim"_v})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"render"_k, formula([=](Arguments args61) mutable -> V {
            V v_env = args61[0];
            V item62 = v_env;
            V v_W = item62[L"W"_k];
            V v_H = item62[L"H"_k];
            V v_sc = item62[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v});
            V v_Wb = (v_port ? (v_W * V(0.86)) : (v_W * V(0.72)));
            V v_leadK = V(1.75);
            V v_tr = V(0.03);
            V v_size = minimum({root[L"fitSize"_k]({v_txt, v_Pm[L"font"_k], (v_Wb * V(0.64)), V(1000000), record({{L"track"_k, v_tr}})}), (v_M * V(0.15)), ((v_H * V(0.62)) / (V(3) * v_leadK))});
            V v_x0 = ((v_W / V(2)) - (v_Wb / V(2)));
            V v_x1 = ((v_W / V(2)) + (v_Wb / V(2)));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.85));
            V v_names = list({L"FLUSH LEFT"_v, L"CENTERED"_v, L"FLUSH RIGHT"_v});
            V v_e0 = (v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.7))})}) * v_out);
            if(V(v_e0 > V(0))){
                V v_hh = (((v_size * v_leadK) + (v_size * V(0.95))) * v_e0);
                v_env.invoke(L"line"_k, {list({list({v_x0, ((v_H / V(2)) - v_hh)}), list({v_x0, ((v_H / V(2)) + v_hh)})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x1, ((v_H / V(2)) - v_hh)}), list({v_x1, ((v_H / V(2)) + v_hh)})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
            }
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                V v_y = ((v_H / V(2)) + (((v_i - V(1)) * v_size) * v_leadK));
                V v_e = (v_E[L"outExpo"_k]({v_clamp({(((v_lt - V(0.08)) - (v_i * V(0.1))) / V(0.6))})}) * v_out);
                V v_it = record({{L"text"_k, v_txt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"y"_k, v_y}, {L"align"_k, list({L"left"_v, L"center"_v, L"right"_v})[v_i]}, {L"x"_k, (V(v_i == V(0)) ? (v_x0 + (v_size * V(0.1))) : (V(v_i == V(1)) ? (v_W / V(2)) : (v_x1 - (v_size * V(0.1)))))}});
                if(V(v_i == v_Pm[L"row"_k])){
                    (v_bb = root[L"mainDraw"_k]({v_env, assign({v_it, record({{L"color"_k, (v_Pm[L"acc"_k] ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, V(0)}})})}));
                }else{
                    if(V(v_e > V(0))){
                        if(V(v_Pm[L"other"_k] == L"outline"_v)){
                            v_env.invoke(L"draw"_k, {assign({v_it, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.2), (v_size * V(0.012))})}, {L"strokeColor"_k, v_sc[L"sub"_k]}, {L"color"_k, v_sc[L"sub"_k]}, {L"dash"_k, v_clamp({(((v_lt - V(0.1)) - (v_i * V(0.1))) / V(0.7))})}, {L"alpha"_k, (V(0.85) * v_out)}, {L"ghost"_k, V(false)}})})});
                        }else{
                            v_env.invoke(L"draw"_k, {assign({v_it, record({{L"color"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.22)})}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})})});
                        }
                    }
                }
                if(V(v_e > V(0))){
                    V v_yb = (v_y + (v_size * V(0.64)));
                    V v_fromR = V(v_i == V(2));
                    v_env.invoke(L"line"_k, {list({list({(v_fromR ? v_x1 : v_x0), v_yb}), list({(v_fromR ? v_lerp({v_x1, v_x0, v_e}) : v_lerp({v_x0, v_x1, v_e})), v_yb})}), v_sc[L"sub"_k], v_lw, V(0.4), V(false)});
                    v_label({v_env, (L""_v + string(v_pad2({(v_i + V(1))})) + L" "_v + string(v_names[v_i])), (V(v_i == V(0)) ? (v_x1 - (v_ls * V(0.5))) : (v_x0 + (v_ls * V(0.5)))), (v_yb - (v_ls * V(0.95))), record({{L"alpha"_k, (v_e * (V(v_i == v_Pm[L"row"_k]) ? V(1) : V(0.7)))}, {L"size"_k, v_ls}, {L"align"_k, (V(v_i == V(0)) ? L"right"_v : L"left"_v)}, {L"color"_k, (V(v_i == v_Pm[L"row"_k]) ? v_accentOn({v_sc}) : v_sc[L"sub"_k])}})});
                }
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzTrackClose"_v, record({
        {L"name"_k, L"詰まる字間"_v},
        {L"en"_k, L"Closing Tracking"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args63) mutable -> V {
            V v_n = args63[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args64) mutable -> V {
            V v_rng = args64[0];
            V v_cut = args64[1];
            V v_st = args64[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"body"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"close"_v, L"close"_v, L"open"_v})})}, {L"ticks"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"jp"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V item66 = v_env;
            V v_W = item66[L"W"_k];
            V v_H = item66[L"H"_k];
            V v_sc = item66[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_lines = v_mainLines({v_txt, v_W, v_H, V(14), V(6)}).invoke(L"split"_k, {L"\n"_v});
            V v_L = v_lines[L"length"_k];
            V v_leadK = V(1.6);
            V v_size = minimum({(v_M * V(0.19)), ((v_H * V(0.68)) / (v_L * v_leadK))});
            V sourceentry67 = v_lines;
            for(V entry67 : sourceentry67.each()){
                verifyBudget();
                V v_l = entry67;
                (v_size = minimum({v_size, root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_W * V(0.66)), V(1000000), record({{L"track"_k, V(0.02)}})})}));
            }
            V v_T = v_clamp({(v_cut[L"dur"_k] * V(0.55)), V(0.5), V(1.6)});
            V v_q = v_E[L"inOutCubic"_k]({v_clamp({((v_lt - V(0.1)) / v_T)})});
            V v_u = (V(v_Pm[L"mode"_k] == L"open"_v) ? (V(1) - v_q) : v_q);
            V v_span = ((v_W * V(0.88)) - v_size);
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = v_labelSize({v_env});
            V v_bb = V(nullptr);
            V v_gi = V(0);
            V v_val = V(0);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args68) mutable -> V {
                V v_ln = args68[0];
                V v_li = args68[1];
                V v_y = (((v_H / V(2)) + (((v_li - ((v_L - V(1)) / V(2))) * v_size) * v_leadK)) - (V(v_L > V(1)) ? V(0) : (v_size * V(0.05))));
                V v_gl = flatten({root[L"layoutText"_k]({record({{L"text"_k, v_ln}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.02)}, {L"align"_k, L"center"_v}})})}).invoke(L"filter"_k, {formula([&](Arguments args69) mutable -> V {
                    V v_g = args69[0];
                    return V(!v_isSp({v_g[L"ch"_k]}));
                })});
                V v_m = v_gl[L"length"_k];
                if(V(!v_m)){
                    return V{};
                }
                V v_xs = v_gl.invoke(L"map"_k, {formula([&](Arguments args70) mutable -> V {
                    V v_g = args70[0];
                    V v_j = args70[1];
                    return ((v_W / V(2)) + v_lerp({(V(v_m > V(1)) ? (((v_j / (v_m - V(1))) - V(0.5)) * v_span) : V(0)), v_g[L"x"_k], v_u}));
                })});
                v_gl.invoke(L"forEach"_k, {formula([&](Arguments args71) mutable -> V {
                    V v_g = args71[0];
                    V v_j = args71[1];
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_xs[v_j]}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_gi++)}})})}));
                    return {};
                })});
                V v_e = (v_E[L"outExpo"_k]({v_clamp({(((v_lt - V(0.05)) - (v_li * V(0.08))) / V(0.6))})}) * v_out);
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_xa = (v_xs[V(0)] - (v_size * V(0.5)));
                V v_xb = (v_xs[(v_m - V(1))] + (v_size * V(0.5)));
                V v_yb = (v_y + (v_size * V(0.68)));
                V v_c = (v_size * V(0.09));
                v_env.invoke(L"line"_k, {list({list({v_lerp({((v_xa + v_xb) / V(2)), v_xa, v_e}), v_yb}), list({v_lerp({((v_xa + v_xb) / V(2)), v_xb, v_e}), v_yb})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                if(v_Pm[L"ticks"_k]){
                    v_xs.invoke(L"forEach"_k, {formula([&](Arguments args72) mutable -> V {
                        V v_x = args72[0];
                        return v_env.invoke(L"line"_k, {list({list({v_x, v_yb}), list({v_x, (v_yb + (v_c * v_e))})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                    })});
                }
                V v_d = (V(v_Pm[L"mode"_k] == L"open"_v) ? (-V(1)) : V(1));
                V v_xl = (v_xa - (v_size * V(0.28)));
                V v_xr = (v_xb + (v_size * V(0.28)));
                V v_ac = v_accentOn({v_sc});
                if(V(v_xl > (v_W * V(0.03)))){
                    v_env.invoke(L"line"_k, {list({list({(v_xl - (v_c * v_d)), (v_y - v_c)}), list({v_xl, v_y}), list({(v_xl - (v_c * v_d)), (v_y + v_c)})}), v_ac, (v_lw * V(1.4)), v_e, V(false)});
                }
                if(V(v_xr < (v_W * V(0.97)))){
                    v_env.invoke(L"line"_k, {list({list({(v_xr + (v_c * v_d)), (v_y - v_c)}), list({v_xr, v_y}), list({(v_xr + (v_c * v_d)), (v_y + v_c)})}), v_ac, (v_lw * V(1.4)), v_e, V(false)});
                }
                if(([&](V t)->V{return bool(t) ? V(v_m > V(1)) : t;})(V(v_li == V(0)))){
                    (v_val = round((((((v_xs[(v_m - V(1))] - v_xs[V(0)]) - (v_gl[(v_m - V(1))][L"x"_k] - v_gl[V(0)][L"x"_k])) / (v_m - V(1))) / v_size) * V(1000))));
                }
                return {};
            })});
            V v_la = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.1)) / V(0.3))})}) * v_out);
            if(V(v_la > V(0))){
                V v_y = ((((v_H / V(2)) + ((((v_L - V(1)) / V(2)) * v_size) * v_leadK)) + (v_size * V(0.68))) + (v_ls * V(1.7)));
                V v_latin = ([&](V t)->V{return bool(t) ? t : V(!v_Pm[L"jp"_k]);})(v_isLatinT({v_txt}));
                v_label({v_env, (L""_v + string((v_latin ? L"TRACKING"_v : L"字送り"_v)) + L"  +"_v + string(string(maximum({V(0), v_val})).invoke(L"padStart"_k, {V(3), L"0"_v}))), (v_W / V(2)), v_y, record({{L"alpha"_k, v_la}, {L"align"_k, L"center"_v}, {L"font"_k, (v_latin ? v_monoF({v_env}) : v_bodyF({v_env}))}, {L"size"_k, (v_ls * V(0.9))}})});
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzAxis"_v, record({
        {L"name"_k, L"軸組"_v},
        {L"en"_k, L"Axis Setting"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"mixed"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args73) mutable -> V {
            V v_n = args73[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args74) mutable -> V {
            V v_rng = args74[0];
            V v_cut = args74[1];
            V v_st = args74[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"first"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"axis"_k, v_rng.invoke(L"pick"_k, {list({L"sub"_v, L"sub"_v, L"accent"_v})})}, {L"idx"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}});
        })},
        {L"render"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V item76 = v_env;
            V v_W = item76[L"W"_k];
            V v_H = item76[L"H"_k];
            V v_sc = item76[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_Lw = (V(v_W < v_H) ? (V(v_n <= V(3)) ? V(2) : (V(v_n <= V(7)) ? V(3) : (V(v_n <= V(11)) ? V(4) : V(5)))) : (V(v_n <= V(4)) ? V(2) : (V(v_n <= V(9)) ? V(3) : V(4))));
            V v_units = v_unitsOf({v_cut, v_Lw});
            V v_L = minimum({v_Lw, v_units[L"length"_k]});
            V v_lines = v_groupFr({v_units, v_evenFr({v_L})});
            (v_L = v_lines[L"length"_k]);
            V v_leadK = V(1.3);
            V v_tr = V(0.03);
            V v_gap = V(20);
            V v_onLeft = formula([=](Arguments args77) mutable -> V {
                V v_i = args77[0];
                return V(V((v_i % V(2)) == V(0)) == V(!V(!v_Pm[L"first"_k])));
            });
            V v_ws = v_lines.invoke(L"map"_k, {formula([&](Arguments args78) mutable -> V {
                V v_l = args78[0];
                return root[L"measure"_k]({record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}})})[L"w"_k];
            })});
            V v_mL = V(0);
            V v_mR = V(0);
            v_ws.invoke(L"forEach"_k, {formula([&](Arguments args79) mutable -> V {
                V v_w = args79[0];
                V v_i = args79[1];
                if(v_onLeft({v_i})){
                    (v_mL = maximum({v_mL, v_w}));
                }else{
                    (v_mR = maximum({v_mR, v_w}));
                }
                return {};
            })});
            V v_size = minimum({(((v_W * V(0.86)) / ((v_mL + v_mR) + (v_gap * V(2)))) * V(100)), ((v_H * V(0.8)) / (v_L * v_leadK)), (v_M * V(0.2))});
            V v_k = (v_size / V(100));
            V v_ax = ((v_W / V(2)) + (((v_mL - v_mR) * v_k) / V(2)));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.85));
            V v_e = (v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.7))})}) * v_out);
            V v_hh = ((((v_L * v_size) * v_leadK) / V(2)) + (v_size * V(0.35)));
            V v_aCol = (V(v_Pm[L"axis"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"sub"_k]);
            if(V(v_e > V(0))){
                v_env.invoke(L"line"_k, {list({list({v_ax, ((v_H / V(2)) - (v_hh * v_e))}), list({v_ax, ((v_H / V(2)) + (v_hh * v_e))})}), v_aCol, (V(v_Pm[L"axis"_k] == L"accent"_v) ? (v_lw * V(1.6)) : v_lw), V(0.85), V(false)});
            }
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args80) mutable -> V {
                V v_l = args80[0];
                V v_i = args80[1];
                V v_y = ((v_H / V(2)) + (((v_i - ((v_L - V(1)) / V(2))) * v_size) * v_leadK));
                V v_left = v_onLeft({v_i});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"align"_k, (v_left ? L"right"_v : L"left"_v)}, {L"x"_k, (v_ax + (((v_left ? (-V(1)) : V(1)) * v_gap) * v_k))}, {L"y"_k, v_y}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_i == (v_Pm[L"acc"_k] % v_L)) : t;})(V(v_L > V(2))) ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, (v_i * V(3))}})})}));
                V v_a = (v_E[L"outCubic"_k]({v_clamp({(((v_lt - V(0.15)) - (v_i * V(0.08))) / V(0.3))})}) * v_out);
                if(V(v_a > V(0))){
                    V v_d = (v_left ? V(1) : (-V(1)));
                    v_env.invoke(L"line"_k, {list({list({v_ax, v_y}), list({(v_ax - (((v_d * v_size) * V(0.12)) * v_a)), v_y})}), v_aCol, v_lw, V(0.85), V(false)});
                    if(v_Pm[L"idx"_k]){
                        v_label({v_env, v_pad2({(v_i + V(1))}), (v_ax + (((v_d * v_gap) * v_k) * V(0.8))), v_y, record({{L"alpha"_k, (v_a * V(0.85))}, {L"size"_k, v_ls}, {L"align"_k, (v_left ? L"left"_v : L"right"_v)}})});
                    }
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    v_regL({L"tzSlash"_v, record({
        {L"name"_k, L"斜線区切り"_v},
        {L"en"_k, L"Slash Divide"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"diag"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args81) mutable -> V {
            V v_n = args81[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args82) mutable -> V {
            V v_rng = args82[0];
            V v_cut = args82[1];
            V v_st = args82[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"step"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"tall"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"num"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args83) mutable -> V {
            V v_env = args83[0];
            V item84 = v_env;
            V v_W = item84[L"W"_k];
            V v_H = item84[L"H"_k];
            V v_sc = item84[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_Gw = (V(v_n <= V(4)) ? V(2) : (V(v_n <= V(10)) ? V(3) : V(4)));
            V v_units = v_unitsOf({v_cut, v_Gw});
            V v_G = minimum({v_Gw, v_units[L"length"_k]});
            V v_gs = v_groupFr({v_units, v_evenFr({v_G})});
            (v_G = v_gs[L"length"_k]);
            V v_tr = V(0.03);
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.85));
            V v_ac = v_accentOn({v_sc});
            V v_ws = v_gs.invoke(L"map"_k, {formula([&](Arguments args85) mutable -> V {
                V v_g = args85[0];
                return root[L"measure"_k]({record({{L"text"_k, v_g}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}})})[L"w"_k];
            })});
            V v_bb = V(nullptr);
            if(V(!v_port)){
                V v_gap = (v_Pm[L"step"_k] ? V(90) : V(64));
                V v_stepK = (v_Pm[L"step"_k] ? V(0.5) : V(0));
                V v_sum = (v_ws.invoke(L"reduce"_k, {formula([&](Arguments args86) mutable -> V {
                    V v_a = args86[0];
                    V v_b = args86[1];
                    return (v_a + v_b);
                }), V(0)}) + ((v_G - V(1)) * v_gap));
                V v_size = minimum({(((v_W * V(0.86)) / v_sum) * V(100)), ((v_H * V(0.72)) / (V(1) + ((v_G - V(1)) * v_stepK))), (v_M * V(0.24))});
                V v_k = (v_size / V(100));
                V v_Hs = (v_Pm[L"tall"_k] ? (v_H * V(0.84)) : (v_size * (V(2) + ((v_G - V(1)) * v_stepK))));
                V v_tan = V(std::tan(((V(16) * root[L"DEG"_k])).number()));
                V v_x = ((v_W / V(2)) - ((v_sum * v_k) / V(2)));
                v_gs.invoke(L"forEach"_k, {formula([&](Arguments args87) mutable -> V {
                    V v_g = args87[0];
                    V v_i = args87[1];
                    V v_y = ((v_H / V(2)) + (((v_i - ((v_G - V(1)) / V(2))) * v_size) * v_stepK));
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_g}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"align"_k, L"left"_v}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(3))}})})}));
                    (v_x += (v_ws[v_i] * v_k));
                    if(V(v_i < (v_G - V(1)))){
                        V v_xs = (v_x + ((v_gap * v_k) / V(2)));
                        V v_ym = ((v_H / V(2)) + ((((v_i + V(0.5)) - ((v_G - V(1)) / V(2))) * v_size) * v_stepK));
                        V v_e = (v_E[L"outExpo"_k]({v_clamp({(((v_lt - V(0.1)) - (v_i * V(0.1))) / V(0.6))})}) * v_out);
                        if(V(v_e > V(0))){
                            V v_hh = ((v_Hs / V(2)) * v_e);
                            V v_isA = V(v_i == (v_Pm[L"acc"_k] % maximum({V(1), (v_G - V(1))})));
                            v_env.invoke(L"line"_k, {list({list({(v_xs + (v_hh * v_tan)), (v_ym - v_hh)}), list({(v_xs - (v_hh * v_tan)), (v_ym + v_hh)})}), (v_isA ? v_ac : v_sc[L"sub"_k]), (v_isA ? (v_lw * V(1.6)) : v_lw), V(0.9), V(false)});
                            if(v_Pm[L"num"_k]){
                                v_label({v_env, v_pad2({(v_i + V(1))}), ((v_xs + ((v_Hs / V(2)) * v_tan)) + (v_ls * V(0.7))), ((v_ym - (v_Hs / V(2))) + (v_ls * V(0.8))), record({{L"alpha"_k, (v_e * V(0.85))}, {L"size"_k, v_ls}})});
                            }
                        }
                        (v_x += (v_gap * v_k));
                    }
                    return {};
                })});
            }else{
                V v_pitchK = V(1.75);
                V v_size = minimum({((v_H * V(0.76)) / (v_G * v_pitchK)), (v_M * V(0.24))});
                v_ws.invoke(L"forEach"_k, {formula([&](Arguments args88) mutable -> V {
                    V v_w = args88[0];
                    (v_size = minimum({v_size, (((v_W * V(0.8)) / v_w) * V(100))}));
                    return {};
                })});
                V v_sl = ((v_W * V(0.44)) * V(std::tan(((V(5) * root[L"DEG"_k])).number())));
                v_gs.invoke(L"forEach"_k, {formula([&](Arguments args89) mutable -> V {
                    V v_g = args89[0];
                    V v_i = args89[1];
                    V v_y = ((v_H / V(2)) + (((v_i - ((v_G - V(1)) / V(2))) * v_size) * v_pitchK));
                    V v_al = (v_Pm[L"step"_k] ? ((v_i % V(2)) ? L"right"_v : L"left"_v) : L"center"_v);
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_g}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"align"_k, v_al}, {L"x"_k, (V(v_al == L"left"_v) ? (v_W * V(0.1)) : (V(v_al == L"right"_v) ? (v_W * V(0.9)) : (v_W / V(2))))}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(3))}})})}));
                    if(V(v_i < (v_G - V(1)))){
                        V v_ym = (v_y + ((v_size * v_pitchK) / V(2)));
                        V v_e = (v_E[L"outExpo"_k]({v_clamp({(((v_lt - V(0.1)) - (v_i * V(0.1))) / V(0.6))})}) * v_out);
                        if(V(v_e > V(0))){
                            V v_isA = V(v_i == (v_Pm[L"acc"_k] % maximum({V(1), (v_G - V(1))})));
                            V v_d = ((v_i % V(2)) ? (-V(1)) : V(1));
                            v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - ((v_W * V(0.44)) * v_e)), (v_ym + ((v_sl * v_e) * v_d))}), list({((v_W / V(2)) + ((v_W * V(0.44)) * v_e)), (v_ym - ((v_sl * v_e) * v_d))})}), (v_isA ? v_ac : v_sc[L"sub"_k]), (v_isA ? (v_lw * V(1.6)) : v_lw), V(0.9), V(false)});
                            if(v_Pm[L"num"_k]){
                                v_label({v_env, v_pad2({(v_i + V(1))}), (V(v_d > V(0)) ? (v_W * V(0.94)) : (v_W * V(0.06))), ((v_ym - v_sl) - (v_ls * V(0.9))), record({{L"alpha"_k, (v_e * V(0.85))}, {L"size"_k, v_ls}, {L"align"_k, (V(v_d > V(0)) ? L"right"_v : L"left"_v)}})});
                            }
                        }
                    }
                    return {};
                })});
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzHorizon"_v, record({
        {L"name"_k, L"沈む基線"_v},
        {L"en"_k, L"Sunk Baseline"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args90) mutable -> V {
            V v_n = args90[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(15)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args91) mutable -> V {
            V v_rng = args91[0];
            V v_cut = args91[1];
            V v_st = args91[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"sink"_v, L"sink"_v, L"hang"_v})})}, {L"crop"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.24)})}, {L"cap"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"line"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"sub"_v, L"fg"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args92) mutable -> V {
            V v_env = args92[0];
            V item93 = v_env;
            V v_W = item93[L"W"_k];
            V v_H = item93[L"H"_k];
            V v_sc = item93[L"sc"_k];
            V v_ctx = item93[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(8), V(5)});
            V v_L = v_mt.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_lead = V(1.5);
            V v_o = record({{L"lead"_k, v_lead}, {L"track"_k, V(0.03)}});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.64)), v_o}), (v_M * V(0.27))});
            V v_sink = V(v_Pm[L"mode"_k] != L"hang"_v);
            V v_c = (v_sink ? v_Pm[L"crop"_k] : (v_Pm[L"crop"_k] * V(0.7)));
            V v_u = (v_clamp({(v_lt / maximum({V(0.6), v_cut[L"dur"_k]}))}) * ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]));
            V v_dy = ((((v_sink ? V(1) : (-V(1))) * v_size) * V(0.03)) * v_u);
            V v_ys = list({});
            V v_hz = list({});
            for(V v_li = V(0); V(v_li < v_L); (v_li++)){
                verifyBudget();
                V v_yc = ((v_H / V(2)) + (((v_li - ((v_L - V(1)) / V(2))) * v_size) * v_lead));
                v_ys.invoke(L"push"_k, {v_yc});
                v_hz.invoke(L"push"_k, {(v_sink ? (v_yc + (v_size * (V(0.5) - v_c))) : (v_yc - (v_size * (V(0.5) - v_c))))});
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ys.invoke(L"forEach"_k, {formula([&](Arguments args94) mutable -> V {
                V v_yc = args94[0];
                V v_li = args94[1];
                V v_a = (v_yc - ((v_size * v_lead) / V(2)));
                V v_b = (v_yc + ((v_size * v_lead) / V(2)));
                if(v_sink){
                    V v_t = (v_li ? v_a : (-v_H));
                    v_ctx.invoke(L"rect"_k, {(-v_W), v_t, (v_W * V(3)), (v_hz[v_li] - v_t)});
                }else{
                    V v_bt = (V(v_li < (v_L - V(1))) ? v_b : (v_H * V(2)));
                    v_ctx.invoke(L"rect"_k, {(-v_W), v_hz[v_li], (v_W * V(3)), (v_bt - v_hz[v_li])});
                }
                return {};
            })});
            v_ctx.invoke(L"clip"_k);
            V v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_H / V(2)) + v_dy)}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            v_ctx.invoke(L"restore"_k);
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = v_labelSize({v_env});
            V v_col = (V(v_Pm[L"line"_k] == L"accent"_v) ? v_accentOn({v_sc}) : (V(v_Pm[L"line"_k] == L"fg"_v) ? v_sc[L"fg"_k] : v_sc[L"sub"_k]));
            v_hz.invoke(L"forEach"_k, {formula([&](Arguments args95) mutable -> V {
                V v_y = args95[0];
                V v_li = args95[1];
                V v_e = (v_E[L"outExpo"_k]({v_clamp({((v_lt - (v_li * V(0.08))) / V(0.7))})}) * v_out);
                if(V(v_e > V(0))){
                    v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - ((v_W * V(0.46)) * v_e)), v_y}), list({((v_W / V(2)) + ((v_W * V(0.46)) * v_e)), v_y})}), (([&](V t)->V{return bool(t) ? t : V(v_Pm[L"line"_k] != L"accent"_v);})(V(v_li == V(0))) ? v_col : v_sc[L"sub"_k]), maximum({V(1.2), (v_lw * V(1.3))}), V(0.9), V(false)});
                }
                return {};
            })});
            V v_la = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.3)) / V(0.35))})}) * v_out);
            if(V(v_la > V(0))){
                V v_mw = root[L"measure"_k]({v_it})[L"w"_k];
                V v_xa = maximum({(v_W * V(0.06)), ((v_W / V(2)) - (v_mw / V(2)))});
                V v_xb = minimum({(v_W * V(0.94)), ((v_W / V(2)) + (v_mw / V(2)))});
                V v_y = (v_sink ? (v_hz[(v_L - V(1))] + (v_ls * V(1.5))) : (v_hz[V(0)] - (v_ls * V(1.4))));
                V v_cap = v_txt.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v});
                if(v_Pm[L"cap"_k]){
                    v_label({v_env, v_cap, v_xa, v_y, record({{L"alpha"_k, v_la}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, minimum({(v_ls * V(1.05)), (((v_xb - v_xa) * V(0.7)) / maximum({V(1), flatten({v_cap})[L"length"_k]}))})}, {L"track"_k, V(0.2)}, {L"color"_k, v_sc[L"fg"_k]}})});
                }
                v_label({v_env, (L""_v + string((v_sink ? L"−"_v : L"+"_v)) + string(round((v_c * V(100)))) + L"%"_v), v_xb, v_y, record({{L"alpha"_k, (v_la * V(0.85))}, {L"size"_k, (v_ls * V(0.85))}, {L"align"_k, L"right"_v}})});
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzFunnel"_v, record({
        {L"name"_k, L"逆三角組"_v},
        {L"en"_k, L"Funnel Setting"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args96) mutable -> V {
            V v_n = args96[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args97) mutable -> V {
            V v_rng = args97[0];
            V v_cut = args97[1];
            V v_st = args97[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"body"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({L"down"_v, L"down"_v, L"up"_v})})}, {L"sides"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"sq"_v, L"sq"_v, L"none"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args98) mutable -> V {
            V v_env = args98[0];
            V item99 = v_env;
            V v_W = item99[L"W"_k];
            V v_H = item99[L"H"_k];
            V v_sc = item99[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_down = V(v_Pm[L"dir"_k] != L"up"_v);
            V v_L0 = (V(v_n <= V(5)) ? V(2) : (V(v_n <= V(11)) ? V(3) : V(4)));
            V v_frOf = formula([=](Arguments args100) mutable -> V {
                V v_L = args100[0];
                V v_w = from(record({{L"length"_k, v_L}}), formula([=](Arguments args101) mutable -> V {
                    V v__ = args101[0];
                    V v_i = args101[1];
                    return ((v_down ? (v_L - v_i) : (v_i + V(1))) + V(0.4));
                }));
                V v_s = v_w.invoke(L"reduce"_k, {formula([&](Arguments args102) mutable -> V {
                    V v_a = args102[0];
                    V v_b = args102[1];
                    return (v_a + v_b);
                }), V(0)});
                V v_acc = V(0);
                return v_w.invoke(L"map"_k, {formula([&](Arguments args103) mutable -> V {
                    V v_v = args103[0];
                    return ([&]()->V{V before34613=(v_acc += v_v);return before34613 / v_s;}());
                })});
            });
            V v_mono = formula([=](Arguments args104) mutable -> V {
                V v_ls = args104[0];
                return v_ls.invoke(L"every"_k, {formula([&](Arguments args105) mutable -> V {
                    V v_l = args105[0];
                    V v_i = args105[1];
                    return ([&](V t)->V{return bool(t) ? t : (v_down ? V(root[L"glyphCount"_k]({v_l}) <= root[L"glyphCount"_k]({v_ls[(v_i - V(1))]})) : V(root[L"glyphCount"_k]({v_l}) >= root[L"glyphCount"_k]({v_ls[(v_i - V(1))]})));})(V(!v_i));
                })});
            });
            V v_units = v_unitsOf({v_cut, v_L0});
            V v_lines = v_groupFr({v_units, v_frOf({minimum({v_L0, v_units[L"length"_k]})})});
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(!v_mono({v_lines}));})(V(v_lines[L"length"_k] < V(2))) : t;})(V(!v_isLatinT({v_txt})))){
                (v_units = v_charUnits({v_txt}));
                (v_lines = v_groupFr({v_units, v_frOf({minimum({v_L0, v_units[L"length"_k]})})}));
            }
            V v_L = v_lines[L"length"_k];
            V v_leadK = V(1.5);
            V v_tr = V(0.1);
            V v_size = minimum({((v_H * V(0.74)) / (v_L * v_leadK)), (v_M * V(0.2))});
            V sourceentry106 = v_lines;
            for(V entry106 : sourceentry106.each()){
                verifyBudget();
                V v_l = entry106;
                (v_size = minimum({v_size, root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_W * V(0.8)), V(1000000), record({{L"track"_k, v_tr}})})}));
            }
            V v_ws = v_lines.invoke(L"map"_k, {formula([&](Arguments args107) mutable -> V {
                V v_l = args107[0];
                return root[L"measure"_k]({record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}})})[L"w"_k];
            })});
            V v_yOf = formula([=](Arguments args108) mutable -> V {
                V v_i = args108[0];
                return ((v_H / V(2)) + (((v_i - ((v_L - V(1)) / V(2))) * v_size) * v_leadK));
            });
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args109) mutable -> V {
                V v_l = args109[0];
                V v_i = args109[1];
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_yOf({v_i})}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(3))}})})}));
                return {};
            })});
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.85));
            V v_e = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.12)) / V(0.8))})}) * v_out);
            if(V(v_e > V(0))){
                V v_y0 = (v_yOf({V(0)}) - (v_size * V(0.62)));
                V v_y1 = (v_yOf({(v_L - V(1))}) + (v_size * V(0.62)));
                V v_pad = (v_size * V(0.3));
                if(([&](V t)->V{return bool(t) ? V(v_L > V(1)) : t;})(v_Pm[L"sides"_k])){
                    V v_h0 = ((v_ws[V(0)] / V(2)) + v_pad);
                    V v_h1 = ((v_ws[(v_L - V(1))] / V(2)) + v_pad);
                    V v_extra = V(0);
                    for(V v_i = V(1); V(v_i < (v_L - V(1))); (v_i++)){
                        verifyBudget();
                        V v_t = ((v_yOf({v_i}) - v_y0) / (v_y1 - v_y0));
                        (v_extra = maximum({v_extra, (((v_ws[v_i] / V(2)) + v_pad) - v_lerp({v_h0, v_h1, v_t}))}));
                    }
                    (v_h0 += v_extra);
                    (v_h1 += v_extra);
                    V v_lim = (v_W * V(0.47));
                    (v_h0 = minimum({v_h0, v_lim}));
                    (v_h1 = minimum({v_h1, v_lim}));
                    V sourceentry110 = list({(-V(1)), V(1)});
                    for(V entry110 : sourceentry110.each()){
                        verifyBudget();
                        V v_d = entry110;
                        v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) + (v_d * v_h0)), v_y0}), list({((v_W / V(2)) + (v_d * v_lerp({v_h0, v_h1, v_e}))), v_lerp({v_y0, v_y1, v_e})})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                    }
                }
                V v_ym = (v_down ? (v_y1 + (v_size * V(0.16))) : (v_y0 - (v_size * V(0.16))));
                V v_q = maximum({V(4), (v_size * V(0.085))});
                if(V(v_Pm[L"mark"_k] == L"sq"_v)){
                    v_env.invoke(L"rect"_k, {((v_W / V(2)) - (v_q / V(2))), (v_ym - (v_q / V(2))), v_q, v_q, v_accentOn({v_sc}), v_e, V(false)});
                }
                v_label({v_env, v_lines.invoke(L"map"_k, {formula([&](Arguments args111) mutable -> V {
                    V v_l = args111[0];
                    return root[L"glyphCount"_k]({v_l});
                })}).invoke(L"join"_k, {L" · "_v}), (v_W / V(2)), (v_ym + ((v_down ? V(1) : (-V(1))) * (v_q + (v_ls * V(1.1))))), record({{L"alpha"_k, (v_e * V(0.85))}, {L"size"_k, v_ls}, {L"align"_k, L"center"_v}})});
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzZoomBox"_v, record({
        {L"name"_k, L"拡大図"_v},
        {L"en"_k, L"Enlarged Detail"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args112) mutable -> V {
            V v_n = args112[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args113) mutable -> V {
            V v_rng = args113[0];
            V v_cut = args113[1];
            V v_st = args113[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"big"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"fill"_v})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"kanji"_v, L"kanji"_v, L"mid"_v})})}, {L"cross"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V item115 = v_env;
            V v_W = item115[L"W"_k];
            V v_H = item115[L"H"_k];
            V v_sc = item115[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_o = record({{L"lead"_k, V(1.3)}, {L"track"_k, V(0.04)}});
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(7), V(6)});
            V v_it;
            V v_B;
            V v_bx;
            V v_by;
            if(V(!v_port)){
                V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.36)), (v_H * V(0.5)), v_o}), (v_M * V(0.115))});
                (v_B = minimum({(v_H * V(0.62)), (v_W * V(0.36))}));
                (v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_Pm[L"flip"_k] ? (v_W * V(0.56)) : (v_W * V(0.08)))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
                (v_bx = (v_Pm[L"flip"_k] ? ((v_W * V(0.08)) + (v_B / V(2))) : ((v_W * V(0.92)) - (v_B / V(2)))));
                (v_by = (v_H / V(2)));
            }else{
                V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.22)), v_o}), (v_W * V(0.135))});
                (v_B = minimum({(v_W * V(0.68)), (v_H * V(0.4))}));
                (v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.08))}, {L"y"_k, (v_Pm[L"flip"_k] ? (v_H * V(0.8)) : (v_H * V(0.2)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
                (v_bx = (v_W / V(2)));
                (v_by = (v_Pm[L"flip"_k] ? (v_H * V(0.38)) : (v_H * V(0.62))));
            }
            V v_gp = v_glyphPts({v_it});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            if(V(!v_gp[L"length"_k])){
                return v_bb;
            }
            V v_g = v_gp[minimum({(v_gp[L"length"_k] - V(1)), v_keyIndex({v_gp.invoke(L"map"_k, {formula([&](Arguments args116) mutable -> V {
                V v_p = args116[0];
                return v_p[L"ch"_k];
            })}), v_Pm[L"mode"_k]})})];
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.85));
            V v_ac = v_accentOn({v_sc});
            V v_hb = (v_it[L"size"_k] * V(0.57));
            V v_HB = (v_B / V(2));
            V v_e1 = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.2)) / V(0.45))})}) * v_out);
            V v_e2 = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.35)) / V(0.5))})}) * v_out);
            V v_e3 = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.5)) / V(0.6))})}) * v_out);
            if(V(v_e1 > V(0))){
                v_env.invoke(L"polyPartial"_k, {v_rectPts({(v_g[L"x"_k] - v_hb), (v_g[L"y"_k] - v_hb), (v_g[L"x"_k] + v_hb), (v_g[L"y"_k] + v_hb)}), v_e1, v_ac, maximum({V(1.2), (v_lw * V(1.3))}), V(1), V(false)});
            }
            if(V(v_e2 > V(0))){
                V v_horiz = V(V(std::abs(((v_bx - v_g[L"x"_k])).number())) > V(std::abs(((v_by - v_g[L"y"_k])).number())));
                V v_d = (v_horiz ? sign((v_bx - v_g[L"x"_k])) : sign((v_by - v_g[L"y"_k])));
                V v_pairs = (v_horiz ? list({list({list({(v_g[L"x"_k] + (v_d * v_hb)), (v_g[L"y"_k] - v_hb)}), list({(v_bx - (v_d * v_HB)), (v_by - v_HB)})}), list({list({(v_g[L"x"_k] + (v_d * v_hb)), (v_g[L"y"_k] + v_hb)}), list({(v_bx - (v_d * v_HB)), (v_by + v_HB)})})}) : list({list({list({(v_g[L"x"_k] - v_hb), (v_g[L"y"_k] + (v_d * v_hb))}), list({(v_bx - v_HB), (v_by - (v_d * v_HB))})}), list({list({(v_g[L"x"_k] + v_hb), (v_g[L"y"_k] + (v_d * v_hb))}), list({(v_bx + v_HB), (v_by - (v_d * v_HB))})})}));
                V sourceentry117 = v_pairs;
                for(V entry117 : sourceentry117.each()){
                    verifyBudget();
                    V item118 = entry117;
                    V v_a = item118[0u];
                    V v_b = item118[1u];
                    v_env.invoke(L"line"_k, {list({v_a, list({v_lerp({v_a[V(0)], v_b[V(0)], v_e2}), v_lerp({v_a[V(1)], v_b[V(1)], v_e2})})}), v_sc[L"sub"_k], v_lw, V(0.55), V(false)});
                }
            }
            if(V(v_e3 > V(0))){
                v_env.invoke(L"polyPartial"_k, {v_rectPts({(v_bx - v_HB), (v_by - v_HB), (v_bx + v_HB), (v_by + v_HB)}), v_e3, v_sc[L"sub"_k], v_lw, V(0.9), V(false)});
                if(v_Pm[L"cross"_k]){
                    v_dashLine({v_env, list({(v_bx - (v_HB * v_e3)), v_by}), list({(v_bx + (v_HB * v_e3)), v_by}), v_sc[L"sub"_k], v_lw, V(0.35), (v_B * V(0.012)), (v_B * V(0.012))});
                    v_dashLine({v_env, list({v_bx, (v_by - (v_HB * v_e3))}), list({v_bx, (v_by + (v_HB * v_e3))}), v_sc[L"sub"_k], v_lw, V(0.35), (v_B * V(0.012)), (v_B * V(0.012))});
                }
                V v_gi = record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_B * V(0.84))}, {L"x"_k, v_bx}, {L"y"_k, v_by}, {L"ghost"_k, V(false)}});
                if(V(v_Pm[L"big"_k] == L"outline"_v)){
                    assign({v_gi, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.5), (v_B * V(0.007))})}, {L"strokeColor"_k, v_sc[L"fg"_k]}, {L"color"_k, v_sc[L"fg"_k]}, {L"dash"_k, v_clamp({((v_lt - V(0.55)) / V(0.8))})}, {L"alpha"_k, v_out}})});
                }else{
                    assign({v_gi, record({{L"color"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.3)})}, {L"alpha"_k, v_e3}})});
                }
                v_env.invoke(L"draw"_k, {v_gi});
                v_label({v_env, (L"×"_v + string(((v_B * V(0.84)) / v_it[L"size"_k]).invoke(L"toFixed"_k, {V(1)}))), (v_bx - v_HB), ((v_by + v_HB) + (v_ls * V(1.2))), record({{L"alpha"_k, v_e3}, {L"size"_k, v_ls}, {L"color"_k, v_ac}})});
                v_label({v_env, (L"U+"_v + v_g[L"ch"_k].invoke(L"codePointAt"_k, {V(0)}).invoke(L"toString"_k, {V(16)}).invoke(L"toUpperCase"_k).invoke(L"padStart"_k, {V(4), L"0"_v})), (v_bx + v_HB), ((v_by + v_HB) + (v_ls * V(1.2))), record({{L"alpha"_k, (v_e3 * V(0.85))}, {L"size"_k, v_ls}, {L"align"_k, L"right"_v}})});
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzWideOne"_v, record({
        {L"name"_k, L"平体一字"_v},
        {L"en"_k, L"Stretched Glyph"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"ae"_k, L"condensed"_v},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args119) mutable -> V {
            V v_n = args119[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args120) mutable -> V {
            V v_rng = args120[0];
            V v_cut = args120[1];
            V v_st = args120[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"kanji"_v, L"mid"_v, L"last"_v})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"dim"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args121) mutable -> V {
            V v_env = args121[0];
            V item122 = v_env;
            V v_W = item122[L"W"_k];
            V v_H = item122[L"H"_k];
            V v_sc = item122[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v});
            V v_lines = (v_port ? v_mainLines({v_txt, v_W, v_H, V(99), V(5)}) : v_txt).invoke(L"split"_k, {L"\n"_v});
            V v_L = v_lines[L"length"_k];
            V v_flat = list({});
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args123) mutable -> V {
                V v_l = args123[0];
                V v_li = args123[1];
                return flatten({v_l}).invoke(L"forEach"_k, {formula([&](Arguments args124) mutable -> V {
                    V v_ch = args124[0];
                    V v_ci = args124[1];
                    if(V(!v_isSp({v_ch}))){
                        v_flat.invoke(L"push"_k, {record({{L"ch"_k, v_ch}, {L"li"_k, v_li}, {L"ci"_k, v_ci}})});
                    }
                    return {};
                })});
            })});
            if(V(!v_flat[L"length"_k])){
                return V(nullptr);
            }
            V v_fi = v_flat.invoke(L"findIndex"_k, {formula([&](Arguments args125) mutable -> V {
                V v_f = args125[0];
                V v_i = args125[1];
                return ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_f[L"ch"_k] == L"～"_v);})(([&](V t)->V{return bool(t) ? t : V(v_f[L"ch"_k] == L"〜"_v);})(V(v_f[L"ch"_k] == L"ー"_v))) : t;})(V(v_i > V(0)));
            })});
            if(([&](V t)->V{return bool(t) ? v_isLatinT({v_txt}) : t;})(V(v_fi < V(0)))){
                (v_fi = v_flat.invoke(L"findIndex"_k, {formula([&](Arguments args126) mutable -> V {
                    V v_f = args126[0];
                    V v_i = args126[1];
                    return ([&](V t)->V{return bool(t) ? L"oOaeuQ0"_v.invoke(L"includes"_k, {v_f[L"ch"_k]}) : t;})(V(v_i > V(0)));
                })}));
            }
            if(V(v_fi < V(0))){
                (v_fi = (V(v_Pm[L"mode"_k] == L"last"_v) ? formula([=](Arguments ) mutable -> V {
                    for(V v_i = (v_flat[L"length"_k] - V(1)); V(v_i >= V(0)); (v_i--)){
                        verifyBudget();
                        if(v_okKey({v_flat[v_i][L"ch"_k]})){
                            return v_i;
                        }
                    }
                    return V(0);
                })({}) : v_keyIndex({v_flat.invoke(L"map"_k, {formula([&](Arguments args128) mutable -> V {
                    V v_f = args128[0];
                    return v_f[L"ch"_k];
                })}), v_Pm[L"mode"_k]})));
            }
            V v_K = v_flat[v_fi];
            V v_tr = V(0.03);
            V v_Wb = (v_W * V(0.86));
            V v_leadK = V(1.32);
            V v_size = minimum(flatten({list({(v_M * V(0.2))}), list({((v_H * V(0.72)) / (v_L * v_leadK))}), v_lines.invoke(L"map"_k, {formula([&](Arguments args129) mutable -> V {
                V v_l = args129[0];
                return root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_Wb * V(0.7)), V(1000000), record({{L"track"_k, v_tr}})});
            })})}).items());
            V v_wOf = formula([=](Arguments args130) mutable -> V {
                V v_s = args130[0];
                return (v_s ? root[L"measure"_k]({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}})})[L"w"_k] : V(0));
            });
            V v_la = flatten({v_lines[v_K[L"li"_k]]});
            V v_before = v_la.invoke(L"slice"_k, {V(0), v_K[L"ci"_k]}).invoke(L"join"_k, {L""_v});
            V v_after = v_la.invoke(L"slice"_k, {(v_K[L"ci"_k] + V(1))}).invoke(L"join"_k, {L""_v});
            V v_bT = v_before.invoke(L"replace"_k, {regex(L"\\s+$", L""), L""_v});
            V v_aT = v_after.invoke(L"replace"_k, {regex(L"^\\s+", L""), L""_v});
            V v_sp = (v_size * V(0.3));
            V v_g = (v_size * v_tr);
            V v_wB = (v_wOf({v_bT}) + (v_bT ? (V(v_bT[L"length"_k] < v_before[L"length"_k]) ? v_sp : v_g) : V(0)));
            V v_wA = (v_wOf({v_aT}) + (v_aT ? (V(v_aT[L"length"_k] < v_after[L"length"_k]) ? v_sp : v_g) : V(0)));
            V v_kw = v_wOf({v_K[L"ch"_k]});
            V v_sxT = v_clamp({(((v_Wb - v_wB) - v_wA) / v_kw), V(1), V(4)});
            V v_e = v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.12)) / V(0.8))})});
            V v_sx = v_lerp({V(1), v_sxT, v_e});
            V v_blockW = ((v_wB + (v_kw * v_sxT)) + v_wA);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args131) mutable -> V {
                V v_l = args131[0];
                V v_li = args131[1];
                if(V(v_li != v_K[L"li"_k])){
                    (v_blockW = maximum({v_blockW, v_wOf({v_l})}));
                }
                return {};
            })});
            V v_xL = ((v_W / V(2)) - (v_blockW / V(2)));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.85));
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args132) mutable -> V {
                V v_l = args132[0];
                V v_li = args132[1];
                V v_y = ((v_H / V(2)) + (((v_li - ((v_L - V(1)) / V(2))) * v_size) * v_leadK));
                V v_base = record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"align"_k, L"left"_v}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}});
                if(V(v_li != v_K[L"li"_k])){
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_l}, {L"x"_k, v_xL}, {L"mi"_k, (v_li * V(4))}})})})}));
                    return V{};
                }
                if(v_bT){
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_bT}, {L"x"_k, v_xL}, {L"mi"_k, (v_li * V(4))}})})})}));
                }
                V v_kx = ((v_xL + v_wB) + ((v_kw * v_sx) / V(2)));
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_K[L"ch"_k]}, {L"align"_k, L"center"_v}, {L"x"_k, v_kx}, {L"sx"_k, v_sx}, {L"color"_k, (v_Pm[L"acc"_k] ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, ((v_li * V(4)) + V(1))}})})})}));
                if(v_aT){
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_aT}, {L"x"_k, (((v_xL + v_wB) + (v_kw * v_sx)) + (v_wA - v_wOf({v_aT})))}, {L"mi"_k, ((v_li * V(4)) + V(2))}})})})}));
                }
                V v_a = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.2)) / V(0.3))})}) * v_out);
                if(([&](V t)->V{return bool(t) ? V(v_a > V(0)) : t;})(v_Pm[L"dim"_k])){
                    V v_yd = (v_y + (v_size * V(0.64)));
                    V v_xa = (v_kx - ((v_kw * v_sx) / V(2)));
                    V v_xb = (v_kx + ((v_kw * v_sx) / V(2)));
                    V v_t = (v_size * V(0.07));
                    v_env.invoke(L"line"_k, {list({list({v_xa, v_yd}), list({v_xb, v_yd})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_a), V(false)});
                    v_env.invoke(L"line"_k, {list({list({v_xa, (v_yd - v_t)}), list({v_xa, (v_yd + v_t)})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_a), V(false)});
                    v_env.invoke(L"line"_k, {list({list({v_xb, (v_yd - v_t)}), list({v_xb, (v_yd + v_t)})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_a), V(false)});
                    V v_latin = v_isLatinT({v_txt});
                    if(([&](V t)->V{return bool(t) ? t : V((v_size * (v_leadK - V(1))) > (v_ls * V(2.4)));})(V(v_li == (v_L - V(1))))){
                        v_label({v_env, (L""_v + string((v_latin ? L"WIDTH"_v : L"平体"_v)) + L" "_v + string(round((v_sx * V(100)))) + L"%"_v), ((v_xa + v_xb) / V(2)), (v_yd + (v_ls * V(1.1))), record({{L"alpha"_k, v_a}, {L"size"_k, v_ls}, {L"align"_k, L"center"_v}, {L"font"_k, (v_latin ? v_monoF({v_env}) : v_bodyF({v_env}))}})});
                    }
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    v_regL({L"tzPointSym"_v, record({
        {L"name"_k, L"点対称"_v},
        {L"en"_k, L"Point Symmetry"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"emotional"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args133) mutable -> V {
            V v_n = args133[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args134) mutable -> V {
            V v_rng = args134[0];
            V v_cut = args134[1];
            V v_st = args134[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"top"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"al"_k, v_rng.invoke(L"pick"_k, {list({L"edge"_v, L"edge"_v, L"center"_v})})}, {L"copy"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"dim"_v})})}, {L"mark"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args135) mutable -> V {
            V v_env = args135[0];
            V item136 = v_env;
            V v_W = item136[L"W"_k];
            V v_H = item136[L"H"_k];
            V v_sc = item136[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(9), V(5)});
            V v_o = record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.03)}});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * V(0.33)), v_o}), (v_M * V(0.17))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_gapY = (v_size * V(0.34));
            V v_s = (v_Pm[L"top"_k] ? (-V(1)) : V(1));
            V v_cx = (V(v_Pm[L"al"_k] == L"edge"_v) ? (v_Pm[L"top"_k] ? ((v_W * V(0.08)) + (v_m[L"w"_k] / V(2))) : ((v_W * V(0.92)) - (v_m[L"w"_k] / V(2)))) : (v_W / V(2)));
            V v_cy = ((v_H / V(2)) + (v_s * (v_gapY + (v_m[L"h"_k] / V(2)))));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.85));
            V v_e = (v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.8))})}) * v_out);
            if(V(v_e > V(0))){
                v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - ((v_W * V(0.46)) * v_e)), (v_H / V(2))}), list({((v_W / V(2)) + ((v_W * V(0.46)) * v_e)), (v_H / V(2))})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                if(v_Pm[L"mark"_k]){
                    V v_r = maximum({V(4), (v_size * V(0.07))});
                    v_env.invoke(L"circle"_k, {(v_W / V(2)), (v_H / V(2)), (v_r * v_e), v_sc[L"bg"_k], v_accentOn({v_sc}), maximum({V(1.2), (v_lw * V(1.3))}), V(1), V(false)});
                    v_label({v_env, L"180°"_v, (v_Pm[L"top"_k] ? (v_W * V(0.94)) : (v_W * V(0.06))), ((v_H / V(2)) + ((v_s * v_ls) * V(1.1))), record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, v_ls}, {L"align"_k, (v_Pm[L"top"_k] ? L"right"_v : L"left"_v)}})});
                }
            }
            V v_a = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.15)) / V(0.5))})}) * v_out);
            if(V(v_a > V(0))){
                V v_ci = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W - v_cx)}, {L"y"_k, (v_H - v_cy)}, {L"rot"_k, V(180)}, {L"ghost"_k, V(false)}}), v_o});
                if(V(v_Pm[L"copy"_k] == L"outline"_v)){
                    assign({v_ci, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.2), (v_size * V(0.012))})}, {L"strokeColor"_k, v_sc[L"sub"_k]}, {L"color"_k, v_sc[L"sub"_k]}, {L"dash"_k, v_clamp({((v_lt - V(0.15)) / V(0.8))})}, {L"alpha"_k, (V(0.9) * v_out)}})});
                }else{
                    assign({v_ci, record({{L"color"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.24)})}, {L"alpha"_k, v_a}})});
                }
                v_env.invoke(L"draw"_k, {v_ci});
            }
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    v_regL({L"tzCanon"_v, record({
        {L"name"_k, L"割り出し"_v},
        {L"en"_k, L"Page Canon"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args137) mutable -> V {
            V v_n = args137[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args138) mutable -> V {
            V v_rng = args138[0];
            V v_cut = args138[1];
            V v_st = args138[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"body"_v})})})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"low"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"block"_k, v_rng.invoke(L"pick"_k, {list({L"sub"_v, L"sub"_v, L"accent"_v})})}, {L"ticks"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args139) mutable -> V {
            V v_env = args139[0];
            V item140 = v_env;
            V v_W = item140[L"W"_k];
            V v_H = item140[L"H"_k];
            V v_sc = item140[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_px = (v_W * V(0.045));
            V v_py = (v_H * V(0.055));
            V v_pw = (v_W - (v_px * V(2)));
            V v_ph = (v_H - (v_py * V(2)));
            V v_fx = formula([=](Arguments args141) mutable -> V {
                V v_v = args141[0];
                return (v_px + (v_pw * (v_Pm[L"flip"_k] ? (V(1) - v_v) : v_v)));
            });
            V v_fy = formula([=](Arguments args142) mutable -> V {
                V v_v = args142[0];
                return (v_py + (v_ph * v_v));
            });
            V v_tx0 = minimum({v_fx({(V(1) / V(9))}), v_fx({(V(7) / V(9))})});
            V v_tx1 = maximum({v_fx({(V(1) / V(9))}), v_fx({(V(7) / V(9))})});
            V v_ty0 = v_fy({(V(1) / V(9))});
            V v_ty1 = v_fy({(V(7) / V(9))});
            V v_Tw = (v_tx1 - v_tx0);
            V v_Th = (v_ty1 - v_ty0);
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(9), V(5)});
            V v_o = record({{L"lead"_k, V(1.26)}, {L"track"_k, V(0.03)}});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_Tw * V(0.9)), (v_Th * V(0.7)), v_o}), (v_M * V(0.165))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_ins = (minimum({v_Tw, v_Th}) * V(0.06));
            V v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_tx0 + v_ins)}, {L"y"_k, (v_Pm[L"low"_k] ? ((v_ty1 - v_ins) - (v_m[L"h"_k] / V(2))) : ((v_ty0 + v_ins) + (v_m[L"h"_k] / V(2))))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.8));
            V v_e1 = (v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.8))})}) * v_out);
            V v_e2 = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.15)) / V(0.6))})}) * v_out);
            V v_e3 = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.3)) / V(0.7))})}) * v_out);
            if(V(v_e1 > V(0))){
                v_env.invoke(L"polyPartial"_k, {v_rectPts({v_px, v_py, (v_px + v_pw), (v_py + v_ph)}), v_e1, v_sc[L"sub"_k], v_lw, V(0.5), V(false)});
            }
            if(V(v_e2 > V(0))){
                V v_seg = formula([=](Arguments args143) mutable -> V {
                    V v_a = args143[0];
                    V v_b = args143[1];
                    return v_env.invoke(L"line"_k, {list({list({v_fx({v_a[V(0)]}), v_fy({v_a[V(1)]})}), list({v_lerp({v_fx({v_a[V(0)]}), v_fx({v_b[V(0)]}), v_e2}), v_lerp({v_fy({v_a[V(1)]}), v_fy({v_b[V(1)]}), v_e2})})}), v_sc[L"sub"_k], v_lw, V(0.4), V(false)});
                });
                v_seg({list({V(0), V(0)}), list({(V(1) / V(9)), (V(1) / V(9))})});
                v_seg({list({V(1), V(1)}), list({(V(7) / V(9)), (V(7) / V(9))})});
                v_seg({list({V(1), V(0)}), list({(V(7) / V(9)), (V(2) / V(9))})});
                v_seg({list({V(0), V(1)}), list({(V(2) / V(9)), (V(7) / V(9))})});
                if(v_Pm[L"ticks"_k]){
                    V v_t = (v_M * V(0.012));
                    for(V v_i = V(1); V(v_i < V(9)); (v_i++)){
                        verifyBudget();
                        v_env.invoke(L"line"_k, {list({list({(v_px + ((v_pw * v_i) / V(9))), v_py}), list({(v_px + ((v_pw * v_i) / V(9))), (v_py + (v_t * v_e2))})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                        v_env.invoke(L"line"_k, {list({list({v_px, (v_py + ((v_ph * v_i) / V(9)))}), list({(v_px + (v_t * v_e2)), (v_py + ((v_ph * v_i) / V(9)))})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                    }
                }
            }
            if(V(v_e3 > V(0))){
                v_env.invoke(L"polyPartial"_k, {v_rectPts({v_tx0, v_ty0, v_tx1, v_ty1}), v_e3, (V(v_Pm[L"block"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"sub"_k]), v_lw, V(0.85), V(false)});
                v_label({v_env, L"1/9"_v, ((v_fx({V(0)}) + v_fx({(V(1) / V(9))})) / V(2)), (v_ty0 + v_ls), record({{L"alpha"_k, (v_e3 * V(0.85))}, {L"size"_k, v_ls}, {L"align"_k, L"center"_v}})});
                v_label({v_env, L"2/9"_v, ((v_fx({(V(7) / V(9))}) + v_fx({V(1)})) / V(2)), (v_ty1 - v_ls), record({{L"alpha"_k, (v_e3 * V(0.85))}, {L"size"_k, v_ls}, {L"align"_k, L"center"_v}})});
                v_label({v_env, (L"6/9 × 6/9   No."_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))}))), v_tx0, (v_ty1 + (v_ls * V(1.3))), record({{L"alpha"_k, (v_e3 * V(0.85))}, {L"size"_k, v_ls}})});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })});
    v_regL({L"tzMetric"_v, record({
        {L"name"_k, L"字面線"_v},
        {L"en"_k, L"Metric Lines"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args144) mutable -> V {
            V v_n = args144[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args145) mutable -> V {
            V v_rng = args145[0];
            V v_cut = args145[1];
            V v_st = args145[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"em"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"base"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"fg"_v})})}, {L"right"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"render"_k, formula([=](Arguments args146) mutable -> V {
            V v_env = args146[0];
            V item147 = v_env;
            V v_W = item147[L"W"_k];
            V v_H = item147[L"H"_k];
            V v_sc = item147[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(8), V(4)});
            V v_L = v_mt.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_lead = V(1.56);
            V v_o = record({{L"lead"_k, v_lead}, {L"track"_k, V(0.04)}});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.72)), (v_H * V(0.78)), v_o}), (v_M * V(0.26))});
            V v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, (v_Pm[L"right"_k] ? L"right"_v : L"left"_v)}, {L"x"_k, (v_Pm[L"right"_k] ? (v_W * V(0.86)) : (v_W * V(0.14)))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.75));
            V v_bc = (V(v_Pm[L"base"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k]);
            V v_xa = (v_W * V(0.03));
            V v_xb = (v_W * V(0.97));
            for(V v_li = V(0); V(v_li < v_L); (v_li++)){
                verifyBudget();
                V v_yc = ((v_H / V(2)) + (((v_li - ((v_L - V(1)) / V(2))) * v_size) * v_lead));
                V v_rows = list({list({(v_yc - (v_size * V(0.5))), v_sc[L"sub"_k], V(0.5), L"TOP"_v}), list({v_yc, v_sc[L"sub"_k], V(0.3), L"CTR"_v}), list({(v_yc + (v_size * V(0.38))), v_bc, V(0.85), L"BASE"_v}), list({(v_yc + (v_size * V(0.5))), v_sc[L"sub"_k], V(0.5), L"BTM"_v})});
                v_rows.invoke(L"forEach"_k, {formula([&](Arguments args148) mutable -> V {
                    V item149 = args148[0];
                    V v_y = item149[0u];
                    V v_col = item149[1u];
                    V v_al = item149[2u];
                    V v_name = item149[3u];
                    V v_j = args148[1];
                    V v_e = (v_E[L"outExpo"_k]({v_clamp({(((v_lt - (v_li * V(0.08))) - (v_j * V(0.05))) / V(0.7))})}) * v_out);
                    if(V(v_e <= V(0))){
                        return V{};
                    }
                    V v_from = (((v_li + v_j) % V(2)) ? v_xb : v_xa);
                    V v_to = v_lerp({v_from, (V(v_from == v_xa) ? v_xb : v_xa), v_e});
                    if(V(v_j == V(1))){
                        v_dashLine({v_env, list({v_from, v_y}), list({v_to, v_y}), v_col, v_lw, v_al, (v_size * V(0.05)), (v_size * V(0.05))});
                    }else{
                        v_env.invoke(L"line"_k, {list({list({v_from, v_y}), list({v_to, v_y})}), v_col, (V(v_j == V(2)) ? maximum({V(1.2), (v_lw * V(1.3))}) : v_lw), v_al, V(false)});
                    }
                    if(([&](V t)->V{return bool(t) ? t : V(v_L <= V(2));})(V(v_li == V(0)))){
                        V v_leftSide = (v_Pm[L"right"_k] ? V((v_j % V(2)) == V(1)) : V((v_j % V(2)) == V(0)));
                        v_label({v_env, v_name, (v_leftSide ? (v_xa + (v_ls * V(0.3))) : (v_xb - (v_ls * V(0.3)))), (v_y - (v_ls * V(0.85))), record({{L"alpha"_k, (v_e * V(0.85))}, {L"size"_k, v_ls}, {L"align"_k, (v_leftSide ? L"left"_v : L"right"_v)}, {L"color"_k, (V(v_j == V(2)) ? v_bc : v_sc[L"sub"_k])}})});
                    }
                    return {};
                })});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            if(v_Pm[L"em"_k]){
                V v_gp = v_glyphPts({v_it});
                V v_g = (v_Pm[L"right"_k] ? v_gp.invoke(L"filter"_k, {formula([&](Arguments args150) mutable -> V {
                    V v_p = args150[0];
                    return V(v_p[L"li"_k] == V(0));
                })}).invoke(L"pop"_k) : v_gp[V(0)]);
                V v_e = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.3)) / V(0.6))})}) * v_out);
                if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(v_g)){
                    V v_hw = (maximum({v_g[L"w"_k], (v_size * V(0.9))}) / V(2));
                    V v_yt = ((v_g[L"y"_k] - (v_size * V(0.5))) - ((v_size * V(0.2)) * v_e));
                    V v_ybm = ((v_g[L"y"_k] + (v_size * V(0.5))) + ((v_size * V(0.2)) * v_e));
                    v_env.invoke(L"line"_k, {list({list({(v_g[L"x"_k] - v_hw), v_yt}), list({(v_g[L"x"_k] - v_hw), v_ybm})}), v_sc[L"sub"_k], v_lw, (V(0.6) * v_e), V(false)});
                    v_env.invoke(L"line"_k, {list({list({(v_g[L"x"_k] + v_hw), v_yt}), list({(v_g[L"x"_k] + v_hw), v_ybm})}), v_sc[L"sub"_k], v_lw, (V(0.6) * v_e), V(false)});
                    if(V((v_yt - v_ls) > (v_H * V(0.04)))){
                        v_label({v_env, (L"EM "_v + string(round((v_size / (v_M / V(1080)))))), v_g[L"x"_k], (v_yt - (v_ls * V(0.9))), record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, v_ls}, {L"align"_k, L"center"_v}})});
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_regL({L"tzPath"_v, record({
        {L"name"_k, L"順路"_v},
        {L"en"_k, L"Reading Path"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"scatter"_v},
        {L"w"_k, V(0.55)},
        {L"fits"_k, formula([=](Arguments args151) mutable -> V {
            V v_n = args151[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args152) mutable -> V {
            V v_rng = args152[0];
            V v_cut = args152[1];
            V v_st = args152[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000)})}, {L"num"_k, v_rng.invoke(L"chance"_k, {V(0.85)})}, {L"end"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"line"_k, v_rng.invoke(L"pick"_k, {list({L"sub"_v, L"sub"_v, L"accent"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args153) mutable -> V {
            V v_env = args153[0];
            V item154 = v_env;
            V v_W = item154[L"W"_k];
            V v_H = item154[L"H"_k];
            V v_sc = item154[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_units = (v_isLatinT({v_txt}) ? v_txt.invoke(L"split"_k, {regex(L"\\s+", L"")}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}) : v_charUnits({v_txt}));
            if(V(v_units[L"length"_k] > V(12))){
                (v_units = v_groupFr({v_units, v_evenFr({V(12)})}));
            }
            V v_n = v_units[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_cols = (v_port ? minimum({v_n, (V(v_n <= V(4)) ? V(2) : V(3))}) : minimum({v_n, (V(v_n <= V(6)) ? v_n : V(std::ceil(((v_n / V(2))).number())))}));
            V v_rows = V(std::ceil(((v_n / v_cols)).number()));
            V v_aw = (v_W * V(0.86));
            V v_ah = minimum({(v_H * V(0.78)), (V(v_rows == V(1)) ? (v_M * V(0.5)) : V(1000000000))});
            V v_cw = (v_aw / v_cols);
            V v_ch = (v_ah / v_rows);
            V v_size = minimum({(v_ch * V(0.58)), (v_M * V(0.24))});
            V sourceentry155 = v_units;
            for(V entry155 : sourceentry155.each()){
                verifyBudget();
                V v_u = entry155;
                (v_size = minimum({v_size, ((v_cw * V(0.62)) / maximum({V(0.2), root[L"measure"_k]({record({{L"text"_k, v_u}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(1)}})})[L"w"_k]}))}));
            }
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"seed"_k]);
            V v_pts = v_units.invoke(L"map"_k, {formula([&](Arguments args156) mutable -> V {
                V v_u = args156[0];
                V v_i = args156[1];
                V v_c = (v_i % v_cols);
                V v_r = V(std::floor(((v_i / v_cols)).number()));
                V v_lastRow = V(v_r == (v_rows - V(1)));
                V v_inRow = (v_lastRow ? (v_n - (v_r * v_cols)) : v_cols);
                V v_x0 = ((v_W / V(2)) - ((v_inRow * v_cw) / V(2)));
                return list({((v_x0 + ((v_c + V(0.5)) * v_cw)) + ((root[L"rs"_k]({v_s, v_i, V(1)}) * v_cw) * V(0.1))), ((((v_H / V(2)) - (v_ah / V(2))) + ((v_r + V(0.5)) * v_ch)) + ((root[L"rs"_k]({v_s, v_i, V(2)}) * v_ch) * V(0.19)))});
            })});
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = minimum({(v_labelSize({v_env}) * V(0.85)), (v_size * V(0.3))});
            V v_lc = (V(v_Pm[L"line"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"sub"_k]);
            V v_half = v_units.invoke(L"map"_k, {formula([&](Arguments args157) mutable -> V {
                V v_u = args157[0];
                return record({{L"w"_k, ((root[L"measure"_k]({record({{L"text"_k, v_u}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}})})[L"w"_k] / V(2)) + (v_size * V(0.14)))}, {L"h"_k, (v_size * V(0.62))}});
            })});
            for(V v_i = V(0); V(v_i < (v_n - V(1))); (v_i++)){
                verifyBudget();
                V v_e = (v_E[L"outCubic"_k]({v_clamp({(((v_lt - V(0.2)) - (v_i * V(0.07))) / V(0.35))})}) * v_out);
                if(V(v_e <= V(0))){
                    continue;
                }
                V item158 = v_pts[v_i];
                V v_ax = item158[0u];
                V v_ay = item158[1u];
                V item159 = v_pts[(v_i + V(1))];
                V v_bx = item159[0u];
                V v_by = item159[1u];
                V v_dx = (v_bx - v_ax);
                V v_dy = (v_by - v_ay);
                V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot((v_dx).number(), (v_dy).number())));
                V v_cutT = formula([=](Arguments args160) mutable -> V {
                    V v_hw = args160[0];
                    V v_hh = args160[1];
                    return minimum({(V(V(std::abs((v_dx).number())) > V(0.000001)) ? (v_hw / V(std::abs((v_dx).number()))) : V(1000000000)), (V(V(std::abs((v_dy).number())) > V(0.000001)) ? (v_hh / V(std::abs((v_dy).number()))) : V(1000000000))});
                });
                V v_t0 = v_cutT({v_half[v_i][L"w"_k], v_half[v_i][L"h"_k]});
                V v_t1 = (V(1) - v_cutT({v_half[(v_i + V(1))][L"w"_k], v_half[(v_i + V(1))][L"h"_k]}));
                if(V((v_t1 - v_t0) < V(0.04))){
                    continue;
                }
                V v_te = v_lerp({v_t0, v_t1, v_e});
                v_env.invoke(L"line"_k, {list({list({(v_ax + (v_dx * v_t0)), (v_ay + (v_dy * v_t0))}), list({(v_ax + (v_dx * v_te)), (v_ay + (v_dy * v_te))})}), v_lc, v_lw, V(0.75), V(false)});
            }
            V v_bb = V(nullptr);
            v_units.invoke(L"forEach"_k, {formula([&](Arguments args161) mutable -> V {
                V v_u = args161[0];
                V v_i = args161[1];
                V item162 = v_pts[v_i];
                V v_x = item162[0u];
                V v_y = item162[1u];
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_u}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}})})}));
                V v_a = (v_E[L"outCubic"_k]({v_clamp({(((v_lt - V(0.1)) - (v_i * V(0.07))) / V(0.3))})}) * v_out);
                if(([&](V t)->V{return bool(t) ? V(v_a > V(0)) : t;})(v_Pm[L"num"_k])){
                    v_label({v_env, v_pad2({(v_i + V(1))}), ((v_x - v_half[v_i][L"w"_k]) + (v_size * V(0.1))), ((v_y - (v_size * V(0.62))) - (v_ls * V(0.2))), record({{L"alpha"_k, (v_a * V(0.9))}, {L"size"_k, v_ls}, {L"color"_k, (V(v_i == V(0)) ? v_accentOn({v_sc}) : v_sc[L"sub"_k])}, {L"align"_k, L"right"_v}})});
                }
                return {};
            })});
            if(v_Pm[L"end"_k]){
                V v_a = (v_E[L"outBack"_k]({v_clamp({(((v_lt - V(0.25)) - (v_n * V(0.07))) / V(0.3))}), V(2)}) * v_out);
                V v_q = maximum({V(4), (v_size * V(0.09))});
                V item163 = v_pts[(v_n - V(1))];
                V v_x = item163[0u];
                V v_y = item163[1u];
                if(V(v_a > V(0))){
                    v_env.invoke(L"rect"_k, {((v_x + v_half[(v_n - V(1))][L"w"_k]) + (v_q * V(0.4))), ((v_y + (v_size * V(0.36))) - (v_q * v_a)), (v_q * v_a), (v_q * v_a), v_accentOn({v_sc}), V(1), V(false)});
                }
            }
            return v_bb;
        })}
    })});
    V v_Uq = formula([=](Arguments args164) mutable -> V {
        V v_env = args164[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) / V(1080));
    });
    V v_MG = formula([=](Arguments args165) mutable -> V {
        V v_env = args165[0];
        return round((minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.05)));
    });
    V v_FS = formula([=](Arguments args166) mutable -> V {
        V v_env = args166[0];
        return maximum({V(11), (V(16) * v_Uq({v_env}))});
    });
    V v_bwOf = formula([=](Arguments args167) mutable -> V {
        V v_bb = args167[0];
        return (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
    });
    V v_bhOf = formula([=](Arguments args168) mutable -> V {
        V v_bb = args168[0];
        return (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
    });
    V v_hitBB = formula([=](Arguments args169) mutable -> V {
        V v_x0 = args169[0];
        V v_y0 = args169[1];
        V v_x1 = args169[2];
        V v_y1 = args169[3];
        V v_bb = args169[4];
        V v_pad = fallback(args169[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    V v_BBC = cache();
    V v_getBB = formula([=](Arguments args170) mutable -> V {
        V v_env = args170[0];
        V v_bb = args170[1];
        if(([&](V t)->V{return bool(t) ? V(v_bb[L"y1"_k] > v_bb[L"y0"_k]) : t;})(([&](V t)->V{return bool(t) ? V(v_bb[L"x1"_k] > v_bb[L"x0"_k]) : t;})(([&](V t)->V{return bool(t) ? V(std::isfinite(((((v_bb[L"x0"_k] + v_bb[L"x1"_k]) + v_bb[L"y0"_k]) + v_bb[L"y1"_k])).number())) : t;})(v_bb)))){
            V v_b = record({{L"x0"_k, maximum({v_bb[L"x0"_k], ((-v_env[L"W"_k]) * V(0.1))})}, {L"x1"_k, minimum({v_bb[L"x1"_k], (v_env[L"W"_k] * V(1.1))})}, {L"y0"_k, maximum({v_bb[L"y0"_k], ((-v_env[L"H"_k]) * V(0.1))})}, {L"y1"_k, minimum({v_bb[L"y1"_k], (v_env[L"H"_k] * V(1.1))})}, {L"boxes"_k, ([&](V t)->V{return bool(t) ? t : list({});})(v_bb[L"boxes"_k])}, {L"cx"_k, v_bb[L"cx"_k]}, {L"cy"_k, v_bb[L"cy"_k]}});
            if(v_env[L"cut"_k]){
                v_BBC.invoke(L"set"_k, {v_env[L"cut"_k], v_b});
            }
            return v_b;
        }
        V v_c = ([&](V t)->V{return bool(t) ? v_BBC.invoke(L"get"_k, {v_env[L"cut"_k]}) : t;})(v_env[L"cut"_k]);
        return ([&](V t)->V{return bool(t) ? t : assign({record({{L"boxes"_k, list({})}}), root[L"centerBB"_k]({v_env, V(nullptr)})});})(v_c);
    });
    V v_glyphCells = formula([=](Arguments args171) mutable -> V {
        V v_env = args171[0];
        V v_bb = args171[1];
        V v_out = list({});
        V v_vert = V(v_bhOf({v_bb}) > (v_bwOf({v_bb}) * V(1.2)));
        if(([&](V t)->V{return bool(t) ? V((v_bb[L"cx"_k]).present()) : t;})(([&](V t)->V{return bool(t) ? V(v_bb[L"boxes"_k][L"length"_k] <= V(40)) : t;})(([&](V t)->V{return bool(t) ? v_bb[L"boxes"_k][L"length"_k] : t;})(v_bb[L"boxes"_k])))){
            V sourceentry172 = v_bb[L"boxes"_k];
            for(V entry172 : sourceentry172.each()){
                verifyBudget();
                V v_b = entry172;
                V v_x = (v_bb[L"cx"_k] + v_b[L"x"_k]);
                V v_y = (v_bb[L"cy"_k] + v_b[L"y"_k]);
                if(([&](V t)->V{return bool(t) ? V(v_y < (v_bb[L"y1"_k] + V(4))) : t;})(([&](V t)->V{return bool(t) ? V(v_y > (v_bb[L"y0"_k] - V(4))) : t;})(([&](V t)->V{return bool(t) ? V(v_x < (v_bb[L"x1"_k] + V(4))) : t;})(V(v_x > (v_bb[L"x0"_k] - V(4))))))){
                    v_out.invoke(L"push"_k, {record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"w"_k, v_b[L"w"_k]}, {L"h"_k, v_b[L"h"_k]}})});
                }
            }
            if(v_out[L"length"_k]){
                (v_out.at(L"vert"_k) = ([&](V t)->V{return bool(t) ? V(V(std::abs(((v_out[V(1)][L"y"_k] - v_out[V(0)][L"y"_k])).number())) > V(std::abs(((v_out[V(1)][L"x"_k] - v_out[V(0)][L"x"_k])).number()))) : t;})(([&](V t)->V{return bool(t) ? V(v_out[L"length"_k] > V(1)) : t;})(v_vert)));
                return v_out;
            }
        }
        V v_n = v_clamp({root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])))}), V(1), V(30)});
        V v_w = v_bwOf({v_bb});
        V v_h = v_bhOf({v_bb});
        V v_best = V(1);
        V v_bv = V(1000000000);
        for(V v_r = V(1); V(v_r <= minimum({V(6), v_n})); (v_r++)){
            verifyBudget();
            V v_a = (v_vert ? (v_w / v_r) : (v_w / V(std::ceil(((v_n / v_r)).number()))));
            V v_b = (v_vert ? (v_h / V(std::ceil(((v_n / v_r)).number()))) : (v_h / v_r));
            V v_v = V(std::abs((V(std::log(((v_a / v_b)).number()))).number()));
            if(V(v_v < (v_bv - V(0.000001)))){
                (v_bv = v_v);
                (v_best = v_r);
            }
        }
        V v_per = V(std::ceil(((v_n / v_best)).number()));
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_a = V(std::floor(((v_i / v_per)).number()));
            V v_b = (v_i % v_per);
            if(V(!v_vert)){
                v_out.invoke(L"push"_k, {record({{L"x"_k, (v_bb[L"x0"_k] + (((v_b + V(0.5)) * v_w) / v_per))}, {L"y"_k, (v_bb[L"y0"_k] + (((v_a + V(0.5)) * v_h) / v_best))}, {L"w"_k, (v_w / v_per)}, {L"h"_k, (v_h / v_best)}})});
            }else{
                v_out.invoke(L"push"_k, {record({{L"x"_k, (v_bb[L"x1"_k] - (((v_a + V(0.5)) * v_w) / v_best))}, {L"y"_k, (v_bb[L"y0"_k] + (((v_b + V(0.5)) * v_h) / v_per))}, {L"w"_k, (v_w / v_best)}, {L"h"_k, (v_h / v_per)}})});
            }
        }
        (v_out.at(L"vert"_k) = v_vert);
        return v_out;
    });
    V v_decor = formula([=](Arguments args173) mutable -> V {
        V v_key = args173[0];
        V v_def = args173[1];
        V v_fn = args173[2];
        return v_regD({v_key, assign({v_def, record({
            {L"draw"_k, formula([=](Arguments args174) mutable -> V {
                V v_env = args174[0];
                V v_bb0 = args174[1];
                V v_Pd = args174[2];
                if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_o = v_outK({v_env});
                if(V(v_o <= V(0.003))){
                    return V{};
                }
                v_fn({v_env, v_getBB({v_env, v_bb0}), ([&](V t)->V{return bool(t) ? t : record();})(v_Pd), v_o, v_Uq({v_env})});
                return {};
            })}
        })})});
    });
    v_decor({L"tzNoteMark"_v, record({{L"name"_k, L"注記号"_v}, {L"en"_k, L"Note Mark"_v}, {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})}, {L"ae"_k, L"leaders"_v}, {L"w"_k, V(1)}, {L"layer"_k, L"front"_v}}), formula([=](Arguments args175) mutable -> V {
        V v_env = args175[0];
        V v_bb = args175[1];
        V v_Pd = args175[2];
        V v_o = args175[3];
        V v_u = args175[4];
        V item176 = v_env;
        V v_W = item176[L"W"_k];
        V v_H = item176[L"H"_k];
        V v_sc = item176[L"sc"_k];
        V v_cut = v_env[L"cut"_k];
        V v_m = v_MG({v_env});
        V v_fs = v_FS({v_env});
        V v_lt = v_env[L"lt"_k];
        V v_mk = list({L"※"_v, L"＊"_v, L"†"_v})[((v_Pd[L"v"_k] | V(0)) % V(3))];
        V v_num = string(v_clamp({(v_Pd[L"n"_k] | V(0)), V(1), V(3)}));
        V v_ac = v_accentOn({v_sc});
        V v_ms = (v_fs * V(1.9));
        V v_a = (v_E[L"outBack"_k]({v_clamp({((v_lt - V(0.15)) / V(0.35))}), V(1.6)}) * v_o);
        V v_x = (v_bb[L"x1"_k] + (v_ms * V(0.55)));
        V v_y = (v_bb[L"y0"_k] + (v_ms * V(0.15)));
        if(V((v_x + (v_ms * V(1.2))) > (v_W - (v_m * V(0.5))))){
            (v_x = (v_bb[L"x1"_k] - (v_ms * V(0.6))));
            (v_y = (v_bb[L"y0"_k] - (v_ms * V(0.75))));
        }
        if(([&](V t)->V{return bool(t) ? V(v_a > V(0)) : t;})(V(v_y > (v_m * V(0.5))))){
            v_label({v_env, v_mk, v_x, v_y, record({{L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_ms * (V(0.6) + (V(0.4) * v_clamp({v_a}))))}, {L"color"_k, v_ac}, {L"alpha"_k, v_clamp({v_a})}, {L"align"_k, L"center"_v}, {L"track"_k, V(0)}})});
            v_label({v_env, v_num, (v_x + (v_ms * V(0.62))), (v_y - (v_ms * V(0.22))), record({{L"size"_k, (v_ms * V(0.55))}, {L"color"_k, v_ac}, {L"alpha"_k, v_clamp({v_a})}, {L"align"_k, L"left"_v}, {L"track"_k, V(0)}})});
        }
        V v_note = (L""_v + string(v_num) + L"  "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]})) + L" — L"_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))})) + L" / "_v + string(v_pad2({root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k]))})})));
        V v_nw = (v_tw({v_note, v_monoF({v_env}), (v_fs * V(0.9))}) + (v_fs * V(1.4)));
        V v_right = V(!V(!v_Pd[L"right"_k]));
        V sourceentry177 = (V(v_Pd[L"low"_k] == V(false)) ? list({(v_m + (v_fs * V(1.4))), ((v_H - v_m) - (v_fs * V(0.5)))}) : list({((v_H - v_m) - (v_fs * V(0.5))), (v_m + (v_fs * V(1.4)))}));
        for(V entry177 : sourceentry177.each()){
            verifyBudget();
            V v_yF = entry177;
            V v_x0 = (v_right ? ((v_W - v_m) - v_nw) : v_m);
            if(v_hitBB({v_x0, (v_yF - (v_fs * V(2))), (v_x0 + v_nw), (v_yF + v_fs), v_bb, (V(10) * v_u)})){
                continue;
            }
            V v_e = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.25)) / V(0.6))})}) * v_o);
            if(V(v_e <= V(0))){
                return V{};
            }
            v_env.invoke(L"line"_k, {list({list({v_x0, (v_yF - (v_fs * V(1.25)))}), list({(v_x0 + (minimum({v_nw, (v_W * V(0.16))}) * v_e)), (v_yF - (v_fs * V(1.25)))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.7) * v_o), V(false)});
            v_label({v_env, v_mk, (v_x0 + (v_fs * V(0.45))), v_yF, record({{L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_fs * V(0.95))}, {L"color"_k, v_ac}, {L"alpha"_k, v_e}, {L"align"_k, L"center"_v}, {L"track"_k, V(0)}})});
            V v_arr = flatten({v_note});
            V v_k = V(std::floor(((v_arr[L"length"_k] * v_clamp({((v_lt - V(0.3)) / V(0.5))}))).number()));
            if(V(v_k > V(0))){
                v_label({v_env, v_arr.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v}), (v_x0 + (v_fs * V(1.2))), v_yF, record({{L"size"_k, (v_fs * V(0.9))}, {L"alpha"_k, (v_o * V(0.9))}})});
            }
            return V{};
        }
        return {};
    })});
    v_decor({L"tzProgRule"_v, record({{L"name"_k, L"進行罫"_v}, {L"en"_k, L"Progress Rule"_v}, {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v, L"emotional"_v})}, {L"ae"_k, L"bars"_v}, {L"w"_k, V(1.1)}, {L"layer"_k, L"front"_v}}), formula([=](Arguments args178) mutable -> V {
        V v_env = args178[0];
        V v_bb = args178[1];
        V v_Pd = args178[2];
        V v_o = args178[3];
        V v_u = args178[4];
        V item179 = v_env;
        V v_W = item179[L"W"_k];
        V v_H = item179[L"H"_k];
        V v_sc = item179[L"sc"_k];
        V v_cut = v_env[L"cut"_k];
        V v_m = v_MG({v_env});
        V v_fs = v_FS({v_env});
        V v_lt = v_env[L"lt"_k];
        V v_horiz = V(v_bwOf({v_bb}) >= (v_bhOf({v_bb}) * V(0.8)));
        V v_gap = ((V(16) * v_u) + ((v_horiz ? v_bhOf({v_bb}) : v_bwOf({v_bb})) * V(0.07)));
        V v_e = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.6))})});
        V v_q = v_clamp({(v_lt / maximum({V(0.3), (v_cut[L"dur"_k] - (([&](V t)->V{return bool(t) ? t : V(0);})(v_cut[L"outDur"_k]) * V(0.5)))}))});
        V v_lw = maximum({V(1), v_u});
        V v_col = (v_Pd[L"accent"_k] ? v_accentOn({v_sc}) : v_sc[L"fg"_k]);
        V v_a0;
        V v_a1;
        V v_c;
        V v_side;
        if(v_horiz){
            V v_mid = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_half = (maximum({v_bwOf({v_bb}), (v_W * V(0.24))}) / V(2));
            (v_a0 = maximum({v_m, (v_mid - v_half)}));
            (v_a1 = minimum({(v_W - v_m), (v_mid + v_half)}));
            (v_side = (V(v_Pd[L"low"_k] == V(false)) ? (-V(1)) : V(1)));
            (v_c = (V(v_side > V(0)) ? (v_bb[L"y1"_k] + v_gap) : (v_bb[L"y0"_k] - v_gap)));
            if(([&](V t)->V{return bool(t) ? t : V(v_c < (v_m + (v_fs * V(2))));})(V(v_c > ((v_H - v_m) - (v_fs * V(2)))))){
                (v_side = (-v_side));
                (v_c = (V(v_side > V(0)) ? (v_bb[L"y1"_k] + v_gap) : (v_bb[L"y0"_k] - v_gap)));
            }
            if(([&](V t)->V{return bool(t) ? t : V(v_c < (v_m * V(0.6)));})(V(v_c > (v_H - (v_m * V(0.6)))))){
                return V{};
            }
        }else{
            V v_mid = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_half = (maximum({v_bhOf({v_bb}), (v_H * V(0.24))}) / V(2));
            (v_a0 = maximum({v_m, (v_mid - v_half)}));
            (v_a1 = minimum({(v_H - v_m), (v_mid + v_half)}));
            (v_side = (V(v_Pd[L"right"_k] == V(false)) ? (-V(1)) : V(1)));
            (v_c = (V(v_side > V(0)) ? (v_bb[L"x1"_k] + v_gap) : (v_bb[L"x0"_k] - v_gap)));
            if(([&](V t)->V{return bool(t) ? t : V(v_c < (v_m + (v_fs * V(3))));})(V(v_c > ((v_W - v_m) - (v_fs * V(3)))))){
                (v_side = (-v_side));
                (v_c = (V(v_side > V(0)) ? (v_bb[L"x1"_k] + v_gap) : (v_bb[L"x0"_k] - v_gap)));
            }
            if(([&](V t)->V{return bool(t) ? t : V(v_c < (v_m * V(0.6)));})(V(v_c > (v_W - (v_m * V(0.6)))))){
                return V{};
            }
        }
        V v_pt = formula([=](Arguments args180) mutable -> V {
            V v_a = args180[0];
            V v_b = args180[1];
            return (v_horiz ? list({v_a, v_b}) : list({v_b, v_a}));
        });
        V v_aE = v_lerp({v_a0, v_a1, v_e});
        V v_aQ = v_lerp({v_a0, v_a1, (v_q * v_e)});
        V v_t = (V(5) * v_u);
        v_env.invoke(L"line"_k, {list({v_pt({v_a0, v_c}), v_pt({v_aE, v_c})}), v_sc[L"sub"_k], v_lw, (V(0.45) * v_o), V(false)});
        v_env.invoke(L"line"_k, {list({v_pt({v_a0, (v_c - v_t)}), v_pt({v_a0, (v_c + v_t)})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_o), V(false)});
        if(V(v_e > V(0.98))){
            v_env.invoke(L"line"_k, {list({v_pt({v_a1, (v_c - v_t)}), v_pt({v_a1, (v_c + v_t)})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_o), V(false)});
        }
        if(V((v_aQ - v_a0) > V(1))){
            v_env.invoke(L"line"_k, {list({v_pt({v_a0, v_c}), v_pt({v_aQ, v_c})}), v_col, maximum({V(2), (V(3) * v_u)}), v_o, V(false)});
        }
        V v_la = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.15)) / V(0.3))})}) * v_o);
        if(V(v_la > V(0))){
            V v_txt = (((v_Pd[L"v"_k] | V(0)) % V(2)) ? root[L"fmtTime"_k]({(v_cut[L"start"_k] + v_lt)}) : v_pad2({round((v_q * V(100)))}));
            if(v_horiz){
                v_label({v_env, v_txt, v_clamp({v_aQ, (v_a0 + v_fs), (v_a1 - v_fs)}), (v_c + ((v_side * v_fs) * V(1.25))), record({{L"size"_k, v_fs}, {L"alpha"_k, v_la}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}})});
            }else{
                v_label({v_env, v_txt, (v_c + ((v_side * v_fs) * V(0.9))), v_clamp({v_aQ, (v_a0 + v_fs), (v_a1 - v_fs)}), record({{L"size"_k, v_fs}, {L"alpha"_k, v_la}, {L"align"_k, (V(v_side > V(0)) ? L"left"_v : L"right"_v)}, {L"color"_k, v_sc[L"fg"_k]}})});
            }
        }
        return {};
    })});
    v_decor({L"tzTrackMarks"_v, record({{L"name"_k, L"字送り記号"_v}, {L"en"_k, L"Tracking Marks"_v}, {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})}, {L"ae"_k, L"brackets"_v}, {L"w"_k, V(0.9)}, {L"layer"_k, L"front"_v}}), formula([=](Arguments args181) mutable -> V {
        V v_env = args181[0];
        V v_bb = args181[1];
        V v_Pd = args181[2];
        V v_o = args181[3];
        V v_u = args181[4];
        V item182 = v_env;
        V v_W = item182[L"W"_k];
        V v_H = item182[L"H"_k];
        V v_sc = item182[L"sc"_k];
        V v_m = v_MG({v_env});
        V v_fs = (v_FS({v_env}) * V(0.88));
        V v_lt = v_env[L"lt"_k];
        V v_cells = v_glyphCells({v_env, v_bb});
        V v_vert = V(!V(!v_cells[L"vert"_k]));
        if(V(!v_vert)){
            V v_yl = maximum(flatten({v_cells.invoke(L"map"_k, {formula([&](Arguments args183) mutable -> V {
                V v_c = args183[0];
                return v_c[L"y"_k];
            })})}).items());
            (v_cells = v_cells.invoke(L"filter"_k, {formula([&](Arguments args184) mutable -> V {
                V v_c = args184[0];
                return V(V(std::abs(((v_c[L"y"_k] - v_yl)).number())) < (v_c[L"h"_k] * V(0.5)));
            })}).invoke(L"sort"_k, {formula([&](Arguments args185) mutable -> V {
                V v_a = args185[0];
                V v_b = args185[1];
                return (v_a[L"x"_k] - v_b[L"x"_k]);
            })}));
        }else{
            V v_xl = maximum(flatten({v_cells.invoke(L"map"_k, {formula([&](Arguments args186) mutable -> V {
                V v_c = args186[0];
                return v_c[L"x"_k];
            })})}).items());
            (v_cells = v_cells.invoke(L"filter"_k, {formula([&](Arguments args187) mutable -> V {
                V v_c = args187[0];
                return V(V(std::abs(((v_c[L"x"_k] - v_xl)).number())) < (v_c[L"w"_k] * V(0.5)));
            })}).invoke(L"sort"_k, {formula([&](Arguments args188) mutable -> V {
                V v_a = args188[0];
                V v_b = args188[1];
                return (v_a[L"y"_k] - v_b[L"y"_k]);
            })}));
        }
        V v_n = v_cells[L"length"_k];
        if(V(!v_n)){
            return V{};
        }
        V v_sz = (v_vert ? v_cells[V(0)][L"w"_k] : v_cells[V(0)][L"h"_k]);
        V v_gap = ((V(12) * v_u) + (v_sz * V(0.1)));
        V v_lw = maximum({V(1), v_u});
        V v_ac = v_accentOn({v_sc});
        V v_side = (v_vert ? V(1) : (V(v_Pd[L"low"_k] == V(false)) ? (-V(1)) : V(1)));
        V v_c = (v_vert ? (v_bb[L"x1"_k] + v_gap) : (V(v_side > V(0)) ? (v_bb[L"y1"_k] + v_gap) : (v_bb[L"y0"_k] - v_gap)));
        if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c < (v_m + (v_fs * V(2.4))));})(V(v_c > ((v_H - v_m) - (v_fs * V(2.4))))) : t;})(V(!v_vert))){
            (v_side = (-v_side));
            (v_c = (V(v_side > V(0)) ? (v_bb[L"y1"_k] + v_gap) : (v_bb[L"y0"_k] - v_gap)));
        }
        if(([&](V t)->V{return bool(t) ? V(v_c > ((v_W - v_m) - (v_fs * V(3)))) : t;})(v_vert)){
            (v_side = (-V(1)));
            (v_c = (v_bb[L"x0"_k] - v_gap));
        }
        if(([&](V t)->V{return bool(t) ? t : V(v_c < (v_m * V(0.6)));})(V(((v_vert ? v_W : v_H) - v_c) < (v_m * V(0.6))))){
            return V{};
        }
        V v_pt = formula([=](Arguments args189) mutable -> V {
            V v_a = args189[0];
            V v_b = args189[1];
            return (v_vert ? list({v_b, v_a}) : list({v_a, v_b}));
        });
        V v_lo = formula([=](Arguments args190) mutable -> V {
            V v_g = args190[0];
            return (v_vert ? (v_g[L"y"_k] - (v_g[L"h"_k] / V(2))) : (v_g[L"x"_k] - (v_g[L"w"_k] / V(2))));
        });
        V v_hi = formula([=](Arguments args191) mutable -> V {
            V v_g = args191[0];
            return (v_vert ? (v_g[L"y"_k] + (v_g[L"h"_k] / V(2))) : (v_g[L"x"_k] + (v_g[L"w"_k] / V(2))));
        });
        V v_t = (V(4) * v_u);
        v_cells.invoke(L"forEach"_k, {formula([&](Arguments args192) mutable -> V {
            V v_g = args192[0];
            V v_i = args192[1];
            V v_e = (v_E[L"outExpo"_k]({v_clamp({(((v_lt - V(0.08)) - (v_i * V(0.03))) / V(0.45))})}) * v_o);
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_a0 = (v_lo({v_g}) + (v_sz * V(0.06)));
            V v_a1 = (v_hi({v_g}) - (v_sz * V(0.06)));
            V v_mid = ((v_a0 + v_a1) / V(2));
            v_env.invoke(L"line"_k, {list({v_pt({v_lerp({v_mid, v_a0, v_e}), v_c}), v_pt({v_lerp({v_mid, v_a1, v_e}), v_c})}), v_sc[L"sub"_k], v_lw, V(0.85), V(false)});
            if(V(v_i < (v_n - V(1)))){
                V v_gm = ((v_hi({v_g}) + v_lo({v_cells[(v_i + V(1))]})) / V(2));
                v_env.invoke(L"line"_k, {list({v_pt({(v_gm - v_t), (v_c + ((v_side * v_t) * V(1.5)))}), v_pt({v_gm, v_c}), v_pt({(v_gm + v_t), (v_c + ((v_side * v_t) * V(1.5)))})}), v_ac, v_lw, v_e, V(false)});
                if(V(v_n <= V(9))){
                    V v_v = round((((v_lo({v_cells[(v_i + V(1))]}) - v_hi({v_g})) / v_sz) * V(1000)));
                    if(V(!v_vert)){
                        v_label({v_env, ((V(v_v >= V(0)) ? L"+"_v : L"−"_v) + V(std::abs((v_v).number()))), v_gm, (v_c + (v_side * ((v_t * V(1.5)) + v_fs))), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_e * V(0.9))}, {L"align"_k, L"center"_v}, {L"track"_k, V(0.02)}})});
                    }else{
                        v_label({v_env, ((V(v_v >= V(0)) ? L"+"_v : L"−"_v) + V(std::abs((v_v).number()))), (v_c + (v_side * ((v_t * V(1.5)) + (v_fs * V(0.5))))), v_gm, record({{L"size"_k, v_fs}, {L"alpha"_k, (v_e * V(0.9))}, {L"align"_k, (V(v_side > V(0)) ? L"left"_v : L"right"_v)}, {L"track"_k, V(0.02)}})});
                    }
                }
            }
            return {};
        })});
        if(([&](V t)->V{return bool(t) ? t : V(v_n == V(1));})(V(v_n > V(9)))){
            V v_e = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.3)) / V(0.3))})}) * v_o);
            V v_span = round(((v_hi({v_cells[(v_n - V(1))]}) - v_lo({v_cells[V(0)]})) / v_u));
            if(V(v_e > V(0))){
                if(V(!v_vert)){
                    v_label({v_env, (L"W "_v + string(v_span)), v_lo({v_cells[V(0)]}), (v_c + ((v_side * v_fs) * V(1.5))), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_e * V(0.9))}})});
                }else{
                    v_label({v_env, (L"H "_v + string(v_span)), (v_c + ((v_side * v_fs) * V(0.8))), (v_lo({v_cells[V(0)]}) + v_fs), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_e * V(0.9))}, {L"align"_k, (V(v_side > V(0)) ? L"left"_v : L"right"_v)}})});
                }
            }
        }
        return {};
    })});
    v_decor({L"tzSideCaption"_v, record({{L"name"_k, L"縦キャプション"_v}, {L"en"_k, L"Side Caption"_v}, {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})}, {L"ae"_k, L"leaders"_v}, {L"w"_k, V(1)}, {L"layer"_k, L"front"_v}}), formula([=](Arguments args193) mutable -> V {
        V v_env = args193[0];
        V v_bb = args193[1];
        V v_Pd = args193[2];
        V v_o = args193[3];
        V v_u = args193[4];
        V item194 = v_env;
        V v_W = item194[L"W"_k];
        V v_H = item194[L"H"_k];
        V v_sc = item194[L"sc"_k];
        V v_cut = v_env[L"cut"_k];
        V v_m = v_MG({v_env});
        V v_fs = v_FS({v_env});
        V v_lt = v_env[L"lt"_k];
        V v_gap = ((V(18) * v_u) + (minimum({v_bwOf({v_bb}), v_bhOf({v_bb})}) * V(0.05)));
        V v_side = (v_Pd[L"right"_k] ? V(1) : (-V(1)));
        V v_x = V(0);
        V v_ok = V(false);
        for(V v_k = V(0); ([&](V t)->V{return bool(t) ? V(!v_ok) : t;})(V(v_k < V(2))); (v_k++)){
            verifyBudget();
            (v_x = (V(v_side > V(0)) ? ((v_bb[L"x1"_k] + v_gap) + v_fs) : ((v_bb[L"x0"_k] - v_gap) - v_fs)));
            (v_ok = ([&](V t)->V{return bool(t) ? V(v_x < (v_W - (v_m * V(0.7)))) : t;})(V(v_x > (v_m * V(0.7)))));
            if(V(!v_ok)){
                (v_side = (-v_side));
            }
        }
        if(V(!v_ok)){
            return V{};
        }
        V v_cap = (L"FIG."_v + string(v_pad2({((v_cut[L"index"_k] | V(0)) + V(1))})) + L" — "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]})) + L" — "_v + string(v_pad2({root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k]))})})) + L" GLYPHS"_v);
        if(V(v_tw({v_cap, v_monoF({v_env}), v_fs, V(0.16)}) > (v_H - (v_m * V(2))))){
            (v_cap = (L"FIG."_v + string(v_pad2({((v_cut[L"index"_k] | V(0)) + V(1))})) + L" — "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]}))));
        }
        V v_L = v_tw({v_cap, v_monoF({v_env}), v_fs, V(0.16)});
        V v_y0 = maximum({v_m, v_bb[L"y0"_k]});
        V v_y1 = minimum({(v_H - v_m), v_bb[L"y1"_k]});
        V v_cy = v_clamp({((v_y0 + v_y1) / V(2)), (v_m + (v_L / V(2))), ((v_H - v_m) - (v_L / V(2)))});
        V v_e = (v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.6))})}) * v_o);
        V v_xr = (v_x - ((v_side * v_fs) * V(0.95)));
        if(V(v_e > V(0))){
            V v_ya = minimum({v_y0, (v_cy - (v_L / V(2)))});
            V v_yb = maximum({v_y1, (v_cy + (v_L / V(2)))});
            v_env.invoke(L"line"_k, {list({list({v_xr, (V(v_side > V(0)) ? v_ya : v_yb)}), list({v_xr, (V(v_side > V(0)) ? v_lerp({v_ya, v_yb, v_e}) : v_lerp({v_yb, v_ya, v_e}))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), V(0.7), V(false)});
            V v_t = (V(5) * v_u);
            v_env.invoke(L"line"_k, {list({list({v_xr, (V(v_side > V(0)) ? v_ya : v_yb)}), list({(v_xr + ((v_side * v_t) * V(2))), (V(v_side > V(0)) ? v_ya : v_yb)})}), v_accentOn({v_sc}), maximum({V(1.5), (V(2) * v_u)}), v_e, V(false)});
        }
        V v_arr = flatten({v_cap});
        V v_k = V(std::floor(((v_arr[L"length"_k] * v_clamp({((v_lt - V(0.12)) / V(0.6))}))).number()));
        if(V(v_k > V(0))){
            V v_part = v_arr.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v});
            V v_pw = v_tw({v_part, v_monoF({v_env}), v_fs, V(0.16)});
            V v_yc = (V(v_side > V(0)) ? ((v_cy - (v_L / V(2))) + (v_pw / V(2))) : ((v_cy + (v_L / V(2))) - (v_pw / V(2))));
            v_label({v_env, v_part, v_x, v_yc, record({{L"size"_k, v_fs}, {L"alpha"_k, (v_o * V(0.9))}, {L"align"_k, L"center"_v}, {L"rot"_k, (V(v_side > V(0)) ? V(90) : (-V(90)))}, {L"track"_k, V(0.16)}})});
        }
        return {};
    })});
    v_decor({L"tzHeadEnd"_v, record({{L"name"_k, L"行頭記号"_v}, {L"en"_k, L"Pilcrow & End Mark"_v}, {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v, L"graphic"_v})}, {L"ae"_k, L"brackets"_v}, {L"w"_k, V(1)}, {L"layer"_k, L"front"_v}}), formula([=](Arguments args195) mutable -> V {
        V v_env = args195[0];
        V v_bb = args195[1];
        V v_Pd = args195[2];
        V v_o = args195[3];
        V v_u = args195[4];
        V item196 = v_env;
        V v_W = item196[L"W"_k];
        V v_H = item196[L"H"_k];
        V v_sc = item196[L"sc"_k];
        V v_m = v_MG({v_env});
        V v_lt = v_env[L"lt"_k];
        V v_cells = v_glyphCells({v_env, v_bb});
        V v_g0 = v_cells[V(0)];
        V v_g1 = v_cells[(v_cells[L"length"_k] - V(1))];
        V v_hh = (v_g0 ? minimum({v_g0[L"h"_k], (v_g0[L"w"_k] * V(1.4))}) : v_bhOf({v_bb}));
        V v_S = v_clamp({(v_hh * V(0.5)), (V(30) * v_u), (V(96) * v_u)});
        V v_gap = ((V(10) * v_u) + (v_S * V(0.18)));
        V v_ac = v_accentOn({v_sc});
        V v_mk = list({L"¶"_v, L"§"_v, L"¶"_v})[((v_Pd[L"v"_k] | V(0)) % V(3))];
        V v_a = (v_E[L"outCubic"_k]({v_clamp({(v_lt / V(0.45))})}) * v_o);
        V v_sl = (((V(1) - v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.5))})})) * v_S) * V(0.5));
        V v_x = ((v_bb[L"x0"_k] - v_gap) - (v_S * V(0.3)));
        V v_y = ((v_g0 ? (v_g0[L"y"_k] - (v_g0[L"h"_k] / V(2))) : v_bb[L"y0"_k]) + (v_S * V(0.5)));
        if(V((v_x - (v_S * V(0.4))) < (v_m * V(0.6)))){
            (v_x = (v_bb[L"x0"_k] + (v_S * V(0.3))));
            (v_y = ((v_bb[L"y0"_k] - v_gap) - (v_S * V(0.45))));
        }
        if(([&](V t)->V{return bool(t) ? V(v_a > V(0)) : t;})(V((v_y - (v_S * V(0.5))) > (v_m * V(0.4))))){
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_mk}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, v_S}, {L"x"_k, (v_x - v_sl)}, {L"y"_k, v_y}, {L"color"_k, (v_Pd[L"accent"_k] ? v_ac : v_sc[L"sub"_k])}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
        }
        V v_q = v_clamp({(v_hh * V(0.13)), (V(8) * v_u), (V(22) * v_u)});
        V v_p = (v_E[L"outBack"_k]({v_clamp({((v_lt - V(0.3)) / V(0.35))}), V(2)}) * v_o);
        V v_ex = (v_bb[L"x1"_k] + (v_gap * V(0.8)));
        V v_ey = (((v_g1 ? (v_g1[L"y"_k] + (v_g1[L"h"_k] / V(2))) : v_bb[L"y1"_k]) - v_q) - (v_hh * V(0.1)));
        if(V((v_ex + v_q) > (v_W - (v_m * V(0.6))))){
            (v_ex = (v_bb[L"x1"_k] - v_q));
            (v_ey = (v_bb[L"y1"_k] + (v_gap * V(0.8))));
        }
        if(([&](V t)->V{return bool(t) ? V(v_p > V(0)) : t;})(V((v_ey + v_q) < (v_H - (v_m * V(0.4)))))){
            V v_s = (v_q * v_clamp({v_p, V(0), V(1.2)}));
            V v_cx = (v_ex + (v_q / V(2)));
            V v_cy = (v_ey + (v_q / V(2)));
            if(((v_Pd[L"v"_k] | V(0)) % V(2))){
                v_env.invoke(L"line"_k, {v_rectPts({(v_cx - (v_s / V(2))), (v_cy - (v_s / V(2))), (v_cx + (v_s / V(2))), (v_cy + (v_s / V(2)))}), v_sc[L"fg"_k], maximum({V(1.5), (V(2) * v_u)}), v_o, V(false)});
            }else{
                v_env.invoke(L"rect"_k, {(v_cx - (v_s / V(2))), (v_cy - (v_s / V(2))), v_s, v_s, (v_Pd[L"accent"_k] ? v_sc[L"fg"_k] : v_ac), v_o, V(false)});
            }
        }
        return {};
    })});
    v_decor({L"tzNumStrip"_v, record({{L"name"_k, L"番号列"_v}, {L"en"_k, L"Number Strip"_v}, {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v, L"pop"_v})}, {L"ae"_k, L"counter"_v}, {L"w"_k, V(1)}, {L"layer"_k, L"front"_v}, {L"subtle"_k, V(true)}}), formula([=](Arguments args197) mutable -> V {
        V v_env = args197[0];
        V v_bb = args197[1];
        V v_Pd = args197[2];
        V v_o = args197[3];
        V v_u = args197[4];
        V item198 = v_env;
        V v_W = item198[L"W"_k];
        V v_H = item198[L"H"_k];
        V v_sc = item198[L"sc"_k];
        V v_cut = v_env[L"cut"_k];
        V v_m = v_MG({v_env});
        V v_fs = v_FS({v_env});
        V v_lt = v_env[L"lt"_k];
        V v_vert = ([&](V t)->V{return bool(t) ? V(v_W > v_H) : t;})(V(((v_Pd[L"v"_k] | V(0)) % V(3)) == V(2)));
        V v_pitch = (v_vert ? (v_fs * V(2.3)) : (v_fs * V(3.5)));
        V v_L = (v_vert ? v_H : v_W);
        V v_k = maximum({V(1), minimum({V(5), V(std::floor((((((v_L * V(0.5)) - v_m) / v_pitch) - V(0.5))).number()))})});
        V v_c = V(0);
        V v_ok = V(false);
        V sourceentry199 = (v_vert ? list({V(!V(!v_Pd[L"right"_k])), V(!v_Pd[L"right"_k])}) : list({V(v_Pd[L"low"_k] != V(false)), V(v_Pd[L"low"_k] == V(false))}));
        for(V entry199 : sourceentry199.each()){
            verifyBudget();
            V v_lowSide = entry199;
            (v_c = (v_vert ? (v_lowSide ? ((v_W - v_m) - (v_fs * V(1.3))) : (v_m + (v_fs * V(1.3)))) : (v_lowSide ? ((v_H - v_m) - (v_fs * V(0.5))) : (v_m + (v_fs * V(0.5))))));
            (v_ok = (v_vert ? V(!v_hitBB({(v_c - (v_fs * V(1.6))), ((v_H / V(2)) - ((v_k + V(1)) * v_pitch)), (v_c + (v_fs * V(1.6))), ((v_H / V(2)) + ((v_k + V(1)) * v_pitch)), v_bb, (V(8) * v_u)})) : V(!v_hitBB({((v_W / V(2)) - ((v_k + V(1)) * v_pitch)), (v_c - (v_fs * V(1.4))), ((v_W / V(2)) + ((v_k + V(1)) * v_pitch)), (v_c + (v_fs * V(1.4))), v_bb, (V(8) * v_u)}))));
            if(v_ok){
                break;
            }
        }
        if(V(!v_ok)){
            return V{};
        }
        V v_idx = ((v_cut[L"index"_k] | V(0)) + V(1));
        V v_slide = ((V(1) - v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.55))})})) * v_pitch);
        V v_a0 = (v_E[L"outCubic"_k]({v_clamp({(v_lt / V(0.3))})}) * v_o);
        for(V v_j = ((-v_k) - V(1)); V(v_j <= (v_k + V(1))); (v_j++)){
            verifyBudget();
            V v_num = (v_idx + v_j);
            if(V(v_num < V(1))){
                continue;
            }
            V v_d = ((v_j * v_pitch) + v_slide);
            V v_f = v_clamp({(V(1) - (V(std::abs((v_d).number())) / ((v_k + V(0.6)) * v_pitch)))});
            if(V(v_f <= V(0))){
                continue;
            }
            V v_cur = V(v_j == V(0));
            V v_al = ((v_cur ? V(1) : (V(0.55) * v_f)) * v_a0);
            V v_t = string(v_num).invoke(L"padStart"_k, {V(3), L"0"_v});
            if(v_vert){
                v_label({v_env, v_t, v_c, ((v_H / V(2)) + v_d), record({{L"size"_k, (v_fs * (v_cur ? V(1.05) : V(0.9)))}, {L"alpha"_k, v_al}, {L"align"_k, L"center"_v}, {L"color"_k, (v_cur ? v_sc[L"fg"_k] : v_sc[L"sub"_k])}})});
            }else{
                v_label({v_env, v_t, ((v_W / V(2)) + v_d), v_c, record({{L"size"_k, (v_fs * (v_cur ? V(1.05) : V(0.9)))}, {L"alpha"_k, v_al}, {L"align"_k, L"center"_v}, {L"color"_k, (v_cur ? v_sc[L"fg"_k] : v_sc[L"sub"_k])}})});
            }
        }
        V v_e = (v_E[L"outExpo"_k]({v_clamp({((v_lt - V(0.2)) / V(0.5))})}) * v_o);
        V v_lw = maximum({V(1.5), (V(2) * v_u)});
        V v_ac = v_accentOn({v_sc});
        if(V(v_e > V(0))){
            if(v_vert){
                V v_x = (v_c + (((V(v_c > (v_W / V(2))) ? (-V(1)) : V(1)) * v_fs) * V(1.5)));
                v_env.invoke(L"line"_k, {list({list({v_x, ((v_H / V(2)) - ((v_fs * V(0.8)) * v_e))}), list({v_x, ((v_H / V(2)) + ((v_fs * V(0.8)) * v_e))})}), v_ac, v_lw, V(1), V(false)});
            }else{
                V v_y = (v_c + (((V(v_c > (v_H / V(2))) ? (-V(1)) : V(1)) * v_fs) * V(1)));
                v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - ((v_fs * V(1.2)) * v_e)), v_y}), list({((v_W / V(2)) + ((v_fs * V(1.2)) * v_e)), v_y})}), v_ac, v_lw, V(1), V(false)});
            }
        }
        return {};
    })});
    v_decor({L"tzDotLeader"_v, record({{L"name"_k, L"リーダー罫"_v}, {L"en"_k, L"Dot Leader"_v}, {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})}, {L"ae"_k, L"leaders"_v}, {L"w"_k, V(1)}, {L"layer"_k, L"front"_v}}), formula([=](Arguments args200) mutable -> V {
        V v_env = args200[0];
        V v_bb = args200[1];
        V v_Pd = args200[2];
        V v_o = args200[3];
        V v_u = args200[4];
        V item201 = v_env;
        V v_W = item201[L"W"_k];
        V v_H = item201[L"H"_k];
        V v_sc = item201[L"sc"_k];
        V v_cut = v_env[L"cut"_k];
        V v_m = v_MG({v_env});
        V v_fs = v_FS({v_env});
        V v_lt = v_env[L"lt"_k];
        V v_cells = v_glyphCells({v_env, v_bb});
        V v_g1 = v_cells[(v_cells[L"length"_k] - V(1))];
        V v_g0 = v_cells[V(0)];
        V v_num = (((v_Pd[L"v"_k] | V(0)) % V(2)) ? (L"p."_v + string(((v_cut[L"index"_k] | V(0)) + V(1)))) : v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))}));
        V v_ns = (v_fs * V(1.25));
        V v_nw = v_tw({v_num, v_monoF({v_env}), v_ns, V(0.08)});
        V v_gap = ((V(14) * v_u) + (minimum({v_bwOf({v_bb}), v_bhOf({v_bb})}) * V(0.06)));
        auto* state_v_dir_1 = pool->make(V{});
        (*state_v_dir_1) = V(0);
        auto* state_v_xa_2 = pool->make(V{});
        (*state_v_xa_2) = V(0);
        auto* state_v_xb_3 = pool->make(V{});
        (*state_v_xb_3) = V(0);
        auto* state_v_y_4 = pool->make(V{});
        (*state_v_y_4) = V(0);
        V v_tryR = formula([=](Arguments ) mutable -> V {
            V v_a = (v_bb[L"x1"_k] + v_gap);
            V v_b = (((v_W - v_m) - v_nw) - (v_fs * V(0.7)));
            if(V((v_b - v_a) > (v_W * V(0.07)))){
                ((*state_v_dir_1) = V(1));
                ((*state_v_xa_2) = v_a);
                ((*state_v_xb_3) = v_b);
                ((*state_v_y_4) = (v_g1 ? (v_g1[L"y"_k] + (v_g1[L"h"_k] * V(0.3))) : (v_bb[L"y1"_k] - (v_bhOf({v_bb}) * V(0.2)))));
            }
            return {};
        });
        V v_tryL = formula([=](Arguments ) mutable -> V {
            V v_a = (v_bb[L"x0"_k] - v_gap);
            V v_b = ((v_m + v_nw) + (v_fs * V(0.7)));
            if(V((v_a - v_b) > (v_W * V(0.07)))){
                ((*state_v_dir_1) = (-V(1)));
                ((*state_v_xa_2) = v_a);
                ((*state_v_xb_3) = v_b);
                ((*state_v_y_4) = (v_g0 ? (v_g0[L"y"_k] + (v_g0[L"h"_k] * V(0.3))) : (v_bb[L"y0"_k] + (v_bhOf({v_bb}) * V(0.8)))));
            }
            return {};
        });
        if(V(v_Pd[L"right"_k] == V(false))){
            v_tryL({});
            if(V(!(*state_v_dir_1))){
                v_tryR({});
            }
        }else{
            v_tryR({});
            if(V(!(*state_v_dir_1))){
                v_tryL({});
            }
        }
        if(V(!(*state_v_dir_1))){
            return V{};
        }
        ((*state_v_y_4) = v_clamp({(*state_v_y_4), v_m, (v_H - v_m)}));
        V v_pitch = maximum({(v_fs * V(0.8)), (V(std::abs((((*state_v_xb_3) - (*state_v_xa_2))).number())) / V(90))});
        V v_cnt = maximum({V(1), V(std::floor(((V(std::abs((((*state_v_xb_3) - (*state_v_xa_2))).number())) / v_pitch)).number()))});
        V v_r = maximum({(V(1.3) * v_u), (v_fs * V(0.08))});
        V v_e = v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.1)) / V(0.8))})});
        V v_vis = V(std::floor(((v_cnt * v_e)).number()));
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = (V(0.8) * v_o));
        (v_ctx.at(L"fillStyle"_k) = v_sc[L"sub"_k]);
        v_ctx.invoke(L"beginPath"_k);
        for(V v_i = V(0); V(v_i <= v_vis); (v_i++)){
            verifyBudget();
            v_ctx.invoke(L"rect"_k, {(((*state_v_xa_2) + (((*state_v_dir_1) * v_i) * v_pitch)) - v_r), ((*state_v_y_4) - v_r), (v_r * V(2)), (v_r * V(2))});
        }
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        V v_a = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.75)) / V(0.3))})}) * v_o);
        if(V(v_a > V(0))){
            v_label({v_env, v_num, (V((*state_v_dir_1) > V(0)) ? (v_W - v_m) : v_m), ((*state_v_y_4) - (v_ns * V(0.12))), record({{L"size"_k, v_ns}, {L"alpha"_k, v_a}, {L"align"_k, (V((*state_v_dir_1) > V(0)) ? L"right"_v : L"left"_v)}, {L"color"_k, v_sc[L"fg"_k]}, {L"track"_k, V(0.08)}})});
        }
        return {};
    })});
    v_decor({L"tzEmBox"_v, record({{L"name"_k, L"仮想ボディ"_v}, {L"en"_k, L"Em Squares"_v}, {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})}, {L"ae"_k, L"grid"_v}, {L"w"_k, V(0.9)}, {L"layer"_k, L"front"_v}}), formula([=](Arguments args204) mutable -> V {
        V v_env = args204[0];
        V v_bb = args204[1];
        V v_Pd = args204[2];
        V v_o = args204[3];
        V v_u = args204[4];
        V item205 = v_env;
        V v_sc = item205[L"sc"_k];
        V v_lt = v_env[L"lt"_k];
        V v_cells = v_glyphCells({v_env, v_bb}).invoke(L"slice"_k, {V(0), V(34)});
        V v_lw = maximum({V(1), v_u});
        V v_fs = (v_FS({v_env}) * V(0.8));
        V v_pad = (V(1.02) + (((v_Pd[L"v"_k] | V(0)) % V(2)) * V(0.05)));
        v_cells.invoke(L"forEach"_k, {formula([&](Arguments args206) mutable -> V {
            V v_g = args206[0];
            V v_i = args206[1];
            V v_e = v_E[L"outExpo"_k]({v_clamp({(((v_lt - V(0.1)) - (v_i * V(0.035))) / V(0.6))})});
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_hw = ((v_g[L"w"_k] * v_pad) / V(2));
            V v_hh = ((v_g[L"h"_k] * v_pad) / V(2));
            V v_t = (maximum({(V(4) * v_u), (minimum({v_hw, v_hh}) * V(0.09))}) * v_e);
            v_env.invoke(L"polyPartial"_k, {v_rectPts({(v_g[L"x"_k] - v_hw), (v_g[L"y"_k] - v_hh), (v_g[L"x"_k] + v_hw), (v_g[L"y"_k] + v_hh)}), v_e, v_sc[L"sub"_k], v_lw, (V(0.6) * v_o), V(false)});
            v_env.invoke(L"line"_k, {list({list({v_g[L"x"_k], (v_g[L"y"_k] - v_hh)}), list({v_g[L"x"_k], ((v_g[L"y"_k] - v_hh) - v_t)})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_o), V(false)});
            v_env.invoke(L"line"_k, {list({list({v_g[L"x"_k], (v_g[L"y"_k] + v_hh)}), list({v_g[L"x"_k], ((v_g[L"y"_k] + v_hh) + v_t)})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_o), V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_g[L"x"_k] - v_hw), v_g[L"y"_k]}), list({((v_g[L"x"_k] - v_hw) + (v_t * V(0.6))), v_g[L"y"_k]})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_o), V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_g[L"x"_k] + v_hw), v_g[L"y"_k]}), list({((v_g[L"x"_k] + v_hw) - (v_t * V(0.6))), v_g[L"y"_k]})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_o), V(false)});
            return {};
        })});
        V v_g = v_cells[V(0)];
        if(v_g){
            V v_hh = ((v_g[L"h"_k] * v_pad) / V(2));
            V v_a = (v_E[L"outCubic"_k]({v_clamp({((v_lt - V(0.35)) / V(0.3))})}) * v_o);
            if(([&](V t)->V{return bool(t) ? V(((v_g[L"y"_k] - v_hh) - (v_fs * V(2.2))) > V(0)) : t;})(V(v_a > V(0)))){
                v_label({v_env, (L"EM "_v + string(round((maximum({v_g[L"w"_k], v_g[L"h"_k]}) / v_u)))), (v_g[L"x"_k] - ((v_g[L"w"_k] * v_pad) / V(2))), ((v_g[L"y"_k] - v_hh) - (v_fs * V(1.3))), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_a * V(0.9))}, {L"color"_k, (v_Pd[L"accent"_k] ? v_accentOn({v_sc}) : v_sc[L"sub"_k])}})});
            }
        }
        return {};
    })});
    v_decor({L"tzCornerNums"_v, record({{L"name"_k, L"四隅の数字"_v}, {L"en"_k, L"Corner Numerals"_v}, {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v, L"glitch"_v})}, {L"ae"_k, L"counter"_v}, {L"w"_k, V(1)}, {L"layer"_k, L"front"_v}, {L"subtle"_k, V(true)}}), formula([=](Arguments args207) mutable -> V {
        V v_env = args207[0];
        V v_bb = args207[1];
        V v_Pd = args207[2];
        V v_o = args207[3];
        V v_u = args207[4];
        V item208 = v_env;
        V v_W = item208[L"W"_k];
        V v_H = item208[L"H"_k];
        V v_sc = item208[L"sc"_k];
        V v_cut = v_env[L"cut"_k];
        V v_m = v_MG({v_env});
        V v_fs = v_FS({v_env});
        V v_lt = v_env[L"lt"_k];
        V v_items = list({list({V(0), V(0), (L"L."_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))})))}), list({V(1), V(0), root[L"fmtTime"_k]({(v_cut[L"start"_k] + minimum({v_lt, v_cut[L"dur"_k]}))})}), list({V(0), V(1), (L""_v + string(v_pad2({root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k]))})})) + L" CH"_v)}), list({V(1), V(1), string(((v_cut[L"index"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(3), L"0"_v})})});
        V v_two = V((v_Pd[L"n"_k] | V(0)) <= V(1));
        V v_lw = maximum({V(1), v_u});
        V v_ac = v_accentOn({v_sc});
        v_items.invoke(L"forEach"_k, {formula([&](Arguments args209) mutable -> V {
            V item210 = args209[0];
            V v_r = item210[0u];
            V v_b = item210[1u];
            V v_t = item210[2u];
            V v_i = args209[1];
            if(([&](V t)->V{return bool(t) ? (v_Pd[L"right"_k] ? V(v_r == v_b) : V(v_r != v_b)) : t;})(v_two)){
                return V{};
            }
            V v_x = (v_r ? (v_W - v_m) : v_m);
            V v_y = (v_b ? ((v_H - v_m) - (v_fs * V(0.5))) : (v_m + (v_fs * V(0.5))));
            V v_w = (v_tw({v_t, v_monoF({v_env}), v_fs}) + v_fs);
            if(v_hitBB({(v_r ? (v_x - v_w) : v_x), (v_y - (v_fs * V(1.6))), (v_r ? v_x : (v_x + v_w)), (v_y + (v_fs * V(1.6))), v_bb, (V(8) * v_u)})){
                return V{};
            }
            V v_e = (v_E[L"outExpo"_k]({v_clamp({((v_lt - (v_i * V(0.07))) / V(0.5))})}) * v_o);
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_yl = (v_y + (((v_b ? (-V(1)) : V(1)) * v_fs) * V(1.05)));
            V v_d = (v_r ? (-V(1)) : V(1));
            v_env.invoke(L"line"_k, {list({list({v_x, v_yl}), list({(v_x + (((v_d * v_fs) * V(2.6)) * v_e)), v_yl})}), (V(v_i == V(0)) ? v_ac : v_sc[L"sub"_k]), (V(v_i == V(0)) ? maximum({V(1.5), (V(2) * v_u)}) : v_lw), V(0.9), V(false)});
            V v_arr = flatten({v_t});
            V v_k = (V(v_i == V(1)) ? v_arr[L"length"_k] : V(std::ceil(((v_arr[L"length"_k] * v_clamp({(((v_lt - V(0.1)) - (v_i * V(0.07))) / V(0.35))}))).number())));
            if(V(v_k > V(0))){
                v_label({v_env, v_arr.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v}), v_x, v_y, record({{L"size"_k, v_fs}, {L"alpha"_k, (v_e * V(0.95))}, {L"align"_k, (v_r ? L"right"_v : L"left"_v)}, {L"color"_k, (V(v_i == V(1)) ? v_sc[L"fg"_k] : v_sc[L"sub"_k])}})});
            }
            return {};
        })});
        return {};
    })});
    v_decor({L"tzReadCaret"_v, record({{L"name"_k, L"読み位置"_v}, {L"en"_k, L"Reading Caret"_v}, {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"graphic"_v, L"emotional"_v})}, {L"ae"_k, L"arrows"_v}, {L"w"_k, V(1)}, {L"layer"_k, L"front"_v}}), formula([=](Arguments args211) mutable -> V {
        V v_env = args211[0];
        V v_bb = args211[1];
        V v_Pd = args211[2];
        V v_o = args211[3];
        V v_u = args211[4];
        V item212 = v_env;
        V v_W = item212[L"W"_k];
        V v_H = item212[L"H"_k];
        V v_sc = item212[L"sc"_k];
        V v_cut = v_env[L"cut"_k];
        V v_m = v_MG({v_env});
        V v_fs = (v_FS({v_env}) * V(0.88));
        V v_lt = v_env[L"lt"_k];
        V v_cells = v_glyphCells({v_env, v_bb});
        V v_n = v_cells[L"length"_k];
        if(V(!v_n)){
            return V{};
        }
        V v_vert = V(!V(!v_cells[L"vert"_k]));
        V v_ac = v_accentOn({v_sc});
        V v_f = (v_clamp({((v_lt - V(0.1)) / maximum({V(0.3), ((v_cut[L"dur"_k] * V(0.86)) - V(0.1))}))}) * v_n);
        V v_i = minimum({(v_n - V(1)), V(std::floor((v_f).number()))});
        V v_k = v_E[L"outCubic"_k]({v_clamp({((v_f - v_i) * V(3.5))})});
        V v_g = v_cells[v_i];
        V v_p = v_cells[maximum({V(0), (v_i - V(1))})];
        V v_t = v_clamp({((v_vert ? v_g[L"w"_k] : v_g[L"h"_k]) * V(0.1)), (V(7) * v_u), (V(14) * v_u)});
        V v_gap = ((V(8) * v_u) + v_t);
        V v_a = (v_E[L"outBack"_k]({v_clamp({(v_lt / V(0.35))}), V(1.8)}) * v_o);
        if(V(v_a <= V(0))){
            return V{};
        }
        V v_far = (v_vert ? V(V(std::abs(((v_g[L"x"_k] - v_p[L"x"_k])).number())) > (v_g[L"w"_k] * V(0.5))) : V(V(std::abs(((v_g[L"y"_k] - v_p[L"y"_k])).number())) > (v_g[L"h"_k] * V(0.5))));
        V v_kk = (v_far ? V(1) : v_k);
        if(V(!v_vert)){
            V v_x = v_lerp({v_p[L"x"_k], v_g[L"x"_k], v_kk});
            V v_y = (v_lerp({(v_p[L"y"_k] + (v_p[L"h"_k] / V(2))), (v_g[L"y"_k] + (v_g[L"h"_k] / V(2))), v_kk}) + v_gap);
            if(V((v_y + (v_t * V(2))) > (v_H - (v_m * V(0.4))))){
                return V{};
            }
            v_env.invoke(L"poly"_k, {list({list({v_x, v_y}), list({(v_x - v_t), (v_y + (v_t * V(1.7)))}), list({(v_x + v_t), (v_y + (v_t * V(1.7)))})}), v_ac, v_clamp({v_a}), V(false)});
            V v_row = v_cells.invoke(L"filter"_k, {formula([&](Arguments args213) mutable -> V {
                V v_c = args213[0];
                return V(V(std::abs(((v_c[L"y"_k] - v_g[L"y"_k])).number())) < (v_g[L"h"_k] * V(0.5)));
            })});
            V v_x0 = minimum(flatten({v_row.invoke(L"map"_k, {formula([&](Arguments args214) mutable -> V {
                V v_c = args214[0];
                return (v_c[L"x"_k] - (v_c[L"w"_k] / V(2)));
            })})}).items());
            V v_x1 = maximum(flatten({v_row.invoke(L"map"_k, {formula([&](Arguments args215) mutable -> V {
                V v_c = args215[0];
                return (v_c[L"x"_k] + (v_c[L"w"_k] / V(2)));
            })})}).items());
            v_env.invoke(L"line"_k, {list({list({v_x0, (v_y - (v_t * V(0.35)))}), list({v_lerp({v_x0, v_x1, v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.6))})})}), (v_y - (v_t * V(0.35)))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.5) * v_o), V(false)});
            if(V(((v_y + (v_t * V(1.7))) + (v_fs * V(1.6))) < (v_H - (v_m * V(0.4))))){
                v_label({v_env, (L""_v + string(v_pad2({(v_i + V(1))})) + L"/"_v + string(v_pad2({v_n}))), v_x, ((v_y + (v_t * V(1.7))) + (v_fs * V(0.95))), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_clamp({v_a}) * V(0.9))}, {L"align"_k, L"center"_v}, {L"track"_k, V(0.04)}})});
            }
        }else{
            V v_side = (V(((((v_g[L"x"_k] + (v_g[L"w"_k] / V(2))) + v_gap) + (v_t * V(2))) + (v_fs * V(3))) < (v_W - (v_m * V(0.4)))) ? V(1) : (-V(1)));
            V v_y = v_lerp({v_p[L"y"_k], v_g[L"y"_k], v_kk});
            V v_x = (v_lerp({v_p[L"x"_k], v_g[L"x"_k], v_kk}) + (v_side * ((v_g[L"w"_k] / V(2)) + v_gap)));
            v_env.invoke(L"poly"_k, {list({list({v_x, v_y}), list({(v_x + ((v_side * v_t) * V(1.7))), (v_y - v_t)}), list({(v_x + ((v_side * v_t) * V(1.7))), (v_y + v_t)})}), v_ac, v_clamp({v_a}), V(false)});
            v_label({v_env, (L""_v + string(v_pad2({(v_i + V(1))})) + L"/"_v + string(v_pad2({v_n}))), (v_x + (v_side * ((v_t * V(1.7)) + (v_fs * V(0.5))))), v_y, record({{L"size"_k, v_fs}, {L"alpha"_k, (v_clamp({v_a}) * V(0.9))}, {L"align"_k, (V(v_side > V(0)) ? L"left"_v : L"right"_v)}, {L"track"_k, V(0.04)}})});
        }
        return {};
    })});
    V v_wrap = formula([=](Arguments args216) mutable -> V {
        V v_v = args216[0];
        V v_md = args216[1];
        return (((v_v % v_md) + v_md) % v_md);
    });
    V v_inkA = formula([=](Arguments args217) mutable -> V {
        V v_c = args217[0];
        V v_a = args217[1];
        return root[L"rgba"_k]({v_c, (round((v_clamp({v_a}) * V(1000))) / V(1000))});
    });
    V v_bgRun = cache();
    V v_bgT = formula([=](Arguments args218) mutable -> V {
        V v_env = args218[0];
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
    V v_regB = formula([=](Arguments args219) mutable -> V {
        V v_key = args219[0];
        V v_d = args219[1];
        return root[L"register"_k]({L"bg"_v, v_key, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args220) mutable -> V {
                V v_env = args220[0];
                V v_Q = args220[1];
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup221{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_env, ([&](V t)->V{return bool(t) ? t : record();})(v_Q), v_ctx});
                }}
                return {};
            })}
        })}), v_P});
    });
    V v_bs = formula([=](Arguments args222) mutable -> V {
        V v_rng = args222[0];
        return v_rng.invoke(L"int"_k, {V(1), V(1000000000)});
    });
    v_regB({L"tzBgBaseGrid"_v, record({
        {L"name"_k, L"基線グリッド"_v},
        {L"en"_k, L"Baseline Grid"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args223) mutable -> V {
            V v_rng = args223[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"rows"_k, v_rng.invoke(L"int"_k, {V(22), V(30)})}, {L"every"_k, v_rng.invoke(L"pick"_k, {list({V(4), V(4), V(5)})})}, {L"drift"_k, ([&]()->V{V before79661=v_rng.invoke(L"range"_k, {V(5), V(10)});return before79661 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.135)})}, {L"nums"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"right"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args224) mutable -> V {
            V v_env = args224[0];
            V v_Q = args224[1];
            V v_ctx = args224[2];
            V item225 = v_env;
            V v_W = item225[L"W"_k];
            V v_H = item225[L"H"_k];
            V v_sc = item225[L"sc"_k];
            V v_M = minimum({v_W, v_H});
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.8))})});
            V v_rows = ([&](V t)->V{return bool(t) ? t : V(26);})(v_Q[L"rows"_k]);
            V v_every = ([&](V t)->V{return bool(t) ? t : V(4);})(v_Q[L"every"_k]);
            V v_k = (([&](V t)->V{return bool(t) ? t : V(0.12);})(v_Q[L"k"_k]) * v_e);
            V v_g = (maximum({v_W, v_H}) / v_rows);
            V v_scroll = (((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"drift"_k])) * v_M) / V(1080));
            V v_k0 = V(std::ceil((((-v_scroll) / v_g)).number()));
            V v_k1 = V(std::floor((((v_H - v_scroll) / v_g)).number()));
            V v_mx = (v_Q[L"right"_k] ? (v_W * V(0.92)) : (v_W * V(0.08)));
            V v_fs = maximum({V(9), (v_M * V(0.013))});
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_M * V(0.0014))}));
            V sourceentry226 = list({V(false), V(true)});
            for(V entry226 : sourceentry226.each()){
                verifyBudget();
                V v_strong = entry226;
                (v_ctx.at(L"strokeStyle"_k) = v_inkA({v_sc[L"fg"_k], (v_strong ? (v_k * V(1.8)) : v_k)}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = v_k0; ([&](V t)->V{return bool(t) ? V((v_i - v_k0) < V(80)) : t;})(V(v_i <= v_k1)); (v_i++)){
                    verifyBudget();
                    if(V(V(v_wrap({v_i, v_every}) == V(0)) != v_strong)){
                        continue;
                    }
                    V v_y = ((v_i * v_g) + v_scroll);
                    v_ctx.invoke(L"moveTo"_k, {V(0), v_y});
                    v_ctx.invoke(L"lineTo"_k, {(v_W * v_e), v_y});
                }
                v_ctx.invoke(L"stroke"_k);
            }
            (v_ctx.at(L"strokeStyle"_k) = v_inkA({v_sc[L"accent"_k], (v_k * V(2.4))}));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_mx, V(0)});
            v_ctx.invoke(L"lineTo"_k, {v_mx, (v_H * v_e)});
            v_ctx.invoke(L"stroke"_k);
            if(V(v_Q[L"nums"_k] != V(false))){
                (v_ctx.at(L"font"_k) = root[L"fontCSS"_k]({v_monoF({v_env}), v_fs}));
                (v_ctx.at(L"textBaseline"_k) = L"middle"_v);
                (v_ctx.at(L"textAlign"_k) = (v_Q[L"right"_k] ? L"left"_v : L"right"_v));
                (v_ctx.at(L"fillStyle"_k) = v_inkA({v_sc[L"fg"_k], (v_k * V(2.6))}));
                for(V v_i = v_k0; ([&](V t)->V{return bool(t) ? V((v_i - v_k0) < V(80)) : t;})(V(v_i <= v_k1)); (v_i++)){
                    verifyBudget();
                    if(v_wrap({v_i, v_every})){
                        continue;
                    }
                    v_ctx.invoke(L"fillText"_k, {v_pad2({v_wrap({(-v_i), V(100)})}), (v_mx + (((v_Q[L"right"_k] ? V(1) : (-V(1))) * v_fs) * V(0.7))), (((v_i * v_g) + v_scroll) - (v_fs * V(0.9)))});
                }
            }
            return {};
        })}
    })});
    v_regB({L"tzBgNumField"_v, record({
        {L"name"_k, L"数字の野"_v},
        {L"en"_k, L"Numeral Field"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"glitch"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args227) mutable -> V {
            V v_rng = args227[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"fs"_k, v_rng.invoke(L"range"_k, {V(0.016), V(0.021)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.075), V(0.1)})}, {L"rate"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.5)})}, {L"band"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"draw"_k, formula([=](Arguments args228) mutable -> V {
            V v_env = args228[0];
            V v_Q = args228[1];
            V v_ctx = args228[2];
            V item229 = v_env;
            V v_W = item229[L"W"_k];
            V v_H = item229[L"H"_k];
            V v_sc = item229[L"sc"_k];
            V v_M = minimum({v_W, v_H});
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.8))})});
            V v_t = v_env[L"t"_k];
            V v_fs = (v_M * ([&](V t)->V{return bool(t) ? t : V(0.018);})(v_Q[L"fs"_k]));
            V v_rh = (v_fs * V(2.5));
            V v_k = (([&](V t)->V{return bool(t) ? t : V(0.085);})(v_Q[L"k"_k]) * v_e);
            (v_ctx.at(L"font"_k) = root[L"fontCSS"_k]({v_monoF({v_env}), v_fs}));
            (v_ctx.at(L"textBaseline"_k) = L"middle"_v);
            (v_ctx.at(L"textAlign"_k) = L"left"_v);
            V v_cw = maximum({(v_fs * V(1.2)), v_ctx.invoke(L"measureText"_k, {L"00  "_v})[L"width"_k]});
            V v_cols = minimum({V(64), (V(std::ceil(((v_W / v_cw)).number())) + V(1))});
            V v_rows = minimum({V(60), (V(std::ceil(((v_H / v_rh)).number())) + V(1))});
            V v_rate = ([&](V t)->V{return bool(t) ? t : V(0.3);})(v_Q[L"rate"_k]);
            V v_hot = (V(v_Q[L"band"_k] != V(false)) ? (V(std::floor((((v_t * V(0.4)) + (root[L"r"_k]({v_s, V(7)}) * v_rows))).number())) % v_rows) : (-V(1)));
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                V v_str = L""_v;
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_ph = V(std::floor(((((v_t * v_rate) * (V(0.2) + (V(1.8) * root[L"r"_k]({v_s, v_i, v_j, V(9)})))) + (root[L"r"_k]({v_s, v_i, v_j, V(3)}) * V(10)))).number()));
                    V v_v = (root[L"h"_k]({v_s, v_i, v_j, v_ph}) % V(100));
                    (v_str += (((V(v_v < V(10)) ? L"0"_v : L""_v) + v_v) + L"  "_v));
                }
                (v_ctx.at(L"fillStyle"_k) = v_inkA({v_sc[L"fg"_k], (V(v_j == v_hot) ? (v_k * V(2.1)) : (v_k * (V(0.75) + (V(0.5) * root[L"r"_k]({v_s, v_j, V(5)})))))}));
                v_ctx.invoke(L"fillText"_k, {v_str, ((v_fs * V(0.6)) - (((v_j % V(2)) * v_cw) * V(0.5))), ((v_j + V(0.5)) * v_rh)});
            }
            return {};
        })}
    })});
    v_regB({L"tzBgColumns"_v, record({
        {L"name"_k, L"段組ガイド"_v},
        {L"en"_k, L"Column Guides"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args230) mutable -> V {
            V v_rng = args230[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"cols"_k, v_rng.invoke(L"pick"_k, {list({V(4), V(6), V(6), V(8)})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.05)})}, {L"step"_k, v_rng.invoke(L"range"_k, {V(1.8), V(2.8)})}, {L"nums"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"fill"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"draw"_k, formula([=](Arguments args231) mutable -> V {
            V v_env = args231[0];
            V v_Q = args231[1];
            V v_ctx = args231[2];
            V item232 = v_env;
            V v_W = item232[L"W"_k];
            V v_H = item232[L"H"_k];
            V v_sc = item232[L"sc"_k];
            V v_M = minimum({v_W, v_H});
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.9))})});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.042);})(v_Q[L"k"_k]);
            V v_n = (V(v_W < v_H) ? maximum({V(3), round((([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"cols"_k]) / V(2)))}) : ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"cols"_k]));
            V v_mx = (v_W * V(0.05));
            V v_gut = (v_M * V(0.016));
            V v_cw = (((v_W - (v_mx * V(2))) - ((v_n - V(1)) * v_gut)) / v_n);
            V v_y0 = (v_H * V(0.045));
            V v_y1 = (v_H * V(0.955));
            V v_fs = maximum({V(9), (v_M * V(0.011))});
            V v_f = (v_env[L"t"_k] / ([&](V t)->V{return bool(t) ? t : V(2.2);})(v_Q[L"step"_k]));
            V v_act = (V(std::floor((v_f).number())) % v_n);
            V v_pulse = V(std::sin(((V(3.141592653589793) * (v_f % V(1)))).number()));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_M * V(0.001))}));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x = (v_mx + (v_i * (v_cw + v_gut)));
                V v_a = ((([&](V t)->V{return bool(t) ? V((v_i % V(2)) == V(0)) : t;})(V(v_Q[L"fill"_k] != V(false))) ? (v_k * V(0.55)) : V(0)) + (V(v_i == v_act) ? ((v_k * V(0.9)) * v_pulse) : V(0)));
                if(V(v_a > V(0))){
                    (v_ctx.at(L"fillStyle"_k) = v_inkA({v_sc[L"fg"_k], (v_a * v_e)}));
                    v_ctx.invoke(L"fillRect"_k, {v_x, v_y0, v_cw, ((v_y1 - v_y0) * v_e)});
                }
            }
            (v_ctx.at(L"strokeStyle"_k) = v_inkA({v_sc[L"fg"_k], ((v_k * V(2.2)) * v_e)}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x = (v_mx + (v_i * (v_cw + v_gut)));
                v_ctx.invoke(L"moveTo"_k, {v_x, v_y0});
                v_ctx.invoke(L"lineTo"_k, {v_x, (v_y0 + ((v_y1 - v_y0) * v_e))});
                v_ctx.invoke(L"moveTo"_k, {(v_x + v_cw), v_y0});
                v_ctx.invoke(L"lineTo"_k, {(v_x + v_cw), (v_y0 + ((v_y1 - v_y0) * v_e))});
            }
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"strokeStyle"_k) = v_inkA({v_sc[L"accent"_k], ((v_k * V(2.6)) * v_e)}));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {V(0), v_y0});
            v_ctx.invoke(L"lineTo"_k, {(v_W * v_e), v_y0});
            v_ctx.invoke(L"moveTo"_k, {v_W, v_y1});
            v_ctx.invoke(L"lineTo"_k, {(v_W - (v_W * v_e)), v_y1});
            v_ctx.invoke(L"stroke"_k);
            if(V(v_Q[L"nums"_k] != V(false))){
                (v_ctx.at(L"font"_k) = root[L"fontCSS"_k]({v_monoF({v_env}), v_fs}));
                (v_ctx.at(L"textBaseline"_k) = L"middle"_v);
                (v_ctx.at(L"textAlign"_k) = L"left"_v);
                (v_ctx.at(L"fillStyle"_k) = v_inkA({v_sc[L"fg"_k], ((v_k * V(4)) * v_e)}));
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    v_ctx.invoke(L"fillText"_k, {v_pad2({(v_i + V(1))}), ((v_mx + (v_i * (v_cw + v_gut))) + (v_fs * V(0.4))), (v_y0 + (v_fs * V(1.1)))});
                }
            }
            return {};
        })}
    })});
    v_regB({L"tzBgBigDigits"_v, record({
        {L"name"_k, L"淡い大数字"_v},
        {L"en"_k, L"Pale Counter"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args233) mutable -> V {
            V v_rng = args233[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"font"_k, v_rng.invoke(L"pick"_k, {list({L"display"_v, L"mono"_v, L"serif"_v})})}, {L"outline"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.055), V(0.08)})}, {L"what"_k, v_rng.invoke(L"pick"_k, {list({L"line"_v, L"line"_v, L"sec"_v})})}, {L"low"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"draw"_k, formula([=](Arguments args234) mutable -> V {
            V v_env = args234[0];
            V v_Q = args234[1];
            V item235 = v_env;
            V v_W = item235[L"W"_k];
            V v_H = item235[L"H"_k];
            V v_sc = item235[L"sc"_k];
            V v_cut = ([&](V t)->V{return bool(t) ? t : record();})(v_env[L"cut"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.065);})(v_Q[L"k"_k]);
            V v_side = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"side"_k]);
            V v_sec = V(v_Q[L"what"_k] == L"sec"_v);
            V v_tb = v_bgT({v_env});
            V v_txt = (v_sec ? v_pad2({(V(std::floor((v_env[L"t"_k]).number())) % V(100))}) : v_pad2({(((v_cut[L"line"_k] | V(0)) + V(1)) % V(100))}));
            V v_font = (V(v_Q[L"font"_k] == L"mono"_v) ? v_monoF({v_env}) : root[L"fontsOf"_k]({v_env[L"st"_k], list({([&](V t)->V{return bool(t) ? t : L"display"_v;})(v_Q[L"font"_k])})})[V(0)]);
            V v_size = (maximum({v_W, v_H}) * V(0.6));
            V v_e0 = v_E[L"outCubic"_k]({v_clamp({(v_tb / V(0.7))})});
            V v_roll = (v_sec ? (V(1) - v_E[L"outExpo"_k]({v_clamp({((v_env[L"t"_k] % V(1)) / V(0.4))})})) : (V(1) - v_E[L"outExpo"_k]({v_clamp({(v_tb / V(0.8))})})));
            V v_it = record({{L"text"_k, v_txt}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + ((v_side * v_W) * V(0.2)))}, {L"y"_k, ((v_H * (V(v_Q[L"low"_k] != V(false)) ? V(0.62) : V(0.4))) + ((v_roll * v_size) * (v_sec ? V(0.05) : V(0.16))))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_k * v_e0)}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}});
            if(V(v_Q[L"outline"_k] != V(false))){
                assign({v_it, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(2), (v_size * V(0.004))})}, {L"strokeColor"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (minimum({V(0.24), (v_k * V(2.4))}) * v_e0)}})});
            }
            v_env.invoke(L"draw"_k, {v_it});
            return {};
        })}
    })});
    v_regB({L"tzBgGlyphField"_v, record({
        {L"name"_k, L"字の地紋"_v},
        {L"en"_k, L"Glyph Field"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args236) mutable -> V {
            V v_rng = args236[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"fs"_k, v_rng.invoke(L"range"_k, {V(0.03), V(0.042)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.085)})}, {L"v"_k, v_rng.invoke(L"range"_k, {V(8), V(16)})}, {L"font"_k, v_rng.invoke(L"pick"_k, {list({L"body"_v, L"serif"_v, L"body"_v})})}});
        })},
        {L"draw"_k, formula([=](Arguments args237) mutable -> V {
            V v_env = args237[0];
            V v_Q = args237[1];
            V v_ctx = args237[2];
            V item238 = v_env;
            V v_W = item238[L"W"_k];
            V v_H = item238[L"H"_k];
            V v_sc = item238[L"sc"_k];
            V v_M = minimum({v_W, v_H});
            V v_cut = ([&](V t)->V{return bool(t) ? t : record();})(v_env[L"cut"_k]);
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.9))})});
            V v_arr = flatten({v_clean({([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k]))})}).invoke(L"filter"_k, {formula([&](Arguments args239) mutable -> V {
                V v_c = args239[0];
                return V(!root[L"isPunct"_k]({v_c}));
            })}).invoke(L"slice"_k, {V(0), V(24)});
            if(V(!v_arr[L"length"_k])){
                return V{};
            }
            V v_fs = (v_M * ([&](V t)->V{return bool(t) ? t : V(0.036);})(v_Q[L"fs"_k]));
            V v_rowH = (v_fs * V(2.3));
            V v_font = root[L"fontsOf"_k]({v_env[L"st"_k], list({([&](V t)->V{return bool(t) ? t : L"body"_v;})(v_Q[L"font"_k])})})[V(0)];
            (v_ctx.at(L"font"_k) = root[L"fontCSS"_k]({v_font, v_fs}));
            (v_ctx.at(L"textBaseline"_k) = L"middle"_v);
            (v_ctx.at(L"textAlign"_k) = L"left"_v);
            V v_unit = (v_arr.invoke(L"join"_k, {L"　"_v}) + L"　"_v);
            V v_per = maximum({v_fs, v_ctx.invoke(L"measureText"_k, {v_unit})[L"width"_k]});
            V v_str = v_unit.invoke(L"repeat"_k, {minimum({V(40), (V(std::ceil(((v_W / v_per)).number())) + V(2))})});
            V v_rows = minimum({V(48), (V(std::ceil(((v_H / v_rowH)).number())) + V(1))});
            V v_v = ((([&](V t)->V{return bool(t) ? t : V(12);})(v_Q[L"v"_k]) * v_M) / V(1080));
            (v_ctx.at(L"fillStyle"_k) = v_inkA({v_sc[L"fg"_k], (([&](V t)->V{return bool(t) ? t : V(0.07);})(v_Q[L"k"_k]) * v_e)}));
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                V v_off = v_wrap({((((v_env[L"t"_k] * v_v) * ((v_j % V(2)) ? V(1) : (-V(1)))) + ((v_j * v_fs) * V(1.37))) + (root[L"r"_k]({([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]), v_j}) * v_per)), v_per});
                v_ctx.invoke(L"fillText"_k, {v_str, (v_off - v_per), ((v_j + V(0.5)) * v_rowH)});
            }
            return {};
        })}
    })});
    v_regB({L"tzBgRules"_v, record({
        {L"name"_k, L"罫線の呼吸"_v},
        {L"en"_k, L"Breathing Rules"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args240) mutable -> V {
            V v_rng = args240[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(6), V(9)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.12), V(0.16)})}});
        })},
        {L"draw"_k, formula([=](Arguments args241) mutable -> V {
            V v_env = args241[0];
            V v_Q = args241[1];
            V v_ctx = args241[2];
            V item242 = v_env;
            V v_W = item242[L"W"_k];
            V v_H = item242[L"H"_k];
            V v_sc = item242[L"sc"_k];
            V v_M = minimum({v_W, v_H});
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_n = ([&](V t)->V{return bool(t) ? t : V(7);})(v_Q[L"n"_k]);
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_bgT({v_env}) / V(1.1))})});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_Q[L"k"_k]);
            V v_u = (v_M / V(1080));
            V v_lw = maximum({V(1), (v_u * V(1.5))});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_y = ((v_H * (V(0.07) + ((V(0.86) * (v_i + V(0.5))) / v_n))) + ((root[L"rs"_k]({v_s, v_i, V(1)}) * v_H) * V(0.025)));
                V v_kind = (root[L"h"_k]({v_s, v_i, V(2)}) % V(4));
                V v_fromL = V(root[L"r"_k]({v_s, v_i, V(3)}) < V(0.5));
                V v_len = ((v_W * (V(0.22) + (V(0.62) * (V(0.5) + (V(0.5) * V(std::sin((((v_env[L"t"_k] * (V(0.12) + (V(0.2) * root[L"r"_k]({v_s, v_i, V(4)})))) + (root[L"r"_k]({v_s, v_i, V(5)}) * root[L"TAU"_k]))).number()))))))) * v_e);
                V v_xa = (v_fromL ? V(0) : v_W);
                V v_xb = (v_fromL ? v_len : (v_W - v_len));
                (v_ctx.at(L"strokeStyle"_k) = v_inkA({(V(v_i == (v_s % v_n)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), v_k}));
                v_ctx.invoke(L"setLineDash"_k, {list({})});
                V v_seg = formula([=](Arguments args243) mutable -> V {
                    V v_dy = args243[0];
                    V v_w = args243[1];
                    (v_ctx.at(L"lineWidth"_k) = v_w);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {v_xa, (v_y + v_dy)});
                    v_ctx.invoke(L"lineTo"_k, {v_xb, (v_y + v_dy)});
                    v_ctx.invoke(L"stroke"_k);
                    return {};
                });
                if(V(v_kind == V(0))){
                    v_seg({V(0), v_lw});
                }else{
                    if(V(v_kind == V(1))){
                        v_seg({((-V(3)) * v_u), v_lw});
                        v_seg({(V(3) * v_u), v_lw});
                    }else{
                        if(V(v_kind == V(2))){
                            v_seg({((-V(3.5)) * v_u), (v_lw * V(3.2))});
                            v_seg({(V(3.5) * v_u), v_lw});
                        }else{
                            v_ctx.invoke(L"setLineDash"_k, {list({(v_lw * V(1.6)), (v_lw * V(4.5))})});
                            v_seg({V(0), (v_lw * V(1.6))});
                            v_ctx.invoke(L"setLineDash"_k, {list({})});
                        }
                    }
                }
                (v_ctx.at(L"lineWidth"_k) = v_lw);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {v_xb, (v_y - (V(7) * v_u))});
                v_ctx.invoke(L"lineTo"_k, {v_xb, (v_y + (V(7) * v_u))});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
}
}
