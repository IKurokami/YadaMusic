// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_typo1
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_typo1(V root){
    V v_groupLines = formula([=](Arguments args1) mutable -> V {
        V v_units = args1[0];
        V v_L = args1[1];
        V v_lens = v_units.invoke(L"map"_k, {formula([&](Arguments args2) mutable -> V {
            V v_u = args2[0];
            return root[L"glyphCount"_k]({v_u});
        })});
        V v_tot = v_lens.invoke(L"reduce"_k, {formula([&](Arguments args3) mutable -> V {
            V v_a = args3[0];
            V v_b = args3[1];
            return (v_a + v_b);
        }), V(0)});
        V v_out = list({});
        V v_cur = L""_v;
        V v_cl = V(0);
        V v_acc = V(0);
        v_units.invoke(L"forEach"_k, {formula([&](Arguments args4) mutable -> V {
            V v_u = args4[0];
            V v_i = args4[1];
            (v_cur += v_u);
            (v_cl += v_lens[v_i]);
            (v_acc += v_lens[v_i]);
            V v_target = ((v_tot * (v_out[L"length"_k] + V(1))) / v_L);
            if(([&](V t)->V{return bool(t) ? V(v_i < (v_units[L"length"_k] - V(1))) : t;})(([&](V t)->V{return bool(t) ? V(v_acc >= (v_target - (v_lens[v_i] * V(0.4)))) : t;})(V(v_out[L"length"_k] < (v_L - V(1)))))){
                v_out.invoke(L"push"_k, {v_cur.invoke(L"trim"_k)});
                (v_cur = L""_v);
                (v_cl = V(0));
            }
            return {};
        })});
        if(v_cur.invoke(L"trim"_k)){
            v_out.invoke(L"push"_k, {v_cur.invoke(L"trim"_k)});
        }
        return v_out;
    });
    V v_E = root[L"E"_k];
    V v_P = L"typo"_v;
    V v_SET = L"typo"_v;
    V v_reg = formula([=](Arguments args5) mutable -> V {
        V v_key = args5[0];
        V v_def = args5[1];
        return root[L"register"_k]({L"layout"_v, v_key, assign({record({{L"set"_k, v_SET}}), v_def}), v_P});
    });
    V v_clean = formula([=](Arguments args6) mutable -> V {
        V v_t = args6[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_slotsOf = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s　]+", L"g"), L" "_v})});
    });
    V v_isSp = formula([=](Arguments args8) mutable -> V {
        V v_c = args8[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
    });
    V v_fontsOf = formula([=](Arguments args9) mutable -> V {
        V v_st = args9[0];
        V v_roles = args9[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_monoF = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_bodyF = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_inE = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        V v_d = fallback(args12[1], V(0.35));
        V v_delay = fallback(args12[2], V(0));
        return v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_outK = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_pad2 = formula([=](Arguments args14) mutable -> V {
        V v_n = args14[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_hair = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        return maximum({V(1), (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.0014))});
    });
    V v_bbRect = formula([=](Arguments args16) mutable -> V {
        V v_x0 = args16[0];
        V v_y0 = args16[1];
        V v_x1 = args16[2];
        V v_y1 = args16[3];
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"boxes"_k, list({})}});
    });
    V v_U = root[L"unionBB"_k];
    V v_romaOf = formula([=](Arguments args17) mutable -> V {
        V v_t = args17[0];
        V v_c = v_clean({v_t});
        if(V(!regex(L"[ぁ-ヿ]", L"").invoke(L"test"_k, {v_c}))){
            return V(nullptr);
        }
        V v_r = root[L"romaji"_k]({v_c});
        return (v_r ? v_r.invoke(L"toUpperCase"_k) : V(nullptr));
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
            v_out.invoke(L"push"_k, {record({{L"ch"_k, v_g[L"ch"_k]}, {L"x"_k, (v_it[L"x"_k] + (v_g[L"x"_k] * v_sx))}, {L"y"_k, (v_it[L"y"_k] + (v_g[L"y"_k] * v_sy))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}, {L"li"_k, v_g[L"li"_k]}, {L"ci"_k, v_g[L"ci"_k]}, {L"i"_k, v_out[L"length"_k]}})});
        }
        return v_out;
    });
    V v_keyIndex = formula([=](Arguments args24) mutable -> V {
        V v_arr = args24[0];
        V v_mode = args24[1];
        V v_ok = formula([=](Arguments args25) mutable -> V {
            V v_c = args25[0];
            return ([&](V t)->V{return bool(t) ? V(!root[L"isSmallKana"_k]({v_c})) : t;})(([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(([&](V t)->V{return bool(t) ? V(!v_isSp({v_c})) : t;})(v_c)));
        });
        if(V(v_mode == L"mid"_v)){
            V v_mid = V(std::floor((((v_arr[L"length"_k] - V(1)) / V(2))).number()));
            for(V v_d = V(0); V(v_d < v_arr[L"length"_k]); (v_d++)){
                verifyBudget();
                if(v_ok({v_arr[(v_mid + v_d)]})){
                    return (v_mid + v_d);
                }
                if(v_ok({v_arr[(v_mid - v_d)]})){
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
            if(v_ok({v_arr[v_i]})){
                return v_i;
            }
        }
        return V(0);
    });
    V v_onCol = formula([=](Arguments args26) mutable -> V {
        V v_sc = args26[0];
        V v_fill = args26[1];
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry27 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"sub"_k]});
        for(V entry27 : sourceentry27.each()){
            verifyBudget();
            V v_c = entry27;
            if(([&](V t)->V{return bool(t) ? t : V(v_c == v_fill);})(V(!v_c))){
                continue;
            }
            V v_k = root[L"contrast"_k]({v_c, v_fill});
            if(V(v_k > v_bv)){
                (v_bv = v_k);
                (v_best = v_c);
            }
        }
        return (V(v_bv >= V(2.4)) ? v_best : (V(root[L"lum"_k]({v_fill}) > V(0.5)) ? L"#111111"_v : L"#FFFFFF"_v));
    });
    V v_plateCol = formula([=](Arguments args28) mutable -> V {
        V v_sc = args28[0];
        V v_pref = args28[1];
        V sourceentry29 = v_pref;
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V v_c = entry29;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.6)) : t;})(v_c)){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_accentOn = formula([=](Arguments args30) mutable -> V {
        V v_sc = args30[0];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.8)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
    });
    V v_label = formula([=](Arguments args31) mutable -> V {
        V v_env = args31[0];
        V v_text = args31[1];
        V v_x = args31[2];
        V v_y = args31[3];
        V v_o = fallback(args31[4], record());
        return v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_o[L"font"_k])}, {L"size"_k, ([&](V t)->V{return bool(t) ? t : root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.018)), V(11), V(22)});})(v_o[L"size"_k])}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"left"_v;})(v_o[L"align"_k])}, {L"track"_k, ([&](V t)->V{return t.present() ? t : V(0.12);})(v_o[L"track"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"sub"_k];})(v_o[L"color"_k])}, {L"alpha"_k, ([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k])}, {L"ghost"_k, V(false)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_o[L"extra"_k])})});
    });
    V v_isLatinT = formula([=](Arguments args32) mutable -> V {
        V v_t = args32[0];
        return ([&](V t)->V{return bool(t) ? V(!regex(L"[\\u3040-\\u30ff\\u3400-\\u9fff\\uff00-\\uffef]", L"").invoke(L"test"_k, {v_t})) : t;})(regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_t}));
    });
    V v_labelSize = formula([=](Arguments args33) mutable -> V {
        V v_env = args33[0];
        return root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.018)), V(11), V(22)});
    });
    v_reg({L"tyKeySplit"_v, record({
        {L"name"_k, L"大字挟み"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"mixed"_v},
        {L"w"_k, V(1.1)},
        {L"emph"_k, V(1.4)},
        {L"fits"_k, formula([=](Arguments args34) mutable -> V {
            V v_n = args34[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args35) mutable -> V {
            V v_rng = args35[0];
            V v_cut = args35[1];
            V v_st = args35[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fs"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"kanji"_v, L"kanji"_v, L"mid"_v})})}, {L"big"_k, v_rng.invoke(L"pick"_k, {list({L"fill"_v, L"fill"_v, L"accent"_v, L"outline"_v})})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args36) mutable -> V {
            V v_env = args36[0];
            V item37 = v_env;
            V v_W = item37[L"W"_k];
            V v_H = item37[L"H"_k];
            V v_sc = item37[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_arr = v_slotsOf({v_cut[L"text"_k]});
            V v_ki = v_keyIndex({v_arr, v_Pm[L"mode"_k]});
            V v_key = ([&](V t)->V{return bool(t) ? t : L"?"_v;})(v_arr[v_ki]);
            V v_before = v_arr.invoke(L"slice"_k, {V(0), v_ki}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k);
            V v_after = v_arr.invoke(L"slice"_k, {(v_ki + V(1))}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k);
            if(v_isLatinT({v_cut[L"text"_k]})){
                V v_ws = string(v_cut[L"text"_k]).invoke(L"trim"_k).invoke(L"split"_k, {regex(L"\\s+", L"")});
                V v_wi = V(0);
                v_ws.invoke(L"forEach"_k, {formula([&](Arguments args38) mutable -> V {
                    V v_w = args38[0];
                    V v_i = args38[1];
                    if(V(v_w[L"length"_k] > v_ws[v_wi][L"length"_k])){
                        (v_wi = v_i);
                    }
                    return {};
                })});
                (v_key = v_ws[v_wi]);
                (v_before = v_ws.invoke(L"slice"_k, {V(0), v_wi}).invoke(L"join"_k, {L" "_v}));
                (v_after = v_ws.invoke(L"slice"_k, {(v_wi + V(1))}).invoke(L"join"_k, {L" "_v}));
                (v_ki = (v_ws.invoke(L"slice"_k, {V(0), v_wi}).invoke(L"join"_k, {L" "_v})[L"length"_k] + (v_wi ? V(1) : V(0))));
            }
            V v_bigS = (v_port ? minimum({(v_W * V(0.66)), (v_H * V(0.36))}) : minimum({(v_H * V(0.64)), (v_W * V(0.34))}));
            (v_bigS = minimum({v_bigS, root[L"fitSize"_k]({v_key, v_Pm[L"font"_k], (v_port ? (v_W * V(0.84)) : (v_W * V(0.5))), V(1000000)})}));
            V v_bw = root[L"measure"_k]({record({{L"text"_k, v_key}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_bigS}})})[L"w"_k];
            V v_gap = (v_bigS * V(0.12));
            V v_per = (v_port ? V(6) : V(5));
            V v_bt = (v_before ? v_splitL({v_before, v_per}) : L""_v);
            V v_at = (v_after ? v_splitL({v_after, v_per}) : L""_v);
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.2)}});
            V v_ss;
            if(v_port){
                V v_avail = ((((v_H * V(0.86)) - v_bigS) / V(2)) - v_gap);
                (v_ss = minimum({(v_bt ? root[L"fitSize"_k]({v_bt, v_Pm[L"fs"_k], (v_W * V(0.84)), v_avail, v_o}) : V(1000000000)), (v_at ? root[L"fitSize"_k]({v_at, v_Pm[L"fs"_k], (v_W * V(0.84)), v_avail, v_o}) : V(1000000000)), (v_bigS * V(0.3))}));
            }else{
                V v_side = ((((v_W * V(0.9)) - v_bw) - (v_gap * V(2))) / ([&](V t)->V{return bool(t) ? t : V(1);})(((v_bt ? V(1) : V(0)) + (v_at ? V(1) : V(0)))));
                (v_ss = minimum({(v_bt ? root[L"fitSize"_k]({v_bt, v_Pm[L"fs"_k], v_side, (v_bigS * V(0.62)), v_o}) : V(1000000000)), (v_at ? root[L"fitSize"_k]({v_at, v_Pm[L"fs"_k], v_side, (v_bigS * V(0.62)), v_o}) : V(1000000000)), (v_bigS * V(0.3))}));
            }
            V v_mB = (v_bt ? root[L"measure"_k]({assign({record({{L"text"_k, v_bt}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_ss}}), v_o})}) : record({{L"w"_k, V(0)}, {L"h"_k, V(0)}}));
            V v_mA = (v_at ? root[L"measure"_k]({assign({record({{L"text"_k, v_at}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_ss}}), v_o})}) : record({{L"w"_k, V(0)}, {L"h"_k, V(0)}}));
            V v_bx;
            V v_by;
            V v_itB = V(nullptr);
            V v_itA = V(nullptr);
            V v_bigTop = formula([=,&v_by](Arguments ) mutable -> V {
                return (v_by - (v_bigS * V(0.46)));
            });
            V v_bigBot = formula([=,&v_by](Arguments ) mutable -> V {
                return (v_by + (v_bigS * V(0.46)));
            });
            if(V(!v_port)){
                V v_tot = (((v_bt ? (v_mB[L"w"_k] + v_gap) : V(0)) + v_bw) + (v_at ? (v_mA[L"w"_k] + v_gap) : V(0)));
                V v_x0 = ((v_W / V(2)) - (v_tot / V(2)));
                (v_bx = ((v_x0 + (v_bt ? (v_mB[L"w"_k] + v_gap) : V(0))) + (v_bw / V(2))));
                (v_by = (v_H / V(2)));
                if(v_bt){
                    (v_itB = assign({record({{L"text"_k, v_bt}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_ss}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_bx - (v_bw / V(2))) - v_gap)}, {L"y"_k, (v_bigTop({}) + (v_mB[L"h"_k] / V(2)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}}), v_o}));
                }
                if(v_at){
                    (v_itA = assign({record({{L"text"_k, v_at}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_ss}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_bx + (v_bw / V(2))) + v_gap)}, {L"y"_k, (v_bigBot({}) - (v_mA[L"h"_k] / V(2)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(4)}}), v_o}));
                }
            }else{
                V v_tot = (((v_bt ? (v_mB[L"h"_k] + v_gap) : V(0)) + v_bigS) + (v_at ? (v_mA[L"h"_k] + v_gap) : V(0)));
                V v_y0 = ((v_H / V(2)) - (v_tot / V(2)));
                (v_bx = (v_W / V(2)));
                (v_by = ((v_y0 + (v_bt ? (v_mB[L"h"_k] + v_gap) : V(0))) + (v_bigS / V(2))));
                V v_L = ((v_W / V(2)) - (maximum({v_bw, v_mB[L"w"_k], v_mA[L"w"_k]}) / V(2)));
                V v_R = ((v_W / V(2)) + (maximum({v_bw, v_mB[L"w"_k], v_mA[L"w"_k]}) / V(2)));
                if(v_bt){
                    (v_itB = assign({record({{L"text"_k, v_bt}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_ss}, {L"align"_k, L"left"_v}, {L"x"_k, maximum({(v_W * V(0.08)), minimum({v_L, (v_bx - (v_bw / V(2)))})})}, {L"y"_k, (((v_by - (v_bigS / V(2))) - v_gap) - (v_mB[L"h"_k] / V(2)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}}), v_o}));
                }
                if(v_at){
                    (v_itA = assign({record({{L"text"_k, v_at}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_ss}, {L"align"_k, L"right"_v}, {L"x"_k, minimum({(v_W * V(0.92)), maximum({v_R, (v_bx + (v_bw / V(2)))})})}, {L"y"_k, (((v_by + (v_bigS / V(2))) + v_gap) + (v_mA[L"h"_k] / V(2)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(4)}}), v_o}));
                }
            }
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            if(v_Pm[L"rule"_k]){
                V v_e = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.2)) / V(0.6))})}) * v_out);
                if(([&](V t)->V{return bool(t) ? v_itB : t;})(V(v_e > V(0)))){
                    V v_y = (v_port ? ((v_itB[L"y"_k] + (v_mB[L"h"_k] / V(2))) + (v_gap * V(0.5))) : ((v_itB[L"y"_k] + (v_mB[L"h"_k] / V(2))) + (v_ss * V(0.35))));
                    V v_xa = (v_port ? v_itB[L"x"_k] : (v_itB[L"x"_k] - v_mB[L"w"_k]));
                    V v_xb = (v_port ? (v_itB[L"x"_k] + maximum({v_mB[L"w"_k], v_bw})) : (v_bx + (v_bw * V(0.5))));
                    v_env.invoke(L"line"_k, {list({list({v_xa, v_y}), list({root[L"lerp"_k]({v_xa, v_xb, v_e}), v_y})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                }
                if(([&](V t)->V{return bool(t) ? v_itA : t;})(V(v_e > V(0)))){
                    V v_y = (v_port ? ((v_itA[L"y"_k] - (v_mA[L"h"_k] / V(2))) - (v_gap * V(0.5))) : ((v_itA[L"y"_k] - (v_mA[L"h"_k] / V(2))) - (v_ss * V(0.35))));
                    V v_xb = (v_port ? v_itA[L"x"_k] : (v_itA[L"x"_k] + v_mA[L"w"_k]));
                    V v_xa = (v_port ? (v_itA[L"x"_k] - maximum({v_mA[L"w"_k], v_bw})) : (v_bx - (v_bw * V(0.5))));
                    v_env.invoke(L"line"_k, {list({list({v_xb, v_y}), list({root[L"lerp"_k]({v_xb, v_xa, v_e}), v_y})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                }
            }
            V v_big = record({{L"text"_k, v_key}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_bigS}, {L"x"_k, v_bx}, {L"y"_k, v_by}, {L"color"_k, (V(v_Pm[L"big"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, V(2)}});
            if(V(v_Pm[L"big"_k] == L"outline"_v)){
                assign({v_big, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.5), (v_bigS * V(0.014))})}, {L"strokeColor"_k, v_sc[L"fg"_k]}})});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, v_big});
            if(v_itB){
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_itB})}));
            }
            if(v_itA){
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_itA})}));
            }
            V v_la = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.3)) / V(0.3))})}) * v_out);
            V v_nG = v_arr.invoke(L"filter"_k, {formula([&](Arguments args41) mutable -> V {
                V v_c = args41[0];
                return V(!v_isSp({v_c}));
            })})[L"length"_k];
            V v_kiG = v_arr.invoke(L"slice"_k, {V(0), v_ki}).invoke(L"filter"_k, {formula([&](Arguments args42) mutable -> V {
                V v_c = args42[0];
                return V(!v_isSp({v_c}));
            })})[L"length"_k];
            if(V(v_la > V(0))){
                v_label({v_env, (L""_v + string(v_pad2({(v_kiG + V(1))})) + L" / "_v + string(v_pad2({v_nG}))), (v_port ? (v_bx - (v_bw / V(2))) : (v_bx - (v_bw / V(2)))), (v_by + (v_bigS * V(0.56))), record({{L"alpha"_k, v_la}, {L"size"_k, (v_labelSize({v_env}) * V(0.9))}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"tyCropGiant"_v, record({
        {L"name"_k, L"見切れ大文字"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"huge"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args43) mutable -> V {
            V v_n = args43[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args44) mutable -> V {
            V v_rng = args44[0];
            V v_cut = args44[1];
            V v_st = args44[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"fm"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"edge"_k, v_rng.invoke(L"pick"_k, {list({L"a"_v, L"b"_v})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"dim"_v, L"dim"_v, L"outline"_v})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args45) mutable -> V {
            V v_env = args45[0];
            V item46 = v_env;
            V v_W = item46[L"W"_k];
            V v_H = item46[L"H"_k];
            V v_sc = item46[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_u = root[L"clamp"_k]({(v_lt / maximum({V(0.5), v_cut[L"dur"_k]}))});
            V v_inG = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.8))})});
            V v_outG = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_lowEdge = V(v_Pm[L"edge"_k] == L"a"_v);
            V v_gi = record({{L"text"_k, (v_port ? v_clean({v_txt}) : v_txt)}, {L"font"_k, v_Pm[L"font"_k]}, {L"ghost"_k, V(false)}, {L"alpha"_k, V(1)}});
            if(V(!v_port)){
                V v_G = (v_H * V(0.66));
                assign({v_gi, record({{L"size"_k, v_G}, {L"x"_k, ((v_W / V(2)) + ((((V(0.5) - v_u) * v_W) * V(0.14)) * v_Pm[L"dir"_k]))}, {L"y"_k, ((v_lowEdge ? (v_H + (v_G * V(0.03))) : ((-v_G) * V(0.03))) + ((((v_lowEdge ? V(1) : (-V(1))) * ((V(1) - v_inG) + v_outG)) * v_G) * V(0.45)))}})});
            }else{
                V v_G = (v_W * V(0.62));
                assign({v_gi, record({{L"size"_k, v_G}, {L"vertical"_k, V(true)}, {L"x"_k, ((v_lowEdge ? (v_W + (v_G * V(0.03))) : ((-v_G) * V(0.03))) + ((((v_lowEdge ? V(1) : (-V(1))) * ((V(1) - v_inG) + v_outG)) * v_G) * V(0.45)))}, {L"y"_k, ((v_H / V(2)) + ((((V(0.5) - v_u) * v_H) * V(0.1)) * v_Pm[L"dir"_k]))}})});
            }
            if(V(v_Pm[L"style"_k] == L"outline"_v)){
                assign({v_gi, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.4), (v_gi[L"size"_k] * V(0.006))})}, {L"strokeColor"_k, v_sc[L"sub"_k]}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, V(0.65)}})});
            }else{
                (v_gi.at(L"color"_k) = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.16)}));
            }
            v_env.invoke(L"draw"_k, {v_gi});
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(10), V(6)});
            V v_o = record({{L"lead"_k, V(1.18)}, {L"track"_k, V(0.03)}});
            V v_it;
            if(V(!v_port)){
                V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"fm"_k], (v_W * V(0.74)), (v_H * V(0.34)), v_o}), (v_H * V(0.19))});
                (v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"fm"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.08))}, {L"y"_k, (v_lowEdge ? (v_H * V(0.38)) : (v_H * V(0.62)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
            }else{
                V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"fm"_k], (v_W * V(0.58)), (v_H * V(0.5)), v_o}), (v_W * V(0.2))});
                (v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"fm"_k]}, {L"size"_k, v_size}, {L"align"_k, (v_lowEdge ? L"left"_v : L"right"_v)}, {L"x"_k, (v_lowEdge ? (v_W * V(0.08)) : (v_W * V(0.92)))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
            }
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_m = root[L"measure"_k]({v_it});
            V v_la = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.2)) / V(0.35))})}) * v_outK({v_env}));
            V v_ls = v_labelSize({v_env});
            if(V(v_la > V(0))){
                V v_ty = ((v_it[L"y"_k] - (v_m[L"h"_k] / V(2))) - (v_ls * V(1.6)));
                V v_x0 = (V(v_it[L"align"_k] == L"right"_v) ? (v_it[L"x"_k] - v_m[L"w"_k]) : v_it[L"x"_k]);
                v_label({v_env, (L"No."_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))}))), v_x0, v_ty, record({{L"alpha"_k, v_la}, {L"color"_k, v_accentOn({v_sc})}})});
                v_env.invoke(L"line"_k, {list({list({(v_x0 + (v_ls * V(4))), v_ty}), list({((v_x0 + (v_ls * V(4))) + (minimum({v_m[L"w"_k], (v_W * V(0.3))}) * v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.25)) / V(0.5))})}))), v_ty})}), v_sc[L"sub"_k], v_hair({v_env}), (V(0.7) * v_la), V(false)});
            }
            return v_bb;
        })}
    })});
    v_reg({L"tyCross"_v, record({
        {L"name"_k, L"十字組"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"ae"_k, L"vcols"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args47) mutable -> V {
            V v_n = args47[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(11)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args48) mutable -> V {
            V v_rng = args48[0];
            V v_cut = args48[1];
            V v_st = args48[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"kanji"_v, L"mid"_v, L"mid"_v})})}, {L"rules"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"key"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"fg"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V item50 = v_env;
            V v_W = item50[L"W"_k];
            V v_H = item50[L"H"_k];
            V v_sc = item50[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_arr = v_slotsOf({v_cut[L"text"_k]});
            V v_n = v_arr[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_ki = v_keyIndex({v_arr, v_Pm[L"mode"_k]});
            V v_tr = V(0.08);
            V v_A = v_arr.invoke(L"slice"_k, {V(0), v_ki}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k);
            V v_K = v_arr[v_ki];
            V v_B = v_arr.invoke(L"slice"_k, {(v_ki + V(1))}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k);
            V v_w100 = formula([=](Arguments args51) mutable -> V {
                V v_s = args51[0];
                return (v_s ? root[L"measure"_k]({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}})})[L"w"_k] : V(0));
            });
            V v_h100 = formula([=](Arguments args52) mutable -> V {
                V v_s = args52[0];
                return (v_s ? root[L"measure"_k]({record({{L"text"_k, v_s}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}, {L"vertical"_k, V(true)}})})[L"h"_k] : V(0));
            });
            V v_kw = v_w100({v_K});
            V v_g100 = ((V(100) * v_tr) + V(6));
            V v_Lx = ((v_A ? (v_w100({v_A}) + v_g100) : V(0)) + (v_kw / V(2)));
            V v_Rx = ((v_B ? (v_w100({v_B}) + v_g100) : V(0)) + (v_kw / V(2)));
            V v_Ty = ((v_A ? (v_h100({v_A}) + v_g100) : V(0)) + V(50));
            V v_By = ((v_B ? (v_h100({v_B}) + v_g100) : V(0)) + V(50));
            V v_size = minimum({((v_W * V(0.86)) / ((v_Lx + v_Rx) / V(100))), ((v_H * V(0.86)) / ((v_Ty + v_By) / V(100))), (v_M * V(0.2))});
            V v_k = (v_size / V(100));
            V v_cx = ((v_W / V(2)) - (((v_Rx - v_Lx) * v_k) / V(2)));
            V v_cy = ((v_H / V(2)) - (((v_By - v_Ty) * v_k) / V(2)));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            if(v_Pm[L"rules"_k]){
                V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.7))})}) * v_out);
                if(V(v_e > V(0))){
                    v_env.invoke(L"line"_k, {list({list({(v_cx - (v_W * v_e)), v_cy}), list({(v_cx + (v_W * v_e)), v_cy})}), v_sc[L"sub"_k], v_lw, V(0.28), V(false)});
                    v_env.invoke(L"line"_k, {list({list({v_cx, (v_cy - (v_H * v_e))}), list({v_cx, (v_cy + (v_H * v_e))})}), v_sc[L"sub"_k], v_lw, V(0.28), V(false)});
                    v_env.invoke(L"circle"_k, {v_cx, v_cy, ((v_size * V(0.78)) * (V(0.6) + (V(0.4) * v_e))), V(nullptr), v_sc[L"sub"_k], v_lw, (V(0.5) * v_e), V(false)});
                }
            }
            V v_g = ((v_size * v_tr) + (V(6) * v_k));
            V v_base = record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_bb = V(nullptr);
            if(v_A){
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_A}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_cx - ((v_kw * v_k) / V(2))) - v_g)}, {L"y"_k, v_cy}, {L"mi"_k, V(0)}})})})}));
            }
            V v_kb = root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_K}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"color"_k, (V(v_Pm[L"key"_k] == L"accent"_v) ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, V(1)}})})});
            (v_bb = v_U({v_bb, v_kb}));
            if(v_B){
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_B}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_cx + ((v_kw * v_k) / V(2))) + v_g)}, {L"y"_k, v_cy}, {L"mi"_k, V(2)}})})})}));
            }
            if(v_A){
                V v_h = (v_h100({v_A}) * v_k);
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_A}, {L"vertical"_k, V(true)}, {L"x"_k, v_cx}, {L"y"_k, (((v_cy - (v_size / V(2))) - v_g) - (v_h / V(2)))}, {L"mi"_k, V(3)}})})})}));
            }
            if(v_B){
                V v_h = (v_h100({v_B}) * v_k);
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"text"_k, v_B}, {L"vertical"_k, V(true)}, {L"x"_k, v_cx}, {L"y"_k, (((v_cy + (v_size / V(2))) + v_g) + (v_h / V(2)))}, {L"mi"_k, V(4)}})})})}));
            }
            V v_la = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.35)) / V(0.3))})}) * v_out);
            if(V(v_la > V(0))){
                v_label({v_env, (L""_v + string(v_pad2({(v_ki + V(1))})) + L"×"_v + string(v_pad2({(v_ki + V(1))}))), (v_cx + (v_size * V(0.62))), (v_cy - (v_size * V(0.62))), record({{L"alpha"_k, v_la}, {L"size"_k, (v_labelSize({v_env}) * V(0.9))}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"tyBandHide"_v, record({
        {L"name"_k, L"帯隠れ"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"diag"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args53) mutable -> V {
            V v_n = args53[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args54) mutable -> V {
            V v_rng = args54[0];
            V v_cut = args54[1];
            V v_st = args54[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"band"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"fg"_v})})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({L"low"_v, L"low"_v, L"high"_v})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(40), V(90)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.38)})}});
        })},
        {L"render"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V item56 = v_env;
            V v_W = item56[L"W"_k];
            V v_H = item56[L"H"_k];
            V v_sc = item56[L"sc"_k];
            V v_ctx = item56[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(10), V(5)});
            V v_L = v_mt.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_lead = V(1.32);
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * V(0.66)), record({{L"lead"_k, v_lead}, {L"track"_k, V(0.02)}})}), (v_H * V(0.3))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, v_lead}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}})});
            V v_bandC = v_plateCol({v_sc, (V(v_Pm[L"band"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}) : (V(v_Pm[L"band"_k] == L"ink"_v) ? list({v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}) : list({v_sc[L"fg"_k], v_sc[L"accent"_k]})))});
            V v_tc = v_onCol({v_sc, v_bandC});
            V v_unit = (string(([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k) + L"　／　"_v);
            V v_out = (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]}));
            for(V v_li = V(0); V(v_li < v_L); (v_li++)){
                verifyBudget();
                V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(((v_lt - V(0.12)) - (v_li * V(0.08))) / V(0.5))})}) * v_out);
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_yl = ((v_H / V(2)) + (((v_li - ((v_L - V(1)) / V(2))) * v_size) * v_lead));
                V v_h = (v_size * (v_Pm[L"k"_k] + V(0.08)));
                V v_y0 = (V(v_Pm[L"pos"_k] == L"low"_v) ? (v_yl + (v_size * (V(0.5) - v_Pm[L"k"_k]))) : (v_yl - (v_size * V(0.58))));
                V v_d = (((v_li % V(2)) ? (-V(1)) : V(1)) * v_Pm[L"dir"_k]);
                V v_bw = ((v_W + V(20)) * v_e);
                V v_x0 = (V(v_d > V(0)) ? (-V(10)) : ((v_W + V(10)) - v_bw));
                v_env.invoke(L"rect"_k, {v_x0, v_y0, v_bw, v_h, v_bandC, V(1), V(false)});
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    V v_fs = (v_h * V(0.44));
                    V v_per = root[L"measure"_k]({record({{L"text"_k, v_unit}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_fs}, {L"track"_k, V(0.12)}})})[L"w"_k];
                    if(V(v_per > V(1))){
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"rect"_k, {v_x0, v_y0, v_bw, v_h});
                        v_ctx.invoke(L"clip"_k);
                        V v_off = (((((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) * v_d) % v_per) + v_per) % v_per);
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_unit.invoke(L"repeat"_k, {minimum({V(40), (V(std::ceil((((v_W * V(2)) / v_per)).number())) + V(2))})})}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_fs}, {L"track"_k, V(0.12)}, {L"align"_k, L"left"_v}, {L"x"_k, ((-v_per) + v_off)}, {L"y"_k, (v_y0 + (v_h / V(2)))}, {L"color"_k, v_tc}, {L"ghost"_k, V(false)}})});
                        v_ctx.invoke(L"restore"_k);
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"tyRuby"_v, record({
        {L"name"_k, L"ルビ振り"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args57) mutable -> V {
            V v_n = args57[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args58) mutable -> V {
            V v_rng = args58[0];
            V v_cut = args58[1];
            V v_st = args58[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"idx"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"up"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args59) mutable -> V {
            V v_env = args59[0];
            V item60 = v_env;
            V v_W = item60[L"W"_k];
            V v_H = item60[L"H"_k];
            V v_sc = item60[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(9), V(5)});
            V v_o = record({{L"track"_k, V(0.16)}, {L"lead"_k, V(2)}});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.62)), v_o}), (v_H * V(0.2)), (v_W * V(0.24))});
            V v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_H / V(2)) + (v_size * V(0.1)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_gl = v_glyphPts({v_it});
            V v_out = v_outK({v_env});
            V v_mono = v_monoF({v_env});
            V v_lw = v_hair({v_env});
            V v_rs = maximum({V(10), (v_size * V(0.3))});
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args61) mutable -> V {
                V v_g = args61[0];
                V v_i = args61[1];
                V v_a = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(((v_lt - V(0.18)) - (v_i * V(0.045))) / V(0.3))})}) * v_out);
                if(V(v_a <= V(0))){
                    return V{};
                }
                V v_ry = (v_g[L"y"_k] - (v_size * V(0.74)));
                V v_rt = (([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_g[L"ch"_k]});})(root[L"isHira"_k]({v_g[L"ch"_k]})) ? root[L"romaji"_k]({v_g[L"ch"_k]}) : V(nullptr));
                if(V(v_rt == L""_v)){
                    (v_rt = V(nullptr));
                }
                if(v_rt){
                    V v_w0 = root[L"measure"_k]({record({{L"text"_k, v_rt}, {L"font"_k, v_mono}, {L"size"_k, v_rs}, {L"track"_k, V(0.02)}})})[L"w"_k];
                    V v_fs = (V(v_w0 > (v_g[L"w"_k] * V(1.05))) ? (((v_rs * v_g[L"w"_k]) * V(1.05)) / v_w0) : v_rs);
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, (v_Pm[L"up"_k] ? v_rt.invoke(L"toUpperCase"_k) : v_rt)}, {L"font"_k, v_mono}, {L"size"_k, v_fs}, {L"track"_k, V(0.02)}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, (v_ry + (((V(1) - v_a) * v_rs) * V(0.5)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                }else{
                    if(root[L"isKanji"_k]({v_g[L"ch"_k]})){
                        V v_w = ((v_g[L"w"_k] * V(0.5)) * v_a);
                        v_env.invoke(L"line"_k, {list({list({(v_g[L"x"_k] - v_w), (v_ry + (v_rs * V(0.2)))}), list({(v_g[L"x"_k] - v_w), (v_ry - (v_rs * V(0.15)))}), list({(v_g[L"x"_k] + v_w), (v_ry - (v_rs * V(0.15)))}), list({(v_g[L"x"_k] + v_w), (v_ry + (v_rs * V(0.2)))})}), v_accentOn({v_sc}), maximum({V(1.2), (v_lw * V(1.2))}), v_a, V(false)});
                    }
                }
                if(v_Pm[L"idx"_k]){
                    V v_iy = (v_g[L"y"_k] + (v_size * V(0.72)));
                    v_env.invoke(L"line"_k, {list({list({v_g[L"x"_k], (v_iy - (v_rs * V(0.55)))}), list({v_g[L"x"_k], (v_iy - (v_rs * V(0.2)))})}), v_sc[L"sub"_k], v_lw, (V(0.6) * v_a), V(false)});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad2({(v_i + V(1))})}, {L"font"_k, v_mono}, {L"size"_k, (v_rs * V(0.72))}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, (v_iy + (v_rs * V(0.12)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (V(0.75) * v_a)}, {L"ghost"_k, V(false)}})});
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"tyBaseline"_v, record({
        {L"name"_k, L"罫線組"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args62) mutable -> V {
            V v_n = args62[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args63) mutable -> V {
            V v_rng = args63[0];
            V v_cut = args63[1];
            V v_st = args63[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"body"_v})})})}, {L"nl"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(3), V(3)})})}, {L"key"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"right"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args64) mutable -> V {
            V v_env = args64[0];
            V item65 = v_env;
            V v_W = item65[L"W"_k];
            V v_H = item65[L"H"_k];
            V v_sc = item65[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_nG = root[L"glyphCount"_k]({v_txt});
            V v_per = (v_port ? V(4) : maximum({V(4), V(std::ceil(((v_nG / v_Pm[L"nl"_k])).number()))}));
            V v_lines = (V(v_nG <= V(4)) ? v_txt : v_splitL({v_txt, v_per})).invoke(L"split"_k, {L"\n"_v}).invoke(L"slice"_k, {V(0), V(6)});
            if(v_isLatinT({v_txt})){
                V v_ws = v_txt.invoke(L"split"_k, {regex(L"\\s+", L"")});
                (v_lines = v_groupLines({v_ws.invoke(L"map"_k, {formula([&](Arguments args66) mutable -> V {
                    V v_w = args66[0];
                    V v_i = args66[1];
                    return ((v_i ? L" "_v : L""_v) + v_w);
                })}), minimum({v_ws[L"length"_k], (v_port ? V(4) : v_Pm[L"nl"_k])})}));
            }
            V v_L = v_lines[L"length"_k];
            V v_leadK = V(1.62);
            V v_size = minimum({((v_H * V(0.7)) / (v_L * v_leadK)), (v_port ? (v_W * V(0.17)) : (v_H * V(0.16)))});
            V sourceentry67 = v_lines;
            for(V entry67 : sourceentry67.each()){
                verifyBudget();
                V v_l = entry67;
                (v_size = minimum({v_size, root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], (v_port ? (v_W * V(0.76)) : (v_W * V(0.74))), V(1000000), record({{L"track"_k, V(0.04)}})})}));
            }
            V v_x0 = (v_port ? (v_W * V(0.16)) : (v_W * V(0.14)));
            V v_mx = (v_W * V(0.06));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_mono = v_monoF({v_env});
            V v_ls = v_labelSize({v_env});
            V v_all = v_lines.invoke(L"join"_k, {L""_v});
            V v_arr = flatten({v_all});
            V v_ki = v_keyIndex({v_arr, L"kanji"_v});
            V v_kEnd = v_ki;
            while(([&](V t)->V{return bool(t) ? root[L"isKanji"_k]({v_arr[v_ki]}) : t;})(([&](V t)->V{return bool(t) ? root[L"isKanji"_k]({v_arr[(v_kEnd + V(1))]}) : t;})(V((v_kEnd + V(1)) < v_arr[L"length"_k])))){
                verifyBudget();
                (v_kEnd++);
            }
            V v_acc = V(0);
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args68) mutable -> V {
                V v_ln = args68[0];
                V v_li = args68[1];
                V v_y = ((v_H / V(2)) + (((v_li - ((v_L - V(1)) / V(2))) * v_size) * v_leadK));
                V v_yb = (v_y + (v_size * V(0.6)));
                V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - (v_li * V(0.1))) / V(0.6))})}) * v_out);
                if(V(v_e > V(0))){
                    v_env.invoke(L"line"_k, {list({list({v_mx, v_yb}), list({root[L"lerp"_k]({v_mx, (v_W - v_mx), v_e}), v_yb})}), v_sc[L"sub"_k], v_lw, V(0.55), V(false)});
                    v_label({v_env, v_pad2({(v_li + V(1))}), v_mx, (v_y + (v_size * V(0.2))), record({{L"alpha"_k, v_e}, {L"size"_k, (v_ls * V(0.9))}, {L"font"_k, v_mono}})});
                    if(v_Pm[L"right"_k]){
                        v_label({v_env, (L""_v + string(root[L"glyphCount"_k]({v_ln}))), (v_W - v_mx), (v_y + (v_size * V(0.2))), record({{L"alpha"_k, (v_e * V(0.8))}, {L"size"_k, (v_ls * V(0.9))}, {L"align"_k, L"right"_v}})});
                    }
                }
                V v_it = record({{L"text"_k, v_ln}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, v_x0}, {L"y"_k, v_y}, {L"track"_k, V(0.04)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_li * V(4))}});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                V v_n = flatten({v_ln})[L"length"_k];
                if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_ki < (v_acc + v_n)) : t;})(([&](V t)->V{return bool(t) ? V(v_ki >= v_acc) : t;})(v_Pm[L"key"_k])))){
                    V v_gp = v_glyphPts({v_it}).invoke(L"filter"_k, {formula([&](Arguments args69) mutable -> V {
                        V v_g = args69[0];
                        return V(true);
                    })});
                    V v_idx0 = flatten({v_ln}).invoke(L"slice"_k, {V(0), (v_ki - v_acc)}).invoke(L"filter"_k, {formula([&](Arguments args70) mutable -> V {
                        V v_c = args70[0];
                        return V(!v_isSp({v_c}));
                    })})[L"length"_k];
                    V v_idx1 = minimum({(v_gp[L"length"_k] - V(1)), ((v_idx0 + minimum({v_kEnd, ((v_acc + v_n) - V(1))})) - v_ki)});
                    if(v_gp[v_idx0]){
                        V v_a0 = (v_gp[v_idx0][L"x"_k] - (v_gp[v_idx0][L"w"_k] / V(2)));
                        V v_a1 = (v_gp[v_idx1][L"x"_k] + (v_gp[v_idx1][L"w"_k] / V(2)));
                        V v_q = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(((v_lt - V(0.35)) - (v_li * V(0.1))) / V(0.45))})}) * v_out);
                        v_env.invoke(L"rect"_k, {v_a0, (v_yb - maximum({V(2), (v_size * V(0.035))})), ((v_a1 - v_a0) * v_q), maximum({V(3), (v_size * V(0.07))}), v_accentOn({v_sc}), V(1), V(false)});
                    }
                }
                (v_acc += v_n);
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"tyScaleSteps"_v, record({
        {L"name"_k, L"級数上げ"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"mixed"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args71) mutable -> V {
            V v_n = args71[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args72) mutable -> V {
            V v_rng = args72[0];
            V v_cut = args72[1];
            V v_st = args72[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({L"up"_v, L"up"_v, L"down"_v})})}, {L"labels"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"ratio"_k, v_rng.invoke(L"range"_k, {V(2), V(2.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V item74 = v_env;
            V v_W = item74[L"W"_k];
            V v_H = item74[L"H"_k];
            V v_sc = item74[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_units = ([&](V t)->V{return bool(t) ? t : list({});})(v_cut[L"words"_k]).invoke(L"map"_k, {formula([&](Arguments args75) mutable -> V {
                V v_w = args75[0];
                return string(v_w).invoke(L"trim"_k);
            })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_chars = v_slotsOf({v_txt}).invoke(L"filter"_k, {formula([&](Arguments args76) mutable -> V {
                V v_c = args76[0];
                return V(!v_isSp({v_c}));
            })});
            if(([&](V t)->V{return bool(t) ? t : V(v_units[L"length"_k] > V(7));})(V(v_units[L"length"_k] < V(2)))){
                if(V(v_chars[L"length"_k] <= V(7))){
                    (v_units = v_chars);
                }else{
                    V v_k = minimum({V(5), V(std::ceil(((v_chars[L"length"_k] / V(3))).number()))});
                    (v_units = v_splitL({v_txt, V(std::ceil(((v_chars[L"length"_k] / v_k)).number()))}).invoke(L"split"_k, {L"\n"_v}));
                }
            }
            V v_k = v_units[L"length"_k];
            V v_f = v_units.invoke(L"map"_k, {formula([&](Arguments args77) mutable -> V {
                V v_u = args77[0];
                V v_i = args77[1];
                V v_t = (V(v_k > V(1)) ? (v_i / (v_k - V(1))) : V(1));
                return V(std::pow((v_Pm[L"ratio"_k]).number(), ((V(v_Pm[L"dir"_k] == L"up"_v) ? v_t : (V(1) - v_t))).number()));
            })});
            V v_fmax = maximum(flatten({v_f}).items());
            V v_tr = V(0.02);
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = v_labelSize({v_env});
            V v_wOf = formula([=](Arguments args78) mutable -> V {
                V v_u = args78[0];
                V v_s = args78[1];
                return root[L"measure"_k]({record({{L"text"_k, v_u}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_s}, {L"track"_k, v_tr}})})[L"w"_k];
            });
            V v_bb = V(nullptr);
            V v_items = list({});
            if(V(!v_port)){
                V v_gapK = V(0.16);
                V v_latin = ([&](V t)->V{return bool(t) ? V(v_units[L"length"_k] < v_chars[L"length"_k]) : t;})(([&](V t)->V{return bool(t) ? V(v_units[L"length"_k] > V(1)) : t;})(v_isLatinT({v_txt})));
                V v_tot = V(0);
                v_units.invoke(L"forEach"_k, {formula([&](Arguments args79) mutable -> V {
                    V v_u = args79[0];
                    V v_i = args79[1];
                    (v_tot += (v_wOf({v_u, (V(100) * v_f[v_i])}) + (v_i ? (((V(100) * v_gapK) * v_f[v_i]) * (v_latin ? V(1.6) : V(0.6))) : V(0))));
                    return {};
                })});
                V v_base = minimum({(((v_W * V(0.86)) / v_tot) * V(100)), ((v_H * V(0.52)) / v_fmax)});
                V v_x = ((v_W / V(2)) - (((v_tot * v_base) / V(100)) / V(2)));
                V v_yb = ((v_H / V(2)) + ((v_base * v_fmax) * V(0.36)));
                v_units.invoke(L"forEach"_k, {formula([&](Arguments args80) mutable -> V {
                    V v_u = args80[0];
                    V v_i = args80[1];
                    V v_s = (v_base * v_f[v_i]);
                    if(v_i){
                        (v_x += ((v_s * v_gapK) * (v_latin ? V(1.6) : V(0.6))));
                    }
                    v_items.invoke(L"push"_k, {record({{L"text"_k, v_u}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_s}, {L"align"_k, L"left"_v}, {L"x"_k, v_x}, {L"y"_k, (v_yb - (v_s * V(0.46)))}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(2))}, {L"_w"_k, v_wOf({v_u, v_s})}, {L"_yb"_k, v_yb}})});
                    (v_x += v_wOf({v_u, v_s}));
                    return {};
                })});
                V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.05)) / V(0.7))})}) * v_out);
                V v_xa = v_items[V(0)][L"x"_k];
                V v_xb = v_x;
                if(V(v_e > V(0))){
                    v_env.invoke(L"line"_k, {list({list({v_xa, (v_yb + (v_base * V(0.08)))}), list({root[L"lerp"_k]({v_xa, v_xb, v_e}), (v_yb + (v_base * V(0.08)))})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                }
            }else{
                V v_tot = V(0);
                v_units.invoke(L"forEach"_k, {formula([&](Arguments args81) mutable -> V {
                    V v_u = args81[0];
                    V v_i = args81[1];
                    (v_tot += ((V(100) * v_f[v_i]) * V(1.12)));
                    return {};
                })});
                V v_base = (((v_H * V(0.78)) / v_tot) * V(100));
                v_units.invoke(L"forEach"_k, {formula([&](Arguments args82) mutable -> V {
                    V v_u = args82[0];
                    V v_i = args82[1];
                    (v_base = minimum({v_base, ((v_W * V(0.8)) / maximum({V(0.01), (v_wOf({v_u, (V(100) * v_f[v_i])}) / V(100))}))}));
                    return {};
                })});
                (v_base = minimum({v_base, ((v_W * V(0.5)) / v_fmax)}));
                V v_y = ((v_H / V(2)) - (((v_tot * v_base) / V(100)) / V(2)));
                v_units.invoke(L"forEach"_k, {formula([&](Arguments args83) mutable -> V {
                    V v_u = args83[0];
                    V v_i = args83[1];
                    V v_s = (v_base * v_f[v_i]);
                    v_items.invoke(L"push"_k, {record({{L"text"_k, v_u}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_s}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.1))}, {L"y"_k, (v_y + (v_s * V(0.56)))}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(2))}, {L"_w"_k, v_wOf({v_u, v_s})}, {L"_yb"_k, (v_y + (v_s * V(1.06)))}})});
                    (v_y += (v_s * V(1.12)));
                    return {};
                })});
            }
            v_items.invoke(L"forEach"_k, {formula([&](Arguments args84) mutable -> V {
                V v_it = args84[0];
                V v_i = args84[1];
                V v_w = v_it[L"_w"_k];
                V v_yb = v_it[L"_yb"_k];
                (v_it.at(L"_w"_k)=V{});
                (v_it.at(L"_yb"_k)=V{});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                if(v_Pm[L"labels"_k]){
                    V v_a = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(((v_lt - V(0.25)) - (v_i * V(0.07))) / V(0.3))})}) * v_out);
                    if(V(v_a > V(0))){
                        V v_pt = round(((v_it[L"size"_k] / (v_M / V(1080))) * V(0.75)));
                        if(V(!v_port)){
                            v_label({v_env, (L""_v + string(v_pt) + L"pt"_v), v_it[L"x"_k], (v_yb + (v_ls * V(1.3))), record({{L"alpha"_k, v_a}, {L"size"_k, (v_ls * V(0.85))}})});
                        }else{
                            v_label({v_env, (L""_v + string(v_pt) + L"pt"_v), ((v_it[L"x"_k] + v_w) + (v_ls * V(0.8))), (v_yb - (v_ls * V(0.6))), record({{L"alpha"_k, v_a}, {L"size"_k, (v_ls * V(0.85))}})});
                        }
                    }
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"tyJustify"_v, record({
        {L"name"_k, L"幅揃え"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args85) mutable -> V {
            V v_n = args85[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args86) mutable -> V {
            V v_rng = args86[0];
            V v_cut = args86[1];
            V v_st = args86[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"rules"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"align"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"left"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args87) mutable -> V {
            V v_env = args87[0];
            V item88 = v_env;
            V v_W = item88[L"W"_k];
            V v_H = item88[L"H"_k];
            V v_sc = item88[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_L = (V(v_n <= V(5)) ? V(2) : (V(v_n <= V(10)) ? V(3) : V(4)));
            V v_units = ([&](V t)->V{return bool(t) ? t : list({});})(v_cut[L"words"_k]).invoke(L"map"_k, {formula([&](Arguments args89) mutable -> V {
                V v_w = args89[0];
                return string(v_w);
            })}).invoke(L"filter"_k, {formula([&](Arguments args90) mutable -> V {
                V v_w = args90[0];
                return v_w.invoke(L"trim"_k);
            })});
            if(v_isLatinT({v_txt})){
                (v_units = v_txt.invoke(L"split"_k, {regex(L"\\s+", L"")}).invoke(L"map"_k, {formula([&](Arguments args91) mutable -> V {
                    V v_w = args91[0];
                    V v_i = args91[1];
                    return ((v_i ? L" "_v : L""_v) + v_w);
                })}));
            }else{
                if(V(v_units[L"length"_k] < V(2))){
                    (v_units = ([&](V t)->V{return bool(t) ? t : list({});})(root[L"segments"_k]({v_txt})).invoke(L"filter"_k, {formula([&](Arguments args92) mutable -> V {
                        V v_w = args92[0];
                        return v_w.invoke(L"trim"_k);
                    })}));
                }
                if(V(v_units[L"length"_k] < V(2))){
                    (v_units = flatten({v_txt}));
                }
            }
            (v_L = minimum({v_L, v_units[L"length"_k]}));
            V v_lines = v_groupLines({v_units, v_L});
            for(V v_i = V(1); V(v_i < v_lines[L"length"_k]); (v_i++)){
                verifyBudget();
                while(([&](V t)->V{return bool(t) ? root[L"isPunct"_k]({flatten({v_lines[v_i]})[V(0)]}) : t;})(v_lines[v_i])){
                    verifyBudget();
                    V v_c = flatten({v_lines[v_i]})[V(0)];
                    (v_lines.at((v_i - V(1))) += v_c);
                    (v_lines.at(v_i) = v_lines[v_i].invoke(L"slice"_k, {v_c[L"length"_k]}).invoke(L"trim"_k));
                }
            }
            (v_lines = v_lines.invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}));
            if(([&](V t)->V{return bool(t) ? V(!v_isLatinT({v_txt})) : t;})(V(v_lines[L"length"_k] < V(2)))){
                (v_lines = v_splitL({v_txt, V(std::ceil(((v_n / V(2))).number()))}).invoke(L"split"_k, {L"\n"_v}));
            }
            V v_Wb = (v_port ? (v_W * V(0.84)) : minimum({(v_W * V(0.62)), (v_H * V(1.15))}));
            V v_tr = V(0.01);
            V v_gapK = V(0.1);
            V v_sizes = v_lines.invoke(L"map"_k, {formula([&](Arguments args93) mutable -> V {
                V v_l = args93[0];
                return minimum({root[L"fitSize"_k]({v_l, v_Pm[L"font"_k], v_Wb, V(1000000), record({{L"track"_k, v_tr}})}), (v_H * V(0.36))});
            })});
            V v_tot = (v_sizes.invoke(L"reduce"_k, {formula([&](Arguments args94) mutable -> V {
                V v_a = args94[0];
                V v_s = args94[1];
                return (v_a + (v_s * (V(1) + v_gapK)));
            }), V(0)}) - (v_sizes[(v_sizes[L"length"_k] - V(1))] * v_gapK));
            V v_k = minimum({V(1), ((v_H * V(0.84)) / v_tot)});
            (v_sizes = v_sizes.invoke(L"map"_k, {formula([&](Arguments args95) mutable -> V {
                V v_s = args95[0];
                return (v_s * v_k);
            })}));
            (v_tot *= v_k);
            V v_x0 = ((v_W / V(2)) - ((v_Wb * v_k) / V(2)));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_y = ((v_H / V(2)) - (v_tot / V(2)));
            V v_bb = V(nullptr);
            V v_accI = (v_Pm[L"acc"_k] % v_lines[L"length"_k]);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args96) mutable -> V {
                V v_l = args96[0];
                V v_li = args96[1];
                V v_s = v_sizes[v_li];
                V v_it = record({{L"text"_k, v_l}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_s}, {L"x"_k, (V(v_Pm[L"align"_k] == L"left"_v) ? v_x0 : (v_W / V(2)))}, {L"align"_k, (V(v_Pm[L"align"_k] == L"left"_v) ? L"left"_v : L"center"_v)}, {L"y"_k, (v_y + (v_s / V(2)))}, {L"track"_k, v_tr}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_lines[L"length"_k] > V(2)) : t;})(V(v_li == v_accI)) ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, (v_li * V(3))}});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                if(([&](V t)->V{return bool(t) ? V(v_li < (v_lines[L"length"_k] - V(1))) : t;})(v_Pm[L"rules"_k])){
                    V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(((v_lt - V(0.15)) - (v_li * V(0.08))) / V(0.6))})}) * v_out);
                    V v_ry = ((v_y + v_s) + (((v_s * v_gapK) * v_k) * V(0.5)));
                    if(V(v_e > V(0))){
                        v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - (((v_Wb * v_k) / V(2)) * v_e)), v_ry}), list({((v_W / V(2)) + (((v_Wb * v_k) / V(2)) * v_e)), v_ry})}), v_sc[L"sub"_k], v_lw, V(0.55), V(false)});
                    }
                }
                (v_y += (v_s * (V(1) + v_gapK)));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"tyIndexTable"_v, record({
        {L"name"_k, L"一覧表"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"gloss"_v},
        {L"w"_k, V(0.8)},
        {L"portrait"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args97) mutable -> V {
            V v_n = args97[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(9)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args98) mutable -> V {
            V v_rng = args98[0];
            V v_cut = args98[1];
            V v_st = args98[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"info"_k, v_rng.invoke(L"pick"_k, {list({L"roma"_v, L"roma"_v, L"code"_v})})}, {L"head"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args99) mutable -> V {
            V v_env = args99[0];
            V item100 = v_env;
            V v_W = item100[L"W"_k];
            V v_H = item100[L"H"_k];
            V v_sc = item100[L"sc"_k];
            V v_ctx = item100[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_chars = flatten({v_clean({v_cut[L"text"_k]})});
            V v_n = v_chars[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_rowH = minimum({((v_H * V(0.78)) / v_n), (v_M * V(0.2))});
            V v_gs = (v_rowH * V(0.86));
            V v_Wt = (v_port ? (v_W * V(0.84)) : minimum({(v_W * V(0.56)), (v_H * V(1))}));
            V v_x0 = ((v_W / V(2)) - (v_Wt / V(2)));
            V v_x1 = ((v_W / V(2)) + (v_Wt / V(2)));
            V v_xg = (v_x0 + (v_Wt * V(0.24)));
            V v_top = ((v_H / V(2)) - ((v_n * v_rowH) / V(2)));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_mono = v_monoF({v_env});
            V v_fs = root[L"clamp"_k]({(v_rowH * V(0.3)), V(11), V(34)});
            V v_e0 = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_lt / V(0.6))})}) * v_out);
            if(V(v_e0 > V(0))){
                v_env.invoke(L"line"_k, {list({list({v_x0, v_top}), list({root[L"lerp"_k]({v_x0, v_x1, v_e0}), v_top})}), v_sc[L"fg"_k], (v_lw * V(2)), V(0.9), V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x0, (v_top + (v_n * v_rowH))}), list({root[L"lerp"_k]({v_x0, v_x1, v_e0}), (v_top + (v_n * v_rowH))})}), v_sc[L"fg"_k], (v_lw * V(2)), V(0.9), V(false)});
                if(v_Pm[L"head"_k]){
                    v_label({v_env, L"No."_v, v_x0, (v_top - (v_fs * V(0.9))), record({{L"alpha"_k, v_e0}, {L"size"_k, (v_fs * V(0.8))}})});
                    v_label({v_env, (V(v_Pm[L"info"_k] == L"code"_v) ? L"CODE"_v : L"READING"_v), v_x1, (v_top - (v_fs * V(0.9))), record({{L"alpha"_k, v_e0}, {L"size"_k, (v_fs * V(0.8))}, {L"align"_k, L"right"_v}})});
                }
            }
            V v_bb = V(nullptr);
            v_chars.invoke(L"forEach"_k, {formula([&](Arguments args101) mutable -> V {
                V v_ch = args101[0];
                V v_i = args101[1];
                V v_y = (v_top + ((v_i + V(0.5)) * v_rowH));
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_gs}, {L"x"_k, v_xg}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}})})}));
                V v_a = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(((v_lt - V(0.12)) - (v_i * V(0.06))) / V(0.3))})}) * v_out);
                if(V(v_a <= V(0))){
                    return V{};
                }
                v_label({v_env, v_pad2({(v_i + V(1))}), v_x0, v_y, record({{L"alpha"_k, v_a}, {L"size"_k, v_fs}, {L"color"_k, (V(v_i == V(0)) ? v_accentOn({v_sc}) : v_sc[L"sub"_k])}})});
                V v_info = V(nullptr);
                if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_ch});})(root[L"isHira"_k]({v_ch})) : t;})(V(v_Pm[L"info"_k] != L"code"_v))){
                    V v_r = root[L"romaji"_k]({v_ch});
                    if(v_r){
                        (v_info = v_r.invoke(L"toUpperCase"_k));
                    }
                }
                if(V(!v_info)){
                    (v_info = (L"U+"_v + v_ch.invoke(L"codePointAt"_k, {V(0)}).invoke(L"toString"_k, {V(16)}).invoke(L"toUpperCase"_k).invoke(L"padStart"_k, {V(4), L"0"_v})));
                }
                V v_iw = root[L"measure"_k]({record({{L"text"_k, v_info}, {L"font"_k, v_mono}, {L"size"_k, v_fs}, {L"track"_k, V(0.12)}})})[L"w"_k];
                v_label({v_env, v_info, v_x1, v_y, record({{L"alpha"_k, v_a}, {L"size"_k, v_fs}, {L"align"_k, L"right"_v}})});
                V v_la = (v_xg + (v_gs * V(0.72)));
                V v_lb = ((v_x1 - v_iw) - (v_fs * V(0.8)));
                if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(V(v_lb > v_la))){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"setLineDash"_k, {list({maximum({V(2), (v_lw * V(2))}), maximum({V(5), (v_fs * V(0.5))})})});
                    v_env.invoke(L"line"_k, {list({list({v_la, (v_y + (v_fs * V(0.2)))}), list({root[L"lerp"_k]({v_la, v_lb, v_a}), (v_y + (v_fs * V(0.2)))})}), v_sc[L"sub"_k], maximum({V(2), (v_lw * V(2))}), v_a, V(false)});
                    v_ctx.invoke(L"restore"_k);
                }
                if(V(v_i < (v_n - V(1)))){
                    v_env.invoke(L"line"_k, {list({list({v_x0, (v_top + ((v_i + V(1)) * v_rowH))}), list({v_x1, (v_top + ((v_i + V(1)) * v_rowH))})}), v_sc[L"sub"_k], v_lw, (V(0.22) * v_a), V(false)});
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"tySplitType"_v, record({
        {L"name"_k, L"断ち割り"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args102) mutable -> V {
            V v_n = args102[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args103) mutable -> V {
            V v_rng = args103[0];
            V v_cut = args103[1];
            V v_st = args103[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"off"_k, ([&]()->V{V before32178=v_rng.invoke(L"range"_k, {V(0.08), V(0.15)});return before32178 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"cutY"_k, v_rng.invoke(L"pick"_k, {list({V(0.02), (-V(0.06)), V(0.08)})})}, {L"cap"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args104) mutable -> V {
            V v_env = args104[0];
            V item105 = v_env;
            V v_W = item105[L"W"_k];
            V v_H = item105[L"H"_k];
            V v_sc = item105[L"sc"_k];
            V v_ctx = item105[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(11), V(5)});
            V v_L = v_mt.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_lead = V(1.16);
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.76)), (v_H * V(0.56)), record({{L"lead"_k, v_lead}, {L"track"_k, V(0.03)}})}), (v_H * V(0.3))});
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.12)) / V(0.7))})});
            V v_d = ((v_size * v_Pm[L"off"_k]) * v_e);
            V v_gy = ((v_size * V(0.05)) * v_e);
            V v_base = record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, v_lead}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}});
            V v_ys = list({});
            for(V v_li = V(0); V(v_li < v_L); (v_li++)){
                verifyBudget();
                v_ys.invoke(L"push"_k, {(((v_H / V(2)) + (((v_li - ((v_L - V(1)) / V(2))) * v_size) * v_lead)) + (v_size * v_Pm[L"cutY"_k]))});
            }
            V v_part = formula([=](Arguments args106) mutable -> V {
                V v_top = args106[0];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ys.invoke(L"forEach"_k, {formula([&](Arguments args107) mutable -> V {
                    V v_yc = args107[0];
                    V v_li = args107[1];
                    V v_a = (v_yc - ((v_size * v_lead) / V(2)));
                    V v_b = (v_yc + ((v_size * v_lead) / V(2)));
                    if(v_top){
                        v_ctx.invoke(L"rect"_k, {(-v_W), (v_li ? v_a : (-v_H)), (v_W * V(3)), (v_yc - (v_li ? v_a : (-v_H)))});
                    }else{
                        v_ctx.invoke(L"rect"_k, {(-v_W), v_yc, (v_W * V(3)), ((V(v_li < (v_L - V(1))) ? v_b : (v_H * V(2))) - v_yc)});
                    }
                    return {};
                })});
                v_ctx.invoke(L"clip"_k);
                V v_r = root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"x"_k, ((v_W / V(2)) + (v_top ? v_d : (-v_d)))}, {L"y"_k, ((v_H / V(2)) + (v_top ? (-v_gy) : v_gy))}})})});
                v_ctx.invoke(L"restore"_k);
                return v_r;
            });
            V v_bb = v_U({v_part({V(true)}), v_part({V(false)})});
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            if(V((v_e * v_out) > V(0.01))){
                v_ys.invoke(L"forEach"_k, {formula([&](Arguments args108) mutable -> V {
                    V v_yc = args108[0];
                    V v_li = args108[1];
                    V v_q = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(((v_lt - V(0.2)) - (v_li * V(0.08))) / V(0.6))})}) * v_out);
                    v_env.invoke(L"line"_k, {list({list({(v_W * V(0.04)), v_yc}), list({root[L"lerp"_k]({(v_W * V(0.04)), (v_W * V(0.96)), v_q}), v_yc})}), v_accentOn({v_sc}), maximum({V(1.2), (v_lw * V(1.2))}), V(0.9), V(false)});
                    return {};
                })});
                if(v_Pm[L"cap"_k]){
                    V v_ls = (v_labelSize({v_env}) * V(0.85));
                    V v_cap = ([&](V t)->V{return bool(t) ? t : string(([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k]));})(v_romaOf({v_txt})).invoke(L"slice"_k, {V(0), V(48)});
                    v_label({v_env, v_cap, (v_W * V(0.96)), (v_ys[(v_ys[L"length"_k] - V(1))] + (v_ls * V(0.9))), record({{L"align"_k, L"right"_v}, {L"alpha"_k, (v_out * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.4)) / V(0.3))})}))}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}})});
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"tyErode"_v, record({
        {L"name"_k, L"削り反復"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"calm"_v})},
        {L"ae"_k, L"stack"_v},
        {L"w"_k, V(0.9)},
        {L"portrait"_k, V(0.6)},
        {L"fits"_k, formula([=](Arguments args109) mutable -> V {
            V v_n = args109[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args110) mutable -> V {
            V v_rng = args110[0];
            V v_cut = args110[1];
            V v_st = args110[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"grow"_v, L"grow"_v, L"erode"_v})})}, {L"idx"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V item112 = v_env;
            V v_W = item112[L"W"_k];
            V v_H = item112[L"H"_k];
            V v_sc = item112[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_arr = v_slotsOf({v_cut[L"text"_k]});
            V v_nS = v_arr[L"length"_k];
            V v_R = minimum({V(5), maximum({V(2), v_arr.invoke(L"filter"_k, {formula([&](Arguments args113) mutable -> V {
                V v_c = args113[0];
                return V(!v_isSp({v_c}));
            })})[L"length"_k]})});
            V v_lens = list({});
            for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                verifyBudget();
                V v_l = maximum({V(1), round(((v_nS * (v_r + V(1))) / v_R))});
                if(V(!v_lens.invoke(L"includes"_k, {v_l}))){
                    v_lens.invoke(L"push"_k, {v_l});
                }
            }
            if(V(v_Pm[L"mode"_k] == L"erode"_v)){
                v_lens.invoke(L"reverse"_k);
            }
            V v_rows = v_lens.invoke(L"map"_k, {formula([&](Arguments args114) mutable -> V {
                V v_l = args114[0];
                return v_arr.invoke(L"slice"_k, {V(0), v_l}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k);
            })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_Rn = v_rows[L"length"_k];
            V v_full = v_arr.invoke(L"join"_k, {L""_v});
            V v_leadK = V(1.34);
            V v_size = minimum({root[L"fitSize"_k]({v_full, v_Pm[L"font"_k], (v_W * V(0.74)), V(1000000), record({{L"track"_k, V(0.04)}})}), ((v_H * V(0.8)) / (v_Rn * v_leadK)), (v_H * V(0.16))});
            V v_fw = root[L"measure"_k]({record({{L"text"_k, v_full}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.04)}})})[L"w"_k];
            V v_x0 = ((v_W / V(2)) - (v_fw / V(2)));
            V v_out = v_outK({v_env});
            V v_mainR = (V(v_Pm[L"mode"_k] == L"erode"_v) ? V(0) : (v_Rn - V(1)));
            V v_bb = V(nullptr);
            v_rows.invoke(L"forEach"_k, {formula([&](Arguments args115) mutable -> V {
                V v_t = args115[0];
                V v_r = args115[1];
                V v_y = ((v_H / V(2)) + (((v_r - ((v_Rn - V(1)) / V(2))) * v_size) * v_leadK));
                V v_it = record({{L"text"_k, v_t}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, v_x0}, {L"y"_k, v_y}, {L"track"_k, V(0.04)}});
                V v_tIn = (v_r * V(0.11));
                if(V(v_r == v_mainR)){
                    (v_bb = root[L"mainDraw"_k]({v_env, assign({v_it, record({{L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_r * V(2.5))}})})}));
                }else{
                    V v_dist = (V(std::abs(((v_r - v_mainR)).number())) / maximum({V(1), (v_Rn - V(1))}));
                    V v_a = ((root[L"clamp"_k]({((v_lt - v_tIn) / V(0.12))}) * v_out) * (V(0.75) - (V(0.45) * v_dist)));
                    if(V(v_a > V(0))){
                        v_env.invoke(L"draw"_k, {assign({v_it, record({{L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})})});
                    }
                }
                if(v_Pm[L"idx"_k]){
                    V v_a = (root[L"clamp"_k]({((v_lt - v_tIn) / V(0.12))}) * v_out);
                    if(V(v_a > V(0))){
                        v_label({v_env, v_pad2({root[L"glyphCount"_k]({v_t})}), ((v_x0 + v_fw) + (v_size * V(0.5))), v_y, record({{L"alpha"_k, (v_a * V(0.85))}, {L"size"_k, minimum({v_labelSize({v_env}), (v_size * V(0.4))})}, {L"color"_k, (V(v_r == v_mainR) ? v_accentOn({v_sc}) : v_sc[L"sub"_k])}})});
                    }
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"tyVRuler"_v, record({
        {L"name"_k, L"縦目盛り"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"vcols"_v},
        {L"w"_k, V(0.9)},
        {L"portrait"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args116) mutable -> V {
            V v_n = args116[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args117) mutable -> V {
            V v_rng = args117[0];
            V v_cut = args117[1];
            V v_st = args117[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"lab"_k, v_rng.invoke(L"pick"_k, {list({L"time"_v, L"time"_v, L"roma"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args118) mutable -> V {
            V v_env = args118[0];
            V item119 = v_env;
            V v_W = item119[L"W"_k];
            V v_H = item119[L"H"_k];
            V v_sc = item119[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s　]+", L"g"), L"　"_v});
            V v_tr = V(0.14);
            V v_size = minimum({root[L"fitSize"_k]({v_txt, v_Pm[L"font"_k], (v_W * V(0.3)), (v_H * V(0.78)), record({{L"vertical"_k, V(true)}, {L"track"_k, v_tr}})}), (v_W * V(0.2)), (v_H * V(0.2))});
            V v_cx = ((v_W / V(2)) - ((v_Pm[L"side"_k] * v_size) * V(0.9)));
            V v_it = record({{L"text"_k, v_txt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, (v_H / V(2))}, {L"vertical"_k, V(true)}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_gl = v_glyphPts({v_it});
            if(V(!v_gl[L"length"_k])){
                return v_bb;
            }
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_mono = v_monoF({v_env});
            V v_rx = (v_cx + ((v_Pm[L"side"_k] * v_size) * V(0.85)));
            V v_y0 = (v_gl[V(0)][L"y"_k] - (v_size * V(0.7)));
            V v_y1 = (v_gl[(v_gl[L"length"_k] - V(1))][L"y"_k] + (v_size * V(0.7)));
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_lt / V(0.7))})}) * v_out);
            if(V(v_e <= V(0))){
                return v_bb;
            }
            v_env.invoke(L"line"_k, {list({list({v_rx, v_y0}), list({v_rx, root[L"lerp"_k]({v_y0, v_y1, v_e})})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
            V v_fs = root[L"clamp"_k]({(v_size * V(0.2)), V(10), V(24)});
            V v_n = v_gl[L"length"_k];
            V v_rom = V(v_Pm[L"lab"_k] == L"roma"_v);
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args120) mutable -> V {
                V v_g = args120[0];
                V v_i = args120[1];
                V v_a = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(((v_lt - V(0.1)) - (v_i * V(0.05))) / V(0.25))})}) * v_out);
                if(V(v_a <= V(0))){
                    return V{};
                }
                v_env.invoke(L"line"_k, {list({list({v_rx, v_g[L"y"_k]}), list({(v_rx + ((v_Pm[L"side"_k] * v_size) * V(0.3))), v_g[L"y"_k]})}), v_sc[L"sub"_k], v_lw, (V(0.9) * v_a), V(false)});
                if(V(v_i < (v_n - V(1)))){
                    V v_ym = ((v_g[L"y"_k] + v_gl[(v_i + V(1))][L"y"_k]) / V(2));
                    v_env.invoke(L"line"_k, {list({list({v_rx, v_ym}), list({(v_rx + ((v_Pm[L"side"_k] * v_size) * V(0.14))), v_ym})}), v_sc[L"sub"_k], v_lw, (V(0.5) * v_a), V(false)});
                }
                V v_t = V(nullptr);
                if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_g[L"ch"_k]});})(root[L"isHira"_k]({v_g[L"ch"_k]})) : t;})(v_rom)){
                    (v_t = ([&](V t)->V{return bool(t) ? t : V(nullptr);})(([&](V t)->V{return bool(t) ? t : L""_v;})(root[L"romaji"_k]({v_g[L"ch"_k]})).invoke(L"toUpperCase"_k)));
                }
                if(V(!v_t)){
                    (v_t = root[L"fmtTime"_k]({(v_cut[L"start"_k] + ((v_cut[L"dur"_k] * v_i) / v_n))}));
                }
                v_label({v_env, v_t, (v_rx + ((v_Pm[L"side"_k] * v_size) * V(0.45))), v_g[L"y"_k], record({{L"alpha"_k, v_a}, {L"size"_k, v_fs}, {L"align"_k, (V(v_Pm[L"side"_k] > V(0)) ? L"left"_v : L"right"_v)}})});
                return {};
            })});
            V v_u = root[L"clamp"_k]({(v_lt / maximum({V(0.3), (v_cut[L"dur"_k] * V(0.92))}))});
            V v_py = root[L"lerp"_k]({v_gl[V(0)][L"y"_k], v_gl[(v_n - V(1))][L"y"_k], v_u});
            V v_ts = (v_fs * V(0.7));
            V v_ac = v_accentOn({v_sc});
            v_env.invoke(L"poly"_k, {list({list({(v_rx - (v_Pm[L"side"_k] * V(2))), v_py}), list({(v_rx - (v_Pm[L"side"_k] * (v_ts * V(1.4)))), (v_py - v_ts)}), list({(v_rx - (v_Pm[L"side"_k] * (v_ts * V(1.4)))), (v_py + v_ts)})}), v_ac, v_e, V(false)});
            return v_bb;
        })}
    })});
    v_reg({L"tyFullTrack"_v, record({
        {L"name"_k, L"全幅字送り"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args121) mutable -> V {
            V v_n = args121[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args122) mutable -> V {
            V v_rng = args122[0];
            V v_cut = args122[1];
            V v_st = args122[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"body"_v})})})}, {L"caps"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args123) mutable -> V {
            V v_env = args123[0];
            V item124 = v_env;
            V v_W = item124[L"W"_k];
            V v_H = item124[L"H"_k];
            V v_sc = item124[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_s = v_slotsOf({v_cut[L"text"_k]});
            V v_k = v_s[L"length"_k];
            V v_m0 = (v_port ? (v_H * V(0.08)) : (v_W * V(0.06)));
            V v_size = (v_port ? minimum({(v_W * V(0.24)), ((((v_port ? v_H : v_W) - (v_m0 * V(2))) / v_k) * V(0.8)), (v_H * V(0.11))}) : minimum({(v_H * V(0.2)), (((v_W - (v_m0 * V(2))) / v_k) * V(0.8))}));
            V v_m = (v_m0 + (v_size * V(0.5)));
            V v_span = ((v_port ? v_H : v_W) - (v_m * V(2)));
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_bb = V(nullptr);
            V v_gi = V(0);
            v_s.invoke(L"forEach"_k, {formula([&](Arguments args125) mutable -> V {
                V v_ch = args125[0];
                V v_i = args125[1];
                if(v_isSp({v_ch})){
                    return V{};
                }
                V v_u = (V(v_k > V(1)) ? (v_i / (v_k - V(1))) : V(0.5));
                V v_x = (v_port ? (v_W / V(2)) : (v_m + (v_span * v_u)));
                V v_y = (v_port ? (v_m + (v_span * v_u)) : (v_H / V(2)));
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_gi++)}})})}));
                return {};
            })});
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.05)) / V(0.8))})}) * v_out);
            if(V(v_e > V(0))){
                if(v_Pm[L"rule"_k]){
                    if(V(!v_port)){
                        V v_y = ((v_H / V(2)) + (v_size * V(0.68)));
                        v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - ((v_span / V(2)) * v_e)), v_y}), list({((v_W / V(2)) + ((v_span / V(2)) * v_e)), v_y})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                    }else{
                        V v_x = ((v_W / V(2)) + (v_size * V(0.7)));
                        v_env.invoke(L"line"_k, {list({list({v_x, ((v_H / V(2)) - ((v_span / V(2)) * v_e))}), list({v_x, ((v_H / V(2)) + ((v_span / V(2)) * v_e))})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                    }
                }
                if(v_Pm[L"caps"_k]){
                    V v_ls = v_labelSize({v_env});
                    V v_cap = string(([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k).invoke(L"slice"_k, {V(0), V(40)});
                    if(V(!v_port)){
                        v_label({v_env, v_cap, v_m, (((v_H / V(2)) - (v_size * V(0.62))) - v_ls), record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, v_ls}, {L"font"_k, v_bodyF({v_env})}, {L"track"_k, V(0.14)}})});
                        v_label({v_env, (L"No."_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))})) + L"  "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]}))), (v_W - v_m), (((v_H / V(2)) - (v_size * V(0.62))) - v_ls), record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, v_ls}, {L"align"_k, L"right"_v}})});
                    }else{
                        v_label({v_env, (L"No."_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))}))), ((v_W / V(2)) - (v_size * V(0.7))), (v_m - (v_size * V(0.9))), record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, v_ls}, {L"align"_k, L"right"_v}})});
                        v_label({v_env, root[L"fmtTime"_k]({v_cut[L"start"_k]}), ((v_W / V(2)) + (v_size * V(0.7))), ((v_H - v_m) + (v_size * V(0.9))), record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, v_ls}})});
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"tyStatCount"_v, record({
        {L"name"_k, L"字数表示"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args126) mutable -> V {
            V v_n = args126[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args127) mutable -> V {
            V v_rng = args127[0];
            V v_cut = args127[1];
            V v_st = args127[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"nf"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"mono"_v})})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args128) mutable -> V {
            V v_env = args128[0];
            V item129 = v_env;
            V v_W = item129[L"W"_k];
            V v_H = item129[L"H"_k];
            V v_sc = item129[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_nG = root[L"glyphCount"_k]({v_txt});
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(8), V(5)});
            V v_o = record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.03)}});
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = v_labelSize({v_env});
            V v_latin = V(!regex(L"[^\\x00-\\x7f]", L"").invoke(L"test"_k, {v_txt}));
            V v_cnt = round((v_nG * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.9))})})));
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.05)) / V(0.7))})}) * v_out);
            V v_it;
            V v_nx;
            V v_ny;
            V v_ns;
            if(V(!v_port)){
                V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.5)), (v_H * V(0.54)), v_o}), (v_H * V(0.2))});
                (v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.08))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
                V v_rx = (v_W * V(0.65));
                if(V(v_e > V(0))){
                    v_env.invoke(L"line"_k, {list({list({v_rx, ((v_H / V(2)) - ((v_H * V(0.22)) * v_e))}), list({v_rx, ((v_H / V(2)) + ((v_H * V(0.22)) * v_e))})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                }
                (v_nx = (v_rx + (v_W * V(0.04))));
                (v_ny = ((v_H / V(2)) - (v_H * V(0.05))));
                (v_ns = (v_H * V(0.26)));
            }else{
                V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.42)), v_o}), (v_W * V(0.18))});
                (v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.08))}, {L"y"_k, (v_H * V(0.36))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o}));
                V v_ry = (v_H * V(0.62));
                if(V(v_e > V(0))){
                    v_env.invoke(L"line"_k, {list({list({(v_W * V(0.08)), v_ry}), list({((v_W * V(0.08)) + ((v_W * V(0.84)) * v_e)), v_ry})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                }
                (v_nx = (v_W * V(0.08)));
                (v_ny = (v_ry + (v_H * V(0.1))));
                (v_ns = (v_W * V(0.3)));
            }
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            (v_ns = minimum({v_ns, (((v_W * V(0.93)) - v_nx) / maximum({V(0.3), root[L"measure"_k]({record({{L"text"_k, L"00"_v}, {L"font"_k, v_Pm[L"nf"_k]}, {L"size"_k, V(1)}})})[L"w"_k]}))}));
            if(V(v_e > V(0))){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad2({v_cnt})}, {L"font"_k, v_Pm[L"nf"_k]}, {L"size"_k, v_ns}, {L"align"_k, L"left"_v}, {L"x"_k, v_nx}, {L"y"_k, v_ny}, {L"color"_k, (v_Pm[L"acc"_k] ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})});
                V v_y2 = (v_ny + (v_ns * V(0.62)));
                v_label({v_env, (v_latin ? L"CHARACTERS"_v : L"文字 / CHARACTERS"_v), v_nx, v_y2, record({{L"alpha"_k, v_e}, {L"size"_k, v_ls}, {L"font"_k, (v_latin ? v_monoF({v_env}) : v_bodyF({v_env}))}})});
                v_label({v_env, (L"LINE "_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))})) + L"  ─  "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]}))), v_nx, (v_y2 + (v_ls * V(1.8))), record({{L"alpha"_k, (v_e * V(0.8))}, {L"size"_k, (v_ls * V(0.85))}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"tyMargin"_v, record({
        {L"name"_k, L"余白"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(0.8)},
        {L"emph"_k, V(0.4)},
        {L"fits"_k, formula([=](Arguments args130) mutable -> V {
            V v_n = args130[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args131) mutable -> V {
            V v_rng = args131[0];
            V v_cut = args131[1];
            V v_st = args131[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({L"bl"_v, L"bl"_v, L"tr"_v, L"br"_v, L"lc"_v})})}, {L"mark"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args132) mutable -> V {
            V v_env = args132[0];
            V item133 = v_env;
            V v_W = item133[L"W"_k];
            V v_H = item133[L"H"_k];
            V v_sc = item133[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_mt = (V(root[L"glyphCount"_k]({v_txt}) > (v_port ? V(9) : V(14))) ? v_splitL({v_txt, (v_port ? V(8) : V(12))}) : v_txt);
            V v_size = minimum({(v_M * V(0.068)), root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.66)), (v_H * V(0.22)), record({{L"track"_k, V(0.1)}, {L"lead"_k, V(1.4)}})})});
            V v_right = ([&](V t)->V{return bool(t) ? t : V(v_Pm[L"pos"_k] == L"br"_v);})(V(v_Pm[L"pos"_k] == L"tr"_v));
            V v_y = (V(v_Pm[L"pos"_k] == L"tr"_v) ? (v_H * V(0.2)) : (V(v_Pm[L"pos"_k] == L"lc"_v) ? (v_H * V(0.5)) : (v_H * V(0.8))));
            V v_x = (v_right ? (v_W * V(0.92)) : (v_W * V(0.08)));
            V v_it = record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, (v_right ? L"right"_v : L"left"_v)}, {L"track"_k, V(0.1)}, {L"lead"_k, V(1.4)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_m = root[L"measure"_k]({v_it});
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = (v_labelSize({v_env}) * V(0.9));
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.2)) / V(0.9))})}) * v_out);
            if(V(v_e > V(0))){
                V v_tx0 = (v_right ? (v_x - v_m[L"w"_k]) : v_x);
                V v_tx1 = (v_right ? v_x : (v_x + v_m[L"w"_k]));
                V v_ly = ((v_y - (v_m[L"h"_k] / V(2))) - (v_ls * V(1.4)));
                v_label({v_env, (L""_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))})) + L"  —  "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]}))), (v_right ? v_x : v_x), v_ly, record({{L"alpha"_k, (v_e * V(0.9))}, {L"size"_k, v_ls}, {L"align"_k, (v_right ? L"right"_v : L"left"_v)}})});
                V v_a0 = (v_right ? (v_tx0 - (v_size * V(0.8))) : (v_tx1 + (v_size * V(0.8))));
                V v_a1 = (v_right ? (v_W * V(0.08)) : (v_W * V(0.92)));
                if(V(((v_a1 - v_a0) * (v_right ? (-V(1)) : V(1))) > (v_W * V(0.05)))){
                    V v_yl = (v_y + (V(root[L"glyphCount"_k]({v_mt}) > V(0)) ? V(0) : V(0)));
                    v_env.invoke(L"line"_k, {list({list({v_a0, v_yl}), list({root[L"lerp"_k]({v_a0, v_a1, v_e}), v_yl})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                    if(v_Pm[L"mark"_k]){
                        V v_q = (v_size * V(0.16));
                        v_env.invoke(L"rect"_k, {(root[L"lerp"_k]({v_a0, v_a1, v_e}) - (v_q / V(2))), (v_yl - (v_q / V(2))), v_q, v_q, v_accentOn({v_sc}), v_e, V(false)});
                    }
                }
                V v_rom = v_romaOf({v_txt});
                if(v_rom){
                    v_label({v_env, v_rom, (v_right ? v_x : v_x), ((v_y + (v_m[L"h"_k] / V(2))) + (v_ls * V(1.3))), record({{L"alpha"_k, (v_e * V(0.75))}, {L"size"_k, (v_ls * V(0.9))}, {L"align"_k, (v_right ? L"right"_v : L"left"_v)}, {L"track"_k, V(0.3)}})});
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"tyRotBlock"_v, record({
        {L"name"_k, L"回転ブロック"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"sideways"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args134) mutable -> V {
            V v_n = args134[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(4)));
        })},
        {L"plan"_k, formula([=](Arguments args135) mutable -> V {
            V v_rng = args135[0];
            V v_cut = args135[1];
            V v_st = args135[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"fb"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"rot"_k, v_rng.invoke(L"pick"_k, {list({(-V(90)), (-V(90)), V(90)})})}, {L"accent"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args136) mutable -> V {
            V v_env = args136[0];
            V item137 = v_env;
            V v_W = item137[L"W"_k];
            V v_H = item137[L"H"_k];
            V v_sc = item137[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_arr = v_slotsOf({v_cut[L"text"_k]});
            V v_n = v_arr[L"length"_k];
            V v_ws = ([&](V t)->V{return bool(t) ? t : list({});})(v_cut[L"words"_k]).invoke(L"map"_k, {formula([](Arguments args)->V{return string(args[0]);})});
            V v_cutAt = maximum({V(1), round((v_n * V(0.36)))});
            if(V(v_ws[L"length"_k] >= V(2))){
                V v_l0 = flatten({v_ws[V(0)].invoke(L"trim"_k)})[L"length"_k];
                if(([&](V t)->V{return bool(t) ? V(v_l0 <= V(std::ceil(((v_n * V(0.55))).number()))) : t;})(V(v_l0 >= V(1)))){
                    (v_cutAt = v_l0);
                }
            }
            while(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_arr[v_cutAt]});})(root[L"isSmallKana"_k]({v_arr[v_cutAt]})) : t;})(V(v_cutAt < (v_n - V(1))))){
                verifyBudget();
                (v_cutAt++);
            }
            V v_A = ([&](V t)->V{return bool(t) ? t : v_arr[V(0)];})(v_arr.invoke(L"slice"_k, {V(0), v_cutAt}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k));
            V v_B = ([&](V t)->V{return bool(t) ? t : v_arr[(v_n - V(1))];})(v_arr.invoke(L"slice"_k, {v_cutAt}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k));
            V v_labelA = V(false);
            if(v_isLatinT({v_cut[L"text"_k]})){
                V v_t = string(v_cut[L"text"_k]).invoke(L"trim"_k);
                V v_sp = v_t.invoke(L"indexOf"_k, {L" "_v});
                if(V(v_sp > V(0))){
                    (v_A = v_t.invoke(L"slice"_k, {V(0), v_sp}));
                    (v_B = v_t.invoke(L"slice"_k, {(v_sp + V(1))}).invoke(L"trim"_k));
                }else{
                    (v_A = (L"LINE "_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))}))));
                    (v_B = v_t);
                    (v_labelA = V(true));
                }
            }
            V v_Hb = (v_port ? (v_H * V(0.44)) : (v_H * V(0.62)));
            V v_wA100 = root[L"measure"_k]({record({{L"text"_k, v_A}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, V(0.02)}})})[L"w"_k];
            V v_sizeA = minimum({((v_Hb / v_wA100) * V(100)), (v_port ? (v_W * V(0.3)) : (v_W * V(0.24))), (v_labelA ? (minimum({v_W, v_H}) * V(0.06)) : V(1000000000))});
            V v_gap = (v_sizeA * V(0.28));
            V v_Wb = (((v_port ? (v_W * V(0.86)) : minimum({(v_W * V(0.84)), (v_Hb * V(2.4))})) - v_sizeA) - v_gap);
            V v_best = V(nullptr);
            V v_nB = root[L"glyphCount"_k]({v_B});
            for(V v_Lc = V(1); V(v_Lc <= V(3)); (v_Lc++)){
                verifyBudget();
                if(V(v_Lc > v_nB)){
                    break;
                }
                V v_bt = (V(v_Lc == V(1)) ? v_B : v_splitL({v_B, V(std::ceil(((v_nB / v_Lc)).number()))}));
                if(([&](V t)->V{return bool(t) ? v_isLatinT({v_B}) : t;})(V(v_Lc > V(1)))){
                    V v_ws = v_B.invoke(L"split"_k, {regex(L"\\s+", L"")});
                    if(V(v_ws[L"length"_k] < v_Lc)){
                        break;
                    }
                    (v_bt = v_groupLines({v_ws.invoke(L"map"_k, {formula([&](Arguments args138) mutable -> V {
                        V v_w = args138[0];
                        V v_i = args138[1];
                        return ((v_i ? L" "_v : L""_v) + v_w);
                    })}), v_Lc}).invoke(L"join"_k, {L"\n"_v}));
                }
                V v_s = minimum({root[L"fitSize"_k]({v_bt, v_Pm[L"fb"_k], v_Wb, v_Hb, record({{L"lead"_k, V(1.08)}, {L"track"_k, V(0.02)}})}), (v_Hb * V(0.6))});
                if(([&](V t)->V{return bool(t) ? t : V(v_s > (v_best[L"s"_k] * V(1.05)));})(V(!v_best))){
                    (v_best = record({{L"bt"_k, v_bt}, {L"s"_k, v_s}}));
                }
            }
            V v_mB = root[L"measure"_k]({record({{L"text"_k, v_best[L"bt"_k]}, {L"font"_k, v_Pm[L"fb"_k]}, {L"size"_k, v_best[L"s"_k]}, {L"lead"_k, V(1.08)}, {L"track"_k, V(0.02)}})});
            V v_wA = ((v_wA100 * v_sizeA) / V(100));
            V v_tot = ((v_sizeA + v_gap) + v_mB[L"w"_k]);
            V v_xA = (((v_W / V(2)) - (v_tot / V(2))) + (v_sizeA / V(2)));
            V v_xB = ((v_xA + (v_sizeA / V(2))) + v_gap);
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_bh = maximum({v_wA, v_mB[L"h"_k]});
            if(v_Pm[L"rule"_k]){
                V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.6))})}) * v_out);
                if(V(v_e > V(0))){
                    v_env.invoke(L"line"_k, {list({list({((v_xA + (v_sizeA / V(2))) + (v_gap / V(2))), ((v_H / V(2)) - ((v_bh / V(2)) * v_e))}), list({((v_xA + (v_sizeA / V(2))) + (v_gap / V(2))), ((v_H / V(2)) + ((v_bh / V(2)) * v_e))})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                }
            }
            V v_itA = record({{L"text"_k, v_A}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sizeA}, {L"x"_k, v_xA}, {L"y"_k, (v_H / V(2))}, {L"rot"_k, v_Pm[L"rot"_k]}, {L"track"_k, V(0.02)}, {L"color"_k, (v_Pm[L"accent"_k] ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, V(0)}});
            if(v_labelA){
                v_env.invoke(L"draw"_k, {assign({v_itA, record({{L"font"_k, v_monoF({v_env})}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.4))})}) * v_out)}, {L"ghost"_k, V(false)}})})});
            }else{
                root[L"mainDraw"_k]({v_env, v_itA});
            }
            root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_best[L"bt"_k]}, {L"font"_k, v_Pm[L"fb"_k]}, {L"size"_k, v_best[L"s"_k]}, {L"x"_k, v_xB}, {L"y"_k, (v_H / V(2))}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.08)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(3)}})});
            return v_bbRect({(v_xA - (v_sizeA / V(2))), ((v_H / V(2)) - (v_bh / V(2))), (v_xB + v_mB[L"w"_k]), ((v_H / V(2)) + (v_bh / V(2)))});
        })}
    })});
    v_reg({L"tySquare"_v, record({
        {L"name"_k, L"方形組"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"gridCells"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args139) mutable -> V {
            V v_n = args139[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args140) mutable -> V {
            V v_rng = args140[0];
            V v_cut = args140[1];
            V v_st = args140[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"order"_k, v_rng.invoke(L"pick"_k, {list({L"yoko"_v, L"yoko"_v, L"tate"_v})})}, {L"frame"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args141) mutable -> V {
            V v_env = args141[0];
            V item142 = v_env;
            V v_W = item142[L"W"_k];
            V v_H = item142[L"H"_k];
            V v_sc = item142[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_chars = flatten({v_clean({v_cut[L"text"_k]})});
            V v_n = v_chars[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_tate = V(v_Pm[L"order"_k] == L"tate"_v);
            V v_a = V(std::ceil((V(std::sqrt((v_n).number()))).number()));
            V v_b = V(std::ceil(((v_n / v_a)).number()));
            V v_cols = (v_tate ? v_b : v_a);
            V v_rows = (v_tate ? v_a : v_b);
            V v_cell = minimum({((v_W * V(0.78)) / v_cols), ((v_H * V(0.74)) / v_rows), (v_M * V(0.3))});
            V v_x0 = ((v_W / V(2)) - ((v_cols * v_cell) / V(2)));
            V v_y0 = ((v_H / V(2)) - ((v_rows * v_cell) / V(2)));
            V v_ki = v_keyIndex({v_chars, L"kanji"_v});
            V v_out = v_outK({v_env});
            V v_lw = v_hair({v_env});
            V v_ls = v_labelSize({v_env});
            V v_bb = V(nullptr);
            V v_pos = formula([=](Arguments args143) mutable -> V {
                V v_i = args143[0];
                return (v_tate ? list({((v_cols - V(1)) - V(std::floor(((v_i / v_rows)).number()))), (v_i % v_rows)}) : list({(v_i % v_cols), V(std::floor(((v_i / v_cols)).number()))}));
            });
            for(V v_i = V(0); V(v_i < (v_cols * v_rows)); (v_i++)){
                verifyBudget();
                V item144 = v_pos({v_i});
                V v_c = item144[0u];
                V v_r = item144[1u];
                V v_x = (v_x0 + ((v_c + V(0.5)) * v_cell));
                V v_y = (v_y0 + ((v_r + V(0.5)) * v_cell));
                if(V(v_i < v_n)){
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_chars[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_cell * V(0.9))}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"vertical"_k, v_tate}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_i == v_ki) : t;})(v_Pm[L"acc"_k]) ? v_accentOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, v_i}})})}));
                }else{
                    V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_lt - V(0.2)) - (v_i * V(0.03))) / V(0.3))}), V(2)}) * v_out);
                    V v_s = (v_cell * V(0.08));
                    if(V(v_q > V(0))){
                        v_env.invoke(L"line"_k, {list({list({(v_x - (v_s * v_q)), v_y}), list({(v_x + (v_s * v_q)), v_y})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                        v_env.invoke(L"line"_k, {list({list({v_x, (v_y - (v_s * v_q))}), list({v_x, (v_y + (v_s * v_q))})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                    }
                }
            }
            if(v_Pm[L"frame"_k]){
                V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.05)) / V(0.7))})}) * v_out);
                if(V(v_e > V(0))){
                    V v_xa = v_x0;
                    V v_xb = (v_x0 + (v_cols * v_cell));
                    V v_g = (v_cell * V(0.12));
                    v_env.invoke(L"line"_k, {list({list({v_xa, (v_y0 - v_g)}), list({root[L"lerp"_k]({v_xa, v_xb, v_e}), (v_y0 - v_g)})}), v_sc[L"fg"_k], maximum({V(2), (v_lw * V(2.4))}), V(0.9), V(false)});
                    v_env.invoke(L"line"_k, {list({list({v_xb, ((v_y0 + (v_rows * v_cell)) + v_g)}), list({root[L"lerp"_k]({v_xb, v_xa, v_e}), ((v_y0 + (v_rows * v_cell)) + v_g)})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                    v_label({v_env, (L""_v + string(v_cols) + L"×"_v + string(v_rows)), v_xb, (((v_y0 + (v_rows * v_cell)) + v_g) + (v_ls * V(1.1))), record({{L"align"_k, L"right"_v}, {L"alpha"_k, v_e}, {L"size"_k, (v_ls * V(0.9))}})});
                    v_label({v_env, (v_tate ? L"縦組"_v : L"YOKO"_v), v_xa, (((v_y0 + (v_rows * v_cell)) + v_g) + (v_ls * V(1.1))), record({{L"alpha"_k, (v_e * V(0.8))}, {L"size"_k, (v_ls * V(0.9))}, {L"font"_k, (v_tate ? v_bodyF({v_env}) : v_monoF({v_env}))}})});
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"tyLineFocus"_v, record({
        {L"name"_k, L"行中強調"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args145) mutable -> V {
            V v_n = args145[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args146) mutable -> V {
            V v_rng = args146[0];
            V v_cut = args146[1];
            V v_st = args146[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"body"_v})})})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"bar"_v, L"dot"_v, L"box"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args147) mutable -> V {
            V v_env = args147[0];
            V item148 = v_env;
            V v_W = item148[L"W"_k];
            V v_H = item148[L"H"_k];
            V v_sc = item148[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_cutT = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_line = string(([&](V t)->V{return bool(t) ? t : v_cutT;})(v_cut[L"lineText"_k])).invoke(L"trim"_k);
            if(V(root[L"glyphCount"_k]({v_line}) > V(36))){
                (v_line = v_cutT);
            }
            V v_nsI = formula([=](Arguments args149) mutable -> V {
                V v_s = args149[0];
                V v_end = args149[1];
                return flatten({v_s}).invoke(L"slice"_k, {V(0), v_end}).invoke(L"filter"_k, {formula([&](Arguments args150) mutable -> V {
                    V v_c = args150[0];
                    return V(!regex(L"\\s", L"").invoke(L"test"_k, {v_c}));
                })})[L"length"_k];
            });
            V v_s0;
            V v_s1;
            V v_same = V(false);
            V v_at = v_line.invoke(L"indexOf"_k, {v_cutT});
            if(([&](V t)->V{return bool(t) ? t : V(v_line == v_cutT);})(V(v_at < V(0)))){
                (v_line = v_cutT);
                (v_same = V(true));
                V v_arr = flatten({v_line});
                V v_ki = v_keyIndex({v_arr, L"kanji"_v});
                V v_ke = v_ki;
                if(root[L"isKanji"_k]({v_arr[v_ki]})){
                    while(([&](V t)->V{return bool(t) ? root[L"isKanji"_k]({v_arr[(v_ke + V(1))]}) : t;})(V((v_ke + V(1)) < v_arr[L"length"_k]))){
                        verifyBudget();
                        (v_ke++);
                    }
                }else{
                    while(([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_arr[(v_ke + V(1))]})) : t;})(([&](V t)->V{return bool(t) ? V(!v_isSp({v_arr[(v_ke + V(1))]})) : t;})(([&](V t)->V{return bool(t) ? V((v_ke - v_ki) < V(2)) : t;})(V((v_ke + V(1)) < v_arr[L"length"_k]))))){
                        verifyBudget();
                        (v_ke++);
                    }
                }
                if(v_isLatinT({v_line})){
                    // Longest Latin word, measured in full Unicode clusters.
                    auto tokens=v_line.each();
                    unsigned first=0,longest=0;
                    for(unsigned i=0;i<=tokens.size();++i){
                        if(i<tokens.size()&&tokens[i]!=L" "_v&&tokens[i]!=L"　"_v&&tokens[i]!=L"\n"_v)continue;
                        if(i-first>longest){v_ki=first;v_ke=i-1;longest=i-first;}
                        first=i+1;
                    }
                }
                (v_s0 = v_nsI({v_line, v_ki}));
                (v_s1 = v_nsI({v_line, (v_ke + V(1))}));
            }else{
                V v_pre = flatten({v_line.invoke(L"slice"_k, {V(0), v_at})})[L"length"_k];
                (v_s0 = v_nsI({v_line, v_pre}));
                (v_s1 = (v_s0 + root[L"glyphCount"_k]({v_cutT})));
            }
            V v_nAll = root[L"glyphCount"_k]({v_line});
            V v_mt = (V(v_nAll > (v_port ? V(7) : V(12))) ? v_splitL({v_line, V(std::ceil(((v_nAll / V(std::ceil(((v_nAll / (v_port ? V(6) : V(11)))).number())))).number()))}) : v_line);
            V v_o = record({{L"lead"_k, V(1.7)}, {L"track"_k, V(0.08)}});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * V(0.56)), v_o}), (v_M * V(0.12))});
            V v_it = assign({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}}), v_o});
            V v_gl = v_glyphPts({v_it});
            V v_out = v_outK({v_env});
            V v_ac = v_accentOn({v_sc});
            V v_dimA = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.3))})}) * v_out);
            V v_bb = V(nullptr);
            V v_j = V(0);
            V v_spanBy = cache();
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args151) mutable -> V {
                V v_g = args151[0];
                V v_i = args151[1];
                if(([&](V t)->V{return bool(t) ? V(v_i < v_s1) : t;})(V(v_i >= v_s0))){
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_g[L"y"_k]}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_j++)}})})}));
                    V v_L = ([&](V t)->V{return bool(t) ? t : record({{L"a"_k, V(1000000000)}, {L"b"_k, (-V(1000000000))}, {L"g"_k, list({})}});})(v_spanBy.invoke(L"get"_k, {v_g[L"li"_k]}));
                    (v_L.at(L"a"_k) = minimum({v_L[L"a"_k], (v_g[L"x"_k] - (v_g[L"w"_k] / V(2)))}));
                    (v_L.at(L"b"_k) = maximum({v_L[L"b"_k], (v_g[L"x"_k] + (v_g[L"w"_k] / V(2)))}));
                    v_L[L"g"_k].invoke(L"push"_k, {v_g});
                    v_spanBy.invoke(L"set"_k, {v_g[L"li"_k], v_L});
                }else{
                    if(V(v_dimA > V(0))){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_g[L"y"_k]}, {L"color"_k, (v_same ? v_sc[L"fg"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, (v_dimA * (v_same ? V(0.5) : V(0.42)))}, {L"ghost"_k, V(false)}})});
                    }
                }
                return {};
            })});
            V v_k = V(0);
            V sourceentry152 = v_spanBy.invoke(L"values"_k);
            for(V entry152 : sourceentry152.each()){
                verifyBudget();
                V v_L = entry152;
                V v_q = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(((v_lt - V(0.25)) - (v_k * V(0.1))) / V(0.5))})}) * v_out);
                (v_k++);
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_y = v_L[L"g"_k][V(0)][L"y"_k];
                if(V(v_Pm[L"mark"_k] == L"bar"_v)){
                    v_env.invoke(L"rect"_k, {v_L[L"a"_k], (v_y + (v_size * V(0.62))), ((v_L[L"b"_k] - v_L[L"a"_k]) * v_q), maximum({V(3), (v_size * V(0.07))}), v_ac, V(1), V(false)});
                }else{
                    if(V(v_Pm[L"mark"_k] == L"dot"_v)){
                        v_L[L"g"_k].invoke(L"forEach"_k, {formula([&](Arguments args153) mutable -> V {
                            V v_g = args153[0];
                            return v_env.invoke(L"circle"_k, {v_g[L"x"_k], (v_g[L"y"_k] - (v_size * V(0.72))), ((v_size * V(0.07)) * v_q), v_ac, V(nullptr), V(0), V(1), V(false)});
                        })});
                    }else{
                        v_env.invoke(L"rrect"_k, {(v_L[L"a"_k] - (v_size * V(0.14))), (v_y - (v_size * V(0.64))), ((v_L[L"b"_k] - v_L[L"a"_k]) + (v_size * V(0.28))), (v_size * V(1.28)), V(0), V(nullptr), v_q, V(false), v_ac, maximum({V(1.5), (v_size * V(0.03))})});
                    }
                }
            }
            return ([&](V t)->V{return bool(t) ? t : v_bbRect({(v_W * V(0.3)), (v_H * V(0.4)), (v_W * V(0.7)), (v_H * V(0.6))});})(v_bb);
        })}
    })});
}
}
