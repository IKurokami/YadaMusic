// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_layoutsD
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_layoutsD(V root){
    V v_chunksK=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"layoutsD"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, v_def, v_P});
    });
    V v_U = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_isPort = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return V(v_env[L"H"_k] > (v_env[L"W"_k] * V(1.08)));
    });
    V v_strip = formula([=](Arguments args4) mutable -> V {
        V v_t = args4[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_hasLatin = formula([=](Arguments args5) mutable -> V {
        V v_t = args5[0];
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_t});
    });
    V v_flat = formula([=](Arguments args6) mutable -> V {
        V v_t = args6[0];
        return (v_hasLatin({v_t}) ? string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}) : v_strip({v_t}));
    });
    V v_slotsOf = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        return flatten({v_flat({v_t})});
    });
    V v_fontsOf = formula([=](Arguments args8) mutable -> V {
        V v_st = args8[0];
        V v_roles = args8[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_bodyF = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_monoF = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_tin = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_d = fallback(args11[1], V(0));
        V v_len = fallback(args11[2], V(0.4));
        V v_ease = fallback(args11[3], v_E[L"outExpo"_k]);
        return v_ease({root[L"clamp"_k]({((v_env[L"lt"_k] - v_d) / maximum({V(0.01), v_len}))})});
    });
    V v_tout = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_box = formula([=](Arguments args13) mutable -> V {
        V v_x0 = args13[0];
        V v_y0 = args13[1];
        V v_x1 = args13[2];
        V v_y1 = args13[3];
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"boxes"_k, list({})}});
    });
    V v_UB = root[L"unionBB"_k];
    V v_pad2 = formula([=](Arguments args14) mutable -> V {
        V v_n = args14[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_lineNo = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        return v_pad2({(maximum({V(0), (v_env[L"cut"_k][L"line"_k] | V(0))}) + V(1))});
    });
    V v_smallSize = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        return root[L"clamp"_k]({(v_U({v_env}) * V(0.024)), V(13), V(32)});
    });
    V v_miAt = formula([=](Arguments args17) mutable -> V {
        V v_env = args17[0];
        V v_t = args17[1];
        return (maximum({V(0), v_t}) / maximum({V(0.005), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])}));
    });
    V v_gIn = formula([=](Arguments args18) mutable -> V {
        V v_env = args18[0];
        return ([&](V t)->V{return bool(t) ? V(v_env[L"pOut"_k] <= V(0)) : t;})(V(v_env[L"lt"_k] < V(0.6)));
    });
    V v_plateHold = formula([=](Arguments args19) mutable -> V {
        V v_env = args19[0];
        return V(!list({L"still"_v, L"jitter"_v, L"breathe"_v, L"glitchtick"_v}).invoke(L"includes"_k, {v_env[L"cut"_k][L"hold"_k]}));
    });
    V v_romajiOf = formula([=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        V v_c = v_strip({v_env[L"cut"_k][L"text"_k]});
        if(([&](V t)->V{return bool(t) ? t : V(!regex(L"[ぁ-ヿ]", L"").invoke(L"test"_k, {v_c}));})(v_hasLatin({v_c}))){
            return V(nullptr);
        }
        V v_r = root[L"romaji"_k]({v_c});
        return (v_r ? v_r.invoke(L"toUpperCase"_k) : V(nullptr));
    });
    V v_altCopy = formula([=](Arguments args21) mutable -> V {
        V v_env = args21[0];
        V v_c = v_env[L"cut"_k];
        if(([&](V t)->V{return bool(t) ? V(v_strip({v_c[L"lineText"_k]}) != v_strip({v_c[L"text"_k]})) : t;})(v_c[L"lineText"_k])){
            return v_flat({v_c[L"lineText"_k]});
        }
        return ([&](V t)->V{return bool(t) ? t : (L"No."_v + v_lineNo({v_env}));})(v_romajiOf({v_env}));
    });
    V v_lightOf = formula([=](Arguments args22) mutable -> V {
        V v_sc = args22[0];
        return (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > root[L"lum"_k]({v_sc[L"bg"_k]})) ? v_sc[L"fg"_k] : v_sc[L"bg"_k]);
    });
    V v_darkOf = formula([=](Arguments args23) mutable -> V {
        V v_sc = args23[0];
        return (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > root[L"lum"_k]({v_sc[L"bg"_k]})) ? v_sc[L"bg"_k] : v_sc[L"fg"_k]);
    });
    V v__onc = cache();
    V v_onCol = formula([=](Arguments args24) mutable -> V {
        V v_sc = args24[0];
        V v_fill = args24[1];
        V v_key = ((((v_fill + v_sc[L"bg"_k]) + v_sc[L"fg"_k]) + v_sc[L"ink"_k]) + v_sc[L"accent"_k]);
        V v_v = v__onc.invoke(L"get"_k, {v_key});
        if(v_v){
            return v_v;
        }
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry25 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"sub"_k]});
        for(V entry25 : sourceentry25.each()){
            verifyBudget();
            V v_c = entry25;
            if(([&](V t)->V{return bool(t) ? t : V(v_c == v_fill);})(V(!v_c))){
                continue;
            }
            V v_k = root[L"contrast"_k]({v_c, v_fill});
            if(V(v_k > v_bv)){
                (v_bv = v_k);
                (v_best = v_c);
            }
        }
        (v_v = (V(v_bv >= V(2.4)) ? v_best : (V(root[L"lum"_k]({v_fill}) > V(0.5)) ? L"#111111"_v : L"#FFFFFF"_v)));
        if(V(v__onc[L"size"_k] > V(300))){
            v__onc.invoke(L"clear"_k);
        }
        v__onc.invoke(L"set"_k, {v_key, v_v});
        return v_v;
    });
    V v_plateCol = formula([=](Arguments args26) mutable -> V {
        V v_sc = args26[0];
        V v_pref = args26[1];
        V sourceentry27 = v_pref;
        for(V entry27 : sourceentry27.each()){
            verifyBudget();
            V v_c = entry27;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.6)) : t;})(v_c)){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_shade = formula([=](Arguments args28) mutable -> V {
        V v_sc = args28[0];
        V v_c = args28[1];
        V v_s = args28[2];
        return (V(v_s >= V(0)) ? root[L"mix"_k]({v_c, v_lightOf({v_sc}), minimum({V(0.9), v_s})}) : root[L"mix"_k]({v_c, v_darkOf({v_sc}), minimum({V(0.9), (-v_s)})}));
    });
    V v_objCols = formula([=](Arguments args29) mutable -> V {
        V v_sc = args29[0];
        V v_out = list({});
        V sourceentry30 = list({v_sc[L"accent"_k], v_sc[L"fg"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k], v_sc[L"sub"_k]});
        for(V entry30 : sourceentry30.each()){
            verifyBudget();
            V v_c = entry30;
            if(([&](V t)->V{return bool(t) ? V(!v_out.invoke(L"includes"_k, {v_c})) : t;})(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.7)) : t;})(v_c))){
                v_out.invoke(L"push"_k, {v_c});
            }
        }
        return (v_out[L"length"_k] ? v_out : list({v_sc[L"fg"_k]}));
    });
    V v_adv = formula([=](Arguments args31) mutable -> V {
        V v_font = args31[0];
        V v_ch = args31[1];
        return (V(v_ch == L" "_v) ? V(0.34) : root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch}));
    });
    V v_splitWord = formula([=](Arguments args32) mutable -> V {
        V v_w = args32[0];
        V v_n = flatten({v_w})[L"length"_k];
        if(regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_w})){
            if(regex(L"[^\\x00-\\x7F]", L"").invoke(L"test"_k, {v_w})){
                V v_c = root[L"chunkText"_k]({v_w}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
                if(V(v_c[L"length"_k] > V(1))){
                    return v_c;
                }
            }
            return (V(v_n > V(10)) ? list({v_w.invoke(L"slice"_k, {V(0), V(std::ceil(((v_w[L"length"_k] / V(2))).number()))}), v_w.invoke(L"slice"_k, {V(std::ceil(((v_w[L"length"_k] / V(2))).number()))})}) : list({v_w}));
        }
        return (V(v_n < V(2)) ? list({v_w}) : root[L"splitLines"_k]({v_w, V(std::ceil(((v_n / V(2))).number()))}).invoke(L"split"_k, {L"\n"_v}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}));
    });
    bindFormula(v_chunksK, [=](Arguments args33) mutable -> V {
        V v_text = args33[0];
        V v_k = args33[1];
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        if(V(!v_t)){
            return list({L""_v});
        }
        V v_words = list({});
        if(([&](V t)->V{return bool(t) ? v_hasLatin({v_t}) : t;})(regex(L"\\s", L"").invoke(L"test"_k, {v_t}))){
            V v_ws = v_t.invoke(L"split"_k, {regex(L"\\s+", L"")}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            v_ws.invoke(L"forEach"_k, {formula([&](Arguments args34) mutable -> V {
                V v_w = args34[0];
                V v_i = args34[1];
                return v_words.invoke(L"push"_k, {record({{L"t"_k, v_w}, {L"sp"_k, V(v_i < (v_ws[L"length"_k] - V(1)))}})});
            })});
        }else{
            (v_words = root[L"chunkText"_k]({v_strip({v_t})}).invoke(L"map"_k, {formula([&](Arguments args35) mutable -> V {
                V v_w = args35[0];
                return record({{L"t"_k, v_w.invoke(L"trim"_k)}, {L"sp"_k, V(false)}});
            })}).invoke(L"filter"_k, {formula([&](Arguments args36) mutable -> V {
                V v_w = args36[0];
                return v_w[L"t"_k];
            })}));
        }
        if(V(!v_words[L"length"_k])){
            (v_words = list({record({{L"t"_k, v_t}, {L"sp"_k, V(false)}})}));
        }
        (v_k = maximum({V(1), minimum({v_k, root[L"glyphCount"_k]({v_t})})}));
        V v_gl = formula([=](Arguments args37) mutable -> V {
            V v_w = args37[0];
            return root[L"glyphCount"_k]({v_w[L"t"_k]});
        });
        V v_hard = collection(V{});
        V v_splitAt = formula([=](Arguments args38) mutable -> V {
            V v_idx = args38[0];
            V v_w = v_words[v_idx];
            V v_parts = v_splitWord({v_w[L"t"_k]});
            if(V(v_parts[L"length"_k] < V(2))){
                v_hard.invoke(L"add"_k, {v_w[L"t"_k]});
                return V(false);
            }
            v_words.call(L"splice"_k, flatten({list({v_idx}), list({V(1)}), v_parts.invoke(L"map"_k, {formula([&](Arguments args39) mutable -> V {
                V v_q = args39[0];
                V v_i = args39[1];
                return record({{L"t"_k, v_q}, {L"sp"_k, (V(v_i == (v_parts[L"length"_k] - V(1))) ? v_w[L"sp"_k] : V(false))}});
            })})}).items());
            return V(true);
        });
        for(V v_guard = V(0); ([&](V t)->V{return bool(t) ? V(v_guard < V(20)) : t;})(V(v_words[L"length"_k] < v_k)); (v_guard++)){
            verifyBudget();
            V v_bi = (-V(1));
            V v_bl = V(1);
            v_words.invoke(L"forEach"_k, {formula([&](Arguments args40) mutable -> V {
                V v_w = args40[0];
                V v_i = args40[1];
                if(([&](V t)->V{return bool(t) ? V(v_gl({v_w}) > v_bl) : t;})(V(!v_hard.invoke(L"has"_k, {v_w[L"t"_k]})))){
                    (v_bl = v_gl({v_w}));
                    (v_bi = v_i);
                }
                return {};
            })});
            if(V(v_bi < V(0))){
                break;
            }
            v_splitAt({v_bi});
        }
        V v_part = formula([=](Arguments ) mutable -> V {
            V v_n = v_words[L"length"_k];
            V v_kk = minimum({v_k, v_n});
            V v_L = v_words.invoke(L"map"_k, {formula([&](Arguments args42) mutable -> V {
                V v_w = args42[0];
                return (v_gl({v_w}) + V(0.4));
            })});
            V v_pre = list({V(0)});
            v_L.invoke(L"forEach"_k, {formula([&](Arguments args43) mutable -> V {
                V v_l = args43[0];
                return v_pre.invoke(L"push"_k, {(v_pre[(v_pre[L"length"_k] - V(1))] + v_l)});
            })});
            V v_tgt = (v_pre[v_n] / v_kk);
            V v_dp = from(record({{L"length"_k, (v_kk + V(1))}}), formula([=](Arguments ) mutable -> V {
                return array((v_n + V(1))).invoke(L"fill"_k, {V(INFINITY)});
            }));
            V v_by = from(record({{L"length"_k, (v_kk + V(1))}}), formula([=](Arguments ) mutable -> V {
                return array((v_n + V(1))).invoke(L"fill"_k, {V(0)});
            }));
            (v_dp[V(0)].at(V(0)) = V(0));
            for(V v_g = V(1); V(v_g <= v_kk); (v_g++)){
                verifyBudget();
                for(V v_i = v_g; V(v_i <= v_n); (v_i++)){
                    verifyBudget();
                    for(V v_j = (v_g - V(1)); V(v_j < v_i); (v_j++)){
                        verifyBudget();
                        V v_d = ((v_pre[v_i] - v_pre[v_j]) - v_tgt);
                        V v_v = (v_dp[(v_g - V(1))][v_j] + (v_d * v_d));
                        if(V(v_v < v_dp[v_g][v_i])){
                            (v_dp[v_g].at(v_i) = v_v);
                            (v_by[v_g].at(v_i) = v_j);
                        }
                    }
                }
            }
            V v_cuts = list({});
            V v_i = v_n;
            for(V v_g = v_kk; V(v_g >= V(1)); (v_g--)){
                verifyBudget();
                v_cuts.invoke(L"unshift"_k, {v_i});
                (v_i = v_by[v_g][v_i]);
            }
            V v_out = list({});
            V v_prev = V(0);
            V sourceentry46 = v_cuts;
            for(V entry46 : sourceentry46.each()){
                verifyBudget();
                V v_c = entry46;
                v_out.invoke(L"push"_k, {v_words.invoke(L"slice"_k, {v_prev, v_c})});
                (v_prev = v_c);
            }
            return v_out;
        });
        V v_groups = v_part({});
        for(V v_it = V(0); ([&](V t)->V{return bool(t) ? V(v_groups[L"length"_k] > V(1)) : t;})(V(v_it < V(3))); (v_it++)){
            verifyBudget();
            V v_lens = v_groups.invoke(L"map"_k, {formula([&](Arguments args47) mutable -> V {
                V v_g = args47[0];
                return v_g.invoke(L"reduce"_k, {formula([&](Arguments args48) mutable -> V {
                    V v_a = args48[0];
                    V v_w = args48[1];
                    return (v_a + v_gl({v_w}));
                }), V(0)});
            })});
            V v_mx = maximum(flatten({v_lens}).items());
            V v_mn = minimum(flatten({v_lens}).items());
            if(V(v_mx <= ((v_mn * V(1.7)) + V(1)))){
                break;
            }
            V v_big = v_groups[v_lens.invoke(L"indexOf"_k, {v_mx})];
            V v_bw = V(nullptr);
            V sourceentry49 = v_big;
            for(V entry49 : sourceentry49.each()){
                verifyBudget();
                V v_w = entry49;
                if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_gl({v_w}) > v_gl({v_bw}));})(V(!v_bw)) : t;})(([&](V t)->V{return bool(t) ? V(v_gl({v_w}) >= V(4)) : t;})(V(!v_hard.invoke(L"has"_k, {v_w[L"t"_k]}))))){
                    (v_bw = v_w);
                }
            }
            if(([&](V t)->V{return bool(t) ? t : V(!v_splitAt({v_words.invoke(L"indexOf"_k, {v_bw})}));})(V(!v_bw))){
                break;
            }
            (v_groups = v_part({}));
        }
        return v_groups.invoke(L"map"_k, {formula([&](Arguments args50) mutable -> V {
            V v_g = args50[0];
            return v_g.invoke(L"map"_k, {formula([&](Arguments args51) mutable -> V {
                V v_w = args51[0];
                V v_i = args51[1];
                return (v_w[L"t"_k] + (([&](V t)->V{return bool(t) ? v_w[L"sp"_k] : t;})(V(v_i < (v_g[L"length"_k] - V(1)))) ? L" "_v : L""_v));
            })}).invoke(L"join"_k, {L""_v});
        })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
    });
    V v_rowsOf = formula([=](Arguments args52) mutable -> V {
        V v_text = args52[0];
        V v_maxPer = args52[1];
        V v_t = v_flat({v_text});
        V v_n = root[L"glyphCount"_k]({v_t});
        return (V(v_n > v_maxPer) ? v_chunksK({v_t, V(std::ceil(((v_n / v_maxPer)).number()))}) : list({v_t})).invoke(L"map"_k, {formula([&](Arguments args53) mutable -> V {
            V v_r = args53[0];
            return flatten({v_r.invoke(L"trim"_k)});
        })});
    });
    V v_brk = formula([=](Arguments args54) mutable -> V {
        V v_text = args54[0];
        V v_maxPer = args54[1];
        V v_t = v_flat({v_text});
        V v_n = root[L"glyphCount"_k]({v_t});
        return (V(v_n <= v_maxPer) ? v_t : v_chunksK({v_t, V(std::ceil(((v_n / v_maxPer)).number()))}).invoke(L"join"_k, {L"\n"_v}));
    });
    V v_mapPt = formula([=](Arguments args55) mutable -> V {
        V v_m = args55[0];
        V v_x = args55[1];
        V v_y = args55[2];
        return list({(((v_m[V(0)] * v_x) + (v_m[V(2)] * v_y)) + v_m[V(4)]), (((v_m[V(1)] * v_x) + (v_m[V(3)] * v_y)) + v_m[V(5)])});
    });
    V v_mapBB = formula([=](Arguments args56) mutable -> V {
        V v_bb = args56[0];
        V v_m = args56[1];
        if(V(!v_bb)){
            return V(nullptr);
        }
        V v_x0 = V(1000000000);
        V v_y0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y1 = (-V(1000000000));
        V sourceentry57 = list({list({v_bb[L"x0"_k], v_bb[L"y0"_k]}), list({v_bb[L"x1"_k], v_bb[L"y0"_k]}), list({v_bb[L"x1"_k], v_bb[L"y1"_k]}), list({v_bb[L"x0"_k], v_bb[L"y1"_k]})});
        for(V entry57 : sourceentry57.each()){
            verifyBudget();
            V item58 = entry57;
            V v_x = item58[0u];
            V v_y = item58[1u];
            V v_p = v_mapPt({v_m, v_x, v_y});
            (v_x0 = minimum({v_x0, v_p[V(0)]}));
            (v_x1 = maximum({v_x1, v_p[V(0)]}));
            (v_y0 = minimum({v_y0, v_p[V(1)]}));
            (v_y1 = maximum({v_y1, v_p[V(1)]}));
        }
        return v_box({v_x0, v_y0, v_x1, v_y1});
    });
    V v_drawAff = formula([=](Arguments args59) mutable -> V {
        V v_env = args59[0];
        V v_it = args59[1];
        V v_m = args59[2];
        V v_c = v_env[L"ctx"_k];
        v_c.invoke(L"save"_k);
        v_c.invoke(L"transform"_k, {v_m[V(0)], v_m[V(1)], v_m[V(2)], v_m[V(3)], v_m[V(4)], v_m[V(5)]});
        V v_bb = root[L"mainDraw"_k]({v_env, v_it});
        v_c.invoke(L"restore"_k);
        return v_mapBB({v_bb, v_m});
    });
    V v_drawAffPlain = formula([=](Arguments args60) mutable -> V {
        V v_env = args60[0];
        V v_it = args60[1];
        V v_m = args60[2];
        V v_c = v_env[L"ctx"_k];
        v_c.invoke(L"save"_k);
        v_c.invoke(L"transform"_k, {v_m[V(0)], v_m[V(1)], v_m[V(2)], v_m[V(3)], v_m[V(4)], v_m[V(5)]});
        v_env.invoke(L"draw"_k, {v_it});
        v_c.invoke(L"restore"_k);
        return {};
    });
    V v_polyPts = formula([=](Arguments args61) mutable -> V {
        V v_m = args61[0];
        V v_pts = args61[1];
        return v_pts.invoke(L"map"_k, {formula([&](Arguments args62) mutable -> V {
            V item63 = args62[0];
            V v_x = item63[0u];
            V v_y = item63[1u];
            return v_mapPt({v_m, v_x, v_y});
        })});
    });
    V v_rrPath = formula([=](Arguments args64) mutable -> V {
        V v_ctx = args64[0];
        V v_x = args64[1];
        V v_y = args64[2];
        V v_w = args64[3];
        V v_h = args64[4];
        V v_r = args64[5];
        (v_r = maximum({V(0), minimum({v_r, (v_w / V(2)), (v_h / V(2))})}));
        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), v_y, (v_x + v_w), (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), (v_y + v_h), v_x, (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, (v_y + v_h), v_x, v_y, v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, v_y, (v_x + v_w), v_y, v_r});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    V v_outline = formula([=](Arguments args65) mutable -> V {
        V v_env = args65[0];
        V v_pts = args65[1];
        V v_col = args65[2];
        V v_lw = args65[3];
        V v_a = fallback(args65[4], V(1));
        if(V(v_pts[L"length"_k] > V(1))){
            v_env.invoke(L"line"_k, {v_pts.invoke(L"concat"_k, {list({v_pts[V(0)]})}), v_col, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v__pool = cache();
    V v_poolOf = formula([=](Arguments args66) mutable -> V {
        V v_cut = args66[0];
        V v_key = ((((root[L"lang"_k] + L"|"_v) + ([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"lineText"_k])) + L"|"_v) + v_cut[L"text"_k]);
        V v_p = v__pool.invoke(L"get"_k, {v_key});
        if(V(!v_p)){
            V v_own = flatten({v_strip({(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"lineText"_k]) + v_cut[L"text"_k])})}).invoke(L"filter"_k, {formula([&](Arguments args67) mutable -> V {
                V v_c = args67[0];
                return ([&](V t)->V{return bool(t) ? V(!root[L"isLatin"_k]({v_c})) : t;})(([&](V t)->V{return bool(t) ? V(v_c != L"ー"_v) : t;})(([&](V t)->V{return bool(t) ? V(!root[L"isSmallKana"_k]({v_c})) : t;})(V(!root[L"isPunct"_k]({v_c})))));
            })});
            (v_p = v_own.invoke(L"concat"_k, {flatten({root[L"pool"_k]({L"hira"_v})}).invoke(L"filter"_k, {formula([&](Arguments args68) mutable -> V {
                V v_c = args68[0];
                V v_i = args68[1];
                return V((v_i % V(3)) == V(0));
            })})}));
            if(V(v__pool[L"size"_k] > V(100))){
                v__pool.invoke(L"clear"_k);
            }
            v__pool.invoke(L"set"_k, {v_key, v_p});
        }
        return v_p;
    });
    V v_MEMO = cache();
    V v_SENT = L"\u0001layoutsD"_v;
    V v_memo = formula([=](Arguments args69) mutable -> V {
        V v_key = args69[0];
        V v_fn = args69[1];
        V v_mm = ([&](V t)->V{return bool(t) ? root[L"metrics"_k][L"m"_k] : t;})(root[L"metrics"_k]);
        if(([&](V t)->V{return bool(t) ? V(!v_mm.invoke(L"has"_k, {v_SENT})) : t;})(v_mm)){
            v_MEMO.invoke(L"clear"_k);
            v_mm.invoke(L"set"_k, {v_SENT, V(1)});
        }
        V v_v = v_MEMO.invoke(L"get"_k, {v_key});
        if(V(v_v == V{})){
            (v_v = v_fn({}));
            if(V(v_MEMO[L"size"_k] > V(300))){
                v_MEMO.invoke(L"clear"_k);
            }
            v_MEMO.invoke(L"set"_k, {v_key, v_v});
        }
        return v_v;
    });
    V v_cubeFaces = formula([=](Arguments args70) mutable -> V {
        V v_cx = args70[0];
        V v_cy = args70[1];
        V v_h = args70[2];
        V v_th = args70[3];
        V v_ph = args70[4];
        V v_cp = V(std::cos((v_ph).number()));
        V v_sp = V(std::sin((v_ph).number()));
        V v_faces = list({});
        for(V v_f = V(0); V(v_f < V(4)); (v_f++)){
            verifyBudget();
            V v_a = (((v_f * V(3.141592653589793)) / V(2)) + v_th);
            V v_ca = V(std::cos((v_a).number()));
            V v_sa = V(std::sin((v_a).number()));
            V v_m = list({v_ca, ((-v_sa) * v_sp), V(0), v_cp, (v_cx + (v_h * v_sa)), (v_cy + ((v_h * v_ca) * v_sp))});
            v_faces.invoke(L"push"_k, {record({{L"f"_k, v_f}, {L"vis"_k, (v_ca * v_cp)}, {L"m"_k, v_m}, {L"nx"_k, v_sa}, {L"nz"_k, v_ca}})});
        }
        V v_ct = V(std::cos((v_th).number()));
        V v_s2 = V(std::sin((v_th).number()));
        v_faces.invoke(L"push"_k, {record({{L"f"_k, V(4)}, {L"vis"_k, v_sp}, {L"m"_k, list({v_ct, ((-v_s2) * v_sp), v_s2, (v_ct * v_sp), v_cx, (v_cy - (v_h * v_cp))})}, {L"nx"_k, V(0)}, {L"nz"_k, V(0)}, {L"top"_k, V(true)}})});
        return v_faces;
    });
    v_reg({L"cube"_v, record({
        {L"name"_k, L"立方体"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"emph"_k, V(1.2)},
        {L"ae"_k, L"pill"_v},
        {L"fits"_k, formula([=](Arguments args71) mutable -> V {
            V v_n = args71[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"blur"_k, V(1.2)}, {L"pop"_k, V(1.1)}, {L"slice"_k, V(0.4)}, {L"wipe"_k, V(0.5)}, {L"stretch"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args72) mutable -> V {
            V v_rng = args72[0];
            V v_cut = args72[1];
            V v_st = args72[2];
            V v_n = v_cut[L"n"_k];
            V v_mode = (([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.45)}) : t;})(V(v_n >= V(4))) ? L"pair"_v : L"single"_v);
            if(([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.35)}) : t;})(([&](V t)->V{return bool(t) ? V(v_cut[L"dur"_k] > V(2.6)) : t;})(V(v_n >= V(6))))){
                (v_mode = L"turn"_v);
            }
            V v_k = (V(v_mode == L"pair"_v) ? V(2) : (V(v_mode == L"turn"_v) ? minimum({V(4), maximum({V(2), V(std::ceil(((v_n / V(5))).number()))})}) : V(1)));
            return record({{L"mode"_k, v_mode}, {L"chunks"_k, (V(v_k > V(1)) ? v_chunksK({v_cut[L"text"_k], v_k}) : list({v_flat({v_cut[L"text"_k]})}))}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"pitch"_k, v_rng.invoke(L"range"_k, {V(20), V(30)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"face"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"ink"_v})})}, {L"top"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"shade"_v})})}, {L"sway"_k, v_rng.invoke(L"range"_k, {V(3), V(7)})}});
        })},
        {L"render"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V item74 = v_env;
            V v_W = item74[L"W"_k];
            V v_H = item74[L"H"_k];
            V v_sc = item74[L"sc"_k];
            V v_ctx = item74[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_chunks = (([&](V t)->V{return bool(t) ? v_Pm[L"chunks"_k][L"length"_k] : t;})(v_Pm[L"chunks"_k]) ? v_Pm[L"chunks"_k] : list({v_flat({v_cut[L"text"_k]})}));
            V v_mode = (V(v_chunks[L"length"_k] < V(2)) ? L"single"_v : v_Pm[L"mode"_k]);
            V v_ph = (v_Pm[L"pitch"_k] * root[L"DEG"_k]);
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"dir"_k]);
            V v_h = minimum({(v_W * (V(v_mode == L"pair"_v) ? V(0.27) : V(0.3))), (v_H * V(0.285)), (v_u * V(0.36))});
            V v_cx = (v_W / V(2));
            V v_cy = ((v_H / V(2)) + ((v_h * V(std::sin((v_ph).number()))) * V(0.55)));
            V v_pc = v_plateCol({v_sc, (V(v_Pm[L"face"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"fg"_k], v_sc[L"accent"_k]}))});
            V v_tc = v_onCol({v_sc, v_pc});
            V v_topC = (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent"_k], v_pc}) > V(1.3)) : t;})(V(v_Pm[L"top"_k] == L"accent"_v)) ? v_sc[L"accent"_k] : v_shade({v_sc, v_pc, V(0.22)}));
            V v_out = v_tout({v_env});
            V v_pop = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_lt / V(0.4))}), V(1.3)}) * (V(1) - (V(0.15) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_th;
            V v_seg = V(0);
            V v_k = v_chunks[L"length"_k];
            V v_spinIn = (V(1) - v_E[L"outBack"_k]({root[L"clamp"_k]({(v_lt / V(0.8))}), V(1.1)}));
            V v_hold = (((V(std::sin(((v_env[L"ltb"_k] * V(0.7))).number())) * v_Pm[L"sway"_k]) * root[L"DEG"_k]) * ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]));
            V v_away = (((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * V(70)) * root[L"DEG"_k]) * v_dir);
            V v_segT = list({});
            if(V(v_mode == L"turn"_v)){
                V v_T = (v_cut[L"dur"_k] / v_k);
                for(V v_j = V(0); V(v_j < v_k); (v_j++)){
                    verifyBudget();
                    v_segT.invoke(L"push"_k, {(v_j * v_T)});
                }
                V v_acc = V(0);
                for(V v_j = V(1); V(v_j < v_k); (v_j++)){
                    verifyBudget();
                    (v_acc += v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_lt - v_segT[v_j]) + V(0.25)) / V(0.5))})}));
                }
                (v_seg = v_acc);
                (v_th = (((-((v_acc * V(3.141592653589793)) / V(2))) - (V(20) * root[L"DEG"_k])) - ((v_spinIn * V(90)) * root[L"DEG"_k])));
                (v_th *= v_dir);
            }else{
                if(V(v_mode == L"pair"_v)){
                    (v_th = ((v_dir * ((-V(45)) * root[L"DEG"_k])) + (((v_spinIn * V(100)) * root[L"DEG"_k]) * v_dir)));
                }else{
                    (v_th = ((v_dir * ((-V(24)) * root[L"DEG"_k])) + (((v_spinIn * V(100)) * root[L"DEG"_k]) * v_dir)));
                }
            }
            (v_th += (v_hold + v_away));
            V v_hs = (v_h * v_pop);
            if(([&](V t)->V{return bool(t) ? t : V(v_out <= V(0));})(V(v_hs < V(1)))){
                return V(nullptr);
            }
            V v_faces = v_cubeFaces({v_cx, v_cy, v_hs, v_th, v_ph});
            V v_bm = v_faces[V(4)][L"m"_k].invoke(L"slice"_k);
            (v_bm.at(V(5)) = ((v_cy + (v_hs * V(std::cos((v_ph).number())))) + (v_hs * V(0.14))));
            v_env.invoke(L"poly"_k, {v_polyPts({v_bm, list({list({((-v_hs) * V(1.04)), ((-v_hs) * V(1.04))}), list({(v_hs * V(1.04)), ((-v_hs) * V(1.04))}), list({(v_hs * V(1.04)), (v_hs * V(1.04))}), list({((-v_hs) * V(1.04)), (v_hs * V(1.04))})})}), v_darkOf({v_sc}), (V(0.35) * v_out), V(false)});
            V v_lw = maximum({V(1.2), (v_u * V(0.0022))});
            V v_bb = V(nullptr);
            V v_sq = formula([=](Arguments args75) mutable -> V {
                V v_s = args75[0];
                return list({list({(-v_s), (-v_s)}), list({v_s, (-v_s)}), list({v_s, v_s}), list({(-v_s), v_s})});
            });
            V v_faceOf = (V(v_mode == L"turn"_v) ? formula([=](Arguments args76) mutable -> V {
                V v_f = args76[0];
                V v_idx = (V(v_dir > V(0)) ? v_f : ((V(4) - v_f) % V(4)));
                return (V(v_idx < v_k) ? v_idx : (-V(1)));
            }) : (V(v_mode == L"pair"_v) ? formula([=](Arguments args77) mutable -> V {
                V v_f = args77[0];
                return (V(v_dir > V(0)) ? (V(v_f == V(0)) ? V(0) : (V(v_f == V(1)) ? V(1) : (-V(1)))) : (V(v_f == V(3)) ? V(0) : (V(v_f == V(0)) ? V(1) : (-V(1)))));
            }) : formula([=](Arguments args78) mutable -> V {
                V v_f = args78[0];
                return (V(v_f == V(0)) ? V(0) : (-V(1)));
            })));
            V sourceentry79 = v_faces;
            for(V entry79 : sourceentry79.each()){
                verifyBudget();
                V v_F = entry79;
                if(V(v_F[L"vis"_k] <= V(0.004))){
                    continue;
                }
                V v_light = (v_F[L"top"_k] ? V(0.28) : (((((-V(0.55)) * v_F[L"nx"_k]) * v_dir) + (V(0.55) * v_F[L"nz"_k])) * V(0.35)));
                V v_col = (v_F[L"top"_k] ? v_topC : v_shade({v_sc, v_pc, v_light}));
                V v_pts = v_polyPts({v_F[L"m"_k], v_sq({v_hs})});
                v_env.invoke(L"poly"_k, {v_pts, v_col, v_out, v_gIn({v_env})});
                v_outline({v_env, v_pts, root[L"mix"_k]({v_col, v_darkOf({v_sc}), V(0.35)}), v_lw, v_out});
                if(V(v_F[L"vis"_k] < V(0.08))){
                    continue;
                }
                V v_lm = v_F[L"m"_k].invoke(L"slice"_k);
                V v_s0 = (v_hs / v_h);
                (v_lm.at(V(0)) *= v_s0);
                (v_lm.at(V(1)) *= v_s0);
                (v_lm.at(V(2)) *= v_s0);
                (v_lm.at(V(3)) *= v_s0);
                if(v_F[L"top"_k]){
                    V v_lab = (L"No."_v + v_lineNo({v_env}));
                    v_drawAffPlain({v_env, record({{L"text"_k, v_lab}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_h * V(0.2))}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"track"_k, V(0.2)}, {L"color"_k, v_onCol({v_sc, v_topC})}, {L"alpha"_k, (v_out * V(0.9))}, {L"ghost"_k, V(false)}}), v_lm});
                    continue;
                }
                V v_ci = v_faceOf({v_F[L"f"_k]});
                if(([&](V t)->V{return bool(t) ? v_chunks[v_ci] : t;})(V(v_ci >= V(0)))){
                    V v_t = v_brk({v_chunks[v_ci], (V(v_mode == L"single"_v) ? (v_isPort({v_env}) ? V(4) : V(5)) : V(4))});
                    V v_size = minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_h * V(1.64)), (v_h * V(1.5)), record({{L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}})}), (v_h * V(0.9))});
                    V v_arrive = (V(v_mode == L"turn"_v) ? (v_segT[v_ci] + (v_ci ? V(0.05) : V(0.12))) : (V(0.18) + (v_ci * V(0.12))));
                    V v_r = v_drawAff({v_env, record({{L"text"_k, v_t}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_arrive})}}), v_lm});
                    (v_bb = v_UB({v_bb, v_r}));
                }else{
                    if(([&](V t)->V{return bool(t) ? V(v_F[L"f"_k] == (V(v_dir > V(0)) ? V(1) : V(3))) : t;})(V(v_mode == L"single"_v))){
                        V v_t = v_brk({v_altCopy({v_env}), V(6)});
                        V v_fs = minimum({root[L"fitSize"_k]({v_t, v_bodyF({v_env}), (v_h * V(1.5)), (v_h * V(1.2)), record({{L"lead"_k, V(1.4)}, {L"track"_k, V(0.08)}})}), (v_h * V(0.2))});
                        v_drawAffPlain({v_env, record({{L"text"_k, v_t}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_fs}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"lead"_k, V(1.4)}, {L"track"_k, V(0.08)}, {L"color"_k, v_tc}, {L"alpha"_k, ((V(0.75) * v_out) * v_tin({v_env, V(0.3), V(0.4)}))}, {L"ghost"_k, V(false)}}), v_lm});
                    }else{
                        if(([&](V t)->V{return bool(t) ? V(v_F[L"f"_k] == (V(v_dir > V(0)) ? V(3) : V(1))) : t;})(V(v_mode == L"single"_v))){
                            v_drawAffPlain({v_env, record({{L"text"_k, v_lineNo({v_env})}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_h * V(1.1))}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.5), (v_h * V(0.012))})}, {L"strokeColor"_k, v_tc}, {L"alpha"_k, (V(0.5) * v_out)}, {L"ghost"_k, V(false)}}), v_lm});
                        }
                    }
                }
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_cx - (v_hs * V(1.4))), (v_cy - (v_hs * V(1.6))), (v_cx + (v_hs * V(1.4))), (v_cy + (v_hs * V(1.2)))});})(v_bb);
        })}
    })});
    v_reg({L"cylinder"_v, record({
        {L"name"_k, L"円筒"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"ring"_v},
        {L"fits"_k, formula([=](Arguments args80) mutable -> V {
            V v_n = args80[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.4)}, {L"blur"_k, V(1.3)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.4)}, {L"stretch"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args81) mutable -> V {
            V v_rng = args81[0];
            V v_cut = args81[1];
            V v_st = args81[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fs"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"rings"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(4), V(4), V(6)})})}, {L"band"_k, v_rng.invoke(L"chance"_k, {V(0.45)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.45)})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {V(0.13), V(0.2)})}, {L"sep"_k, v_rng.invoke(L"pick"_k, {list({L" ・ "_v, L" / "_v, L" — "_v})})}, {L"glass"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V item83 = v_env;
            V v_W = item83[L"W"_k];
            V v_H = item83[L"H"_k];
            V v_sc = item83[L"sc"_k];
            V v_ctx = item83[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_rowsT = (V(v_n > (v_port ? V(7) : V(9))) ? v_chunksK({v_t0, V(2)}) : list({v_t0}));
            V v_R = minimum({(v_W * (v_port ? V(0.38) : V(0.3))), (v_H * V(0.42))});
            V v_cx = (v_W / V(2));
            V v_ek = v_Pm[L"tilt"_k];
            V v_span = V(2.1);
            V v_size = (v_H * V(0.2));
            V sourceentry84 = v_rowsT;
            for(V entry84 : sourceentry84.each()){
                verifyBudget();
                V v_r = entry84;
                V v_a = V(0);
                V sourceentry85 = v_r;
                for(V entry85 : sourceentry85.each()){
                    verifyBudget();
                    V v_ch = entry85;
                    (v_a += (v_adv({v_Pm[L"font"_k], v_ch}) * V(1.04)));
                }
                (v_size = minimum({v_size, ((v_span * v_R) / maximum({V(1), v_a}))}));
            }
            (v_size = minimum({v_size, (v_u * (V(v_rowsT[L"length"_k] > V(1)) ? V(0.15) : V(0.19)))}));
            V v_rowGap = (v_size * V(1.45));
            V v_nR = v_rowsT[L"length"_k];
            V v_out = v_tout({v_env});
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"dir"_k]);
            V v_spin = (((((-(V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.8))})}))) * V(1.7)) * v_dir) + ((V(std::sin(((v_env[L"ltb"_k] * V(0.8))).number())) * V(0.05)) * ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]))) + ((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * V(1.9)) * v_dir));
            V v_ss = maximum({V(12), (v_size * V(0.3))});
            V v_unit = flatten({(v_flat({([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])}) + v_Pm[L"sep"_k])});
            V v_nSec = v_Pm[L"rings"_k];
            V v_yMid = (v_H / V(2));
            V v_ringY = list({});
            V v_blockH = (v_nR * v_rowGap);
            for(V v_i = V(0); V(v_i < v_nSec); (v_i++)){
                verifyBudget();
                V v_side = ((v_i % V(2)) ? V(1) : (-V(1)));
                V v_k = V(std::floor(((v_i / V(2))).number()));
                v_ringY.invoke(L"push"_k, {record({{L"y"_k, (v_yMid + (v_side * (((v_blockH / V(2)) + (v_ss * V(0.9))) + ((v_k * v_ss) * V(1.6)))))}, {L"dir"_k, (((v_i % V(2)) ? V(1) : (-V(1))) * v_dir)}, {L"k"_k, v_k}})});
            }
            V v_yTop = ((minimum(flatten({list({(v_yMid - (v_blockH / V(2)))}), v_ringY.invoke(L"map"_k, {formula([&](Arguments args86) mutable -> V {
                V v_r = args86[0];
                return (v_r[L"y"_k] - (v_ss * V(0.8)));
            })})}).items()) - (v_ek * v_R)) - (v_size * V(0.12)));
            V v_yBot = ((maximum(flatten({list({(v_yMid + (v_blockH / V(2)))}), v_ringY.invoke(L"map"_k, {formula([&](Arguments args87) mutable -> V {
                V v_r = args87[0];
                return (v_r[L"y"_k] + (v_ss * V(0.8)));
            })})}).items()) - (v_ek * v_R)) + (v_size * V(0.12)));
            V v_ea = (v_tin({v_env, V(0), V(0.6), v_E[L"outCubic"_k]}) * v_out);
            V v_ell = formula([=](Arguments args88) mutable -> V {
                V v_y = args88[0];
                V v_a0 = args88[1];
                V v_a1 = args88[2];
                V v_N = fallback(args88[3], V(40));
                V v_pts = list({});
                for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
                    verifyBudget();
                    V v_t = (v_a0 + (((v_a1 - v_a0) * v_i) / v_N));
                    v_pts.invoke(L"push"_k, {list({(v_cx + (v_R * V(std::sin((v_t).number())))), (v_y + ((v_ek * v_R) * V(std::cos((v_t).number()))))})});
                }
                return v_pts;
            });
            if(([&](V t)->V{return bool(t) ? V(v_ea > V(0)) : t;})(v_Pm[L"glass"_k])){
                V v_lw = maximum({V(1), (v_u * V(0.0016))});
                v_env.invoke(L"line"_k, {v_ell({(v_yTop - ((v_ek * v_R) * V(0))), (-V(3.141592653589793)), V(3.141592653589793), V(60)}), v_sc[L"sub"_k], v_lw, (V(0.45) * v_ea), V(false)});
                v_env.invoke(L"line"_k, {v_ell({v_yBot, ((-V(3.141592653589793)) / V(2)), (V(3.141592653589793) / V(2))}), v_sc[L"sub"_k], v_lw, (V(0.45) * v_ea), V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_cx - v_R), v_yTop}), list({(v_cx - v_R), root[L"lerp"_k]({v_yTop, v_yBot, v_ea})})}), v_sc[L"sub"_k], v_lw, (V(0.45) * v_ea), V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_cx + v_R), v_yTop}), list({(v_cx + v_R), root[L"lerp"_k]({v_yTop, v_yBot, v_ea})})}), v_sc[L"sub"_k], v_lw, (V(0.45) * v_ea), V(false)});
            }
            V v_bandC = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})});
            V v_onBand = v_Pm[L"band"_k];
            if(([&](V t)->V{return bool(t) ? V(v_ea > V(0)) : t;})(v_onBand)){
                V v_yb0 = (((v_yMid - (v_blockH / V(2))) + (v_size * V(0.02))) - (v_ek * v_R));
                V v_yb1 = (((v_yMid + (v_blockH / V(2))) - (v_size * V(0.02))) - (v_ek * v_R));
                V v_top = v_ell({v_yb0, ((-V(3.141592653589793)) / V(2)), (V(3.141592653589793) / V(2)), V(36)});
                V v_bot = v_ell({v_yb1, ((-V(3.141592653589793)) / V(2)), (V(3.141592653589793) / V(2)), V(36)}).invoke(L"reverse"_k);
                V v_pts = v_top.invoke(L"concat"_k, {v_bot});
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    V v_g = v_ctx.invoke(L"createLinearGradient"_k, {(v_cx - v_R), V(0), (v_cx + v_R), V(0)});
                    v_g.invoke(L"addColorStop"_k, {V(0), v_shade({v_sc, v_bandC, (-V(0.5))})});
                    v_g.invoke(L"addColorStop"_k, {V(0.35), v_bandC});
                    v_g.invoke(L"addColorStop"_k, {V(0.55), v_shade({v_sc, v_bandC, V(0.12)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), v_shade({v_sc, v_bandC, (-V(0.55))})});
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"globalAlpha"_k) = v_ea);
                    v_ctx.invoke(L"beginPath"_k);
                    v_pts.invoke(L"forEach"_k, {formula([&](Arguments args89) mutable -> V {
                        V v_p = args89[0];
                        V v_i = args89[1];
                        return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
                    })});
                    v_ctx.invoke(L"closePath"_k);
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"clip"_k);
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {((v_cx - v_R) - V(2)), (v_yb0 - V(4)), ((v_R * V(2)) + V(4)), (((v_yb1 - v_yb0) + ((v_ek * v_R) * V(2))) + V(8))});
                    v_ctx.invoke(L"restore"_k);
                    v_ctx.invoke(L"restore"_k);
                }else{
                    v_env.invoke(L"poly"_k, {v_pts, v_bandC, v_ea, v_gIn({v_env})});
                }
            }
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V sourceentry90 = v_ringY;
                for(V entry90 : sourceentry90.each()){
                    verifyBudget();
                    V v_rg = entry90;
                    V v_a = (v_tin({v_env, (V(0.05) + (v_rg[L"k"_k] * V(0.08))), V(0.5), v_E[L"outCubic"_k]}) * v_out);
                    if(V(v_a <= V(0.01))){
                        continue;
                    }
                    V v_cnt = minimum({V(72), maximum({v_unit[L"length"_k], V(std::floor((((root[L"TAU"_k] * v_R) / (v_ss * V(1.05)))).number()))})});
                    V v_chars = list({});
                    for(V v_i = V(0); V(v_i < v_cnt); (v_i++)){
                        verifyBudget();
                        v_chars.invoke(L"push"_k, {v_unit[(v_i % v_unit[L"length"_k])]});
                    }
                    V v_rot0 = ((((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) * v_rg[L"dir"_k]) + (v_rg[L"k"_k] * V(0.7))) + (v_spin * V(0.5)));
                    V v_it = record({{L"text"_k, v_chars.invoke(L"join"_k, {L""_v})}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_ss}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_sc[L"sub"_k]}, {L"ghost"_k, V(false)}, {L"alpha"_k, v_a}});
                    (v_it.at(L"_lay"_k) = root[L"layoutText"_k]({v_it}));
                    (v_it.at(L"charFn"_k) = formula([=](Arguments args91) mutable -> V {
                        V v_i = args91[0];
                        V v_g = args91[1];
                        V v_t = (v_rot0 + ((v_i / v_cnt) * root[L"TAU"_k]));
                        V v_c = V(std::cos((v_t).number()));
                        V v_s = V(std::sin((v_t).number()));
                        V v_x = (v_cx + (v_R * v_s));
                        V v_y = ((v_rg[L"y"_k] - (v_ek * v_R)) + ((v_ek * v_R) * v_c));
                        if(V(V(std::abs((v_c).number())) < V(0.06))){
                            return record({{L"hide"_k, V(true)}});
                        }
                        return record({{L"dx"_k, (v_x - v_g[L"x"_k])}, {L"dy"_k, (v_y - v_g[L"y"_k])}, {L"sx"_k, v_c}, {L"rot"_k, ((V(std::atan2((((-v_ek) * v_s)).number(), (V(1)).number())) / root[L"DEG"_k]) * V(0.8))}, {L"a"_k, (V(v_c > V(0)) ? (V(0.45) + (V(0.55) * v_c)) : (V(0.12) + (V(0.1) * (-v_c))))}});
                    }));
                    v_env.invoke(L"draw"_k, {v_it});
                }
            }
            V v_bb = V(nullptr);
            v_rowsT.invoke(L"forEach"_k, {formula([&](Arguments args92) mutable -> V {
                V v_row = args92[0];
                V v_ri = args92[1];
                V v_y0 = (v_yMid + ((v_ri - ((v_nR - V(1)) / V(2))) * v_rowGap));
                V v_chars = flatten({v_row});
                V v_ads = v_chars.invoke(L"map"_k, {formula([&](Arguments args93) mutable -> V {
                    V v_ch = args93[0];
                    return ((v_adv({v_Pm[L"font"_k], v_ch}) * v_size) * V(1.04));
                })});
                V v_tot = v_ads.invoke(L"reduce"_k, {formula([&](Arguments args94) mutable -> V {
                    V v_a = args94[0];
                    V v_b = args94[1];
                    return (v_a + v_b);
                }), V(0)});
                V v_acc = ((-v_tot) / V(2));
                v_chars.invoke(L"forEach"_k, {formula([&](Arguments args95) mutable -> V {
                    V v_ch = args95[0];
                    V v_i = args95[1];
                    V v_a0 = (v_acc + (v_ads[v_i] / V(2)));
                    (v_acc += v_ads[v_i]);
                    if(V(v_ch == L" "_v)){
                        return V{};
                    }
                    V v_t = (((v_a0 / v_R) + v_spin) + (((v_ri % V(2)) ? V(0.08) : (-V(0.08))) * (V(v_nR > V(1)) ? (V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.9))})})) : V(0))));
                    V v_c = V(std::cos((v_t).number()));
                    V v_s = V(std::sin((v_t).number()));
                    if(V(v_c < V(0.03))){
                        return V{};
                    }
                    V v_x = (v_cx + (v_R * v_s));
                    V v_y = ((v_y0 - (v_ek * v_R)) + ((v_ek * v_R) * v_c));
                    V v_m = list({v_c, ((-v_ek) * v_s), V(0), V(1), v_x, v_y});
                    V v_it = record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, (v_onBand ? v_onCol({v_sc, v_bandC}) : v_sc[L"fg"_k])}, {L"alpha"_k, (V(0.35) + (V(0.65) * V(std::pow((v_c).number(), (V(0.6)).number()))))}, {L"mi"_k, ((v_ri * V(4)) + (v_i * V(0.6)))}, {L"noHold"_k, V(true)}});
                    (v_bb = v_UB({v_bb, v_drawAff({v_env, v_it, v_m})}));
                    return {};
                })});
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_cx - v_R), (v_yMid - (v_blockH / V(2))), (v_cx + v_R), (v_yMid + (v_blockH / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"flipCards"_v, record({
        {L"name"_k, L"カードめくり"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args96) mutable -> V {
            V v_n = args96[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"pop"_k, V(0.8)}, {L"blur"_k, V(0.5)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"stretch"_k, V(0.3)}, {L"assemble"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args97) mutable -> V {
            V v_rng = args97[0];
            V v_cut = args97[1];
            V v_st = args97[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"order"_k, v_rng.invoke(L"pick"_k, {list({L"ltr"_v, L"ltr"_v, L"random"_v})})}, {L"table"_k, v_rng.invoke(L"chance"_k, {V(0.55)})}, {L"back"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v})})}, {L"peek"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"idx"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args98) mutable -> V {
            V v_env = args98[0];
            V item99 = v_env;
            V v_W = item99[L"W"_k];
            V v_H = item99[L"H"_k];
            V v_sc = item99[L"sc"_k];
            V v_ctx = item99[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_rowsC = v_rowsOf({v_cut[L"text"_k], (v_port ? V(4) : V(7))});
            V v_cards = list({});
            v_rowsC.invoke(L"forEach"_k, {formula([&](Arguments args100) mutable -> V {
                V v_row = args100[0];
                V v_r = args100[1];
                return v_row.invoke(L"forEach"_k, {formula([&](Arguments args101) mutable -> V {
                    V v_ch = args101[0];
                    V v_j = args101[1];
                    if(V(v_ch != L" "_v)){
                        v_cards.invoke(L"push"_k, {record({{L"ch"_k, v_ch}, {L"r"_k, v_r}, {L"j"_k, v_j}, {L"cnt"_k, v_row[L"length"_k]}})});
                    }
                    return {};
                })});
            })});
            V v_n = v_cards[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_rowsL = v_rowsC[L"length"_k];
            V v_per = maximum(flatten({v_rowsC.invoke(L"map"_k, {formula([&](Arguments args102) mutable -> V {
                V v_r = args102[0];
                return v_r[L"length"_k];
            })})}).items());
            V v_extra = (v_Pm[L"table"_k] ? V(1) : V(0));
            V v_rows = (v_rowsL + (v_extra * V(2)));
            V v_asp = V(1.38);
            V v_gap = V(0.16);
            V v_k = minimum({((v_W * V(0.86)) / (v_per + ((v_per - V(1)) * v_gap))), ((v_H * (v_Pm[L"table"_k] ? V(0.86) : V(0.7))) / ((v_rows * v_asp) + ((v_rows - V(1)) * v_gap))), (v_u * V(0.26))});
            V v_cw = v_k;
            V v_chh = (v_k * v_asp);
            V v_sx = (v_k * (V(1) + v_gap));
            V v_sy = (v_chh + (v_k * v_gap));
            V v_out = v_tout({v_env});
            V v_faceC = v_lightOf({v_sc});
            V v_faceT = v_darkOf({v_sc});
            V v_backC = ([&](V t)->V{return bool(t) ? t : root[L"mix"_k]({v_faceC, v_darkOf({v_sc}), V(0.6)});})(flatten({(V(v_Pm[L"back"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]})), list({v_sc[L"accent2"_k]}), list({v_sc[L"sub"_k]}), list({v_darkOf({v_sc})})}).invoke(L"find"_k, {formula([&](Arguments args103) mutable -> V {
                V v_c = args103[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.25)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_faceC}) >= V(1.6)) : t;})(v_c));
            })}));
            V v_backL = root[L"mix"_k]({v_backC, v_onCol({v_sc, v_backC}), V(0.35)});
            V v_fd = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.12)), V(0.22), V(0.36)});
            V v_gapT = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.34)) / v_n), V(0.04), V(0.12)});
            V v_rank = v_cards.invoke(L"map"_k, {formula([&](Arguments args104) mutable -> V {
                V v_c = args104[0];
                V v_i = args104[1];
                return v_i;
            })});
            if(V(v_Pm[L"order"_k] == L"random"_v)){
                v_rank.invoke(L"sort"_k, {formula([&](Arguments args105) mutable -> V {
                    V v_a = args105[0];
                    V v_b = args105[1];
                    return (root[L"r"_k]({v_s, v_a, V(31)}) - root[L"r"_k]({v_s, v_b, V(31)}));
                })});
            }
            V v_ord = array(v_n);
            v_rank.invoke(L"forEach"_k, {formula([&](Arguments args106) mutable -> V {
                V v_gi = args106[0];
                V v_q = args106[1];
                (v_ord.at(v_gi) = v_q);
                return {};
            })});
            V v_lw = maximum({V(1), (v_k * V(0.012))});
            V v_rr = (v_k * V(0.08));
            V v_drawCard = formula([=](Arguments args107) mutable -> V {
                V v_x = args107[0];
                V v_y = args107[1];
                V v_p = args107[2];
                V v_ch = args107[3];
                V v_isFace = args107[4];
                V v_key = args107[5];
                V v_alpha = args107[6];
                V v_lift = args107[7];
                V v_ang = (v_p * V(3.141592653589793));
                V v_c = V(std::cos((v_ang).number()));
                V v_sn = V(std::sin((v_ang).number()));
                V v_w = (v_cw * maximum({V(0.02), V(std::abs((v_c).number()))}));
                V v_sc2 = (V(1) + ((V(0.1) * v_sn) * v_lift));
                V v_hL = ((v_chh * v_sc2) * (V(1) + ((V(0.1) * v_sn) * (V(v_c > V(0)) ? V(1) : (-V(1))))));
                V v_hR = ((v_chh * v_sc2) * (V(1) - ((V(0.1) * v_sn) * (V(v_c > V(0)) ? V(1) : (-V(1))))));
                V v_ws = (v_w * v_sc2);
                V v_pts = list({list({(v_x - (v_ws / V(2))), (v_y - (v_hL / V(2)))}), list({(v_x + (v_ws / V(2))), (v_y - (v_hR / V(2)))}), list({(v_x + (v_ws / V(2))), (v_y + (v_hR / V(2)))}), list({(v_x - (v_ws / V(2))), (v_y + (v_hL / V(2)))})});
                V v_up = V(v_p >= V(0.5));
                v_env.invoke(L"poly"_k, {v_pts.invoke(L"map"_k, {formula([&](Arguments args108) mutable -> V {
                    V item109 = args108[0];
                    V v_a = item109[0u];
                    V v_b = item109[1u];
                    return list({(v_a + ((v_k * V(0.05)) * (V(1) + (v_sn * V(1.5))))), (v_b + ((v_k * V(0.07)) * (V(1) + (v_sn * V(1.5)))))});
                })}), v_darkOf({v_sc}), (V(0.25) * v_alpha), V(false)});
                if(v_up){
                    v_env.invoke(L"poly"_k, {v_pts, v_faceC, v_alpha, v_gIn({v_env})});
                    v_outline({v_env, v_pts, root[L"mix"_k]({v_faceC, v_faceT, V(0.25)}), v_lw, v_alpha});
                }else{
                    v_env.invoke(L"poly"_k, {v_pts, v_backC, v_alpha, v_gIn({v_env})});
                    V v_ins = (v_k * V(0.09));
                    V v_iw = maximum({V(0), (v_ws - ((v_ins * V(2)) * V(std::abs((v_c).number()))))});
                    if(V(v_iw > V(2))){
                        V v_ih = ((v_chh * v_sc2) - (v_ins * V(2)));
                        v_env.invoke(L"rrect"_k, {(v_x - (v_iw / V(2))), (v_y - (v_ih / V(2))), v_iw, v_ih, (v_rr * V(0.6)), V(nullptr), v_alpha, V(false), v_backL, v_lw});
                        V v_d = (minimum({v_iw, v_ih}) * V(0.28));
                        v_env.invoke(L"poly"_k, {list({list({v_x, (v_y - (v_d * V(1.2)))}), list({(v_x + ((v_d * V(std::abs((v_c).number()))) * V(0.9))), v_y}), list({v_x, (v_y + (v_d * V(1.2)))}), list({(v_x - ((v_d * V(std::abs((v_c).number()))) * V(0.9))), v_y})}), v_backL, v_alpha, V(false)});
                    }
                }
                return record({{L"up"_k, v_up}, {L"c"_k, v_c}, {L"sc2"_k, v_sc2}, {L"hs"_k, (((v_hL + v_hR) / V(2)) / v_chh)}});
            });
            V v_bb = V(nullptr);
            if(v_Pm[L"table"_k]){
                V v_ta = (v_tin({v_env, V(0), V(0.4), v_E[L"outCubic"_k]}) * (V(1) - v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.4)) / V(0.6))})})));
                V sourceentry110 = list({(-V(1)), v_rowsL});
                for(V entry110 : sourceentry110.each()){
                    verifyBudget();
                    V v_rr0 = entry110;
                    for(V v_j = V(0); V(v_j < v_per); (v_j++)){
                        verifyBudget();
                        V v_x = ((v_W / V(2)) + ((v_j - ((v_per - V(1)) / V(2))) * v_sx));
                        V v_y = ((v_H / V(2)) + ((v_rr0 - ((v_rowsL - V(1)) / V(2))) * v_sy));
                        V v_p = V(0);
                        V v_ch = V(nullptr);
                        if(v_Pm[L"peek"_k]){
                            V v_T = V(1.3);
                            V v_kk = V(std::floor(((v_env[L"ltb"_k] / v_T)).number()));
                            V v_f = ((v_env[L"ltb"_k] / v_T) - v_kk);
                            if(([&](V t)->V{return bool(t) ? V((root[L"h"_k]({v_s, v_kk, V(5)}) % (v_per * V(2))) == (v_j + (V(v_rr0 < V(0)) ? V(0) : v_per))) : t;})(V(v_kk >= V(1)))){
                                (v_p = (V(v_f < V(0.25)) ? v_E[L"inOutCubic"_k]({(v_f / V(0.25))}) : (V(v_f < V(0.6)) ? V(1) : (V(1) - v_E[L"inOutCubic"_k]({((v_f - V(0.6)) / V(0.25))})))));
                                (v_ch = ((root[L"h"_k]({v_s, v_kk, V(6)}) % V(2)) ? L"？"_v : L"★"_v));
                            }
                        }
                        V v_r = v_drawCard({v_x, v_y, v_p, v_ch, V(false), V(0), (v_ta * V(0.8)), V(1)});
                        if(([&](V t)->V{return bool(t) ? v_ch : t;})(v_r[L"up"_k])){
                            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_k * V(0.46))}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"sx"_k, (V(std::abs((v_r[L"c"_k]).number())) * v_r[L"sc2"_k])}, {L"sy"_k, v_r[L"sc2"_k]}, {L"color"_k, (V(v_sc[L"accent"_k] == v_faceC) ? v_faceT : v_sc[L"accent"_k])}, {L"alpha"_k, (v_ta * V(0.8))}, {L"ghost"_k, V(false)}})});
                        }
                    }
                }
            }
            v_cards.invoke(L"forEach"_k, {formula([&](Arguments args111) mutable -> V {
                V v_cd = args111[0];
                V v_i = args111[1];
                V v_ch = v_cd[L"ch"_k];
                V v_x = ((v_W / V(2)) + ((v_cd[L"j"_k] - ((v_cd[L"cnt"_k] - V(1)) / V(2))) * v_sx));
                V v_y = ((v_H / V(2)) + ((v_cd[L"r"_k] - ((v_rowsL - V(1)) / V(2))) * v_sy));
                V v_ti = (V(0.12) + (v_ord[v_i] * v_gapT));
                V v_p = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - v_ti) / v_fd)})});
                V v_po = root[L"clamp"_k]({((v_env[L"pOut"_k] * V(1.5)) - ((v_ord[v_i] / maximum({V(1), v_n})) * V(0.5)))});
                if(V(v_po > V(0))){
                    (v_p = minimum({v_p, (V(1) - v_E[L"inOutCubic"_k]({v_po}))}));
                }
                V v_appear = (v_tin({v_env, (v_ord[v_i] * V(0.02)), V(0.25), v_E[L"outCubic"_k]}) * (V(1) - v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.55)) / V(0.45))})})));
                V v_r = v_drawCard({v_x, v_y, v_p, v_ch, V(true), v_i, v_appear, V(1)});
                if(V(!v_r[L"up"_k])){
                    return V{};
                }
                V v_m = list({(V(std::abs((v_r[L"c"_k]).number())) * v_r[L"sc2"_k]), V(0), V(0), (v_r[L"sc2"_k] * v_r[L"hs"_k]), v_x, v_y});
                if(([&](V t)->V{return bool(t) ? V(V(std::abs((v_r[L"c"_k]).number())) > V(0.3)) : t;})(v_Pm[L"idx"_k])){
                    V v_is = (v_k * V(0.15));
                    v_drawAffPlain({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_is}, {L"x"_k, ((-v_cw) * V(0.34))}, {L"y"_k, ((-v_chh) * V(0.36))}, {L"color"_k, v_sc[L"accent"_k]}, {L"ghost"_k, V(false)}}), v_m});
                    v_drawAffPlain({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_is}, {L"x"_k, (v_cw * V(0.34))}, {L"y"_k, (v_chh * V(0.36))}, {L"rot"_k, V(180)}, {L"color"_k, v_sc[L"accent"_k]}, {L"ghost"_k, V(false)}}), v_m});
                }
                (v_bb = v_UB({v_bb, v_drawAff({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_k * V(0.6))}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_faceT}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_ti + (v_fd * V(0.5)))})}}), v_m})}));
                return {};
            })});
            V v_bw = (v_per * v_sx);
            V v_bh = (v_rowsL * v_sy);
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_W / V(2)) - (v_bw / V(2))), ((v_H / V(2)) - (v_bh / V(2))), ((v_W / V(2)) + (v_bw / V(2))), ((v_H / V(2)) + (v_bh / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"accordion"_v, record({
        {L"name"_k, L"蛇腹"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args112) mutable -> V {
            V v_n = args112[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2)}, {L"blur"_k, V(1)}, {L"pop"_k, V(0.8)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args113) mutable -> V {
            V v_rng = args113[0];
            V v_cut = args113[1];
            V v_st = args113[2];
            V v_port = V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fold"_k, v_rng.invoke(L"range"_k, {V(26), V(38)})}, {L"orient"_k, (([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.7)}) : t;})(([&](V t)->V{return bool(t) ? V(v_cut[L"n"_k] <= V(10)) : t;})(v_port)) ? L"v"_v : L"h"_v)}, {L"covers"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"plate"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"fg"_v, L"accent"_v})})}, {L"breathe"_k, v_rng.invoke(L"range"_k, {V(3), V(7)})}, {L"start"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V item115 = v_env;
            V v_W = item115[L"W"_k];
            V v_H = item115[L"H"_k];
            V v_sc = item115[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_n = root[L"glyphCount"_k]({v_cut[L"text"_k]});
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_port = v_isPort({v_env});
            V v_vert = ([&](V t)->V{return bool(t) ? V(v_n <= V(10)) : t;})(([&](V t)->V{return bool(t) ? v_port : t;})(V(v_Pm[L"orient"_k] == L"v"_v)));
            V v_out = v_tout({v_env});
            V v_open = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - V(0.02)) / V(0.7))}), V(1.25)});
            V v_mot = ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]);
            V v_alpha = (((v_Pm[L"fold"_k] + ((V(1) - v_open) * (V(86) - v_Pm[L"fold"_k]))) + (((V(std::sin(((v_env[L"ltb"_k] * V(2.1))).number())) * v_Pm[L"breathe"_k]) * v_mot) * root[L"clamp"_k]({(v_lt / V(0.8))}))) + (v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * (V(88) - v_Pm[L"fold"_k])));
            (v_alpha = (root[L"clamp"_k]({v_alpha, V(2), V(88.5)}) * root[L"DEG"_k]));
            V v_ca = V(std::cos((v_alpha).number()));
            V v_sa = V(std::sin((v_alpha).number()));
            V v_rowsA = v_rowsOf({v_cut[L"text"_k], (v_vert ? V(10) : (v_port ? V(5) : V(9)))});
            V v_rows = v_rowsA[L"length"_k];
            V v_per = maximum(flatten({v_rowsA.invoke(L"map"_k, {formula([&](Arguments args116) mutable -> V {
                V v_r = args116[0];
                return v_r[L"length"_k];
            })})}).items());
            V v_cA = V(std::cos(((v_Pm[L"fold"_k] * root[L"DEG"_k])).number()));
            V v_Pw = minimum({((v_vert ? (v_H * V(0.82)) : (v_W * V(0.86))) / ((v_per * v_cA) + V(0.5))), ((v_vert ? (v_W * V(0.5)) : ((v_H * V(0.62)) / v_rows)) / V(1.25)), (v_u * V(0.3))});
            V v_Ph = (v_Pw * V(1.2));
            V v_pc = v_plateCol({v_sc, (V(v_Pm[L"plate"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : (V(v_Pm[L"plate"_k] == L"fg"_v) ? list({v_sc[L"fg"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"fg"_k]})))});
            V v_tc = v_onCol({v_sc, v_pc});
            V v_lit = v_shade({v_sc, v_pc, V(0.1)});
            V v_dim = v_shade({v_sc, v_pc, (-V(0.32))});
            V v_covC = (V(v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]})}) == v_pc) ? v_shade({v_sc, v_pc, (-V(0.45))}) : v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]})}));
            V v_kap = V(0.13);
            V v_bb = V(nullptr);
            V v_lw = maximum({V(1), (v_u * V(0.0016))});
            V v_gi = V(0);
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                V v_row = v_rowsA[v_r];
                V v_cnt = v_row[L"length"_k];
                V v_pw = (v_Pw * v_ca);
                V v_tot = (v_cnt * v_pw);
                V v_cy = (((v_vert ? v_W : v_H) / V(2)) + (((v_r - ((v_rows - V(1)) / V(2))) * v_Ph) * V(1.3)));
                V v_c0 = (((v_vert ? v_H : v_W) / V(2)) - (v_tot / V(2)));
                V v_edgeH = formula([=](Arguments args117) mutable -> V {
                    V v_j = args117[0];
                    return (v_Ph * (V(1) + ((v_kap * v_sa) * (((v_j + (V(v_Pm[L"start"_k] > V(0)) ? V(0) : V(1))) % V(2)) ? (-V(1)) : V(1)))));
                });
                V v_P2 = formula([=](Arguments args118) mutable -> V {
                    V v_a = args118[0];
                    V v_b = args118[1];
                    return (v_vert ? list({v_b, v_a}) : list({v_a, v_b}));
                });
                V v_sh = list({});
                for(V v_j = V(0); V(v_j <= v_cnt); (v_j++)){
                    verifyBudget();
                    v_sh.invoke(L"push"_k, {v_P2({((v_c0 + (v_j * v_pw)) + (v_Ph * V(0.06))), ((v_cy + (v_edgeH({v_j}) / V(2))) + (v_Ph * V(0.07)))})});
                }
                for(V v_j = v_cnt; V(v_j >= V(0)); (v_j--)){
                    verifyBudget();
                    v_sh.invoke(L"push"_k, {v_P2({((v_c0 + (v_j * v_pw)) + (v_Ph * V(0.06))), ((v_cy + (v_edgeH({v_j}) / V(2))) + (v_Ph * V(0.02)))})});
                }
                v_env.invoke(L"poly"_k, {v_sh, v_darkOf({v_sc}), (V(0.3) * v_out), V(false)});
                for(V v_j = V(0); V(v_j < v_cnt); (v_j++)){
                    verifyBudget();
                    V v_a0 = (v_c0 + (v_j * v_pw));
                    V v_a1 = (v_a0 + v_pw);
                    V v_h0 = v_edgeH({v_j});
                    V v_h1 = v_edgeH({(v_j + V(1))});
                    V v_q = (root[L"clamp"_k]({((v_lt - (v_j * V(0.03))) / V(0.2))}) * v_out);
                    if(V(v_q <= V(0))){
                        continue;
                    }
                    V v_facing = (V(v_h1 > v_h0) ? V(1) : (-V(1)));
                    V v_col = (V(v_facing > V(0)) ? v_dim : v_lit);
                    V v_pts = list({v_P2({v_a0, (v_cy - (v_h0 / V(2)))}), v_P2({v_a1, (v_cy - (v_h1 / V(2)))}), v_P2({v_a1, (v_cy + (v_h1 / V(2)))}), v_P2({v_a0, (v_cy + (v_h0 / V(2)))})});
                    v_env.invoke(L"poly"_k, {v_pts, v_col, v_q, v_gIn({v_env})});
                    v_env.invoke(L"line"_k, {list({v_P2({v_a0, (v_cy - (v_h0 / V(2)))}), v_P2({v_a0, (v_cy + (v_h0 / V(2)))})}), root[L"mix"_k]({v_col, v_darkOf({v_sc}), V(0.4)}), v_lw, v_q, V(false)});
                    V v_ch = v_row[v_j];
                    if(V(v_ch == L" "_v)){
                        continue;
                    }
                    V v_mid = v_P2({((v_a0 + v_a1) / V(2)), v_cy});
                    V v_hs = (((v_h0 + v_h1) / V(2)) / v_Ph);
                    V v_m = (v_vert ? list({v_hs, V(0), V(0), v_ca, v_mid[V(0)], v_mid[V(1)]}) : list({v_ca, V(0), V(0), v_hs, v_mid[V(0)], v_mid[V(1)]}));
                    V v_size = minimum({(v_Pw * V(0.66)), (v_Ph * V(0.62))});
                    (v_bb = v_UB({v_bb, v_drawAff({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (V(0.12) + ([&]()->V{V before31942=(v_gi++);return before31942 * V(0.035);}()))})}}), v_m})}));
                }
                if(v_Pm[L"covers"_k]){
                    V v_cq = (v_tin({v_env, V(0), V(0.3), v_E[L"outCubic"_k]}) * v_out);
                    V v_cw2 = (v_Ph * V(0.09));
                    V v_chh = (v_Ph * V(1.16));
                    V sourceentry119 = list({list({(v_c0 - v_cw2), v_edgeH({V(0)})}), list({(v_c0 + v_tot), v_edgeH({v_cnt})})});
                    for(V entry119 : sourceentry119.each()){
                        verifyBudget();
                        V item120 = entry119;
                        V v_a = item120[0u];
                        V v_hh = item120[1u];
                        V v_pts = list({v_P2({v_a, (v_cy - (((v_chh / V(2)) * v_hh) / v_Ph))}), v_P2({(v_a + v_cw2), (v_cy - (((v_chh / V(2)) * v_hh) / v_Ph))}), v_P2({(v_a + v_cw2), (v_cy + (((v_chh / V(2)) * v_hh) / v_Ph))}), v_P2({v_a, (v_cy + (((v_chh / V(2)) * v_hh) / v_Ph))})});
                        v_env.invoke(L"poly"_k, {v_pts, v_covC, v_cq, v_gIn({v_env})});
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"flag"_v, record({
        {L"name"_k, L"はためく旗"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"wave"_v},
        {L"fits"_k, formula([=](Arguments args121) mutable -> V {
            V v_n = args121[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"blur"_k, V(1.2)}, {L"pop"_k, V(0.6)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.6)}})},
        {L"plan"_k, formula([=](Arguments args122) mutable -> V {
            V v_rng = args122[0];
            V v_cut = args122[1];
            V v_st = args122[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"unfurl"_v, L"unfurl"_v, L"raise"_v})})}, {L"cloth"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"accent"_v})})}, {L"trim"_k, v_rng.invoke(L"pick"_k, {list({L"none"_v, L"bands"_v, L"edge"_v})})}, {L"tail"_k, v_rng.invoke(L"pick"_k, {list({L"rect"_v, L"rect"_v, L"swallow"_v})})}, {L"wind"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1.15)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args123) mutable -> V {
            V v_env = args123[0];
            V item124 = v_env;
            V v_W = item124[L"W"_k];
            V v_H = item124[L"H"_k];
            V v_sc = item124[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_side = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"side"_k]);
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_text = v_brk({v_t0, (v_port ? V(5) : (V(v_n <= V(5)) ? V(5) : maximum({V(4), V(std::ceil(((v_n / V(2))).number()))})))});
            V v_Wf = (v_W * (v_port ? V(0.78) : V(0.62)));
            V v_Hf = minimum({(v_H * (v_port ? V(0.34) : V(0.52))), (v_Wf * V(0.64))});
            V v_poleX = (V(v_side > V(0)) ? (((v_W / V(2)) - (v_Wf / V(2))) - (v_W * V(0.03))) : (((v_W / V(2)) + (v_Wf / V(2))) + (v_W * V(0.03))));
            V v_out = v_tout({v_env});
            V v_mot = ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]);
            V v_unf = (V(v_Pm[L"mode"_k] == L"unfurl"_v) ? v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.05)) / V(0.75))})}) : V(1));
            V v_raise = (V(v_Pm[L"mode"_k] == L"raise"_v) ? v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.8))})}) : V(1));
            V v_lower = (V(v_Pm[L"mode"_k] == L"raise"_v) ? v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) : V(0));
            V v_furl = (V(v_Pm[L"mode"_k] == L"unfurl"_v) ? v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) : V(0));
            V v_y0 = (((((v_H / V(2)) - (v_Hf / V(2))) - (v_H * V(0.03))) + (((V(1) - v_raise) * v_H) * V(0.55))) + ((v_lower * v_H) * V(0.6)));
            V v_ext = maximum({V(0.001), (v_unf * (V(1) - v_furl))});
            V v_A = ((((v_Hf * V(0.1)) * v_Pm[L"wind"_k]) * (V(0.5) + (V(0.7) * v_mot))) * (V(1) + ((V(1) - v_unf) * V(1.2))));
            V v_D = (v_Wf * V(1.3));
            V v_w = V(2.1);
            V v_om = (V(3.2) * v_Pm[L"wind"_k]);
            V v_tb = v_env[L"ltb"_k];
            V v_zf = formula([=](Arguments args125) mutable -> V {
                V v_x = args125[0];
                return (((v_A * V(std::pow((v_x).number(), (V(0.85)).number()))) * V(std::sin((((((root[L"TAU"_k] * v_w) * v_x) * V(0.5)) - (v_om * v_tb))).number()))) + (((v_A * V(0.35)) * v_x) * V(std::sin((((((root[L"TAU"_k] * V(1.3)) * v_x) - ((v_om * V(0.7)) * v_tb)) + V(1.3))).number()))));
            });
            V v_N = V(30);
            V v_col = v_plateCol({v_sc, (V(v_Pm[L"cloth"_k] == L"ink"_v) ? list({v_sc[L"ink"_k], v_sc[L"accent"_k]}) : list({v_sc[L"accent"_k], v_sc[L"ink"_k]}))});
            V v_tc = v_onCol({v_sc, v_col});
            V v_trimC = (V(root[L"contrast"_k]({v_sc[L"fg"_k], v_col}) > V(1.5)) ? (V(v_col == v_sc[L"accent"_k]) ? v_onCol({v_sc, v_col}) : v_sc[L"accent"_k]) : v_sc[L"accent"_k]);
            V v_S = list({});
            V v_xAcc = V(0);
            for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
                verifyBudget();
                V v_uu = ((v_i / v_N) * v_ext);
                V v_z = v_zf({v_uu});
                V v_dz = (((v_zf({(v_uu + V(0.01))}) - v_zf({(v_uu - V(0.01))})) / V(0.02)) / v_Wf);
                if(V(v_i > V(0))){
                    (v_xAcc += (((v_Wf * v_ext) / v_N) / V(std::sqrt(((V(1) + (v_dz * v_dz))).number()))));
                }
                V v_hs = (V(1) + (v_z / v_D));
                V v_droop = ((((v_uu * v_uu) * v_Hf) * V(0.05)) - (v_z * V(0.12)));
                V v_x = (v_poleX + (v_side * v_xAcc));
                v_S.invoke(L"push"_k, {record({{L"u"_k, v_uu}, {L"x"_k, v_x}, {L"top"_k, ((v_y0 + v_droop) - (((v_hs - V(1)) * v_Hf) / V(2)))}, {L"bot"_k, (((v_y0 + v_droop) + (v_Hf * v_hs)) - (((v_hs - V(1)) * v_Hf) / V(2)))}, {L"sl"_k, v_dz}, {L"hs"_k, v_hs}})});
            }
            V v_pa = (v_tin({v_env, V(0), V(0.3), v_E[L"outCubic"_k]}) * (V(v_Pm[L"mode"_k] == L"raise"_v) ? (V(1) - v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.5)) / V(0.5))})})) : v_out));
            V v_pw = maximum({V(3), (v_u * V(0.011))});
            V v_ptop = ((((v_H / V(2)) - (v_Hf / V(2))) - (v_H * V(0.03))) - (v_Hf * V(0.3)));
            v_env.invoke(L"rect"_k, {(v_poleX - (v_pw / V(2))), v_ptop, v_pw, (v_H * V(1.2)), v_sc[L"sub"_k], v_pa, V(false)});
            v_env.invoke(L"circle"_k, {v_poleX, v_ptop, (v_pw * V(1.5)), v_sc[L"accent"_k], V(nullptr), V(0), v_pa, V(false)});
            if(([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_H * V(1.2)));})(V((v_unf * v_out) <= V(0.001)))){
                return V(nullptr);
            }
            V v_sw = V(v_Pm[L"tail"_k] == L"swallow"_v);
            V v_at0 = formula([=](Arguments args126) mutable -> V {
                V v_uu = args126[0];
                V v_f = (root[L"clamp"_k]({(v_uu / v_ext)}) * v_N);
                V v_i = minimum({(v_N - V(1)), V(std::floor((v_f).number()))});
                V v_t = (v_f - v_i);
                V v_a = v_S[v_i];
                V v_b = v_S[(v_i + V(1))];
                return record({{L"x"_k, root[L"lerp"_k]({v_a[L"x"_k], v_b[L"x"_k], v_t})}, {L"top"_k, root[L"lerp"_k]({v_a[L"top"_k], v_b[L"top"_k], v_t})}, {L"bot"_k, root[L"lerp"_k]({v_a[L"bot"_k], v_b[L"bot"_k], v_t})}});
            });
            V v_sil = v_S.invoke(L"map"_k, {formula([&](Arguments args127) mutable -> V {
                V v_q = args127[0];
                return list({v_q[L"x"_k], v_q[L"top"_k]});
            })});
            if(v_sw){
                V v_q = v_at0({(v_ext * V(0.86))});
                v_sil.invoke(L"push"_k, {list({v_q[L"x"_k], ((v_q[L"top"_k] + v_q[L"bot"_k]) / V(2))})});
            }
            for(V v_i = v_N; V(v_i >= V(0)); (v_i--)){
                verifyBudget();
                v_sil.invoke(L"push"_k, {list({v_S[v_i][L"x"_k], v_S[v_i][L"bot"_k]})});
            }
            v_env.invoke(L"poly"_k, {v_sil, v_col, v_out, V(false)});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_sil.invoke(L"forEach"_k, {formula([&](Arguments args128) mutable -> V {
                    V v_p = args128[0];
                    V v_i = args128[1];
                    return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
                })});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"clip"_k);
                V v_band = formula([=](Arguments args129) mutable -> V {
                    V v_v0 = args129[0];
                    V v_v1 = args129[1];
                    V v_c = args129[2];
                    V v_a = args129[3];
                    V v_pts = v_S.invoke(L"map"_k, {formula([&](Arguments args130) mutable -> V {
                        V v_q = args130[0];
                        return list({v_q[L"x"_k], root[L"lerp"_k]({v_q[L"top"_k], v_q[L"bot"_k], v_v0})});
                    })});
                    for(V v_i = v_N; V(v_i >= V(0)); (v_i--)){
                        verifyBudget();
                        v_pts.invoke(L"push"_k, {list({v_S[v_i][L"x"_k], root[L"lerp"_k]({v_S[v_i][L"top"_k], v_S[v_i][L"bot"_k], v_v1})})});
                    }
                    v_env.invoke(L"poly"_k, {v_pts, v_c, v_a, V(false)});
                    return {};
                });
                if(V(v_Pm[L"trim"_k] == L"bands"_v)){
                    v_band({V(0.08), V(0.15), v_trimC, v_out});
                    v_band({V(0.85), V(0.92), v_trimC, v_out});
                }
                if(V(v_Pm[L"trim"_k] == L"edge"_v)){
                    V v_a = v_S[V(0)];
                    V v_b = v_S[minimum({v_N, V(3)})];
                    v_env.invoke(L"poly"_k, {list({list({(v_a[L"x"_k] - (v_side * V(2))), (v_a[L"top"_k] - V(4))}), list({v_b[L"x"_k], (v_b[L"top"_k] - V(4))}), list({v_b[L"x"_k], (v_b[L"bot"_k] + V(4))}), list({(v_a[L"x"_k] - (v_side * V(2))), (v_a[L"bot"_k] + V(4))})}), v_trimC, v_out, V(false)});
                }
                for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                    verifyBudget();
                    V v_a = v_S[v_i];
                    V v_b = v_S[(v_i + V(1))];
                    V v_v = root[L"clamp"_k]({((((-(v_a[L"sl"_k] + v_b[L"sl"_k])) / V(2)) * v_side) * V(0.9)), (-V(0.4)), V(0.2)});
                    if(V(V(std::abs((v_v).number())) < V(0.02))){
                        continue;
                    }
                    v_env.invoke(L"poly"_k, {list({list({v_a[L"x"_k], (v_a[L"top"_k] - V(4))}), list({v_b[L"x"_k], (v_b[L"top"_k] - V(4))}), list({v_b[L"x"_k], (v_b[L"bot"_k] + V(4))}), list({v_a[L"x"_k], (v_a[L"bot"_k] + V(4))})}), (V(v_v < V(0)) ? v_darkOf({v_sc}) : v_lightOf({v_sc})), ((V(std::abs((v_v).number())) * V(0.8)) * v_out), V(false)});
                }
                v_ctx.invoke(L"restore"_k);
            }
            v_env.invoke(L"circle"_k, {(v_poleX + ((v_side * v_pw) * V(0.2))), (v_S[V(0)][L"top"_k] + (v_Hf * V(0.04))), (v_pw * V(0.9)), V(nullptr), v_sc[L"sub"_k], maximum({V(1), (v_pw * V(0.3))}), v_out, V(false)});
            v_env.invoke(L"circle"_k, {(v_poleX + ((v_side * v_pw) * V(0.2))), (v_S[V(0)][L"bot"_k] - (v_Hf * V(0.04))), (v_pw * V(0.9)), V(nullptr), v_sc[L"sub"_k], maximum({V(1), (v_pw * V(0.3))}), v_out, V(false)});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_Wf * (V(v_Pm[L"tail"_k] == L"swallow"_v) ? V(0.66) : V(0.78))), (v_Hf * (V(v_Pm[L"trim"_k] == L"bands"_v) ? V(0.58) : V(0.68))), v_o}), (v_Hf * V(0.42))});
            V v_lay = root[L"layoutText"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, v_o[L"track"_k]}, {L"lead"_k, v_o[L"lead"_k]}})});
            V v_uC = ((V(v_Pm[L"tail"_k] == L"swallow"_v) ? V(0.46) : V(0.52)) + (V(v_Pm[L"trim"_k] == L"edge"_v) ? V(0.03) : V(0)));
            V v_bb = V(nullptr);
            V v_at = formula([=](Arguments args131) mutable -> V {
                V v_uu = args131[0];
                V v_f = (root[L"clamp"_k]({(v_uu / v_ext)}) * v_N);
                V v_i = minimum({(v_N - V(1)), V(std::floor((v_f).number()))});
                V v_t = (v_f - v_i);
                V v_a = v_S[v_i];
                V v_b = v_S[(v_i + V(1))];
                return record({{L"x"_k, root[L"lerp"_k]({v_a[L"x"_k], v_b[L"x"_k], v_t})}, {L"top"_k, root[L"lerp"_k]({v_a[L"top"_k], v_b[L"top"_k], v_t})}, {L"bot"_k, root[L"lerp"_k]({v_a[L"bot"_k], v_b[L"bot"_k], v_t})}, {L"sl"_k, root[L"lerp"_k]({v_a[L"sl"_k], v_b[L"sl"_k], v_t})}, {L"hs"_k, root[L"lerp"_k]({v_a[L"hs"_k], v_b[L"hs"_k], v_t})}});
            });
            V sourceentry132 = v_lay;
            for(V entry132 : sourceentry132.each()){
                verifyBudget();
                V v_g = entry132;
                if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                    continue;
                }
                V v_uu = (v_uC + ((v_side * v_g[L"x"_k]) / v_Wf));
                if(V(v_uu > v_ext)){
                    continue;
                }
                V v_q = v_at({v_uu});
                V v_v = (V(0.5) + (v_g[L"y"_k] / v_Hf));
                V v_y = root[L"lerp"_k]({v_q[L"top"_k], v_q[L"bot"_k], v_v});
                V v_cs = (V(1) / V(std::sqrt(((V(1) + (v_q[L"sl"_k] * v_q[L"sl"_k]))).number())));
                V v_slope = ((((v_at({(v_uu + V(0.01))})[L"top"_k] + v_at({(v_uu + V(0.01))})[L"bot"_k]) - (v_at({(v_uu - V(0.01))})[L"top"_k] + v_at({(v_uu - V(0.01))})[L"bot"_k])) / V(2)) / (V(std::abs(((v_at({(v_uu + V(0.01))})[L"x"_k] - v_at({(v_uu - V(0.01))})[L"x"_k])).number())) + V(0.001)));
                V v_m = list({v_cs, ((v_slope * v_cs) * v_side), V(0), v_q[L"hs"_k], v_q[L"x"_k], v_y});
                (v_bb = v_UB({v_bb, v_drawAff({v_env, record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (V(0.1) + (v_uu * V(0.6)))})}}), v_m})}));
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({minimum({v_S[V(0)][L"x"_k], v_S[v_N][L"x"_k]}), v_S[V(0)][L"top"_k], maximum({v_S[V(0)][L"x"_k], v_S[v_N][L"x"_k]}), v_S[V(0)][L"bot"_k]});})(v_bb);
        })}
    })});
    v_reg({L"ribbon"_v, record({
        {L"name"_k, L"リボン"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.7)},
        {L"ae"_k, L"wave"_v},
        {L"fits"_k, formula([=](Arguments args133) mutable -> V {
            V v_n = args133[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.8)}, {L"blur"_k, V(1.2)}, {L"pop"_k, V(0.8)}, {L"slice"_k, V(0.3)}, {L"stretch"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args134) mutable -> V {
            V v_rng = args134[0];
            V v_cut = args134[1];
            V v_st = args134[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.1)})}, {L"freq"_k, v_rng.invoke(L"range"_k, {V(0.55), V(0.9)})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"ink"_v})})}, {L"reveal"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"left"_v})})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(6)), V(6)})}});
        })},
        {L"render"_k, formula([=](Arguments args135) mutable -> V {
            V v_env = args135[0];
            V item136 = v_env;
            V v_W = item136[L"W"_k];
            V v_H = item136[L"H"_k];
            V v_sc = item136[L"sc"_k];
            V v_ctx = item136[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_rowsT = (V(v_n > (v_port ? V(6) : V(10))) ? v_chunksK({v_t0, (([&](V t)->V{return bool(t) ? v_port : t;})(V(v_n > V(12))) ? V(3) : V(2))}) : list({v_t0}));
            V v_nR = v_rowsT[L"length"_k];
            V v_out = v_tout({v_env});
            V v_pc = v_plateCol({v_sc, (V(v_Pm[L"col"_k] == L"ink"_v) ? list({v_sc[L"ink"_k], v_sc[L"accent"_k]}) : list({v_sc[L"accent"_k], v_sc[L"ink"_k]}))});
            V v_back = v_shade({v_sc, v_pc, (-V(0.42))});
            V v_tc = v_onCol({v_sc, v_pc});
            V v_mot = ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]);
            V v_bb = V(nullptr);
            V v_x0 = (v_W * V(0.09));
            V v_x1 = (v_W * V(0.91));
            V v_L = (v_x1 - v_x0);
            V v_size = (v_u * V(0.16));
            V sourceentry137 = v_rowsT;
            for(V entry137 : sourceentry137.each()){
                verifyBudget();
                V v_r = entry137;
                V v_a = V(0);
                V sourceentry138 = v_r;
                for(V entry138 : sourceentry138.each()){
                    verifyBudget();
                    V v_ch = entry138;
                    (v_a += (v_adv({v_Pm[L"font"_k], v_ch}) * V(1.05)));
                }
                (v_size = minimum({v_size, ((v_L * V(0.58)) / maximum({V(1), v_a}))}));
            }
            (v_size = minimum({v_size, ((v_H * V(0.62)) / (v_nR * V(2.3)))}));
            V v_bw = (v_size * V(0.72));
            v_rowsT.invoke(L"forEach"_k, {formula([&](Arguments args139) mutable -> V {
                V v_row = args139[0];
                V v_ri = args139[1];
                V v_cy = ((v_H / V(2)) + (((v_ri - ((v_nR - V(1)) / V(2))) * v_size) * V(2.35)));
                V v_A = (((v_H * v_Pm[L"amp"_k]) * (V(v_nR > V(1)) ? V(0.55) : V(1))) * (V(1) + (V(0.12) * V(std::sin((((v_env[L"ltb"_k] * V(1.1)) + v_ri)).number())))));
                V v_ph = ((v_Pm[L"ph"_k] + (v_ri * V(2.1))) + (((v_env[L"ltb"_k] * V(0.9)) * v_mot) * V(0.6)));
                V v_tl = (V(std::tan(((v_Pm[L"tilt"_k] * root[L"DEG"_k])).number())) * ((v_ri % V(2)) ? (-V(1)) : V(1)));
                V v_path = formula([=](Arguments args140) mutable -> V {
                    V v_x = args140[0];
                    return list({v_x, ((v_cy + (v_A * V(std::sin((((((root[L"TAU"_k] * v_Pm[L"freq"_k]) * (v_x - v_x0)) / v_L) + v_ph)).number())))) + ((v_x - (v_W / V(2))) * v_tl))});
                });
                V v_NS = V(90);
                V v_pts = list({});
                V v_acc = list({V(0)});
                for(V v_i = V(0); V(v_i <= v_NS); (v_i++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {v_path({(v_x0 + ((v_L * v_i) / v_NS))})});
                }
                for(V v_i = V(1); V(v_i <= v_NS); (v_i++)){
                    verifyBudget();
                    v_acc.invoke(L"push"_k, {(v_acc[(v_i - V(1))] + V(std::hypot(((v_pts[v_i][V(0)] - v_pts[(v_i - V(1))][V(0)])).number(), ((v_pts[v_i][V(1)] - v_pts[(v_i - V(1))][V(1)])).number())))});
                }
                V v_TL = v_acc[v_NS];
                V v_atS = formula([=](Arguments args141) mutable -> V {
                    V v_s = args141[0];
                    (v_s = root[L"clamp"_k]({v_s, V(0), v_TL}));
                    V v_lo = V(0);
                    V v_hi = v_NS;
                    while(V((v_hi - v_lo) > V(1))){
                        verifyBudget();
                        V v_m = ((v_lo + v_hi) >> V(1));
                        if(V(v_acc[v_m] <= v_s)){
                            (v_lo = v_m);
                        }else{
                            (v_hi = v_m);
                        }
                    }
                    V v_f = ((v_s - v_acc[v_lo]) / maximum({V(0.000001), (v_acc[v_hi] - v_acc[v_lo])}));
                    V v_p = list({root[L"lerp"_k]({v_pts[v_lo][V(0)], v_pts[v_hi][V(0)], v_f}), root[L"lerp"_k]({v_pts[v_lo][V(1)], v_pts[v_hi][V(1)], v_f})});
                    V v_ang = V(std::atan2(((v_pts[v_hi][V(1)] - v_pts[v_lo][V(1)])).number(), ((v_pts[v_hi][V(0)] - v_pts[v_lo][V(0)])).number()));
                    return record({{L"p"_k, v_p}, {L"ang"_k, v_ang}});
                });
                V v_tau = formula([=](Arguments args142) mutable -> V {
                    V v_f = args142[0];
                    V v_d = V(std::abs(((v_f - V(0.5))).number()));
                    return (V(v_d < V(0.33)) ? V(1) : V(std::cos((((V(3.141592653589793) * (v_d - V(0.33))) / V(0.17))).number())));
                });
                V v_e = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - (v_ri * V(0.12))) / V(0.75))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                V v_vis = formula([=](Arguments args143) mutable -> V {
                    V v_f = args143[0];
                    return (V(v_Pm[L"reveal"_k] == L"left"_v) ? V(v_f <= v_e) : V(V(std::abs(((v_f - V(0.5))).number())) <= (v_e / V(2))));
                });
                V v_NB = V(64);
                V v_seg = list({});
                for(V v_i = V(0); V(v_i <= v_NB); (v_i++)){
                    verifyBudget();
                    V v_f = (v_i / v_NB);
                    V v_q = v_atS({(v_f * v_TL)});
                    V v_t = v_tau({v_f});
                    V v_nx = (-V(std::sin((v_q[L"ang"_k]).number())));
                    V v_ny = V(std::cos((v_q[L"ang"_k]).number()));
                    v_seg.invoke(L"push"_k, {record({{L"f"_k, v_f}, {L"t"_k, v_t}, {L"a"_k, list({(v_q[L"p"_k][V(0)] + ((v_nx * v_bw) * v_t)), (v_q[L"p"_k][V(1)] + ((v_ny * v_bw) * v_t))})}, {L"b"_k, list({(v_q[L"p"_k][V(0)] - ((v_nx * v_bw) * v_t)), (v_q[L"p"_k][V(1)] - ((v_ny * v_bw) * v_t))})}, {L"p"_k, v_q[L"p"_k]}, {L"ang"_k, v_q[L"ang"_k]}})});
                }
                V v_sh = (v_size * V(0.1));
                V v_vs = v_seg.invoke(L"filter"_k, {formula([&](Arguments args144) mutable -> V {
                    V v_q = args144[0];
                    return v_vis({v_q[L"f"_k]});
                })});
                if(V(v_vs[L"length"_k] > V(1))){
                    v_env.invoke(L"poly"_k, {v_vs.invoke(L"map"_k, {formula([&](Arguments args145) mutable -> V {
                        V v_q = args145[0];
                        return list({(v_q[L"a"_k][V(0)] + v_sh), (v_q[L"a"_k][V(1)] + (v_sh * V(1.4)))});
                    })}).invoke(L"concat"_k, {v_vs.invoke(L"slice"_k).invoke(L"reverse"_k).invoke(L"map"_k, {formula([&](Arguments args146) mutable -> V {
                        V v_q = args146[0];
                        return list({(v_q[L"b"_k][V(0)] + v_sh), (v_q[L"b"_k][V(1)] + (v_sh * V(1.4)))});
                    })})}), v_darkOf({v_sc}), V(0.22), V(false)});
                }
                auto* state_v_run_3 = pool->make(V{});
                (*state_v_run_3) = list({});
                V v_flush = formula([=](Arguments ) mutable -> V {
                    if(V((*state_v_run_3)[L"length"_k] > V(1))){
                        V v_t = (*state_v_run_3)[V(std::floor((((*state_v_run_3)[L"length"_k] / V(2))).number()))][L"t"_k];
                        v_env.invoke(L"poly"_k, {(*state_v_run_3).invoke(L"map"_k, {formula([&](Arguments args148) mutable -> V {
                            V v_q = args148[0];
                            return v_q[L"a"_k];
                        })}).invoke(L"concat"_k, {(*state_v_run_3).invoke(L"slice"_k).invoke(L"reverse"_k).invoke(L"map"_k, {formula([&](Arguments args149) mutable -> V {
                            V v_q = args149[0];
                            return v_q[L"b"_k];
                        })})}), (V(v_t >= V(0)) ? v_pc : v_back), V(1), ([&](V t)->V{return bool(t) ? V(v_t >= V(0)) : t;})(v_gIn({v_env}))});
                        if(V(v_t >= V(0))){
                            v_env.invoke(L"line"_k, {(*state_v_run_3).invoke(L"filter"_k, {formula([&](Arguments args150) mutable -> V {
                                V v_q = args150[0];
                                return V(v_q[L"t"_k] > V(0.6));
                            })}).invoke(L"map"_k, {formula([&](Arguments args151) mutable -> V {
                                V v_q = args151[0];
                                return v_q[L"a"_k];
                            })}), v_shade({v_sc, v_pc, V(0.3)}), maximum({V(1), (v_size * V(0.02))}), V(0.8), V(false)});
                        }
                    }
                    ((*state_v_run_3) = list({}));
                    return {};
                });
                for(V v_i = V(0); V(v_i <= v_NB); (v_i++)){
                    verifyBudget();
                    V v_q = v_seg[v_i];
                    if(V(!v_vis({v_q[L"f"_k]}))){
                        v_flush({});
                        continue;
                    }
                    if(([&](V t)->V{return bool(t) ? V(sign(([&](V t)->V{return bool(t) ? t : V(1);})((*state_v_run_3)[((*state_v_run_3)[L"length"_k] - V(1))][L"t"_k])) != sign(([&](V t)->V{return bool(t) ? t : V(1);})(v_q[L"t"_k]))) : t;})((*state_v_run_3)[L"length"_k])){
                        V v_last = (*state_v_run_3)[((*state_v_run_3)[L"length"_k] - V(1))];
                        v_flush({});
                        (*state_v_run_3).invoke(L"push"_k, {v_last});
                    }
                    (*state_v_run_3).invoke(L"push"_k, {v_q});
                }
                v_flush({});
                for(V v_i = V(0); V(v_i < v_NB); (v_i++)){
                    verifyBudget();
                    V v_A0 = v_seg[v_i];
                    V v_B0 = v_seg[(v_i + V(1))];
                    if(([&](V t)->V{return bool(t) ? t : V(!v_vis({v_B0[L"f"_k]}));})(V(!v_vis({v_A0[L"f"_k]})))){
                        continue;
                    }
                    V v_t = ((v_A0[L"t"_k] + v_B0[L"t"_k]) / V(2));
                    if(V(V(std::abs((v_t).number())) > V(0.97))){
                        continue;
                    }
                    v_env.invoke(L"poly"_k, {list({v_A0[L"a"_k], v_B0[L"a"_k], v_B0[L"b"_k], v_A0[L"b"_k]}), v_darkOf({v_sc}), ((V(1) - V(std::abs((v_t).number()))) * V(0.4)), V(false)});
                }
                V sourceentry152 = list({V(0), v_NB});
                for(V entry152 : sourceentry152.each()){
                    verifyBudget();
                    V v_end = entry152;
                    V v_S0 = v_seg[v_end];
                    if(V(!v_vis({v_S0[L"f"_k]}))){
                        continue;
                    }
                    V v_dirn = (V(v_end == V(0)) ? V(1) : (-V(1)));
                    V v_ext = list({((((-V(std::cos((v_S0[L"ang"_k]).number()))) * v_bw) * V(1.3)) * v_dirn), ((((-V(std::sin((v_S0[L"ang"_k]).number()))) * v_bw) * V(1.3)) * v_dirn)});
                    V v_c = v_shade({v_sc, v_back, (-V(0.12))});
                    v_env.invoke(L"poly"_k, {list({v_S0[L"a"_k], list({(v_S0[L"a"_k][V(0)] + v_ext[V(0)]), (v_S0[L"a"_k][V(1)] + v_ext[V(1)])}), list({(v_S0[L"p"_k][V(0)] + (v_ext[V(0)] * V(0.45))), (v_S0[L"p"_k][V(1)] + (v_ext[V(1)] * V(0.45)))}), list({(v_S0[L"b"_k][V(0)] + v_ext[V(0)]), (v_S0[L"b"_k][V(1)] + v_ext[V(1)])}), v_S0[L"b"_k]}), v_c, V(1), V(false)});
                }
                V v_chars = flatten({v_row});
                V v_ads = v_chars.invoke(L"map"_k, {formula([&](Arguments args153) mutable -> V {
                    V v_ch = args153[0];
                    return ((v_adv({v_Pm[L"font"_k], v_ch}) * v_size) * V(1.05));
                })});
                V v_tot = v_ads.invoke(L"reduce"_k, {formula([&](Arguments args154) mutable -> V {
                    V v_a = args154[0];
                    V v_b = args154[1];
                    return (v_a + v_b);
                }), V(0)});
                V v_s0 = ((v_TL / V(2)) - (v_tot / V(2)));
                v_chars.invoke(L"forEach"_k, {formula([&](Arguments args155) mutable -> V {
                    V v_ch = args155[0];
                    V v_i = args155[1];
                    V v_sc0 = (v_s0 + (v_ads[v_i] / V(2)));
                    (v_s0 += v_ads[v_i]);
                    if(V(v_ch == L" "_v)){
                        return V{};
                    }
                    V v_f = (v_sc0 / v_TL);
                    if(V(!v_vis({v_f}))){
                        return V{};
                    }
                    V v_q = v_atS({v_sc0});
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_q[L"p"_k][V(0)]}, {L"y"_k, v_q[L"p"_k][V(1)]}, {L"rot"_k, (v_q[L"ang"_k] / root[L"DEG"_k])}, {L"sy"_k, v_tau({v_f})}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, ((v_ri * V(0.12)) + ((V(v_Pm[L"reveal"_k] == L"left"_v) ? v_f : (V(std::abs(((v_f - V(0.5))).number())) * V(2))) * V(0.6)))})}})})}));
                    return {};
                })});
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"pendulum"_v, record({
        {L"name"_k, L"振り子"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(1.2)},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args156) mutable -> V {
            V v_n = args156[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2)}, {L"drop"_k, V(1.4)}, {L"pop"_k, V(1.2)}, {L"blur"_k, V(0.8)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.3)}, {L"stretch"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args157) mutable -> V {
            V v_rng = args157[0];
            V v_cut = args157[1];
            V v_st = args157[2];
            V v_n = v_cut[L"n"_k];
            V v_port = V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
            V v_spaced = regex(L"\\s", L"").invoke(L"test"_k, {string(v_cut[L"text"_k]).invoke(L"trim"_k)});
            V v_opts = list({});
            if(([&](V t)->V{return bool(t) ? V(!v_spaced) : t;})(V(v_n <= (v_port ? V(5) : V(8))))){
                v_opts.invoke(L"push"_k, {L"cradle"_v, L"cradle"_v});
            }
            if(([&](V t)->V{return bool(t) ? V(!v_spaced) : t;})(V(v_n <= V(12)))){
                v_opts.invoke(L"push"_k, {L"fan"_v, (v_port ? L"fan"_v : L"chunks"_v)});
            }
            if(V(v_n >= V(4))){
                v_opts.invoke(L"push"_k, {L"chunks"_v});
            }
            V v_mode = v_rng.invoke(L"pick"_k, {(v_opts[L"length"_k] ? v_opts : list({L"chunks"_v}))});
            return record({{L"mode"_k, v_mode}, {L"chunks"_k, v_chunksK({v_cut[L"text"_k], root[L"clamp"_k]({V(std::ceil(((v_n / V(4))).number())), V(2), V(4)})})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"period"_k, v_rng.invoke(L"range"_k, {V(1.05), V(1.4)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(22), V(30)})}, {L"phase"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args158) mutable -> V {
            V v_env = args158[0];
            V item159 = v_env;
            V v_W = item159[L"W"_k];
            V v_H = item159[L"H"_k];
            V v_sc = item159[L"sc"_k];
            V v_ctx = item159[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_chs = v_slotsOf({v_cut[L"text"_k]}).invoke(L"filter"_k, {formula([&](Arguments args160) mutable -> V {
                V v_c = args160[0];
                return V(v_c != L" "_v);
            })});
            V v_n = v_chs[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_out = v_tout({v_env});
            V v_mot = ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]);
            V v_port = v_isPort({v_env});
            V v_mode = v_Pm[L"mode"_k];
            if(([&](V t)->V{return bool(t) ? V(v_n > (v_port ? V(6) : V(9))) : t;})(V(v_mode == L"cradle"_v))){
                (v_mode = L"fan"_v);
            }
            if(([&](V t)->V{return bool(t) ? V(v_n > V(13)) : t;})(V(v_mode == L"fan"_v))){
                (v_mode = L"chunks"_v);
            }
            V v_lw = maximum({V(1), (v_u * V(0.0015))});
            V v_pc = v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})});
            V v_tc = v_onCol({v_sc, v_pc});
            V v_fa = (v_tin({v_env, V(0), V(0.45), v_E[L"outCubic"_k]}) * v_out);
            V v_bb = V(nullptr);
            if(V(v_mode == L"cradle"_v)){
                V v_r = minimum({((v_W * V(0.84)) / ((v_n * V(2.02)) + V(1.2))), (v_H * V(0.13)), (v_u * V(0.12))});
                V v_L = minimum({(v_H * V(0.42)), (v_r * V(5.2))});
                V v_cx = (v_W / V(2));
                V v_x0 = (v_cx - ((v_n - V(1)) * v_r));
                V v_py = ((v_H / V(2)) - (v_L * V(0.62)));
                V v_by = (v_py + v_L);
                V v_fw = (((v_n - V(1)) * v_r) + (v_r * V(2.6)));
                V v_fb = ((v_by + v_r) + (v_H * V(0.06)));
                V v_fc = v_sc[L"sub"_k];
                v_env.invoke(L"line"_k, {list({list({(v_cx - v_fw), v_fb}), list({(v_cx - v_fw), v_py}), list({(v_cx + v_fw), v_py}), list({(v_cx + v_fw), v_fb})}), v_fc, maximum({V(2), (v_u * V(0.006))}), v_fa, V(false)});
                v_env.invoke(L"rrect"_k, {((v_cx - v_fw) - (v_r * V(0.7))), v_fb, ((v_fw * V(2)) + (v_r * V(1.4))), (v_r * V(0.28)), (v_r * V(0.1)), v_fc, v_fa, V(false)});
                V v_T = v_Pm[L"period"_k];
                V v_w = (root[L"TAU"_k] / v_T);
                V v_A = ((v_Pm[L"amp"_k] * root[L"DEG"_k]) * (V(0.6) + (V(0.5) * v_mot)));
                V v_t0 = V(0.75);
                V v_tau = (v_env[L"ltb"_k] - v_t0);
                V v_sAng = (V(v_tau > V(0)) ? (-V(std::cos(((v_w * v_tau)).number()))) : (-V(1)));
                V v_lift = (V(v_tau > V(0)) ? V(1) : v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.25)) / V(0.45))})}));
                V v_decay = (V(1) - (V(0.25) * root[L"clamp"_k]({(v_tau / V(6))})));
                v_chs.invoke(L"forEach"_k, {formula([&](Arguments args161) mutable -> V {
                    V v_ch = args161[0];
                    V v_i = args161[1];
                    V v_px = (v_x0 + ((v_i * v_r) * V(2)));
                    V v_th = V(0);
                    if(V(v_i == V(0))){
                        (v_th = (((v_A * v_decay) * minimum({V(0), v_sAng})) * (V(v_tau > V(0)) ? V(1) : v_lift)));
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_n > V(1)) : t;})(V(v_i == (v_n - V(1))))){
                        (v_th = ((v_A * v_decay) * maximum({V(0), v_sAng})));
                    }
                    if(V(v_n == V(1))){
                        (v_th = (((v_A * v_decay) * v_sAng) * v_lift));
                    }
                    V v_drop = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - (v_i * V(0.05))) / V(0.35))}), V(1.4)});
                    V v_Lc = (v_L * v_drop);
                    V v_bx = (v_px + (V(std::sin((v_th).number())) * v_Lc));
                    V v_byy = (v_py + (V(std::cos((v_th).number())) * v_Lc));
                    if(V(v_drop <= V(0))){
                        return V{};
                    }
                    V v_d = (v_r * V(0.85));
                    v_env.invoke(L"line"_k, {list({list({(v_px - v_d), v_py}), list({v_bx, v_byy})}), v_sc[L"sub"_k], v_lw, (V(0.9) * v_out), V(false)});
                    v_env.invoke(L"line"_k, {list({list({(v_px + v_d), v_py}), list({v_bx, v_byy})}), v_sc[L"sub"_k], v_lw, (V(0.9) * v_out), V(false)});
                    v_env.invoke(L"circle"_k, {v_bx, v_byy, (v_r * V(0.985)), v_pc, V(nullptr), V(0), v_out, v_gIn({v_env})});
                    v_env.invoke(L"circle"_k, {(v_bx - (v_r * V(0.35))), (v_byy - (v_r * V(0.38))), (v_r * V(0.2)), v_lightOf({v_sc}), V(nullptr), V(0), (V(0.35) * v_out), V(false)});
                    v_env.invoke(L"circle"_k, {v_bx, v_byy, (v_r * V(0.985)), V(nullptr), root[L"mix"_k]({v_pc, v_darkOf({v_sc}), V(0.4)}), v_lw, v_out, V(false)});
                    if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_i == (v_n - V(1)));})(([&](V t)->V{return bool(t) ? V(v_n > V(1)) : t;})(V(v_i == V(0)))) : t;})(V(v_tau > V(0)))){
                        V v_ph = (((v_w * v_tau) / V(3.141592653589793)) % V(2));
                        V v_near = minimum({V(std::abs(((v_ph - V(0.5))).number())), V(std::abs(((v_ph - V(1.5))).number()))});
                        if(([&](V t)->V{return bool(t) ? V(V(v_i == V(0)) == V(V(std::abs(((v_ph - V(0.5))).number())) < V(0.08))) : t;})(V(v_near < V(0.08)))){
                            V v_k = (V(1) - (v_near / V(0.08)));
                            V v_sx = (v_px + (V(v_i == V(0)) ? v_r : (-v_r)));
                            for(V v_q = (-V(1)); V(v_q <= V(1)); (v_q++)){
                                verifyBudget();
                                v_env.invoke(L"line"_k, {list({list({(v_sx + (V(v_i == V(0)) ? (v_r * V(0.2)) : ((-v_r) * V(0.2)))), (v_byy + ((v_q * v_r) * V(0.5)))}), list({(v_sx + (V(v_i == V(0)) ? (v_r * V(0.55)) : ((-v_r) * V(0.55)))), (v_byy + ((v_q * v_r) * V(0.9)))})}), v_sc[L"accent"_k], maximum({V(1.5), (v_r * V(0.05))}), (v_k * v_out), V(false)});
                            }
                        }
                    }
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_r * V(1.08))}, {L"x"_k, v_bx}, {L"y"_k, v_byy}, {L"rot"_k, ((-v_th) / root[L"DEG"_k])}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (V(0.15) + (v_i * V(0.05)))})}})})}));
                    return {};
                })});
                return v_bb;
            }
            V v_items = (V(v_mode == L"fan"_v) ? v_chs.invoke(L"map"_k, {formula([&](Arguments args162) mutable -> V {
                V v_c = args162[0];
                return record({{L"t"_k, v_c}});
            })}) : (([&](V t)->V{return bool(t) ? v_Pm[L"chunks"_k][L"length"_k] : t;})(v_Pm[L"chunks"_k]) ? v_Pm[L"chunks"_k] : v_chunksK({v_cut[L"text"_k], V(3)})).invoke(L"map"_k, {formula([&](Arguments args163) mutable -> V {
                V v_c = args163[0];
                return record({{L"t"_k, v_flat({v_c})}});
            })}));
            V v_k = v_items[L"length"_k];
            V v_px = ((v_W / V(2)) + (([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_mode == L"chunks"_v)) ? V(0) : V(0)));
            V v_py = (v_H * V(0.06));
            V v_size;
            V v_step;
            V v_L0;
            V v_plateW = list({});
            if(V(v_mode == L"fan"_v)){
                (v_step = minimum({((v_H * V(0.84)) / (v_k + V(1.2))), (v_W * V(0.2))}));
                (v_size = (v_step * V(0.84)));
                (v_L0 = (v_step * V(1.4)));
            }else{
                V v_wMax = (v_W * (v_port ? V(0.8) : V(0.56)));
                (v_size = minimum(flatten({v_items.invoke(L"map"_k, {formula([&](Arguments args164) mutable -> V {
                    V v_q = args164[0];
                    return root[L"fitSize"_k]({v_q[L"t"_k], v_Pm[L"font"_k], v_wMax, (((v_H * V(0.8)) / (v_k + V(1))) * V(0.62)), record({{L"track"_k, V(0.03)}})});
                })}), list({(v_u * V(0.14))})}).items()));
                (v_step = (v_size * V(1.75)));
                (v_L0 = maximum({((v_H * V(0.9)) - (v_step * v_k)), (v_size * V(2))}));
                (v_plateW = v_items.invoke(L"map"_k, {formula([&](Arguments args165) mutable -> V {
                    V v_q = args165[0];
                    return (root[L"measure"_k]({record({{L"text"_k, v_q[L"t"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.03)}})})[L"w"_k] + (v_size * V(0.8)));
                })}));
            }
            V v_Lmax = (v_L0 + (v_step * (v_k - V(1))));
            V v_A = (((V(v_mode == L"fan"_v) ? V(7) : V(5)) * root[L"DEG"_k]) * (V(0.5) + (V(0.7) * v_mot)));
            V v_rel = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.6))})});
            v_env.invoke(L"circle"_k, {v_px, v_py, maximum({V(3), (v_u * V(0.008))}), v_sc[L"accent"_k], V(nullptr), V(0), v_fa, V(false)});
            v_env.invoke(L"rect"_k, {(v_px - ((v_u * V(0.06)) * v_fa)), (v_py - maximum({V(2), (v_u * V(0.003))})), ((v_u * V(0.12)) * v_fa), maximum({V(3), (v_u * V(0.005))}), v_sc[L"sub"_k], v_fa, V(false)});
            V v_pos = v_items.invoke(L"map"_k, {formula([&](Arguments args166) mutable -> V {
                V v_q = args166[0];
                V v_i = args166[1];
                V v_L = (v_L0 + (v_step * v_i));
                V v_Ti = ((v_Pm[L"period"_k] * V(1.6)) * V(std::sqrt(((v_L / v_Lmax)).number())));
                V v_tau = maximum({V(0), (v_env[L"ltb"_k] - V(0.2))});
                V v_th = ((((v_A * v_Pm[L"side"_k]) * V(std::cos((((root[L"TAU"_k] * v_tau) / v_Ti)).number()))) * v_rel) + ((((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * V(30)) * root[L"DEG"_k]) * v_Pm[L"side"_k]) * (V(0.5) + (v_i / v_k))));
                V v_grow = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - (v_i * V(0.04))) / V(0.4))})});
                return record({{L"L"_k, (v_L * v_grow)}, {L"th"_k, v_th}, {L"grow"_k, v_grow}});
            })});
            v_pos.invoke(L"forEach"_k, {formula([&](Arguments args167) mutable -> V {
                V v_q = args167[0];
                V v_i = args167[1];
                if(V(v_q[L"grow"_k] > V(0))){
                    v_env.invoke(L"line"_k, {list({list({v_px, v_py}), list({(v_px + (V(std::sin((v_q[L"th"_k]).number())) * v_q[L"L"_k])), ((v_py + (V(std::cos((v_q[L"th"_k]).number())) * v_q[L"L"_k])) - (V(v_mode == L"fan"_v) ? (v_size * V(0.55)) : (v_size * V(0.62))))})}), v_sc[L"sub"_k], v_lw, (V(0.75) * v_out), V(false)});
                }
                return {};
            })});
            v_items.invoke(L"forEach"_k, {formula([&](Arguments args168) mutable -> V {
                V v_q = args168[0];
                V v_i = args168[1];
                V v_p = v_pos[v_i];
                if(V(v_p[L"grow"_k] <= V(0))){
                    return V{};
                }
                V v_bx = (v_px + (V(std::sin((v_p[L"th"_k]).number())) * v_p[L"L"_k]));
                V v_byy = (v_py + (V(std::cos((v_p[L"th"_k]).number())) * v_p[L"L"_k]));
                V v_col = (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) > V(1.6)) : t;})((v_i % V(2))) ? v_sc[L"accent"_k] : v_pc);
                if(V(v_mode == L"fan"_v)){
                    v_env.invoke(L"circle"_k, {v_bx, v_byy, (v_size * V(0.62)), v_col, V(nullptr), V(0), v_out, v_gIn({v_env})});
                }else{
                    V v_w2 = v_plateW[v_i];
                    V v_h2 = (v_size * V(1.24));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_bx, v_byy});
                    v_ctx.invoke(L"rotate"_k, {(-v_p[L"th"_k])});
                    v_env.invoke(L"rrect"_k, {((-v_w2) / V(2)), ((-v_h2) / V(2)), v_w2, v_h2, (v_h2 * V(0.14)), v_col, v_out, v_gIn({v_env})});
                    v_env.invoke(L"circle"_k, {V(0), (((-v_h2) / V(2)) + (v_h2 * V(0.12))), maximum({V(2), (v_size * V(0.06))}), v_sc[L"bg"_k], V(nullptr), V(0), v_out, V(false)});
                    v_ctx.invoke(L"restore"_k);
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_q[L"t"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (V(v_mode == L"fan"_v) ? (v_size * V(0.78)) : v_size)}, {L"track"_k, V(0.03)}, {L"x"_k, v_bx}, {L"y"_k, (v_byy + (V(v_mode == L"fan"_v) ? V(0) : (v_size * V(0.06))))}, {L"rot"_k, ((-v_p[L"th"_k]) / root[L"DEG"_k])}, {L"color"_k, v_onCol({v_sc, v_col})}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (V(0.12) + (v_i * V(0.05)))})}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"pile"_v, record({
        {L"name"_k, L"文字の山"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"scatter"_v},
        {L"fits"_k, formula([=](Arguments args169) mutable -> V {
            V v_n = args169[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2.4)}, {L"drop"_k, V(1.2)}, {L"pop"_k, V(0.8)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"stretch"_k, V(0.3)}, {L"assemble"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args170) mutable -> V {
            V v_rng = args170[0];
            V v_cut = args170[1];
            V v_st = args170[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"hf"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v, L"serif"_v})})})}, {L"peak"_k, v_rng.invoke(L"range"_k, {(-V(0.12)), V(0.12)})}, {L"hgt"_k, v_rng.invoke(L"range"_k, {V(0.26), V(0.34)})}, {L"order"_k, v_rng.invoke(L"pick"_k, {list({L"ltr"_v, L"random"_v, L"random"_v})})}, {L"dust"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args171) mutable -> V {
            V v_env = args171[0];
            V item172 = v_env;
            V v_W = item172[L"W"_k];
            V v_H = item172[L"H"_k];
            V v_sc = item172[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_t0});
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_rowsT = (V(v_n > (v_port ? V(5) : V(8))) ? v_chunksK({v_t0, (v_port ? V(std::ceil(((v_n / V(5))).number())) : V(2))}) : list({v_t0}));
            V v_nR = v_rowsT[L"length"_k];
            V v_out = v_tout({v_env});
            V v_size = minimum({(v_u * V(0.2)), ((v_H * V(0.5)) / (v_nR + V(0.6)))});
            V sourceentry173 = v_rowsT;
            for(V entry173 : sourceentry173.each()){
                verifyBudget();
                V v_r = entry173;
                V v_a = V(0);
                V sourceentry174 = v_r;
                for(V entry174 : sourceentry174.each()){
                    verifyBudget();
                    V v_ch = entry174;
                    (v_a += (v_adv({v_Pm[L"font"_k], v_ch}) * V(1.02)));
                }
                (v_size = minimum({v_size, ((v_W * (v_port ? V(0.86) : V(0.74))) / maximum({V(1), v_a}))}));
            }
            V v_maxTot = V(0);
            V sourceentry175 = v_rowsT;
            for(V entry175 : sourceentry175.each()){
                verifyBudget();
                V v_r = entry175;
                V v_a = V(0);
                V sourceentry176 = v_r;
                for(V entry176 : sourceentry176.each()){
                    verifyBudget();
                    V v_ch = entry176;
                    (v_a += ((v_adv({v_Pm[L"font"_k], v_ch}) * V(1.02)) * v_size));
                }
                (v_maxTot = maximum({v_maxTot, v_a}));
            }
            V v_cx = root[L"clamp"_k]({(v_W * (V(0.5) + (v_Pm[L"peak"_k] * (v_port ? V(0.2) : V(0.6))))), ((v_W * V(0.06)) + (v_maxTot / V(2))), ((v_W * V(0.94)) - (v_maxTot / V(2)))});
            V v_sig = maximum({(v_W * V(0.26)), (v_maxTot * V(0.68))});
            V v_yBase = (v_H * V(1.04));
            V v_Hm = (v_yBase - ((v_H * (V(0.5) + (v_Pm[L"hgt"_k] * V(0.25)))) + ((v_nR * v_size) * V(0.49))));
            V v_rise = ((((V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.5))})})) * v_Hm) * V(1.1)) + ((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * v_Hm) * V(0.5)));
            V v_bump = formula([=](Arguments args177) mutable -> V {
                V v_x = args177[0];
                return (((V(std::sin(((((v_x / v_W) * V(17)) + (v_s % V(7)))).number())) * v_H) * V(0.006)) + ((V(std::sin(((((v_x / v_W) * V(31)) + (v_s % V(5)))).number())) * v_H) * V(0.004)));
            });
            V v_surf = formula([=](Arguments args178) mutable -> V {
                V v_x = args178[0];
                return (((v_yBase + v_rise) - (v_Hm / (V(1) + V(std::pow((((v_x - v_cx) / v_sig)).number(), (V(4)).number()))))) + v_bump({v_x}));
            });
            V v_pool = v_poolOf({v_cut});
            V v_NP = v_pool[L"length"_k];
            V v_cell = root[L"clamp"_k]({(v_u * V(0.045)), V(16), V(60)});
            V v_heap = list({});
            V v_mound = list({});
            for(V v_i = V(0); V(v_i <= V(48)); (v_i++)){
                verifyBudget();
                V v_x = (((-v_W) * V(0.02)) + (((v_W * V(1.04)) * v_i) / V(48)));
                v_mound.invoke(L"push"_k, {list({v_x, (v_surf({v_x}) + (v_cell * V(1.2)))})});
            }
            v_mound.invoke(L"push"_k, {list({(v_W * V(1.02)), (v_H + V(4))}), list({((-v_W) * V(0.02)), (v_H + V(4))})});
            v_env.invoke(L"poly"_k, {v_mound, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"sub"_k], V(0.14)}), v_out, V(false)});
            V v_colsN = (V(std::ceil(((v_W / v_cell)).number())) + V(2));
            V v_depth = maximum({V(3), minimum({V(5), V(std::floor(((V(200) / v_colsN)).number()))})});
            for(V v_gx = (-V(1)); ([&](V t)->V{return bool(t) ? V(v_heap[L"length"_k] < V(200)) : t;})(V(v_gx < (v_colsN - V(1)))); (v_gx++)){
                verifyBudget();
                V v_x = ((v_gx + V(0.5)) * v_cell);
                V v_top = v_surf({v_x});
                for(V v_gy = V(0); ([&](V t)->V{return bool(t) ? V(v_heap[L"length"_k] < V(200)) : t;})(V(v_gy < v_depth)); (v_gy++)){
                    verifyBudget();
                    V v_y = (v_top + (((v_gy + V(0.5)) * v_cell) * V(0.82)));
                    if(V(v_y > (v_H + v_cell))){
                        break;
                    }
                    V v_j = v_heap[L"length"_k];
                    v_heap.invoke(L"push"_k, {record({{L"x"_k, (v_x + ((root[L"rs"_k]({v_s, v_gx, v_gy, V(3)}) * v_cell) * V(0.3)))}, {L"y"_k, (v_y + ((root[L"rs"_k]({v_s, v_gx, v_gy, V(4)}) * v_cell) * V(0.2)))}, {L"r"_k, (root[L"rs"_k]({v_s, v_gx, v_gy, V(5)}) * V(70))}, {L"ch"_k, v_pool[(root[L"h"_k]({v_s, v_gx, v_gy, V(6)}) % v_NP)]}, {L"c"_k, (V(root[L"r"_k]({v_s, v_gx, v_gy, V(7)}) < V(0.14)) ? V(1) : V(0))}, {L"a"_k, ((V(0.35) + (V(0.5) * root[L"r"_k]({v_s, v_gx, v_gy, V(8)}))) * (V(1) - (v_gy / (v_depth + V(1)))))}})});
                }
            }
            if(([&](V t)->V{return bool(t) ? v_heap[L"length"_k] : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                V v_it = record({{L"text"_k, v_heap.invoke(L"map"_k, {formula([&](Arguments args179) mutable -> V {
                    V v_q = args179[0];
                    return v_q[L"ch"_k];
                })}).invoke(L"join"_k, {L""_v})}, {L"font"_k, v_Pm[L"hf"_k]}, {L"size"_k, (v_cell * V(0.8))}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_sc[L"sub"_k]}, {L"ghost"_k, V(false)}, {L"alpha"_k, v_out}});
                (v_it.at(L"_lay"_k) = root[L"layoutText"_k]({v_it}));
                (v_it.at(L"charFn"_k) = formula([=](Arguments args180) mutable -> V {
                    V v_i = args180[0];
                    V v_g = args180[1];
                    V v_q = v_heap[v_i];
                    return (v_q ? record({{L"dx"_k, (v_q[L"x"_k] - v_g[L"x"_k])}, {L"dy"_k, (v_q[L"y"_k] - v_g[L"y"_k])}, {L"rot"_k, v_q[L"r"_k]}, {L"a"_k, v_q[L"a"_k]}, {L"color"_k, (v_q[L"c"_k] ? v_sc[L"accent"_k] : V(nullptr))}}) : record({{L"hide"_k, V(true)}}));
                }));
                v_env.invoke(L"draw"_k, {v_it});
            }
            V v_fd = V(0.34);
            V v_gap = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.3)) / v_n), V(0.03), V(0.09)});
            V v_bb = V(nullptr);
            V v_idx = V(0);
            V v_order = list({});
            for(V v_ri = (v_nR - V(1)); V(v_ri >= V(0)); (v_ri--)){
                verifyBudget();
                V v_chars = flatten({v_rowsT[v_ri]});
                V v_ord = v_chars.invoke(L"map"_k, {formula([&](Arguments args181) mutable -> V {
                    V v_c = args181[0];
                    V v_i = args181[1];
                    return v_i;
                })});
                if(V(v_Pm[L"order"_k] == L"random"_v)){
                    v_ord.invoke(L"sort"_k, {formula([&](Arguments args182) mutable -> V {
                        V v_a = args182[0];
                        V v_b = args182[1];
                        return (root[L"r"_k]({v_s, v_ri, v_a, V(21)}) - root[L"r"_k]({v_s, v_ri, v_b, V(21)}));
                    })});
                }
                v_ord.invoke(L"forEach"_k, {formula([&](Arguments args183) mutable -> V {
                    V v_i = args183[0];
                    return v_order.invoke(L"push"_k, {list({v_ri, v_i})});
                })});
            }
            V v_when = cache();
            v_order.invoke(L"forEach"_k, {formula([&](Arguments args184) mutable -> V {
                V item185 = args184[0];
                V v_ri = item185[0u];
                V v_i = item185[1u];
                V v_q = args184[1];
                return v_when.invoke(L"set"_k, {((v_ri * V(100)) + v_i), (V(0.08) + (v_q * v_gap))});
            })});
            v_rowsT.invoke(L"forEach"_k, {formula([&](Arguments args186) mutable -> V {
                V v_row = args186[0];
                V v_ri = args186[1];
                V v_layer = ((v_nR - V(1)) - v_ri);
                V v_chars = flatten({v_row});
                V v_ads = v_chars.invoke(L"map"_k, {formula([&](Arguments args187) mutable -> V {
                    V v_ch = args187[0];
                    return ((v_adv({v_Pm[L"font"_k], v_ch}) * v_size) * V(1.02));
                })});
                V v_tot = v_ads.invoke(L"reduce"_k, {formula([&](Arguments args188) mutable -> V {
                    V v_a = args188[0];
                    V v_b = args188[1];
                    return (v_a + v_b);
                }), V(0)});
                V v_x = (v_cx - (v_tot / V(2)));
                v_chars.invoke(L"forEach"_k, {formula([&](Arguments args189) mutable -> V {
                    V v_ch = args189[0];
                    V v_i = args189[1];
                    V v_gxp = (v_x + (v_ads[v_i] / V(2)));
                    (v_x += v_ads[v_i]);
                    if(V(v_ch == L" "_v)){
                        return V{};
                    }
                    V v_ys = v_surf({v_gxp});
                    V v_slope = V(std::atan2(((v_surf({(v_gxp + (v_size * V(0.5)))}) - v_surf({(v_gxp - (v_size * V(0.5)))}))).number(), (v_size).number()));
                    V v_tilt = (((v_slope / root[L"DEG"_k]) * V(0.7)) + (root[L"rs"_k]({v_s, v_ri, v_i, V(9)}) * V(6)));
                    V v_restY = (v_ys - (v_size * (V(0.47) + (v_layer * V(0.98)))));
                    V v_t1 = v_when.invoke(L"get"_k, {((v_ri * V(100)) + v_i)});
                    V v_f = ((v_lt - v_t1) / v_fd);
                    if(V(v_f < V(0))){
                        return V{};
                    }
                    V v_y;
                    V v_rot;
                    V v_sy = V(1);
                    if(V(v_f < V(1))){
                        V v_e = v_E[L"inQuad"_k]({v_f});
                        (v_y = root[L"lerp"_k]({(((-v_size) * V(1.2)) - ((root[L"r"_k]({v_s, v_ri, v_i, V(10)}) * v_H) * V(0.2))), v_restY, v_e}));
                        (v_rot = root[L"lerp"_k]({(root[L"rs"_k]({v_s, v_ri, v_i, V(11)}) * V(50)), v_tilt, v_e}));
                    }else{
                        V v_tau = ((v_f - V(1)) * v_fd);
                        (v_y = (v_restY - (((v_size * V(0.14)) * V(std::abs((V(std::sin(((v_tau * V(16))).number()))).number()))) * V(std::exp((((-v_tau) / V(0.09))).number())))));
                        (v_rot = v_tilt);
                        (v_sy = (V(1) - (V(0.16) * V(std::exp((((-v_tau) / V(0.05))).number())))));
                        if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(([&](V t)->V{return bool(t) ? V(v_tau < V(0.35)) : t;})(v_Pm[L"dust"_k]))){
                            for(V v_q = V(0); V(v_q < V(4)); (v_q++)){
                                verifyBudget();
                                V v_dir = (V(v_q < V(2)) ? (-V(1)) : V(1));
                                V v_sp = root[L"rr"_k]({V(0.6), V(1.2), v_s, v_ri, v_i, v_q});
                                v_env.invoke(L"circle"_k, {(v_gxp + (v_dir * ((v_size * V(0.35)) + (((v_tau * v_size) * V(1.6)) * v_sp)))), ((v_restY + (v_size * V(0.45))) - (((v_tau * v_size) * (V(0.9) - (v_tau * V(2.2)))) * v_sp)), ((v_size * V(0.035)) * (V(1) - (v_tau / V(0.35)))), v_sc[L"sub"_k], V(nullptr), V(0), ((V(1) - (v_tau / V(0.35))) * v_out), V(false)});
                            }
                        }
                    }
                    (v_idx++);
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_gxp}, {L"y"_k, (v_y + ((v_size * V(0.47)) * (V(1) - v_sy)))}, {L"sy"_k, v_sy}, {L"rot"_k, v_rot}, {L"color"_k, (V(root[L"r"_k]({v_s, v_ri, v_i, V(12)}) < V(0.12)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_t1})}})})}));
                    return {};
                })});
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"blocks"_v, record({
        {L"name"_k, L"積み木"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args190) mutable -> V {
            V v_n = args190[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2.5)}, {L"drop"_k, V(1.4)}, {L"pop"_k, V(1)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"stretch"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args191) mutable -> V {
            V v_rng = args191[0];
            V v_cut = args191[1];
            V v_st = args191[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"deco"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"tilt"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"hop"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"colOff"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}});
        })},
        {L"render"_k, formula([=](Arguments args192) mutable -> V {
            V v_env = args192[0];
            V item193 = v_env;
            V v_W = item193[L"W"_k];
            V v_H = item193[L"H"_k];
            V v_sc = item193[L"sc"_k];
            V v_ctx = item193[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_n = root[L"glyphCount"_k]({v_cut[L"text"_k]});
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_port = v_isPort({v_env});
            V v_rowsB = v_rowsOf({v_cut[L"text"_k], (v_port ? V(4) : (V(v_n <= V(6)) ? V(6) : minimum({V(8), V(std::ceil(((v_n / V(2))).number()))})))});
            V v_rows = v_rowsB[L"length"_k];
            V v_per = maximum(flatten({v_rowsB.invoke(L"map"_k, {formula([&](Arguments args194) mutable -> V {
                V v_r = args194[0];
                return v_r[L"length"_k];
            })})}).items());
            V v_dk = V(0.34);
            V v_gk = V(1.07);
            V v_deco = ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_n <= V(3));})(V(!v_port)) : t;})(v_Pm[L"deco"_k]);
            V v_extra = (v_deco ? V(2) : V(0));
            V v_k = minimum({((v_W * V(0.84)) / (((v_per * v_gk) + (v_extra * V(0.95))) + v_dk)), ((v_H * V(0.7)) / (((v_rows * V(1.02)) + v_dk) + V(0.2))), (v_u * V(0.26))});
            V v_dx = (((v_k * v_dk) * V(0.8)) * v_Pm[L"side"_k]);
            V v_dy = (((-v_k) * v_dk) * V(0.62));
            V v_floorY = (((v_H / V(2)) + ((v_rows * v_k) / V(2))) + (v_k * V(0.1)));
            V v_out = v_tout({v_env});
            V v_cols = v_objCols({v_sc});
            V v_lw = maximum({V(1), (v_k * V(0.012))});
            v_env.invoke(L"line"_k, {list({list({(v_W * V(0.08)), v_floorY}), list({(v_W * V(0.92)), v_floorY})}), v_sc[L"sub"_k], maximum({V(1), (v_u * V(0.002))}), ((V(0.6) * v_tin({v_env, V(0), V(0.4)})) * v_out), V(false)});
            V v_blk = list({});
            V v_gi = V(0);
            V v_byRow = v_rowsB.invoke(L"map"_k, {formula([&](Arguments ) mutable -> V {
                return list({});
            })});
            v_rowsB.invoke(L"forEach"_k, {formula([&](Arguments args196) mutable -> V {
                V v_row = args196[0];
                V v_r = args196[1];
                return v_row.invoke(L"forEach"_k, {formula([&](Arguments args197) mutable -> V {
                    V v_ch = args197[0];
                    V v_j = args197[1];
                    if(V(v_ch == L" "_v)){
                        return V{};
                    }
                    V v_x = (((v_W / V(2)) + (((v_j - ((v_row[L"length"_k] - V(1)) / V(2))) * v_k) * v_gk)) - (v_dx / V(2)));
                    V v_b0 = record({{L"ch"_k, v_ch}, {L"x"_k, v_x}, {L"y"_k, (v_floorY - ((((v_rows - v_r) - V(0.5)) * v_k) * V(1.02)))}, {L"r"_k, v_r}, {L"order"_k, ((((v_rows - V(1)) - v_r) * v_per) + v_j)}, {L"col"_k, v_cols[([&]()->V{V before60040=([&]()->V{V before60041=(v_gi++);return before60041 + v_Pm[L"colOff"_k];}());return before60040 % v_cols[L"length"_k];}())]}});
                    v_blk.invoke(L"push"_k, {v_b0});
                    v_byRow[v_r].invoke(L"push"_k, {v_b0});
                    return {};
                })});
            })});
            for(V v_r = V(0); V(v_r < (v_rows - V(1))); (v_r++)){
                verifyBudget();
                V sourceentry198 = v_byRow[v_r];
                for(V entry198 : sourceentry198.each()){
                    verifyBudget();
                    V v_b0 = entry198;
                    if(v_byRow[(v_r + V(1))].invoke(L"some"_k, {formula([&](Arguments args199) mutable -> V {
                        V v_q = args199[0];
                        return V(V(std::abs(((v_q[L"x"_k] - v_b0[L"x"_k])).number())) < (v_k * V(0.6)));
                    })})){
                        continue;
                    }
                    V v_f = record({{L"ch"_k, V(nullptr)}, {L"shape"_k, V(3)}, {L"x"_k, v_b0[L"x"_k]}, {L"y"_k, (v_floorY - ((((v_rows - v_r) - V(1.5)) * v_k) * V(1.02)))}, {L"r"_k, (v_r + V(1))}, {L"order"_k, ((((v_rows - V(2)) - v_r) * v_per) - V(1))}, {L"col"_k, root[L"mix"_k]({v_b0[L"col"_k], v_sc[L"bg"_k], V(0.35)})}});
                    v_blk.invoke(L"push"_k, {v_f});
                    v_byRow[(v_r + V(1))].invoke(L"push"_k, {v_f});
                }
            }
            if(v_deco){
                V v_cntB = minimum({v_per, v_n});
                V v_xl = ((((v_W / V(2)) - ((((v_cntB - V(1)) / V(2)) * v_k) * v_gk)) - (v_dx / V(2))) - (v_k * V(1.05)));
                V v_xr = ((((v_W / V(2)) + ((((v_cntB - V(1)) / V(2)) * v_k) * v_gk)) - (v_dx / V(2))) + (v_k * V(1.05)));
                v_blk.invoke(L"push"_k, {record({{L"ch"_k, V(nullptr)}, {L"shape"_k, V(0)}, {L"x"_k, v_xl}, {L"y"_k, (v_floorY - ((v_k * V(0.5)) * V(0.8)))}, {L"sz"_k, V(0.8)}, {L"order"_k, (-V(1))}, {L"col"_k, v_cols[((v_Pm[L"colOff"_k] + V(2)) % v_cols[L"length"_k])]}})});
                v_blk.invoke(L"push"_k, {record({{L"ch"_k, V(nullptr)}, {L"shape"_k, V(1)}, {L"x"_k, v_xr}, {L"y"_k, (v_floorY - ((v_k * V(0.5)) * V(0.8)))}, {L"sz"_k, V(0.8)}, {L"order"_k, (v_n + V(1))}, {L"col"_k, v_cols[((v_Pm[L"colOff"_k] + V(3)) % v_cols[L"length"_k])]}})});
                if(V(v_rows == V(1))){
                    v_blk.invoke(L"push"_k, {record({{L"ch"_k, V(nullptr)}, {L"shape"_k, V(2)}, {L"x"_k, (v_xr + ((root[L"rs"_k]({v_s, V(1)}) * v_k) * V(0.05)))}, {L"y"_k, ((v_floorY - (v_k * V(0.8))) - (v_k * V(0.3)))}, {L"sz"_k, V(0.6)}, {L"order"_k, (v_n + V(2))}, {L"col"_k, v_cols[((v_Pm[L"colOff"_k] + V(1)) % v_cols[L"length"_k])]}})});
                }
            }
            V v_gap = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.3)) / (v_n + V(2))), V(0.035), V(0.1)});
            V v_fd = V(0.3);
            V v_bb = V(nullptr);
            V v_hopI = (-V(1));
            V v_hopF = V(0);
            if(([&](V t)->V{return bool(t) ? V(v_lt > ((V(0.3) + ((v_n + V(2)) * v_gap)) + v_fd)) : t;})(v_Pm[L"hop"_k])){
                if(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k])){
                    (v_hopI = (root[L"h"_k]({v_s, v_env[L"beat"_k][L"index"_k], V(4)}) % v_n));
                    (v_hopF = (v_env[L"beat"_k][L"since"_k] / V(0.32)));
                }else{
                    V v_P0 = V(0.65);
                    V v_kk = V(std::floor(((v_env[L"ltb"_k] / v_P0)).number()));
                    (v_hopI = (root[L"h"_k]({v_s, v_kk, V(4)}) % v_n));
                    (v_hopF = ((v_env[L"ltb"_k] - (v_kk * v_P0)) / V(0.32)));
                }
            }
            V v_sorted = v_blk.invoke(L"slice"_k).invoke(L"sort"_k, {formula([&](Arguments args200) mutable -> V {
                V v_a = args200[0];
                V v_b = args200[1];
                return ([&](V t)->V{return bool(t) ? t : (V(v_Pm[L"side"_k] > V(0)) ? (v_a[L"x"_k] - v_b[L"x"_k]) : (v_b[L"x"_k] - v_a[L"x"_k]));})((v_b[L"y"_k] - v_a[L"y"_k]));
            })});
            V sourceentry201 = v_sorted;
            for(V entry201 : sourceentry201.each()){
                verifyBudget();
                V v_b = entry201;
                V v_kz = (v_k * ([&](V t)->V{return bool(t) ? t : V(1);})(v_b[L"sz"_k]));
                V v_t1 = (V(0.06) + ((v_b[L"order"_k] + V(1)) * v_gap));
                V v_f = ((v_lt - v_t1) / v_fd);
                if(V(v_f < V(0))){
                    continue;
                }
                V v_y = v_b[L"y"_k];
                V v_sq = V(1);
                if(V(v_f < V(1))){
                    (v_y = root[L"lerp"_k]({(((-v_kz) * V(2)) - ((v_H - v_b[L"y"_k]) * V(0.2))), v_b[L"y"_k], v_E[L"inQuad"_k]({v_f})}));
                }else{
                    V v_tau = ((v_f - V(1)) * v_fd);
                    (v_y = (v_b[L"y"_k] - (((v_kz * V(0.1)) * V(std::abs((V(std::sin(((v_tau * V(14))).number()))).number()))) * V(std::exp((((-v_tau) / V(0.1))).number())))));
                    (v_sq = (V(1) - (V(0.1) * V(std::exp((((-v_tau) / V(0.05))).number())))));
                }
                V v_bi = v_blk.invoke(L"indexOf"_k, {v_b});
                if(([&](V t)->V{return bool(t) ? V(v_hopF < V(1)) : t;})(V(v_bi == v_hopI))){
                    (v_y -= ((v_kz * V(0.16)) * V(std::sin(((V(3.141592653589793) * root[L"clamp"_k]({v_hopF}))).number()))));
                }
                (v_y += ((v_E[L"inQuad"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] * V(1.4)) - (((v_b[L"order"_k] + V(1)) / (v_n + V(3))) * V(0.4)))})}) * v_H) * V(0.7)));
                V v_rot = (([&](V t)->V{return bool(t) ? V(v_rows > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(v_b[L"r"_k] == V(0)) : t;})(v_Pm[L"tilt"_k])) ? (root[L"rs"_k]({v_s, v_bi, V(3)}) * V(3)) : V(0));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_b[L"x"_k], (v_y + (v_kz / V(2)))});
                v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
                v_ctx.invoke(L"scale"_k, {V(1), v_sq});
                v_ctx.invoke(L"translate"_k, {V(0), ((-v_kz) / V(2))});
                V v_hk = (v_kz / V(2));
                V v_ddx = (v_dx * ([&](V t)->V{return bool(t) ? t : V(1);})(v_b[L"sz"_k]));
                V v_ddy = (v_dy * ([&](V t)->V{return bool(t) ? t : V(1);})(v_b[L"sz"_k]));
                V v_top = v_shade({v_sc, v_b[L"col"_k], V(0.28)});
                V v_side = v_shade({v_sc, v_b[L"col"_k], (-V(0.3))});
                v_env.invoke(L"poly"_k, {list({list({(-v_hk), (-v_hk)}), list({v_hk, (-v_hk)}), list({(v_hk + v_ddx), ((-v_hk) + v_ddy)}), list({((-v_hk) + v_ddx), ((-v_hk) + v_ddy)})}).invoke(L"map"_k, {formula([&](Arguments args202) mutable -> V {
                    V v_p = args202[0];
                    return (V(v_Pm[L"side"_k] > V(0)) ? v_p : v_p);
                })}), v_top, v_out, V(false)});
                v_env.invoke(L"poly"_k, {(V(v_Pm[L"side"_k] > V(0)) ? list({list({v_hk, (-v_hk)}), list({(v_hk + v_ddx), ((-v_hk) + v_ddy)}), list({(v_hk + v_ddx), (v_hk + v_ddy)}), list({v_hk, v_hk})}) : list({list({(-v_hk), (-v_hk)}), list({((-v_hk) + v_ddx), ((-v_hk) + v_ddy)}), list({((-v_hk) + v_ddx), (v_hk + v_ddy)}), list({(-v_hk), v_hk})})), v_side, v_out, V(false)});
                v_env.invoke(L"rect"_k, {(-v_hk), (-v_hk), v_kz, v_kz, v_b[L"col"_k], v_out, v_gIn({v_env})});
                v_env.invoke(L"rrect"_k, {((-v_hk) + (v_kz * V(0.08))), ((-v_hk) + (v_kz * V(0.08))), (v_kz * V(0.84)), (v_kz * V(0.84)), (v_kz * V(0.06)), V(nullptr), v_out, V(false), root[L"mix"_k]({v_b[L"col"_k], v_onCol({v_sc, v_b[L"col"_k]}), V(0.35)}), (v_lw * V(1.5))});
                if(V(!(v_b[L"ch"_k]).present())){
                    V v_tcol = root[L"mix"_k]({v_b[L"col"_k], v_onCol({v_sc, v_b[L"col"_k]}), V(0.8)});
                    V v_q = (v_kz * V(0.26));
                    if(V(v_b[L"shape"_k] == V(3))){
                    }else{
                        if(V(v_b[L"shape"_k] == V(0))){
                            v_env.invoke(L"circle"_k, {V(0), V(0), v_q, v_tcol, V(nullptr), V(0), v_out, V(false)});
                        }else{
                            if(V(v_b[L"shape"_k] == V(1))){
                                v_env.invoke(L"poly"_k, {list({list({V(0), ((-v_q) * V(1.1))}), list({(v_q * V(1.05)), (v_q * V(0.8))}), list({((-v_q) * V(1.05)), (v_q * V(0.8))})}), v_tcol, v_out, V(false)});
                            }else{
                                v_env.invoke(L"poly"_k, {list({list({V(0), (-v_q)}), list({v_q, V(0)}), list({V(0), v_q}), list({(-v_q), V(0)})}), v_tcol, v_out, V(false)});
                            }
                        }
                    }
                }
                v_ctx.invoke(L"restore"_k);
                if(V((v_b[L"ch"_k]).present())){
                    V v_m = list({V(std::cos(((v_rot * root[L"DEG"_k])).number())), V(std::sin(((v_rot * root[L"DEG"_k])).number())), ((-V(std::sin(((v_rot * root[L"DEG"_k])).number()))) * v_sq), (V(std::cos(((v_rot * root[L"DEG"_k])).number())) * v_sq), v_b[L"x"_k], (v_y + (v_kz / V(2)))});
                    (v_bb = v_UB({v_bb, v_drawAff({v_env, record({{L"text"_k, v_b[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_kz * V(0.6))}, {L"x"_k, V(0)}, {L"y"_k, ((-v_kz) / V(2))}, {L"color"_k, v_onCol({v_sc, v_b[L"col"_k]})}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_t1})}}), v_m})}));
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"balloons"_v, record({
        {L"name"_k, L"文字風船"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, V(false)},
        {L"ae"_k, L"scatter"_v},
        {L"fits"_k, formula([=](Arguments args203) mutable -> V {
            V v_n = args203[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.8)}, {L"pop"_k, V(1.5)}, {L"drop"_k, V(0.6)}, {L"blur"_k, V(0.8)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"assemble"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args204) mutable -> V {
            V v_rng = args204[0];
            V v_cut = args204[1];
            V v_st = args204[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"tie"_k, v_rng.invoke(L"pick"_k, {list({L"bunch"_v, L"bunch"_v, L"free"_v})})}, {L"arc"_k, v_rng.invoke(L"range"_k, {V(0.02), V(0.06)})}, {L"colOff"_k, v_rng.invoke(L"int"_k, {V(0), V(4)})}, {L"mono"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"render"_k, formula([=](Arguments args205) mutable -> V {
            V v_env = args205[0];
            V item206 = v_env;
            V v_W = item206[L"W"_k];
            V v_H = item206[L"H"_k];
            V v_sc = item206[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_t0});
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_rowsT = (V(v_n > (v_port ? V(4) : V(7))) ? v_chunksK({v_t0, (v_port ? V(std::ceil(((v_n / V(4))).number())) : V(2))}) : list({v_t0}));
            V v_nR = v_rowsT[L"length"_k];
            V v_out = v_tout({v_env});
            V v_mot = ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]);
            V v_size = minimum({(v_u * V(0.26)), ((v_H * V(0.56)) / ((v_nR * V(1.25)) + V(0.3)))});
            V sourceentry207 = v_rowsT;
            for(V entry207 : sourceentry207.each()){
                verifyBudget();
                V v_r = entry207;
                V v_a = V(0);
                V sourceentry208 = v_r;
                for(V entry208 : sourceentry208.each()){
                    verifyBudget();
                    V v_ch = entry208;
                    (v_a += (v_adv({v_Pm[L"font"_k], v_ch}) * V(1.2)));
                }
                (v_size = minimum({v_size, ((v_W * V(0.84)) / maximum({V(1), v_a}))}));
            }
            V v_cols = v_objCols({v_sc});
            V v_gx = (v_W / V(2));
            V v_gy = (v_H * V(0.93));
            V v_fly = ((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * v_H) * V(0.9));
            V v_glyphs = list({});
            v_rowsT.invoke(L"forEach"_k, {formula([&](Arguments args209) mutable -> V {
                V v_row = args209[0];
                V v_ri = args209[1];
                V v_chars = flatten({v_row});
                V v_ads = v_chars.invoke(L"map"_k, {formula([&](Arguments args210) mutable -> V {
                    V v_ch = args210[0];
                    return ((v_adv({v_Pm[L"font"_k], v_ch}) * v_size) * V(1.2));
                })});
                V v_tot = v_ads.invoke(L"reduce"_k, {formula([&](Arguments args211) mutable -> V {
                    V v_a = args211[0];
                    V v_b = args211[1];
                    return (v_a + v_b);
                }), V(0)});
                V v_x = ((v_W / V(2)) - (v_tot / V(2)));
                V v_yRow = ((v_H * (V(v_nR > V(1)) ? V(0.4) : V(0.4))) + (((v_ri - ((v_nR - V(1)) / V(2))) * v_size) * V(1.3)));
                v_chars.invoke(L"forEach"_k, {formula([&](Arguments args212) mutable -> V {
                    V v_ch = args212[0];
                    V v_i = args212[1];
                    V v_cxp = (v_x + (v_ads[v_i] / V(2)));
                    (v_x += v_ads[v_i]);
                    if(V(v_ch == L" "_v)){
                        return V{};
                    }
                    V v_q = v_glyphs[L"length"_k];
                    V v_ph = (root[L"r"_k]({v_s, v_q, V(1)}) * root[L"TAU"_k]);
                    V v_u0 = (V(v_tot > V(0)) ? ((v_cxp - (v_W / V(2))) / (v_tot / V(2))) : V(0));
                    V v_t1 = (V(0.05) + (v_q * root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.3)) / v_n), V(0.03), V(0.08)})));
                    V v_e = root[L"clamp"_k]({((v_lt - v_t1) / V(0.45))});
                    V v_bob = (((V(std::sin((((v_env[L"ltb"_k] * V(1.4)) + v_ph)).number())) * v_size) * V(0.05)) * (V(0.4) + v_mot));
                    V v_y = ((((v_yRow - ((v_Pm[L"arc"_k] * v_H) * (V(1) - (v_u0 * v_u0)))) + v_bob) + (((V(1) - v_E[L"outCubic"_k]({v_e})) * v_H) * V(0.35))) - (v_fly * (V(0.8) + (V(0.4) * root[L"r"_k]({v_s, v_q, V(2)})))));
                    v_glyphs.invoke(L"push"_k, {record({{L"ch"_k, v_ch}, {L"x"_k, (v_cxp + ((V(std::sin((((v_env[L"ltb"_k] * V(0.9)) + v_ph)).number())) * v_size) * V(0.03)))}, {L"y"_k, v_y}, {L"rot"_k, (((V(std::sin((((v_env[L"ltb"_k] * V(0.8)) + (v_ph * V(1.3)))).number())) * V(5)) * (V(0.4) + v_mot)) + (root[L"rs"_k]({v_s, v_q, V(3)}) * V(4)))}, {L"e"_k, v_e}, {L"t1"_k, v_t1}, {L"col"_k, (v_Pm[L"mono"_k] ? v_cols[(v_Pm[L"colOff"_k] % v_cols[L"length"_k])] : v_cols[((v_q + v_Pm[L"colOff"_k]) % v_cols[L"length"_k])])}, {L"q"_k, v_q}})});
                    return {};
                })});
                return {};
            })});
            V v_lw = maximum({V(1), (v_u * V(0.0016))});
            V sourceentry213 = v_glyphs;
            for(V entry213 : sourceentry213.each()){
                verifyBudget();
                V v_g = entry213;
                if(V(v_g[L"e"_k] <= V(0))){
                    continue;
                }
                V v_bx = (v_g[L"x"_k] - ((V(std::sin(((v_g[L"rot"_k] * root[L"DEG"_k])).number())) * v_size) * V(0.58)));
                V v_by = (v_g[L"y"_k] + ((V(std::cos(((v_g[L"rot"_k] * root[L"DEG"_k])).number())) * v_size) * V(0.58)));
                V v_pts = list({});
                V v_ex = (V(v_Pm[L"tie"_k] == L"bunch"_v) ? (v_gx + ((v_g[L"x"_k] - v_gx) * V(0.06))) : (v_bx + ((V(std::sin((((v_env[L"ltb"_k] * V(1.1)) + v_g[L"q"_k])).number())) * v_size) * V(0.2))));
                V v_ey = (V(v_Pm[L"tie"_k] == L"bunch"_v) ? (v_gy - v_fly) : minimum({(v_H * V(1.05)), (v_by + (v_H * V(0.3)))}));
                for(V v_k = V(0); V(v_k <= V(10)); (v_k++)){
                    verifyBudget();
                    V v_f = (v_k / V(10));
                    V v_wig = (((((V(std::sin(((((v_f * V(7)) + (v_env[L"ltb"_k] * V(2))) + v_g[L"q"_k])).number())) * v_size) * V(0.05)) * v_f) * (V(1) - v_f)) * V(4));
                    v_pts.invoke(L"push"_k, {list({(root[L"lerp"_k]({v_bx, v_ex, v_f}) + v_wig), (root[L"lerp"_k]({v_by, v_ey, v_f}) + ((V(std::sin(((v_f * V(3.141592653589793))).number())) * v_size) * V(0.25)))})});
                }
                v_env.invoke(L"line"_k, {v_pts, v_sc[L"sub"_k], v_lw, ((V(0.85) * v_out) * v_g[L"e"_k]), V(false)});
                v_env.invoke(L"poly"_k, {list({list({(v_bx - (v_size * V(0.05))), (v_by + (v_size * V(0.07)))}), list({(v_bx + (v_size * V(0.05))), (v_by + (v_size * V(0.07)))}), list({v_bx, (v_by - (v_size * V(0.02)))})}), v_shade({v_sc, v_g[L"col"_k], (-V(0.35))}), (v_out * v_g[L"e"_k]), V(false)});
            }
            if(V(v_Pm[L"tie"_k] == L"bunch"_v)){
                v_env.invoke(L"circle"_k, {v_gx, (v_gy - v_fly), (v_size * V(0.05)), v_sc[L"sub"_k], V(nullptr), V(0), (v_out * v_tin({v_env, V(0.2), V(0.3)})), V(false)});
            }
            V v_bb = V(nullptr);
            V sourceentry214 = v_glyphs;
            for(V entry214 : sourceentry214.each()){
                verifyBudget();
                V v_g = entry214;
                if(V(v_g[L"e"_k] <= V(0))){
                    continue;
                }
                V v_q = v_E[L"outBack"_k]({v_g[L"e"_k], V(2.2)});
                V v_sz = (v_size * (V(0.3) + (V(0.7) * v_q)));
                V v_dark = v_shade({v_sc, v_g[L"col"_k], (-V(0.38))});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_g[L"y"_k]}, {L"rot"_k, v_g[L"rot"_k]}, {L"color"_k, v_dark}, {L"stroke"_k, (v_sz * V(0.13))}, {L"strokeColor"_k, v_dark}, {L"strokeUnder"_k, V(true)}, {L"alpha"_k, v_out}, {L"ghost"_k, V(false)}})});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_g[L"y"_k]}, {L"rot"_k, v_g[L"rot"_k]}, {L"color"_k, v_g[L"col"_k]}, {L"stroke"_k, (v_sz * V(0.065))}, {L"strokeColor"_k, v_g[L"col"_k]}, {L"strokeUnder"_k, V(true)}, {L"plain"_k, V(true)}, {L"mi"_k, v_miAt({v_env, v_g[L"t1"_k]})}})})}));
                v_env.invoke(L"draw"_k, {record({
                    {L"text"_k, v_g[L"ch"_k]},
                    {L"font"_k, v_Pm[L"font"_k]},
                    {L"size"_k, v_sz},
                    {L"x"_k, (v_g[L"x"_k] - (v_sz * V(0.02)))},
                    {L"y"_k, (v_g[L"y"_k] - (v_sz * V(0.03)))},
                    {L"rot"_k, v_g[L"rot"_k]},
                    {L"color"_k, v_lightOf({v_sc})},
                    {L"alpha"_k, ((V(0.3) * v_out) * minimum({V(1), (v_g[L"e"_k] * V(2))}))},
                    {L"ghost"_k, V(false)},
                    {L"charFn"_k, formula([=](Arguments ) mutable -> V {
                        return record({{L"clipY"_k, list({(-V(0.75)), (-V(0.22))})}, {L"s"_k, V(0.93)}});
                    })}
                })});
                v_env.invoke(L"circle"_k, {(v_g[L"x"_k] - (v_sz * V(0.22))), (v_g[L"y"_k] - (v_sz * V(0.26))), (v_sz * V(0.045)), v_lightOf({v_sc}), V(nullptr), V(0), ((V(0.7) * v_out) * v_g[L"e"_k]), V(false)});
            }
            return v_bb;
        })}
    })});
    V v_DECOY = L"ABCDEFGHKMNPRSTXYZ0123456789★♥♪?!"_v;
    v_reg({L"magnets"_v, record({
        {L"name"_k, L"マグネット"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"treat"_k, V(false)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"scatter"_v},
        {L"fits"_k, formula([=](Arguments args216) mutable -> V {
            V v_n = args216[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2.5)}, {L"pop"_k, V(1.3)}, {L"drop"_k, V(0.8)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"stretch"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args217) mutable -> V {
            V v_rng = args217[0];
            V v_cut = args217[1];
            V v_st = args217[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"df"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"decoys"_k, v_rng.invoke(L"int"_k, {V(6), V(11)})}, {L"handle"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"colOff"_k, v_rng.invoke(L"int"_k, {V(0), V(4)})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {V(6), V(12)})}});
        })},
        {L"render"_k, formula([=](Arguments args218) mutable -> V {
            V v_env = args218[0];
            V item219 = v_env;
            V v_W = item219[L"W"_k];
            V v_H = item219[L"H"_k];
            V v_sc = item219[L"sc"_k];
            V v_ctx = item219[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_chs = v_slotsOf({v_cut[L"text"_k]});
            V v_n = v_chs.invoke(L"filter"_k, {formula([&](Arguments args220) mutable -> V {
                V v_c = args220[0];
                return V(v_c != L" "_v);
            })})[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_out = v_tout({v_env});
            V v_ba = (v_tin({v_env, V(0), V(0.45), v_E[L"outCubic"_k]}) * v_out);
            V v_mx = (v_W * V(0.04));
            V v_my = (v_H * V(0.05));
            V v_bw = (v_W - (v_mx * V(2)));
            V v_bh = (v_H - (v_my * V(2)));
            V v_rr = (v_u * V(0.03));
            V v_board = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.5)) ? V(0.07) : V(0.06))});
            v_env.invoke(L"rrect"_k, {v_mx, (v_my + (((V(1) - v_ba) * v_H) * V(0.04))), v_bw, v_bh, v_rr, v_board, v_ba, V(false), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.16)}), maximum({V(1), (v_u * V(0.002))})});
            if(([&](V t)->V{return bool(t) ? V(v_ba > V(0)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {v_mx, v_my, (v_mx + v_bw), (v_my + v_bh)});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_lightOf({v_sc}), V(0.06)})});
                v_g.invoke(L"addColorStop"_k, {V(0.45), root[L"rgba"_k]({v_lightOf({v_sc}), V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_lightOf({v_sc}), V(0.04)})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_lightOf({v_sc}), V(0)})});
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = v_ba);
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_rrPath({v_ctx, v_mx, (v_my + (((V(1) - v_ba) * v_H) * V(0.04))), v_bw, v_bh, v_rr});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
            }
            V v_hx = (V(v_Pm[L"handle"_k] > V(0)) ? ((v_mx + v_bw) - (v_u * V(0.05))) : (v_mx + (v_u * V(0.035))));
            V v_hh = (v_bh * V(0.34));
            v_env.invoke(L"rrect"_k, {v_hx, ((v_H / V(2)) - (v_hh / V(2))), (v_u * V(0.016)), v_hh, (v_u * V(0.008)), root[L"mix"_k]({v_board, v_sc[L"fg"_k], V(0.2)}), v_ba, V(false)});
            V v_per = (v_port ? V(4) : V(8));
            V v_rowsT = (V(v_n > v_per) ? v_chunksK({v_flat({v_cut[L"text"_k]}), V(std::ceil(((v_n / v_per)).number()))}) : list({v_flat({v_cut[L"text"_k]})}));
            V v_nR = v_rowsT[L"length"_k];
            V v_base = minimum({(v_u * V(0.22)), ((v_H * V(0.56)) / (v_nR * V(1.12)))});
            V sourceentry221 = v_rowsT;
            for(V entry221 : sourceentry221.each()){
                verifyBudget();
                V v_r = entry221;
                V v_a = V(0);
                V sourceentry222 = v_r;
                for(V entry222 : sourceentry222.each()){
                    verifyBudget();
                    V v_ch = entry222;
                    (v_a += ((v_adv({v_Pm[L"font"_k], v_ch}) * (root[L"isKanji"_k]({v_ch}) ? V(1) : V(0.86))) * V(1.1)));
                }
                (v_base = minimum({v_base, ((v_bw * V(0.8)) / maximum({V(1), v_a}))}));
            }
            V v_cols = v_objCols({v_sc});
            V v_items = list({});
            v_rowsT.invoke(L"forEach"_k, {formula([&](Arguments args223) mutable -> V {
                V v_row = args223[0];
                V v_ri = args223[1];
                V v_chars = flatten({v_row});
                V v_ks = v_chars.invoke(L"map"_k, {formula([&](Arguments args224) mutable -> V {
                    V v_ch = args224[0];
                    return (root[L"isKanji"_k]({v_ch}) ? V(1) : (root[L"isPunct"_k]({v_ch}) ? V(0.6) : (root[L"isSmallKana"_k]({v_ch}) ? V(0.7) : V(0.86))));
                })});
                V v_ads = v_chars.invoke(L"map"_k, {formula([&](Arguments args225) mutable -> V {
                    V v_ch = args225[0];
                    V v_i = args225[1];
                    return (((v_adv({v_Pm[L"font"_k], v_ch}) * v_base) * v_ks[v_i]) * V(1.1));
                })});
                V v_tot = v_ads.invoke(L"reduce"_k, {formula([&](Arguments args226) mutable -> V {
                    V v_a = args226[0];
                    V v_b = args226[1];
                    return (v_a + v_b);
                }), V(0)});
                V v_x = ((v_W / V(2)) - (v_tot / V(2)));
                V v_y = ((v_H / V(2)) + (((v_ri - ((v_nR - V(1)) / V(2))) * v_base) * V(1.14)));
                v_chars.invoke(L"forEach"_k, {formula([&](Arguments args227) mutable -> V {
                    V v_ch = args227[0];
                    V v_i = args227[1];
                    V v_cx = (v_x + (v_ads[v_i] / V(2)));
                    (v_x += v_ads[v_i]);
                    if(V(v_ch == L" "_v)){
                        return V{};
                    }
                    V v_q = v_items[L"length"_k];
                    v_items.invoke(L"push"_k, {record({{L"ch"_k, v_ch}, {L"x"_k, (v_cx + ((root[L"rs"_k]({v_s, v_q, V(1)}) * v_base) * V(0.04)))}, {L"y"_k, ((v_y + ((root[L"rs"_k]({v_s, v_q, V(2)}) * v_base) * V(0.08))) + ((v_base * v_ks[v_i]) * V(0)))}, {L"size"_k, (v_base * v_ks[v_i])}, {L"rot"_k, (root[L"rs"_k]({v_s, v_q, V(3)}) * v_Pm[L"tilt"_k])}, {L"col"_k, v_cols[(((v_q * V(7)) + v_Pm[L"colOff"_k]) % v_cols[L"length"_k])]}, {L"q"_k, v_q}})});
                    return {};
                })});
                return {};
            })});
            V v_bandY0 = ((v_H / V(2)) - ((v_nR * v_base) * V(0.62)));
            V v_bandY1 = ((v_H / V(2)) + ((v_nR * v_base) * V(0.62)));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                for(V v_d = V(0); V(v_d < v_Pm[L"decoys"_k]); (v_d++)){
                    verifyBudget();
                    V v_ta = (V(0.05) + (v_d * V(0.04)));
                    V v_e = root[L"clamp"_k]({((v_lt - v_ta) / V(0.2))});
                    if(V(v_e <= V(0))){
                        continue;
                    }
                    V v_top = V((v_d % V(2)) == V(0));
                    V v_half = V(std::ceil(((v_Pm[L"decoys"_k] / V(2))).number()));
                    V v_slot = V(std::floor(((v_d / V(2))).number()));
                    V v_sz = minimum({(v_base * root[L"rr"_k]({V(0.36), V(0.58), v_s, v_d, V(14)})), (v_u * V(0.09))});
                    V v_y = (v_top ? root[L"lerp"_k]({((v_my + (v_bh * V(0.08))) + (v_sz * V(0.6))), maximum({((v_my + (v_bh * V(0.1))) + (v_sz * V(0.6))), (v_bandY0 - (v_sz * V(0.8)))}), root[L"r"_k]({v_s, v_d, V(11)})}) : root[L"lerp"_k]({minimum({((v_my + (v_bh * V(0.9))) - (v_sz * V(0.6))), (v_bandY1 + (v_sz * V(0.8)))}), ((v_my + (v_bh * V(0.92))) - (v_sz * V(0.6))), root[L"r"_k]({v_s, v_d, V(11)})}));
                    V v_x = (v_mx + (v_bw * (V(0.1) + ((V(0.8) * ((v_slot + V(0.2)) + (V(0.6) * root[L"r"_k]({v_s, v_d, V(12)})))) / v_half))));
                    V v_ch = v_DECOY[(root[L"h"_k]({v_s, v_d, V(13)}) % v_DECOY[L"length"_k])];
                    V v_rot = (root[L"rs"_k]({v_s, v_d, V(15)}) * V(25));
                    V v_col = v_cols[(((v_d + V(2)) + v_Pm[L"colOff"_k]) % v_cols[L"length"_k])];
                    V v_k = (V(1) + (V(0.25) * (V(1) - v_E[L"outCubic"_k]({v_e}))));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"df"_k]}, {L"size"_k, (v_sz * v_k)}, {L"x"_k, (v_x + (v_sz * V(0.05)))}, {L"y"_k, (v_y + (v_sz * V(0.07)))}, {L"rot"_k, v_rot}, {L"color"_k, v_darkOf({v_sc})}, {L"stroke"_k, (v_sz * V(0.08))}, {L"strokeColor"_k, v_darkOf({v_sc})}, {L"strokeUnder"_k, V(true)}, {L"alpha"_k, ((V(0.28) * v_out) * v_e)}, {L"ghost"_k, V(false)}})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"df"_k]}, {L"size"_k, (v_sz * v_k)}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"color"_k, v_col}, {L"stroke"_k, (v_sz * V(0.08))}, {L"strokeColor"_k, v_col}, {L"strokeUnder"_k, V(true)}, {L"alpha"_k, ((V(0.85) * v_out) * v_e)}, {L"ghost"_k, V(false)}})});
                }
            }
            V v_bb = V(nullptr);
            V v_gap = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.32)) / v_n), V(0.04), V(0.1)});
            V sourceentry228 = v_items;
            for(V entry228 : sourceentry228.each()){
                verifyBudget();
                V v_m = entry228;
                V v_t1 = (V(0.18) + (v_m[L"q"_k] * v_gap));
                V v_f = ((v_lt - v_t1) / V(0.16));
                if(V(v_f < V(0))){
                    continue;
                }
                V v_snap = (V(v_f < V(1)) ? (V(1.28) - (V(0.28) * v_E[L"inQuad"_k]({v_f}))) : (V(1) - ((V(0.05) * V(std::exp(((((-(v_f - V(1))) * V(0.16)) / V(0.05))).number()))) * V(std::cos((((v_f - V(1)) * V(3))).number())))));
                V v_lift = (V(v_f < V(1)) ? (V(1) - v_f) : V(0));
                V v_sz = (v_m[L"size"_k] * v_snap);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_m[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz}, {L"x"_k, (v_m[L"x"_k] + (v_m[L"size"_k] * (V(0.04) + (v_lift * V(0.12)))))}, {L"y"_k, (v_m[L"y"_k] + (v_m[L"size"_k] * (V(0.06) + (v_lift * V(0.18)))))}, {L"rot"_k, v_m[L"rot"_k]}, {L"color"_k, v_darkOf({v_sc})}, {L"stroke"_k, (v_sz * V(0.08))}, {L"strokeColor"_k, v_darkOf({v_sc})}, {L"strokeUnder"_k, V(true)}, {L"alpha"_k, ((V(0.3) - (v_lift * V(0.15))) * v_out)}, {L"ghost"_k, V(false)}})});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_m[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz}, {L"x"_k, v_m[L"x"_k]}, {L"y"_k, v_m[L"y"_k]}, {L"rot"_k, v_m[L"rot"_k]}, {L"color"_k, v_m[L"col"_k]}, {L"stroke"_k, (v_sz * V(0.08))}, {L"strokeColor"_k, v_m[L"col"_k]}, {L"strokeUnder"_k, V(true)}, {L"plain"_k, V(true)}, {L"mi"_k, v_miAt({v_env, v_t1})}})})}));
            }
            return v_bb;
        })}
    })});
    V v_LPTS = record({{L"A"_k, V(1)}, {L"B"_k, V(3)}, {L"C"_k, V(3)}, {L"D"_k, V(2)}, {L"E"_k, V(1)}, {L"F"_k, V(4)}, {L"G"_k, V(2)}, {L"H"_k, V(4)}, {L"I"_k, V(1)}, {L"J"_k, V(8)}, {L"K"_k, V(5)}, {L"L"_k, V(1)}, {L"M"_k, V(3)}, {L"N"_k, V(1)}, {L"O"_k, V(1)}, {L"P"_k, V(3)}, {L"Q"_k, V(10)}, {L"R"_k, V(1)}, {L"S"_k, V(1)}, {L"T"_k, V(1)}, {L"U"_k, V(1)}, {L"V"_k, V(4)}, {L"W"_k, V(4)}, {L"X"_k, V(8)}, {L"Y"_k, V(4)}, {L"Z"_k, V(10)}});
    V v_tilePts = formula([=](Arguments args229) mutable -> V {
        V v_ch = args229[0];
        V v_up = v_ch.invoke(L"toUpperCase"_k);
        if(v_LPTS[v_up]){
            return v_LPTS[v_up];
        }
        if(root[L"isKanji"_k]({v_ch})){
            return (V(3) + (root[L"sid"_k]({v_ch}) % V(8)));
        }
        if(root[L"isSmallKana"_k]({v_ch})){
            return V(5);
        }
        if(root[L"isPunct"_k]({v_ch})){
            return V(0);
        }
        if(root[L"isKata"_k]({v_ch})){
            return (V(2) + (root[L"sid"_k]({v_ch}) % V(2)));
        }
        return (V(1) + (root[L"sid"_k]({v_ch}) % V(3)));
    });
    v_reg({L"tiles"_v, record({
        {L"name"_k, L"文字タイル"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.7)},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args230) mutable -> V {
            V v_n = args230[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"pop"_k, V(0.8)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"stretch"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args231) mutable -> V {
            V v_rng = args231[0];
            V v_cut = args231[1];
            V v_st = args231[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"from"_k, v_rng.invoke(L"pick"_k, {list({L"right"_v, L"right"_v, L"drop"_v})})}, {L"rack"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"sub"_v})})}, {L"score"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args232) mutable -> V {
            V v_env = args232[0];
            V item233 = v_env;
            V v_W = item233[L"W"_k];
            V v_H = item233[L"H"_k];
            V v_sc = item233[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_n = root[L"glyphCount"_k]({v_cut[L"text"_k]});
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_port = v_isPort({v_env});
            V v_rowsT = v_rowsOf({v_cut[L"text"_k], (v_port ? V(5) : V(9))});
            V v_rows = v_rowsT[L"length"_k];
            V v_per = maximum(flatten({v_rowsT.invoke(L"map"_k, {formula([&](Arguments args234) mutable -> V {
                V v_r = args234[0];
                return v_r[L"length"_k];
            })})}).items());
            V v_k = minimum({((v_W * V(0.84)) / ((v_per * V(1.08)) + V(0.6))), ((v_H * V(0.62)) / (v_rows * V(1.75))), (v_u * V(0.2))});
            V v_out = v_tout({v_env});
            V v_tileC = root[L"mix"_k]({v_lightOf({v_sc}), v_sc[L"accent"_k], V(0.1)});
            V v_tileT = v_darkOf({v_sc});
            V v_edge = root[L"mix"_k]({v_tileC, v_darkOf({v_sc}), V(0.3)});
            V v_hi = root[L"mix"_k]({v_tileC, L"#FFFFFF"_v, V(0.35)});
            V v_rackC = v_plateCol({v_sc, (V(v_Pm[L"rack"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : (V(v_Pm[L"rack"_k] == L"sub"_v) ? list({v_sc[L"sub"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]})))});
            V v_gap = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.36)) / v_n), V(0.05), V(0.12)});
            V v_fd = V(0.28);
            V v_bb = V(nullptr);
            V v_score = V(0);
            V v_total = V(0);
            V v_ra = (v_tin({v_env, V(0), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            V v_gi = V(0);
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                V v_row = v_rowsT[v_r];
                V v_cnt = v_row[L"length"_k];
                V v_rowY = ((v_H / V(2)) + (((v_r - ((v_rows - V(1)) / V(2))) * v_k) * V(1.75)));
                V v_rw = (((v_cnt * v_k) * V(1.08)) + (v_k * V(0.5)));
                V v_ry = (v_rowY + (v_k * V(0.42)));
                V v_rw2 = (v_rw * (V(0.3) + (V(0.7) * v_ra)));
                v_env.invoke(L"poly"_k, {list({list({(((v_W / V(2)) - (v_rw2 / V(2))) + (v_k * V(0.06))), (v_ry + (v_k * V(0.34)))}), list({(((v_W / V(2)) + (v_rw2 / V(2))) + (v_k * V(0.06))), (v_ry + (v_k * V(0.34)))}), list({(((v_W / V(2)) + (v_rw2 / V(2))) + (v_k * V(0.2))), (v_ry + (v_k * V(0.42)))}), list({(((v_W / V(2)) - (v_rw2 / V(2))) + (v_k * V(0.2))), (v_ry + (v_k * V(0.42)))})}), v_darkOf({v_sc}), (V(0.25) * v_ra), V(false)});
                v_env.invoke(L"rect"_k, {((v_W / V(2)) - (v_rw2 / V(2))), (v_ry - (v_k * V(0.12))), v_rw2, (v_k * V(0.14)), v_shade({v_sc, v_rackC, (-V(0.3))}), v_ra, V(false)});
                for(V v_j = V(0); V(v_j < v_cnt); (v_j++)){
                    verifyBudget();
                    V v_ch = v_row[v_j];
                    if(V(v_ch == L" "_v)){
                        continue;
                    }
                    V v_i = (v_gi++);
                    V v_pts = v_tilePts({v_ch});
                    (v_total += v_pts);
                    V v_x = ((v_W / V(2)) + (((v_j - ((v_cnt - V(1)) / V(2))) * v_k) * V(1.08)));
                    V v_y = v_rowY;
                    V v_t1 = (V(0.12) + (v_i * v_gap));
                    V v_f = root[L"clamp"_k]({((v_lt - v_t1) / v_fd)});
                    if(V(v_f <= V(0))){
                        continue;
                    }
                    if(V(v_f >= V(1))){
                        (v_score += v_pts);
                    }
                    V v_e = v_E[L"outCubic"_k]({v_f});
                    V v_tx = v_x;
                    V v_ty = v_y;
                    V v_rot = V(0);
                    if(V(v_Pm[L"from"_k] == L"drop"_v)){
                        (v_ty = root[L"lerp"_k]({(v_y - (v_H * V(0.5))), v_y, v_E[L"inQuad"_k]({v_f})}));
                        (v_rot = (((V(1) - v_f) * root[L"rs"_k]({v_s, v_i, V(2)})) * V(30)));
                        if(V(v_f >= V(1))){
                            (v_ty -= (((v_k * V(0.06)) * V(std::abs((V(std::sin(((((v_lt - v_t1) - v_fd) * V(18))).number()))).number()))) * V(std::exp((((-((v_lt - v_t1) - v_fd)) / V(0.08))).number()))));
                        }
                    }else{
                        (v_tx = root[L"lerp"_k]({(v_W + v_k), v_x, v_e}));
                        (v_rot = (((V(1) - v_e) * V(10)) + (V(v_f < V(1)) ? V(0) : V(0))));
                        (v_ty = (v_y - ((V(std::sin(((V(3.141592653589793) * v_f)).number())) * v_k) * V(0.15))));
                    }
                    V v_po = v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] * V(1.4)) - ((v_j / maximum({V(1), v_cnt})) * V(0.4)))})});
                    (v_tx -= (v_po * ((v_x + (v_k * V(2))) - (-v_k))));
                    V v_lean = ((-v_k) * V(0.05));
                    V v_ctx = v_env[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_tx, v_ty});
                    v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
                    v_env.invoke(L"rrect"_k, {(((-v_k) / V(2)) + (v_k * V(0.03))), ((((-v_k) / V(2)) + (v_k * V(0.06))) + v_lean), v_k, v_k, (v_k * V(0.1)), v_edge, v_out, V(false)});
                    v_env.invoke(L"rrect"_k, {((-v_k) / V(2)), (((-v_k) / V(2)) + v_lean), v_k, v_k, (v_k * V(0.1)), v_tileC, v_out, v_gIn({v_env})});
                    v_env.invoke(L"line"_k, {list({list({(((-v_k) / V(2)) + (v_k * V(0.12))), ((((-v_k) / V(2)) + (v_k * V(0.05))) + v_lean)}), list({((v_k / V(2)) - (v_k * V(0.12))), ((((-v_k) / V(2)) + (v_k * V(0.05))) + v_lean)})}), v_hi, maximum({V(1), (v_k * V(0.025))}), (V(0.7) * v_out), V(false)});
                    if(V(v_pts > V(0))){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_pts)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_k * V(0.17))}, {L"x"_k, (v_k * V(0.35))}, {L"y"_k, ((v_k * V(0.33)) + v_lean)}, {L"color"_k, v_tileT}, {L"alpha"_k, (V(0.85) * v_out)}, {L"ghost"_k, V(false)}})});
                    }
                    v_ctx.invoke(L"restore"_k);
                    V v_m = list({V(std::cos(((v_rot * root[L"DEG"_k])).number())), V(std::sin(((v_rot * root[L"DEG"_k])).number())), (-V(std::sin(((v_rot * root[L"DEG"_k])).number()))), V(std::cos(((v_rot * root[L"DEG"_k])).number())), v_tx, (v_ty + v_lean)});
                    (v_bb = v_UB({v_bb, v_drawAff({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_k * V(0.6))}, {L"x"_k, ((-v_k) * V(0.06))}, {L"y"_k, ((-v_k) * V(0.05))}, {L"color"_k, v_tileT}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_t1})}}), v_m})}));
                }
                v_env.invoke(L"poly"_k, {list({list({((v_W / V(2)) - (v_rw2 / V(2))), (v_ry + (v_k * V(0.02)))}), list({((v_W / V(2)) + (v_rw2 / V(2))), (v_ry + (v_k * V(0.02)))}), list({(((v_W / V(2)) + (v_rw2 / V(2))) - (v_k * V(0.06))), (v_ry + (v_k * V(0.34)))}), list({(((v_W / V(2)) - (v_rw2 / V(2))) + (v_k * V(0.06))), (v_ry + (v_k * V(0.34)))})}), v_rackC, v_ra, v_gIn({v_env})});
                v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - (v_rw2 / V(2))), (v_ry + (v_k * V(0.02)))}), list({((v_W / V(2)) + (v_rw2 / V(2))), (v_ry + (v_k * V(0.02)))})}), v_shade({v_sc, v_rackC, V(0.3)}), maximum({V(1), (v_k * V(0.02))}), v_ra, V(false)});
            }
            if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(v_Pm[L"score"_k])){
                V v_fs = maximum({v_smallSize({v_env}), (v_k * V(0.16))});
                V v_lastY = ((((v_H / V(2)) + ((((v_rows - V(1)) - ((v_rows - V(1)) / V(2))) * v_k) * V(1.75))) + (v_k * V(0.42))) + (v_k * V(0.34)));
                V v_a = (v_tin({v_env, V(0.2), V(0.3), v_E[L"outCubic"_k]}) * v_out);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"SCORE"_v}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_fs}, {L"track"_k, V(0.3)}, {L"align"_k, L"left"_v}, {L"x"_k, (((v_W / V(2)) - ((minimum({v_per, v_n}) * v_k) * V(0.54))) - (v_k * V(0.25)))}, {L"y"_k, (v_lastY + (v_fs * V(1.6)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_score).invoke(L"padStart"_k, {V(3), L"0"_v})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_fs * V(1.5))}, {L"track"_k, V(0.1)}, {L"align"_k, L"right"_v}, {L"x"_k, (((v_W / V(2)) + ((minimum({v_per, v_n}) * v_k) * V(0.54))) + (v_k * V(0.25)))}, {L"y"_k, (v_lastY + (v_fs * V(1.6)))}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_total > V(0)) : t;})(V(v_score >= v_total)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    })});
    V v_resample = formula([=](Arguments args235) mutable -> V {
        V v_pts = args235[0];
        V v_d = args235[1];
        V v_maxN = fallback(args235[2], V(160));
        V v_seg = list({});
        V v_L = V(0);
        for(V v_i = V(0); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            V v_a = v_pts[v_i];
            V v_b = v_pts[((v_i + V(1)) % v_pts[L"length"_k])];
            V v_l = V(std::hypot(((v_b[V(0)] - v_a[V(0)])).number(), ((v_b[V(1)] - v_a[V(1)])).number()));
            v_seg.invoke(L"push"_k, {v_l});
            (v_L += v_l);
        }
        V v_N = maximum({V(4), minimum({v_maxN, round((v_L / v_d))})});
        V v_step = (v_L / v_N);
        V v_out = list({});
        V v_si = V(0);
        V v_acc = V(0);
        for(V v_k = V(0); V(v_k < v_N); (v_k++)){
            verifyBudget();
            V v_t = (v_k * v_step);
            while(([&](V t)->V{return bool(t) ? V((v_acc + v_seg[v_si]) < v_t) : t;})(V(v_si < (v_seg[L"length"_k] - V(1))))){
                verifyBudget();
                (v_acc += v_seg[v_si]);
                (v_si++);
            }
            V v_a = v_pts[v_si];
            V v_b = v_pts[((v_si + V(1)) % v_pts[L"length"_k])];
            V v_f = (V(v_seg[v_si] > V(0)) ? ((v_t - v_acc) / v_seg[v_si]) : V(0));
            v_out.invoke(L"push"_k, {list({root[L"lerp"_k]({v_a[V(0)], v_b[V(0)], v_f}), root[L"lerp"_k]({v_a[V(1)], v_b[V(1)], v_f})})});
        }
        return v_out;
    });
    V v_rrPts = formula([=](Arguments args236) mutable -> V {
        V v_x = args236[0];
        V v_y = args236[1];
        V v_w = args236[2];
        V v_h = args236[3];
        V v_r = args236[4];
        V v_nc = fallback(args236[5], V(5));
        (v_r = minimum({v_r, (v_w / V(2)), (v_h / V(2))}));
        V v_out = list({});
        V v_C = list({list({((v_x + v_w) - v_r), (v_y + v_r), (-V(90))}), list({((v_x + v_w) - v_r), ((v_y + v_h) - v_r), V(0)}), list({(v_x + v_r), ((v_y + v_h) - v_r), V(90)}), list({(v_x + v_r), (v_y + v_r), V(180)})});
        V sourceentry237 = v_C;
        for(V entry237 : sourceentry237.each()){
            verifyBudget();
            V item238 = entry237;
            V v_cx = item238[0u];
            V v_cy = item238[1u];
            V v_a0 = item238[2u];
            for(V v_i = V(0); V(v_i <= v_nc); (v_i++)){
                verifyBudget();
                V v_a = ((v_a0 + ((V(90) * v_i) / v_nc)) * root[L"DEG"_k]);
                v_out.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))})});
            }
        }
        return v_out;
    });
    v_reg({L"bulbs"_v, record({
        {L"name"_k, L"電球サイン"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"emph"_k, V(1.3)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args239) mutable -> V {
            V v_n = args239[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.8)}, {L"flicker"_k, V(1.6)}, {L"pop"_k, V(1.2)}, {L"blur"_k, V(0.6)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args240) mutable -> V {
            V v_rng = args240[0];
            V v_cut = args240[1];
            V v_st = args240[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"board"_v, L"board"_v, L"arrow"_v, L"double"_v})})}, {L"chase"_k, v_rng.invoke(L"pick"_k, {list({L"chase"_v, L"chase"_v, L"alt"_v, L"wave"_v})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"sub"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args241) mutable -> V {
            V v_env = args241[0];
            V item242 = v_env;
            V v_W = item242[L"W"_k];
            V v_H = item242[L"H"_k];
            V v_sc = item242[L"sc"_k];
            V v_ctx = item242[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(5) : V(8))});
            V v_o = record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.12)}});
            V v_arrow = ([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_Pm[L"shape"_k] == L"arrow"_v));
            V v_maxW = (v_W * (v_arrow ? V(0.62) : V(0.72)));
            V v_maxH = (v_H * (v_port ? V(0.36) : V(0.42)));
            V v_m100 = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}}), v_o})});
            V v_subT = (v_Pm[L"sub"_k] ? v_altCopy({v_env}) : V(nullptr));
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], v_maxW, v_maxH, v_o}), (v_u * V(0.24)), ((v_W * (v_arrow ? V(0.8) : V(0.9))) / ((v_m100[L"w"_k] / V(100)) + V(1.5))), ((v_H * V(0.8)) / (((v_m100[L"h"_k] / V(100)) + V(1.24)) + (v_subT ? V(0.3) : V(0))))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_ss = maximum({v_smallSize({v_env}), (v_size * V(0.16))});
            V v_padX = (v_size * V(0.75));
            V v_padY = (v_size * V(0.62));
            V v_bw = (v_m[L"w"_k] + (v_padX * V(2)));
            V v_bh = ((v_m[L"h"_k] + (v_padY * V(2))) + (v_subT ? (v_ss * V(1.8)) : V(0)));
            V v_ax = (v_arrow ? ((v_bh * V(0.42)) * v_Pm[L"dir"_k]) : V(0));
            V v_cx = ((v_W / V(2)) - (v_ax / V(2)));
            V v_cy = (v_H / V(2));
            V v_x0 = (v_cx - (v_bw / V(2)));
            V v_y0 = (v_cy - (v_bh / V(2)));
            V v_out = v_tout({v_env});
            V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_lt / V(0.35))}), V(1.4)}) * (V(1) - (V(0.1) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_dark = V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.4));
            V v_board = (v_dark ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.1)}) : v_darkOf({v_sc}));
            V v_bulbC = ([&](V t)->V{return bool(t) ? t : v_lightOf({v_sc});})(list({v_sc[L"accent"_k], v_lightOf({v_sc}), v_sc[L"accent2"_k]}).invoke(L"find"_k, {formula([&](Arguments args243) mutable -> V {
                V v_c = args243[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_board}) >= V(2)) : t;})(v_c);
            })}));
            V v_textC = ([&](V t)->V{return bool(t) ? t : v_onCol({v_sc, v_board});})(list({v_lightOf({v_sc}), v_sc[L"fg"_k], v_sc[L"accent"_k]}).invoke(L"find"_k, {formula([&](Arguments args244) mutable -> V {
                V v_c = args244[0];
                return V(root[L"contrast"_k]({v_c, v_board}) >= V(3));
            })}));
            V v_shape;
            if(v_arrow){
                V v_tip = (V(v_Pm[L"dir"_k] > V(0)) ? list({((v_x0 + v_bw) + (v_bh * V(0.5))), v_cy}) : list({(v_x0 - (v_bh * V(0.5))), v_cy}));
                (v_shape = (V(v_Pm[L"dir"_k] > V(0)) ? list({list({v_x0, v_y0}), list({(v_x0 + v_bw), v_y0}), list({(v_x0 + v_bw), (v_y0 - (v_bh * V(0.12)))}), v_tip, list({(v_x0 + v_bw), (v_y0 + (v_bh * V(1.12)))}), list({(v_x0 + v_bw), (v_y0 + v_bh)}), list({v_x0, (v_y0 + v_bh)})}) : list({list({(v_x0 + v_bw), v_y0}), list({v_x0, v_y0}), list({v_x0, (v_y0 - (v_bh * V(0.12)))}), v_tip, list({v_x0, (v_y0 + (v_bh * V(1.12)))}), list({v_x0, (v_y0 + v_bh)}), list({(v_x0 + v_bw), (v_y0 + v_bh)})})));
            }else{
                (v_shape = v_rrPts({v_x0, v_y0, v_bw, v_bh, (v_size * V(0.3))}));
            }
            V v_sp = v_shape.invoke(L"map"_k, {formula([&](Arguments args245) mutable -> V {
                V item246 = args245[0];
                V v_x = item246[0u];
                V v_y = item246[1u];
                return list({(v_cx + ((v_x - v_cx) * v_q)), (v_cy + ((v_y - v_cy) * v_q))});
            })});
            if(([&](V t)->V{return bool(t) ? t : V(v_out <= V(0));})(V(v_q <= V(0.01)))){
                return V(nullptr);
            }
            v_env.invoke(L"poly"_k, {v_sp.invoke(L"map"_k, {formula([&](Arguments args247) mutable -> V {
                V item248 = args247[0];
                V v_x = item248[0u];
                V v_y = item248[1u];
                return list({(v_x + (v_u * V(0.012))), (v_y + (v_u * V(0.016)))});
            })}), v_darkOf({v_sc}), (V(0.3) * v_out), V(false)});
            v_env.invoke(L"poly"_k, {v_sp, v_board, v_out, v_gIn({v_env})});
            v_outline({v_env, v_sp, root[L"mix"_k]({v_board, v_bulbC, V(0.35)}), maximum({V(1.5), (v_u * V(0.003))}), v_out});
            V v_r = root[L"clamp"_k]({(v_size * V(0.075)), V(4), (v_u * V(0.022))});
            V v_inset = formula([=](Arguments args249) mutable -> V {
                V v_k = args249[0];
                if(v_arrow){
                    return v_sp.invoke(L"map"_k, {formula([&](Arguments args250) mutable -> V {
                        V item251 = args250[0];
                        V v_x = item251[0u];
                        V v_y = item251[1u];
                        return list({(v_cx + ((v_x - v_cx) * v_k)), (v_cy + ((v_y - v_cy) * v_k))});
                    })});
                }
                V v_d = ((v_size * V(0.3)) * (V(1) - v_k));
                return v_rrPts({(v_x0 + v_d), (v_y0 + (v_d * (v_bh / v_bw))), (v_bw - (v_d * V(2))), (v_bh - ((v_d * V(2)) * (v_bh / v_bw))), ((v_size * V(0.3)) * v_k)}).invoke(L"map"_k, {formula([&](Arguments args252) mutable -> V {
                    V item253 = args252[0];
                    V v_x = item253[0u];
                    V v_y = item253[1u];
                    return list({(v_cx + ((v_x - v_cx) * v_q)), (v_cy + ((v_y - v_cy) * v_q))});
                })});
            });
            V v_rings = (([&](V t)->V{return bool(t) ? V(!v_arrow) : t;})(V(v_Pm[L"shape"_k] == L"double"_v)) ? list({V(0.95), V(0.86)}) : list({(v_arrow ? V(0.93) : V(0.95))}));
            V v_beatFlash = (([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"since"_k] < V(0.12)) : t;})(v_env[L"beat"_k]) ? V(1) : V(0));
            V v_step = V(std::floor(((v_env[L"ltb"_k] * V(9))).number()));
            v_rings.invoke(L"forEach"_k, {formula([&](Arguments args254) mutable -> V {
                V v_k = args254[0];
                V v_ri = args254[1];
                V v_pts = v_resample({v_inset({v_k}), (v_r * V(3.3)), V(140)});
                V v_N = v_pts[L"length"_k];
                v_pts.invoke(L"forEach"_k, {formula([&](Arguments args255) mutable -> V {
                    V v_p = args255[0];
                    V v_i = args255[1];
                    V v_on0 = ([&](V t)->V{return bool(t) ? V((v_i / v_N) >= v_E[L"inCubic"_k]({v_env[L"pOut"_k]})) : t;})(V((v_i / v_N) < v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_lt - V(0.1)) - (v_ri * V(0.1))) / V(0.6))})})));
                    V v_lit = V(0);
                    if(v_on0){
                        V v_j = (((v_i * v_Pm[L"dir"_k]) + (v_N * V(4))) % v_N);
                        if(V(v_Pm[L"chase"_k] == L"chase"_v)){
                            (v_lit = (V(((((v_j + (v_ri ? V(0) : V(1))) - v_step) + (V(300) * V(3))) % V(3)) == V(0)) ? V(1) : V(0.18)));
                        }else{
                            if(V(v_Pm[L"chase"_k] == L"alt"_v)){
                                (v_lit = ((((v_i + V(std::floor(((v_env[L"ltb"_k] * V(3))).number()))) + v_ri) % V(2)) ? V(1) : V(0.2)));
                            }else{
                                (v_lit = (V(0.2) + (V(0.8) * V(std::pow(((V(0.5) + (V(0.5) * V(std::sin(((((((v_i / v_N) * root[L"TAU"_k]) * V(3)) - ((v_env[L"ltb"_k] * V(5)) * v_Pm[L"dir"_k])) + v_ri)).number()))))).number(), (V(2)).number())))));
                            }
                        }
                        (v_lit = maximum({v_lit, v_beatFlash}));
                    }
                    V v_col = (v_ri ? (V(root[L"contrast"_k]({([&](V t)->V{return bool(t) ? t : v_bulbC;})(v_sc[L"accent2"_k]), v_board}) > V(2)) ? ([&](V t)->V{return bool(t) ? t : v_bulbC;})(v_sc[L"accent2"_k]) : v_bulbC) : v_bulbC);
                    if(V(v_lit > V(0.5))){
                        v_env.invoke(L"circle"_k, {v_p[V(0)], v_p[V(1)], (v_r * V(2.1)), v_col, V(nullptr), V(0), ((V(0.16) * v_lit) * v_out), V(false)});
                    }
                    v_env.invoke(L"circle"_k, {v_p[V(0)], v_p[V(1)], v_r, (V(v_lit > V(0)) ? root[L"mix"_k]({root[L"mix"_k]({v_board, v_col, V(0.3)}), v_col, v_lit}) : root[L"mix"_k]({v_board, v_col, V(0.22)})), V(nullptr), V(0), v_out, V(false)});
                    if(V(v_lit > V(0.5))){
                        v_env.invoke(L"circle"_k, {(v_p[V(0)] - (v_r * V(0.25))), (v_p[V(1)] - (v_r * V(0.3))), (v_r * V(0.35)), L"#FFFFFF"_v, V(nullptr), V(0), ((V(0.7) * v_lit) * v_out), V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            V v_ty = (v_cy - (v_subT ? (v_ss * V(0.9)) : V(0)));
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * minimum({V(1), v_q}))}, {L"x"_k, v_cx}, {L"y"_k, v_ty}, {L"color"_k, v_textC}, {L"noHold"_k, v_plateHold({v_env})}}), v_o})});
            if(v_subT){
                V v_fs = (v_ss * minimum({V(1), v_q}));
                V v_t = (V(v_subT[L"length"_k] > V(28)) ? (v_subT.invoke(L"slice"_k, {V(0), V(27)}) + L"…"_v) : v_subT);
                V v_sz = minimum({v_fs, root[L"fitSize"_k]({v_t, v_bodyF({v_env}), (v_bw - v_padX), (v_ss * V(1.2)), record({{L"track"_k, V(0.18)}})})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_t}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_sz}, {L"x"_k, v_cx}, {L"y"_k, ((v_cy + (v_m[L"h"_k] / V(2))) + (v_padY * V(0.1)))}, {L"track"_k, V(0.18)}, {L"color"_k, v_bulbC}, {L"alpha"_k, (v_tin({v_env, V(0.3), V(0.3)}) * v_out)}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    })});
    V v__ledTiles = cache();
    V v_ledTile = formula([=](Arguments args256) mutable -> V {
        V v_kind = args256[0];
        V v_col = args256[1];
        V v_bg = args256[2];
        V v_T = args256[3];
        V v_key = (((v_kind + v_col) + v_bg) + v_T);
        V v_cv = v__ledTiles.invoke(L"get"_k, {v_key});
        if(V(!v_cv)){
            (v_cv = makeCanvas());
            (v_cv.at(L"width"_k) = (v_cv.at(L"height"_k) = v_T));
            V v_x = v_cv.invoke(L"getContext"_k, {L"2d"_v});
            if(V(v_kind == L"mask"_v)){
                (v_x.at(L"fillStyle"_k) = v_bg);
                v_x.invoke(L"fillRect"_k, {V(0), V(0), v_T, v_T});
                (v_x.at(L"globalCompositeOperation"_k) = L"destination-out"_v);
                v_x.invoke(L"beginPath"_k);
                v_x.invoke(L"arc"_k, {(v_T / V(2)), (v_T / V(2)), (v_T * V(0.37)), V(0), root[L"TAU"_k]});
                v_x.invoke(L"fill"_k);
            }else{
                (v_x.at(L"fillStyle"_k) = v_col);
                v_x.invoke(L"beginPath"_k);
                v_x.invoke(L"arc"_k, {(v_T / V(2)), (v_T / V(2)), (v_T * V(0.33)), V(0), root[L"TAU"_k]});
                v_x.invoke(L"fill"_k);
            }
            if(V(v__ledTiles[L"size"_k] > V(40))){
                v__ledTiles.invoke(L"clear"_k);
            }
            v__ledTiles.invoke(L"set"_k, {v_key, v_cv});
        }
        return v_cv;
    });
    v_reg({L"ledScroll"_v, record({
        {L"name"_k, L"電光掲示板"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, V(false)},
        {L"portrait"_k, V(1.1)},
        {L"ae"_k, L"marquee"_v},
        {L"fits"_k, formula([=](Arguments args257) mutable -> V {
            V v_n = args257[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(24)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(4)}, {L"flicker"_k, V(0.8)}, {L"type"_k, V(0.4)}, {L"blur"_k, V(0.2)}, {L"slice"_k, V(0.1)}, {L"wipe"_k, V(0.2)}, {L"assemble"_k, V(0.1)}, {L"scramble"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args258) mutable -> V {
            V v_rng = args258[0];
            V v_cut = args258[1];
            V v_st = args258[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {flatten({list({L"dot"_v}), list({L"dot"_v}), v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"fg"_v, L"accent2"_v})})}, {L"info"_k, v_rng.invoke(L"pick"_k, {list({L"top"_v, L"bottom"_v, L"none"_v, L"bottom"_v})})}, {L"mods"_k, v_rng.invoke(L"int"_k, {V(3), V(6)})}, {L"y"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.42), V(0.58)})})}});
        })},
        {L"render"_k, formula([=](Arguments args259) mutable -> V {
            V v_env = args259[0];
            V item260 = v_env;
            V v_W = item260[L"W"_k];
            V v_H = item260[L"H"_k];
            V v_sc = item260[L"sc"_k];
            V v_ctx = item260[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_text = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_text});
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_out = v_tout({v_env});
            V v_fx0 = (v_W * V(0.03));
            V v_fw = (v_W * V(0.94));
            V v_adv0 = (root[L"measure"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, V(0.08)}})})[L"w"_k] / V(100));
            V v_size = root[L"clamp"_k]({(((v_fw - (v_W * V(0.04))) * V(0.9)) / maximum({V(0.5), v_adv0})), (v_u * V(0.1)), minimum({(v_u * V(0.2)), (v_H * V(0.2))})});
            V v_p = (v_size / V(9.5));
            V v_ph = (v_size * V(1.36));
            V v_infoH = (V(v_Pm[L"info"_k] == L"none"_v) ? V(0) : (v_size * V(0.56)));
            V v_fr = (v_size * V(0.2));
            V v_fh = (((v_ph + v_infoH) + (v_fr * V(2))) + (v_infoH ? (v_fr * V(0.6)) : V(0)));
            V v_fy0 = ((v_H * v_Pm[L"y"_k]) - (v_fh / V(2)));
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.35))})});
            V v_frameC = root[L"mix"_k]({v_darkOf({v_sc}), v_sc[L"sub"_k], (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.4)) ? V(0.25) : V(0.2))});
            V v_panel = root[L"mix"_k]({v_darkOf({v_sc}), L"#000000"_v, V(0.5)});
            V v_ledC = ([&](V t)->V{return bool(t) ? t : L"#FFFFFF"_v;})(list({(V(v_Pm[L"col"_k] == L"fg"_v) ? v_lightOf({v_sc}) : (V(v_Pm[L"col"_k] == L"accent2"_v) ? v_sc[L"accent2"_k] : v_sc[L"accent"_k])), v_sc[L"accent"_k], v_lightOf({v_sc})}).invoke(L"find"_k, {formula([&](Arguments args261) mutable -> V {
                V v_c = args261[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_panel}) >= V(3)) : t;})(v_c);
            })}));
            V v_infoC = ([&](V t)->V{return bool(t) ? t : v_lightOf({v_sc});})(list({v_sc[L"accent2"_k], v_sc[L"accent"_k], v_lightOf({v_sc})}).invoke(L"find"_k, {formula([&](Arguments args262) mutable -> V {
                V v_c = args262[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_panel}) >= V(3)) : t;})(([&](V t)->V{return bool(t) ? V(v_c != v_ledC) : t;})(v_c));
            })}));
            V v_hw = ((v_fw / V(2)) * v_e);
            v_env.invoke(L"rrect"_k, {((v_W / V(2)) - v_hw), v_fy0, (v_hw * V(2)), v_fh, (v_fr * V(0.6)), v_frameC, v_out, V(false)});
            if(V(v_e < V(0.05))){
                return V(nullptr);
            }
            V v_mods = v_Pm[L"mods"_k];
            V v_mw = (v_fw / v_mods);
            for(V v_i = V(1); V(v_i < v_mods); (v_i++)){
                verifyBudget();
                V v_x = (v_fx0 + (v_i * v_mw));
                if(V(V(std::abs(((v_x - (v_W / V(2)))).number())) < v_hw)){
                    v_env.invoke(L"rect"_k, {(v_x - V(1)), v_fy0, V(2), v_fh, root[L"mix"_k]({v_frameC, L"#000000"_v, V(0.35)}), v_out, V(false)});
                }
            }
            for(V v_i = V(0); V(v_i < v_mods); (v_i++)){
                verifyBudget();
                V sourceentry263 = list({(v_fy0 + (v_fr * V(0.5))), ((v_fy0 + v_fh) - (v_fr * V(0.5)))});
                for(V entry263 : sourceentry263.each()){
                    verifyBudget();
                    V v_yy = entry263;
                    V sourceentry264 = list({((v_fx0 + (v_i * v_mw)) + (v_fr * V(0.6))), ((v_fx0 + ((v_i + V(1)) * v_mw)) - (v_fr * V(0.6)))});
                    for(V entry264 : sourceentry264.each()){
                        verifyBudget();
                        V v_xx = entry264;
                        if(V(V(std::abs(((v_xx - (v_W / V(2)))).number())) < v_hw)){
                            v_env.invoke(L"circle"_k, {v_xx, v_yy, (v_fr * V(0.14)), root[L"mix"_k]({v_frameC, v_lightOf({v_sc}), V(0.3)}), V(nullptr), V(0), v_out, V(false)});
                        }
                    }
                }
            }
            V v_panels = list({});
            V v_mainY = (V(v_Pm[L"info"_k] == L"top"_v) ? (((v_fy0 + v_fr) + v_infoH) + (v_fr * V(0.6))) : (v_fy0 + v_fr));
            v_panels.invoke(L"push"_k, {record({{L"x"_k, (((v_W / V(2)) - v_hw) + v_fr)}, {L"y"_k, v_mainY}, {L"w"_k, ((v_hw * V(2)) - (v_fr * V(2)))}, {L"h"_k, v_ph}})});
            if(v_infoH){
                v_panels.invoke(L"push"_k, {record({{L"x"_k, (((v_W / V(2)) - v_hw) + v_fr)}, {L"y"_k, (V(v_Pm[L"info"_k] == L"top"_v) ? (v_fy0 + v_fr) : ((v_mainY + v_ph) + (v_fr * V(0.6))))}, {L"w"_k, ((v_hw * V(2)) - (v_fr * V(2)))}, {L"h"_k, v_infoH}})});
            }
            V v_snap = formula([=](Arguments args265) mutable -> V {
                V v_v = args265[0];
                V v_q = args265[1];
                return (round((v_v / v_q)) * v_q);
            });
            V v_T = maximum({V(3), round((v_p * ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k])))});
            V v_pat = formula([=](Arguments args266) mutable -> V {
                V v_kind = args266[0];
                V v_col = args266[1];
                V v_bg = args266[2];
                V v_x0 = args266[3];
                V v_y0 = args266[4];
                V v_pt = v_ctx.invoke(L"createPattern"_k, {v_ledTile({v_kind, v_col, v_bg, v_T}), L"repeat"_v});
                try{
                    v_pt.invoke(L"setTransform"_k, {makeMatrix(V{}).invoke(L"translate"_k, {v_x0, v_y0}).invoke(L"scale"_k, {(v_p / v_T)})});
                }catch(const std::exception&){
                    return V(nullptr);
                }
                return v_pt;
            });
            V v_bb = V(nullptr);
            v_panels.invoke(L"forEach"_k, {formula([&](Arguments args267) mutable -> V {
                V v_P0 = args267[0];
                V v_pi = args267[1];
                if(V(v_P0[L"w"_k] <= V(2))){
                    return V{};
                }
                V v_gx = v_P0[L"x"_k];
                V v_gy = v_P0[L"y"_k];
                v_env.invoke(L"rect"_k, {v_P0[L"x"_k], v_P0[L"y"_k], v_P0[L"w"_k], v_P0[L"h"_k], v_panel, v_out, V(false)});
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    V v_pt = v_pat({L"dot"_v, root[L"mix"_k]({v_panel, (v_pi ? v_infoC : v_ledC), V(0.13)}), L""_v, v_gx, v_gy});
                    if(v_pt){
                        v_ctx.invoke(L"save"_k);
                        (v_ctx.at(L"globalAlpha"_k) = v_out);
                        (v_ctx.at(L"fillStyle"_k) = v_pt);
                        v_ctx.invoke(L"fillRect"_k, {v_P0[L"x"_k], v_P0[L"y"_k], v_P0[L"w"_k], v_P0[L"h"_k]});
                        v_ctx.invoke(L"restore"_k);
                    }
                }
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_P0[L"x"_k], v_P0[L"y"_k], v_P0[L"w"_k], v_P0[L"h"_k]});
                v_ctx.invoke(L"clip"_k);
                if(V(v_pi == V(0))){
                    V v_m = root[L"measure"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.08)}})});
                    V v_fits = V(v_m[L"w"_k] <= (v_P0[L"w"_k] * V(0.94)));
                    V v_cyy = (v_P0[L"y"_k] + (v_P0[L"h"_k] / V(2)));
                    if(v_fits){
                        V v_tIn = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.28)), V(0.35), V(0.9)});
                        V v_tOut = maximum({V(0.2), ([&](V t)->V{return bool(t) ? t : V(0.3);})(v_cut[L"outDur"_k])});
                        V v_a = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / v_tIn)})});
                        V v_b = v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_lt - (v_cut[L"dur"_k] - v_tOut)) / v_tOut)})});
                        V v_x = (root[L"lerp"_k]({((v_P0[L"x"_k] + v_P0[L"w"_k]) + (v_m[L"w"_k] / V(2))), (v_W / V(2)), v_a}) - (v_b * (((v_W / V(2)) - v_P0[L"x"_k]) + (v_m[L"w"_k] / V(2)))));
                        (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_snap({v_x, v_p})}, {L"y"_k, v_cyy}, {L"track"_k, V(0.08)}, {L"color"_k, v_ledC}, {L"plain"_k, V(true)}, {L"noHold"_k, V(true)}})}));
                    }else{
                        V v_per = (v_m[L"w"_k] + (v_size * V(2)));
                        V v_v = maximum({(v_W * V(0.35)), (v_per / maximum({V(0.8), (v_cut[L"dur"_k] * V(0.9))}))});
                        V v_off = (((v_P0[L"x"_k] + v_P0[L"w"_k]) - ((v_env[L"ltb"_k] * v_v) % v_per)) - (V(v_lt < (v_per / v_v)) ? V(0) : V(0)));
                        for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                            verifyBudget();
                            V v_x = (((v_off + (v_m[L"w"_k] / V(2))) + (v_k * v_per)) - (V(v_lt > V(0)) ? V(0) : V(0)));
                            if(([&](V t)->V{return bool(t) ? t : V((v_x + (v_m[L"w"_k] / V(2))) < v_P0[L"x"_k]);})(V((v_x - (v_m[L"w"_k] / V(2))) > (v_P0[L"x"_k] + v_P0[L"w"_k])))){
                                continue;
                            }
                            V v_r = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_snap({v_x, v_p})}, {L"y"_k, v_cyy}, {L"track"_k, V(0.08)}, {L"color"_k, v_ledC}, {L"plain"_k, V(true)}, {L"noHold"_k, V(true)}, {L"mi"_k, V(0)}})});
                            (v_bb = ([&](V t)->V{return bool(t) ? t : v_r;})(v_bb));
                        }
                    }
                }else{
                    if(V(v_env[L"pass"_k] == L"main"_v)){
                        V v_ac = v_altCopy({v_env});
                        V v_info = (L"LINE "_v + string(v_lineNo({v_env})) + L"  ◆  "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]})) + string((regex(L"^No\\.", L"").invoke(L"test"_k, {v_ac}) ? L""_v : (L"  ◆  "_v + v_ac))) + L"   ◆   "_v);
                        V v_fs = (v_P0[L"h"_k] * V(0.72));
                        V v_im = root[L"measure"_k]({record({{L"text"_k, v_info}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.1)}})});
                        V v_off = (((v_env[L"ltb"_k] * v_size) * V(2.2)) % v_im[L"w"_k]);
                        for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                            verifyBudget();
                            V v_x = v_snap({((v_P0[L"x"_k] - v_off) + (v_k * v_im[L"w"_k])), v_p});
                            if(V(v_x > (v_P0[L"x"_k] + v_P0[L"w"_k]))){
                                break;
                            }
                            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_info}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_fs}, {L"align"_k, L"left"_v}, {L"x"_k, v_x}, {L"y"_k, (v_P0[L"y"_k] + (v_P0[L"h"_k] / V(2)))}, {L"track"_k, V(0.1)}, {L"color"_k, v_infoC}, {L"alpha"_k, (v_out * v_tin({v_env, V(0.2), V(0.3)}))}, {L"ghost"_k, V(false)}})});
                        }
                    }
                }
                v_ctx.invoke(L"restore"_k);
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    V v_pt = v_pat({L"mask"_v, L""_v, v_panel, v_gx, v_gy});
                    if(v_pt){
                        v_ctx.invoke(L"save"_k);
                        (v_ctx.at(L"globalAlpha"_k) = v_out);
                        (v_ctx.at(L"fillStyle"_k) = v_pt);
                        v_ctx.invoke(L"fillRect"_k, {v_P0[L"x"_k], v_P0[L"y"_k], v_P0[L"w"_k], v_P0[L"h"_k]});
                        v_ctx.invoke(L"restore"_k);
                    }
                }
                return {};
            })});
            return (v_bb ? v_box({maximum({v_panels[V(0)][L"x"_k], v_bb[L"x0"_k]}), v_panels[V(0)][L"y"_k], minimum({(v_panels[V(0)][L"x"_k] + v_panels[V(0)][L"w"_k]), v_bb[L"x1"_k]}), (v_panels[V(0)][L"y"_k] + v_panels[V(0)][L"h"_k])}) : v_box({v_fx0, v_fy0, (v_fx0 + v_fw), (v_fy0 + v_fh)}));
        })}
    })});
    v_reg({L"billboard"_v, record({
        {L"name"_k, L"看板"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args268) mutable -> V {
            V v_n = args268[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"flicker"_k, V(1.5)}, {L"blur"_k, V(1)}, {L"pop"_k, V(0.8)}, {L"slice"_k, V(0.4)}, {L"wipe"_k, V(0.6)}})},
        {L"plan"_k, formula([=](Arguments args269) mutable -> V {
            V v_rng = args269[0];
            V v_cut = args269[1];
            V v_st = args269[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"face"_k, v_rng.invoke(L"pick"_k, {list({L"light"_v, L"light"_v, L"accent"_v})})}, {L"lamps"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"sweep"_k, v_rng.invoke(L"range"_k, {V(8), V(16)})}, {L"tag"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args270) mutable -> V {
            V v_env = args270[0];
            V item271 = v_env;
            V v_W = item271[L"W"_k];
            V v_H = item271[L"H"_k];
            V v_sc = item271[L"sc"_k];
            V v_ctx = item271[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(5) : V(9))});
            V v_out = v_tout({v_env});
            V v_bw = (v_W * (v_port ? V(0.86) : V(0.72)));
            V v_bh = minimum({(v_H * (v_port ? V(0.3) : V(0.42))), (v_bw * V(0.5))});
            V v_bx = ((v_W / V(2)) - (v_bw / V(2)));
            V v_by = (v_H * (v_port ? V(0.3) : V(0.16)));
            V v_groundY = (v_H * V(0.94));
            V v_rise = ((((V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.55))})})) * v_H) * V(0.08)) + ((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * v_H) * V(0.05)));
            V v_y0 = (v_by + v_rise);
            V v_a0 = (v_tin({v_env, V(0), V(0.35), v_E[L"outCubic"_k]}) * v_out);
            V v_steel = root[L"mix"_k]({v_darkOf({v_sc}), v_sc[L"sub"_k], V(0.35)});
            V v_faceC = (([&](V t)->V{return bool(t) ? t : V(root[L"lum"_k]({v_sc[L"bg"_k]}) > V(0.55));})(V(v_Pm[L"face"_k] == L"accent"_v)) ? (V(root[L"lum"_k]({v_sc[L"bg"_k]}) > V(0.55)) ? ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}).invoke(L"find"_k, {formula([&](Arguments args272) mutable -> V {
                V v_c = args272[0];
                return V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.8));
            })})) : v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})})) : root[L"mix"_k]({v_lightOf({v_sc}), v_sc[L"accent"_k], V(0.06)}));
            V v_tc = v_onCol({v_sc, v_faceC});
            V v_pw = (v_bw * V(0.035));
            V sourceentry273 = list({(v_bx + (v_bw * V(0.22))), (v_bx + (v_bw * V(0.78)))});
            for(V entry273 : sourceentry273.each()){
                verifyBudget();
                V v_px = entry273;
                v_env.invoke(L"rect"_k, {(v_px - (v_pw / V(2))), (v_y0 + v_bh), v_pw, ((v_groundY - v_y0) - v_bh), v_steel, v_a0, V(false)});
            }
            V v_lw = maximum({V(1.2), (v_u * V(0.0025))});
            V v_x1 = (v_bx + (v_bw * V(0.22)));
            V v_x2 = (v_bx + (v_bw * V(0.78)));
            V v_yb = ((v_y0 + v_bh) + (((v_groundY - v_y0) - v_bh) * V(0.25)));
            V v_yb2 = (v_groundY - (((v_groundY - v_y0) - v_bh) * V(0.1)));
            v_env.invoke(L"line"_k, {list({list({v_x1, v_yb}), list({v_x2, v_yb2})}), v_steel, v_lw, v_a0, V(false)});
            v_env.invoke(L"line"_k, {list({list({v_x2, v_yb}), list({v_x1, v_yb2})}), v_steel, v_lw, v_a0, V(false)});
            V v_cwY = ((v_y0 + v_bh) + (v_bh * V(0.1)));
            v_env.invoke(L"rect"_k, {(v_bx + (v_bw * V(0.04))), v_cwY, (v_bw * V(0.92)), (v_bh * V(0.025)), v_steel, v_a0, V(false)});
            for(V v_i = V(0); V(v_i <= V(10)); (v_i++)){
                verifyBudget();
                v_env.invoke(L"rect"_k, {((v_bx + (v_bw * (V(0.04) + ((V(0.92) * v_i) / V(10))))) - (v_lw / V(2))), (v_cwY - (v_bh * V(0.07))), v_lw, (v_bh * V(0.07)), v_steel, (v_a0 * V(0.8)), V(false)});
            }
            v_env.invoke(L"line"_k, {list({list({(v_bx + (v_bw * V(0.04))), (v_cwY - (v_bh * V(0.07)))}), list({(v_bx + (v_bw * V(0.96))), (v_cwY - (v_bh * V(0.07)))})}), v_steel, v_lw, (v_a0 * V(0.8)), V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_W * V(0.03)), v_groundY}), list({(v_W * V(0.97)), v_groundY})}), v_sc[L"sub"_k], v_lw, (V(0.5) * v_a0), V(false)});
            v_env.invoke(L"rect"_k, {(v_bx - (v_bw * V(0.015))), (v_y0 - (v_bw * V(0.015))), (v_bw * V(1.03)), (v_bh + (v_bw * V(0.03))), v_steel, v_a0, V(false)});
            v_env.invoke(L"rect"_k, {v_bx, v_y0, v_bw, v_bh, root[L"mix"_k]({v_faceC, v_darkOf({v_sc}), V(0.28)}), v_a0, v_gIn({v_env})});
            V v_L = v_Pm[L"lamps"_k];
            V v_lampOn = list({});
            for(V v_i = V(0); V(v_i < v_L); (v_i++)){
                verifyBudget();
                V v_t1 = (V(0.15) + (v_i * V(0.12)));
                V v_on = (V(v_lt > (v_t1 + V(0.25))) ? V(1) : (V(v_lt > v_t1) ? (V(root[L"r"_k]({v_s, v_i, v_env[L"step"_k], V(7)}) < V(0.55)) ? V(1) : V(0.1)) : V(0)));
                (v_on *= (V(1) - v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] * V(1.6)) - (v_i * V(0.12)))})})));
                v_lampOn.invoke(L"push"_k, {v_on});
            }
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_bx, v_y0, v_bw, v_bh});
                v_ctx.invoke(L"clip"_k);
                for(V v_i = V(0); V(v_i < v_L); (v_i++)){
                    verifyBudget();
                    if(V(v_lampOn[v_i] <= V(0.01))){
                        continue;
                    }
                    V v_lx = (v_bx + ((v_bw * (v_i + V(0.5))) / v_L));
                    V v_ly = ((v_y0 + v_bh) + (v_bh * V(0.06)));
                    V v_ang = (((-V(90)) + (V(std::sin((((v_env[L"ltb"_k] * V(0.8)) + (v_i * V(1.7)))).number())) * v_Pm[L"sweep"_k])) * root[L"DEG"_k]);
                    V v_tx = (v_lx + ((V(std::cos((v_ang).number())) * v_bh) * V(1.25)));
                    V v_ty = (v_ly + ((V(std::sin((v_ang).number())) * v_bh) * V(1.25)));
                    V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_lx, v_ly, V(0), v_lx, v_ly, (v_bh * V(1.2))});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_faceC, (V(0.95) * v_lampOn[v_i])})});
                    v_g.invoke(L"addColorStop"_k, {V(0.6), root[L"rgba"_k]({v_faceC, (V(0.6) * v_lampOn[v_i])})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_faceC, V(0)})});
                    V v_spread = ((v_bw / v_L) * V(0.75));
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {(v_lx - (v_bw * V(0.02))), v_ly});
                    v_ctx.invoke(L"lineTo"_k, {(v_tx - v_spread), v_ty});
                    v_ctx.invoke(L"lineTo"_k, {(v_tx + v_spread), v_ty});
                    v_ctx.invoke(L"lineTo"_k, {(v_lx + (v_bw * V(0.02))), v_ly});
                    v_ctx.invoke(L"closePath"_k);
                    v_ctx.invoke(L"fill"_k);
                }
                V v_lit = (v_lampOn.invoke(L"reduce"_k, {formula([&](Arguments args274) mutable -> V {
                    V v_a = args274[0];
                    V v_b = args274[1];
                    return (v_a + v_b);
                }), V(0)}) / v_L);
                (v_ctx.at(L"globalAlpha"_k) = ((V(0.55) * v_lit) * v_a0));
                (v_ctx.at(L"fillStyle"_k) = v_faceC);
                v_ctx.invoke(L"fillRect"_k, {v_bx, v_y0, v_bw, v_bh});
                v_ctx.invoke(L"restore"_k);
            }
            for(V v_i = V(0); V(v_i < v_L); (v_i++)){
                verifyBudget();
                V v_lx = (v_bx + ((v_bw * (v_i + V(0.5))) / v_L));
                V v_ly = ((v_y0 + v_bh) + (v_bh * V(0.06)));
                v_env.invoke(L"line"_k, {list({list({v_lx, v_cwY}), list({v_lx, (v_ly + (v_bh * V(0.02)))})}), v_steel, (v_lw * V(1.5)), v_a0, V(false)});
                v_env.invoke(L"poly"_k, {list({list({(v_lx - (v_bh * V(0.05))), (v_ly + (v_bh * V(0.03)))}), list({(v_lx + (v_bh * V(0.05))), (v_ly + (v_bh * V(0.03)))}), list({(v_lx + (v_bh * V(0.035))), (v_ly - (v_bh * V(0.03)))}), list({(v_lx - (v_bh * V(0.035))), (v_ly - (v_bh * V(0.03)))})}), v_steel, v_a0, V(false)});
                if(V(v_lampOn[v_i] > V(0.5))){
                    v_env.invoke(L"circle"_k, {v_lx, (v_ly - (v_bh * V(0.03))), (v_bh * V(0.025)), v_lightOf({v_sc}), V(nullptr), V(0), v_a0, V(false)});
                }
            }
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_bw * V(0.84)), (v_bh * V(0.66)), record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.1)}})}), (v_bh * V(0.6))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_y0 + (v_bh / V(2))) + (v_Pm[L"tag"_k] ? (v_bh * V(0.03)) : V(0)))}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.3)})}})});
            if(v_Pm[L"tag"_k]){
                V v_fs = maximum({(v_smallSize({v_env}) * V(0.8)), (v_bh * V(0.05))});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_fs}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.2)}, {L"x"_k, (v_bx + (v_bw * V(0.025)))}, {L"y"_k, (v_y0 + (v_fs * V(1.1)))}, {L"color"_k, v_tc}, {L"alpha"_k, (V(0.7) * v_a0)}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, root[L"fmtTime"_k]({v_cut[L"start"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_fs}, {L"align"_k, L"right"_v}, {L"track"_k, V(0.2)}, {L"x"_k, (v_bx + (v_bw * V(0.975)))}, {L"y"_k, (v_y0 + (v_fs * V(1.1)))}, {L"color"_k, v_tc}, {L"alpha"_k, (V(0.7) * v_a0)}, {L"ghost"_k, V(false)}})});
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({v_bx, v_y0, (v_bx + v_bw), (v_y0 + v_bh)});})(v_bb);
        })}
    })});
    V v_REACT = list({L"…"_v, L"！？"_v, L"♪"_v, L"？"_v, L"！"_v, L"…！"_v, L"♡"_v});
    v_reg({L"crowdBubbles"_v, record({
        {L"name"_k, L"吹き出しの群れ"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"busy"_k, V(true)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args275) mutable -> V {
            V v_n = args275[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.8)}, {L"pop"_k, V(1.6)}, {L"blur"_k, V(0.8)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args276) mutable -> V {
            V v_rng = args276[0];
            V v_cut = args276[1];
            V v_st = args276[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"sf"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"big"_k, v_rng.invoke(L"pick"_k, {list({L"round"_v, L"round"_v, L"rect"_v, L"shout"_v})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"mixed"_v, L"outline"_v, L"filled"_v})})}, {L"count"_k, v_rng.invoke(L"int"_k, {V(10), V(16)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args277) mutable -> V {
            V v_env = args277[0];
            V item278 = v_env;
            V v_W = item278[L"W"_k];
            V v_H = item278[L"H"_k];
            V v_sc = item278[L"sc"_k];
            V v_ctx = item278[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(5) : V(8))});
            V v_o = record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.15)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * (v_port ? V(0.62) : V(0.46))), (v_H * (v_port ? V(0.22) : V(0.3))), v_o}), (v_u * V(0.15))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_out = v_tout({v_env});
            V v_bw = (v_m[L"w"_k] + (v_size * V(1.4)));
            V v_bh = (v_m[L"h"_k] + (v_size * V(1.1)));
            V v_cx = (v_W / V(2));
            V v_cy = ((v_H / V(2)) - (v_bh * V(0.05)));
            V v_bigC = ([&](V t)->V{return bool(t) ? t : v_lightOf({v_sc});})(list({v_sc[L"accent"_k], v_lightOf({v_sc})}).invoke(L"find"_k, {formula([&](Arguments args279) mutable -> V {
                V v_c = args279[0];
                return V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.8));
            })}));
            V v_tc = v_onCol({v_sc, v_bigC});
            V v_words = list({});
            V sourceentry280 = root[L"chunkText"_k]({v_flat({([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])})}).invoke(L"concat"_k, {root[L"chunkText"_k]({v_flat({v_cut[L"text"_k]})})});
            for(V entry280 : sourceentry280.each()){
                verifyBudget();
                V v_w = entry280;
                V sourceentry281 = root[L"splitLines"_k]({v_w, V(4)}).invoke(L"split"_k, {L"\n"_v});
                for(V entry281 : sourceentry281.each()){
                    verifyBudget();
                    V v_q = entry281;
                    if(([&](V t)->V{return bool(t) ? V(!v_words.invoke(L"includes"_k, {v_q})) : t;})(v_q)){
                        v_words.invoke(L"push"_k, {v_q});
                    }
                }
            }
            V v_frag = formula([=](Arguments args282) mutable -> V {
                V v_i = args282[0];
                V v_r = (root[L"h"_k]({v_s, v_i, V(41)}) % V(10));
                if(([&](V t)->V{return bool(t) ? v_words[L"length"_k] : t;})(V(v_r < V(6)))){
                    return v_words[(root[L"h"_k]({v_s, v_i, V(42)}) % v_words[L"length"_k])];
                }
                return v_REACT[(root[L"h"_k]({v_s, v_i, V(43)}) % v_REACT[L"length"_k])];
            });
            V v_slots = list({});
            V v_gxN = (v_port ? V(3) : V(6));
            V v_gyN = (v_port ? V(8) : V(5));
            for(V v_gy = V(0); V(v_gy < v_gyN); (v_gy++)){
                verifyBudget();
                for(V v_gx = V(0); V(v_gx < v_gxN); (v_gx++)){
                    verifyBudget();
                    V v_x = ((v_W * (V(0.1) + ((V(0.8) * (v_gx + V(0.5))) / v_gxN))) + ((root[L"rs"_k]({v_s, v_gx, v_gy, V(1)}) * v_W) * V(0.04)));
                    V v_y = ((v_H * (V(0.1) + ((V(0.8) * (v_gy + V(0.5))) / v_gyN))) + ((root[L"rs"_k]({v_s, v_gx, v_gy, V(2)}) * v_H) * V(0.03)));
                    if(([&](V t)->V{return bool(t) ? V(V(std::abs(((v_y - v_cy)).number())) < ((v_bh * V(0.5)) + (v_H * (v_port ? V(0.04) : V(0.07))))) : t;})(V(V(std::abs(((v_x - v_cx)).number())) < ((v_bw * V(0.5)) + (v_W * (v_port ? V(0.12) : V(0.07))))))){
                        continue;
                    }
                    v_slots.invoke(L"push"_k, {list({v_x, v_y, root[L"r"_k]({v_s, v_gx, v_gy, V(3)})})});
                }
            }
            v_slots.invoke(L"sort"_k, {formula([&](Arguments args283) mutable -> V {
                V v_a = args283[0];
                V v_b = args283[1];
                return (v_a[V(2)] - v_b[V(2)]);
            })});
            V v_cnt = minimum({v_Pm[L"count"_k], v_slots[L"length"_k]});
            V v_ss = maximum({(v_smallSize({v_env}) * V(1.4)), minimum({(v_size * V(0.42)), (v_u * V(0.05))})});
            V v_bubble = formula([=](Arguments args284) mutable -> V {
                V v_x = args284[0];
                V v_y = args284[1];
                V v_w = args284[2];
                V v_h = args284[3];
                V v_kind = args284[4];
                V v_tailDir = args284[5];
                V v_fill = args284[6];
                V v_stroke = args284[7];
                V v_a = args284[8];
                V v_gh = args284[9];
                V v_pts = (V(v_kind == L"rect"_v) ? v_rrPts({(v_x - (v_w / V(2))), (v_y - (v_h / V(2))), v_w, v_h, (v_h * V(0.35)), V(4)}) : formula([=](Arguments ) mutable -> V {
                    V v_q = list({});
                    V v_N = (V(v_kind == L"shout"_v) ? V(22) : V(36));
                    for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                        verifyBudget();
                        V v_t = ((v_i / v_N) * root[L"TAU"_k]);
                        V v_rr = (V(v_kind == L"shout"_v) ? ((v_i % V(2)) ? V(0.8) : V(1.12)) : V(1));
                        v_q.invoke(L"push"_k, {list({(v_x + (((V(std::cos((v_t).number())) * v_w) / V(2)) * v_rr)), (v_y + (((V(std::sin((v_t).number())) * v_h) / V(2)) * v_rr))})});
                    }
                    return v_q;
                })({}));
                V v_tx = (v_x + ((v_tailDir * v_w) * V(0.18)));
                V v_ty = (v_y + (v_h * V(0.42)));
                V v_tail = list({list({(v_tx - ((v_w * V(0.06)) * v_tailDir)), (v_ty - (v_h * V(0.05)))}), list({(v_tx + ((v_w * V(0.02)) * v_tailDir)), (v_ty - (v_h * V(0.05)))}), list({(v_tx - ((v_w * V(0.1)) * v_tailDir)), ((v_y + (v_h * V(0.5))) + (v_h * V(0.3)))})});
                if(v_fill){
                    v_env.invoke(L"poly"_k, {v_pts, v_fill, v_a, v_gh});
                    v_env.invoke(L"poly"_k, {v_tail, v_fill, v_a, v_gh});
                }
                if(v_stroke){
                    v_outline({v_env, v_pts, v_stroke, maximum({V(1.2), (v_u * V(0.0025))}), v_a});
                    v_env.invoke(L"line"_k, {list({v_tail[V(0)], v_tail[V(2)], v_tail[V(1)]}), v_stroke, maximum({V(1.2), (v_u * V(0.0025))}), v_a, V(false)});
                    if(V(!v_fill)){
                        v_env.invoke(L"poly"_k, {v_tail, v_sc[L"bg"_k], v_a, V(false)});
                    }
                }
                return {};
            });
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_life = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.7)), V(1.2), V(3)});
                V v_jx = (((v_W * V(0.8)) / v_gxN) * V(0.18));
                V v_jy = (((v_H * V(0.8)) / v_gyN) * V(0.14));
                for(V v_i = V(0); V(v_i < v_cnt); (v_i++)){
                    verifyBudget();
                    V v_t0 = (V(0.05) + (root[L"r"_k]({v_s, v_i, V(5)}) * minimum({V(0.6), (v_cut[L"dur"_k] * V(0.25))})));
                    V v_gen = maximum({V(0), V(std::floor((((v_env[L"ltb"_k] - v_t0) / v_life)).number()))});
                    V v_tl = ((v_env[L"ltb"_k] - v_t0) - (v_gen * v_life));
                    if(V(v_env[L"ltb"_k] < v_t0)){
                        continue;
                    }
                    V v_e = ((v_E[L"outBack"_k]({root[L"clamp"_k]({(v_tl / V(0.22))}), V(2.2)}) * (V(1) - v_E[L"inCubic"_k]({root[L"clamp"_k]({(((v_tl - v_life) + V(0.2)) / V(0.2))})}))) * v_out);
                    if(V(v_e <= V(0.01))){
                        continue;
                    }
                    V v_sl0 = v_slots[v_i];
                    V v_sl = list({(v_sl0[V(0)] + (root[L"rs"_k]({v_s, v_i, v_gen, V(44)}) * v_jx)), (v_sl0[V(1)] + (root[L"rs"_k]({v_s, v_i, v_gen, V(45)}) * v_jy))});
                    V v_t = v_frag({((v_i * V(7)) + v_gen)});
                    V v_fs = (v_ss * root[L"rr"_k]({V(0.8), V(1.15), v_s, v_i, v_gen}));
                    V v_tm = root[L"measure"_k]({record({{L"text"_k, v_t}, {L"font"_k, v_Pm[L"sf"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.04)}})});
                    V v_w = ((v_tm[L"w"_k] + (v_fs * V(1.4))) * v_e);
                    V v_h = ((v_fs * V(2)) * v_e);
                    V v_filled = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_i, V(9)}) < V(0.45)) : t;})(V(v_Pm[L"style"_k] == L"mixed"_v));})(V(v_Pm[L"style"_k] == L"filled"_v));
                    V v_fcol = (v_filled ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.14)}) : V(nullptr));
                    v_bubble({v_sl[V(0)], v_sl[V(1)], v_w, v_h, (V(root[L"r"_k]({v_s, v_i, v_gen, V(8)}) < V(0.5)) ? L"rect"_v : L"round"_v), (V(v_sl[V(0)] < v_cx) ? V(1) : (-V(1))), ([&](V t)->V{return bool(t) ? t : v_sc[L"bg"_k];})(v_fcol), (v_filled ? V(nullptr) : v_sc[L"sub"_k]), V(0.95), V(false)});
                    if(V(v_e > V(0.5))){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_t}, {L"font"_k, v_Pm[L"sf"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.04)}, {L"x"_k, v_sl[V(0)]}, {L"y"_k, v_sl[V(1)]}, {L"color"_k, (v_filled ? v_sc[L"fg"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, root[L"clamp"_k]({((v_e - V(0.5)) * V(2))})}, {L"ghost"_k, V(false)}})});
                    }
                }
            }
            V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - V(0.05)) / V(0.3))}), V(1.8)}) * (V(1) - (V(0.2) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_bk = v_Pm[L"big"_k];
            v_bubble({v_cx, v_cy, ((v_bw * v_q) * (V(v_bk == L"shout"_v) ? V(1.25) : V(1))), ((v_bh * v_q) * (V(v_bk == L"shout"_v) ? V(1.3) : V(1))), v_bk, v_Pm[L"side"_k], v_bigC, V(nullptr), v_out, v_gIn({v_env})});
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * minimum({V(1), (v_q + V(0.2))}))}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.12)})}}), v_o})});
        })}
    })});
    v_reg({L"crossword"_v, record({
        {L"name"_k, L"クロスワード"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.7)},
        {L"ae"_k, L"type"_v},
        {L"fits"_k, formula([=](Arguments args286) mutable -> V {
            V v_n = args286[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"type"_k, V(0.6)}, {L"flicker"_k, V(0.6)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"stretch"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args287) mutable -> V {
            V v_rng = args287[0];
            V v_cut = args287[1];
            V v_st = args287[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dens"_k, v_rng.invoke(L"range"_k, {V(0.14), V(0.22)})}, {L"fill"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"clue"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args288) mutable -> V {
            V v_env = args288[0];
            V item289 = v_env;
            V v_W = item289[L"W"_k];
            V v_H = item289[L"H"_k];
            V v_sc = item289[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_chs = flatten({v_t0}).invoke(L"filter"_k, {formula([&](Arguments args290) mutable -> V {
                V v_c = args290[0];
                return V(v_c != L" "_v);
            })});
            V v_n = v_chs[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_maxRow = (v_port ? V(7) : V(12));
            V v_words = (V(v_n > v_maxRow) ? v_chunksK({v_t0, V(std::ceil(((v_n / v_maxRow)).number()))}).invoke(L"map"_k, {formula([&](Arguments args291) mutable -> V {
                V v_w = args291[0];
                return flatten({v_w}).invoke(L"filter"_k, {formula([&](Arguments args292) mutable -> V {
                    V v_c = args292[0];
                    return V(v_c != L" "_v);
                })});
            })}) : list({v_chs}));
            V v_L = maximum(flatten({v_words.invoke(L"map"_k, {formula([&](Arguments args293) mutable -> V {
                V v_w = args293[0];
                return v_w[L"length"_k];
            })})}).items());
            V v_C = maximum({(v_L + V(2)), (v_port ? V(7) : V(9))});
            V v_R = (V(v_words[L"length"_k] > V(1)) ? V(7) : (v_port ? V(7) : V(5)));
            V v_below = ([&](V t)->V{return bool(t) ? V(v_H > (v_W * V(0.7))) : t;})(v_Pm[L"clue"_k]);
            V v_clueW = (([&](V t)->V{return bool(t) ? V(!v_below) : t;})(v_Pm[L"clue"_k]) ? V(0.24) : V(0));
            V v_cell = minimum({((v_W * (V(0.88) - v_clueW)) / v_C), ((v_H * (v_below ? V(0.64) : V(0.8))) / v_R), (v_u * V(0.14))});
            V v_gw = (v_C * v_cell);
            V v_gh = (v_R * v_cell);
            V v_fsC = maximum({(v_smallSize({v_env}) * V(1.15)), (v_cell * V(0.24))});
            V v_gx = (((v_W - v_gw) - (v_clueW ? (v_W * v_clueW) : V(0))) / V(2));
            V v_gy = (((v_H - v_gh) - (v_below ? (v_fsC * V(5)) : V(0))) / V(2));
            V v_rowsW = (V(v_words[L"length"_k] > V(1)) ? list({V(1), V(5)}) : list({V(std::floor(((v_R / V(2))).number()))}));
            V v_c0 = v_words.invoke(L"map"_k, {formula([&](Arguments args294) mutable -> V {
                V v_w = args294[0];
                return (V(std::floor((((v_C - v_w[L"length"_k]) / V(2))).number())) - (([&](V t)->V{return bool(t) ? V((v_C - v_w[L"length"_k]) > V(2)) : t;})((root[L"h"_k]({v_s, v_w[L"length"_k]}) % V(2))) ? V(1) : V(0)));
            })});
            V v_key = formula([=](Arguments args295) mutable -> V {
                V v_r = args295[0];
                V v_c = args295[1];
                return ((v_r * V(64)) + v_c);
            });
            V v_lyr = cache();
            v_words.invoke(L"forEach"_k, {formula([&](Arguments args296) mutable -> V {
                V v_w = args296[0];
                V v_wi = args296[1];
                return v_w.invoke(L"forEach"_k, {formula([&](Arguments args297) mutable -> V {
                    V v_ch = args297[0];
                    V v_j = args297[1];
                    return v_lyr.invoke(L"set"_k, {v_key({v_rowsW[v_wi], (v_c0[v_wi] + v_j)}), record({{L"ch"_k, v_ch}, {L"wi"_k, v_wi}, {L"j"_k, v_j}})});
                })});
            })});
            V v_black = collection(V{});
            for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                verifyBudget();
                for(V v_c = V(0); V(v_c < v_C); (v_c++)){
                    verifyBudget();
                    V v_r2 = ((v_R - V(1)) - v_r);
                    V v_c2 = ((v_C - V(1)) - v_c);
                    if(([&](V t)->V{return bool(t) ? t : v_lyr.invoke(L"has"_k, {v_key({v_r2, v_c2})});})(v_lyr.invoke(L"has"_k, {v_key({v_r, v_c})}))){
                        continue;
                    }
                    if(V(root[L"r"_k]({v_s, minimum({v_key({v_r, v_c}), v_key({v_r2, v_c2})}), V(3)}) < v_Pm[L"dens"_k])){
                        v_black.invoke(L"add"_k, {v_key({v_r, v_c})});
                        v_black.invoke(L"add"_k, {v_key({v_r2, v_c2})});
                    }
                }
            }
            v_words.invoke(L"forEach"_k, {formula([&](Arguments args298) mutable -> V {
                V v_w = args298[0];
                V v_wi = args298[1];
                V v_r = v_rowsW[v_wi];
                if(V(v_c0[v_wi] > V(0))){
                    v_black.invoke(L"add"_k, {v_key({v_r, (v_c0[v_wi] - V(1))})});
                }
                if(V((v_c0[v_wi] + v_w[L"length"_k]) < v_C)){
                    v_black.invoke(L"add"_k, {v_key({v_r, (v_c0[v_wi] + v_w[L"length"_k])})});
                }
                return {};
            })});
            V v_isW = formula([=](Arguments args299) mutable -> V {
                V v_r = args299[0];
                V v_c = args299[1];
                return ([&](V t)->V{return bool(t) ? V(!v_black.invoke(L"has"_k, {v_key({v_r, v_c})})) : t;})(([&](V t)->V{return bool(t) ? V(v_c < v_C) : t;})(([&](V t)->V{return bool(t) ? V(v_r < v_R) : t;})(([&](V t)->V{return bool(t) ? V(v_c >= V(0)) : t;})(V(v_r >= V(0))))));
            });
            V v_num = cache();
            V v_k = V(1);
            for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                verifyBudget();
                for(V v_c = V(0); V(v_c < v_C); (v_c++)){
                    verifyBudget();
                    if(V(!v_isW({v_r, v_c}))){
                        continue;
                    }
                    V v_ac = ([&](V t)->V{return bool(t) ? v_isW({v_r, (v_c + V(1))}) : t;})(V(!v_isW({v_r, (v_c - V(1))})));
                    V v_dn = ([&](V t)->V{return bool(t) ? v_isW({(v_r + V(1)), v_c}) : t;})(V(!v_isW({(v_r - V(1)), v_c})));
                    if(([&](V t)->V{return bool(t) ? t : v_dn;})(v_ac)){
                        v_num.invoke(L"set"_k, {v_key({v_r, v_c}), (v_k++)});
                    }
                }
            }
            V v_pool = v_poolOf({v_cut});
            V v_NP = v_pool[L"length"_k];
            V v_pencil = cache();
            V v_fills = V(0);
            v_words.invoke(L"forEach"_k, {formula([&](Arguments args300) mutable -> V {
                V v_w = args300[0];
                V v_wi = args300[1];
                return v_w.invoke(L"forEach"_k, {formula([&](Arguments args301) mutable -> V {
                    V v_ch = args301[0];
                    V v_j = args301[1];
                    if(([&](V t)->V{return bool(t) ? t : V(root[L"r"_k]({v_s, v_wi, v_j, V(5)}) > V(0.45));})(V(v_fills >= (v_Pm[L"fill"_k] * v_words[L"length"_k])))){
                        return V{};
                    }
                    V v_c = (v_c0[v_wi] + v_j);
                    V v_r = v_rowsW[v_wi];
                    V v_a = v_r;
                    V v_b = v_r;
                    while(v_isW({(v_a - V(1)), v_c})){
                        verifyBudget();
                        (v_a--);
                    }
                    while(v_isW({(v_b + V(1)), v_c})){
                        verifyBudget();
                        (v_b++);
                    }
                    if(V((v_b - v_a) < V(2))){
                        return V{};
                    }
                    (v_fills++);
                    for(V v_rr = v_a; V(v_rr <= v_b); (v_rr++)){
                        verifyBudget();
                        if(V(!v_lyr.invoke(L"has"_k, {v_key({v_rr, v_c})}))){
                            v_pencil.invoke(L"set"_k, {v_key({v_rr, v_c}), v_pool[(root[L"h"_k]({v_s, v_rr, v_c, V(6)}) % v_NP)]});
                        }
                    }
                    return {};
                })});
            })});
            V v_out = v_tout({v_env});
            V v_ga = (v_tin({v_env, V(0), V(0.35), v_E[L"outCubic"_k]}) * v_out);
            V v_paperC = v_lightOf({v_sc});
            V v_inkC = v_darkOf({v_sc});
            V v_lw = maximum({V(1), (v_cell * V(0.035))});
            v_env.invoke(L"rect"_k, {(v_gx - (v_lw * V(2))), (v_gy - (v_lw * V(2))), (v_gw + (v_lw * V(4))), ((v_gh * v_ga) + (v_lw * V(4))), v_inkC, v_out, V(false)});
            v_env.invoke(L"rect"_k, {v_gx, v_gy, v_gw, (v_gh * v_ga), v_paperC, v_out, v_gIn({v_env})});
            V v_T1 = V(0.25);
            V v_per = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.4)) / v_n), V(0.04), V(0.11)});
            V v_typed = V(std::floor((((v_lt - v_T1) / v_per)).number()));
            V v_cur = (-V(1));
            V v_gi = V(0);
            V v_order = list({});
            v_words.invoke(L"forEach"_k, {formula([&](Arguments args302) mutable -> V {
                V v_w = args302[0];
                V v_wi = args302[1];
                return v_w.invoke(L"forEach"_k, {formula([&](Arguments args303) mutable -> V {
                    V v_ch = args303[0];
                    V v_j = args303[1];
                    return v_order.invoke(L"push"_k, {list({v_wi, v_j})});
                })});
            })});
            if(([&](V t)->V{return bool(t) ? V(v_typed < v_n) : t;})(V(v_typed >= V(0)))){
                (v_cur = v_typed);
            }
            V v_curWi = (V(v_cur >= V(0)) ? v_order[v_cur][V(0)] : (-V(1)));
            for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                verifyBudget();
                V v_ra = root[L"clamp"_k]({((v_ga * v_R) - v_r)});
                if(V(v_ra <= V(0))){
                    continue;
                }
                for(V v_c = V(0); V(v_c < v_C); (v_c++)){
                    verifyBudget();
                    V v_x = (v_gx + (v_c * v_cell));
                    V v_y = (v_gy + (v_r * v_cell));
                    V v_kk = v_key({v_r, v_c});
                    if(v_black.invoke(L"has"_k, {v_kk})){
                        v_env.invoke(L"rect"_k, {v_x, v_y, v_cell, v_cell, v_inkC, (v_ra * v_out), V(false)});
                        continue;
                    }
                    V v_L0 = v_lyr.invoke(L"get"_k, {v_kk});
                    if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_typed >= v_n);})(V(v_L0[L"wi"_k] == v_curWi)) : t;})(v_L0)){
                        v_env.invoke(L"rect"_k, {v_x, v_y, v_cell, v_cell, v_sc[L"accent"_k], ((V(v_L0[L"wi"_k] == v_curWi) ? V(0.2) : V(0.12)) * v_out), V(false)});
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_order[v_cur][V(1)] == v_L0[L"j"_k]) : t;})(([&](V t)->V{return bool(t) ? V(v_order[v_cur][V(0)] == v_L0[L"wi"_k]) : t;})(([&](V t)->V{return bool(t) ? v_order[v_cur] : t;})(v_L0)))){
                        v_env.invoke(L"rect"_k, {v_x, v_y, v_cell, v_cell, v_sc[L"accent"_k], (V(0.5) * v_out), V(false)});
                    }
                    v_env.invoke(L"line"_k, {list({list({v_x, (v_y + v_cell)}), list({(v_x + v_cell), (v_y + v_cell)})}), v_inkC, (v_lw * V(0.6)), ((V(0.55) * v_ra) * v_out), V(false)});
                    v_env.invoke(L"line"_k, {list({list({(v_x + v_cell), v_y}), list({(v_x + v_cell), (v_y + v_cell)})}), v_inkC, (v_lw * V(0.6)), ((V(0.55) * v_ra) * v_out), V(false)});
                    if(v_num.invoke(L"has"_k, {v_kk})){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_num.invoke(L"get"_k, {v_kk}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_cell * V(0.2))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x + (v_cell * V(0.07)))}, {L"y"_k, (v_y + (v_cell * V(0.15)))}, {L"color"_k, v_inkC}, {L"alpha"_k, ((V(0.8) * v_ra) * v_out)}, {L"ghost"_k, V(false)}})});
                    }
                    V v_pc = v_pencil.invoke(L"get"_k, {v_kk});
                    if(v_pc){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pc}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_cell * V(0.46))}, {L"x"_k, (v_x + (v_cell / V(2)))}, {L"y"_k, (v_y + (v_cell * V(0.56)))}, {L"color"_k, root[L"mix"_k]({v_paperC, v_inkC, V(0.38)})}, {L"alpha"_k, (v_tin({v_env, (V(0.3) + (v_r * V(0.03))), V(0.3)}) * v_out)}, {L"ghost"_k, V(false)}})});
                    }
                }
            }
            V v_bb = V(nullptr);
            v_order.invoke(L"forEach"_k, {formula([&](Arguments args304) mutable -> V {
                V item305 = args304[0];
                V v_wi = item305[0u];
                V v_j = item305[1u];
                V v_q = args304[1];
                V v_ch = v_words[v_wi][v_j];
                V v_x = (v_gx + (((v_c0[v_wi] + v_j) + V(0.5)) * v_cell));
                V v_y = (v_gy + ((v_rowsW[v_wi] + V(0.56)) * v_cell));
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_cell * V(0.7))}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_inkC}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_T1 + (v_q * v_per))})}})})}));
                return {};
            })});
            if(v_Pm[L"clue"_k]){
                V v_fs = v_fsC;
                V v_cxl = (v_below ? v_gx : ((v_gx + v_gw) + (v_W * V(0.035))));
                V v_cyl = (v_below ? ((v_gy + v_gh) + (v_fs * V(1.6))) : (v_gy + v_fs));
                V v_a = (v_tin({v_env, V(0.35), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                V v_n1 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_num.invoke(L"get"_k, {v_key({v_rowsW[V(0)], v_c0[V(0)]})}));
                V v_lines = list({list({L"ヨコのカギ"_v, v_sc[L"accent"_k], v_monoF({v_env})}), list({((v_n1 + L"  "_v) + ([&](V t)->V{return bool(t) ? t : ((L"("_v + v_n) + L")"_v);})(([&](V t)->V{return bool(t) ? t : v_romajiOf({v_env});})(v_cut[L"note"_k]))), v_sc[L"fg"_k], v_bodyF({v_env})}), list({L"タテのカギ"_v, v_sc[L"accent"_k], v_monoF({v_env})}), list({((V(v_num[L"size"_k] > V(3)) ? V(3) : V(2)) + L"  ─"_v), v_sc[L"sub"_k], v_bodyF({v_env})})});
                v_lines.invoke(L"forEach"_k, {formula([&](Arguments args306) mutable -> V {
                    V item307 = args306[0];
                    V v_t = item307[0u];
                    V v_col = item307[1u];
                    V v_f = item307[2u];
                    V v_i = args306[1];
                    V v_tt = (V(v_t[L"length"_k] > V(22)) ? (v_t.invoke(L"slice"_k, {V(0), V(21)}) + L"…"_v) : v_t);
                    V v_yy = (v_below ? (v_cyl + (((v_i % V(2)) * v_fs) * V(1.7))) : ((v_cyl + ((v_i * v_fs) * V(1.9))) + (V(v_i >= V(2)) ? (v_fs * V(0.8)) : V(0))));
                    V v_xx = (([&](V t)->V{return bool(t) ? V(v_i >= V(2)) : t;})(v_below) ? (v_cxl + (v_gw * V(0.55))) : v_cxl);
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_tt}, {L"font"_k, v_f}, {L"size"_k, v_fs}, {L"align"_k, L"left"_v}, {L"x"_k, v_xx}, {L"y"_k, v_yy}, {L"track"_k, V(0.08)}, {L"color"_k, v_col}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    return {};
                })});
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({v_gx, v_gy, (v_gx + v_gw), (v_gy + v_gh)});})(v_bb);
        })}
    })});
    v_reg({L"wordSearch"_v, record({
        {L"name"_k, L"文字探し"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"tile"_v},
        {L"fits"_k, formula([=](Arguments args308) mutable -> V {
            V v_n = args308[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"flicker"_k, V(0.8)}, {L"blur"_k, V(0.6)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"stretch"_k, V(0.2)}, {L"assemble"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args309) mutable -> V {
            V v_rng = args309[0];
            V v_cut = args309[1];
            V v_st = args309[2];
            V v_port = V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
            V v_n = v_cut[L"n"_k];
            V v_dirs = list({L"h"_v, L"h"_v});
            if(([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(v_port)){
                v_dirs.invoke(L"push"_k, {L"v"_v, L"v"_v, L"v"_v});
            }
            if(V(v_n <= V(8))){
                v_dirs.invoke(L"push"_k, {L"d"_v});
            }
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"gf"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {v_dirs})}, {L"decoys"_k, v_rng.invoke(L"int"_k, {V(1), V(3)})}, {L"pad"_k, v_rng.invoke(L"int"_k, {V(1), V(3)})}});
        })},
        {L"render"_k, formula([=](Arguments args310) mutable -> V {
            V v_env = args310[0];
            V item311 = v_env;
            V v_W = item311[L"W"_k];
            V v_H = item311[L"H"_k];
            V v_sc = item311[L"sc"_k];
            V v_ctx = item311[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_chs = flatten({v_flat({v_cut[L"text"_k]})}).invoke(L"filter"_k, {formula([&](Arguments args312) mutable -> V {
                V v_c = args312[0];
                return V(v_c != L" "_v);
            })});
            V v_n = v_chs[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_port = v_isPort({v_env});
            V v_dir = v_Pm[L"dir"_k];
            if(([&](V t)->V{return bool(t) ? V(v_n > V(14)) : t;})(V(v_dir == L"v"_v))){
                (v_dir = L"h"_v);
            }
            if(([&](V t)->V{return bool(t) ? V(v_n > V(9)) : t;})(V(v_dir == L"d"_v))){
                (v_dir = L"h"_v);
            }
            V v_C;
            V v_R;
            if(V(v_dir == L"h"_v)){
                (v_C = (v_n + (v_Pm[L"pad"_k] * V(2))));
                (v_R = (v_port ? maximum({V(7), round((v_C * V(1.4)))}) : maximum({V(5), round((v_C * V(0.5)))})));
                if(([&](V t)->V{return bool(t) ? V(v_C > V(9)) : t;})(v_port)){
                    (v_C = (v_n + V(1)));
                }
            }else{
                if(V(v_dir == L"v"_v)){
                    (v_R = (v_n + (v_Pm[L"pad"_k] * V(2))));
                    (v_C = maximum({V(5), round(((v_R * (v_W / v_H)) * V(1.1)))}));
                }else{
                    (v_C = (v_R = (v_n + V(2))));
                }
            }
            (v_C = minimum({v_C, V(18)}));
            (v_R = minimum({v_R, V(18), maximum({(V(v_dir == L"v"_v) ? (v_n + V(1)) : (V(v_dir == L"d"_v) ? v_n : V(5))), V(std::floor(((V(150) / v_C)).number()))})}));
            if(V(v_dir == L"v"_v)){
                (v_C = minimum({v_C, maximum({V(5), V(std::floor(((V(150) / v_R)).number()))})}));
            }
            V v_cell = minimum({((v_W * V(0.86)) / v_C), ((v_H * V(0.8)) / v_R), (v_u * V(0.16))});
            V v_gx = ((v_W / V(2)) - ((v_C * v_cell) / V(2)));
            V v_gy = ((v_H / V(2)) - ((v_R * v_cell) / V(2)));
            V v_r0;
            V v_c0;
            V v_dr = V(0);
            V v_dc = V(1);
            if(V(v_dir == L"h"_v)){
                (v_r0 = ((V(std::floor(((v_R / V(2))).number())) + (root[L"h"_k]({v_s, V(1)}) % V(3))) - V(1)));
                (v_c0 = V(std::floor((((v_C - v_n) / V(2))).number())));
            }else{
                if(V(v_dir == L"v"_v)){
                    (v_dr = V(1));
                    (v_dc = V(0));
                    (v_c0 = ((V(std::floor(((v_C / V(2))).number())) + (root[L"h"_k]({v_s, V(1)}) % V(3))) - V(1)));
                    (v_r0 = V(std::floor((((v_R - v_n) / V(2))).number())));
                }else{
                    (v_dr = V(1));
                    (v_dc = V(1));
                    (v_r0 = V(std::floor((((v_R - v_n) / V(2))).number())));
                    (v_c0 = V(std::floor((((v_C - v_n) / V(2))).number())));
                }
            }
            (v_r0 = root[L"clamp"_k]({v_r0, V(0), ((v_R - V(1)) - (v_dr * (v_n - V(1))))}));
            (v_c0 = root[L"clamp"_k]({v_c0, V(0), ((v_C - V(1)) - (v_dc * (v_n - V(1))))}));
            V v_onPath = cache();
            v_chs.invoke(L"forEach"_k, {formula([&](Arguments args313) mutable -> V {
                V v_ch = args313[0];
                V v_i = args313[1];
                return v_onPath.invoke(L"set"_k, {(((v_r0 + (v_dr * v_i)) * V(64)) + (v_c0 + (v_dc * v_i))), v_i});
            })});
            V v_pool = v_poolOf({v_cut});
            V v_NP = v_pool[L"length"_k];
            V v_out = v_tout({v_env});
            V v_ga = (v_tin({v_env, V(0), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            V v_panelC = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.5)) ? V(0.06) : V(0.05))});
            v_env.invoke(L"rrect"_k, {(v_gx - (v_cell * V(0.35))), (v_gy - (v_cell * V(0.35))), ((v_C * v_cell) + (v_cell * V(0.7))), ((v_R * v_cell) + (v_cell * V(0.7))), (v_cell * V(0.3)), v_panelC, v_ga, V(false), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.2)}), maximum({V(1), (v_u * V(0.0018))})});
            V v_cap = formula([=](Arguments args314) mutable -> V {
                V v_ra = args314[0];
                V v_ca = args314[1];
                V v_rb = args314[2];
                V v_cb = args314[3];
                V v_col = args314[4];
                V v_a = args314[5];
                V v_stroke = args314[6];
                V v_x1 = (v_gx + ((v_ca + V(0.5)) * v_cell));
                V v_y1 = (v_gy + ((v_ra + V(0.5)) * v_cell));
                V v_x2 = (v_gx + ((v_cb + V(0.5)) * v_cell));
                V v_y2 = (v_gy + ((v_rb + V(0.5)) * v_cell));
                V v_ang = V(std::atan2(((v_y2 - v_y1)).number(), ((v_x2 - v_x1)).number()));
                V v_len = V(std::hypot(((v_x2 - v_x1)).number(), ((v_y2 - v_y1)).number()));
                V v_rr = (v_cell * V(0.42));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x1, v_y1});
                v_ctx.invoke(L"rotate"_k, {v_ang});
                v_env.invoke(L"rrect"_k, {(-v_rr), (-v_rr), (v_len + (v_rr * V(2))), (v_rr * V(2)), v_rr, (v_stroke ? V(nullptr) : v_col), v_a, V(false), (v_stroke ? v_col : V(nullptr)), maximum({V(1.5), (v_cell * V(0.06))})});
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            for(V v_d = V(0); V(v_d < v_Pm[L"decoys"_k]); (v_d++)){
                verifyBudget();
                V v_rr = (root[L"h"_k]({v_s, v_d, V(21)}) % v_R);
                V v_len = (V(3) + (root[L"h"_k]({v_s, v_d, V(22)}) % V(2)));
                V v_cc = (root[L"h"_k]({v_s, v_d, V(23)}) % maximum({V(1), (v_C - v_len)}));
                V v_clash = V(false);
                for(V v_q = V(0); V(v_q < v_len); (v_q++)){
                    verifyBudget();
                    if(v_onPath.invoke(L"has"_k, {(((v_rr * V(64)) + v_cc) + v_q)})){
                        (v_clash = V(true));
                    }
                }
                if(v_clash){
                    continue;
                }
                v_cap({v_rr, v_cc, v_rr, ((v_cc + v_len) - V(1)), v_sc[L"sub"_k], (V(0.5) * v_ga), V(true)});
            }
            if(([&](V t)->V{return bool(t) ? V(v_ga > V(0)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                V v_gs = (v_cell * V(0.56));
                if(V(v_ctx.has(Key((L"letterSpacing"_v).text())))){
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"font"_k) = root[L"fontCSS"_k]({v_Pm[L"gf"_k], v_gs}));
                    (v_ctx.at(L"letterSpacing"_k) = ((v_cell - v_gs).invoke(L"toFixed"_k, {V(2)}) + L"px"_v));
                    (v_ctx.at(L"textAlign"_k) = L"left"_v);
                    (v_ctx.at(L"textBaseline"_k) = L"middle"_v);
                    (v_ctx.at(L"fillStyle"_k) = v_sc[L"sub"_k]);
                    for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                        verifyBudget();
                        V v_a = ((root[L"clamp"_k]({((v_ga * (v_R + V(2))) - v_r)}) * V(0.75)) * v_out);
                        if(V(v_a <= V(0.01))){
                            continue;
                        }
                        V v_row = L""_v;
                        for(V v_c = V(0); V(v_c < v_C); (v_c++)){
                            verifyBudget();
                            (v_row += (v_onPath.invoke(L"has"_k, {((v_r * V(64)) + v_c)}) ? L"　"_v : v_pool[(root[L"h"_k]({v_s, v_r, v_c, V(9)}) % v_NP)]));
                        }
                        (v_ctx.at(L"globalAlpha"_k) = v_a);
                        v_ctx.invoke(L"fillText"_k, {v_row, (v_gx + ((v_cell - v_gs) / V(2))), (v_gy + ((v_r + V(0.5)) * v_cell))});
                    }
                    v_ctx.invoke(L"restore"_k);
                }else{
                    V v_cellsTxt = list({});
                    V v_pos = list({});
                    for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                        verifyBudget();
                        for(V v_c = V(0); V(v_c < v_C); (v_c++)){
                            verifyBudget();
                            if(v_onPath.invoke(L"has"_k, {((v_r * V(64)) + v_c)})){
                                continue;
                            }
                            v_cellsTxt.invoke(L"push"_k, {v_pool[(root[L"h"_k]({v_s, v_r, v_c, V(9)}) % v_NP)]});
                            v_pos.invoke(L"push"_k, {list({(v_gx + ((v_c + V(0.5)) * v_cell)), (v_gy + ((v_r + V(0.5)) * v_cell)), v_r})});
                        }
                    }
                    V v_it = record({{L"text"_k, v_cellsTxt.invoke(L"join"_k, {L""_v})}, {L"font"_k, v_Pm[L"gf"_k]}, {L"size"_k, v_gs}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_sc[L"sub"_k]}, {L"ghost"_k, V(false)}, {L"alpha"_k, (V(0.75) * v_out)}});
                    (v_it.at(L"_lay"_k) = root[L"layoutText"_k]({v_it}));
                    (v_it.at(L"charFn"_k) = formula([=](Arguments args315) mutable -> V {
                        V v_i = args315[0];
                        V v_g = args315[1];
                        V v_q = v_pos[v_i];
                        if(V(!v_q)){
                            return record({{L"hide"_k, V(true)}});
                        }
                        V v_a = root[L"clamp"_k]({((v_ga * (v_R + V(2))) - v_q[V(2)])});
                        return record({{L"dx"_k, (v_q[V(0)] - v_g[L"x"_k])}, {L"dy"_k, (v_q[V(1)] - v_g[L"y"_k])}, {L"a"_k, v_a}});
                    }));
                    v_env.invoke(L"draw"_k, {v_it});
                }
            }
            V v_T1 = V(0.35);
            V v_sweep = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.3)), V(0.35), V(0.8)});
            V v_f = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - v_T1) / v_sweep)})}) * (V(1) - v_E[L"inCubic"_k]({root[L"clamp"_k]({(v_env[L"pOut"_k] * V(1.3))})})));
            if(V(v_f > V(0))){
                V v_endI = ((v_n - V(1)) * v_f);
                v_cap({v_r0, v_c0, (v_r0 + (v_dr * v_endI)), (v_c0 + (v_dc * v_endI)), v_sc[L"accent"_k], (V(0.3) * v_out), V(false)});
                v_cap({v_r0, v_c0, (v_r0 + (v_dr * v_endI)), (v_c0 + (v_dc * v_endI)), v_sc[L"accent"_k], v_out, V(true)});
            }
            V v_bb = V(nullptr);
            v_chs.invoke(L"forEach"_k, {formula([&](Arguments args316) mutable -> V {
                V v_ch = args316[0];
                V v_i = args316[1];
                V v_x = (v_gx + (((v_c0 + (v_dc * v_i)) + V(0.5)) * v_cell));
                V v_y = (v_gy + (((v_r0 + (v_dr * v_i)) + V(0.5)) * v_cell));
                V v_lit = root[L"clamp"_k]({((((V(v_n > V(1)) ? (v_f * (v_n - V(1))) : v_f) - v_i) + V(0.6)) / V(0.6))});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_cell * (V(0.56) + (V(0.08) * v_lit)))}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, (V(v_lit > V(0.5)) ? v_sc[L"fg"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, (V(0.75) + (V(0.25) * v_lit))}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (V(0.1) + (v_i * V(0.02)))})}})})}));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_gx, v_gy, (v_gx + (v_C * v_cell)), (v_gy + (v_R * v_cell))});})(v_bb);
        })}
    })});
    V v_jigEdge = formula([=](Arguments args317) mutable -> V {
        V v_ctx = args317[0];
        V v_x0 = args317[1];
        V v_y0 = args317[2];
        V v_x1 = args317[3];
        V v_y1 = args317[4];
        V v_s = args317[5];
        if(V(!v_s)){
            v_ctx.invoke(L"lineTo"_k, {v_x1, v_y1});
            return V{};
        }
        V v_dx = (v_x1 - v_x0);
        V v_dy = (v_y1 - v_y0);
        V v_L = V(std::hypot((v_dx).number(), (v_dy).number()));
        V v_ux = (v_dx / v_L);
        V v_uy = (v_dy / v_L);
        V v_nx = (v_uy * v_s);
        V v_ny = ((-v_ux) * v_s);
        V v_P = formula([=](Arguments args318) mutable -> V {
            V v_t = args318[0];
            V v_h = args318[1];
            return list({((v_x0 + ((v_ux * v_t) * v_L)) + ((v_nx * v_h) * v_L)), ((v_y0 + ((v_uy * v_t) * v_L)) + ((v_ny * v_h) * v_L))});
        });
        V v_a = v_P({V(0.37), V(0)});
        V v_b1 = v_P({V(0.42), V(0.1)});
        V v_b2 = v_P({V(0.3), V(0.26)});
        V v_c = v_P({V(0.5), V(0.27)});
        V v_d1 = v_P({V(0.7), V(0.26)});
        V v_d2 = v_P({V(0.58), V(0.1)});
        V v_e = v_P({V(0.63), V(0)});
        v_ctx.invoke(L"lineTo"_k, {v_a[V(0)], v_a[V(1)]});
        v_ctx.invoke(L"bezierCurveTo"_k, {v_b1[V(0)], v_b1[V(1)], v_b2[V(0)], v_b2[V(1)], v_c[V(0)], v_c[V(1)]});
        v_ctx.invoke(L"bezierCurveTo"_k, {v_d1[V(0)], v_d1[V(1)], v_d2[V(0)], v_d2[V(1)], v_e[V(0)], v_e[V(1)]});
        v_ctx.invoke(L"lineTo"_k, {v_x1, v_y1});
        return {};
    });
    V v_jigPath = formula([=](Arguments args319) mutable -> V {
        V v_ctx = args319[0];
        V v_x = args319[1];
        V v_y = args319[2];
        V v_w = args319[3];
        V v_h = args319[4];
        V v_t = args319[5];
        V v_r = args319[6];
        V v_b = args319[7];
        V v_l = args319[8];
        v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
        v_jigEdge({v_ctx, v_x, v_y, (v_x + v_w), v_y, v_t});
        v_jigEdge({v_ctx, (v_x + v_w), v_y, (v_x + v_w), (v_y + v_h), v_r});
        v_jigEdge({v_ctx, (v_x + v_w), (v_y + v_h), v_x, (v_y + v_h), v_b});
        v_jigEdge({v_ctx, v_x, (v_y + v_h), v_x, v_y, v_l});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    v_reg({L"puzzle"_v, record({
        {L"name"_k, L"パズル"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args320) mutable -> V {
            V v_n = args320[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"blur"_k, V(0.5)}, {L"pop"_k, V(0.4)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"stretch"_k, V(0.2)}, {L"assemble"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args321) mutable -> V {
            V v_rng = args321[0];
            V v_cut = args321[1];
            V v_st = args321[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"plate"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"light"_v, L"ink"_v})})}, {L"rows"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(2), V(3)})})}, {L"last"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"spread"_k, v_rng.invoke(L"range"_k, {V(0.6), V(1)})}});
        })},
        {L"render"_k, formula([=](Arguments args322) mutable -> V {
            V v_env = args322[0];
            V item323 = v_env;
            V v_W = item323[L"W"_k];
            V v_H = item323[L"H"_k];
            V v_sc = item323[L"sc"_k];
            V v_ctx = item323[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(5) : V(8))});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.12)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.7)), (v_H * (v_port ? V(0.3) : V(0.4))), v_o}), (v_u * V(0.22))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_bw = minimum({(v_W * V(0.92)), (v_m[L"w"_k] + (v_size * V(1.3)))});
            V v_bh = minimum({(v_H * V(0.8)), (v_m[L"h"_k] + (v_size * V(1.1)))});
            V v_x0 = ((v_W / V(2)) - (v_bw / V(2)));
            V v_y0 = ((v_H / V(2)) - (v_bh / V(2)));
            V v_R = v_Pm[L"rows"_k];
            V v_C = maximum({V(2), round(((v_bw / v_bh) * v_R))});
            V v_pw = (v_bw / v_C);
            V v_phh = (v_bh / v_R);
            V v_plate = (V(v_Pm[L"plate"_k] == L"light"_v) ? root[L"mix"_k]({v_lightOf({v_sc}), v_sc[L"accent"_k], V(0.08)}) : v_plateCol({v_sc, (V(v_Pm[L"plate"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]}))}));
            V v_tc = v_onCol({v_sc, v_plate});
            V v_out = v_tout({v_env});
            V v_hS = formula([=](Arguments args324) mutable -> V {
                V v_r = args324[0];
                V v_c = args324[1];
                return ((root[L"h"_k]({v_s, v_r, v_c, V(1)}) & V(1)) ? V(1) : (-V(1)));
            });
            V v_vS = formula([=](Arguments args325) mutable -> V {
                V v_r = args325[0];
                V v_c = args325[1];
                return ((root[L"h"_k]({v_s, v_r, v_c, V(2)}) & V(1)) ? V(1) : (-V(1)));
            });
            V v_N = (v_R * v_C);
            V v_ord = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                v_ord.invoke(L"push"_k, {v_i});
            }
            v_ord.invoke(L"sort"_k, {formula([&](Arguments args326) mutable -> V {
                V v_a = args326[0];
                V v_b = args326[1];
                return (root[L"r"_k]({v_s, v_a, V(3)}) - root[L"r"_k]({v_s, v_b, V(3)}));
            })});
            V v_rank = array(v_N);
            v_ord.invoke(L"forEach"_k, {formula([&](Arguments args327) mutable -> V {
                V v_p = args327[0];
                V v_k = args327[1];
                (v_rank.at(v_p) = v_k);
                return {};
            })});
            V v_fd = V(0.42);
            V v_span = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.3)), V(0.3), V(0.8)});
            V v_tOf = formula([=](Arguments args328) mutable -> V {
                V v_p = args328[0];
                V v_k = v_rank[v_p];
                if(([&](V t)->V{return bool(t) ? V(v_k == (v_N - V(1))) : t;})(v_Pm[L"last"_k])){
                    return ((V(0.1) + v_span) + V(0.25));
                }
                return (V(0.06) + (((V(v_N > V(1)) ? (v_k / (v_N - V(1))) : V(0)) * v_span) * (v_Pm[L"last"_k] ? V(0.85) : V(1))));
            });
            V v_edges = formula([=](Arguments args329) mutable -> V {
                V v_r = args329[0];
                V v_c = args329[1];
                return list({(V(v_r == V(0)) ? V(0) : (-v_hS({(v_r - V(1)), v_c}))), (V(v_c == (v_C - V(1))) ? V(0) : v_vS({v_r, v_c})), (V(v_r == (v_R - V(1))) ? V(0) : v_hS({v_r, v_c})), (V(v_c == V(0)) ? V(0) : (-v_vS({v_r, (v_c - V(1))})))});
            });
            V v_path = formula([=](Arguments args330) mutable -> V {
                V v_cx = args330[0];
                V v_r = args330[1];
                V v_c = args330[2];
                V v_e = v_edges({v_r, v_c});
                v_jigPath({v_cx, (v_x0 + (v_c * v_pw)), (v_y0 + (v_r * v_phh)), v_pw, v_phh, v_e[V(0)], v_e[V(1)], v_e[V(2)], v_e[V(3)]});
                return {};
            });
            V v_drawContent = formula([=](Arguments ) mutable -> V {
                v_env.invoke(L"rect"_k, {(v_x0 - (v_pw * V(0.4))), (v_y0 - (v_phh * V(0.4))), (v_bw + (v_pw * V(0.8))), (v_bh + (v_phh * V(0.8))), v_plate, V(1), V(false)});
                return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, V(0)}}), v_o})});
            });
            V v_settled = list({});
            V v_moving = list({});
            for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                verifyBudget();
                for(V v_c = V(0); V(v_c < v_C); (v_c++)){
                    verifyBudget();
                    V v_p = ((v_r * v_C) + v_c);
                    V v_f = root[L"clamp"_k]({((v_lt - v_tOf({v_p})) / v_fd)});
                    V v_fo = root[L"clamp"_k]({((v_env[L"pOut"_k] * V(1.5)) - ((v_rank[v_p] / v_N) * V(0.5)))});
                    if(V(v_f <= V(0))){
                        continue;
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_fo <= V(0)) : t;})(V(v_f >= V(1)))){
                        v_settled.invoke(L"push"_k, {list({v_r, v_c})});
                    }else{
                        v_moving.invoke(L"push"_k, {list({v_r, v_c, v_f, v_fo})});
                    }
                }
            }
            V v_bb = V(nullptr);
            V v_lw = maximum({V(1), (v_u * V(0.0018))});
            if(v_settled[L"length"_k]){
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                V sourceentry332 = v_settled;
                for(V entry332 : sourceentry332.each()){
                    verifyBudget();
                    V item333 = entry332;
                    V v_r = item333[0u];
                    V v_c = item333[1u];
                    v_path({v_ctx, v_r, v_c});
                }
                v_ctx.invoke(L"clip"_k);
                (v_bb = v_drawContent({}));
                v_ctx.invoke(L"restore"_k);
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    V sourceentry334 = v_settled;
                    for(V entry334 : sourceentry334.each()){
                        verifyBudget();
                        V item335 = entry334;
                        V v_r = item335[0u];
                        V v_c = item335[1u];
                        v_path({v_ctx, v_r, v_c});
                    }
                    (v_ctx.at(L"strokeStyle"_k) = root[L"mix"_k]({v_plate, v_darkOf({v_sc}), V(0.45)}));
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.55) * v_out));
                    (v_ctx.at(L"lineWidth"_k) = v_lw);
                    v_ctx.invoke(L"stroke"_k);
                    v_ctx.invoke(L"restore"_k);
                }
            }
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V sourceentry336 = v_moving;
                for(V entry336 : sourceentry336.each()){
                    verifyBudget();
                    V item337 = entry336;
                    V v_r = item337[0u];
                    V v_c = item337[1u];
                    V v_f = item337[2u];
                    V v_fo = item337[3u];
                    V v_p = ((v_r * v_C) + v_c);
                    V v_hx = (v_x0 + ((v_c + V(0.5)) * v_pw));
                    V v_hy = (v_y0 + ((v_r + V(0.5)) * v_phh));
                    V v_ang = (root[L"r"_k]({v_s, v_p, V(4)}) * root[L"TAU"_k]);
                    V v_dist = (((V(std::hypot((v_W).number(), (v_H).number())) * V(0.45)) * v_Pm[L"spread"_k]) * (V(0.6) + (V(0.4) * root[L"r"_k]({v_s, v_p, V(5)}))));
                    V v_sx = (v_hx + (V(std::cos((v_ang).number())) * v_dist));
                    V v_sy = (v_hy + ((V(std::sin((v_ang).number())) * v_dist) * V(0.7)));
                    V v_e = (V(v_f < V(1)) ? v_E[L"outCubic"_k]({v_f}) : V(1));
                    V v_eo = v_E[L"inCubic"_k]({v_fo});
                    V v_px = ((root[L"lerp"_k]({v_sx, v_hx, v_e}) + (((v_hx - (v_W / V(2))) * v_eo) * V(1.4))) + (((V(std::cos((v_ang).number())) * v_eo) * v_dist) * V(0.5)));
                    V v_py = ((root[L"lerp"_k]({v_sy, v_hy, v_e}) + (((v_hy - (v_H / V(2))) * v_eo) * V(1.4))) + (((V(std::sin((v_ang).number())) * v_eo) * v_dist) * V(0.4)));
                    V v_rot = ((((root[L"rs"_k]({v_s, v_p, V(6)}) * V(70)) * (V(1) - v_e)) + ((root[L"rs"_k]({v_s, v_p, V(7)}) * V(50)) * v_eo)) * root[L"DEG"_k]);
                    V v_lift = ((V(1) + (V(0.08) * (V(1) - v_e))) + (V(0.06) * v_eo));
                    V v_a = ((V(1) - v_eo) * v_out);
                    if(V(v_a <= V(0.01))){
                        continue;
                    }
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {(v_px + ((v_u * V(0.012)) * v_lift)), (v_py + ((v_u * V(0.018)) * v_lift))});
                    v_ctx.invoke(L"rotate"_k, {v_rot});
                    v_ctx.invoke(L"scale"_k, {v_lift, v_lift});
                    v_ctx.invoke(L"translate"_k, {(-v_hx), (-v_hy)});
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.3) * v_a));
                    (v_ctx.at(L"fillStyle"_k) = v_darkOf({v_sc}));
                    v_ctx.invoke(L"beginPath"_k);
                    v_path({v_ctx, v_r, v_c});
                    v_ctx.invoke(L"fill"_k);
                    v_ctx.invoke(L"restore"_k);
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_px, v_py});
                    v_ctx.invoke(L"rotate"_k, {v_rot});
                    v_ctx.invoke(L"scale"_k, {v_lift, v_lift});
                    v_ctx.invoke(L"translate"_k, {(-v_hx), (-v_hy)});
                    v_ctx.invoke(L"beginPath"_k);
                    v_path({v_ctx, v_r, v_c});
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"clip"_k);
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    v_drawContent({});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    v_ctx.invoke(L"restore"_k);
                    (v_ctx.at(L"strokeStyle"_k) = root[L"mix"_k]({v_plate, v_darkOf({v_sc}), V(0.4)}));
                    (v_ctx.at(L"lineWidth"_k) = v_lw);
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    v_ctx.invoke(L"stroke"_k);
                    v_ctx.invoke(L"restore"_k);
                }
            }
            if(([&](V t)->V{return bool(t) ? V(v_N > V(1)) : t;})(v_Pm[L"last"_k])){
                V v_p = v_ord[(v_N - V(1))];
                V v_tl = ((v_lt - v_tOf({v_p})) - v_fd);
                if(([&](V t)->V{return bool(t) ? V(v_tl < V(0.35)) : t;})(V(v_tl > V(0)))){
                    V v_r = V(std::floor(((v_p / v_C)).number()));
                    V v_c = (v_p % v_C);
                    V v_k = (V(1) - (v_tl / V(0.35)));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_path({v_ctx, v_r, v_c});
                    if(V(v_env[L"pass"_k] == L"main"_v)){
                        (v_ctx.at(L"strokeStyle"_k) = (V(v_onCol({v_sc, v_plate}) == v_tc) ? v_sc[L"accent"_k] : v_tc));
                        (v_ctx.at(L"lineWidth"_k) = (maximum({V(2), (v_u * V(0.006))}) * v_k));
                        (v_ctx.at(L"globalAlpha"_k) = (v_k * v_out));
                        v_ctx.invoke(L"stroke"_k);
                    }
                    v_ctx.invoke(L"restore"_k);
                }
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({v_x0, v_y0, (v_x0 + v_bw), (v_y0 + v_bh)});})(v_bb);
        })}
    })});
    v_reg({L"shadowPlay"_v, record({
        {L"name"_k, L"影絵"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stack"_v},
        {L"fits"_k, formula([=](Arguments args338) mutable -> V {
            V v_n = args338[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.2)}, {L"blur"_k, V(1.3)}, {L"drop"_k, V(1.2)}, {L"pop"_k, V(0.6)}, {L"slice"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args339) mutable -> V {
            V v_rng = args339[0];
            V v_cut = args339[1];
            V v_st = args339[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"floor"_v, L"floor"_v, L"wall"_v})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"sweep"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1)})}, {L"sun"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args340) mutable -> V {
            V v_env = args340[0];
            V item341 = v_env;
            V v_W = item341[L"W"_k];
            V v_H = item341[L"H"_k];
            V v_sc = item341[L"sc"_k];
            V v_ctx = item341[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_dark = V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.45));
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(5) : V(9))});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.08)}});
            V v_k = root[L"clamp"_k]({(v_lt / maximum({V(0.5), v_cut[L"dur"_k]})), V(0), V(1)});
            V v_shC = (v_dark ? root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.55)}) : root[L"mix"_k]({v_darkOf({v_sc}), v_sc[L"bg"_k], V(0.25)}));
            if(V(v_Pm[L"mode"_k] == L"floor"_v)){
                V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * (v_port ? V(0.22) : V(0.3))), v_o}), (v_u * V(0.22))});
                V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
                V v_yb = (v_H * (v_port ? V(0.56) : V(0.6)));
                V v_ty = ((v_yb - (v_m[L"h"_k] / V(2))) - (v_size * V(0.04)));
                V v_fa = (v_tin({v_env, V(0), V(0.5), v_E[L"outCubic"_k]}) * v_out);
                V v_floorC = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], (v_dark ? V(0.13) : V(0.07))});
                v_env.invoke(L"rect"_k, {V(0), v_yb, v_W, (((v_H - v_yb) * v_fa) + V(2)), v_floorC, v_fa, V(false)});
                v_env.invoke(L"line"_k, {list({list({((v_W * V(0.5)) - ((v_W * V(0.5)) * v_fa)), v_yb}), list({((v_W * V(0.5)) + ((v_W * V(0.5)) * v_fa)), v_yb})}), v_sc[L"sub"_k], maximum({V(1), (v_u * V(0.002))}), V(0.6), V(false)});
                V v_phi = (((root[L"lerp"_k]({V(74), V(38), v_E[L"inOutSine"_k]({v_k})}) * (V(0.85) + (V(0.15) * v_Pm[L"sweep"_k]))) * v_Pm[L"dir"_k]) * root[L"DEG"_k]);
                if(v_Pm[L"sun"_k]){
                    V v_sr0 = (v_u * V(0.045));
                    V v_sr = (v_sr0 * v_tin({v_env, V(0.1), V(0.5), v_E[L"outBack"_k]}));
                    V v_sx = ((v_W / V(2)) - ((V(std::sin((v_phi).number())) * v_W) * V(0.4)));
                    V v_sy = ((v_yb - (v_sr0 * V(1.6))) - (((v_yb - (v_H * V(0.1))) * V(std::cos((v_phi).number()))) * V(1.1)));
                    if(V(V(std::abs(((v_sx - (v_W / V(2)))).number())) < ((v_m[L"w"_k] / V(2)) + (v_sr0 * V(2.2))))){
                        (v_sy = minimum({v_sy, ((v_ty - (v_m[L"h"_k] / V(2))) - (v_sr0 * V(2.4)))}));
                    }
                    if(V(v_sr > V(0))){
                        v_env.invoke(L"circle"_k, {v_sx, v_sy, (v_sr * V(1.9)), v_sc[L"accent"_k], V(nullptr), V(0), (V(0.12) * v_out), V(false)});
                        v_env.invoke(L"circle"_k, {v_sx, v_sy, v_sr, v_sc[L"accent"_k], V(nullptr), V(0), v_out, V(false)});
                        for(V v_i = V(0); V(v_i < V(10)); (v_i++)){
                            verifyBudget();
                            V v_a = (((v_i / V(10)) * root[L"TAU"_k]) + (v_env[L"ltb"_k] * V(0.4)));
                            v_env.invoke(L"line"_k, {list({list({(v_sx + ((V(std::cos((v_a).number())) * v_sr) * V(1.35))), (v_sy + ((V(std::sin((v_a).number())) * v_sr) * V(1.35)))}), list({(v_sx + ((V(std::cos((v_a).number())) * v_sr) * V(1.75))), (v_sy + ((V(std::sin((v_a).number())) * v_sr) * V(1.75)))})}), v_sc[L"accent"_k], maximum({V(1.5), (v_sr * V(0.1))}), (V(0.8) * v_out), V(false)});
                        }
                    }
                }
                V v_sh = root[L"clamp"_k]({(V(std::tan((v_phi).number())) * V(0.75)), (-V(1.9)), V(1.9)});
                V v_d = (V(0.3) + (V(0.3) * V(std::abs((V(std::sin((v_phi).number()))).number()))));
                V v_mS = list({V(1), V(0), v_sh, (-v_d), ((-v_sh) * v_yb), ((V(1) + v_d) * v_yb)});
                V v_base = assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_ty}, {L"mi"_k, V(0)}}), v_o});
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(-v_W), v_yb, (v_W * V(3)), (v_H * V(2))});
                    v_ctx.invoke(L"clip"_k);
                    v_drawAff({v_env, assign({record(), v_base, record({{L"color"_k, v_shC}, {L"alpha"_k, V(0.85)}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}})}), v_mS});
                    V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_yb, V(0), ((v_yb + ((v_m[L"h"_k] * v_d) * V(1.15))) + (v_size * V(0.1)))});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_floorC, V(0)})});
                    v_g.invoke(L"addColorStop"_k, {V(0.35), root[L"rgba"_k]({v_floorC, V(0)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_floorC, V(0.7)})});
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {V(0), v_yb, v_W, (v_H - v_yb)});
                    v_ctx.invoke(L"restore"_k);
                }
                return root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"color"_k, v_sc[L"fg"_k]}})})});
            }
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.6)), (v_H * (v_port ? V(0.2) : V(0.26))), v_o}), (v_u * V(0.17))});
            V v_tx = (v_W / V(2));
            V v_ty = (v_H * V(0.5));
            V v_lx = ((v_W / V(2)) + ((V(std::sin((((v_env[L"ltb"_k] * V(0.45)) + (V(v_Pm[L"dir"_k] > V(0)) ? V(0) : V(2)))).number())) * v_W) * V(0.16)));
            V v_ly = ((v_H * V(0.86)) + ((V(std::sin(((v_env[L"ltb"_k] * V(1.7))).number())) * v_H) * V(0.006)));
            V v_kS = (V(1.42) + (V(0.1) * V(std::sin(((v_env[L"ltb"_k] * V(0.6))).number()))));
            V v_flick = (V(0.92) + (V(0.08) * root[L"r"_k]({v_cut[L"seed"_k], v_env[L"step"_k], V(3)})));
            V v_la = (v_tin({v_env, V(0), V(0.5), v_E[L"outCubic"_k]}) * v_out);
            if(([&](V t)->V{return bool(t) ? V(v_la > V(0)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_lx, v_ly, V(0), v_lx, v_ly, (maximum({v_W, v_H}) * V(0.75))});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({(v_dark ? v_sc[L"accent"_k] : v_lightOf({v_sc})), (((v_dark ? V(0.2) : V(0.35)) * v_flick) * v_la)})});
                v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({(v_dark ? v_sc[L"accent"_k] : v_lightOf({v_sc})), ((v_dark ? V(0.07) : V(0.12)) * v_la)})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sc[L"bg"_k], V(0)})});
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
                v_ctx.invoke(L"restore"_k);
            }
            V v_mS = list({v_kS, V(0), V(0), v_kS, (v_lx * (V(1) - v_kS)), (v_ly * (V(1) - v_kS))});
            V v_base = assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_tx}, {L"y"_k, v_ty}, {L"mi"_k, V(0)}}), v_o});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_drawAff({v_env, assign({record(), v_base, record({{L"color"_k, v_shC}, {L"alpha"_k, ((v_dark ? V(0.9) : V(0.55)) * v_la)}, {L"blur"_k, (v_size * V(0.04))}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}})}), v_mS});
            }
            V v_fr = (v_u * V(0.02));
            v_env.invoke(L"circle"_k, {v_lx, v_ly, (v_fr * V(3.5)), v_sc[L"accent"_k], V(nullptr), V(0), ((V(0.15) * v_la) * v_flick), V(false)});
            v_env.invoke(L"poly"_k, {list({list({v_lx, (v_ly - ((v_fr * V(2.2)) * v_flick))}), list({(v_lx + (v_fr * V(0.8))), (v_ly - (v_fr * V(0.2)))}), list({v_lx, (v_ly + (v_fr * V(0.6)))}), list({(v_lx - (v_fr * V(0.8))), (v_ly - (v_fr * V(0.2)))})}), v_sc[L"accent"_k], v_la, V(false)});
            v_env.invoke(L"rect"_k, {(v_lx - (v_fr * V(0.9))), (v_ly + (v_fr * V(0.6))), (v_fr * V(1.8)), (v_fr * V(1.6)), v_sc[L"sub"_k], v_la, V(false)});
            return root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"color"_k, v_sc[L"fg"_k]}})})});
        })}
    })});
    v_reg({L"kaleido"_v, record({
        {L"name"_k, L"万華鏡"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"ring"_v},
        {L"fits"_k, formula([=](Arguments args342) mutable -> V {
            V v_n = args342[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.4)}, {L"zoom"_k, V(1.4)}, {L"spin"_k, V(1.3)}, {L"blur"_k, V(1.2)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args343) mutable -> V {
            V v_rng = args343[0];
            V v_cut = args343[1];
            V v_st = args343[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"N"_k, v_rng.invoke(L"pick"_k, {list({V(6), V(8), V(8), V(10), V(12)})})}, {L"speed"_k, ([&]()->V{V before128439=v_rng.invoke(L"range"_k, {V(4), V(10)});return before128439 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"flow"_k, v_rng.invoke(L"range"_k, {V(0.15), V(0.3)})}, {L"center"_k, v_rng.invoke(L"pick"_k, {list({L"disc"_v, L"disc"_v, L"band"_v})})}, {L"tint"_k, v_rng.invoke(L"pick"_k, {list({L"sub"_v, L"accent"_v, L"mixed"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args344) mutable -> V {
            V v_env = args344[0];
            V item345 = v_env;
            V v_W = item345[L"W"_k];
            V v_H = item345[L"H"_k];
            V v_sc = item345[L"sc"_k];
            V v_ctx = item345[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_unit = (V(v_n > V(5)) ? v_chunksK({v_t0, V(std::ceil(((v_n / V(4))).number()))})[V(0)] : v_t0);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_N = v_Pm[L"N"_k];
            V v_al = (root[L"TAU"_k] / v_N);
            V v_Rr = (V(std::hypot((v_W).number(), (v_H).number())) * V(0.56));
            V v_out = v_tout({v_env});
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.6))})});
            V v_rot0 = (((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) + ((V(1) - v_e) * V(60))) * root[L"DEG"_k]);
            V v_cols = (V(v_Pm[L"tint"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"sub"_k], v_sc[L"sub"_k]}) : (V(v_Pm[L"tint"_k] == L"mixed"_v) ? list({v_sc[L"sub"_k], v_sc[L"accent"_k], v_sc[L"sub"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"sub"_k];})(v_sc[L"accent2"_k])}) : list({v_sc[L"sub"_k], root[L"mix"_k]({v_sc[L"sub"_k], v_sc[L"bg"_k], V(0.4)})})));
            if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                V v_M = V(4);
                V v_spacing = (V(1) / v_M);
                V v_ph = ((v_env[L"ltb"_k] * v_Pm[L"flow"_k]) % v_spacing);
                for(V v_w = V(0); V(v_w < v_N); (v_w++)){
                    verifyBudget();
                    V v_a0 = (v_rot0 + (v_w * v_al));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
                    v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a0).number())) * v_Rr)), (v_cy + (V(std::sin((v_a0).number())) * v_Rr))});
                    v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos(((v_a0 + v_al)).number())) * v_Rr)), (v_cy + (V(std::sin(((v_a0 + v_al)).number())) * v_Rr))});
                    v_ctx.invoke(L"closePath"_k);
                    v_ctx.invoke(L"clip"_k);
                    v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
                    v_ctx.invoke(L"rotate"_k, {(v_a0 + (v_al / V(2)))});
                    if((v_w % V(2))){
                        v_ctx.invoke(L"scale"_k, {V(1), (-V(1))});
                    }
                    for(V v_j = V(0); V(v_j < (v_M + V(1))); (v_j++)){
                        verifyBudget();
                        V v_f = ((v_j * v_spacing) + v_ph);
                        V v_r = (v_Rr * (V(0.12) + (v_f * V(0.95))));
                        V v_sz = ((v_r * V(std::tan(((v_al / V(2))).number()))) * V(1.2));
                        V v_a = (((minimum({V(1), (v_f * V(4))}) * (V(1) - (v_f * V(0.55)))) * v_out) * v_e);
                        if(([&](V t)->V{return bool(t) ? t : V(v_sz < V(4));})(V(v_a <= V(0.02)))){
                            continue;
                        }
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_unit}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, minimum({v_sz, (v_r * V(0.5))})}, {L"x"_k, v_r}, {L"y"_k, V(0)}, {L"rot"_k, V(90)}, {L"color"_k, v_cols[((v_j + v_w) % v_cols[L"length"_k])]}, {L"alpha"_k, (v_a * V(0.5))}, {L"ghost"_k, V(false)}})});
                    }
                    v_env.invoke(L"line"_k, {list({list({(v_Rr * V(0.1)), V(0)}), list({v_Rr, V(0)})}), v_sc[L"dim"_k], V(1), ((V(0.5) * v_out) * v_e), V(false)});
                    v_ctx.invoke(L"restore"_k);
                }
            }
            V v_disc = ([&](V t)->V{return bool(t) ? V(v_n <= (v_isPort({v_env}) ? V(8) : V(9))) : t;})(V(v_Pm[L"center"_k] == L"disc"_v));
            V v_text = (v_disc ? v_brk({v_t0, (V(v_n <= V(4)) ? V(4) : V(std::ceil(((v_n / V(2))).number())))}) : v_brk({v_t0, (v_isPort({v_env}) ? V(5) : V(8))}));
            V v_o = record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}});
            V v_size;
            if(v_disc){
                V v_Rc = (minimum({v_W, v_H}) * (V(v_n > V(5)) ? V(0.36) : V(0.3)));
                (v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_Rc * V(1.55)), (v_Rc * V(1.2)), v_o}), (v_u * V(0.16))}));
                V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_lt / V(0.4))}), V(1.5)}) * (V(1) - (V(0.3) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
                v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_Rc * v_q), v_sc[L"bg"_k], V(nullptr), V(0), v_out, V(false)});
                v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_Rc * v_q), V(nullptr), v_sc[L"accent"_k], maximum({V(2), (v_u * V(0.004))}), v_out, V(false)});
                v_env.invoke(L"circle"_k, {v_cx, v_cy, ((v_Rc * v_q) * V(1.06)), V(nullptr), v_sc[L"sub"_k], V(1), (V(0.6) * v_out), V(false)});
            }else{
                (v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.26)), v_o}), (v_u * V(0.18))}));
                V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
                V v_bh = (((v_m[L"h"_k] + (v_size * V(0.6))) * v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_lt / V(0.4))})})) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                v_env.invoke(L"rect"_k, {V(0), (v_cy - (v_bh / V(2))), v_W, v_bh, v_sc[L"bg"_k], V(1), V(false)});
                v_env.invoke(L"line"_k, {list({list({V(0), (v_cy - (v_bh / V(2)))}), list({v_W, (v_cy - (v_bh / V(2)))})}), v_sc[L"accent"_k], maximum({V(2), (v_u * V(0.003))}), v_out, V(false)});
                v_env.invoke(L"line"_k, {list({list({V(0), (v_cy + (v_bh / V(2)))}), list({v_W, (v_cy + (v_bh / V(2)))})}), v_sc[L"accent"_k], maximum({V(2), (v_u * V(0.003))}), v_out, V(false)});
            }
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    V v_PIPS = list({list({}), list({list({V(0), V(0)})}), list({list({(-V(1)), (-V(1))}), list({V(1), V(1)})}), list({list({(-V(1)), (-V(1))}), list({V(0), V(0)}), list({V(1), V(1)})}), list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({(-V(1)), V(1)}), list({V(1), V(1)})}), list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(0), V(0)}), list({(-V(1)), V(1)}), list({V(1), V(1)})}), list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({(-V(1)), V(0)}), list({V(1), V(0)}), list({(-V(1)), V(1)}), list({V(1), V(1)})})});
    v_reg({L"dominoes"_v, record({
        {L"name"_k, L"ドミノ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.7)},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args346) mutable -> V {
            V v_n = args346[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"blur"_k, V(0.5)}, {L"pop"_k, V(0.6)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"stretch"_k, V(0.2)}, {L"drop"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args347) mutable -> V {
            V v_rng = args347[0];
            V v_cut = args347[1];
            V v_st = args347[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"face"_k, v_rng.invoke(L"pick"_k, {list({L"light"_v, L"light"_v, L"ink"_v})})}, {L"pips"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args348) mutable -> V {
            V v_env = args348[0];
            V item349 = v_env;
            V v_W = item349[L"W"_k];
            V v_H = item349[L"H"_k];
            V v_sc = item349[L"sc"_k];
            V v_ctx = item349[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_n = root[L"glyphCount"_k]({v_cut[L"text"_k]});
            if(V(v_n < V(1))){
                return V(nullptr);
            }
            V v_port = v_isPort({v_env});
            V v_rowsD = v_rowsOf({v_cut[L"text"_k], (v_port ? V(5) : (V(v_n <= V(7)) ? V(7) : V(std::ceil(((v_n / V(2))).number()))))});
            V v_rows = v_rowsD[L"length"_k];
            V v_per = maximum(flatten({v_rowsD.invoke(L"map"_k, {formula([&](Arguments args350) mutable -> V {
                V v_r = args350[0];
                return v_r[L"length"_k];
            })})}).items());
            V v_asp = (v_Pm[L"pips"_k] ? V(1.9) : V(1.45));
            V v_gapK = V(0.5);
            V v_w = minimum({((v_W * V(0.84)) / (v_per + ((v_per - V(1)) * v_gapK))), ((v_H * V(0.72)) / ((v_rows * v_asp) + ((v_rows - V(1)) * V(0.35)))), (v_u * V(0.2))});
            V v_h = (v_w * v_asp);
            V v_g = (v_w * v_gapK);
            V v_out = v_tout({v_env});
            V v_faceC = (V(v_Pm[L"face"_k] == L"ink"_v) ? v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})}) : root[L"mix"_k]({v_lightOf({v_sc}), v_sc[L"accent"_k], V(0.06)}));
            V v_tc = v_onCol({v_sc, v_faceC});
            V v_sideC = v_shade({v_sc, v_faceC, (-V(0.35))});
            V v_pipC = root[L"mix"_k]({v_faceC, v_tc, V(0.7)});
            V v_thick = (v_w * V(0.12));
            V v_lean = (V(std::asin((root[L"clamp"_k]({((v_g - (v_thick * V(0.2))) / v_h), V(0), V(0.95)})).number())) / root[L"DEG"_k]);
            V v_T0 = V(0.1);
            V v_dT = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.3)) / v_n), V(0.04), V(0.09)});
            V v_rise = V(0.26);
            V v_outDur = maximum({V(0.3), minimum({(v_cut[L"dur"_k] * V(0.35)), (([&](V t)->V{return bool(t) ? t : V(0.3);})(v_cut[L"outDur"_k]) + V(0.25))})});
            V v_oStart = (v_cut[L"dur"_k] - v_outDur);
            V v_bb = V(nullptr);
            V v_gi = V(0);
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                V v_row = v_rowsD[v_r];
                V v_cnt = v_row[L"length"_k];
                V v_yF = (((v_H / V(2)) + ((v_r - ((v_rows - V(1)) / V(2))) * (v_h + (v_w * V(0.35))))) + (v_h / V(2)));
                v_env.invoke(L"line"_k, {list({list({(((v_W / V(2)) - ((v_cnt * (v_w + v_g)) / V(2))) - (v_w * V(0.4))), v_yF}), list({(((v_W / V(2)) + ((v_cnt * (v_w + v_g)) / V(2))) + (v_w * V(0.4))), v_yF})}), v_sc[L"sub"_k], maximum({V(1), (v_u * V(0.0018))}), ((V(0.5) * v_tin({v_env, V(0), V(0.3)})) * v_out), V(false)});
                for(V v_j = V(0); V(v_j < v_cnt); (v_j++)){
                    verifyBudget();
                    if(V(v_row[v_j] == L" "_v)){
                        continue;
                    }
                    V v_i = (v_gi++);
                    V v_xc = ((v_W / V(2)) + ((v_j - ((v_cnt - V(1)) / V(2))) * (v_w + v_g)));
                    V v_ti = (v_T0 + (v_i * v_dT));
                    V v_fu = root[L"clamp"_k]({((v_lt - v_ti) / v_rise)});
                    V v_th = V(0);
                    V v_pivot = V(0);
                    if(V(v_fu < V(1))){
                        (v_th = ((-(V(v_j == V(0)) ? V(88) : v_lean)) * (V(1) - v_E[L"outBack"_k]({v_fu, V(1.6)}))));
                        (v_pivot = (-V(1)));
                    }
                    V v_fo = (((v_lt - v_oStart) - (v_j * V(0.05))) / V(0.3));
                    if(V(v_fo > V(0))){
                        (v_th = ((V(v_j == (v_cnt - V(1))) ? V(88) : v_lean) * v_E[L"inQuad"_k]({minimum({V(1), v_fo})})));
                        (v_pivot = V(1));
                    }
                    V v_px = (v_xc + ((v_pivot * v_w) / V(2)));
                    V v_py = v_yF;
                    V v_ca = V(std::cos(((v_th * root[L"DEG"_k])).number()));
                    V v_sa = V(std::sin(((v_th * root[L"DEG"_k])).number()));
                    V v_M = list({v_ca, v_sa, (-v_sa), v_ca, ((v_px - (((v_ca * v_pivot) * v_w) / V(2))) + V(0)), (v_py - (((v_sa * v_pivot) * v_w) / V(2)))});
                    V v_T = formula([=](Arguments args351) mutable -> V {
                        V v_x = args351[0];
                        V v_y = args351[1];
                        return list({(((v_M[V(0)] * v_x) + (v_M[V(2)] * v_y)) + v_M[V(4)]), (((v_M[V(1)] * v_x) + (v_M[V(3)] * v_y)) + v_M[V(5)])});
                    });
                    V v_vis = (root[L"clamp"_k]({(((v_lt - v_ti) + V(0.08)) / V(0.1))}) * (V(1) - v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.7)) / V(0.3))})})));
                    if(V(v_vis <= V(0))){
                        continue;
                    }
                    v_env.invoke(L"poly"_k, {list({v_T({((-v_w) / V(2)), V(0)}), v_T({(v_w / V(2)), V(0)}), v_T({((v_w / V(2)) + (v_w * V(0.1))), (v_w * V(0.04))}), v_T({(((-v_w) / V(2)) + (v_w * V(0.1))), (v_w * V(0.04))})}), v_darkOf({v_sc}), (V(0.25) * v_vis), V(false)});
                    v_env.invoke(L"poly"_k, {list({v_T({(v_w / V(2)), ((-v_h) + (v_thick * V(0.4)))}), v_T({((v_w / V(2)) + v_thick), (((-v_h) + (v_thick * V(0.4))) + (v_thick * V(0.3)))}), v_T({((v_w / V(2)) + v_thick), (v_thick * V(0.3))}), v_T({(v_w / V(2)), V(0)})}), v_sideC, v_vis, V(false)});
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"transform"_k, {v_M[V(0)], v_M[V(1)], v_M[V(2)], v_M[V(3)], v_M[V(4)], v_M[V(5)]});
                    v_env.invoke(L"rrect"_k, {((-v_w) / V(2)), (-v_h), v_w, v_h, (v_w * V(0.1)), v_faceC, v_vis, v_gIn({v_env})});
                    if(v_Pm[L"pips"_k]){
                        v_env.invoke(L"line"_k, {list({list({((-v_w) * V(0.36)), ((-v_h) * V(0.47))}), list({(v_w * V(0.36)), ((-v_h) * V(0.47))})}), root[L"mix"_k]({v_faceC, v_tc, V(0.45)}), maximum({V(1), (v_w * V(0.03))}), v_vis, V(false)});
                        V v_pn = (root[L"h"_k]({v_s, v_i, V(11)}) % V(7));
                        V v_pr = (v_w * V(0.07));
                        V sourceentry352 = v_PIPS[v_pn];
                        for(V entry352 : sourceentry352.each()){
                            verifyBudget();
                            V item353 = entry352;
                            V v_a = item353[0u];
                            V v_b = item353[1u];
                            v_env.invoke(L"circle"_k, {((v_a * v_w) * V(0.22)), (((-v_h) * V(0.235)) + ((v_b * v_w) * V(0.22))), v_pr, v_pipC, V(nullptr), V(0), v_vis, V(false)});
                        }
                    }
                    v_ctx.invoke(L"restore"_k);
                    V v_cyT = (v_Pm[L"pips"_k] ? ((-v_h) * V(0.735)) : ((-v_h) / V(2)));
                    (v_bb = v_UB({v_bb, v_drawAff({v_env, record({{L"text"_k, v_row[v_j]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_w * V(0.7))}, {L"x"_k, V(0)}, {L"y"_k, v_cyT}, {L"color"_k, v_tc}, {L"alpha"_k, v_vis}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_ti})}}), v_M})}));
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"burst"_v, record({
        {L"name"_k, L"ドカン"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"emph"_k, V(1.6)},
        {L"ae"_k, L"circle"_v},
        {L"fits"_k, formula([=](Arguments args354) mutable -> V {
            V v_n = args354[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"pop"_k, V(1.6)}, {L"zoom"_k, V(1.4)}, {L"blur"_k, V(0.5)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.3)}, {L"type"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args355) mutable -> V {
            V v_rng = args355[0];
            V v_cut = args355[1];
            V v_st = args355[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"spikes"_k, v_rng.invoke(L"int"_k, {V(13), V(19)})}, {L"sharp"_k, v_rng.invoke(L"range"_k, {V(0.66), V(0.78)})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(9)), V(9)})}, {L"lines"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"debris"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"order"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args356) mutable -> V {
            V v_env = args356[0];
            V item357 = v_env;
            V v_W = item357[L"W"_k];
            V v_H = item357[L"H"_k];
            V v_sc = item357[L"sc"_k];
            V v_ctx = item357[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(4) : V(6))});
            V v_o = record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.05)}});
            V v_rxM = (v_W * V(0.355));
            V v_ryM = minimum({(v_H * V(0.355)), (v_rxM * (v_port ? V(1.5) : V(1.1)))});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_rxM * V(1.08)), (v_ryM * V(1)), v_o}), (v_u * V(0.24))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_rx = minimum({v_rxM, (((v_m[L"w"_k] / V(2)) / V(0.54)) + (v_size * V(0.15)))});
            V v_ry = minimum({v_ryM, maximum({(((v_m[L"h"_k] / V(2)) / V(0.54)) + (v_size * V(0.15))), (v_rx * V(0.55))})});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_out = v_tout({v_env});
            V v_q = ((v_E[L"outBack"_k]({root[L"clamp"_k]({(v_lt / V(0.3))}), V(2.2)}) * (V(1) - (V(0.6) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]})))) * (V(1) + ((V(0.015) * V(std::sin(((v_env[L"ltb"_k] * V(7))).number()))) * root[L"clamp"_k]({(v_lt - V(0.3))}))));
            V v_rot = (((v_Pm[L"tilt"_k] + ((V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.3))})})) * (-V(25)))) + (v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * V(20))) * root[L"DEG"_k]);
            V v_boil = V(std::floor(((v_env[L"step"_k] / V(3))).number()));
            V v_A = v_plateCol({v_sc, (V(v_Pm[L"order"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]}))});
            V v_B = ([&](V t)->V{return bool(t) ? t : v_onCol({v_sc, v_A});})(list({v_darkOf({v_sc}), v_lightOf({v_sc}), v_sc[L"bg"_k], v_sc[L"fg"_k]}).invoke(L"find"_k, {formula([&](Arguments args358) mutable -> V {
                V v_c = args358[0];
                return ([&](V t)->V{return bool(t) ? V(v_c != v_A) : t;})(V(root[L"contrast"_k]({v_c, v_A}) >= V(2.2)));
            })}));
            V v_star = formula([=](Arguments args359) mutable -> V {
                V v_k = args359[0];
                V v_scale = args359[1];
                V v_jit = args359[2];
                V v_N = v_Pm[L"spikes"_k];
                V v_pts = list({});
                for(V v_i = V(0); V(v_i < (v_N * V(2))); (v_i++)){
                    verifyBudget();
                    V v_a = (((v_i / (v_N * V(2))) * root[L"TAU"_k]) + v_rot);
                    V v_rr = ((v_i % V(2)) ? (v_Pm[L"sharp"_k] + (root[L"rs"_k]({v_s, v_i, v_k, v_boil}) * V(0.04))) : (V(1) + (root[L"r"_k]({v_s, v_i, v_k, v_boil}) * v_jit)));
                    v_pts.invoke(L"push"_k, {list({(v_cx + ((((V(std::cos((v_a).number())) * v_rx) * v_rr) * v_scale) * v_q)), (v_cy + ((((V(std::sin((v_a).number())) * v_ry) * v_rr) * v_scale) * v_q))})});
                }
                return v_pts;
            });
            V v_ring = root[L"clamp"_k]({(v_lt / V(0.45))});
            if(V(v_ring < V(1))){
                v_env.invoke(L"circle"_k, {v_cx, v_cy, (maximum({v_rx, v_ry}) * (V(0.6) + (v_ring * V(1.1)))), V(nullptr), v_A, (maximum({V(2), (v_u * V(0.012))}) * (V(1) - v_ring)), ((V(1) - v_ring) * v_out), V(false)});
            }
            if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(v_Pm[L"lines"_k])){
                V v_L = V(28);
                for(V v_i = V(0); V(v_i < v_L); (v_i++)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_s, v_i, v_env[L"step"_k], V(9)}) < V(0.3))){
                        continue;
                    }
                    V v_a = (((v_i / v_L) * root[L"TAU"_k]) + (root[L"rs"_k]({v_s, v_i, V(8)}) * V(0.08)));
                    V v_r0 = (V(1.25) + (root[L"r"_k]({v_s, v_i, v_env[L"step"_k], V(10)}) * V(0.15)));
                    V v_r1 = ((v_r0 + V(0.2)) + (root[L"r"_k]({v_s, v_i, V(11)}) * V(0.25)));
                    v_env.invoke(L"line"_k, {list({list({(v_cx + (((V(std::cos((v_a).number())) * v_rx) * v_r0) * v_q)), (v_cy + (((V(std::sin((v_a).number())) * v_ry) * v_r0) * v_q))}), list({(v_cx + (((V(std::cos((v_a).number())) * v_rx) * v_r1) * v_q)), (v_cy + (((V(std::sin((v_a).number())) * v_ry) * v_r1) * v_q))})}), v_sc[L"sub"_k], maximum({V(1.5), (v_u * V(0.004))}), (V(0.7) * v_out), V(false)});
                }
            }
            if(([&](V t)->V{return bool(t) ? V(v_lt < V(0.9)) : t;})(v_Pm[L"debris"_k])){
                for(V v_i = V(0); V(v_i < V(12)); (v_i++)){
                    verifyBudget();
                    V v_a = (root[L"r"_k]({v_s, v_i, V(21)}) * root[L"TAU"_k]);
                    V v_sp = root[L"rr"_k]({V(0.5), V(1.1), v_s, v_i, V(22)});
                    V v_f = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.8))})});
                    V v_d = (V(1.05) + ((v_f * V(0.6)) * v_sp));
                    V v_x = (v_cx + ((V(std::cos((v_a).number())) * v_rx) * v_d));
                    V v_y = ((v_cy + ((V(std::sin((v_a).number())) * v_ry) * v_d)) + (((v_f * v_f) * v_H) * V(0.05)));
                    V v_sz = ((v_u * V(0.018)) * (V(1) - v_f));
                    V v_rr = ((root[L"r"_k]({v_s, v_i, V(23)}) * root[L"TAU"_k]) + (v_f * V(6)));
                    if(V(v_sz > V(0.5))){
                        v_env.invoke(L"poly"_k, {list({list({(v_x + (V(std::cos((v_rr).number())) * v_sz)), (v_y + (V(std::sin((v_rr).number())) * v_sz))}), list({(v_x + (V(std::cos(((v_rr + V(2.2))).number())) * v_sz)), (v_y + (V(std::sin(((v_rr + V(2.2))).number())) * v_sz))}), list({(v_x + ((V(std::cos(((v_rr + V(4.1))).number())) * v_sz) * V(0.7))), (v_y + ((V(std::sin(((v_rr + V(4.1))).number())) * v_sz) * V(0.7)))})}), ((v_i % V(2)) ? v_A : v_B), v_out, V(false)});
                    }
                }
            }
            if(V(v_q <= V(0.01))){
                return V(nullptr);
            }
            v_env.invoke(L"poly"_k, {v_star({V(1), V(1.12), V(0.22)}).invoke(L"map"_k, {formula([&](Arguments args360) mutable -> V {
                V item361 = args360[0];
                V v_x = item361[0u];
                V v_y = item361[1u];
                return list({(v_x + (v_u * V(0.012))), (v_y + (v_u * V(0.016)))});
            })}), v_darkOf({v_sc}), (V(0.3) * v_out), V(false)});
            v_env.invoke(L"poly"_k, {v_star({V(1), V(1.12), V(0.22)}), v_A, v_out, v_gIn({v_env})});
            v_env.invoke(L"poly"_k, {v_star({V(2), V(0.93), V(0.12)}), v_B, v_out, V(false)});
            v_env.invoke(L"poly"_k, {v_star({V(3), V(0.86), V(0.08)}), v_A, v_out, V(false)});
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * minimum({V(1), v_q}))}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"rot"_k, ((v_rot / root[L"DEG"_k]) * V(0.6))}, {L"color"_k, v_onCol({v_sc, v_A})}}), v_o})});
        })}
    })});
    v_reg({L"fisheye"_v, record({
        {L"name"_k, L"魚眼レンズ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"portrait"_k, V(0.7)},
        {L"ae"_k, L"mixed"_v},
        {L"fits"_k, formula([=](Arguments args362) mutable -> V {
            V v_n = args362[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.4)}, {L"blur"_k, V(1.2)}, {L"pop"_k, V(1)}, {L"slice"_k, V(0.4)}, {L"wipe"_k, V(0.6)}, {L"type"_k, V(0.8)}})},
        {L"plan"_k, formula([=](Arguments args363) mutable -> V {
            V v_rng = args363[0];
            V v_cut = args363[1];
            V v_st = args363[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"sweep"_v, L"sweep"_v, L"pingpong"_v})})}, {L"glass"_k, v_rng.invoke(L"pick"_k, {list({L"lens"_v, L"lens"_v, L"grid"_v, L"none"_v})})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1.1)})}});
        })},
        {L"render"_k, formula([=](Arguments args364) mutable -> V {
            V v_env = args364[0];
            V item365 = v_env;
            V v_W = item365[L"W"_k];
            V v_H = item365[L"H"_k];
            V v_sc = item365[L"sc"_k];
            V v_ctx = item365[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_rowsT = (V(v_n > (v_port ? V(6) : V(10))) ? v_chunksK({v_t0, (v_port ? V(std::ceil(((v_n / V(6))).number())) : V(2))}) : list({v_t0}));
            V v_nR = v_rowsT[L"length"_k];
            V v_A = v_Pm[L"amp"_k];
            V v_s0 = (v_u * V(0.16));
            V sourceentry366 = v_rowsT;
            for(V entry366 : sourceentry366.each()){
                verifyBudget();
                V v_r = entry366;
                V v_a = V(0);
                V sourceentry367 = v_r;
                for(V entry367 : sourceentry367.each()){
                    verifyBudget();
                    V v_ch = entry367;
                    (v_a += v_adv({v_Pm[L"font"_k], v_ch}));
                }
                (v_s0 = minimum({v_s0, ((v_W * V(0.84)) / (v_a + (v_A * V(1.6))))}));
            }
            (v_s0 = minimum({v_s0, ((v_H * V(0.6)) / (v_nR * (V(1.4) + (v_A * V(0.5)))))}));
            V v_sig = (v_s0 * V(1.25));
            V v_out = v_tout({v_env});
            V v_T = root[L"clamp"_k]({((v_lt - V(0.2)) / maximum({V(0.4), (v_cut[L"dur"_k] - V(0.5))}))});
            V v_lensIn = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.4))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_bb = V(nullptr);
            V v_lensPos = V(nullptr);
            v_rowsT.invoke(L"forEach"_k, {formula([&](Arguments args368) mutable -> V {
                V v_row = args368[0];
                V v_ri = args368[1];
                V v_chars = flatten({v_row});
                V v_base = v_chars.invoke(L"map"_k, {formula([&](Arguments args369) mutable -> V {
                    V v_ch = args369[0];
                    return (v_adv({v_Pm[L"font"_k], v_ch}) * v_s0);
                })});
                V v_tot0 = v_base.invoke(L"reduce"_k, {formula([&](Arguments args370) mutable -> V {
                    V v_a = args370[0];
                    V v_b = args370[1];
                    return (v_a + v_b);
                }), V(0)});
                V v_cy = ((v_H / V(2)) + (((v_ri - ((v_nR - V(1)) / V(2))) * v_s0) * (V(1.35) + (v_A * V(0.55)))));
                V v_xL = ((v_W / V(2)) - (v_tot0 / V(2)));
                V v_lx;
                if(V(v_Pm[L"mode"_k] == L"sweep"_v)){
                    V v_f = ((v_T * v_nR) - v_ri);
                    (v_lx = (([&](V t)->V{return bool(t) ? t : V(v_f > V(1));})(V(v_f < V(0))) ? V(nullptr) : ((v_xL - v_sig) + ((v_tot0 + (v_sig * V(2))) * v_E[L"inOutSine"_k]({v_f})))));
                }else{
                    (v_lx = (v_xL + (v_tot0 * (V(0.5) - (V(0.5) * V(std::cos((((v_env[L"ltb"_k] * V(1.6)) + (v_ri * V(1.3)))).number())))))));
                }
                V v_acc = V(0);
                V v_sc0 = v_base.invoke(L"map"_k, {formula([&](Arguments args371) mutable -> V {
                    V v_w = args371[0];
                    V v_i = args371[1];
                    V v_x = ((v_xL + v_acc) + (v_w / V(2)));
                    (v_acc += v_w);
                    return (V(!(v_lx).present()) ? V(1) : (V(1) + ((v_A * v_lensIn) * V(std::exp(((-V(std::pow((((v_x - v_lx) / v_sig)).number(), (V(2)).number())))).number())))));
                })});
                V v_widths = v_base.invoke(L"map"_k, {formula([&](Arguments args372) mutable -> V {
                    V v_w = args372[0];
                    V v_i = args372[1];
                    return (v_w * v_sc0[v_i]);
                })});
                V v_tot = v_widths.invoke(L"reduce"_k, {formula([&](Arguments args373) mutable -> V {
                    V v_a = args373[0];
                    V v_b = args373[1];
                    return (v_a + v_b);
                }), V(0)});
                V v_x = ((v_W / V(2)) - (v_tot / V(2)));
                if(V((v_lx).present())){
                    V v_acc2 = V(0);
                    V v_best = V(0);
                    V v_bw = V(0);
                    v_base.invoke(L"forEach"_k, {formula([&](Arguments args374) mutable -> V {
                        V v_w = args374[0];
                        V v_i = args374[1];
                        if(V(v_sc0[v_i] > v_bw)){
                            (v_bw = v_sc0[v_i]);
                            (v_best = v_i);
                        }
                        return {};
                    })});
                    v_widths.invoke(L"forEach"_k, {formula([&](Arguments args375) mutable -> V {
                        V v_w = args375[0];
                        V v_i = args375[1];
                        if(V(v_i < v_best)){
                            (v_acc2 += v_w);
                        }
                        return {};
                    })});
                    (v_lensPos = record({{L"x"_k, ((v_x + v_acc2) + (v_widths[v_best] / V(2)))}, {L"y"_k, v_cy}, {L"r"_k, ((v_s0 * (V(0.5) + (V(0.5) * v_bw))) * V(0.95))}, {L"k"_k, v_bw}}));
                }
                v_chars.invoke(L"forEach"_k, {formula([&](Arguments args376) mutable -> V {
                    V v_ch = args376[0];
                    V v_i = args376[1];
                    V v_w = v_widths[v_i];
                    V v_gx = (v_x + (v_w / V(2)));
                    (v_x += v_w);
                    if(V(v_ch == L" "_v)){
                        return V{};
                    }
                    V v_k = v_sc0[v_i];
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_s0 * v_k)}, {L"x"_k, v_gx}, {L"y"_k, v_cy}, {L"color"_k, (V(v_k > V(1.35)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"mi"_k, ((v_ri * V(3)) + (v_i * V(0.5)))}})})}));
                    return {};
                })});
                if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(([&](V t)->V{return bool(t) ? V((v_lx).present()) : t;})(V(v_Pm[L"glass"_k] == L"grid"_v)))){
                    V v_g = (v_s0 * V(0.5));
                    V v_lw = maximum({V(1), (v_u * V(0.0012))});
                    V v_warp = formula([=](Arguments args377) mutable -> V {
                        V v_px = args377[0];
                        V v_py = args377[1];
                        V v_dx = (v_px - v_lx);
                        V v_dy = (v_py - v_cy);
                        V v_rr = V(std::hypot((v_dx).number(), (v_dy).number()));
                        V v_f = (V(1) + (((V(0.9) * v_A) * v_lensIn) * V(std::exp(((-V(std::pow(((v_rr / (v_sig * V(1.4)))).number(), (V(2)).number())))).number()))));
                        return list({(v_lx + (v_dx * v_f)), (v_cy + (v_dy * v_f))});
                    });
                    for(V v_k = (-V(3)); V(v_k <= V(3)); (v_k++)){
                        verifyBudget();
                        V v_pts = list({});
                        for(V v_q = (-V(12)); V(v_q <= V(12)); (v_q++)){
                            verifyBudget();
                            v_pts.invoke(L"push"_k, {v_warp({(v_lx + ((v_q * v_g) * V(0.5))), (v_cy + (v_k * v_g))})});
                        }
                        v_env.invoke(L"line"_k, {v_pts, v_sc[L"sub"_k], v_lw, ((V(0.35) * v_out) * v_lensIn), V(false)});
                    }
                    for(V v_k = (-V(6)); V(v_k <= V(6)); (v_k++)){
                        verifyBudget();
                        V v_pts = list({});
                        for(V v_q = (-V(6)); V(v_q <= V(6)); (v_q++)){
                            verifyBudget();
                            v_pts.invoke(L"push"_k, {v_warp({(v_lx + (v_k * v_g)), (v_cy + ((v_q * v_g) * V(0.5)))})});
                        }
                        v_env.invoke(L"line"_k, {v_pts, v_sc[L"sub"_k], v_lw, ((V(0.35) * v_out) * v_lensIn), V(false)});
                    }
                }
                return {};
            })});
            if(([&](V t)->V{return bool(t) ? V(v_lensIn > V(0.01)) : t;})(([&](V t)->V{return bool(t) ? v_lensPos : t;})(V(v_Pm[L"glass"_k] == L"lens"_v)))){
                V item378 = v_lensPos;
                V v_x = item378[L"x"_k];
                V v_y = item378[L"y"_k];
                V v_R = maximum({(v_lensPos[L"r"_k] * V(1.25)), (v_s0 * V(1.05))});
                V v_lw = maximum({V(2), (v_u * V(0.005))});
                v_env.invoke(L"circle"_k, {v_x, v_y, v_R, v_lightOf({v_sc}), V(nullptr), V(0), (V(0.06) * v_lensIn), V(false)});
                v_env.invoke(L"circle"_k, {v_x, v_y, v_R, V(nullptr), v_sc[L"sub"_k], v_lw, v_lensIn, V(false)});
                v_env.invoke(L"arc"_k, {v_x, v_y, (v_R * V(0.8)), V(200), V(250), v_lightOf({v_sc}), (v_lw * V(0.8)), (V(0.7) * v_lensIn), V(false)});
                V v_a = (V(50) * root[L"DEG"_k]);
                v_env.invoke(L"line"_k, {list({list({(v_x + (V(std::cos((v_a).number())) * v_R)), (v_y + (V(std::sin((v_a).number())) * v_R))}), list({(v_x + ((V(std::cos((v_a).number())) * v_R) * V(1.75))), (v_y + ((V(std::sin((v_a).number())) * v_R) * V(1.75)))})}), v_sc[L"sub"_k], (v_lw * V(2.6)), v_lensIn, V(false)});
            }
            return v_bb;
        })}
    })});
    v_reg({L"wall"_v, record({
        {L"name"_k, L"壁面パース"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"busy"_k, V(true)},
        {L"portrait"_k, V(0.6)},
        {L"ae"_k, L"diag"_v},
        {L"fits"_k, formula([=](Arguments args379) mutable -> V {
            V v_n = args379[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"blur"_k, V(1.2)}, {L"wipe"_k, V(1)}, {L"slice"_k, V(0.5)}, {L"pop"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args380) mutable -> V {
            V v_rng = args380[0];
            V v_cut = args380[1];
            V v_st = args380[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"yaw"_k, v_rng.invoke(L"range"_k, {V(36), V(46)})}, {L"orbit"_k, v_rng.invoke(L"range"_k, {V(8), V(14)})}, {L"stripe"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"eye"_k, v_rng.invoke(L"range"_k, {(-V(0.06)), V(0.06)})}, {L"tone"_k, v_rng.invoke(L"pick"_k, {list({L"plate"_v, L"plain"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args381) mutable -> V {
            V v_env = args381[0];
            V item382 = v_env;
            V v_W = item382[L"W"_k];
            V v_H = item382[L"H"_k];
            V v_sc = item382[L"sc"_k];
            V v_ctx = item382[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_side = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"side"_k]);
            V v_out = v_tout({v_env});
            V v_f = (maximum({v_W, v_H}) * V(1.05));
            V v_D = v_f;
            V v_a0 = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.9))})});
            V v_yaw = ((((v_Pm[L"yaw"_k] + (((V(1) - v_a0) * v_Pm[L"orbit"_k]) * V(2.2))) + ((V(std::sin(((v_env[L"ltb"_k] * V(0.35))).number())) * v_Pm[L"orbit"_k]) * V(0.15))) + ((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * v_Pm[L"orbit"_k]) * V(1.5))) * root[L"DEG"_k]);
            V v_dL = list({(v_side * V(std::sin((v_yaw).number()))), V(std::cos((v_yaw).number()))});
            V v_dO = list({((-v_side) * V(std::cos((v_yaw).number()))), V(std::sin((v_yaw).number()))});
            V v_ccx = ((v_W / V(2)) - ((v_side * v_W) * (v_port ? V(0.3) : V(0.22))));
            V v_ccy = (v_H * (V(0.5) + v_Pm[L"eye"_k]));
            V v_P = formula([=](Arguments args383) mutable -> V {
                V v_X = args383[0];
                V v_Y = args383[1];
                V v_Z = args383[2];
                return list({(v_ccx + ((v_f * v_X) / v_Z)), (v_ccy + ((v_f * v_Y) / v_Z))});
            });
            V v_Ht = (v_H * (v_port ? V(0.26) : V(0.4)));
            V v_Hb = (v_H * (v_port ? V(0.2) : V(0.34)));
            V v_LL = (v_D * (v_port ? V(1.5) : V(1.15)));
            V v_LO = (v_D * V(1.2));
            V v_at = formula([=](Arguments args384) mutable -> V {
                V v_d = args384[0];
                V v_s = args384[1];
                V v_Y = args384[2];
                return list({(v_d[V(0)] * v_s), v_Y, (v_D + (v_d[V(1)] * v_s))});
            });
            V v_face = formula([=](Arguments args385) mutable -> V {
                V v_d = args385[0];
                V v_L = args385[1];
                V v_y0 = args385[2];
                V v_y1 = args385[3];
                return list({v_P.run(flatten({v_at({v_d, V(0), v_y0})}).items()), v_P.run(flatten({v_at({v_d, v_L, v_y0})}).items()), v_P.run(flatten({v_at({v_d, v_L, v_y1})}).items()), v_P.run(flatten({v_at({v_d, V(0), v_y1})}).items())});
            });
            V v_wa = (v_tin({v_env, V(0), V(0.5), v_E[L"outCubic"_k]}) * v_out);
            V v_plate = (V(v_Pm[L"tone"_k] == L"plate"_v) ? v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})}) : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.5)) ? V(0.1) : V(0.07))}));
            V v_litW = v_shade({v_sc, v_plate, V(0.06)});
            V v_dimW = v_shade({v_sc, v_plate, (-V(0.3))});
            V v_tc = (V(v_Pm[L"tone"_k] == L"plate"_v) ? v_onCol({v_sc, v_plate}) : v_sc[L"fg"_k]);
            v_env.invoke(L"rect"_k, {V(0), v_ccy, v_W, (v_H - v_ccy), root[L"mix"_k]({v_sc[L"bg"_k], v_darkOf({v_sc}), V(0.35)}), (V(0.5) * v_wa), V(false)});
            v_env.invoke(L"line"_k, {list({list({V(0), v_ccy}), list({v_W, v_ccy})}), v_sc[L"sub"_k], V(1), (V(0.25) * v_wa), V(false)});
            v_env.invoke(L"poly"_k, {v_face({v_dO, (v_LO * v_wa), (-v_Ht), v_Hb}), v_dimW, v_out, V(false)});
            v_env.invoke(L"poly"_k, {v_face({v_dL, (v_LL * v_wa), (-v_Ht), v_Hb}), v_litW, v_out, V(false)});
            V v_lw = maximum({V(1), (v_u * V(0.0016))});
            v_env.invoke(L"line"_k, {list({v_P({V(0), (-v_Ht), v_D}), v_P({V(0), v_Hb, v_D})}), root[L"mix"_k]({v_litW, v_darkOf({v_sc}), V(0.3)}), (v_lw * V(1.5)), v_out, V(false)});
            if(v_Pm[L"stripe"_k]){
                V sourceentry386 = list({list({v_dL, v_LL}), list({v_dO, v_LO})});
                for(V entry386 : sourceentry386.each()){
                    verifyBudget();
                    V item387 = entry386;
                    V v_d = item387[0u];
                    V v_L = item387[1u];
                    v_env.invoke(L"poly"_k, {v_face({v_d, (v_L * v_wa), (v_Hb * V(0.55)), (v_Hb * V(0.72))}), v_sc[L"accent"_k], (V(0.9) * v_out), V(false)});
                }
            }
            V v_glyphM = formula([=](Arguments args388) mutable -> V {
                V v_d = args388[0];
                V v_s = args388[1];
                V v_Y = args388[2];
                V v_flip = args388[3];
                V v_p0 = v_P.run(flatten({v_at({v_d, v_s, v_Y})}).items());
                V v_e = V(1);
                V v_p1 = v_P.run(flatten({v_at({v_d, (v_s + (v_e * (v_flip ? (-V(1)) : V(1)))), v_Y})}).items());
                V v_p2 = v_P.run(flatten({v_at({v_d, v_s, (v_Y + v_e)})}).items());
                return list({(v_p1[V(0)] - v_p0[V(0)]), (v_p1[V(1)] - v_p0[V(1)]), (v_p2[V(0)] - v_p0[V(0)]), (v_p2[V(1)] - v_p0[V(1)]), v_p0[V(0)], v_p0[V(1)]});
            });
            V v_posOn = formula([=](Arguments args389) mutable -> V {
                V v_d = args389[0];
                V v_L = args389[1];
                V v_u = args389[2];
                V v_tot = args389[3];
                V v_m0 = args389[4];
                return (V(v_d[V(0)] >= V(0)) ? (v_m0 + v_u) : ((v_m0 + v_tot) - v_u));
            });
            V v_oc = v_flat({([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])});
            V v_rowsO = (v_port ? V(3) : V(4));
            V v_fsO = (v_Ht * V(0.12));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_fo = v_bodyF({v_env});
                V v_chars = flatten({((((v_oc + L"　・　"_v) + v_oc) + L"　・　"_v) + v_oc)}).invoke(L"slice"_k, {V(0), V(40)});
                V v_ads = v_chars.invoke(L"map"_k, {formula([&](Arguments args390) mutable -> V {
                    V v_ch = args390[0];
                    return ((v_adv({v_fo, v_ch}) * v_fsO) * V(1.1));
                })});
                V v_tot = V(0);
                V v_cnt = V(0);
                V sourceentry391 = v_ads;
                for(V entry391 : sourceentry391.each()){
                    verifyBudget();
                    V v_a = entry391;
                    if(V((v_tot + v_a) > (v_LO * V(0.86)))){
                        break;
                    }
                    (v_tot += v_a);
                    (v_cnt++);
                }
                for(V v_r = V(0); V(v_r < v_rowsO); (v_r++)){
                    verifyBudget();
                    V v_Y = (((-v_Ht) * V(0.72)) + ((v_r * v_fsO) * V(1.9)));
                    V v_uu = V(0);
                    for(V v_i = V(0); V(v_i < v_cnt); (v_i++)){
                        verifyBudget();
                        V v_ch = v_chars[v_i];
                        V v_a = v_ads[v_i];
                        V v_mid = (v_uu + (v_a / V(2)));
                        (v_uu += v_a);
                        if(([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v))){
                            continue;
                        }
                        v_drawAffPlain({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_fo}, {L"size"_k, v_fsO}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, root[L"mix"_k]({v_dimW, v_onCol({v_sc, v_dimW}), V(0.55)})}, {L"alpha"_k, (v_wa * root[L"clamp"_k]({(((v_lt - V(0.2)) - (v_r * V(0.08))) / V(0.3))}))}, {L"ghost"_k, V(false)}}), v_glyphM({v_dO, v_posOn({v_dO, v_LO, v_mid, v_tot, (v_LO * V(0.07))}), v_Y, V(v_dO[V(0)] < V(0))})});
                    }
                }
            }
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_lines = (V(v_n > (v_port ? V(5) : V(8))) ? v_chunksK({v_t0, (v_port ? V(std::ceil(((v_n / V(5))).number())) : V(2))}) : list({v_t0}));
            V v_nl = v_lines[L"length"_k];
            V v_g = (((v_Ht + (v_Hb * V(0.5))) * V(0.62)) / (v_nl * V(1.15)));
            V sourceentry392 = v_lines;
            for(V entry392 : sourceentry392.each()){
                verifyBudget();
                V v_l = entry392;
                V v_a = V(0);
                V sourceentry393 = v_l;
                for(V entry393 : sourceentry393.each()){
                    verifyBudget();
                    V v_ch = entry393;
                    (v_a += (v_adv({v_Pm[L"font"_k], v_ch}) * V(1.04)));
                }
                (v_g = minimum({v_g, ((v_LL * V(0.86)) / maximum({V(1), v_a}))}));
            }
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args394) mutable -> V {
                V v_l = args394[0];
                V v_li = args394[1];
                V v_Y = (((-v_Ht) * V(0.25)) + (((v_li - ((v_nl - V(1)) / V(2))) * v_g) * V(1.15)));
                V v_chars = flatten({v_l});
                V v_ads = v_chars.invoke(L"map"_k, {formula([&](Arguments args395) mutable -> V {
                    V v_ch = args395[0];
                    return ((v_adv({v_Pm[L"font"_k], v_ch}) * v_g) * V(1.04));
                })});
                V v_tot = v_ads.invoke(L"reduce"_k, {formula([&](Arguments args396) mutable -> V {
                    V v_x = args396[0];
                    V v_y = args396[1];
                    return (v_x + v_y);
                }), V(0)});
                V v_uu = V(0);
                v_chars.invoke(L"forEach"_k, {formula([&](Arguments args397) mutable -> V {
                    V v_ch = args397[0];
                    V v_i = args397[1];
                    V v_a = v_ads[v_i];
                    V v_mid = (v_uu + (v_a / V(2)));
                    (v_uu += v_a);
                    if(V(v_ch == L" "_v)){
                        return V{};
                    }
                    V v_sp = v_posOn({v_dL, v_LL, v_mid, v_tot, (v_LL * V(0.07))});
                    if(V(v_sp > (v_LL * v_wa))){
                        return V{};
                    }
                    (v_bb = v_UB({v_bb, v_drawAff({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_g}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_tc}, {L"noHold"_k, V(true)}, {L"mi"_k, ((v_li * V(3)) + (v_i * V(0.6)))}}), v_glyphM({v_dL, v_sp, v_Y, V(v_dL[V(0)] < V(0))})})}));
                    return {};
                })});
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"origami"_v, record({
        {L"name"_k, L"折り紙"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"ae"_k, L"circle"_v},
        {L"fits"_k, formula([=](Arguments args398) mutable -> V {
            V v_n = args398[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2.5)}, {L"blur"_k, V(0.8)}, {L"pop"_k, V(0.6)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args399) mutable -> V {
            V v_rng = args399[0];
            V v_cut = args399[1];
            V v_st = args399[2];
            V v_port = V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"mode"_k, (([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.6)}) : t;})(([&](V t)->V{return bool(t) ? V(v_cut[L"n"_k] > V(6)) : t;})(V(!v_port))) ? L"gate"_v : v_rng.invoke(L"pick"_k, {list({L"blintz"_v, L"blintz"_v, L"gate"_v})}))}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"ink"_v})})}, {L"order"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}});
        })},
        {L"render"_k, formula([=](Arguments args400) mutable -> V {
            V v_env = args400[0];
            V item401 = v_env;
            V v_W = item401[L"W"_k];
            V v_H = item401[L"H"_k];
            V v_sc = item401[L"sc"_k];
            V v_ctx = item401[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_paper0 = v_lightOf({v_sc});
            V v_back = ([&](V t)->V{return bool(t) ? t : v_darkOf({v_sc});})((V(v_Pm[L"col"_k] == L"ink"_v) ? list({v_sc[L"accent2"_k], v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k]})).invoke(L"find"_k, {formula([&](Arguments args402) mutable -> V {
                V v_c = args402[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.3)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_paper0}) >= V(1.5)) : t;})(v_c));
            })}));
            V v_paper = root[L"mix"_k]({v_paper0, v_back, V(0.05)});
            V v_tc = (V(v_onCol({v_sc, v_paper}) == v_paper) ? v_darkOf({v_sc}) : (V(root[L"contrast"_k]({v_darkOf({v_sc}), v_paper}) > V(3)) ? v_darkOf({v_sc}) : v_onCol({v_sc, v_paper})));
            V v_crease = root[L"mix"_k]({v_paper, v_darkOf({v_sc}), V(0.22)});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_fl = V(0.36);
            V v_st = V(0.13);
            V v_outF = root[L"clamp"_k]({(v_env[L"pOut"_k] * V(1.3))});
            V v_flapAng = formula([=](Arguments args403) mutable -> V {
                V v_k = args403[0];
                V v_tin0 = (V(0.1) + (v_k * v_st));
                V v_tout0 = (v_k * V(0.12));
                V v_p = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - v_tin0) / v_fl)})}) * V(166));
                if(V(v_outF > V(0))){
                    (v_p = minimum({v_p, (V(166) * (V(1) - v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_outF - (v_tout0 * V(0.8))) / V(0.6))})})))}));
                }
                return (v_p * root[L"DEG"_k]);
            });
            V v_shrink = (V(1) - v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.75)) / V(0.25))})}));
            V v_text0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_text0});
            V v_bb = V(nullptr);
            if(([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_Pm[L"mode"_k] == L"gate"_v))){
                V v_text = v_brk({v_text0, V(9)});
                V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.12)}});
                V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.66)), (v_H * V(0.4)), v_o}), (v_u * V(0.2))});
                V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
                V v_sw = (minimum({(v_W * V(0.86)), (v_m[L"w"_k] + (v_size * V(1.6)))}) * v_shrink);
                V v_sh = (minimum({(v_H * V(0.72)), (v_m[L"h"_k] + (v_size * V(1.4)))}) * v_shrink);
                if(V(v_sw < V(2))){
                    return V(nullptr);
                }
                V v_x0 = (v_cx - (v_sw / V(2)));
                V v_y0 = (v_cy - (v_sh / V(2)));
                v_env.invoke(L"rect"_k, {(v_x0 + (v_u * V(0.012))), (v_y0 + (v_u * V(0.018))), v_sw, v_sh, v_darkOf({v_sc}), (V(0.3) * v_out), V(false)});
                v_env.invoke(L"rect"_k, {v_x0, v_y0, v_sw, v_sh, v_paper, v_out, v_gIn({v_env})});
                v_env.invoke(L"line"_k, {list({list({(v_x0 + (v_sw / V(4))), v_y0}), list({(v_x0 + (v_sw / V(4))), (v_y0 + v_sh)})}), v_crease, V(1), (V(0.8) * v_out), V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_x0 + ((v_sw * V(3)) / V(4))), v_y0}), list({(v_x0 + ((v_sw * V(3)) / V(4))), (v_y0 + v_sh)})}), v_crease, V(1), (V(0.8) * v_out), V(false)});
                V v_drawGate = formula([=](Arguments args404) mutable -> V {
                    V v_under = args404[0];
                    for(V v_k = V(0); V(v_k < V(2)); (v_k++)){
                        verifyBudget();
                        V v_ph = v_flapAng({v_k});
                        V v_c = V(std::cos((v_ph).number()));
                        if(V(V(v_c < V(0)) != v_under)){
                            continue;
                        }
                        V v_hx = (v_k ? (v_x0 + ((v_sw * V(3)) / V(4))) : (v_x0 + (v_sw / V(4))));
                        V v_dir = (v_k ? (-V(1)) : V(1));
                        V v_ex = (v_hx + (((v_dir * v_sw) / V(4)) * v_c));
                        V v_skew = ((V(std::sin((v_ph).number())) * v_sh) * V(0.05));
                        V v_pts = list({list({v_hx, v_y0}), list({v_ex, (v_y0 - v_skew)}), list({v_ex, ((v_y0 + v_sh) + v_skew)}), list({v_hx, (v_y0 + v_sh)})});
                        V v_col = (V(v_c > V(0)) ? v_shade({v_sc, v_back, ((-V(0.25)) * (V(1) - v_c))}) : v_shade({v_sc, v_paper, (((v_k ? (-V(0.09)) : V(0.03)) * (-v_c)) - (V(0.35) * (V(1) + v_c)))}));
                        v_env.invoke(L"poly"_k, {v_pts, v_col, v_out, V(false)});
                        if(V(v_c > V(0))){
                            v_env.invoke(L"line"_k, {list({list({v_ex, (v_y0 - v_skew)}), list({v_ex, ((v_y0 + v_sh) + v_skew)})}), v_shade({v_sc, v_back, V(0.25)}), V(1.5), v_out, V(false)});
                        }else{
                            v_env.invoke(L"line"_k, {list({list({v_hx, v_y0}), list({v_hx, (v_y0 + v_sh)})}), v_crease, V(1), v_out, V(false)});
                        }
                    }
                    return {};
                });
                v_drawGate({V(true)});
                (v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * v_shrink)}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.15)})}}), v_o})}));
                v_drawGate({V(false)});
                return ([&](V t)->V{return bool(t) ? t : v_box({v_x0, v_y0, (v_x0 + v_sw), (v_y0 + v_sh)});})(v_bb);
            }
            V v_S = (minimum({(v_W * V(0.84)), (v_H * V(0.84)), (v_u * V(0.95))}) * v_shrink);
            if(V(v_S < V(2))){
                return V(nullptr);
            }
            V v_R = (v_S / V(2));
            V v_C = list({list({v_cx, (v_cy - v_R)}), list({(v_cx + v_R), v_cy}), list({v_cx, (v_cy + v_R)}), list({(v_cx - v_R), v_cy})});
            V v_M = v_C.invoke(L"map"_k, {formula([&](Arguments args405) mutable -> V {
                V v_p = args405[0];
                V v_i = args405[1];
                return list({((v_p[V(0)] + v_C[((v_i + V(1)) % V(4))][V(0)]) / V(2)), ((v_p[V(1)] + v_C[((v_i + V(1)) % V(4))][V(1)]) / V(2))});
            })});
            v_env.invoke(L"poly"_k, {v_C.invoke(L"map"_k, {formula([&](Arguments args406) mutable -> V {
                V item407 = args406[0];
                V v_x = item407[0u];
                V v_y = item407[1u];
                return list({(v_x + (v_u * V(0.012))), (v_y + (v_u * V(0.018)))});
            })}), v_darkOf({v_sc}), (V(0.3) * v_out), V(false)});
            v_env.invoke(L"poly"_k, {v_C, v_paper, v_out, v_gIn({v_env})});
            for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                verifyBudget();
                v_env.invoke(L"line"_k, {list({v_M[v_i], v_M[((v_i + V(1)) % V(4))]}), v_crease, V(1), (V(0.8) * v_out), V(false)});
            }
            v_env.invoke(L"line"_k, {list({v_C[V(0)], v_C[V(2)]}), v_crease, V(1), (V(0.35) * v_out), V(false)});
            v_env.invoke(L"line"_k, {list({v_C[V(1)], v_C[V(3)]}), v_crease, V(1), (V(0.35) * v_out), V(false)});
            V v_text = (V(v_n <= V(4)) ? v_text0 : v_brk({v_text0, (V(v_n <= V(9)) ? V(std::ceil(((v_n / V(2))).number())) : V(std::ceil(((v_n / V(3))).number())))}));
            V v_o = record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.08)}});
            V v_inner = (v_R * V(0.94));
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_inner * V(0.84)), (v_inner * V(0.84)), v_o}), (v_u * V(0.2))});
            V v_drawFlaps = formula([=](Arguments args408) mutable -> V {
                V v_under = args408[0];
                for(V v_q = V(0); V(v_q < V(4)); (v_q++)){
                    verifyBudget();
                    V v_k = ((v_q + v_Pm[L"order"_k]) % V(4));
                    V v_ph = v_flapAng({v_q});
                    V v_c = V(std::cos((v_ph).number()));
                    if(V(V(v_c < V(0)) != v_under)){
                        continue;
                    }
                    V v_a = v_M[((v_k + V(3)) % V(4))];
                    V v_b = v_M[v_k];
                    V v_hm = list({((v_a[V(0)] + v_b[V(0)]) / V(2)), ((v_a[V(1)] + v_b[V(1)]) / V(2))});
                    V v_apex = list({(v_hm[V(0)] + ((v_cx - v_hm[V(0)]) * v_c)), (v_hm[V(1)] + ((v_cy - v_hm[V(1)]) * v_c))});
                    V v_lk = list({V(0.04), (-V(0.1)), (-V(0.05)), V(0.02)})[v_k];
                    V v_col = (V(v_c > V(0)) ? v_shade({v_sc, v_back, ((-V(0.3)) * (V(1) - v_c))}) : v_shade({v_sc, v_paper, ((v_lk * (-v_c)) - (V(0.32) * (V(1) + v_c)))}));
                    v_env.invoke(L"poly"_k, {list({v_a, v_b, v_apex}), v_col, v_out, V(false)});
                    if(V(v_c > (-V(0.95)))){
                        v_env.invoke(L"line"_k, {list({v_a, v_apex, v_b}), (V(v_c > V(0)) ? v_shade({v_sc, v_back, V(0.2)}) : v_crease), V(1), v_out, V(false)});
                    }else{
                        v_env.invoke(L"line"_k, {list({v_a, v_b}), v_crease, V(1), v_out, V(false)});
                    }
                }
                return {};
            });
            v_drawFlaps({V(true)});
            (v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * v_shrink)}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.12)})}}), v_o})}));
            v_drawFlaps({V(false)});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_cx - v_R), (v_cy - v_R), (v_cx + v_R), (v_cy + v_R)});})(v_bb);
        })}
    })});
    v_reg({L"zipper"_v, record({
        {L"name"_k, L"ジッパー"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"center"_v},
        {L"portrait"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args409) mutable -> V {
            V v_n = args409[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2)}, {L"blur"_k, V(1)}, {L"pop"_k, V(0.8)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args410) mutable -> V {
            V v_rng = args410[0];
            V v_cut = args410[1];
            V v_st = args410[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"cloth"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"ink"_v})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"stitch"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args411) mutable -> V {
            V v_env = args411[0];
            V item412 = v_env;
            V v_W = item412[L"W"_k];
            V v_H = item412[L"H"_k];
            V v_sc = item412[L"sc"_k];
            V v_ctx = item412[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_t0 = v_flat({v_cut[L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_vert = ([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_t0})) : t;})(([&](V t)->V{return bool(t) ? V(v_n <= V(10)) : t;})(v_port));
            V v_out = v_tout({v_env});
            V v_Lw = (v_vert ? v_H : v_W);
            V v_Lh = (v_vert ? v_W : v_H);
            V v_S = formula([=](Arguments args413) mutable -> V {
                V v_a = args413[0];
                V v_b = args413[1];
                return (v_vert ? list({v_b, v_a}) : list({v_a, v_b}));
            });
            V v_x0 = (v_Lw * V(0.05));
            V v_x1 = (v_Lw * V(0.95));
            V v_text = (v_vert ? v_t0 : v_brk({v_t0, (v_port ? V(5) : V(9))}));
            V v_o = record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.1)}, {L"vertical"_k, v_vert}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_vert ? (v_Lh * V(0.44)) : (v_Lw * V(0.66))), (v_vert ? (v_Lw * V(0.64)) : (v_Lh * V(0.36))), v_o}), (v_u * V(0.2))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_G = (((v_vert ? v_m[L"w"_k] : v_m[L"h"_k]) / V(2)) + (v_size * V(0.55)));
            V v_tIn = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.3)), V(0.45), V(1)});
            V v_tOut = maximum({V(0.3), (([&](V t)->V{return bool(t) ? t : V(0.3);})(v_cut[L"outDur"_k]) + V(0.2))});
            V v_cin = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.28))})});
            V v_cout = v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_lt - (v_cut[L"dur"_k] - V(0.22))) / V(0.22))})});
            V v_tOut2 = (v_tOut + V(0.22));
            V v_sp = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.22)) / v_tIn)})}) * (V(1) - v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - (v_cut[L"dur"_k] - v_tOut2)) / v_tOut)})})));
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"dir"_k]);
            V v_xs = (V(v_dir > V(0)) ? root[L"lerp"_k]({v_x0, v_x1, v_sp}) : root[L"lerp"_k]({v_x1, v_x0, v_sp}));
            V v_a = (V(v_dir > V(0)) ? v_x0 : v_xs);
            V v_b = (V(v_dir > V(0)) ? v_xs : v_x1);
            V v_gap = formula([=](Arguments args414) mutable -> V {
                V v_x = args414[0];
                return (([&](V t)->V{return bool(t) ? t : V((v_b - v_a) < V(1));})(([&](V t)->V{return bool(t) ? t : V(v_x >= v_b);})(V(v_x <= v_a))) ? V(0) : ((v_G * V(std::pow((V(std::sin((((V(3.141592653589793) * (v_x - v_a)) / (v_b - v_a))).number()))).number(), (V(0.75)).number()))) * (V(1) + (V(0.02) * V(std::sin(((v_env[L"ltb"_k] * V(2))).number()))))));
            });
            V v_cy = (v_Lh / V(2));
            V v_cloth = v_plateCol({v_sc, (V(v_Pm[L"cloth"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]}))});
            V v_tape = v_shade({v_sc, v_cloth, (-V(0.25))});
            V v_toothC = root[L"mix"_k]({v_sc[L"sub"_k], v_lightOf({v_sc}), V(0.4)});
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_vert ? (v_W / V(2)) : (v_W / V(2)))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miAt({v_env, V(0.15)})}}), v_o})});
            V v_N = V(90);
            V v_pts = list({});
            for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
                verifyBudget();
                V v_x = root[L"lerp"_k]({((-v_Lw) * V(0.02)), (v_Lw * V(1.02)), (v_i / v_N)});
                v_pts.invoke(L"push"_k, {list({v_x, v_gap({v_x})})});
            }
            V v_tw = (v_u * V(0.022));
            V v_pitch = (v_u * V(0.02));
            V v_off = ((((V(1) - v_cin) + v_cout) * v_Lh) * V(0.62));
            if(V(v_off > (v_Lh * V(0.6)))){
                return v_bb;
            }
            V sourceentry415 = list({(-V(1)), V(1)});
            for(V entry415 : sourceentry415.each()){
                verifyBudget();
                V v_s2 = entry415;
                V v_poly = list({v_S({((-v_Lw) * V(0.05)), (v_cy + (v_s2 * ((v_Lh * V(0.6)) + v_off)))})}).invoke(L"concat"_k, {v_pts.invoke(L"map"_k, {formula([&](Arguments args416) mutable -> V {
                    V item417 = args416[0];
                    V v_x = item417[0u];
                    V v_g = item417[1u];
                    return v_S({v_x, (v_cy + (v_s2 * (v_g + v_off)))});
                })})}).invoke(L"concat"_k, {list({v_S({(v_Lw * V(1.05)), (v_cy + (v_s2 * ((v_Lh * V(0.6)) + v_off)))})})});
                v_env.invoke(L"poly"_k, {v_poly, v_cloth, V(1), V(false)});
                v_env.invoke(L"line"_k, {v_pts.invoke(L"map"_k, {formula([&](Arguments args418) mutable -> V {
                    V item419 = args418[0];
                    V v_x = item419[0u];
                    V v_g = item419[1u];
                    return v_S({v_x, (v_cy + (v_s2 * ((v_g + (v_tw * V(0.5))) + v_off)))});
                })}), v_tape, v_tw, V(1), V(false)});
                if(v_Pm[L"stitch"_k]){
                    V v_st = v_pts.invoke(L"map"_k, {formula([&](Arguments args420) mutable -> V {
                        V item421 = args420[0];
                        V v_x = item421[0u];
                        V v_g = item421[1u];
                        return v_S({v_x, (v_cy + (v_s2 * ((v_g + (v_tw * V(1.6))) + v_off)))});
                    })});
                    if(V(v_env[L"pass"_k] == L"main"_v)){
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"setLineDash"_k, {list({(v_u * V(0.012)), (v_u * V(0.01))})});
                        v_env.invoke(L"line"_k, {v_st, v_shade({v_sc, v_cloth, V(0.25)}), maximum({V(1), (v_u * V(0.0022))}), (V(0.8) * v_out), V(false)});
                        v_ctx.invoke(L"restore"_k);
                    }
                }
            }
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : v_gIn({v_env});})(V(v_env[L"pass"_k] == L"main"_v)) : t;})(V(v_off < V(1)))){
                for(V v_x = v_x0; V(v_x <= v_x1); (v_x += v_pitch)){
                    verifyBudget();
                    V v_g = v_gap({v_x});
                    V v_k = round(((v_x - v_x0) / v_pitch));
                    V v_up = ((v_k % V(2)) ? (-V(1)) : V(1));
                    V v_d = ((v_gap({(v_x + V(1))}) - v_gap({(v_x - V(1))})) / V(2));
                    V v_ang = (V(v_g < V(0.5)) ? V(0) : V(std::atan(((v_up * v_d)).number())));
                    V v_tl = (v_tw * V(0.7));
                    V v_th = (v_pitch * V(0.34));
                    V v_yc = (V(v_g < V(0.5)) ? (v_cy + ((v_up * v_tl) * V(0.28))) : (v_cy + (v_up * (v_g + (v_tw * V(0.15))))));
                    V v_ca = V(std::cos((v_ang).number()));
                    V v_sa = V(std::sin((v_ang).number()));
                    V v_q = list({list({(-v_th), ((-v_tl) / V(2))}), list({v_th, ((-v_tl) / V(2))}), list({v_th, (v_tl / V(2))}), list({(-v_th), (v_tl / V(2))})}).invoke(L"map"_k, {formula([&](Arguments args422) mutable -> V {
                        V item423 = args422[0];
                        V v_p = item423[0u];
                        V v_r = item423[1u];
                        return v_S({((v_x + (v_p * v_ca)) - (v_r * v_sa)), ((v_yc + (v_p * v_sa)) + (v_r * v_ca))});
                    })});
                    v_env.invoke(L"poly"_k, {v_q, v_toothC, v_out, V(false)});
                }
            }
            if(V(v_off >= V(1))){
                return v_bb;
            }
            V v_sxp = v_xs;
            V v_syp = v_cy;
            V v_bw = (v_u * V(0.05));
            V v_bh = (v_u * V(0.035));
            v_env.invoke(L"poly"_k, {list({v_S({(v_sxp - ((v_bw * V(0.6)) * v_dir)), (v_syp - v_bh)}), v_S({(v_sxp + ((v_bw * V(0.5)) * v_dir)), (v_syp - (v_bh * V(0.7)))}), v_S({(v_sxp + ((v_bw * V(0.5)) * v_dir)), (v_syp + (v_bh * V(0.7)))}), v_S({(v_sxp - ((v_bw * V(0.6)) * v_dir)), (v_syp + v_bh)})}), v_toothC, v_out, V(false)});
            V v_tabL = (v_u * V(0.075));
            V v_sw = (V(std::sin(((v_env[L"ltb"_k] * V(3))).number())) * V(0.15));
            V v_tx = (v_sxp + ((v_dir * v_bw) * V(0.1)));
            V v_ty = (v_syp + (v_bh * V(0.4)));
            V v_tp = list({list({((-v_bw) * V(0.28)), V(0)}), list({(v_bw * V(0.28)), V(0)}), list({(v_bw * V(0.34)), v_tabL}), list({((-v_bw) * V(0.34)), v_tabL})}).invoke(L"map"_k, {formula([&](Arguments args424) mutable -> V {
                V item425 = args424[0];
                V v_p = item425[0u];
                V v_r = item425[1u];
                return v_S({((v_tx + (v_p * V(std::cos((v_sw).number())))) - (v_r * V(std::sin((v_sw).number())))), ((v_ty + (v_p * V(std::sin((v_sw).number())))) + (v_r * V(std::cos((v_sw).number()))))});
            })});
            v_env.invoke(L"poly"_k, {v_tp, root[L"mix"_k]({v_toothC, v_darkOf({v_sc}), V(0.15)}), v_out, V(false)});
            V v_hole = v_S({(v_tx - ((V(std::sin((v_sw).number())) * v_tabL) * V(0.75))), (v_ty + ((V(std::cos((v_sw).number())) * v_tabL) * V(0.75)))});
            v_env.invoke(L"circle"_k, {v_hole[V(0)], v_hole[V(1)], (v_bw * V(0.12)), v_cloth, V(nullptr), V(0), v_out, V(false)});
            return v_bb;
        })}
    })});
    v_reg({L"sliceStack"_v, record({
        {L"name"_k, L"スライス積層"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"emph"_k, V(1.2)},
        {L"ae"_k, L"stack"_v},
        {L"fits"_k, formula([=](Arguments args426) mutable -> V {
            V v_n = args426[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2)}, {L"blur"_k, V(0.8)}, {L"flicker"_k, V(0.8)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args427) mutable -> V {
            V v_rng = args427[0];
            V v_cut = args427[1];
            V v_st = args427[2];
            V v_mode = v_rng.invoke(L"pick"_k, {list({L"blinds"_v, L"blinds"_v, L"stack"_v, L"wave"_v})});
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"mode"_k, v_mode}, {L"slices"_k, (V(v_mode == L"blinds"_v) ? v_rng.invoke(L"int"_k, {V(6), V(9)}) : v_rng.invoke(L"int"_k, {V(6), V(8)}))}, {L"gap"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.55)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"sub"_v})})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.16)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"plate"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args428) mutable -> V {
            V v_env = args428[0];
            V item429 = v_env;
            V v_W = item429[L"W"_k];
            V v_H = item429[L"H"_k];
            V v_sc = item429[L"sc"_k];
            V v_ctx = item429[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(5) : V(8))});
            V v_o = record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.02)}});
            V v_blinds = V(v_Pm[L"mode"_k] == L"blinds"_v);
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * (v_blinds ? V(0.74) : V(0.78))), (v_H * (v_blinds ? V(0.46) : V(0.42))), v_o}), (v_u * V(0.3))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_Sn = v_Pm[L"slices"_k];
            V v_out = v_tout({v_env});
            V v_tbx = (v_W / V(2));
            V v_tby = (v_H / V(2));
            V v_bb = V(nullptr);
            if(v_blinds){
                V v_padX = (v_size * V(0.45));
                V v_padY = (v_size * V(0.3));
                V v_bh = (v_m[L"h"_k] + (v_padY * V(2)));
                V v_hs = (v_bh / v_Sn);
                V v_gp = (v_hs * V(0.08));
                V v_x0 = ((v_tbx - (v_m[L"w"_k] / V(2))) - v_padX);
                V v_w = (v_m[L"w"_k] + (v_padX * V(2)));
                V v_yTop = (v_tby - (v_bh / V(2)));
                V v_pc = v_plateCol({v_sc, (V(v_Pm[L"plate"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]}))});
                V v_tc = v_onCol({v_sc, v_pc});
                V v_backC = v_shade({v_sc, v_pc, (-V(0.45))});
                V v_mot = ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]);
                V v_ra = (v_tin({v_env, V(0), V(0.3), v_E[L"outCubic"_k]}) * v_out);
                v_env.invoke(L"rect"_k, {(v_x0 - (v_size * V(0.08))), (v_yTop - (v_hs * V(0.55))), (v_w + (v_size * V(0.16))), (v_hs * V(0.3)), v_shade({v_sc, v_pc, (-V(0.2))}), v_ra, V(false)});
                V sourceentry430 = list({(v_x0 + (v_w * V(0.2))), (v_x0 + (v_w * V(0.8)))});
                for(V entry430 : sourceentry430.each()){
                    verifyBudget();
                    V v_cxr = entry430;
                    v_env.invoke(L"line"_k, {list({list({v_cxr, (v_yTop - (v_hs * V(0.3)))}), list({v_cxr, (v_yTop + (v_bh * v_ra))})}), v_sc[L"sub"_k], maximum({V(1), (v_u * V(0.0015))}), (V(0.6) * v_ra), V(false)});
                }
                for(V v_i = V(0); V(v_i < v_Sn); (v_i++)){
                    verifyBudget();
                    V v_f = (V(v_Sn > V(1)) ? (v_i / (v_Sn - V(1))) : V(0));
                    V v_ph = ((V(1) - v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_lt - V(0.05)) - (v_f * V(0.25))) / V(0.45))}), V(1.3)})) * V(90));
                    (v_ph += (((V(std::sin((((v_env[L"ltb"_k] * V(2.4)) - (v_i * V(0.7)))).number())) * V(16)) * v_mot) * root[L"clamp"_k]({((v_lt - V(0.6)) / V(0.4))})));
                    (v_ph -= (v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] * V(1.3)) - (v_f * V(0.3)))})}) * V(90)));
                    V v_c = V(std::cos(((v_ph * root[L"DEG"_k])).number()));
                    V v_slotY = (v_yTop + (v_i * v_hs));
                    V v_yc = (v_slotY + (v_hs / V(2)));
                    V v_hv = ((v_hs - v_gp) * V(std::abs((v_c).number())));
                    if(V(v_hv < V(0.6))){
                        continue;
                    }
                    V v_face = V(v_c > V(0));
                    v_env.invoke(L"rect"_k, {v_x0, (v_yc - (v_hv / V(2))), v_w, v_hv, (v_face ? v_shade({v_sc, v_pc, ((-V(0.35)) * (V(1) - v_c))}) : v_backC), v_out, V(false)});
                    v_env.invoke(L"line"_k, {list({list({v_x0, (v_yc + (v_hv / V(2)))}), list({(v_x0 + v_w), (v_yc + (v_hv / V(2)))})}), v_darkOf({v_sc}), maximum({V(1), (v_hs * V(0.04))}), (V(0.35) * v_out), V(false)});
                    if(([&](V t)->V{return bool(t) ? t : V(v_c < V(0.08));})(V(!v_face))){
                        continue;
                    }
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {v_x0, (v_yc - (v_hv / V(2))), v_w, v_hv});
                    v_ctx.invoke(L"clip"_k);
                    V v_by0 = ((v_tby - (v_bh / V(2))) + (v_i * v_hs));
                    v_ctx.invoke(L"translate"_k, {V(0), v_yc});
                    v_ctx.invoke(L"scale"_k, {V(1), v_c});
                    v_ctx.invoke(L"translate"_k, {V(0), ((-v_yc) + (v_slotY - v_by0))});
                    V v_r = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_tbx}, {L"y"_k, v_tby}, {L"color"_k, v_tc}, {L"noHold"_k, V(true)}, {L"plain"_k, V(true)}, {L"mi"_k, V(0)}}), v_o})});
                    v_ctx.invoke(L"restore"_k);
                    if(v_r){
                        (v_bb = ([&](V t)->V{return bool(t) ? t : v_r;})(v_bb));
                    }
                }
                return (v_bb ? v_box({v_x0, v_yTop, (v_x0 + v_w), (v_yTop + v_bh)}) : V(nullptr));
            }
            V v_hs = ((v_m[L"h"_k] + (v_size * V(0.1))) / v_Sn);
            V v_gp = (v_hs * v_Pm[L"gap"_k]);
            V v_totH = ((v_Sn * v_hs) + ((v_Sn - V(1)) * v_gp));
            V v_y0 = ((v_H / V(2)) - (v_totH / V(2)));
            V v_sideC = (V(v_Pm[L"side"_k] == L"accent"_v) ? v_sc[L"accent"_k] : root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.55)}));
            V v_dep = minimum({(v_gp * V(0.9)), (v_size * V(0.08))});
            V v_A = ((v_size * v_Pm[L"amp"_k]) * (V(0.5) + (V(0.7) * ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]))));
            for(V v_i = V(0); V(v_i < v_Sn); (v_i++)){
                verifyBudget();
                V v_f = (V(v_Sn > V(1)) ? (v_i / (v_Sn - V(1))) : V(0.5));
                V v_dx;
                if(V(v_Pm[L"mode"_k] == L"wave"_v)){
                    (v_dx = (v_A * V(std::sin(((((v_f * root[L"TAU"_k]) * V(0.9)) + ((v_env[L"ltb"_k] * V(2.2)) * v_Pm[L"dir"_k]))).number()))));
                }else{
                    (v_dx = (((((v_A * V(1.4)) * (v_f - V(0.5))) * V(2)) * v_Pm[L"dir"_k]) * (V(0.75) + (V(0.25) * V(std::cos(((v_env[L"ltb"_k] * V(1.1))).number()))))));
                }
                V v_ei = root[L"clamp"_k]({((v_lt - (v_i * V(0.025))) / V(0.45))});
                (v_dx += ((((V(1) - v_E[L"outExpo"_k]({v_ei})) * v_W) * V(0.7)) * ((v_i % V(2)) ? V(1) : (-V(1)))));
                (v_dx += (((v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] * V(1.3)) - (v_f * V(0.3)))})}) * v_W) * V(0.8)) * ((v_i % V(2)) ? (-V(1)) : V(1))));
                V v_by0 = ((v_tby - ((v_Sn * v_hs) / V(2))) + (v_i * v_hs));
                V v_slotY = (v_y0 + (v_i * (v_hs + v_gp)));
                V v_dy = (v_slotY - v_by0);
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(-v_W), ((v_slotY + v_hs) - V(0.5)), (v_W * V(3)), (v_dep + V(0.5))});
                    v_ctx.invoke(L"clip"_k);
                    v_ctx.invoke(L"translate"_k, {(v_dx + (v_dep * V(0.5))), (v_dy + v_dep)});
                    root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_tbx}, {L"y"_k, v_tby}, {L"color"_k, v_sideC}, {L"ghost"_k, V(false)}, {L"noHold"_k, V(true)}, {L"mi"_k, V(0)}}), v_o})});
                    v_ctx.invoke(L"restore"_k);
                }
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(-v_W), v_slotY, (v_W * V(3)), (v_hs + V(0.5))});
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"translate"_k, {v_dx, v_dy});
                V v_r = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_tbx}, {L"y"_k, v_tby}, {L"color"_k, v_sc[L"fg"_k]}, {L"noHold"_k, V(true)}, {L"mi"_k, V(0)}}), v_o})});
                v_ctx.invoke(L"restore"_k);
                if(([&](V t)->V{return bool(t) ? V(!v_bb) : t;})(v_r)){
                    (v_bb = v_r);
                }
            }
            V v_w2 = ((v_m[L"w"_k] / V(2)) + (v_A * V(1.4)));
            return (v_bb ? v_box({(v_tbx - v_w2), v_y0, (v_tbx + v_w2), (v_y0 + v_totH)}) : V(nullptr));
        })}
    })});
    v_reg({L"glitchGrid"_v, record({
        {L"name"_k, L"グリッチ格子"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"busy"_k, V(true)},
        {L"ae"_k, L"tile"_v},
        {L"fits"_k, formula([=](Arguments args431) mutable -> V {
            V v_n = args431[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2.5)}, {L"flicker"_k, V(1.5)}, {L"scramble"_k, V(1.2)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.8)}, {L"wipe"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args432) mutable -> V {
            V v_rng = args432[0];
            V v_cut = args432[1];
            V v_st = args432[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"rate"_k, v_rng.invoke(L"int"_k, {V(3), V(6)})}, {L"inv"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.22)})}, {L"labels"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"gut"_k, v_rng.invoke(L"range"_k, {V(0.008), V(0.016)})}});
        })},
        {L"render"_k, formula([=](Arguments args433) mutable -> V {
            V v_env = args433[0];
            V item434 = v_env;
            V v_W = item434[L"W"_k];
            V v_H = item434[L"H"_k];
            V v_sc = item434[L"sc"_k];
            V v_ctx = item434[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_sq = ([&](V t)->V{return bool(t) ? V(v_W < (v_H * V(1.45))) : t;})(V(!v_port));
            V v_C = (v_port ? V(3) : (v_sq ? V(3) : V(4)));
            V v_R = (v_port ? V(5) : V(3));
            V v_g = (v_u * v_Pm[L"gut"_k]);
            V v_mx = (v_W * V(0.04));
            V v_my = (v_H * V(0.05));
            V v_cw = (((v_W - (v_mx * V(2))) - (v_g * (v_C - V(1)))) / v_C);
            V v_ch = (((v_H - (v_my * V(2))) - (v_g * (v_R - V(1)))) / v_R);
            V v_cr = V(std::floor(((v_R / V(2))).number()));
            V v_cc0 = (v_port ? V(0) : (V(v_C == V(4)) ? V(1) : V(0)));
            V v_cc1 = (v_port ? (v_C - V(1)) : (V(v_C == V(4)) ? V(2) : (v_C - V(1))));
            V v_out = v_tout({v_env});
            V v_text = v_flat({v_cut[L"text"_k]});
            V v_t2 = v_brk({v_cut[L"text"_k], (v_port ? V(5) : V(8))});
            V v_cols = list({v_sc[L"fg"_k], v_sc[L"accent"_k], v_sc[L"sub"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}).invoke(L"filter"_k, {formula([&](Arguments args435) mutable -> V {
                V v_c = args435[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) > V(1.4)) : t;})(v_c);
            })});
            V v_lw = maximum({V(1), (v_u * V(0.0015))});
            V v_cellRect = formula([=](Arguments args436) mutable -> V {
                V v_r = args436[0];
                V v_c0 = args436[1];
                V v_c1 = args436[2];
                return list({(v_mx + (v_c0 * (v_cw + v_g))), (v_my + (v_r * (v_ch + v_g))), ((((v_c1 - v_c0) + V(1)) * v_cw) + ((v_c1 - v_c0) * v_g)), v_ch});
            });
            for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                verifyBudget();
                for(V v_c = V(0); V(v_c < v_C); (v_c++)){
                    verifyBudget();
                    if(([&](V t)->V{return bool(t) ? V(v_c <= v_cc1) : t;})(([&](V t)->V{return bool(t) ? V(v_c >= v_cc0) : t;})(V(v_r == v_cr)))){
                        continue;
                    }
                    V v_id = ((v_r * v_C) + v_c);
                    V v_t1 = (V(0.03) + (root[L"r"_k]({v_s, v_id, V(1)}) * V(0.35)));
                    V v_on = ([&](V t)->V{return bool(t) ? V(!V(v_env[L"pOut"_k] > ((root[L"r"_k]({v_s, v_id, V(3)}) * V(0.8)) + V(0.1)))) : t;})(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(root[L"r"_k]({v_s, v_id, v_env[L"step"_k], V(2)}) < V(0.6));})(V((v_lt - v_t1) > V(0.12))) : t;})(V(v_lt > v_t1)));
                    if(V(!v_on)){
                        continue;
                    }
                    V item437 = v_cellRect({v_r, v_c, v_c});
                    V v_x = item437[0u];
                    V v_y = item437[1u];
                    V v_w = item437[2u];
                    V v_h = item437[3u];
                    V v_kk = V(std::floor((((v_env[L"step"_k] + (root[L"h"_k]({v_s, v_id, V(4)}) % V(7))) / v_Pm[L"rate"_k])).number()));
                    V v_inv = V(root[L"r"_k]({v_s, v_id, v_kk, V(5)}) < v_Pm[L"inv"_k]);
                    V v_col = root[L"mix"_k]({v_cols[(root[L"h"_k]({v_s, v_id, v_kk, V(6)}) % v_cols[L"length"_k])], v_sc[L"bg"_k], V(0.25)});
                    V v_zoom = root[L"rr"_k]({V(1.4), V(3.6), v_s, v_id, v_kk, V(7)});
                    V v_fsz = ((minimum({(v_h * V(0.9)), (v_w * V(0.9))}) * v_zoom) * V(0.5));
                    V v_ox = ((root[L"rs"_k]({v_s, v_id, v_kk, V(8)}) * v_w) * V(0.5));
                    V v_oy = ((root[L"rs"_k]({v_s, v_id, v_kk, V(9)}) * v_h) * V(0.3));
                    if(v_inv){
                        v_env.invoke(L"rect"_k, {v_x, v_y, v_w, v_h, v_col, (v_out * V(0.85)), V(false)});
                    }else{
                        v_env.invoke(L"rect"_k, {v_x, v_y, v_w, v_h, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.04)}), v_out, V(false)});
                    }
                    if(V(v_env[L"pass"_k] == L"main"_v)){
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"rect"_k, {v_x, v_y, v_w, v_h});
                        v_ctx.invoke(L"clip"_k);
                        V v_fresh = V(((v_env[L"step"_k] + (root[L"h"_k]({v_s, v_id, V(4)}) % V(7))) % v_Pm[L"rate"_k]) == V(0));
                        V v_sl = (v_fresh ? ((root[L"rs"_k]({v_s, v_id, v_env[L"step"_k], V(10)}) * v_w) * V(0.12)) : V(0));
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_fsz}, {L"x"_k, (((v_x + (v_w / V(2))) + v_ox) + v_sl)}, {L"y"_k, ((v_y + (v_h / V(2))) + v_oy)}, {L"color"_k, (v_inv ? v_onCol({v_sc, v_col}) : v_col)}, {L"alpha"_k, (v_out * (v_inv ? V(0.9) : V(0.6)))}, {L"ghost"_k, V(false)}})});
                        if(v_fresh){
                            v_env.invoke(L"rect"_k, {v_x, (v_y + (v_h * root[L"r"_k]({v_s, v_id, v_env[L"step"_k], V(11)}))), v_w, (v_h * V(0.06)), (v_inv ? v_onCol({v_sc, v_col}) : v_col), (V(0.6) * v_out), V(false)});
                        }
                        v_ctx.invoke(L"restore"_k);
                        if(v_Pm[L"labels"_k]){
                            v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"CH."_v + string(v_pad2({(v_id + V(1))})) + L"  x"_v + string(v_zoom.invoke(L"toFixed"_k, {V(1)})))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, maximum({V(10), (v_u * V(0.013))})}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x + (v_u * V(0.01)))}, {L"y"_k, (v_y + (v_u * V(0.016)))}, {L"color"_k, (v_inv ? v_onCol({v_sc, v_col}) : v_sc[L"sub"_k])}, {L"alpha"_k, (V(0.8) * v_out)}, {L"ghost"_k, V(false)}})});
                        }
                    }
                    v_env.invoke(L"rrect"_k, {v_x, v_y, v_w, v_h, V(0), V(nullptr), v_out, V(false), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.2)}), v_lw});
                }
            }
            V item438 = v_cellRect({v_cr, v_cc0, v_cc1});
            V v_x = item438[0u];
            V v_y = item438[1u];
            V v_w = item438[2u];
            V v_h = item438[3u];
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_lt / V(0.35))})});
            v_env.invoke(L"rrect"_k, {((v_x + (v_w / V(2))) - ((v_w / V(2)) * v_e)), v_y, (v_w * v_e), v_h, V(0), V(nullptr), v_out, V(false), v_sc[L"accent"_k], maximum({V(2), (v_u * V(0.003))})});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.1)}});
            V v_size = minimum({root[L"fitSize"_k]({v_t2, v_Pm[L"font"_k], (v_w * V(0.88)), (v_h * V(0.8)), v_o}), (v_u * V(0.24))});
            if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(v_Pm[L"labels"_k])){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"REC ● CLEAN"_v}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, maximum({V(10), (v_u * V(0.014))})}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x + (v_u * V(0.012)))}, {L"y"_k, (v_y + (v_u * V(0.018)))}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, (v_out * (V((v_env[L"step"_k] % V(4)) < V(3)) ? V(1) : V(0.3)))}, {L"ghost"_k, V(false)}})});
            }
            return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_t2}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_x + (v_w / V(2)))}, {L"y"_k, (v_y + (v_h / V(2)))}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
        })}
    })});
    auto* state_v__mcv_1 = pool->make(V{});
    (*state_v__mcv_1) = V(nullptr);
    V v_mosaicSample = formula([=](Arguments args439) mutable -> V {
        V v_text = args439[0];
        V v_font = args439[1];
        V v_D = args439[2];
        V v_lead = args439[3];
        return v_memo({(((((((L"mos|"_v + v_text) + L"|"_v) + v_font) + L"|"_v) + v_D) + L"|"_v) + v_lead), formula([=](Arguments ) mutable -> V {
            V v_SS = V(4);
            V v_fpx = (v_D * v_SS);
            V v_lay = root[L"layoutText"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, v_fpx}, {L"lead"_k, v_lead}})});
            V v_cols = (V(std::ceil(((v_lay[L"W"_k] / v_SS)).number())) + V(2));
            V v_rows = (V(std::ceil(((v_lay[L"H"_k] / v_SS)).number())) + V(2));
            V v_cw = (v_cols * v_SS);
            V v_chh = (v_rows * v_SS);
            try{
                if(V(!(*state_v__mcv_1))){
                    ((*state_v__mcv_1) = makeCanvas());
                }
            }catch(const std::exception&){
                return record({{L"cols"_k, v_cols}, {L"rows"_k, v_rows}, {L"lit"_k, list({})}});
            }
            ((*state_v__mcv_1).at(L"width"_k) = v_cw);
            ((*state_v__mcv_1).at(L"height"_k) = v_chh);
            V v_x = (*state_v__mcv_1).invoke(L"getContext"_k, {L"2d"_v, record({{L"willReadFrequently"_k, V(true)}})});
            v_x.invoke(L"clearRect"_k, {V(0), V(0), v_cw, v_chh});
            (v_x.at(L"font"_k) = root[L"fontCSS"_k]({v_font, v_fpx}));
            (v_x.at(L"textAlign"_k) = L"center"_v);
            (v_x.at(L"textBaseline"_k) = L"middle"_v);
            (v_x.at(L"fillStyle"_k) = L"#fff"_v);
            (v_x.at(L"strokeStyle"_k) = L"#fff"_v);
            (v_x.at(L"lineWidth"_k) = (v_SS * V(0.7)));
            (v_x.at(L"lineJoin"_k) = L"round"_v);
            V sourceentry441 = v_lay;
            for(V entry441 : sourceentry441.each()){
                verifyBudget();
                V v_g = entry441;
                if(([&](V t)->V{return bool(t) ? V(v_g[L"ch"_k] != L"　"_v) : t;})(V(v_g[L"ch"_k] != L" "_v))){
                    v_x.invoke(L"fillText"_k, {v_g[L"ch"_k], ((v_cw / V(2)) + v_g[L"x"_k]), ((v_chh / V(2)) + v_g[L"y"_k])});
                    v_x.invoke(L"strokeText"_k, {v_g[L"ch"_k], ((v_cw / V(2)) + v_g[L"x"_k]), ((v_chh / V(2)) + v_g[L"y"_k])});
                }
            }
            V v_id = v_x.invoke(L"getImageData"_k, {V(0), V(0), v_cw, v_chh})[L"data"_k];
            V v_lit = list({});
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                for(V v_c = V(0); V(v_c < v_cols); (v_c++)){
                    verifyBudget();
                    V v_a = V(0);
                    for(V v_yy = V(0); V(v_yy < v_SS); (v_yy++)){
                        verifyBudget();
                        for(V v_xx = V(0); V(v_xx < v_SS); (v_xx++)){
                            verifyBudget();
                            (v_a += v_id[(((((((v_r * v_SS) + v_yy) * v_cw) + (v_c * v_SS)) + v_xx) * V(4)) + V(3))]);
                        }
                    }
                    if(V((v_a / ((v_SS * v_SS) * V(255))) > V(0.42))){
                        v_lit.invoke(L"push"_k, {v_c, v_r});
                    }
                }
            }
            return record({{L"cols"_k, v_cols}, {L"rows"_k, v_rows}, {L"lit"_k, v_lit}});
        })});
    });
    v_reg({L"mosaicTiles"_v, record({
        {L"name"_k, L"タイル画"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"treat"_k, V(false)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args442) mutable -> V {
            V v_n = args442[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"flicker"_k, V(0.8)}, {L"blur"_k, V(0.3)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.3)}, {L"assemble"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args443) mutable -> V {
            V v_rng = args443[0];
            V v_cut = args443[1];
            V v_st = args443[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"D"_k, v_rng.invoke(L"int"_k, {V(9), V(12)})}, {L"wave"_k, v_rng.invoke(L"pick"_k, {list({L"diag"_v, L"random"_v, L"center"_v})})}, {L"rot"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"fg"_v, L"accent"_v, L"fg"_v})})}, {L"floor"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args444) mutable -> V {
            V v_env = args444[0];
            V item445 = v_env;
            V v_W = item445[L"W"_k];
            V v_H = item445[L"H"_k];
            V v_sc = item445[L"sc"_k];
            V v_ctx = item445[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(4) : V(7))});
            V v_lead = V(1.15);
            V v_D = v_Pm[L"D"_k];
            V v_smp = v_mosaicSample({v_text, v_Pm[L"font"_k], v_D, v_lead});
            if(V(!v_smp[L"lit"_k][L"length"_k])){
                return V(nullptr);
            }
            V v_p = minimum({((v_W * V(0.88)) / v_smp[L"cols"_k]), ((v_H * V(0.66)) / v_smp[L"rows"_k])});
            V v_gw = (v_smp[L"cols"_k] * v_p);
            V v_gh = (v_smp[L"rows"_k] * v_p);
            V v_gx = ((v_W / V(2)) - (v_gw / V(2)));
            V v_gy = ((v_H / V(2)) - (v_gh / V(2)));
            V v_out = v_tout({v_env});
            V v_col = (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) > V(1.8)) : t;})(V(v_Pm[L"col"_k] == L"accent"_v)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
            V v_tileW = (v_p * V(0.86));
            V v_rr = (v_p * V(0.14));
            if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(v_Pm[L"floor"_k])){
                V v_fa = (v_tin({v_env, V(0), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = v_fa);
                (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.07)}));
                v_ctx.invoke(L"beginPath"_k);
                V v_pad = V(1);
                for(V v_r = (-v_pad); V(v_r < (v_smp[L"rows"_k] + v_pad)); (v_r++)){
                    verifyBudget();
                    for(V v_c = (-v_pad); V(v_c < (v_smp[L"cols"_k] + v_pad)); (v_c++)){
                        verifyBudget();
                        V v_x = (v_gx + ((v_c + V(0.5)) * v_p));
                        V v_y = (v_gy + ((v_r + V(0.5)) * v_p));
                        v_ctx.invoke(L"rect"_k, {(v_x - (v_tileW / V(2))), (v_y - (v_tileW / V(2))), v_tileW, v_tileW});
                    }
                }
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
            }
            V v_L = v_smp[L"lit"_k];
            V v_NT = (v_L[L"length"_k] / V(2));
            V v_span = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.3)), V(0.3), V(0.8)});
            V v_ord = formula([=](Arguments args446) mutable -> V {
                V v_c = args446[0];
                V v_r = args446[1];
                return (V(v_Pm[L"wave"_k] == L"diag"_v) ? ((v_c + v_r) / (v_smp[L"cols"_k] + v_smp[L"rows"_k])) : (V(v_Pm[L"wave"_k] == L"center"_v) ? (V(std::hypot(((v_c - (v_smp[L"cols"_k] / V(2)))).number(), ((v_r - (v_smp[L"rows"_k] / V(2)))).number())) / V(std::hypot(((v_smp[L"cols"_k] / V(2))).number(), ((v_smp[L"rows"_k] / V(2))).number()))) : root[L"r"_k]({v_s, v_c, v_r, V(3)})));
            });
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            V v_any = V(false);
            for(V v_k = V(0); V(v_k < v_L[L"length"_k]); (v_k += V(2))){
                verifyBudget();
                V v_c = v_L[v_k];
                V v_r = v_L[(v_k + V(1))];
                V v_t1 = (V(0.08) + (v_ord({v_c, v_r}) * v_span));
                V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - v_t1) / V(0.22))}), V(1.8)});
                V v_eo = root[L"clamp"_k]({((v_env[L"pOut"_k] * V(1.4)) - (root[L"r"_k]({v_s, v_c, v_r, V(4)}) * V(0.4)))});
                (v_e *= (V(1) - v_E[L"inCubic"_k]({v_eo})));
                if(V(v_e <= V(0.02))){
                    continue;
                }
                V v_x = (v_gx + ((v_c + V(0.5)) * v_p));
                V v_y = (v_gy + ((v_r + V(0.5)) * v_p));
                V v_hw = ((v_tileW / V(2)) * v_e);
                if(v_Pm[L"rot"_k]){
                    V v_a = ((root[L"rs"_k]({v_s, v_c, v_r, V(5)}) * V(0.2)) + ((V(1) - v_e) * V(1.2)));
                    V v_ca = (V(std::cos((v_a).number())) * v_hw);
                    V v_sa = (V(std::sin((v_a).number())) * v_hw);
                    v_ctx.invoke(L"moveTo"_k, {((v_x - v_ca) + v_sa), ((v_y - v_sa) - v_ca)});
                    v_ctx.invoke(L"lineTo"_k, {((v_x + v_ca) + v_sa), ((v_y + v_sa) - v_ca)});
                    v_ctx.invoke(L"lineTo"_k, {((v_x + v_ca) - v_sa), ((v_y + v_sa) + v_ca)});
                    v_ctx.invoke(L"lineTo"_k, {((v_x - v_ca) - v_sa), ((v_y - v_sa) + v_ca)});
                    v_ctx.invoke(L"closePath"_k);
                }else{
                    v_ctx.invoke(L"rect"_k, {(v_x - v_hw), (v_y - v_hw), (v_hw * V(2)), (v_hw * V(2))});
                }
                (v_any = V(true));
            }
            if(V(!v_any)){
                v_ctx.invoke(L"rect"_k, {(-V(10)), (-V(10)), V(1), V(1)});
            }
            v_ctx.invoke(L"clip"_k);
            V v_fsz = (v_D * v_p);
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_fsz}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, v_lead}, {L"color"_k, v_col}, {L"stroke"_k, (v_p * V(1.2))}, {L"strokeColor"_k, v_col}, {L"strokeUnder"_k, V(true)}, {L"noHold"_k, V(true)}, {L"mi"_k, V(0)}})});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                for(V v_k = V(0); V(v_k < v_L[L"length"_k]); (v_k += V(2))){
                    verifyBudget();
                    V v_c = v_L[v_k];
                    V v_r = v_L[(v_k + V(1))];
                    V v_h = root[L"r"_k]({v_s, v_c, v_r, V(6)});
                    if(V(v_h > V(0.45))){
                        continue;
                    }
                    V v_x = ((v_gx + (v_c * v_p)) + ((v_p - v_tileW) / V(2)));
                    V v_y = ((v_gy + (v_r * v_p)) + ((v_p - v_tileW) / V(2)));
                    v_env.invoke(L"rect"_k, {v_x, v_y, v_tileW, v_tileW, (V(v_h < V(0.18)) ? v_darkOf({v_sc}) : (V(v_h < V(0.3)) ? v_lightOf({v_sc}) : ([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[L"accent2"_k]))), ((V(v_h < V(0.18)) ? V(0.16) : V(0.14)) * v_out), V(false)});
                }
            }
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({v_gx, v_gy, (v_gx + v_gw), (v_gy + v_gh)}) : V(nullptr));
        })}
    })});
    V v_withFill = formula([=](Arguments args447) mutable -> V {
        V v_it = args447[0];
        V v_fillOf = args447[1];
        auto* state_v_arr_4 = pool->make(V{});
        (*state_v_arr_4) = list({});
        V v_fn = formula([=](Arguments ) mutable -> V {
            return (v_it[L"pieceFn"_k] ? V(nullptr) : record({{L"color"_k, v_fillOf({})}}));
        });
        v_it.at(L"initialChar"_k)=v_fn;
        return v_it;
    });
    V v__tiles = cache();
    V v_tileCv = formula([=](Arguments args449) mutable -> V {
        V v_key = args449[0];
        V v_w = args449[1];
        V v_h = args449[2];
        V v_paint = args449[3];
        V v_cv = v__tiles.invoke(L"get"_k, {v_key});
        if(V(!v_cv)){
            try{
                (v_cv = makeCanvas());
            }catch(const std::exception&){
                return V(nullptr);
            }
            (v_cv.at(L"width"_k) = maximum({V(2), round(v_w)}));
            (v_cv.at(L"height"_k) = maximum({V(2), round(v_h)}));
            v_paint({v_cv.invoke(L"getContext"_k, {L"2d"_v}), v_cv[L"width"_k], v_cv[L"height"_k]});
            if(V(v__tiles[L"size"_k] > V(30))){
                v__tiles.invoke(L"clear"_k);
            }
            v__tiles.invoke(L"set"_k, {v_key, v_cv});
        }
        return v_cv;
    });
    v_reg({L"maskReveal"_v, record({
        {L"name"_k, L"文字窓"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"treat"_k, V(false)},
        {L"emph"_k, V(1.3)},
        {L"ae"_k, L"huge"_v},
        {L"fits"_k, formula([=](Arguments args450) mutable -> V {
            V v_n = args450[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.4)}, {L"blur"_k, V(1.2)}, {L"wipe"_k, V(1.2)}, {L"slice"_k, V(0.8)}, {L"stretch"_k, V(0.8)}, {L"pop"_k, V(0.6)}, {L"assemble"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args451) mutable -> V {
            V v_rng = args451[0];
            V v_cut = args451[1];
            V v_st = args451[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"scene"_k, v_rng.invoke(L"pick"_k, {list({L"stripes"_v, L"lines"_v, L"dots"_v, L"shine"_v, L"stripes"_v})})}, {L"ang"_k, ([&]()->V{V before176613=v_rng.invoke(L"range"_k, {V(20), V(35)});return before176613 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.6), V(1.2)})}, {L"rim"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"label"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args452) mutable -> V {
            V v_env = args452[0];
            V item453 = v_env;
            V v_W = item453[L"W"_k];
            V v_H = item453[L"H"_k];
            V v_sc = item453[L"sc"_k];
            V v_ctx = item453[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(4) : V(7))});
            V v_o = record({{L"track"_k, V(0)}, {L"lead"_k, V(1)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.88)), (v_H * (v_port ? V(0.56) : V(0.66))), v_o}), (v_u * V(0.46))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_out = v_tout({v_env});
            V v_A = ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(list({v_sc[L"accent"_k], v_sc[L"fg"_k]}).invoke(L"find"_k, {formula([&](Arguments args454) mutable -> V {
                V v_c = args454[0];
                return V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.8));
            })}));
            V v_B = ([&](V t)->V{return bool(t) ? t : v_A;})(list({v_sc[L"fg"_k], v_lightOf({v_sc}), v_sc[L"accent2"_k]}).invoke(L"find"_k, {formula([&](Arguments args455) mutable -> V {
                V v_c = args455[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.8)) : t;})(([&](V t)->V{return bool(t) ? V(v_c != v_A) : t;})(v_c));
            })}));
            V v_sk = ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k]);
            V v_tb = (v_env[L"ltb"_k] * v_Pm[L"speed"_k]);
            V v_fillOf = formula([=](Arguments ) mutable -> V {
                V v_pat = V(nullptr);
                if(V(v_Pm[L"scene"_k] == L"shine"_v)){
                    V v_g = v_ctx.invoke(L"createLinearGradient"_k, {((-v_size) * V(0.6)), ((-v_size) * V(0.6)), (v_size * V(0.6)), (v_size * V(0.6))});
                    V v_ph = ((((v_tb * V(0.45)) % V(1)) + V(1)) % V(1));
                    V v_cA = (v_sc[L"grad"_k] ? v_sc[L"grad"_k][V(0)] : v_A);
                    V v_cB = (v_sc[L"grad"_k] ? v_sc[L"grad"_k][V(1)] : v_B);
                    for(V v_k = V(0); V(v_k <= V(6)); (v_k++)){
                        verifyBudget();
                        V v_f = (v_k / V(6));
                        V v_v = (V(0.5) + (V(0.5) * V(std::cos((((v_f - v_ph) * root[L"TAU"_k])).number()))));
                        v_g.invoke(L"addColorStop"_k, {v_f, root[L"mix"_k]({v_cA, v_cB, v_v})});
                    }
                    return v_g;
                }
                V v_tile;
                V v_per;
                V v_m2 = makeMatrix(V{});
                if(V(v_Pm[L"scene"_k] == L"stripes"_v)){
                    (v_per = (v_size * V(0.26)));
                    V v_T = maximum({V(4), round((v_per * v_sk))});
                    (v_tile = v_tileCv({(((L"st"_v + v_A) + v_B) + v_T), v_T, v_T, formula([=](Arguments args457) mutable -> V {
                        V v_x = args457[0];
                        V v_w = args457[1];
                        V v_h = args457[2];
                        (v_x.at(L"fillStyle"_k) = v_B);
                        v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
                        (v_x.at(L"fillStyle"_k) = v_A);
                        v_x.invoke(L"fillRect"_k, {V(0), V(0), (v_w / V(2)), v_h});
                        return {};
                    })}));
                    (v_m2 = v_m2.invoke(L"rotate"_k, {v_Pm[L"ang"_k]}).invoke(L"translate"_k, {(((v_tb * v_size) * V(0.5)) % v_per), V(0)}).invoke(L"scale"_k, {(v_per / v_T)}));
                }else{
                    if(V(v_Pm[L"scene"_k] == L"dots"_v)){
                        (v_per = (v_size * V(0.2)));
                        V v_T = maximum({V(4), round((v_per * v_sk))});
                        (v_tile = v_tileCv({(((L"dt"_v + v_A) + v_B) + v_T), v_T, v_T, formula([=](Arguments args458) mutable -> V {
                            V v_x = args458[0];
                            V v_w = args458[1];
                            V v_h = args458[2];
                            (v_x.at(L"fillStyle"_k) = v_B);
                            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
                            (v_x.at(L"fillStyle"_k) = v_A);
                            v_x.invoke(L"beginPath"_k);
                            v_x.invoke(L"arc"_k, {(v_w / V(2)), (v_h / V(2)), (v_w * V(0.3)), V(0), root[L"TAU"_k]});
                            v_x.invoke(L"fill"_k);
                            return {};
                        })}));
                        (v_m2 = v_m2.invoke(L"rotate"_k, {v_Pm[L"ang"_k]}).invoke(L"translate"_k, {(((v_tb * v_size) * V(0.3)) % v_per), (((v_tb * v_size) * V(0.3)) % v_per)}).invoke(L"scale"_k, {(v_per / v_T)}));
                    }else{
                        V v_ls = (v_size * V(0.16));
                        V v_unit = (v_flat({([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])}) + L"　・　"_v);
                        V v_f = v_bodyF({v_env});
                        V v_uw = maximum({v_ls, root[L"measure"_k]({record({{L"text"_k, v_unit}, {L"font"_k, v_f}, {L"size"_k, v_ls}})})[L"w"_k]});
                        V v_rh = (v_ls * V(1.3));
                        V v_Tw = maximum({V(8), round((v_uw * v_sk))});
                        V v_Th = maximum({V(4), round(((v_rh * V(2)) * v_sk))});
                        (v_tile = v_tileCv({((((((L"ln"_v + v_unit) + v_f) + v_A) + v_B) + v_Tw) + v_Th), v_Tw, v_Th, formula([=](Arguments args459) mutable -> V {
                            V v_x = args459[0];
                            V v_w = args459[1];
                            V v_h = args459[2];
                            (v_x.at(L"fillStyle"_k) = v_B);
                            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
                            (v_x.at(L"fillStyle"_k) = v_A);
                            (v_x.at(L"font"_k) = root[L"fontCSS"_k]({v_f, (v_ls * v_sk)}));
                            (v_x.at(L"textBaseline"_k) = L"middle"_v);
                            (v_x.at(L"textAlign"_k) = L"left"_v);
                            v_x.invoke(L"fillText"_k, {v_unit, V(0), (v_h * V(0.25))});
                            v_x.invoke(L"fillText"_k, {v_unit, ((-v_w) / V(2)), (v_h * V(0.75))});
                            v_x.invoke(L"fillText"_k, {v_unit, (v_w / V(2)), (v_h * V(0.75))});
                            return {};
                        })}));
                        (v_per = v_uw);
                        (v_m2 = v_m2.invoke(L"translate"_k, {(-(((v_tb * v_size) * V(0.5)) % v_uw)), V(0)}).invoke(L"scale"_k, {(v_uw / v_Tw), ((v_rh * V(2)) / v_Th)}));
                    }
                }
                if(V(!v_tile)){
                    return v_A;
                }
                (v_pat = v_ctx.invoke(L"createPattern"_k, {v_tile, L"repeat"_v}));
                try{
                    v_pat.invoke(L"setTransform"_k, {v_m2});
                }catch(const std::exception&){
                }
                return v_pat;
            });
            V v_base = formula([=](Arguments ) mutable -> V {
                return assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_B}, {L"mi"_k, V(0)}}), v_o});
            });
            V v_bb = root[L"mainDraw"_k]({v_env, v_withFill({v_base({}), v_fillOf})});
            if(v_Pm[L"rim"_k]){
                root[L"mainDraw"_k]({v_env, assign({v_base({}), record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.5), (v_size * V(0.012))})}, {L"strokeColor"_k, v_A}, {L"alpha"_k, V(0.9)}, {L"ghost"_k, V(false)}})})});
            }
            if(v_Pm[L"label"_k]){
                V v_ls = v_smallSize({v_env});
                V v_lab = v_altCopy({v_env});
                V v_a = (v_tin({v_env, V(0.25), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (V(v_lab[L"length"_k] > V(30)) ? (v_lab.invoke(L"slice"_k, {V(0), V(29)}) + L"…"_v) : v_lab)}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_W / V(2)) - (v_m[L"w"_k] / V(2)))}, {L"y"_k, minimum({(v_H * V(0.95)), (((v_H / V(2)) + (v_m[L"h"_k] / V(2))) + (v_ls * V(1.8)))})}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"contour"_v, record({
        {L"name"_k, L"等高線"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"huge"_v},
        {L"fits"_k, formula([=](Arguments args461) mutable -> V {
            V v_n = args461[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"blur"_k, V(1.3)}, {L"cut"_k, V(1.2)}, {L"wipe"_k, V(1)}, {L"slice"_k, V(0.6)}})},
        {L"plan"_k, formula([=](Arguments args462) mutable -> V {
            V v_rng = args462[0];
            V v_cut = args462[1];
            V v_st = args462[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fb"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"rings"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.5)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"sub"_v, L"accent"_v, L"sub"_v})})}, {L"place"_k, v_rng.invoke(L"pick"_k, {list({L"low"_v, L"center"_v, L"low"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args463) mutable -> V {
            V v_env = args463[0];
            V item464 = v_env;
            V v_W = item464[L"W"_k];
            V v_H = item464[L"H"_k];
            V v_sc = item464[L"sc"_k];
            V v_ctx = item464[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_t0 = v_strip({v_cut[L"text"_k]});
            V v_kan = flatten({v_t0}).invoke(L"filter"_k, {formula([&](Arguments args465) mutable -> V {
                V v_c = args465[0];
                return root[L"isKanji"_k]({v_c});
            })});
            V v_big = (v_kan[L"length"_k] ? v_kan[V(0)] : ([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : flatten({v_t0})[V(0)];})(flatten({v_t0}).invoke(L"filter"_k, {formula([&](Arguments args466) mutable -> V {
                V v_c = args466[0];
                return ([&](V t)->V{return bool(t) ? V(!root[L"isSmallKana"_k]({v_c})) : t;})(V(!root[L"isPunct"_k]({v_c})));
            })})[V(0)])));
            V v_bs = minimum({(v_H * V(0.95)), (v_W * (v_port ? V(1.05) : V(0.7)))});
            V v_bx = ((v_W / V(2)) + ((v_Pm[L"side"_k] * v_W) * (v_port ? V(0.12) : V(0.2))));
            V v_by = (v_H * V(0.5));
            V v_lineC = (V(v_Pm[L"col"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"sub"_k]);
            V v_cin = (v_tin({v_env, V(0), V(0.5), v_E[L"outCubic"_k]}) * v_out);
            if(([&](V t)->V{return bool(t) ? V(v_cin > V(0.01)) : t;})(([&](V t)->V{return bool(t) ? v_big : t;})(V(v_env[L"pass"_k] == L"main"_v)))){
                V v_K = v_Pm[L"rings"_k];
                V v_gap = (v_bs * V(0.03));
                V v_lw = maximum({V(1.2), (v_bs * V(0.0028))});
                V v_ph = ((((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) % V(1)) + V(1)) % V(1));
                V v_grow = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.9))})});
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"font"_k) = root[L"fontCSS"_k]({v_Pm[L"fb"_k], v_bs}));
                (v_ctx.at(L"textAlign"_k) = L"center"_v);
                (v_ctx.at(L"textBaseline"_k) = L"middle"_v);
                (v_ctx.at(L"lineJoin"_k) = L"round"_v);
                for(V v_k = v_K; V(v_k >= V(1)); (v_k--)){
                    verifyBudget();
                    V v_wk = ((((V(2) * v_gap) * ((v_k - V(1)) + v_ph)) * v_grow) + (v_gap * V(0.6)));
                    V v_a = (((V(v_k == v_K) ? (V(1) - v_ph) : V(1)) * (V(1) - (V(0.1) * v_k))) * v_cin);
                    if(V(v_a <= V(0.01))){
                        continue;
                    }
                    (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.8)));
                    (v_ctx.at(L"strokeStyle"_k) = v_lineC);
                    (v_ctx.at(L"lineWidth"_k) = (v_wk + v_lw));
                    v_ctx.invoke(L"strokeText"_k, {v_big, v_bx, v_by});
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.94) * v_cin));
                    (v_ctx.at(L"strokeStyle"_k) = v_sc[L"bg"_k]);
                    (v_ctx.at(L"lineWidth"_k) = maximum({V(0.1), (v_wk - v_lw)}));
                    v_ctx.invoke(L"strokeText"_k, {v_big, v_bx, v_by});
                }
                (v_ctx.at(L"globalAlpha"_k) = (V(0.94) * v_cin));
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                v_ctx.invoke(L"fillText"_k, {v_big, v_bx, v_by});
                (v_ctx.at(L"globalAlpha"_k) = v_cin);
                (v_ctx.at(L"strokeStyle"_k) = v_lineC);
                (v_ctx.at(L"lineWidth"_k) = (v_lw * V(1.6)));
                v_ctx.invoke(L"strokeText"_k, {v_big, v_bx, v_by});
                v_ctx.invoke(L"restore"_k);
            }
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(6) : V(8))});
            V v_o = record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.25)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * (v_port ? V(0.8) : V(0.5))), (v_H * V(0.3)), v_o}), (v_u * V(0.12))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_tx = (v_port ? (v_W / V(2)) : ((v_W / V(2)) - ((v_Pm[L"side"_k] * v_W) * V(0.2))));
            V v_ty = (V(v_Pm[L"place"_k] == L"low"_v) ? (v_H * (v_port ? V(0.78) : V(0.7))) : (v_H / V(2)));
            V v_mx = root[L"clamp"_k]({v_tx, ((v_W * V(0.06)) + (v_m[L"w"_k] / V(2))), ((v_W * V(0.94)) - (v_m[L"w"_k] / V(2)))});
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_mx}, {L"y"_k, v_ty}, {L"color"_k, v_sc[L"fg"_k]}}), v_o})});
            V v_la = (v_tin({v_env, V(0.3), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            if(([&](V t)->V{return bool(t) ? V(v_la > V(0)) : t;})(v_bb)){
                V v_ls = (v_smallSize({v_env}) * V(0.9));
                v_env.invoke(L"line"_k, {list({list({v_bb[L"x0"_k], (v_bb[L"y0"_k] - (v_ls * V(1.2)))}), list({(v_bb[L"x0"_k] + ((v_bb[L"x1"_k] - v_bb[L"x0"_k]) * v_la)), (v_bb[L"y0"_k] - (v_ls * V(1.2)))})}), v_lineC, maximum({V(1), (v_u * V(0.0015))}), V(0.8), V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L""_v + string(v_big) + L"  ─  No."_v + string(v_lineNo({v_env})))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, v_bb[L"x0"_k]}, {L"y"_k, (v_bb[L"y0"_k] - (v_ls * V(2.3)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_la}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    })});
    auto* state_v__hcv_2 = pool->make(V{});
    (*state_v__hcv_2) = V(nullptr);
    V v_coverage = formula([=](Arguments args467) mutable -> V {
        V v_text = args467[0];
        V v_font = args467[1];
        V v_lead = args467[2];
        V v_track = args467[3];
        return v_memo({(((((((L"cov|"_v + v_text) + L"|"_v) + v_font) + L"|"_v) + v_lead) + L"|"_v) + v_track), formula([=](Arguments ) mutable -> V {
            V v_S = V(64);
            V v_lay = root[L"layoutText"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, v_S}, {L"lead"_k, v_lead}, {L"track"_k, v_track}})});
            V v_pad = V(8);
            V v_cw = (V(std::ceil((v_lay[L"W"_k]).number())) + (v_pad * V(2)));
            V v_ch = (V(std::ceil((v_lay[L"H"_k]).number())) + (v_pad * V(2)));
            try{
                if(V(!(*state_v__hcv_2))){
                    ((*state_v__hcv_2) = makeCanvas());
                }
            }catch(const std::exception&){
                return V(nullptr);
            }
            ((*state_v__hcv_2).at(L"width"_k) = v_cw);
            ((*state_v__hcv_2).at(L"height"_k) = v_ch);
            V v_x = (*state_v__hcv_2).invoke(L"getContext"_k, {L"2d"_v, record({{L"willReadFrequently"_k, V(true)}})});
            v_x.invoke(L"clearRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_x.at(L"font"_k) = root[L"fontCSS"_k]({v_font, v_S}));
            (v_x.at(L"textAlign"_k) = L"center"_v);
            (v_x.at(L"textBaseline"_k) = L"middle"_v);
            (v_x.at(L"fillStyle"_k) = L"#fff"_v);
            V sourceentry469 = v_lay;
            for(V entry469 : sourceentry469.each()){
                verifyBudget();
                V v_g = entry469;
                if(([&](V t)->V{return bool(t) ? V(v_g[L"ch"_k] != L"　"_v) : t;})(V(v_g[L"ch"_k] != L" "_v))){
                    v_x.invoke(L"fillText"_k, {v_g[L"ch"_k], ((v_cw / V(2)) + v_g[L"x"_k]), ((v_ch / V(2)) + v_g[L"y"_k])});
                }
            }
            V v_d = v_x.invoke(L"getImageData"_k, {V(0), V(0), v_cw, v_ch})[L"data"_k];
            V v_a = array((v_cw * v_ch));
            for(V v_i = V(0); V(v_i < v_a[L"length"_k]); (v_i++)){
                verifyBudget();
                (v_a.at(v_i) = v_d[((v_i * V(4)) + V(3))]);
            }
            return record({{L"S"_k, v_S}, {L"cw"_k, v_cw}, {L"ch"_k, v_ch}, {L"a"_k, v_a}});
        })});
    });
    v_reg({L"halftoneBig"_v, record({
        {L"name"_k, L"網点巨大文字"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"treat"_k, V(false)},
        {L"emph"_k, V(1.3)},
        {L"ae"_k, L"huge"_v},
        {L"fits"_k, formula([=](Arguments args470) mutable -> V {
            V v_n = args470[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(10)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"blur"_k, V(1)}, {L"wipe"_k, V(1)}, {L"slice"_k, V(0.6)}, {L"stretch"_k, V(0.6)}, {L"assemble"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args471) mutable -> V {
            V v_rng = args471[0];
            V v_cut = args471[1];
            V v_st = args471[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"duo"_v, L"duo"_v, L"tone"_v})})}, {L"ang"_k, ([&]()->V{V before185379=v_rng.invoke(L"range"_k, {V(15), V(40)});return before185379 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"dot"_v, L"dot"_v, L"line"_v})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.4), V(0.8)})}, {L"crop"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}});
        })},
        {L"render"_k, formula([=](Arguments args472) mutable -> V {
            V v_env = args472[0];
            V item473 = v_env;
            V v_W = item473[L"W"_k];
            V v_H = item473[L"H"_k];
            V v_sc = item473[L"sc"_k];
            V v_ctx = item473[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(4) : V(5))});
            V v_o = record({{L"track"_k, (-V(0.02))}, {L"lead"_k, V(0.98)}});
            V v_fitW = (v_Pm[L"crop"_k] ? V(1.12) : V(0.9));
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * v_fitW), (v_H * (v_port ? V(0.6) : V(0.8))), v_o}), (v_u * V(0.7))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_dotC = ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(list({v_sc[L"fg"_k], v_lightOf({v_sc})}).invoke(L"find"_k, {formula([&](Arguments args474) mutable -> V {
                V v_c = args474[0];
                return V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(3));
            })}));
            V v_duoC = ([&](V t)->V{return bool(t) ? t : v_sc[L"sub"_k];})(list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}).invoke(L"find"_k, {formula([&](Arguments args475) mutable -> V {
                V v_c = args475[0];
                return ([&](V t)->V{return bool(t) ? V(v_c != v_dotC) : t;})(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.6)) : t;})(v_c));
            })}));
            V v_it = formula([=](Arguments ) mutable -> V {
                return assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_dotC}, {L"mi"_k, V(0)}}), v_o});
            });
            if(V(v_Pm[L"mode"_k] == L"duo"_v)){
                V v_d = (v_size * V(0.045));
                root[L"mainDraw"_k]({v_env, assign({v_it({}), record({{L"x"_k, ((v_W / V(2)) + v_d)}, {L"y"_k, ((v_H / V(2)) + v_d)}, {L"color"_k, v_duoC}, {L"ghost"_k, V(false)}})})});
            }
            V v_cov = v_coverage({v_text, v_Pm[L"font"_k], v_o[L"lead"_k], v_o[L"track"_k]});
            if(([&](V t)->V{return bool(t) ? t : V(!v_cov);})(V(v_env[L"pass"_k] != L"main"_v))){
                return root[L"mainDraw"_k]({v_env, v_it({})});
            }
            V v_pitch = maximum({V(6), (v_size * V(0.068))});
            V v_a = (v_Pm[L"ang"_k] * root[L"DEG"_k]);
            V v_ca = V(std::cos((v_a).number()));
            V v_sa = V(std::sin((v_a).number()));
            V v_grow = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.7))})}) * (V(1) - (V(0.6) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_ph = (v_env[L"ltb"_k] * v_Pm[L"speed"_k]);
            V v_k = (v_cov[L"S"_k] / v_size);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_R = ((V(std::hypot((v_m[L"w"_k]).number(), (v_m[L"h"_k]).number())) / V(2)) + v_pitch);
            V v_N = V(std::ceil(((v_R / v_pitch)).number()));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            V v_cnt = V(0);
            for(V v_j = (-v_N); ([&](V t)->V{return bool(t) ? V(v_cnt < V(4000)) : t;})(V(v_j <= v_N)); (v_j++)){
                verifyBudget();
                for(V v_i = (-v_N); ([&](V t)->V{return bool(t) ? V(v_cnt < V(4000)) : t;})(V(v_i <= v_N)); (v_i++)){
                    verifyBudget();
                    V v_lx = (v_i * v_pitch);
                    V v_ly = (v_j * v_pitch);
                    V v_x = ((v_cx + (v_lx * v_ca)) - (v_ly * v_sa));
                    V v_y = ((v_cy + (v_lx * v_sa)) + (v_ly * v_ca));
                    V v_px = round((((v_x - v_cx) * v_k) + (v_cov[L"cw"_k] / V(2))));
                    V v_py = round((((v_y - v_cy) * v_k) + (v_cov[L"ch"_k] / V(2))));
                    if(([&](V t)->V{return bool(t) ? t : V(v_cov[L"a"_k][((v_py * v_cov[L"cw"_k]) + v_px)] < V(60));})(([&](V t)->V{return bool(t) ? t : V(v_py >= v_cov[L"ch"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_px >= v_cov[L"cw"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_py < V(0));})(V(v_px < V(0))))))){
                        continue;
                    }
                    V v_f = (((v_lx / v_R) * V(0.5)) + V(0.5));
                    V v_tone = root[L"clamp"_k]({(V(0.3) + (V(0.7) * (V(0.5) + (V(0.5) * V(std::sin(((((v_f * V(1.6)) - v_ph) * V(3.141592653589793))).number()))))))});
                    V v_r = (((v_pitch * V(0.66)) * V(std::sqrt((v_tone).number()))) * v_grow);
                    if(V(v_r < V(0.4))){
                        continue;
                    }
                    if(V(v_Pm[L"shape"_k] == L"line"_v)){
                        V v_hw = (v_pitch * V(0.5));
                        V v_hh = (v_r * V(0.72));
                        v_ctx.invoke(L"moveTo"_k, {((v_x - (v_hw * v_ca)) + (v_hh * v_sa)), ((v_y - (v_hw * v_sa)) - (v_hh * v_ca))});
                        v_ctx.invoke(L"lineTo"_k, {((v_x + (v_hw * v_ca)) + (v_hh * v_sa)), ((v_y + (v_hw * v_sa)) - (v_hh * v_ca))});
                        v_ctx.invoke(L"lineTo"_k, {((v_x + (v_hw * v_ca)) - (v_hh * v_sa)), ((v_y + (v_hw * v_sa)) + (v_hh * v_ca))});
                        v_ctx.invoke(L"lineTo"_k, {((v_x - (v_hw * v_ca)) - (v_hh * v_sa)), ((v_y - (v_hw * v_sa)) + (v_hh * v_ca))});
                        v_ctx.invoke(L"closePath"_k);
                    }else{
                        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
                        v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), root[L"TAU"_k]});
                    }
                    (v_cnt++);
                }
            }
            if(V(!v_cnt)){
                v_ctx.invoke(L"rect"_k, {(-V(10)), (-V(10)), V(1), V(1)});
            }
            v_ctx.invoke(L"clip"_k);
            V v_bb = root[L"mainDraw"_k]({v_env, assign({v_it({}), record({{L"stroke"_k, (v_pitch * V(0.5))}, {L"strokeColor"_k, v_dotC}, {L"strokeUnder"_k, V(true)}})})});
            v_ctx.invoke(L"restore"_k);
            return v_bb;
        })}
    })});
    v_reg({L"stencil"_v, record({
        {L"name"_k, L"ステンシル"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, V(false)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args477) mutable -> V {
            V v_n = args477[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.8)}, {L"wipe"_k, V(1.4)}, {L"blur"_k, V(0.8)}, {L"slice"_k, V(0.4)}, {L"pop"_k, V(0.4)}, {L"assemble"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args478) mutable -> V {
            V v_rng = args478[0];
            V v_cut = args478[1];
            V v_st = args478[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"fg"_v, L"accent"_v})})}, {L"drips"_k, v_rng.invoke(L"int"_k, {V(1), V(3)})}, {L"marks"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(3)), V(3)})}});
        })},
        {L"render"_k, formula([=](Arguments args479) mutable -> V {
            V v_env = args479[0];
            V item480 = v_env;
            V v_W = item480[L"W"_k];
            V v_H = item480[L"H"_k];
            V v_sc = item480[L"sc"_k];
            V v_ctx = item480[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_u = v_U({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_cut[L"text"_k], (v_port ? V(4) : V(7))});
            V v_o = record({{L"track"_k, V(0.08)}, {L"lead"_k, V(1.12)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * (v_port ? V(0.5) : V(0.56))), v_o}), (v_u * V(0.32))});
            V v_m = root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})});
            V v_out = v_tout({v_env});
            V v_col = (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.8)) : t;})(V(v_Pm[L"col"_k] == L"accent"_v)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
            V v_it = formula([=](Arguments ) mutable -> V {
                return assign({record({{L"text"_k, v_text}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"rot"_k, v_Pm[L"tilt"_k]}, {L"color"_k, v_col}, {L"mi"_k, V(0)}}), v_o});
            });
            V v_x0 = ((v_W / V(2)) - (v_m[L"w"_k] / V(2)));
            V v_x1 = ((v_W / V(2)) + (v_m[L"w"_k] / V(2)));
            V v_y0 = ((v_H / V(2)) - (v_m[L"h"_k] / V(2)));
            V v_y1 = ((v_H / V(2)) + (v_m[L"h"_k] / V(2)));
            V v_lay = v_m[L"lay"_k];
            V v_tr = (v_Pm[L"tilt"_k] * root[L"DEG"_k]);
            V v_ct = V(std::cos((v_tr).number()));
            V v_st2 = V(std::sin((v_tr).number()));
            V v_boxes = list({});
            V sourceentry482 = v_lay;
            for(V entry482 : sourceentry482.each()){
                verifyBudget();
                V v_g = entry482;
                if(([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_g[L"ch"_k]})) : t;})(([&](V t)->V{return bool(t) ? V(v_g[L"ch"_k] != L"　"_v) : t;})(V(v_g[L"ch"_k] != L" "_v)))){
                    v_boxes.invoke(L"push"_k, {record({{L"lx"_k, v_g[L"x"_k]}, {L"ly"_k, v_g[L"y"_k]}, {L"w"_k, v_g[L"w"_k]}, {L"h"_k, v_g[L"h"_k]}, {L"x"_k, (((v_W / V(2)) + (v_g[L"x"_k] * v_ct)) - (v_g[L"y"_k] * v_st2))}, {L"y"_k, (((v_H / V(2)) + (v_g[L"x"_k] * v_st2)) + (v_g[L"y"_k] * v_ct))}})});
                }
            }
            V v_sw = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.3)), V(0.35), V(0.9)});
            V v_f = v_E[L"inOutSine"_k]({root[L"clamp"_k]({((v_lt - V(0.05)) / v_sw)})});
            V v_head = (V(v_Pm[L"dir"_k] > V(0)) ? root[L"lerp"_k]({(v_x0 - (v_size * V(0.3))), (v_x1 + (v_size * V(0.3))), v_f}) : root[L"lerp"_k]({(v_x1 + (v_size * V(0.3))), (v_x0 - (v_size * V(0.3))), v_f}));
            if(v_Pm[L"marks"_k]){
                V v_a = (v_tin({v_env, V(0), V(0.35), v_E[L"outCubic"_k]}) * v_out);
                V v_L = (v_size * V(0.18));
                V v_lw = maximum({V(1), (v_u * V(0.0016))});
                V v_p = (v_size * V(0.28));
                V sourceentry483 = list({list({(v_x0 - v_p), (v_y0 - v_p)}), list({(v_x1 + v_p), (v_y0 - v_p)}), list({(v_x1 + v_p), (v_y1 + v_p)}), list({(v_x0 - v_p), (v_y1 + v_p)})});
                for(V entry483 : sourceentry483.each()){
                    verifyBudget();
                    V item484 = entry483;
                    V v_cx = item484[0u];
                    V v_cy = item484[1u];
                    v_env.invoke(L"line"_k, {list({list({(v_cx - v_L), v_cy}), list({(v_cx + v_L), v_cy})}), v_sc[L"sub"_k], v_lw, v_a, V(false)});
                    v_env.invoke(L"line"_k, {list({list({v_cx, (v_cy - v_L)}), list({v_cx, (v_cy + v_L)})}), v_sc[L"sub"_k], v_lw, v_a, V(false)});
                    v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_L * V(0.45)), V(nullptr), v_sc[L"sub"_k], v_lw, v_a, V(false)});
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + string(v_lineNo({v_env})) + L"  /  "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]})))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_smallSize({v_env})}, {L"track"_k, V(0.25)}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_x0 - v_p) + (v_L * V(1.4)))}, {L"y"_k, (v_y0 - v_p)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            if(V(v_Pm[L"dir"_k] > V(0))){
                v_ctx.invoke(L"rect"_k, {(-v_W), (-v_H), (v_head + v_W), (v_H * V(3))});
            }else{
                v_ctx.invoke(L"rect"_k, {v_head, (-v_H), (v_W * V(2)), (v_H * V(3))});
            }
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(-v_W), (-v_H), (v_W * V(3)), (v_H * V(3))});
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {v_tr});
            V v_bw = (v_size * V(0.05));
            v_boxes.invoke(L"forEach"_k, {formula([&](Arguments args485) mutable -> V {
                V v_b = args485[0];
                V v_i = args485[1];
                V v_vx = (v_b[L"lx"_k] + ((((v_i % V(3)) - V(1)) * v_b[L"w"_k]) * V(0.06)));
                v_ctx.invoke(L"rect"_k, {(v_vx - (v_bw / V(2))), (v_b[L"ly"_k] - (v_b[L"h"_k] * V(0.62))), v_bw, (v_b[L"h"_k] * V(1.24))});
                if((v_i % V(2))){
                    V v_hy = ((v_b[L"ly"_k] - (v_b[L"h"_k] * V(0.06))) - (v_bw / V(2)));
                    v_ctx.invoke(L"rect"_k, {(v_b[L"lx"_k] - (v_b[L"w"_k] * V(0.62))), v_hy, ((v_vx - (v_bw / V(2))) - (v_b[L"lx"_k] - (v_b[L"w"_k] * V(0.62)))), v_bw});
                    v_ctx.invoke(L"rect"_k, {(v_vx + (v_bw / V(2))), v_hy, ((v_b[L"lx"_k] + (v_b[L"w"_k] * V(0.62))) - (v_vx + (v_bw / V(2)))), v_bw});
                }
                return {};
            })});
            v_ctx.invoke(L"setTransform"_k, {v_ctx.invoke(L"getTransform"_k).invoke(L"rotate"_k, {(-v_Pm[L"tilt"_k])}).invoke(L"translate"_k, {((-v_W) / V(2)), ((-v_H) / V(2))})});
            v_ctx.invoke(L"clip"_k, {L"evenodd"_v});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it({})});
            v_ctx.invoke(L"restore"_k);
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return v_bb;
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {v_tr});
            v_ctx.invoke(L"translate"_k, {((-v_W) / V(2)), ((-v_H) / V(2))});
            (v_ctx.at(L"fillStyle"_k) = v_col);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_out));
            v_ctx.invoke(L"beginPath"_k);
            v_boxes.invoke(L"forEach"_k, {formula([&](Arguments args486) mutable -> V {
                V v_b = args486[0];
                V v_i = args486[1];
                for(V v_k = V(0); V(v_k < V(22)); (v_k++)){
                    verifyBudget();
                    V v_ang = (root[L"r"_k]({v_s, v_i, v_k, V(1)}) * root[L"TAU"_k]);
                    V v_rr = (V(0.5) + (root[L"r"_k]({v_s, v_i, v_k, V(2)}) * V(0.35)));
                    V v_x = (((v_W / V(2)) + v_b[L"lx"_k]) + (((V(std::cos((v_ang).number())) * v_b[L"w"_k]) * v_rr) * V(0.62)));
                    V v_y = (((v_H / V(2)) + v_b[L"ly"_k]) + (((V(std::sin((v_ang).number())) * v_b[L"h"_k]) * v_rr) * V(0.62)));
                    if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_x < v_head) : t;})(V(v_Pm[L"dir"_k] < V(0)));})(([&](V t)->V{return bool(t) ? V(v_x > v_head) : t;})(V(v_Pm[L"dir"_k] > V(0))))){
                        continue;
                    }
                    V v_r = (v_size * (V(0.004) + (root[L"r"_k]({v_s, v_i, v_k, V(3)}) * V(0.008))));
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), root[L"TAU"_k]});
                }
                return {};
            })});
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"globalAlpha"_k) = v_out);
            for(V v_d = V(0); ([&](V t)->V{return bool(t) ? v_boxes[L"length"_k] : t;})(V(v_d < v_Pm[L"drips"_k])); (v_d++)){
                verifyBudget();
                V v_b = v_boxes[(root[L"h"_k]({v_s, v_d, V(7)}) % v_boxes[L"length"_k])];
                V v_dx = (((v_W / V(2)) + v_b[L"lx"_k]) + ((root[L"rs"_k]({v_s, v_d, V(8)}) * v_b[L"w"_k]) * V(0.3)));
                V v_top = (((v_H / V(2)) + v_b[L"ly"_k]) + (v_b[L"h"_k] * V(0.35)));
                V v_t1 = ((V(0.3) + (v_d * V(0.25))) + ((V(v_Pm[L"dir"_k] > V(0)) ? ((v_dx - v_x0) / maximum({V(1), (v_x1 - v_x0)})) : ((v_x1 - v_dx) / maximum({V(1), (v_x1 - v_x0)}))) * v_sw));
                V v_L = ((v_size * root[L"rr"_k]({V(0.25), V(0.55), v_s, v_d, V(9)})) * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - v_t1) / V(1.4))})}));
                if(V(v_L <= V(1))){
                    continue;
                }
                V v_w0 = (v_size * V(0.035));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(v_dx - (v_w0 / V(2))), v_top});
                v_ctx.invoke(L"lineTo"_k, {(v_dx + (v_w0 / V(2))), v_top});
                v_ctx.invoke(L"lineTo"_k, {(v_dx + (v_w0 * V(0.35))), (v_top + v_L)});
                v_ctx.invoke(L"lineTo"_k, {(v_dx - (v_w0 * V(0.35))), (v_top + v_L)});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_dx, (v_top + v_L), (v_w0 * V(0.6)), V(0), root[L"TAU"_k]});
                v_ctx.invoke(L"fill"_k);
            }
            v_ctx.invoke(L"restore"_k);
            if(([&](V t)->V{return bool(t) ? V(v_f < V(1)) : t;})(V(v_f > V(0)))){
                for(V v_k = V(0); V(v_k < V(24)); (v_k++)){
                    verifyBudget();
                    V v_yy = root[L"lerp"_k]({v_y0, v_y1, root[L"r"_k]({v_s, v_k, v_env[L"step"_k], V(11)})});
                    V v_xx = (v_head + ((root[L"rs"_k]({v_s, v_k, v_env[L"step"_k], V(12)}) * v_size) * V(0.25)));
                    v_env.invoke(L"circle"_k, {v_xx, v_yy, (v_size * (V(0.01) + (root[L"r"_k]({v_s, v_k, V(13)}) * V(0.02)))), v_col, V(nullptr), V(0), (V(0.35) * v_out), V(false)});
                }
            }
            return v_bb;
        })}
    })});
}
}
