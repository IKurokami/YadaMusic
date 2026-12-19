// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_layoutsA
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_layoutsA(V root){
    V v_segBounds=deferred();
    V v_split2=deferred();
    V v_splitK=deferred();
    V v_segsPartial=deferred();
    V v_dash=deferred();
    V v_fastRow=deferred();
    V v_memo=deferred();
    V v_bubblePoly=deferred();
    V v_sealGlyphs=deferred();
    V v_clipHalf=deferred();
    V v_arrowHead=deferred();
    V v_magnifier=deferred();
    V v_noteIcon=deferred();
    V v_ticketParts=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"layoutsA"_v;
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
    V v_pad2 = formula([=](Arguments args5) mutable -> V {
        V v_n = args5[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_lineNo = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        return v_pad2({(maximum({V(0), (v_env[L"cut"_k][L"line"_k] | V(0))}) + V(1))});
    });
    V v_bodyF = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_monoF = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_fontsOf = formula([=](Arguments args9) mutable -> V {
        V v_st = args9[0];
        V v_roles = args9[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_tin = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        V v_d = fallback(args10[1], V(0));
        V v_len = fallback(args10[2], V(0.4));
        V v_ease = fallback(args10[3], v_E[L"outExpo"_k]);
        return v_ease({root[L"clamp"_k]({((v_env[L"lt"_k] - v_d) / maximum({V(0.01), v_len}))})});
    });
    V v_tout = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_meas = formula([=](Arguments args12) mutable -> V {
        V v_text = args12[0];
        V v_font = args12[1];
        V v_size = args12[2];
        V v_o = args12[3];
        return root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, v_size}}), ([&](V t)->V{return bool(t) ? t : record();})(v_o)})});
    });
    V v_box = formula([=](Arguments args13) mutable -> V {
        V v_x0 = args13[0];
        V v_y0 = args13[1];
        V v_x1 = args13[2];
        V v_y1 = args13[3];
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"boxes"_k, list({})}});
    });
    V v_smallSize = formula([=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        return root[L"clamp"_k]({(v_U({v_env}) * V(0.024)), V(14), V(34)});
    });
    V v_romajiOf = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        if(regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_env[L"cut"_k][L"text"_k]})){
            return V(nullptr);
        }
        V v_r = root[L"romaji"_k]({v_strip({v_env[L"cut"_k][L"text"_k]})});
        return (v_r ? v_r.invoke(L"toUpperCase"_k) : V(nullptr));
    });
    V v_hasLatin = formula([=](Arguments args16) mutable -> V {
        V v_t = args16[0];
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_t});
    });
    V v_flat = formula([=](Arguments args17) mutable -> V {
        V v_t = args17[0];
        return (v_hasLatin({v_t}) ? string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}) : v_strip({v_t}));
    });
    V v_onCol = formula([=](Arguments args18) mutable -> V {
        V v_sc = args18[0];
        V v_plate = args18[1];
        V v_a = root[L"contrast"_k]({v_sc[L"bg"_k], v_plate});
        V v_b = root[L"contrast"_k]({v_sc[L"fg"_k], v_plate});
        if(V(maximum({v_a, v_b}) >= V(2.4))){
            return (V(v_a >= v_b) ? v_sc[L"bg"_k] : v_sc[L"fg"_k]);
        }
        return (V(root[L"lum"_k]({v_plate}) > V(0.5)) ? L"#111111"_v : L"#FFFFFF"_v);
    });
    V v_altCopy = formula([=](Arguments args19) mutable -> V {
        V v_env = args19[0];
        V v_c = v_env[L"cut"_k];
        if(([&](V t)->V{return bool(t) ? V(v_strip({v_c[L"lineText"_k]}) != v_strip({v_c[L"text"_k]})) : t;})(v_c[L"lineText"_k])){
            return v_c[L"lineText"_k];
        }
        return ([&](V t)->V{return bool(t) ? t : (L"No."_v + v_lineNo({v_env}));})(([&](V t)->V{return bool(t) ? t : v_romajiOf({v_env});})(v_c[L"note"_k]));
    });
    V v_isBad = formula([=](Arguments args20) mutable -> V {
        V v_c = args20[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L" "_v);})(([&](V t)->V{return bool(t) ? t : V(v_c == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_c});})(root[L"isSmallKana"_k]({v_c}))));
    });
    bindFormula(v_segBounds, [=](Arguments args21) mutable -> V {
        V v_t = args21[0];
        V v_out = collection(V{});
        V v_i = V(0);
        try{
            V sourceentry22 = (root[L"segments"_k] ? root[L"segments"_k]({v_t}) : list({v_t}));
            for(V entry22 : sourceentry22.each()){
                verifyBudget();
                V v_sg = entry22;
                (v_i += flatten({v_sg})[L"length"_k]);
                v_out.invoke(L"add"_k, {v_i});
            }
        }catch(const std::exception&){
        }
        return v_out;
    });
    bindFormula(v_split2, [=](Arguments args23) mutable -> V {
        V v_word = args23[0];
        V v_force = args23[1];
        V v_chars = flatten({v_word});
        V v_n = v_chars[L"length"_k];
        V v_sb = v_segBounds({v_word});
        V v_best = maximum({V(1), V(std::floor(((v_n / V(2))).number()))});
        V v_bs = (-V(1000000000));
        for(V v_c = V(1); V(v_c < v_n); (v_c++)){
            verifyBudget();
            V v_a = v_chars[(v_c - V(1))];
            V v_b = v_chars[v_c];
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(!root[L"isKanji"_k]({v_b})) : t;})(V(v_c == (v_n - V(1))));})(([&](V t)->V{return bool(t) ? V(!root[L"isKanji"_k]({v_a})) : t;})(V(v_c == V(1)))) : t;})(V(!v_force))){
                continue;
            }
            V v_s = ((-V(std::abs(((v_c - (v_n / V(2)))).number()))) * V(0.9));
            if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(!([&](V t)->V{return bool(t) ? root[L"isOpenPunct"_k]({v_a}) : t;})(root[L"isOpenPunct"_k])) : t;})(([&](V t)->V{return bool(t) ? V(v_a != L"ー"_v) : t;})(root[L"isPunct"_k]({v_a})));})(([&](V t)->V{return bool(t) ? t : V(v_a == L"　"_v);})(V(v_a == L" "_v)))){
                (v_s += V(5));
            }
            if(([&](V t)->V{return bool(t) ? V(!v_isBad({v_b})) : t;})(([&](V t)->V{return bool(t) ? V(!root[L"isHira"_k]({v_b})) : t;})(root[L"isHira"_k]({v_a})))){
                (v_s += V(3));
            }
            if(v_sb.invoke(L"has"_k, {v_c})){
                (v_s += V(2));
            }
            if(v_isBad({v_b})){
                (v_s -= V(6));
            }
            if(([&](V t)->V{return bool(t) ? root[L"isKanji"_k]({v_b}) : t;})(root[L"isKanji"_k]({v_a}))){
                (v_s -= V(2));
            }
            if(([&](V t)->V{return bool(t) ? root[L"isHira"_k]({v_b}) : t;})(root[L"isKanji"_k]({v_a}))){
                (v_s -= (v_sb.invoke(L"has"_k, {v_c}) ? V(0.5) : V(2.5)));
            }
            if(([&](V t)->V{return bool(t) ? V(!v_sb.invoke(L"has"_k, {v_c})) : t;})(([&](V t)->V{return bool(t) ? root[L"isHira"_k]({v_b}) : t;})(root[L"isHira"_k]({v_a})))){
                (v_s -= V(2.5));
            }
            if(V(v_s > v_bs)){
                (v_bs = v_s);
                (v_best = v_c);
            }
        }
        if(([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_word})) : t;})(([&](V t)->V{return bool(t) ? V(v_bs < (-V(1.5))) : t;})(V(!v_force)))){
            return list({v_word});
        }
        return list({v_chars.invoke(L"slice"_k, {V(0), v_best}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k), v_chars.invoke(L"slice"_k, {v_best}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k)}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
    });
    bindFormula(v_splitK, [=](Arguments args24) mutable -> V {
        V v_text = args24[0];
        V v_k = args24[1];
        V v_force = args24[2];
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        if(V(!v_t)){
            return list({L""_v});
        }
        V v_latin = v_hasLatin({v_t});
        V v_words = (v_latin ? v_t.invoke(L"split"_k, {regex(L"\\s+", L"")}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}) : (root[L"chunkText"_k] ? root[L"chunkText"_k]({v_t}) : list({v_t})).invoke(L"map"_k, {formula([&](Arguments args25) mutable -> V {
            V v_w = args25[0];
            return v_w.invoke(L"trim"_k);
        })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}));
        if(V(!v_words[L"length"_k])){
            (v_words = list({v_t}));
        }
        (v_k = maximum({V(1), minimum({v_k, root[L"glyphCount"_k]({v_t})})}));
        V v_hard = collection(V{});
        for(V v_guard = V(0); ([&](V t)->V{return bool(t) ? V(v_guard < V(16)) : t;})(V(v_words[L"length"_k] < v_k)); (v_guard++)){
            verifyBudget();
            V v_bi = (-V(1));
            V v_bl = V(1);
            v_words.invoke(L"forEach"_k, {formula([&](Arguments args26) mutable -> V {
                V v_w = args26[0];
                V v_i = args26[1];
                V v_l = root[L"glyphCount"_k]({v_w});
                if(([&](V t)->V{return bool(t) ? V(!v_hard.invoke(L"has"_k, {v_w})) : t;})(V(v_l > v_bl))){
                    (v_bl = v_l);
                    (v_bi = v_i);
                }
                return {};
            })});
            if(V(v_bi < V(0))){
                break;
            }
            V v_parts = (v_latin ? list({v_words[v_bi]}) : v_split2({v_words[v_bi]}));
            if(([&](V t)->V{return bool(t) ? V(!v_latin) : t;})(([&](V t)->V{return bool(t) ? V(v_words[L"length"_k] < v_force) : t;})(([&](V t)->V{return bool(t) ? v_force : t;})(V(v_parts[L"length"_k] < V(2)))))){
                (v_parts = v_split2({v_words[v_bi], V(true)}));
            }
            if(V(v_parts[L"length"_k] < V(2))){
                v_hard.invoke(L"add"_k, {v_words[v_bi]});
                continue;
            }
            v_words.call(L"splice"_k, flatten({list({v_bi}), list({V(1)}), v_parts}).items());
        }
        if(V(v_k <= V(1))){
            return list({v_words.invoke(L"join"_k, {(v_latin ? L" "_v : L""_v)})});
        }
        if(V(v_words[L"length"_k] <= v_k)){
            return v_words;
        }
        V v_part = formula([=](Arguments args27) mutable -> V {
            V v_ws = args27[0];
            V v_lens = v_ws.invoke(L"map"_k, {formula([&](Arguments args28) mutable -> V {
                V v_w = args28[0];
                return (root[L"glyphCount"_k]({v_w}) + V(0.5));
            })});
            V v_pre = list({V(0)});
            v_lens.invoke(L"forEach"_k, {formula([&](Arguments args29) mutable -> V {
                V v_l = args29[0];
                return v_pre.invoke(L"push"_k, {(v_pre[(v_pre[L"length"_k] - V(1))] + v_l)});
            })});
            V v_n = v_ws[L"length"_k];
            V v_tgt = (v_pre[v_n] / v_k);
            auto* state_v_best_2 = pool->make(V{});
            (*state_v_best_2) = V(nullptr);
            auto* state_v_bestS_3 = pool->make(V{});
            (*state_v_bestS_3) = V(INFINITY);
            auto* state_v_guard_4 = pool->make(V{});
            (*state_v_guard_4) = V(0);
            auto* state_v_rec_5 = pool->make(V{});
            (*state_v_rec_5) = formula([=](Arguments args30) mutable -> V {
                V v_start = args30[0];
                V v_g = args30[1];
                V v_cuts = args30[2];
                if(V((++(*state_v_guard_4)) > V(5000))){
                    return V{};
                }
                if(V(v_g == (v_k - V(1)))){
                    V v_s = V(0);
                    V v_prev = V(0);
                    V sourceentry31 = flatten({v_cuts, list({v_n})});
                    for(V entry31 : sourceentry31.each()){
                        verifyBudget();
                        V v_c = entry31;
                        V v_d = ((v_pre[v_c] - v_pre[v_prev]) - v_tgt);
                        (v_s += (v_d * v_d));
                        (v_prev = v_c);
                    }
                    if(V(v_s < (*state_v_bestS_3))){
                        ((*state_v_bestS_3) = v_s);
                        ((*state_v_best_2) = flatten({v_cuts, list({v_n})}));
                    }
                    return V{};
                }
                for(V v_c = (v_start + V(1)); V(v_c <= (v_n - ((v_k - V(1)) - v_g))); (v_c++)){
                    verifyBudget();
                    (*state_v_rec_5)({v_c, (v_g + V(1)), flatten({v_cuts, list({v_c})})});
                }
                return {};
            });
            (*state_v_rec_5)({V(0), V(0), list({})});
            if(V(!(*state_v_best_2))){
                return v_ws.invoke(L"map"_k, {formula([&](Arguments args32) mutable -> V {
                    V v_w = args32[0];
                    return list({v_w});
                })});
            }
            V v_out = list({});
            V v_prev = V(0);
            V sourceentry33 = (*state_v_best_2);
            for(V entry33 : sourceentry33.each()){
                verifyBudget();
                V v_c = entry33;
                v_out.invoke(L"push"_k, {v_ws.invoke(L"slice"_k, {v_prev, v_c})});
                (v_prev = v_c);
            }
            return v_out;
        });
        V v_groups = v_part({v_words});
        for(V v_it = V(0); V(v_it < V(3)); (v_it++)){
            verifyBudget();
            V v_gl = v_groups.invoke(L"map"_k, {formula([&](Arguments args34) mutable -> V {
                V v_g = args34[0];
                return v_g.invoke(L"reduce"_k, {formula([&](Arguments args35) mutable -> V {
                    V v_a = args35[0];
                    V v_w = args35[1];
                    return (v_a + root[L"glyphCount"_k]({v_w}));
                }), V(0)});
            })});
            V v_mx = maximum(flatten({v_gl}).items());
            V v_mn = minimum(flatten({v_gl}).items());
            if(V(v_mx <= ((v_mn * V(1.7)) + V(1)))){
                break;
            }
            V v_g = v_groups[v_gl.invoke(L"indexOf"_k, {v_mx})];
            V v_bw = V(nullptr);
            v_g.invoke(L"forEach"_k, {formula([&](Arguments args36) mutable -> V {
                V v_w = args36[0];
                if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(root[L"glyphCount"_k]({v_w}) > root[L"glyphCount"_k]({v_bw}));})(V(!v_bw)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"glyphCount"_k]({v_w}) >= V(3)) : t;})(V(!v_hard.invoke(L"has"_k, {v_w}))))){
                    (v_bw = v_w);
                }
                return {};
            })});
            if(V(!v_bw)){
                break;
            }
            V v_parts = (v_latin ? list({v_bw}) : v_split2({v_bw}));
            if(V(v_parts[L"length"_k] < V(2))){
                v_hard.invoke(L"add"_k, {v_bw});
                continue;
            }
            V v_wi = v_words.invoke(L"indexOf"_k, {v_bw});
            v_words.call(L"splice"_k, flatten({list({v_wi}), list({V(1)}), v_parts}).items());
            (v_groups = v_part({v_words}));
        }
        return v_groups.invoke(L"map"_k, {formula([&](Arguments args37) mutable -> V {
            V v_g = args37[0];
            return v_g.invoke(L"join"_k, {(v_latin ? L" "_v : L""_v)});
        })});
    });
    V v_charUnits = formula([=](Arguments args38) mutable -> V {
        V v_text = args38[0];
        V v_out = list({});
        V v_pending = L""_v;
        V sourceentry39 = v_strip({v_text});
        for(V entry39 : sourceentry39.each()){
            verifyBudget();
            V v_ch = entry39;
            if(([&](V t)->V{return bool(t) ? root[L"isOpenPunct"_k]({v_ch}) : t;})(root[L"isOpenPunct"_k])){
                (v_pending += v_ch);
                continue;
            }
            if(([&](V t)->V{return bool(t) ? v_isBad({v_ch}) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_ch);
            }else{
                v_out.invoke(L"push"_k, {(v_pending + v_ch)});
                (v_pending = L""_v);
            }
        }
        if(v_pending){
            if(v_out[L"length"_k]){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_pending);
            }else{
                v_out.invoke(L"push"_k, {v_pending});
            }
        }
        return v_out;
    });
    V v_brk = formula([=](Arguments args40) mutable -> V {
        V v_text = args40[0];
        V v_maxPer = args40[1];
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        V v_n = root[L"glyphCount"_k]({v_t});
        if(V(v_n <= v_maxPer)){
            return v_t;
        }
        return v_splitK({v_t, V(std::ceil(((v_n / v_maxPer)).number()))}).invoke(L"join"_k, {L"\n"_v});
    });
    bindFormula(v_segsPartial, [=](Arguments args41) mutable -> V {
        V v_env = args41[0];
        V v_segs = args41[1];
        V v_e = args41[2];
        V v_col = args41[3];
        V v_lw = args41[4];
        V v_a = fallback(args41[5], V(1));
        V v_ghost = fallback(args41[6], V(false));
        if(V(v_e <= V(0))){
            return V{};
        }
        V v_lens = v_segs.invoke(L"map"_k, {formula([&](Arguments args42) mutable -> V {
            V v_s = args42[0];
            V v_L = V(0);
            for(V v_i = V(1); V(v_i < v_s[L"length"_k]); (v_i++)){
                verifyBudget();
                (v_L += V(std::hypot(((v_s[v_i][V(0)] - v_s[(v_i - V(1))][V(0)])).number(), ((v_s[v_i][V(1)] - v_s[(v_i - V(1))][V(1)])).number())));
            }
            return v_L;
        })});
        V v_tot = ([&](V t)->V{return bool(t) ? t : V(1);})(v_lens.invoke(L"reduce"_k, {formula([&](Arguments args43) mutable -> V {
            V v_x = args43[0];
            V v_y = args43[1];
            return (v_x + v_y);
        }), V(0)}));
        V v_rem = (v_tot * root[L"clamp"_k]({v_e}));
        for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_rem > V(0)) : t;})(V(v_i < v_segs[L"length"_k])); (v_i++)){
            verifyBudget();
            V v_k = minimum({V(1), (v_rem / maximum({V(0.000001), v_lens[v_i]}))});
            v_env.invoke(L"polyPartial"_k, {v_segs[v_i], v_k, v_col, v_lw, v_a, v_ghost});
            (v_rem -= v_lens[v_i]);
        }
        return {};
    });
    bindFormula(v_dash, [=](Arguments args44) mutable -> V {
        V v_env = args44[0];
        V v_x0 = args44[1];
        V v_y0 = args44[2];
        V v_x1 = args44[3];
        V v_y1 = args44[4];
        V v_d = args44[5];
        V v_g = args44[6];
        V v_col = args44[7];
        V v_lw = args44[8];
        V v_a = fallback(args44[9], V(1));
        V v_L = V(std::hypot(((v_x1 - v_x0)).number(), ((v_y1 - v_y0)).number()));
        if(V(v_L < V(1))){
            return V{};
        }
        V v_n = minimum({V(400), V(std::ceil(((v_L / (v_d + v_g))).number()))});
        V v_ux = ((v_x1 - v_x0) / v_L);
        V v_uy = ((v_y1 - v_y0) / v_L);
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_s = (v_i * (v_d + v_g));
            V v_t = minimum({v_L, (v_s + v_d)});
            v_env.invoke(L"line"_k, {list({list({(v_x0 + (v_ux * v_s)), (v_y0 + (v_uy * v_s))}), list({(v_x0 + (v_ux * v_t)), (v_y0 + (v_uy * v_t))})}), v_col, v_lw, v_a, V(false)});
        }
        return {};
    });
    V v_closeLoop = formula([=](Arguments args45) mutable -> V {
        V v_pts = args45[0];
        return v_pts.invoke(L"concat"_k, {list({v_pts[V(0)], v_pts[V(1)]})});
    });
    bindFormula(v_fastRow, [=](Arguments args46) mutable -> V {
        V v_env = args46[0];
        V v_text = args46[1];
        V v_font = args46[2];
        V v_size = args46[3];
        V v_x = args46[4];
        V v_y = args46[5];
        V v_sp = args46[6];
        V v_color = args46[7];
        V v_alpha = args46[8];
        V v_align = fallback(args46[9], L"left"_v);
        if(([&](V t)->V{return bool(t) ? t : root[L"hideDecoText"_k]({v_env, v_text});})(([&](V t)->V{return bool(t) ? t : V(!v_text);})(([&](V t)->V{return bool(t) ? t : V(v_alpha <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        if(V(!V(v_ctx.has(Key((L"letterSpacing"_v).text()))))){
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, v_align}, {L"track"_k, (v_sp / v_size)}, {L"color"_k, v_color}, {L"alpha"_k, v_alpha}, {L"ghost"_k, V(false)}})});
            return V{};
        }
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"font"_k) = root[L"fontCSS"_k]({v_font, v_size}));
        (v_ctx.at(L"letterSpacing"_k) = (v_sp.invoke(L"toFixed"_k, {V(2)}) + L"px"_v));
        (v_ctx.at(L"textAlign"_k) = v_align);
        (v_ctx.at(L"textBaseline"_k) = L"middle"_v);
        (v_ctx.at(L"fillStyle"_k) = v_color);
        (v_ctx.at(L"globalAlpha"_k) = v_alpha);
        v_ctx.invoke(L"fillText"_k, {v_text, v_x, v_y});
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    V v_MEMO = cache();
    V v_SENT = L"\u0001layoutsA"_v;
    bindFormula(v_memo, [=](Arguments args47) mutable -> V {
        V v_key = args47[0];
        V v_fn = args47[1];
        V v_mm = ([&](V t)->V{return bool(t) ? root[L"metrics"_k][L"m"_k] : t;})(root[L"metrics"_k]);
        if(([&](V t)->V{return bool(t) ? V(!v_mm.invoke(L"has"_k, {v_SENT})) : t;})(v_mm)){
            v_MEMO.invoke(L"clear"_k);
            v_mm.invoke(L"set"_k, {v_SENT, V(1)});
        }
        V v_v = v_MEMO.invoke(L"get"_k, {v_key});
        if(V(v_v == V{})){
            (v_v = v_fn({}));
            if(V(v_MEMO[L"size"_k] > V(400))){
                v_MEMO.invoke(L"clear"_k);
            }
            v_MEMO.invoke(L"set"_k, {v_key, v_v});
        }
        return v_v;
    });
    auto* state_v__ic_1 = pool->make(V{});
    (*state_v__ic_1) = V(nullptr);
    V v_inkBox = formula([=](Arguments args48) mutable -> V {
        V v_font = args48[0];
        V v_ch = args48[1];
        return v_memo({(((L"ink|"_v + v_font) + L"|"_v) + v_ch), formula([=](Arguments ) mutable -> V {
            try{
                if(V(!(*state_v__ic_1))){
                    ((*state_v__ic_1) = makeCanvas().invoke(L"getContext"_k, {L"2d"_v}));
                }
            }catch(const std::exception&){
                ((*state_v__ic_1) = V(nullptr));
            }
            if(([&](V t)->V{return bool(t) ? t : V(!(*state_v__ic_1)[L"measureText"_k]);})(V(!(*state_v__ic_1)))){
                return record({{L"l"_k, (-V(0.4))}, {L"r"_k, V(0.4)}, {L"t"_k, (-V(0.45))}, {L"b"_k, V(0.45)}});
            }
            ((*state_v__ic_1).at(L"font"_k) = root[L"fontCSS"_k]({v_font, V(100)}));
            ((*state_v__ic_1).at(L"textAlign"_k) = L"center"_v);
            ((*state_v__ic_1).at(L"textBaseline"_k) = L"middle"_v);
            V v_mm = (*state_v__ic_1).invoke(L"measureText"_k, {v_ch});
            if(([&](V t)->V{return bool(t) ? t : V(!V(v_mm[L"actualBoundingBoxAscent"_k] > (-V(1000000))));})(V(!V(v_mm[L"actualBoundingBoxRight"_k] > (-V(1000000)))))){
                return record({{L"l"_k, (-V(0.4))}, {L"r"_k, V(0.4)}, {L"t"_k, (-V(0.45))}, {L"b"_k, V(0.45)}});
            }
            return record({{L"l"_k, ((-v_mm[L"actualBoundingBoxLeft"_k]) / V(100))}, {L"r"_k, (v_mm[L"actualBoundingBoxRight"_k] / V(100))}, {L"t"_k, ((-v_mm[L"actualBoundingBoxAscent"_k]) / V(100))}, {L"b"_k, (v_mm[L"actualBoundingBoxDescent"_k] / V(100))}});
        })});
    });
    V v_rowW = formula([=](Arguments args50) mutable -> V {
        V v_text = args50[0];
        V v_font = args50[1];
        V v_size = args50[2];
        V v_w = V(0);
        V sourceentry51 = v_text;
        for(V entry51 : sourceentry51.each()){
            verifyBudget();
            V v_ch = entry51;
            (v_w += (root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch}) * v_size));
        }
        return v_w;
    });
    v_reg({L"lowerThird"_v, record({
        {L"name"_k, L"下部テロップ"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args52) mutable -> V {
            V v_n = args52[0];
            return V(v_n <= V(20));
        })},
        {L"portrait"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args53) mutable -> V {
            V v_rng = args53[0];
            V v_cut = args53[1];
            V v_st = args53[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"left"_v, L"left"_v, L"right"_v})})}, {L"bar"_k, v_rng.invoke(L"pick"_k, {list({L"line"_v, L"tab"_v, L"line"_v})})}, {L"label"_k, v_rng.invoke(L"pick"_k, {list({L"romaji"_v, L"no"_v, L"copy"_v})})}, {L"lift"_k, v_rng.invoke(L"range"_k, {V(0), V(0.04)})}});
        })},
        {L"render"_k, formula([=](Arguments args54) mutable -> V {
            V v_env = args54[0];
            V item55 = v_env;
            V v_W = item55[L"W"_k];
            V v_H = item55[L"H"_k];
            V v_sc = item55[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_text = (v_port ? v_brk({v_t0, V(6)}) : (V(v_n > V(13)) ? v_brk({v_t0, V(std::ceil(((v_n / V(2))).number()))}) : v_t0));
            V v_o = record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.14)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * V(0.84)), (v_H * (v_port ? V(0.24) : V(0.3))), v_o}), (v_u * (v_port ? V(0.17) : V(0.14)))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_left = V(v_p[L"side"_k] != L"right"_v);
            V v_mx = (v_W * V(0.07));
            V v_barY = (v_H * ((v_port ? V(0.8) : V(0.83)) - v_p[L"lift"_k]));
            V v_th = maximum({V(3), (v_size * V(0.055))});
            V v_cy = ((v_barY - (v_size * V(0.24))) - (v_m[L"h"_k] / V(2)));
            V v_x = (v_left ? v_mx : (v_W - v_mx));
            V v_reach = ((v_mx + v_m[L"w"_k]) + (v_size * V(0.45)));
            V v_L = ((v_reach * v_tin({v_env, V(0), V(0.55)})) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_L > V(1))){
                v_env.invoke(L"rect"_k, {(v_left ? V(0) : (v_W - v_L)), v_barY, v_L, v_th, v_sc[L"accent"_k], V(1), V(true)});
                V v_sq = (v_th * V(2.6));
                V v_ex = (v_left ? v_L : (v_W - v_L));
                v_env.invoke(L"rect"_k, {(v_ex - (v_sq / V(2))), ((v_barY + (v_th / V(2))) - (v_sq / V(2))), v_sq, v_sq, v_sc[L"accent"_k], V(1), V(true)});
            }
            V v_ls = v_smallSize({v_env});
            V v_la = (v_tin({v_env, V(0.12), V(0.4), v_E[L"outCubic"_k]}) * v_tout({v_env}));
            if(V(v_la > V(0.01))){
                V v_ly = (((v_cy - (v_m[L"h"_k] / V(2))) - (v_size * V(0.22))) - (v_ls * V(0.7)));
                V v_sl = ((((V(1) - v_la) * v_ls) * V(2)) * (v_left ? (-V(1)) : V(1)));
                V v_tag = v_pad2({(maximum({V(0), (v_env[L"cut"_k][L"line"_k] | V(0))}) + V(1))});
                V v_copy = (V(v_p[L"label"_k] == L"romaji"_v) ? ([&](V t)->V{return bool(t) ? t : v_altCopy({v_env});})(v_romajiOf({v_env})) : (V(v_p[L"label"_k] == L"no"_v) ? (L"LINE "_v + v_tag) : v_altCopy({v_env})));
                if(regex(L"^No\\.", L"").invoke(L"test"_k, {v_copy})){
                    (v_copy = root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]}));
                }
                V v_tm = v_meas({v_tag, v_monoF({v_env}), v_ls, record({{L"track"_k, V(0.1)}})});
                V v_cx = (v_x + v_sl);
                if(V(v_p[L"bar"_k] == L"tab"_v)){
                    V v_tw = (v_tm[L"w"_k] + (v_ls * V(1.1)));
                    V v_th2 = (v_ls * V(1.6));
                    v_env.invoke(L"rect"_k, {(v_left ? v_cx : (v_cx - v_tw)), (v_ly - (v_th2 / V(2))), v_tw, v_th2, v_sc[L"ink"_k], v_la, V(false)});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_tag}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.1)}, {L"x"_k, (v_left ? (v_cx + (v_tw / V(2))) : (v_cx - (v_tw / V(2))))}, {L"y"_k, v_ly}, {L"color"_k, v_onCol({v_sc, v_sc[L"ink"_k]})}, {L"alpha"_k, v_la}, {L"ghost"_k, V(false)}})});
                    (v_cx += ((v_tw + (v_ls * V(0.7))) * (v_left ? V(1) : (-V(1)))));
                }else{
                    V v_q = (v_ls * V(0.55));
                    v_env.invoke(L"rect"_k, {(v_left ? v_cx : (v_cx - v_q)), (v_ly - (v_q / V(2))), v_q, v_q, v_sc[L"accent"_k], v_la, V(false)});
                    (v_cx += ((v_q + (v_ls * V(0.6))) * (v_left ? V(1) : (-V(1)))));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_tag}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.1)}, {L"align"_k, (v_left ? L"left"_v : L"right"_v)}, {L"x"_k, v_cx}, {L"y"_k, v_ly}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_la}, {L"ghost"_k, V(false)}})});
                    (v_cx += ((v_tm[L"w"_k] + (v_ls * V(0.8))) * (v_left ? V(1) : (-V(1)))));
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_copy}, {L"font"_k, (V(v_p[L"label"_k] == L"copy"_v) ? v_bodyF({v_env}) : v_monoF({v_env}))}, {L"size"_k, v_ls}, {L"track"_k, V(0.12)}, {L"align"_k, (v_left ? L"left"_v : L"right"_v)}, {L"x"_k, v_cx}, {L"y"_k, v_ly}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_la}, {L"ghost"_k, V(false)}})});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_cy}, {L"align"_k, (v_left ? L"left"_v : L"right"_v)}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.14)}, {L"color"_k, v_sc[L"fg"_k]}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_left ? v_x : (v_x - v_m[L"w"_k])), (v_cy - (v_m[L"h"_k] / V(2))), (v_left ? (v_x + v_m[L"w"_k]) : v_x), (v_cy + (v_m[L"h"_k] / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"corners"_v, record({
        {L"name"_k, L"対角配置"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args56) mutable -> V {
            V v_n = args56[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args57) mutable -> V {
            V v_rng = args57[0];
            V v_cut = args57[1];
            V v_st = args57[2];
            return record({{L"chunks"_k, v_splitK({v_cut[L"text"_k], V(2), V(2)})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"diag"_k, v_rng.invoke(L"pick"_k, {list({L"main"_v, L"main"_v, L"anti"_v})})}, {L"link"_k, v_rng.invoke(L"pick"_k, {list({L"elbow"_v, L"straight"_v, L"elbow"_v})})}, {L"ratio"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), V(0.76)})})}});
        })},
        {L"render"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V item59 = v_env;
            V v_W = item59[L"W"_k];
            V v_H = item59[L"H"_k];
            V v_sc = item59[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_ch = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : v_splitK({v_env[L"cut"_k][L"text"_k], V(2), V(2)}));
            if(V(v_ch[L"length"_k] < V(2))){
                (v_ch = v_splitK({v_env[L"cut"_k][L"text"_k], V(2), V(2)}));
            }
            V v_A0 = v_ch[V(0)];
            V v_B0 = (V(v_ch[L"length"_k] > V(1)) ? v_ch.invoke(L"slice"_k, {V(1)}).invoke(L"join"_k, {(v_hasLatin({v_ch[V(0)]}) ? L" "_v : L""_v)}) : L""_v);
            V v_maxPer = (v_port ? V(5) : V(9));
            V v_A = v_brk({v_A0, v_maxPer});
            V v_B = (v_B0 ? v_brk({v_B0, v_maxPer}) : L""_v);
            V v_o = record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.1)}});
            V v_bw = (v_W * (v_port ? V(0.84) : V(0.58)));
            V v_bh = (v_H * (v_port ? V(0.24) : V(0.3)));
            V v_ratio = ([&](V t)->V{return bool(t) ? t : V(1);})(v_p[L"ratio"_k]);
            V v_s = minimum({root[L"fitSize"_k]({v_A, v_p[L"font"_k], v_bw, v_bh, v_o}), (v_B ? (root[L"fitSize"_k]({v_B, v_p[L"font"_k], v_bw, v_bh, v_o}) / v_ratio) : V(1000000000)), (v_u * V(0.22))});
            V v_sA = v_s;
            V v_sB = (v_s * v_ratio);
            V v_mA = v_meas({v_A, v_p[L"font"_k], v_sA, v_o});
            V v_mB = (v_B ? v_meas({v_B, v_p[L"font"_k], v_sB, v_o}) : record({{L"w"_k, V(0)}, {L"h"_k, V(0)}}));
            V v_mx = (v_W * V(0.075));
            V v_my = (v_H * (v_port ? V(0.15) : V(0.13)));
            V v_aL = V(v_p[L"diag"_k] != L"anti"_v);
            V v_ax = (v_aL ? v_mx : (v_W - v_mx));
            V v_ay = (v_my + (v_mA[L"h"_k] / V(2)));
            V v_bx = (v_aL ? (v_W - v_mx) : v_mx);
            V v_by = ((v_H - v_my) - (v_mB[L"h"_k] / V(2)));
            V v_Ab = v_box({(v_aL ? v_ax : (v_ax - v_mA[L"w"_k])), (v_ay - (v_mA[L"h"_k] / V(2))), (v_aL ? (v_ax + v_mA[L"w"_k]) : v_ax), (v_ay + (v_mA[L"h"_k] / V(2)))});
            V v_Bb = v_box({(v_aL ? (v_bx - v_mB[L"w"_k]) : v_bx), (v_by - (v_mB[L"h"_k] / V(2))), (v_aL ? v_bx : (v_bx + v_mB[L"w"_k])), (v_by + (v_mB[L"h"_k] / V(2)))});
            V v_g = (v_u * V(0.028));
            V v_pts;
            if(V(v_p[L"link"_k] == L"elbow"_v)){
                V v_xb = (v_aL ? (v_Bb[L"x0"_k] + (v_sB * V(0.5))) : (v_Bb[L"x1"_k] - (v_sB * V(0.5))));
                V v_clear = (v_aL ? V(v_xb > (v_Ab[L"x1"_k] + (v_g * V(2)))) : V(v_xb < (v_Ab[L"x0"_k] - (v_g * V(2)))));
                if(v_clear){
                    (v_pts = list({list({(v_aL ? (v_Ab[L"x1"_k] + v_g) : (v_Ab[L"x0"_k] - v_g)), v_Ab[L"cy"_k]}), list({v_xb, v_Ab[L"cy"_k]}), list({v_xb, (v_Bb[L"y0"_k] - v_g)})}));
                }else{
                    V v_xm = (v_aL ? (maximum({v_Ab[L"x0"_k], v_Bb[L"x0"_k]}) + (v_sB * V(0.5))) : (minimum({v_Ab[L"x1"_k], v_Bb[L"x1"_k]}) - (v_sB * V(0.5))));
                    (v_pts = list({list({v_xm, (v_Ab[L"y1"_k] + v_g)}), list({v_xm, (v_Bb[L"y0"_k] - v_g)})}));
                }
            }else{
                (v_pts = list({list({(v_aL ? v_Ab[L"x1"_k] : v_Ab[L"x0"_k]), (v_Ab[L"y1"_k] + v_g)}), list({(v_aL ? v_Bb[L"x0"_k] : v_Bb[L"x1"_k]), (v_Bb[L"y0"_k] - v_g)})}));
            }
            V v_e = (v_tin({v_env, (v_env[L"cut"_k][L"inDur"_k] * V(0.5)), V(0.55), v_E[L"inOutCubic"_k]}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_lw = maximum({V(1.5), (v_u * V(0.0022))});
            if(V(v_e > V(0))){
                v_env.invoke(L"polyPartial"_k, {v_pts, v_e, v_sc[L"sub"_k], v_lw, V(1), V(false)});
                V v_a0 = v_pts[V(0)];
                v_env.invoke(L"circle"_k, {v_a0[V(0)], v_a0[V(1)], (v_u * V(0.007)), v_sc[L"bg"_k], v_sc[L"sub"_k], v_lw, minimum({V(1), (v_e * V(4))}), V(false)});
                if(V(v_e > V(0.97))){
                    V v_z = v_pts[(v_pts[L"length"_k] - V(1))];
                    v_env.invoke(L"circle"_k, {v_z[V(0)], v_z[V(1)], (v_u * V(0.007)), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
                }
                V v_bi = V(0);
                V v_bl = V(0);
                for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
                    verifyBudget();
                    V v_l = V(std::hypot(((v_pts[v_i][V(0)] - v_pts[(v_i - V(1))][V(0)])).number(), ((v_pts[v_i][V(1)] - v_pts[(v_i - V(1))][V(1)])).number()));
                    if(V(v_l > v_bl)){
                        (v_bl = v_l);
                        (v_bi = v_i);
                    }
                }
                V v_q0 = v_pts[(v_bi - V(1))];
                V v_q1 = v_pts[v_bi];
                V v_ls = (v_smallSize({v_env}) * V(0.9));
                V v_horiz = V(V(std::abs(((v_q1[V(1)] - v_q0[V(1)])).number())) < (V(std::abs(((v_q1[V(0)] - v_q0[V(0)])).number())) * V(0.3)));
                V v_mxp = ((v_q0[V(0)] + v_q1[V(0)]) / V(2));
                V v_myp = ((v_q0[V(1)] + v_q1[V(1)]) / V(2));
                V v_ca = root[L"clamp"_k]({((v_e - V(0.5)) * V(3))});
                V v_cap = (((L"No."_v + v_lineNo({v_env})) + L"  "_v) + ([&](V t)->V{return bool(t) ? t : L""_v;})(v_romajiOf({v_env})));
                if(([&](V t)->V{return bool(t) ? V(v_bl > (v_ls * V(8))) : t;})(V(v_ca > V(0)))){
                    if(v_horiz){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_cap.invoke(L"trim"_k)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.1)}, {L"x"_k, v_mxp}, {L"y"_k, (v_myp - (v_ls * V(1.1)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                    }else{
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_cap.invoke(L"trim"_k)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.1)}, {L"align"_k, (v_aL ? L"left"_v : L"right"_v)}, {L"x"_k, (v_mxp + ((v_aL ? (v_ls * V(0.8)) : ((-v_ls) * V(0.8))) * (V(v_p[L"link"_k] == L"straight"_v) ? (-V(1)) : V(1))))}, {L"y"_k, v_myp}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                    }
                }
            }
            V v_nA = root[L"glyphCount"_k]({v_A0});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_A}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_sA}, {L"x"_k, v_ax}, {L"y"_k, v_ay}, {L"align"_k, (v_aL ? L"left"_v : L"right"_v)}, {L"track"_k, V(0.02)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}})});
            if(v_B){
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_B}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_sB}, {L"x"_k, v_bx}, {L"y"_k, v_by}, {L"align"_k, (v_aL ? L"right"_v : L"left"_v)}, {L"track"_k, V(0.02)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, minimum({V(8), (v_nA + V(2))})}})})}));
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({minimum({v_Ab[L"x0"_k], v_Bb[L"x0"_k]}), v_Ab[L"y0"_k], maximum({v_Ab[L"x1"_k], v_Bb[L"x1"_k]}), v_Bb[L"y1"_k]});})(v_bb);
        })}
    })});
    v_reg({L"staircase"_v, record({
        {L"name"_k, L"階段"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args60) mutable -> V {
            V v_n = args60[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args61) mutable -> V {
            V v_rng = args61[0];
            V v_cut = args61[1];
            V v_st = args61[2];
            V v_port = V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
            V v_n = v_cut[L"n"_k];
            V v_latin = regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_cut[L"text"_k]});
            V v_units = (v_latin ? v_splitK({v_cut[L"text"_k], (v_port ? V(6) : V(4))}) : (v_port ? (V(v_n <= V(9)) ? v_charUnits({v_cut[L"text"_k]}) : v_splitK({v_cut[L"text"_k], minimum({V(6), V(std::ceil(((v_n / V(2.6))).number()))})})) : (V(v_n <= V(6)) ? v_charUnits({v_cut[L"text"_k]}) : v_splitK({v_cut[L"text"_k], (V(v_n <= V(10)) ? V(3) : V(4))}))));
            return record({{L"units"_k, v_units}, {L"dir"_k, (v_port ? L"down"_v : v_rng.invoke(L"pick"_k, {list({L"down"_v, L"down"_v, L"up"_v})}))}, {L"flip"_k, ([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.22)}) : t;})(V(!v_port))}, {L"shrink"_k, v_rng.invoke(L"range"_k, {V(0.82), V(0.9)})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"tread"_k, v_rng.invoke(L"pick"_k, {list({L"line"_v, L"line"_v, L"none"_v})})}, {L"nums"_k, v_rng.invoke(L"chance"_k, {V(0.55)})}});
        })},
        {L"render"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V item63 = v_env;
            V v_W = item63[L"W"_k];
            V v_H = item63[L"H"_k];
            V v_sc = item63[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = (([&](V t)->V{return bool(t) ? v_p[L"units"_k][L"length"_k] : t;})(v_p[L"units"_k]) ? v_p[L"units"_k] : list({v_strip({v_env[L"cut"_k][L"text"_k]})}));
            V v_k = v_units[L"length"_k];
            V v_r = (V(v_k > V(1)) ? maximum({([&](V t)->V{return bool(t) ? t : V(0.86);})(v_p[L"shrink"_k]), V(std::pow((V(0.5)).number(), ((V(1) / (v_k - V(1)))).number()))}) : V(1));
            V v_up = ([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_p[L"dir"_k] == L"up"_v));
            V v_fx = (v_up ? V(1) : (v_port ? V(0.5) : V(0.92)));
            V v_L = list({});
            v_units.invoke(L"forEach"_k, {formula([&](Arguments args64) mutable -> V {
                V v_t = args64[0];
                V v_i = args64[1];
                V v_s = (V(100) * V(std::pow((v_r).number(), (v_i).number())));
                V v_w = v_meas({v_t, v_p[L"font"_k], v_s, record({{L"track"_k, V(0.02)}})})[L"w"_k];
                V v_x = V(0);
                V v_y = V(0);
                if(V(v_i > V(0))){
                    V v_q = v_L[(v_i - V(1))];
                    (v_x = ((v_q[L"x"_k] + (v_q[L"w"_k] * v_fx)) + (v_q[L"s"_k] * V(0.14))));
                    (v_y = (v_q[L"y"_k] + ((((v_q[L"s"_k] + v_s) / V(2)) * V(1.05)) * (v_up ? (-V(1)) : V(1)))));
                }
                v_L.invoke(L"push"_k, {record({{L"t"_k, v_t}, {L"s"_k, v_s}, {L"w"_k, v_w}, {L"x"_k, v_x}, {L"y"_k, v_y}})});
                return {};
            })});
            V v_x0 = V(1000000000);
            V v_x1 = (-V(1000000000));
            V v_y0 = V(1000000000);
            V v_y1 = (-V(1000000000));
            V sourceentry65 = v_L;
            for(V entry65 : sourceentry65.each()){
                verifyBudget();
                V v_q = entry65;
                (v_x0 = minimum({v_x0, v_q[L"x"_k]}));
                (v_x1 = maximum({v_x1, (v_q[L"x"_k] + v_q[L"w"_k])}));
                (v_y0 = minimum({v_y0, (v_q[L"y"_k] - (v_q[L"s"_k] / V(2)))}));
                (v_y1 = maximum({v_y1, (v_q[L"y"_k] + (v_q[L"s"_k] * V(0.62)))}));
            }
            V v_k2 = minimum({((v_W * V(0.86)) / (v_x1 - v_x0)), ((v_H * V(0.78)) / (v_y1 - v_y0)), ((v_u * V(0.3)) / V(100))});
            V v_ox = ((v_W / V(2)) - (((v_x0 + v_x1) / V(2)) * v_k2));
            V v_oy = ((v_H / V(2)) - (((v_y0 + v_y1) / V(2)) * v_k2));
            V v_X = formula([=](Arguments args66) mutable -> V {
                V v_q = args66[0];
                return (v_ox + (v_q[L"x"_k] * v_k2));
            });
            V v_Y = formula([=](Arguments args67) mutable -> V {
                V v_q = args67[0];
                return (v_oy + (v_q[L"y"_k] * v_k2));
            });
            V v_mirror = formula([=](Arguments args68) mutable -> V {
                V v_xx = args68[0];
                return (v_p[L"flip"_k] ? (v_W - v_xx) : v_xx);
            });
            if(([&](V t)->V{return bool(t) ? t : v_p[L"nums"_k];})(V(v_p[L"tread"_k] != L"none"_v))){
                V v_e = (v_tin({v_env, V(0), maximum({V(0.5), (v_env[L"cut"_k][L"inDur"_k] * V(1.6))}), v_E[L"inOutCubic"_k]}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                V v_lw = maximum({V(2), ((V(100) * v_k2) * V(0.022))});
                V v_pts = list({});
                v_L.invoke(L"forEach"_k, {formula([&](Arguments args69) mutable -> V {
                    V v_q = args69[0];
                    V v_i = args69[1];
                    V v_yb = (v_Y({v_q}) + ((v_q[L"s"_k] * v_k2) * V(0.58)));
                    V v_gap = ((v_q[L"s"_k] * v_k2) * V(0.14));
                    if(V(v_i == V(0))){
                        v_pts.invoke(L"push"_k, {list({(v_X({v_q}) - v_gap), v_yb})});
                    }
                    if(V(v_i < (v_k - V(1)))){
                        V v_nx = v_L[(v_i + V(1))];
                        V v_xr = (v_X({v_nx}) - (v_gap / V(2)));
                        v_pts.invoke(L"push"_k, {list({v_xr, v_yb}), list({v_xr, (v_Y({v_nx}) + ((v_nx[L"s"_k] * v_k2) * V(0.58)))})});
                    }else{
                        v_pts.invoke(L"push"_k, {list({((v_X({v_q}) + (v_q[L"w"_k] * v_k2)) + v_gap), v_yb})});
                    }
                    return {};
                })});
                if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(V(v_p[L"tread"_k] != L"none"_v))){
                    v_env.invoke(L"polyPartial"_k, {v_pts.invoke(L"map"_k, {formula([&](Arguments args70) mutable -> V {
                        V v_q = args70[0];
                        return list({v_mirror({v_q[V(0)]}), v_q[V(1)]});
                    })}), v_e, v_sc[L"accent"_k], v_lw, V(1), V(false)});
                }
                if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(v_p[L"nums"_k])){
                    V v_ls = (v_smallSize({v_env}) * V(0.85));
                    v_L.invoke(L"forEach"_k, {formula([&](Arguments args71) mutable -> V {
                        V v_q = args71[0];
                        V v_i = args71[1];
                        V v_a = root[L"clamp"_k]({(((v_e * v_k) - v_i) * V(1.5))});
                        if(V(v_a <= V(0))){
                            return V{};
                        }
                        V v_yb = (v_Y({v_q}) + ((v_q[L"s"_k] * v_k2) * V(0.58)));
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad2({(v_i + V(1))})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"align"_k, (v_p[L"flip"_k] ? L"right"_v : L"left"_v)}, {L"x"_k, v_mirror({v_X({v_q})})}, {L"y"_k, (v_yb + (v_ls * V(1.1)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                        return {};
                    })});
                }
            }
            V v_bb = V(nullptr);
            v_L.invoke(L"forEach"_k, {formula([&](Arguments args72) mutable -> V {
                V v_q = args72[0];
                V v_i = args72[1];
                V v_s = (v_q[L"s"_k] * v_k2);
                V v_xl = v_X({v_q});
                V v_it = record({{L"text"_k, v_q[L"t"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_s}, {L"x"_k, (v_p[L"flip"_k] ? ((v_W - v_xl) - (v_q[L"w"_k] * v_k2)) : v_xl)}, {L"y"_k, v_Y({v_q})}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.02)}, {L"color"_k, (V(v_i == V(0)) ? v_sc[L"fg"_k] : v_sc[L"fg"_k])}, {L"mi"_k, (v_i * V(2))}});
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_W / V(2)) - (((v_x1 - v_x0) * v_k2) / V(2))), ((v_H / V(2)) - (((v_y1 - v_y0) * v_k2) / V(2))), ((v_W / V(2)) + (((v_x1 - v_x0) * v_k2) / V(2))), ((v_H / V(2)) + (((v_y1 - v_y0) * v_k2) / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"zigzag"_v, record({
        {L"name"_k, L"ジグザグ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args73) mutable -> V {
            V v_n = args73[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args74) mutable -> V {
            V v_rng = args74[0];
            V v_cut = args74[1];
            V v_st = args74[2];
            V v_port = V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"orient"_k, (([&](V t)->V{return bool(t) ? V(v_cut[L"n"_k] > V(5)) : t;})(v_port) ? L"v"_v : L"h"_v)}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.24), V(0.34)})}, {L"phase"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"rails"_k, v_rng.invoke(L"pick"_k, {list({L"under"_v, L"both"_v, L"under"_v, L"over"_v})})}, {L"tilt"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}});
        })},
        {L"render"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V item76 = v_env;
            V v_W = item76[L"W"_k];
            V v_H = item76[L"H"_k];
            V v_sc = item76[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_chars = (v_hasLatin({v_env[L"cut"_k][L"text"_k]}) ? flatten({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v})}) : flatten({v_strip({v_env[L"cut"_k][L"text"_k]})}));
            V v_n = v_chars[L"length"_k];
            V v_v = V(v_p[L"orient"_k] == L"v"_v);
            V v_size = minimum({(((v_v ? (v_H * V(0.78)) : (v_W * V(0.8))) / v_n) / V(1.08)), (v_u * V(0.2))});
            V v_step = (v_size * V(1.08));
            V v_A = (v_size * v_p[L"amp"_k]);
            V v_pos = formula([=](Arguments args77) mutable -> V {
                V v_i = args77[0];
                V v_s = (((v_i % V(2)) ? V(1) : (-V(1))) * v_p[L"phase"_k]);
                V v_k = (v_i - ((v_n - V(1)) / V(2)));
                return (v_v ? list({((v_W / V(2)) + (v_s * v_A)), ((v_H / V(2)) + (v_k * v_step))}) : list({((v_W / V(2)) + (v_k * v_step)), ((v_H / V(2)) + (v_s * v_A))}));
            });
            V v_off = (v_size * (V(0.52) + (v_p[L"amp"_k] * V(0.9))));
            V v_e = (v_tin({v_env, V(0), maximum({V(0.45), (v_env[L"cut"_k][L"inDur"_k] * V(1.5))}), v_E[L"inOutCubic"_k]}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_e > V(0))){
                V v_lw = maximum({V(2), (v_size * V(0.03))});
                V v_lim = (v_v ? (v_H * V(0.04)) : (v_W * V(0.04)));
                V v_ext = V(std::ceil(((((((v_v ? v_H : v_W) / V(2)) - ((v_n * v_step) / V(2))) - v_lim) / v_step)).number()));
                V v_rail = formula([=](Arguments args78) mutable -> V {
                    V v_sgn = args78[0];
                    V v_pts = list({});
                    for(V v_i = (-v_ext); V(v_i <= ((v_n - V(1)) + v_ext)); (v_i++)){
                        verifyBudget();
                        V v_q = v_pos({v_i});
                        V v_pt = (v_v ? list({(v_q[V(0)] + (v_sgn * v_off)), v_q[V(1)]}) : list({v_q[V(0)], (v_q[V(1)] + (v_sgn * v_off))}));
                        V v_c = (v_v ? v_pt[V(1)] : v_pt[V(0)]);
                        if(([&](V t)->V{return bool(t) ? t : V(v_c > ((v_v ? v_H : v_W) - v_lim));})(V(v_c < v_lim))){
                            continue;
                        }
                        v_pts.invoke(L"push"_k, {v_pt});
                    }
                    return v_pts;
                });
                V v_sides = (V(v_p[L"rails"_k] == L"both"_v) ? list({V(1), (-V(1))}) : (V(v_p[L"rails"_k] == L"over"_v) ? list({(-V(1))}) : list({V(1)})));
                v_sides.invoke(L"forEach"_k, {formula([&](Arguments args79) mutable -> V {
                    V v_sg = args79[0];
                    V v_k = args79[1];
                    V v_pts = v_rail({v_sg});
                    if(V(v_pts[L"length"_k] < V(2))){
                        return V{};
                    }
                    v_env.invoke(L"polyPartial"_k, {v_pts, v_e, (V(v_k == V(0)) ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), v_lw, V(1), V(false)});
                    V v_tip = minimum({(v_pts[L"length"_k] - V(1)), V(std::floor(((v_e * (v_pts[L"length"_k] - V(1)))).number()))});
                    v_env.invoke(L"circle"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)], (v_lw * V(2.2)), (V(v_k == V(0)) ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), V(nullptr), V(0), V(1), V(false)});
                    if(V(v_e > V(0.98))){
                        v_env.invoke(L"circle"_k, {v_pts[v_tip][V(0)], v_pts[v_tip][V(1)], (v_lw * V(2.2)), (V(v_k == V(0)) ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), V(nullptr), V(0), V(1), V(false)});
                    }
                    return {};
                })});
            }
            V v_bb = V(nullptr);
            v_chars.invoke(L"forEach"_k, {formula([&](Arguments args80) mutable -> V {
                V v_ch = args80[0];
                V v_i = args80[1];
                V item81 = v_pos({v_i});
                V v_x = item81[0u];
                V v_y = item81[1u];
                if(V(v_ch == L" "_v)){
                    return V{};
                }
                V v_rot = ((v_p[L"tilt"_k] ? (((((v_i % V(2)) ? V(1) : (-V(1))) * v_p[L"phase"_k]) * V(6)) * (v_v ? (-V(1)) : V(1))) : V(0)) + (([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : root[L"isLatin"_k]({v_ch});})(root[L"VERT_ROTATE"_k].invoke(L"includes"_k, {v_ch})) : t;})(v_v) ? V(90) : V(0)));
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}})})}));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : (v_v ? v_box({(((v_W / V(2)) - v_A) - (v_size / V(2))), ((v_H / V(2)) - ((v_step * v_n) / V(2))), (((v_W / V(2)) + v_A) + (v_size / V(2))), ((v_H / V(2)) + ((v_step * v_n) / V(2)))}) : v_box({((v_W / V(2)) - ((v_step * v_n) / V(2))), (((v_H / V(2)) - v_A) - (v_size / V(2))), ((v_W / V(2)) + ((v_step * v_n) / V(2))), (((v_H / V(2)) + v_A) + (v_size / V(2)))}));})(v_bb);
        })}
    })});
    v_reg({L"arcTop"_v, record({
        {L"name"_k, L"虹の弧"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args82) mutable -> V {
            V v_n = args82[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args83) mutable -> V {
            V v_rng = args83[0];
            V v_cut = args83[1];
            V v_st = args83[2];
            V v_port = V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"display"_v})})})}, {L"span"_k, (v_port ? v_rng.invoke(L"range"_k, {V(150), V(190)}) : v_rng.invoke(L"range"_k, {V(105), V(145)}))}, {L"guide"_k, v_rng.invoke(L"pick"_k, {list({L"double"_v, L"ticks"_v, L"double"_v})})}, {L"under"_k, v_rng.invoke(L"pick"_k, {list({L"copy"_v, L"romaji"_v, L"no"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V item85 = v_env;
            V v_W = item85[L"W"_k];
            V v_H = item85[L"H"_k];
            V v_sc = item85[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_chars = flatten({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)});
            V v_n = v_chars[L"length"_k];
            V v_spanDeg = minimum({v_p[L"span"_k], maximum({V(50), (v_n * V(30))})});
            V v_half = ((v_spanDeg / V(2)) * root[L"DEG"_k]);
            V v_dth = ((v_spanDeg * root[L"DEG"_k]) / v_n);
            V v_k = (v_dth / V(1.1));
            V v_wid = (V(v_half < (V(3.141592653589793) / V(2))) ? (V(2) * V(std::sin((v_half).number()))) : V(2));
            V v_hollow = V(v_half >= (V(70) * root[L"DEG"_k]));
            V v_R = minimum({((v_W * V(0.86)) / (v_wid + v_k)), ((v_H * V(0.66)) / (((V(1) - V(std::cos((v_half).number()))) + (v_k * V(1.3))) + (v_hollow ? V(0) : V(0.18)))), ((v_u * V(0.21)) / v_k)});
            V v_size = (v_R * v_k);
            V v_ls = v_smallSize({v_env});
            V v_topOff = (-(v_R + (v_size * V(0.8))));
            V v_endY = (((-v_R) * V(std::cos((v_half).number()))) + (v_size * V(0.55)));
            V v_capY = (v_hollow ? maximum({V(0), (((-v_R) * V(std::cos((v_half).number()))) - (v_R * V(0.1)))}) : (v_endY + (v_ls * V(1.6))));
            V v_botOff = maximum({v_endY, (v_capY + (v_ls * V(2.2)))});
            V v_cx = (v_W / V(2));
            V v_cy = ((v_H / V(2)) - ((v_topOff + v_botOff) / V(2)));
            V v_e = (v_tin({v_env, V(0), V(0.7), v_E[L"inOutCubic"_k]}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_lw = maximum({V(1.2), (v_size * V(0.018))});
            V v_a0 = (((-V(90)) - (v_spanDeg / V(2))) - V(3));
            V v_a1 = (((-V(90)) + (v_spanDeg / V(2))) + V(3));
            if(V(v_e > V(0))){
                V v_sp = (((v_a1 - v_a0) / V(2)) * v_e);
                if(V(v_p[L"guide"_k] == L"double"_v)){
                    v_env.invoke(L"arc"_k, {v_cx, v_cy, (v_R + (v_size * V(0.74))), ((-V(90)) - v_sp), ((-V(90)) + v_sp), v_sc[L"sub"_k], v_lw, V(0.9), V(false)});
                    v_env.invoke(L"arc"_k, {v_cx, v_cy, (v_R - (v_size * V(0.72))), ((-V(90)) - v_sp), ((-V(90)) + v_sp), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                }else{
                    v_env.invoke(L"arc"_k, {v_cx, v_cy, (v_R - (v_size * V(0.72))), ((-V(90)) - v_sp), ((-V(90)) + v_sp), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                    for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
                        verifyBudget();
                        V v_th = ((-V(90)) + (((v_i - (v_n / V(2))) * v_spanDeg) / v_n));
                        if(V(V(std::abs(((v_th + V(90))).number())) > (v_sp + V(0.01)))){
                            continue;
                        }
                        V v_c = V(std::cos(((v_th * root[L"DEG"_k])).number()));
                        V v_s = V(std::sin(((v_th * root[L"DEG"_k])).number()));
                        V v_r0 = (v_R - (v_size * V(0.72)));
                        V v_r1 = (v_r0 - (v_size * ((v_i % V(2)) ? V(0.12) : V(0.22))));
                        v_env.invoke(L"line"_k, {list({list({(v_cx + (v_c * v_r0)), (v_cy + (v_s * v_r0))}), list({(v_cx + (v_c * v_r1)), (v_cy + (v_s * v_r1))})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                    }
                }
                v_env.invoke(L"circle"_k, {(v_cx + (V(std::cos(((((-V(90)) - v_sp) * root[L"DEG"_k])).number())) * (v_R + (v_size * V(0.74))))), (v_cy + (V(std::sin(((((-V(90)) - v_sp) * root[L"DEG"_k])).number())) * (v_R + (v_size * V(0.74))))), (v_size * V(0.05)), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
                v_env.invoke(L"circle"_k, {(v_cx + (V(std::cos(((((-V(90)) + v_sp) * root[L"DEG"_k])).number())) * (v_R + (v_size * V(0.74))))), (v_cy + (V(std::sin(((((-V(90)) + v_sp) * root[L"DEG"_k])).number())) * (v_R + (v_size * V(0.74))))), (v_size * V(0.05)), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
            }
            V v_ca = (v_tin({v_env, V(0.25), V(0.4), v_E[L"outCubic"_k]}) * v_tout({v_env}));
            if(V(v_ca > V(0.01))){
                V v_copy = (V(v_p[L"under"_k] == L"romaji"_v) ? ([&](V t)->V{return bool(t) ? t : v_altCopy({v_env});})(v_romajiOf({v_env})) : (V(v_p[L"under"_k] == L"no"_v) ? (((L"No."_v + v_lineNo({v_env})) + L"  —  "_v) + root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})) : v_altCopy({v_env})));
                V v_maxW = (v_hollow ? ((V(2) * (v_R - v_size)) * V(0.8)) : (v_W * V(0.7)));
                V v_cs = minimum({(v_ls * V(1.15)), root[L"fitSize"_k]({v_copy, v_bodyF({v_env}), v_maxW, (v_ls * V(2)), record({{L"track"_k, V(0.12)}})})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_copy}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_cs}, {L"track"_k, V(0.12)}, {L"x"_k, v_cx}, {L"y"_k, (v_cy + v_capY)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                V v_rw = (minimum({(v_maxW * V(0.5)), (v_size * V(1.4))}) * v_ca);
                v_env.invoke(L"line"_k, {list({list({(v_cx - (v_rw / V(2))), ((v_cy + v_capY) + (v_cs * V(1.1)))}), list({(v_cx + (v_rw / V(2))), ((v_cy + v_capY) + (v_cs * V(1.1)))})}), v_sc[L"accent"_k], maximum({V(2), (v_lw * V(1.4))}), v_ca, V(false)});
            }
            V v_bb = V(nullptr);
            v_chars.invoke(L"forEach"_k, {formula([&](Arguments args86) mutable -> V {
                V v_ch = args86[0];
                V v_i = args86[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v))){
                    return V{};
                }
                V v_th = ((-V(90)) + (((v_i - ((v_n - V(1)) / V(2))) * v_spanDeg) / v_n));
                V v_x = (v_cx + (V(std::cos(((v_th * root[L"DEG"_k])).number())) * v_R));
                V v_y = (v_cy + (V(std::sin(((v_th * root[L"DEG"_k])).number())) * v_R));
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, (v_th + V(90))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}})})}));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_cx - ((v_R * v_wid) / V(2))) - (v_size / V(2))), ((v_cy - v_R) - (v_size / V(2))), ((v_cx + ((v_R * v_wid) / V(2))) + (v_size / V(2))), (v_cy + v_endY)});})(v_bb);
        })}
    })});
    v_reg({L"spiral"_v, record({
        {L"name"_k, L"螺旋"_v},
        {L"tags"_k, list({L"emotional"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args87) mutable -> V {
            V v_n = args87[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args88) mutable -> V {
            V v_rng = args88[0];
            V v_cut = args88[1];
            V v_st = args88[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(4), V(9)})}, {L"guide"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"fill"_k, (V(v_cut[L"n"_k] <= V(7)) ? L"repeat"_v : (V(v_cut[L"n"_k] <= V(11)) ? v_rng.invoke(L"pick"_k, {list({L"repeat"_v, L"single"_v})}) : L"single"_v))}});
        })},
        {L"render"_k, formula([=](Arguments args89) mutable -> V {
            V v_env = args89[0];
            V item90 = v_env;
            V v_W = item90[L"W"_k];
            V v_H = item90[L"H"_k];
            V v_sc = item90[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_chars = (v_hasLatin({v_env[L"cut"_k][L"text"_k]}) ? flatten({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v})}) : flatten({v_strip({v_env[L"cut"_k][L"text"_k]})}));
            V v_n = v_chars[L"length"_k];
            V v_seq = v_chars.invoke(L"map"_k, {formula([&](Arguments args91) mutable -> V {
                V v_c = args91[0];
                V v_i = args91[1];
                return record({{L"c"_k, v_c}, {L"main"_k, V(true)}, {L"i"_k, v_i}});
            })});
            if(V(v_p[L"fill"_k] == L"repeat"_v)){
                V v_reps = maximum({V(1), (V(std::ceil(((V(20) / (v_n + V(1)))).number())) - V(1))});
                for(V v_r = V(0); ([&](V t)->V{return bool(t) ? V(v_seq[L"length"_k] < V(40)) : t;})(V(v_r < v_reps)); (v_r++)){
                    verifyBudget();
                    v_seq.invoke(L"push"_k, {record({{L"c"_k, L"・"_v}, {L"main"_k, V(false)}})});
                    v_chars.invoke(L"forEach"_k, {formula([&](Arguments args92) mutable -> V {
                        V v_c = args92[0];
                        return v_seq.invoke(L"push"_k, {record({{L"c"_k, v_c}, {L"main"_k, V(false)}})});
                    })});
                }
            }
            V v_N = v_seq[L"length"_k];
            V v_f = (V(v_p[L"fill"_k] == L"repeat"_v) ? V(0.8) : V(0.58));
            V v_c = minimum({V(0.42), (V(0.92) * V(std::sqrt((((V(5.82) * v_f) / v_N)).number())))});
            V v_dth = (v_c * V(1.08));
            V v_TH = (v_N * v_dth);
            V v_R0 = ((v_u * V(0.45)) / (V(1) + (v_c * V(0.55))));
            V v_rAt = formula([=](Arguments args93) mutable -> V {
                V v_th = args93[0];
                return (v_R0 * (V(1) - ((v_f * v_th) / v_TH)));
            });
            V v_mid = (V(v_p[L"dir"_k] > V(0)) ? (-V(90)) : V(90));
            V v_base = (v_mid - (v_p[L"dir"_k] * minimum({((((v_n - V(1)) * v_dth) / V(2)) / root[L"DEG"_k]), V(70)})));
            V v_drift = (((v_env[L"ltb"_k] - (v_env[L"cut"_k][L"dur"_k] / V(2))) * v_p[L"speed"_k]) * v_p[L"dir"_k]);
            V v_bx0 = V(1000000000);
            V v_bx1 = (-V(1000000000));
            V v_by0 = V(1000000000);
            V v_by1 = (-V(1000000000));
            v_seq.invoke(L"forEach"_k, {formula([&](Arguments args94) mutable -> V {
                V v_q = args94[0];
                V v_j = args94[1];
                V v_th = (v_j * v_dth);
                V v_r = v_rAt({v_th});
                V v_sz = ((v_c * v_r) * V(0.5));
                V v_ph = ((v_base + ((v_p[L"dir"_k] * v_th) / root[L"DEG"_k])) * root[L"DEG"_k]);
                V v_x = (V(std::cos((v_ph).number())) * v_r);
                V v_y = (V(std::sin((v_ph).number())) * v_r);
                (v_bx0 = minimum({v_bx0, (v_x - v_sz)}));
                (v_bx1 = maximum({v_bx1, (v_x + v_sz)}));
                (v_by0 = minimum({v_by0, (v_y - v_sz)}));
                (v_by1 = maximum({v_by1, (v_y + v_sz)}));
                return {};
            })});
            V v_cx = ((v_W / V(2)) - ((v_bx0 + v_bx1) / V(2)));
            V v_cy = ((v_H / V(2)) - ((v_by0 + v_by1) / V(2)));
            V v_rot0 = (v_base + v_drift);
            V v_out = v_tout({v_env});
            if(v_p[L"guide"_k]){
                V v_e = (v_tin({v_env, V(0), V(0.9), v_E[L"inOutCubic"_k]}) * v_out);
                if(V(v_e > V(0))){
                    V v_pts = list({});
                    V v_M = V(100);
                    for(V v_k = V(0); V(v_k <= v_M); (v_k++)){
                        verifyBudget();
                        V v_th = ((v_k / v_M) * (v_TH - (v_dth * V(0.5))));
                        V v_r = (v_rAt({v_th}) * (V(1) + (v_c * V(0.62))));
                        V v_ph = ((v_rot0 + ((v_p[L"dir"_k] * v_th) / root[L"DEG"_k])) * root[L"DEG"_k]);
                        v_pts.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_ph).number())) * v_r)), (v_cy + (V(std::sin((v_ph).number())) * v_r))})});
                    }
                    v_env.invoke(L"polyPartial"_k, {v_pts, v_e, v_sc[L"sub"_k], maximum({V(1.2), (v_u * V(0.0016))}), V(0.55), V(false)});
                }
            }
            V v_dotE = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.35))}), V(2)}) * v_out);
            v_env.invoke(L"circle"_k, {v_cx, v_cy, ((v_u * V(0.008)) * v_dotE), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
            V v_bb = V(nullptr);
            v_seq.invoke(L"forEach"_k, {formula([&](Arguments args95) mutable -> V {
                V v_q = args95[0];
                V v_j = args95[1];
                V v_th = (v_j * v_dth);
                V v_r = v_rAt({v_th});
                V v_size = (v_c * v_r);
                V v_ph = (v_rot0 + ((v_p[L"dir"_k] * v_th) / root[L"DEG"_k]));
                V v_x = (v_cx + (V(std::cos(((v_ph * root[L"DEG"_k])).number())) * v_r));
                V v_y = (v_cy + (V(std::sin(((v_ph * root[L"DEG"_k])).number())) * v_r));
                V v_rot = (V(v_p[L"dir"_k] > V(0)) ? (v_ph + V(90)) : (v_ph - V(90)));
                if(V(v_q[L"c"_k] == L" "_v)){
                    return V{};
                }
                if(v_q[L"main"_k]){
                    (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_q[L"c"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_q[L"i"_k]}, {L"noHold"_k, V(true)}})})}));
                }else{
                    V v_a = ((root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.15)) - ((v_j - v_n) * V(0.025))) / V(0.25))}) * v_out) * root[L"lerp"_k]({V(0.22), V(0.7), (v_r / v_R0)}));
                    if(V(v_a > V(0.01))){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_q[L"c"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    }
                }
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_cx + v_bx0), (v_cy + v_by0), (v_cx + v_bx1), (v_cy + v_by1)});})(v_bb);
        })}
    })});
    v_reg({L"gridCells"_v, record({
        {L"name"_k, L"升目"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args96) mutable -> V {
            V v_n = args96[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"treat"_k, L"safe"_v},
        {L"plan"_k, formula([=](Arguments args97) mutable -> V {
            V v_rng = args97[0];
            V v_cut = args97[1];
            V v_st = args97[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"gap"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), V(0.1), V(0.16)})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(99)})}, {L"fill"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"ink"_v})})}, {L"nums"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args98) mutable -> V {
            V v_env = args98[0];
            V item99 = v_env;
            V v_W = item99[L"W"_k];
            V v_H = item99[L"H"_k];
            V v_sc = item99[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_chars = flatten({v_strip({v_env[L"cut"_k][L"text"_k]})});
            V v_n = v_chars[L"length"_k];
            V v_maxCols = (v_port ? (V(v_n <= V(8)) ? V(4) : V(5)) : (V(v_n <= V(10)) ? V(10) : V(8)));
            V v_rows = V(std::ceil(((v_n / minimum({v_n, v_maxCols}))).number()));
            V v_cols = V(std::ceil(((v_n / v_rows)).number()));
            V v_g = ([&](V t)->V{return bool(t) ? t : V(0);})(v_p[L"gap"_k]);
            V v_cell = minimum({((v_W * V(0.86)) / (v_cols + ((v_cols - V(1)) * v_g))), ((v_H * V(0.72)) / (v_rows + ((v_rows - V(1)) * v_g))), (v_u * V(0.3))});
            V v_stp = (v_cell * (V(1) + v_g));
            V v_gw = ((v_cols * v_cell) + (((v_cols - V(1)) * v_cell) * v_g));
            V v_gh = ((v_rows * v_cell) + (((v_rows - V(1)) * v_cell) * v_g));
            V v_x0 = ((v_W / V(2)) - (v_gw / V(2)));
            V v_y0 = ((v_H / V(2)) - (v_gh / V(2)));
            V v_kan = v_chars.invoke(L"map"_k, {formula([&](Arguments args100) mutable -> V {
                V v_ch = args100[0];
                V v_i = args100[1];
                return (root[L"isKanji"_k]({v_ch}) ? v_i : (-V(1)));
            })}).invoke(L"filter"_k, {formula([&](Arguments args101) mutable -> V {
                V v_i = args101[0];
                return V(v_i >= V(0));
            })});
            V v_ok = v_chars.invoke(L"map"_k, {formula([&](Arguments args102) mutable -> V {
                V v_ch = args102[0];
                V v_i = args102[1];
                return (([&](V t)->V{return bool(t) ? V(!root[L"isSmallKana"_k]({v_ch})) : t;})(V(!root[L"isPunct"_k]({v_ch}))) ? v_i : (-V(1)));
            })}).invoke(L"filter"_k, {formula([&](Arguments args103) mutable -> V {
                V v_i = args103[0];
                return V(v_i >= V(0));
            })});
            V v_ai = (v_kan[L"length"_k] ? v_kan[(v_p[L"acc"_k] % v_kan[L"length"_k])] : (v_ok[L"length"_k] ? v_ok[(v_p[L"acc"_k] % v_ok[L"length"_k])] : (v_p[L"acc"_k] % v_n)));
            V v_out = v_tout({v_env});
            V v_lw = maximum({V(1.5), (v_cell * V(0.012))});
            V v_plate = V(v_p[L"fill"_k] == L"ink"_v);
            V v_total = (v_rows * v_cols);
            for(V v_i = V(0); V(v_i < v_total); (v_i++)){
                verifyBudget();
                V v_cx = (v_x0 + ((v_i % v_cols) * v_stp));
                V v_cy = (v_y0 + (V(std::floor(((v_i / v_cols)).number())) * v_stp));
                V v_d = (v_i * V(0.03));
                V v_e = (v_tin({v_env, v_d, V(0.35), v_E[L"inOutCubic"_k]}) * v_out);
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_empty = V(v_i >= v_n);
                if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(!v_empty) : t;})(v_plate);})(V(v_i == v_ai))){
                    V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - v_d) - V(0.08)) / V(0.28))}), V(1.6)}) * v_out);
                    V v_col = (V(v_i == v_ai) ? v_sc[L"accent"_k] : v_sc[L"ink"_k]);
                    if(V(v_q > V(0))){
                        v_env.invoke(L"rect"_k, {(v_cx + ((v_cell / V(2)) * (V(1) - v_q))), (v_cy + ((v_cell / V(2)) * (V(1) - v_q))), (v_cell * v_q), (v_cell * v_q), v_col, V(1), V(v_i == v_ai)});
                    }
                }
                V v_loop = list({list({v_cx, v_cy}), list({(v_cx + v_cell), v_cy}), list({(v_cx + v_cell), (v_cy + v_cell)}), list({v_cx, (v_cy + v_cell)}), list({v_cx, v_cy})});
                v_env.invoke(L"polyPartial"_k, {v_loop, v_e, (v_empty ? v_sc[L"sub"_k] : v_sc[L"fg"_k]), v_lw, (v_empty ? V(0.35) : V(0.9)), V(false)});
                if(([&](V t)->V{return bool(t) ? V(!v_empty) : t;})(v_p[L"nums"_k])){
                    V v_ns = maximum({V(10), (v_cell * V(0.1))});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad2({(v_i + V(1))})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ns}, {L"align"_k, L"left"_v}, {L"x"_k, (v_cx + (v_ns * V(0.6)))}, {L"y"_k, (v_cy + (v_ns * V(1.1)))}, {L"color"_k, (V(v_i == v_ai) ? v_onCol({v_sc, v_sc[L"accent"_k]}) : (v_plate ? v_onCol({v_sc, v_sc[L"ink"_k]}) : v_sc[L"sub"_k]))}, {L"alpha"_k, (root[L"clamp"_k]({((v_e * V(1.5)) - V(0.5))}) * V(0.85))}, {L"ghost"_k, V(false)}})});
                }
            }
            V v_bb = V(nullptr);
            v_chars.invoke(L"forEach"_k, {formula([&](Arguments args104) mutable -> V {
                V v_ch = args104[0];
                V v_i = args104[1];
                V v_cx = ((v_x0 + ((v_i % v_cols) * v_stp)) + (v_cell / V(2)));
                V v_cy = ((v_y0 + (V(std::floor(((v_i / v_cols)).number())) * v_stp)) + (v_cell / V(2)));
                V v_col = (V(v_i == v_ai) ? v_onCol({v_sc, v_sc[L"accent"_k]}) : (v_plate ? v_onCol({v_sc, v_sc[L"ink"_k]}) : v_sc[L"fg"_k]));
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_cell * V(0.64))}, {L"x"_k, v_cx}, {L"y"_k, (v_cy + (v_cell * V(0.02)))}, {L"color"_k, v_col}, {L"mi"_k, v_i}})})}));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_x0, v_y0, (v_x0 + v_gw), (v_y0 + v_gh)});})(v_bb);
        })}
    })});
    v_reg({L"dropCap"_v, record({
        {L"name"_k, L"大きな頭文字"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"enterBias"_k, record({{L"blur"_k, V(1.4)}, {L"wipe"_k, V(1.3)}, {L"type"_k, V(1.2)}})},
        {L"fits"_k, formula([=](Arguments args105) mutable -> V {
            V v_n = args105[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(24)) : t;})(V(v_n >= V(3)));
        })},
        {L"portrait"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args106) mutable -> V {
            V v_rng = args106[0];
            V v_cut = args106[1];
            V v_st = args106[2];
            return record({{L"capFont"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"cap"_k, v_rng.invoke(L"pick"_k, {list({L"fill"_v, L"accent"_v, L"outline"_v})})}, {L"rules"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"meta"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args107) mutable -> V {
            V v_env = args107[0];
            V item108 = v_env;
            V v_W = item108[L"W"_k];
            V v_H = item108[L"H"_k];
            V v_sc = item108[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_arr = flatten({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)});
            V v_cap = ([&](V t)->V{return bool(t) ? t : L""_v;})(v_arr[V(0)]);
            V v_rest = v_arr.invoke(L"slice"_k, {V(1)}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k);
            V v_nR = root[L"glyphCount"_k]({v_rest});
            V v_colW = (v_W * (v_port ? V(0.84) : V(0.66)));
            V v_lead = V(1.3);
            V v_tr = V(0.04);
            V v_capAdv = ([&](V t)->V{return bool(t) ? t : V(1);})(root[L"metrics"_k].invoke(L"adv"_k, {v_p[L"capFont"_k], v_cap}));
            V v_L = v_memo({list({L"dc"_v, v_rest, v_W, v_H, v_p[L"font"_k], v_p[L"capFont"_k], v_cap}).invoke(L"join"_k, {L"|"_v}), formula([=](Arguments ) mutable -> V {
                V v_w1 = formula([=](Arguments args110) mutable -> V {
                    V v_t = args110[0];
                    return (v_rowW({v_t, v_p[L"font"_k], V(1)}) + (maximum({V(0), (flatten({v_t})[L"length"_k] - V(1))}) * v_tr));
                });
                V v_cands = cache();
                for(V v_m = V(1); V(v_m <= maximum({V(1), v_nR})); (v_m++)){
                    verifyBudget();
                    V v_t = root[L"splitLines"_k]({v_rest, v_m});
                    v_cands.invoke(L"set"_k, {v_t, v_t.invoke(L"split"_k, {L"\n"_v}).invoke(L"map"_k, {formula([&](Arguments args111) mutable -> V {
                        V v_l = args111[0];
                        return v_l.invoke(L"trim"_k);
                    })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})})});
                }
                V v_nat = collection(V{});
                V v_acc = V(0);
                V sourceentry112 = (root[L"chunkText"_k] ? root[L"chunkText"_k]({v_rest}) : list({v_rest}));
                for(V entry112 : sourceentry112.each()){
                    verifyBudget();
                    V v_c = entry112;
                    (v_acc += root[L"glyphCount"_k]({v_c}));
                    v_nat.invoke(L"add"_k, {v_acc});
                }
                V v_best = V(nullptr);
                V v_bs = (-V(1));
                V sourceentry113 = v_cands.invoke(L"values"_k);
                for(V entry113 : sourceentry113.each()){
                    verifyBudget();
                    V v_lines = entry113;
                    V v_q = V(1);
                    V v_cum = V(0);
                    v_lines.invoke(L"forEach"_k, {formula([&](Arguments args114) mutable -> V {
                        V v_l = args114[0];
                        V v_i = args114[1];
                        (v_cum += root[L"glyphCount"_k]({v_l}));
                        if(([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_l})) : t;})(([&](V t)->V{return bool(t) ? V(!v_nat.invoke(L"has"_k, {v_cum})) : t;})(V(v_i < (v_lines[L"length"_k] - V(1)))))){
                            (v_q *= V(0.82));
                        }
                        return {};
                    })});
                    if(([&](V t)->V{return bool(t) ? V(v_lines[L"length"_k] < V(2)) : t;})(V(v_nR >= V(4)))){
                        continue;
                    }
                    if(([&](V t)->V{return bool(t) ? v_lines.invoke(L"some"_k, {formula([&](Arguments args115) mutable -> V {
                        V v_l = args115[0];
                        return V(root[L"glyphCount"_k]({v_l}) < V(2));
                    })}) : t;})(V(v_nR >= V(4)))){
                        continue;
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_lines[L"length"_k] > V(1)) : t;})(V(v_nR <= V(3)))){
                        continue;
                    }
                    V sourceentry116 = (V(v_nR <= V(10)) ? list({V(2)}) : list({V(3), V(2)}));
                    for(V entry116 : sourceentry116.each()){
                        verifyBudget();
                        V v_cl = entry116;
                        V v_kc = ((((v_cl - V(1)) * v_lead) + V(1)) / V(0.86));
                        V v_nl = maximum({v_lines[L"length"_k], v_cl});
                        V v_sm = minimum({(v_u * V(0.12)), ((v_H * V(0.62)) / (((v_nl - V(1)) * v_lead) + V(1)))});
                        v_lines.invoke(L"forEach"_k, {formula([&](Arguments args117) mutable -> V {
                            V v_l = args117[0];
                            V v_i = args117[1];
                            (v_sm = minimum({v_sm, (V(v_i < v_cl) ? (v_colW / ((v_w1({v_l}) + (v_capAdv * v_kc)) + V(0.5))) : (v_colW / v_w1({v_l})))}));
                            return {};
                        })});
                        V v_score = ((v_sm * v_q) * (V(1) - (V(0.1) * maximum({V(0), (v_lines[L"length"_k] - v_cl)}))));
                        if(V(v_score > v_bs)){
                            (v_bs = v_score);
                            (v_best = record({{L"s"_k, v_sm}, {L"cl"_k, v_cl}, {L"lines"_k, v_lines}, {L"capS"_k, (v_sm * v_kc)}, {L"gap"_k, (v_sm * V(0.5))}}));
                        }
                    }
                }
                if(V(!v_best)){
                    (v_best = record({{L"s"_k, (v_u * V(0.06))}, {L"cl"_k, V(2)}, {L"lines"_k, list({v_rest})}, {L"capS"_k, ((v_u * V(0.06)) * V(2.67))}, {L"gap"_k, (v_u * V(0.03))}}));
                }
                (v_best.at(L"wOf"_k) = formula([=](Arguments args118) mutable -> V {
                    V v_t = args118[0];
                    return (v_w1({v_t}) * v_best[L"s"_k]);
                }));
                return v_best;
            })});
            V v_s;
            (v_s = v_L[L"s"_k]);
            V v_capLines = v_L[L"cl"_k];
            V v_capS = v_L[L"capS"_k];
            V v_capW = (v_capAdv * v_capS);
            V v_nl = v_L[L"lines"_k][L"length"_k];
            V v_besideOnly = V(v_nl <= v_capLines);
            V v_usedW = V(0);
            v_L[L"lines"_k].invoke(L"forEach"_k, {formula([&](Arguments args119) mutable -> V {
                V v_ln = args119[0];
                V v_i = args119[1];
                (v_usedW = maximum({v_usedW, ((V(v_i < v_capLines) ? (v_capW + v_L[L"gap"_k]) : V(0)) + v_L.invoke(L"wOf"_k, {v_ln}))}));
                return {};
            })});
            (v_usedW = maximum({v_usedW, ((v_capW + v_L[L"gap"_k]) + v_s)}));
            V v_hBlock = ((((maximum({v_nl, v_capLines}) - V(1)) * v_lead) * v_s) + v_s);
            V v_x0 = ((v_W / V(2)) - (v_usedW / V(2)));
            V v_top = (((v_H / V(2)) - (v_hBlock / V(2))) - (v_p[L"meta"_k] ? (v_s * V(0.3)) : V(0)));
            V v_capBand = ((((v_capLines - V(1)) * v_lead) + V(1)) * v_s);
            V v_capCy = (v_top + (v_capBand / V(2)));
            V v_lineY = formula([=](Arguments args120) mutable -> V {
                V v_i = args120[0];
                return (v_besideOnly ? (v_capCy + ((((v_i - ((v_nl - V(1)) / V(2))) * v_lead) * v_s) * (V(v_nl < v_capLines) ? V(1.15) : V(1)))) : ((v_top + (v_s / V(2))) + ((v_i * v_lead) * v_s)));
            });
            V v_out = v_tout({v_env});
            V v_yT = (v_top - (v_s * V(0.45)));
            V v_yB = ((v_top + v_hBlock) + (v_s * V(0.45)));
            if(v_p[L"rules"_k]){
                V v_e = (v_tin({v_env, V(0.05), V(0.6), v_E[L"inOutCubic"_k]}) * v_out);
                V v_lw = maximum({V(1.5), (v_s * V(0.02))});
                v_env.invoke(L"line"_k, {list({list({v_x0, v_yT}), list({(v_x0 + (v_usedW * v_e)), v_yT})}), v_sc[L"fg"_k], v_lw, V(0.9), V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_x0 + v_usedW), v_yB}), list({((v_x0 + v_usedW) - (v_usedW * v_e)), v_yB})}), v_sc[L"fg"_k], v_lw, V(0.9), V(false)});
            }
            if(v_p[L"meta"_k]){
                V v_a = (v_tin({v_env, V(0.3), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                V v_ls = (v_smallSize({v_env}) * V(0.9));
                V v_yM = (v_yB + (v_ls * V(1.3)));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.1)}, {L"align"_k, L"left"_v}, {L"x"_k, v_x0}, {L"y"_k, v_yM}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ([&](V t)->V{return bool(t) ? t : v_altCopy({v_env});})(v_romajiOf({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.1)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_x0 + v_usedW)}, {L"y"_k, v_yM}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            V v_capIt = record({{L"text"_k, v_cap}, {L"font"_k, v_p[L"capFont"_k]}, {L"size"_k, v_capS}, {L"x"_k, (v_x0 + (v_capW / V(2)))}, {L"y"_k, (v_capCy + (v_capS * V(0.02)))}, {L"color"_k, (V(v_p[L"cap"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"mi"_k, V(0)}});
            if(V(v_p[L"cap"_k] == L"outline"_v)){
                assign({v_capIt, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(2), (v_capS * V(0.014))})}})});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, v_capIt});
            v_L[L"lines"_k].invoke(L"forEach"_k, {formula([&](Arguments args121) mutable -> V {
                V v_ln = args121[0];
                V v_i = args121[1];
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ln}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_s}, {L"x"_k, (V(v_i < v_capLines) ? ((v_x0 + v_capW) + v_L[L"gap"_k]) : v_x0)}, {L"y"_k, v_lineY({v_i})}, {L"align"_k, L"left"_v}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (V(2) + (v_i * V(2)))}})})}));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_x0, v_top, (v_x0 + v_usedW), (v_top + v_hBlock)});})(v_bb);
        })}
    })});
    v_reg({L"justified"_v, record({
        {L"name"_k, L"版面"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args122) mutable -> V {
            V v_n = args122[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(22)) : t;})(V(v_n >= V(2)));
        })},
        {L"busy"_k, V(true)},
        {L"treat"_k, L"safe"_v},
        {L"plan"_k, formula([=](Arguments args123) mutable -> V {
            V v_rng = args123[0];
            V v_cut = args123[1];
            V v_st = args123[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fillFont"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v})})})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"band"_v, L"under"_v, L"bracket"_v})})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({V(0.28), V(0.5), V(0.66)})})}, {L"dens"_k, v_rng.invoke(L"range"_k, {V(0.062), V(0.078)})}});
        })},
        {L"render"_k, formula([=](Arguments args124) mutable -> V {
            V v_env = args124[0];
            V item125 = v_env;
            V v_W = item125[L"W"_k];
            V v_H = item125[L"H"_k];
            V v_sc = item125[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_text = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_n = root[L"glyphCount"_k]({v_text});
            V v_bx0 = (v_W * V(0.08));
            V v_bw = (v_W * V(0.84));
            V v_by0 = (v_H * V(0.09));
            V v_bh = (v_H * V(0.82));
            V v_rowsN = maximum({V(8), round((v_bh / (v_u * ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_p[L"dens"_k]))))});
            V v_rowH = (v_bh / v_rowsN);
            V v_fs = (v_rowH * V(0.6));
            V v_capH = (v_rowH * (V(v_n <= V(5)) ? V(3.4) : V(2.6)));
            V v_lines = list({v_text});
            V v_fitL = formula([=](Arguments args126) mutable -> V {
                V v_l = args126[0];
                V v_hmax = args126[1];
                return minimum({v_hmax, root[L"fitSize"_k]({v_l, v_p[L"font"_k], v_bw, v_hmax, record({{L"track"_k, V(0.04)}})})});
            });
            if(([&](V t)->V{return bool(t) ? V(v_n >= V(4)) : t;})(V(v_fitL({v_text, v_capH}) < (v_rowH * V(1.6))))){
                (v_lines = v_splitK({v_text, V(2)}));
            }
            V v_two = V(v_lines[L"length"_k] > V(1));
            V v_s2 = (v_two ? minimum(flatten({v_lines.invoke(L"map"_k, {formula([&](Arguments args127) mutable -> V {
                V v_l = args127[0];
                return v_fitL({v_l, (v_rowH * V(2.4))});
            })})}).items()) : V(0));
            V v_sizes = (v_two ? v_lines.invoke(L"map"_k, {formula([&](Arguments ) mutable -> V {
                return v_s2;
            })}) : list({v_fitL({v_text, v_capH})}));
            V v_lyH = (v_sizes.invoke(L"reduce"_k, {formula([&](Arguments args129) mutable -> V {
                V v_a = args129[0];
                V v_b = args129[1];
                return (v_a + v_b);
            }), V(0)}) + (((v_lines[L"length"_k] - V(1)) * v_rowH) * V(0.25)));
            V v_span = V(std::ceil((((v_lyH / v_rowH) + V(0.8))).number()));
            V v_r0 = round((v_p[L"pos"_k] * (v_rowsN - v_span)));
            V v_out = v_tout({v_env});
            V v_src = flatten({(v_flat({([&](V t)->V{return bool(t) ? t : v_text;})(v_env[L"cut"_k][L"lineText"_k])}) + (v_hasLatin({v_text}) ? L" / "_v : L"。"_v))});
            V v_adv = ([&](V t)->V{return bool(t) ? t : V(1);})(root[L"metrics"_k].invoke(L"adv"_k, {v_p[L"fillFont"_k], L"あ"_v}));
            V v_cpr = maximum({V(4), V(std::floor(((v_bw / ((v_fs * v_adv) * V(1.06)))).number()))});
            V v_off = V(0);
            for(V v_r = V(0); V(v_r < v_rowsN); (v_r++)){
                verifyBudget();
                if(([&](V t)->V{return bool(t) ? V(v_r < (v_r0 + v_span)) : t;})(V(v_r >= v_r0))){
                    continue;
                }
                V v_row = L""_v;
                for(V v_j = V(0); V(v_j < v_cpr); (v_j++)){
                    verifyBudget();
                    (v_row += v_src[((v_off + v_j) % v_src[L"length"_k])]);
                }
                (v_off += v_cpr);
                V v_a = (root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r * V(0.018))) / V(0.2))}) * v_out);
                if(V(v_a <= V(0.01))){
                    continue;
                }
                V v_sp = ((v_bw - v_rowW({v_row, v_p[L"fillFont"_k], v_fs})) / maximum({V(1), (v_cpr - V(1))}));
                v_fastRow({v_env, v_row, v_p[L"fillFont"_k], v_fs, v_bx0, (v_by0 + ((v_r + V(0.5)) * v_rowH)), v_sp, v_sc[L"sub"_k], (v_a * V(0.34))});
            }
            V v_yc = (v_by0 + ((v_r0 + (v_span / V(2))) * v_rowH));
            V v_mx = v_sizes[V(0)];
            V v_plate = V(v_p[L"mark"_k] == L"band"_v);
            V v_e = (v_tin({v_env, V(0.05), V(0.5), v_E[L"inOutExpo"_k]}) * v_out);
            if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(v_plate)){
                v_env.invoke(L"rect"_k, {(v_bx0 - (v_mx * V(0.2))), ((v_yc - (v_lyH / V(2))) - (v_mx * V(0.2))), ((v_bw + (v_mx * V(0.4))) * v_e), (v_lyH + (v_mx * V(0.4))), v_sc[L"accent"_k], V(1), V(false)});
            }
            if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(V(v_p[L"mark"_k] == L"under"_v))){
                V v_lw = maximum({V(3), (v_mx * V(0.05))});
                v_env.invoke(L"rect"_k, {v_bx0, ((v_yc + (v_lyH / V(2))) + (v_mx * V(0.2))), (v_bw * v_e), v_lw, v_sc[L"accent"_k], V(1), V(true)});
                v_env.invoke(L"rect"_k, {(v_bx0 + (v_bw * (V(1) - v_e))), (((v_yc - (v_lyH / V(2))) - (v_mx * V(0.2))) - v_lw), (v_bw * v_e), v_lw, v_sc[L"accent"_k], V(1), V(true)});
            }
            if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(V(v_p[L"mark"_k] == L"bracket"_v))){
                V v_aL = ((v_mx * V(0.45)) * v_e);
                V v_lw = maximum({V(2), (v_mx * V(0.04))});
                V v_yt = ((v_yc - (v_lyH / V(2))) - (v_mx * V(0.16)));
                V v_yb = ((v_yc + (v_lyH / V(2))) + (v_mx * V(0.16)));
                V v_g = (v_mx * V(0.14));
                v_env.invoke(L"line"_k, {list({list({((v_bx0 - v_g) + v_aL), v_yt}), list({(v_bx0 - v_g), v_yt}), list({(v_bx0 - v_g), v_yb}), list({((v_bx0 - v_g) + v_aL), v_yb})}), v_sc[L"accent"_k], v_lw, V(1), V(false)});
                v_env.invoke(L"line"_k, {list({list({(((v_bx0 + v_bw) + v_g) - v_aL), v_yt}), list({((v_bx0 + v_bw) + v_g), v_yt}), list({((v_bx0 + v_bw) + v_g), v_yb}), list({(((v_bx0 + v_bw) + v_g) - v_aL), v_yb})}), v_sc[L"accent"_k], v_lw, V(1), V(false)});
            }
            V v_ms = maximum({V(11), (v_rowH * V(0.28))});
            V v_fa = (v_tin({v_env, V(0.1), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ms}, {L"align"_k, L"left"_v}, {L"x"_k, v_bx0}, {L"y"_k, (v_by0 - (v_rowH * V(0.45)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_rowsN + L" × "_v) + v_cpr)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ms}, {L"align"_k, L"right"_v}, {L"x"_k, (v_bx0 + v_bw)}, {L"y"_k, ((v_by0 + v_bh) + (v_rowH * V(0.45)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
            V v_bb = V(nullptr);
            V v_y = (v_yc - (v_lyH / V(2)));
            V v_col = (v_plate ? v_onCol({v_sc, v_sc[L"accent"_k]}) : v_sc[L"fg"_k]);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args130) mutable -> V {
                V v_ln = args130[0];
                V v_i = args130[1];
                V v_ls = v_sizes[v_i];
                V v_nG = flatten({v_ln})[L"length"_k];
                (v_y += (v_ls / V(2)));
                V v_it;
                if(v_two){
                    (v_it = record({{L"text"_k, v_ln}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_ls}, {L"track"_k, V(0.04)}, {L"align"_k, (V(v_i == V(0)) ? L"left"_v : L"right"_v)}, {L"x"_k, (V(v_i == V(0)) ? v_bx0 : (v_bx0 + v_bw))}, {L"y"_k, v_y}, {L"color"_k, v_col}, {L"mi"_k, (v_i * V(3))}}));
                }else{
                    if(V(v_nG > V(1))){
                        V v_w0 = v_meas({v_ln, v_p[L"font"_k], v_ls})[L"w"_k];
                        (v_it = record({{L"text"_k, v_ln}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_ls}, {L"track"_k, ((v_bw - v_w0) / (v_ls * (v_nG - V(1))))}, {L"align"_k, L"left"_v}, {L"x"_k, v_bx0}, {L"y"_k, v_y}, {L"color"_k, v_col}, {L"mi"_k, V(0)}}));
                    }else{
                        (v_it = record({{L"text"_k, v_ln}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_ls}, {L"x"_k, (v_bx0 + (v_bw / V(2)))}, {L"y"_k, v_y}, {L"color"_k, v_col}, {L"mi"_k, V(0)}}));
                    }
                }
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                (v_y += ((v_ls / V(2)) + (v_rowH * V(0.25))));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_bx0, (v_yc - (v_lyH / V(2))), (v_bx0 + v_bw), (v_yc + (v_lyH / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"frameBox"_v, record({
        {L"name"_k, L"額縁"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"fits"_k, formula([=](Arguments args131) mutable -> V {
            V v_n = args131[0];
            return V(v_n <= V(20));
        })},
        {L"plan"_k, formula([=](Arguments args132) mutable -> V {
            V v_rng = args132[0];
            V v_cut = args132[1];
            V v_st = args132[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"serif"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"full"_v, L"double"_v, L"corners"_v})})}, {L"caps"_k, v_rng.invoke(L"pick"_k, {list({L"tl-br"_v, L"top-bottom"_v})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"tight"_v, L"wide"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args133) mutable -> V {
            V v_env = args133[0];
            V item134 = v_env;
            V v_W = item134[L"W"_k];
            V v_H = item134[L"H"_k];
            V v_sc = item134[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k), (v_port ? V(6) : V(12))});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.2)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * (v_port ? V(0.74) : V(0.68))), (v_H * V(0.36)), v_o}), (v_u * V(0.19))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_fw = (v_m[L"w"_k] + (v_size * V(1.6)));
            V v_fh = (v_m[L"h"_k] + (v_size * V(1.4)));
            if(V(v_p[L"shape"_k] == L"wide"_v)){
                (v_fw = maximum({v_fw, (v_W * (v_port ? V(0.82) : V(0.62)))}));
                (v_fh = maximum({v_fh, (v_fw * (v_port ? V(0.9) : V(0.5)))}));
            }
            (v_fw = minimum({v_fw, (v_W * V(0.9))}));
            (v_fh = minimum({v_fh, (v_H * V(0.86))}));
            V v_x0 = ((v_W / V(2)) - (v_fw / V(2)));
            V v_y0 = ((v_H / V(2)) - (v_fh / V(2)));
            V v_x1 = (v_x0 + v_fw);
            V v_y1 = (v_y0 + v_fh);
            V v_ls = (v_smallSize({v_env}) * V(0.9));
            V v_gp = (v_ls * V(0.7));
            V v_c1 = (L"No."_v + v_lineNo({v_env}));
            V v_c2 = ([&](V t)->V{return bool(t) ? t : root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]});})(v_romajiOf({v_env}));
            V v_w1 = v_meas({v_c1, v_monoF({v_env}), v_ls, record({{L"track"_k, V(0.12)}})})[L"w"_k];
            V v_w2 = v_meas({v_c2, v_monoF({v_env}), v_ls, record({{L"track"_k, V(0.12)}})})[L"w"_k];
            V v_tb = V(v_p[L"caps"_k] == L"top-bottom"_v);
            V v_a1 = (v_tb ? ((v_W / V(2)) - (v_w1 / V(2))) : (v_x0 + (v_ls * V(2.2))));
            V v_b2 = (v_tb ? ((v_W / V(2)) + (v_w2 / V(2))) : (v_x1 - (v_ls * V(2.2))));
            V v_e = (v_tin({v_env, V(0), V(0.85), v_E[L"inOutCubic"_k]}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_lw = maximum({V(2), (v_size * V(0.02))});
            V v_segsFor = formula([=](Arguments args135) mutable -> V {
                V v_X0 = args135[0];
                V v_Y0 = args135[1];
                V v_X1 = args135[2];
                V v_Y1 = args135[3];
                V v_gaps = args135[4];
                return (v_gaps ? list({list({list({v_X0, v_Y0}), list({(v_a1 - v_gp), v_Y0})}), list({list({((v_a1 + v_w1) + v_gp), v_Y0}), list({v_X1, v_Y0}), list({v_X1, v_Y1}), list({(v_b2 + v_gp), v_Y1})}), list({list({((v_b2 - v_w2) - v_gp), v_Y1}), list({v_X0, v_Y1}), list({v_X0, v_Y0})})}) : list({list({list({v_X0, v_Y0}), list({v_X1, v_Y0}), list({v_X1, v_Y1}), list({v_X0, v_Y1}), list({v_X0, v_Y0})})}));
            });
            if(V(v_e > V(0))){
                if(V(v_p[L"style"_k] == L"corners"_v)){
                    V v_arm = ((minimum({v_fw, v_fh}) * V(0.22)) * v_e);
                    list({list({v_x0, v_y0, V(1), V(1)}), list({v_x1, v_y0, (-V(1)), V(1)}), list({v_x1, v_y1, (-V(1)), (-V(1))}), list({v_x0, v_y1, V(1), (-V(1))})}).invoke(L"forEach"_k, {formula([&](Arguments args136) mutable -> V {
                        V item137 = args136[0];
                        V v_X = item137[0u];
                        V v_Y = item137[1u];
                        V v_dx = item137[2u];
                        V v_dy = item137[3u];
                        return v_env.invoke(L"line"_k, {list({list({(v_X + (v_dx * v_arm)), v_Y}), list({v_X, v_Y}), list({v_X, (v_Y + (v_dy * v_arm))})}), v_sc[L"fg"_k], (v_lw * V(1.4)), V(1), V(false)});
                    })});
                }else{
                    v_segsPartial({v_env, v_segsFor({v_x0, v_y0, v_x1, v_y1, V(true)}), v_e, v_sc[L"fg"_k], v_lw, V(1), V(false)});
                    if(V(v_p[L"style"_k] == L"double"_v)){
                        V v_d = (v_size * V(0.16));
                        v_segsPartial({v_env, v_segsFor({(v_x0 + v_d), (v_y0 + v_d), (v_x1 - v_d), (v_y1 - v_d), V(false)}), root[L"clamp"_k]({((v_e * V(1.15)) - V(0.15))}), v_sc[L"sub"_k], maximum({V(1), (v_lw * V(0.5))}), V(0.8), V(false)});
                    }
                }
                V v_ca = root[L"clamp"_k]({((v_e * V(2)) - V(0.6))});
                if(V(v_ca > V(0))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_c1}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.12)}, {L"align"_k, L"left"_v}, {L"x"_k, v_a1}, {L"y"_k, v_y0}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_c2}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.12)}, {L"align"_k, L"right"_v}, {L"x"_k, v_b2}, {L"y"_k, v_y1}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                }
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.2)}, {L"color"_k, v_sc[L"fg"_k]}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_W / V(2)) - (v_m[L"w"_k] / V(2))), ((v_H / V(2)) - (v_m[L"h"_k] / V(2))), ((v_W / V(2)) + (v_m[L"w"_k] / V(2))), ((v_H / V(2)) + (v_m[L"h"_k] / V(2)))});})(v_bb);
        })}
    })});
    bindFormula(v_bubblePoly, [=](Arguments args138) mutable -> V {
        V v_shape = args138[0];
        V v_cx = args138[1];
        V v_cy = args138[2];
        V v_w = args138[3];
        V v_h = args138[4];
        V v_size = args138[5];
        V v_tailSide = args138[6];
        V v_x0 = (v_cx - (v_w / V(2)));
        V v_y0 = (v_cy - (v_h / V(2)));
        V v_x1 = (v_cx + (v_w / V(2)));
        V v_y1 = (v_cy + (v_h / V(2)));
        V v_tipX = (v_cx + ((v_tailSide * v_w) * V(0.36)));
        V v_tipY = (v_y1 + (v_size * V(0.75)));
        if(V(v_shape == L"ellipse"_v)){
            V v_rx = (v_w / V(2));
            V v_ry = (v_h / V(2));
            V v_M = V(56);
            V v_ta = ((V(v_tailSide > V(0)) ? V(62) : V(118)) * root[L"DEG"_k]);
            V v_dA = V(0.16);
            V v_pts = list({});
            for(V v_i = V(0); V(v_i < v_M); (v_i++)){
                verifyBudget();
                V v_a = ((v_i / v_M) * root[L"TAU"_k]);
                if(V(V(std::abs(((v_a - v_ta)).number())) < v_dA)){
                    if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_a > v_ta) : t;})(V(v_pts[L"tipDone"_k] != V(true)));})(V(V(std::abs(((v_a - v_ta)).number())) < (((root[L"TAU"_k] / v_M) / V(2)) + V(0.000001))))){
                        v_pts.invoke(L"push"_k, {list({v_tipX, v_tipY})});
                        (v_pts.at(L"tipDone"_k) = V(true));
                    }
                    continue;
                }
                v_pts.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_rx)), (v_cy + (V(std::sin((v_a).number())) * v_ry))})});
            }
            if(V(!v_pts[L"tipDone"_k])){
                v_pts.invoke(L"push"_k, {list({v_tipX, v_tipY})});
            }
            return record({{L"pts"_k, v_pts}, {L"tip"_k, list({v_tipX, v_tipY})}});
        }
        V v_r = minimum({(v_h * V(0.42)), (v_size * V(0.9))});
        V v_seg = V(6);
        V v_pts = list({});
        V v_corner = formula([=](Arguments args139) mutable -> V {
            V v_ccx = args139[0];
            V v_ccy = args139[1];
            V v_a0 = args139[2];
            for(V v_i = V(0); V(v_i <= v_seg); (v_i++)){
                verifyBudget();
                V v_a = ((v_a0 + ((V(90) * v_i) / v_seg)) * root[L"DEG"_k]);
                v_pts.invoke(L"push"_k, {list({(v_ccx + (V(std::cos((v_a).number())) * v_r)), (v_ccy + (V(std::sin((v_a).number())) * v_r))})});
            }
            return {};
        });
        v_corner({(v_x1 - v_r), (v_y0 + v_r), (-V(90))});
        v_corner({(v_x1 - v_r), (v_y1 - v_r), V(0)});
        V v_bw = minimum({(v_size * V(0.55)), (v_w * V(0.18))});
        V v_bc = (v_cx + ((v_tailSide * v_w) * V(0.2)));
        if(V(v_tailSide > V(0))){
            v_pts.invoke(L"push"_k, {list({(v_bc + (v_bw / V(2))), v_y1}), list({v_tipX, v_tipY}), list({(v_bc - (v_bw / V(2))), v_y1})});
        }else{
            v_pts.invoke(L"push"_k, {list({(v_bc + (v_bw / V(2))), v_y1}), list({v_tipX, v_tipY}), list({(v_bc - (v_bw / V(2))), v_y1})});
        }
        v_corner({(v_x0 + v_r), (v_y1 - v_r), V(90)});
        v_corner({(v_x0 + v_r), (v_y0 + v_r), V(180)});
        return record({{L"pts"_k, v_pts}, {L"tip"_k, list({v_tipX, v_tipY})}});
    });
    v_reg({L"bubble"_v, record({
        {L"name"_k, L"吹き出し"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"enterBias"_k, record({{L"pop"_k, V(2)}, {L"drop"_k, V(1.4)}, {L"spin"_k, V(0.5)}})},
        {L"fits"_k, formula([=](Arguments args140) mutable -> V {
            V v_n = args140[0];
            return V(v_n <= V(20));
        })},
        {L"treat"_k, L"safe"_v},
        {L"plan"_k, formula([=](Arguments args141) mutable -> V {
            V v_rng = args141[0];
            V v_cut = args141[1];
            V v_st = args141[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"round"_v, L"ellipse"_v, L"thought"_v, L"round"_v})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"fill"_v, L"outline"_v, L"fill"_v})})}, {L"tail"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"off"_k, v_rng.invoke(L"range"_k, {(-V(0.05)), V(0.05)})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(3)), V(3)})}, {L"burst"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args142) mutable -> V {
            V v_env = args142[0];
            V item143 = v_env;
            V v_W = item143[L"W"_k];
            V v_H = item143[L"H"_k];
            V v_sc = item143[L"sc"_k];
            V v_ctx = item143[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_ell = V(v_p[L"shape"_k] != L"round"_v);
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_n0 = root[L"glyphCount"_k]({v_t0});
            V v_text = (([&](V t)->V{return bool(t) ? V(!v_port) : t;})(([&](V t)->V{return bool(t) ? V(v_n0 >= V(5)) : t;})(v_ell)) ? v_brk({v_t0, maximum({V(3), V(std::ceil(((v_n0 / V(2))).number()))})}) : v_brk({v_t0, (v_port ? V(6) : V(10))}));
            V v_o = record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.2)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * (v_port ? V(0.62) : (v_ell ? V(0.5) : V(0.6)))), (v_H * V(0.32)), v_o}), (v_u * V(0.15))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_w = ((v_m[L"w"_k] * (v_ell ? V(1.34) : V(1))) + (v_size * (v_ell ? V(1.1) : V(1.2))));
            V v_h = ((v_m[L"h"_k] * (v_ell ? V(1.3) : V(1))) + (v_size * (v_ell ? V(1) : V(0.95))));
            V v_cx = ((v_W / V(2)) + (v_p[L"off"_k] * v_W));
            V v_cy = ((v_H / V(2)) - (v_size * V(0.3)));
            V v_fill = ([&](V t)->V{return bool(t) ? t : V(v_p[L"shape"_k] == L"thought"_v);})(V(v_p[L"style"_k] == L"fill"_v));
            V v_plate = v_sc[L"ink"_k];
            V v_tcol = (v_fill ? v_onCol({v_sc, v_plate}) : v_sc[L"fg"_k]);
            V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.32))}), V(1.7)}) * (V(1) - v_E[L"inCubic"_k]({root[L"clamp"_k]({(v_env[L"pOut"_k] * V(1.2))})})));
            V v_sh = (V(v_p[L"shape"_k] == L"thought"_v) ? L"ellipse"_v : v_p[L"shape"_k]);
            V v_B = v_bubblePoly({v_sh, v_cx, v_cy, v_w, v_h, v_size, v_p[L"tail"_k]});
            V v_pivot = (V(v_p[L"shape"_k] == L"thought"_v) ? list({v_cx, v_cy}) : v_B[L"tip"_k]);
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_pivot[V(0)], v_pivot[V(1)]});
            v_ctx.invoke(L"rotate"_k, {(((v_p[L"tilt"_k] * root[L"DEG"_k]) * (V(1) - v_q)) * V(3))});
            v_ctx.invoke(L"scale"_k, {maximum({V(0.001), v_q}), maximum({V(0.001), v_q})});
            v_ctx.invoke(L"translate"_k, {(-v_pivot[V(0)]), (-v_pivot[V(1)])});
            if(V(v_q > V(0.001))){
                if(V(v_p[L"shape"_k] == L"thought"_v)){
                    V v_M = V(22);
                    V v_pts = list({});
                    for(V v_i = V(0); V(v_i < v_M); (v_i++)){
                        verifyBudget();
                        V v_a = ((v_i / v_M) * root[L"TAU"_k]);
                        V v_k = ((v_i % V(2)) ? V(1.08) : V(0.97));
                        v_pts.invoke(L"push"_k, {list({(v_cx + (((V(std::cos((v_a).number())) * v_w) / V(2)) * v_k)), (v_cy + (((V(std::sin((v_a).number())) * v_h) / V(2)) * v_k))})});
                    }
                    v_env.invoke(L"blob"_k, {v_pts, v_plate, V(1), V(false)});
                    V v_tx = (v_cx + ((v_p[L"tail"_k] * v_w) * V(0.34)));
                    V v_ty = (v_cy + (v_h / V(2)));
                    list({list({V(0.45), V(0.2)}), list({V(0.85), V(0.12)}), list({V(1.15), V(0.07)})}).invoke(L"forEach"_k, {formula([&](Arguments args144) mutable -> V {
                        V item145 = args144[0];
                        V v_d = item145[0u];
                        V v_r = item145[1u];
                        return v_env.invoke(L"circle"_k, {(v_tx + (((v_p[L"tail"_k] * v_size) * v_d) * V(0.8))), (v_ty + ((v_size * v_d) * V(0.75))), ((v_size * v_r) * V(1.4)), v_plate, V(nullptr), V(0), V(1), V(false)});
                    })});
                }else{
                    if(v_fill){
                        v_env.invoke(L"poly"_k, {v_B[L"pts"_k], v_plate, V(1), V(false)});
                    }else{
                        v_env.invoke(L"line"_k, {v_closeLoop({v_B[L"pts"_k]}), v_sc[L"fg"_k], maximum({V(3), (v_size * V(0.05))}), V(1), V(false)});
                    }
                }
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, (v_cy + (v_size * V(0.02)))}, {L"track"_k, V(0.02)}, {L"lead"_k, V(1.2)}, {L"color"_k, v_tcol}})});
            v_ctx.invoke(L"restore"_k);
            if(v_p[L"burst"_k]){
                V v_a = (root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.2)) / V(0.2))}) * v_tout({v_env}));
                if(V(v_a > V(0))){
                    V v_bx = (v_cx - (v_p[L"tail"_k] * ((v_w / V(2)) + (v_size * V(0.05)))));
                    V v_by = ((v_cy - (v_h / V(2))) - (v_size * V(0.05)));
                    V v_L = ((v_size * V(0.45)) * v_E[L"outExpo"_k]({v_a}));
                    list({(-V(30)), V(0), V(30)}).invoke(L"forEach"_k, {formula([&](Arguments args146) mutable -> V {
                        V v_d = args146[0];
                        V v_i = args146[1];
                        V v_ang = ((((-V(90)) - (v_p[L"tail"_k] * V(45))) + (v_d * V(0.9))) * root[L"DEG"_k]);
                        V v_r0 = (v_size * V(0.25));
                        v_env.invoke(L"line"_k, {list({list({(v_bx + (V(std::cos((v_ang).number())) * v_r0)), (v_by + (V(std::sin((v_ang).number())) * v_r0))}), list({(v_bx + (V(std::cos((v_ang).number())) * (v_r0 + (v_L * (V(v_i == V(1)) ? V(1.2) : V(0.9)))))), (v_by + (V(std::sin((v_ang).number())) * (v_r0 + (v_L * (V(v_i == V(1)) ? V(1.2) : V(0.9))))))})}), v_sc[L"accent"_k], maximum({V(3), (v_size * V(0.05))}), V(1), V(false)});
                        return {};
                    })});
                }
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_cx - (v_w / V(2))), (v_cy - (v_h / V(2))), (v_cx + (v_w / V(2))), (v_cy + (v_h / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"subtitleBar"_v, record({
        {L"name"_k, L"字幕帯"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args147) mutable -> V {
            V v_n = args147[0];
            return V(v_n <= V(26));
        })},
        {L"busy"_k, V(true)},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args148) mutable -> V {
            V v_rng = args148[0];
            V v_cut = args148[1];
            V v_st = args148[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v})})})}, {L"bigFont"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"big"_k, v_rng.invoke(L"pick"_k, {list({L"dim"_v, L"outline"_v})})}, {L"bar"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.13)})}, {L"tc"_k, v_rng.invoke(L"pick"_k, {list({L"rec"_v, L"scene"_v})})}, {L"place"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"band"_v})})}, {L"drift"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args149) mutable -> V {
            V v_env = args149[0];
            V item150 = v_env;
            V v_W = item150[L"W"_k];
            V v_H = item150[L"H"_k];
            V v_sc = item150[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_lb = v_env[L"ltb"_k];
            V v_cand = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"dim"_k]});
            V v_barC = v_cand[V(0)];
            v_cand.invoke(L"forEach"_k, {formula([&](Arguments args151) mutable -> V {
                V v_c = args151[0];
                if(V(root[L"lum"_k]({v_c}) < root[L"lum"_k]({v_barC}))){
                    (v_barC = v_c);
                }
                return {};
            })});
            V v_pic = ([&](V t)->V{return bool(t) ? V(V(std::abs(((root[L"lum"_k]({v_sc[L"dim"_k]}) - root[L"lum"_k]({v_sc[L"bg"_k]}))).number())) > V(0.03)) : t;})(V(v_barC == v_sc[L"bg"_k]));
            V v_bh = (v_H * (v_port ? (v_p[L"bar"_k] * V(0.62)) : v_p[L"bar"_k]));
            V v_e = (v_tin({v_env, V(0), V(0.55), v_E[L"outExpo"_k]}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_out = v_tout({v_env});
            V v_hh0 = (v_bh * v_e);
            if(([&](V t)->V{return bool(t) ? V(v_hh0 > V(0.5)) : t;})(v_pic)){
                v_env.invoke(L"rect"_k, {(-V(2)), v_hh0, (v_W + V(4)), (v_H - (v_hh0 * V(2))), v_sc[L"dim"_k], root[L"clamp"_k]({(v_e * V(1.4))}), V(false)});
            }
            V v_bt = v_flat({v_text});
            V v_bs = minimum({root[L"fitSize"_k]({v_bt, v_p[L"bigFont"_k], (v_W * V(0.94)), (v_H * V(0.6))}), (v_H * V(0.6))});
            V v_ba = (v_tin({v_env, V(0.05), V(0.6), v_E[L"outCubic"_k]}) * v_out);
            if(V(v_ba > V(0.01))){
                V v_bx = ((v_W / V(2)) + (((((v_lb / maximum({V(1), v_env[L"cut"_k][L"dur"_k]})) - V(0.5)) * v_W) * V(0.03)) * v_p[L"drift"_k]));
                if(V(v_p[L"big"_k] == L"outline"_v)){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_bt}, {L"font"_k, v_p[L"bigFont"_k]}, {L"size"_k, v_bs}, {L"x"_k, v_bx}, {L"y"_k, (v_H / V(2))}, {L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.2), (v_bs * V(0.006))})}, {L"strokeColor"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (V(0.4) * v_ba)}, {L"ghost"_k, V(false)}})});
                }else{
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_bt}, {L"font"_k, v_p[L"bigFont"_k]}, {L"size"_k, v_bs}, {L"x"_k, v_bx}, {L"y"_k, (v_H / V(2))}, {L"color"_k, (v_pic ? v_sc[L"bg"_k] : v_sc[L"dim"_k])}, {L"alpha"_k, (v_ba * (v_pic ? V(0.7) : V(1)))}, {L"ghost"_k, V(false)}})});
                }
            }
            V v_hh = (v_bh * v_e);
            if(V(v_hh > V(0.5))){
                v_env.invoke(L"rect"_k, {(-V(2)), (-V(2)), (v_W + V(4)), (v_hh + V(2)), v_barC, V(1), V(false)});
                v_env.invoke(L"rect"_k, {(-V(2)), (v_H - v_hh), (v_W + V(4)), (v_hh + V(2)), v_barC, V(1), V(false)});
                v_env.invoke(L"line"_k, {list({list({V(0), v_hh}), list({v_W, v_hh})}), v_sc[L"sub"_k], V(1.2), V(0.35), V(false)});
                v_env.invoke(L"line"_k, {list({list({V(0), (v_H - v_hh)}), list({v_W, (v_H - v_hh)})}), v_sc[L"sub"_k], V(1.2), V(0.35), V(false)});
            }
            V v_ls = minimum({(v_smallSize({v_env}) * V(0.9)), (v_bh * V(0.3))});
            V v_ta = (root[L"clamp"_k]({((v_e - V(0.6)) * V(2.5))}) * v_out);
            if(V(v_ta > V(0))){
                V v_y = (v_hh / V(2));
                if(V(v_p[L"tc"_k] == L"rec"_v)){
                    if(V((v_env[L"step"_k] % V(2)) == V(0))){
                        v_env.invoke(L"circle"_k, {(v_W * V(0.05)), v_y, (v_ls * V(0.35)), v_sc[L"accent"_k], V(nullptr), V(0), v_ta, V(false)});
                    }
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, L"REC"_v}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.12)}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_W * V(0.05)) + (v_ls * V(0.8)))}, {L"y"_k, v_y}, {L"color"_k, v_onCol({v_sc, v_barC})}, {L"alpha"_k, v_ta}, {L"ghost"_k, V(false)}})});
                }else{
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, (((L"SCENE "_v + v_lineNo({v_env})) + L"  /  CUT "_v) + v_pad2({((v_env[L"cut"_k][L"index"_k] | V(0)) + V(1))}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.12)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.05))}, {L"y"_k, v_y}, {L"color"_k, v_onCol({v_sc, v_barC})}, {L"alpha"_k, v_ta}, {L"ghost"_k, V(false)}})});
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, root[L"fmtTime"_k]({v_env[L"t"_k], V(24)})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.08)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_W * V(0.95))}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ta}, {L"ghost"_k, V(false)}})});
            }
            V v_o = record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.25)}});
            V v_t2 = v_text;
            V v_ss;
            V v_maxH = (V(v_p[L"place"_k] == L"bar"_v) ? (v_bh * V(0.62)) : (v_bh * V(0.8)));
            (v_ss = minimum({root[L"fitSize"_k]({v_t2, v_p[L"font"_k], (v_W * V(0.84)), v_maxH, v_o}), (v_u * V(0.058))}));
            if(([&](V t)->V{return bool(t) ? V(root[L"glyphCount"_k]({v_text}) > V(8)) : t;})(V(v_ss < (v_u * V(0.04))))){
                (v_t2 = v_brk({v_text, V(std::ceil(((root[L"glyphCount"_k]({v_text}) / V(2))).number()))}));
                (v_ss = minimum({root[L"fitSize"_k]({v_t2, v_p[L"font"_k], (v_W * V(0.84)), (v_maxH * V(1.5)), v_o}), (v_u * V(0.05))}));
            }
            V v_m = v_meas({v_t2, v_p[L"font"_k], v_ss, v_o});
            V v_sy;
            V v_scol;
            if(V(v_p[L"place"_k] == L"bar"_v)){
                (v_sy = (v_H - (v_bh / V(2))));
                (v_scol = v_onCol({v_sc, v_barC}));
            }else{
                (v_sy = (((v_H - v_bh) - (v_m[L"h"_k] / V(2))) - (v_ss * V(0.9))));
                V v_pa = (root[L"clamp"_k]({((v_e - V(0.3)) * V(2))}) * v_out);
                if(V(v_pa > V(0))){
                    v_env.invoke(L"rect"_k, {(((v_W / V(2)) - (v_m[L"w"_k] / V(2))) - (v_ss * V(0.8))), ((v_sy - (v_m[L"h"_k] / V(2))) - (v_ss * V(0.35))), (v_m[L"w"_k] + (v_ss * V(1.6))), (v_m[L"h"_k] + (v_ss * V(0.7))), v_barC, (V(0.72) * v_pa), V(false)});
                }
                (v_scol = v_onCol({v_sc, v_barC}));
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_t2}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_ss}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_sy}, {L"track"_k, V(0.06)}, {L"lead"_k, V(1.25)}, {L"color"_k, v_scol}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_W / V(2)) - (v_m[L"w"_k] / V(2))), (v_sy - (v_m[L"h"_k] / V(2))), ((v_W / V(2)) + (v_m[L"w"_k] / V(2))), (v_sy + (v_m[L"h"_k] / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"ticker"_v, record({
        {L"name"_k, L"ティッカー"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.6)}, {L"slice"_k, V(1.4)}, {L"type"_k, V(1.2)}})},
        {L"fits"_k, formula([=](Arguments args152) mutable -> V {
            V v_n = args152[0];
            return V(v_n <= V(18));
        })},
        {L"plan"_k, formula([=](Arguments args153) mutable -> V {
            V v_rng = args153[0];
            V v_cut = args153[1];
            V v_st = args153[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"tag"_k, v_rng.invoke(L"pick"_k, {list({L"LIVE"_v, L"NOW"_v, L"ON AIR"_v, L"LIVE"_v})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.8), V(1.3)})}, {L"main"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"left"_v, L"center"_v})})}, {L"bug"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args154) mutable -> V {
            V v_env = args154[0];
            V item155 = v_env;
            V v_W = item155[L"W"_k];
            V v_H = item155[L"H"_k];
            V v_sc = item155[L"sc"_k];
            V v_ctx = item155[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_bandH = (v_u * V(0.075));
            V v_bandY = ((v_H - v_bandH) - (v_H * (v_port ? V(0.12) : V(0.085))));
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            V v_eB = (v_tin({v_env, V(0), V(0.5), v_E[L"outExpo"_k]}) * v_out);
            V v_tagC = v_sc[L"accent"_k];
            V v_bandC = (V(v_sc[L"ink"_k] == v_sc[L"accent"_k]) ? v_sc[L"fg"_k] : v_sc[L"ink"_k]);
            V v_ts = (v_bandH * V(0.42));
            V v_tagW = (v_meas({v_p[L"tag"_k], v_monoF({v_env}), v_ts, record({{L"track"_k, V(0.12)}})})[L"w"_k] + (v_ts * V(2.6)));
            V v_x0 = (v_W * V(0.04));
            V v_bw = ((v_W - v_x0) * v_eB);
            if(V(v_bw > V(1))){
                v_env.invoke(L"rect"_k, {v_x0, v_bandY, v_bw, v_bandH, v_bandC, V(1), V(false)});
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    V v_unit = (v_flat({([&](V t)->V{return bool(t) ? t : v_text0;})(v_env[L"cut"_k][L"lineText"_k])}) + L"　◆　"_v);
                    V v_fs = (v_bandH * V(0.46));
                    V v_per = v_rowW({v_unit, v_bodyF({v_env}), v_fs});
                    V v_reps = minimum({V(40), (V(std::ceil((((v_W * V(1.2)) / maximum({V(1), v_per}))).number())) + V(2))});
                    V v_off = ((((((v_env[L"ltb"_k] * v_p[L"speed"_k]) * v_u) * V(0.22)) % v_per) + v_per) % v_per);
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(v_x0 + v_tagW), v_bandY, maximum({V(0), (v_bw - v_tagW)}), v_bandH});
                    v_ctx.invoke(L"clip"_k);
                    v_fastRow({v_env, v_unit.invoke(L"repeat"_k, {v_reps}), v_bodyF({v_env}), v_fs, (((v_x0 + v_tagW) + (v_ts * V(0.8))) - v_off), (v_bandY + (v_bandH / V(2))), V(0), v_onCol({v_sc, v_bandC}), V(1)});
                    v_ctx.invoke(L"restore"_k);
                }
            }
            V v_tq = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.08)) / V(0.3))}), V(1.6)}) * v_out);
            if(V(v_tq > V(0.01))){
                V v_th = ((v_bandH * V(1)) * v_tq);
                v_env.invoke(L"rect"_k, {v_x0, (((v_bandY + (v_bandH / V(2))) - (v_th / V(2))) - ((v_bandH * V(0.12)) * v_tq)), v_tagW, (v_th + ((v_bandH * V(0.24)) * v_tq)), v_tagC, V(1), V(true)});
                V v_tc = v_onCol({v_sc, v_tagC});
                if(V((v_env[L"step"_k] % V(3)) != V(0))){
                    v_env.invoke(L"circle"_k, {(v_x0 + (v_ts * V(0.95))), (v_bandY + (v_bandH / V(2))), ((v_ts * V(0.28)) * v_tq), v_tc, V(nullptr), V(0), V(1), V(false)});
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"tag"_k]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ts * v_tq)}, {L"track"_k, V(0.12)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + (v_ts * V(1.6)))}, {L"y"_k, (v_bandY + (v_bandH / V(2)))}, {L"color"_k, v_tc}, {L"ghost"_k, V(false)}})});
            }
            V v_ca = root[L"clamp"_k]({((v_eB - V(0.7)) * V(3.3))});
            if(V(v_ca > V(0))){
                V v_tt = root[L"fmtTime"_k]({v_env[L"t"_k]});
                V v_tsz = (v_ts * V(0.9));
                V v_tw = (v_meas({v_tt, v_monoF({v_env}), v_tsz, record({{L"track"_k, V(0.08)}})})[L"w"_k] + (v_tsz * V(1.4)));
                v_env.invoke(L"rect"_k, {((v_W - (v_W * V(0.04))) - v_tw), (v_bandY - (v_tsz * V(1.7))), v_tw, (v_tsz * V(1.7)), v_sc[L"fg"_k], v_ca, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_tt}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_tsz}, {L"track"_k, V(0.08)}, {L"x"_k, ((v_W - (v_W * V(0.04))) - (v_tw / V(2)))}, {L"y"_k, (v_bandY - (v_tsz * V(0.85)))}, {L"color"_k, v_onCol({v_sc, v_sc[L"fg"_k]})}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
            }
            if(v_p[L"bug"_k]){
                V v_a = (v_tin({v_env, V(0.2), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                V v_bs = (v_smallSize({v_env}) * V(0.85));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"CH."_v + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_bs}, {L"track"_k, V(0.2)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_W * V(0.95))}, {L"y"_k, (v_H * V(0.07))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"rect"_k, {((v_W * V(0.95)) - (v_bs * V(0.3))), ((v_H * V(0.07)) + (v_bs * V(0.9))), (v_bs * V(0.3)), (v_bs * V(0.3)), v_sc[L"accent"_k], v_a, V(false)});
            }
            V v_left = V(v_p[L"main"_k] == L"left"_v);
            V v_text = v_brk({v_text0, (v_port ? V(6) : V(11))});
            V v_o = record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.15)}});
            V v_avail = (v_bandY - (v_H * V(0.1)));
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * V(0.84)), (v_avail * V(0.7)), v_o}), (v_u * V(0.2))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_y = (v_left ? (((v_bandY - (v_bandH * V(0.55))) - (v_m[L"h"_k] / V(2))) - (v_size * V(0.2))) : ((v_H * V(0.1)) + (v_avail / V(2))));
            V v_x = (v_left ? (v_x0 + (v_size * V(0.1))) : (v_W / V(2)));
            if(v_left){
                V v_le = (v_tin({v_env, V(0.1), V(0.5)}) * v_out);
                v_env.invoke(L"rect"_k, {v_x0, ((v_y - (v_m[L"h"_k] / V(2))) - (v_size * V(0.28))), maximum({V(0), ((v_size * V(1.2)) * v_le)}), maximum({V(3), (v_size * V(0.06))}), v_sc[L"accent"_k], V(1), V(false)});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, (v_left ? L"left"_v : L"center"_v)}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_sc[L"fg"_k]}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_left ? v_x : (v_x - (v_m[L"w"_k] / V(2)))), (v_y - (v_m[L"h"_k] / V(2))), (v_left ? (v_x + v_m[L"w"_k]) : (v_x + (v_m[L"w"_k] / V(2)))), (v_y + (v_m[L"h"_k] / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"splitScreen"_v, record({
        {L"name"_k, L"二分割"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"emph"_k, V(1.6)},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.5)}, {L"slice"_k, V(1.4)}, {L"stretch"_k, V(1.2)}})},
        {L"fits"_k, formula([=](Arguments args156) mutable -> V {
            V v_n = args156[0];
            return V(v_n <= V(14));
        })},
        {L"busy"_k, V(true)},
        {L"treat"_k, V(false)},
        {L"plan"_k, formula([=](Arguments args157) mutable -> V {
            V v_rng = args157[0];
            V v_cut = args157[1];
            V v_st = args157[2];
            V v_port = V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"split"_k, (v_port ? v_rng.invoke(L"pick"_k, {list({L"h"_v, L"diag"_v, L"h"_v})}) : v_rng.invoke(L"pick"_k, {list({L"v"_v, L"diag"_v, L"v"_v, L"h"_v})}))}, {L"plate"_k, v_rng.invoke(L"pick"_k, {list({L"fg"_v, L"accent"_v, L"fg"_v})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {V(12), V(22)})}});
        })},
        {L"render"_k, formula([=](Arguments args158) mutable -> V {
            V v_env = args158[0];
            V item159 = v_env;
            V v_W = item159[L"W"_k];
            V v_H = item159[L"H"_k];
            V v_sc = item159[L"sc"_k];
            V v_ctx = item159[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_tOff = (V(root[L"contrast"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k]}) > V(2)) ? v_sc[L"fg"_k] : v_onCol({v_sc, v_sc[L"bg"_k]}));
            V v_plateC = (V(v_p[L"plate"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
            if(([&](V t)->V{return bool(t) ? t : V(root[L"contrast"_k]({v_plateC, v_sc[L"bg"_k]}) < V(1.6));})(V(v_onCol({v_sc, v_plateC}) == v_tOff))){
                (v_plateC = v_sc[L"fg"_k]);
            }
            V v_tOn = v_onCol({v_sc, v_plateC});
            V v_e = (v_tin({v_env, V(0), V(0.5), v_E[L"outExpo"_k]}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            V v_sd = v_p[L"side"_k];
            V v_plate;
            V v_other;
            if(V(v_p[L"split"_k] == L"h"_v)){
                V v_by = ((v_H / V(2)) + (((v_sd * (V(1) - v_e)) * v_H) * V(0.55)));
                (v_plate = (V(v_sd > V(0)) ? list({list({(-v_W), v_by}), list({(V(2) * v_W), v_by}), list({(V(2) * v_W), (V(2) * v_H)}), list({(-v_W), (V(2) * v_H)})}) : list({list({(-v_W), (-v_H)}), list({(V(2) * v_W), (-v_H)}), list({(V(2) * v_W), v_by}), list({(-v_W), v_by})})));
                (v_other = (V(v_sd > V(0)) ? list({list({(-v_W), (-v_H)}), list({(V(2) * v_W), (-v_H)}), list({(V(2) * v_W), v_by}), list({(-v_W), v_by})}) : list({list({(-v_W), v_by}), list({(V(2) * v_W), v_by}), list({(V(2) * v_W), (V(2) * v_H)}), list({(-v_W), (V(2) * v_H)})})));
            }else{
                V v_dx = (V(v_p[L"split"_k] == L"diag"_v) ? ((V(std::tan(((v_p[L"tilt"_k] * root[L"DEG"_k])).number())) * v_H) / V(2)) : V(0));
                V v_sh = ((v_sd * (V(1) - v_e)) * ((v_W * V(0.55)) + V(std::abs((v_dx).number()))));
                V v_ta = list({(((v_W / V(2)) + v_dx) + v_sh), (-v_H)});
                V v_tb = list({(((v_W / V(2)) - (v_dx * V(3))) + v_sh), (V(2) * v_H)});
                V v_bx = formula([=](Arguments args160) mutable -> V {
                    V v_y = args160[0];
                    return ((((v_W / V(2)) + v_dx) - ((V(2) * v_dx) * (v_y / v_H))) + v_sh);
                });
                V v_top = list({v_bx({(-v_H)}), (-v_H)});
                V v_bot = list({v_bx({(V(2) * v_H)}), (V(2) * v_H)});
                (v_plate = (V(v_sd > V(0)) ? list({v_top, list({(V(3) * v_W), (-v_H)}), list({(V(3) * v_W), (V(2) * v_H)}), v_bot}) : list({list({((-V(2)) * v_W), (-v_H)}), v_top, v_bot, list({((-V(2)) * v_W), (V(2) * v_H)})})));
                (v_other = (V(v_sd > V(0)) ? list({list({((-V(2)) * v_W), (-v_H)}), v_top, v_bot, list({((-V(2)) * v_W), (V(2) * v_H)})}) : list({v_top, list({(V(3) * v_W), (-v_H)}), list({(V(3) * v_W), (V(2) * v_H)}), v_bot})));
            }
            V v_clipTo = formula([=](Arguments args161) mutable -> V {
                V v_poly = args161[0];
                v_ctx.invoke(L"beginPath"_k);
                v_poly.invoke(L"forEach"_k, {formula([&](Arguments args162) mutable -> V {
                    V v_q = args162[0];
                    V v_i = args162[1];
                    return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_q[V(0)], v_q[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_q[V(0)], v_q[V(1)]}));
                })});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"clip"_k);
                return {};
            });
            if(V(v_e > V(0))){
                v_env.invoke(L"poly"_k, {v_plate, v_plateC, V(1), V(false)});
            }
            V v_text = v_brk({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k), (v_port ? V(5) : V(10))});
            V v_o = record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.08)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * V(0.86)), (v_H * (V(v_p[L"split"_k] == L"h"_v) ? V(0.36) : V(0.42))), v_o}), (v_u * V(0.3))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_cy = (V(v_p[L"split"_k] == L"h"_v) ? ((v_H / V(2)) + (V(v_m[L"h"_k] > (v_size * V(1.5))) ? V(0) : (v_size * V(0.04)))) : (v_H / V(2)));
            V v_it = formula([=](Arguments ) mutable -> V {
                return record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_cy}, {L"track"_k, V(0.02)}, {L"lead"_k, V(1.08)}});
            });
            V v_la = (v_tin({v_env, V(0.25), V(0.4), v_E[L"outCubic"_k]}) * v_tout({v_env}));
            V v_ls = (v_smallSize({v_env}) * V(0.9));
            V v_bb;
            v_ctx.invoke(L"save"_k);
            v_clipTo({v_other});
            (v_bb = root[L"mainDraw"_k]({v_env, assign({v_it({}), record({{L"color"_k, v_tOff}})})}));
            if(V(v_la > V(0))){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.15)}, {L"align"_k, (V(v_sd > V(0)) ? L"left"_v : L"right"_v)}, {L"x"_k, (V(v_sd > V(0)) ? (v_W * V(0.05)) : (v_W * V(0.95)))}, {L"y"_k, (([&](V t)->V{return bool(t) ? t : V(v_p[L"split"_k] != L"h"_v);})(V(v_sd > V(0))) ? (v_H * V(0.07)) : (v_H * V(0.93)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_la}, {L"ghost"_k, V(false)}})});
            }
            v_ctx.invoke(L"restore"_k);
            if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                v_ctx.invoke(L"save"_k);
                v_clipTo({v_plate});
                V v_b2 = root[L"mainDraw"_k]({v_env, assign({v_it({}), record({{L"color"_k, v_tOn}})})});
                (v_bb = root[L"unionBB"_k]({v_bb, v_b2}));
                if(V(v_la > V(0))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, ([&](V t)->V{return bool(t) ? t : root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]});})(v_romajiOf({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.15)}, {L"align"_k, (V(v_sd > V(0)) ? L"right"_v : L"left"_v)}, {L"x"_k, (V(v_sd > V(0)) ? (v_W * V(0.95)) : (v_W * V(0.05)))}, {L"y"_k, (([&](V t)->V{return bool(t) ? t : V(v_p[L"split"_k] != L"h"_v);})(V(v_sd > V(0))) ? (v_H * V(0.93)) : (v_H * V(0.07)))}, {L"color"_k, v_tOn}, {L"alpha"_k, v_la}, {L"ghost"_k, V(false)}})});
                }
                v_ctx.invoke(L"restore"_k);
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_W / V(2)) - (v_m[L"w"_k] / V(2))), (v_cy - (v_m[L"h"_k] / V(2))), ((v_W / V(2)) + (v_m[L"w"_k] / V(2))), (v_cy + (v_m[L"h"_k] / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"mirror"_v, record({
        {L"name"_k, L"鏡像"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args164) mutable -> V {
            V v_n = args164[0];
            return V(v_n <= V(16));
        })},
        {L"plan"_k, formula([=](Arguments args165) mutable -> V {
            V v_rng = args165[0];
            V v_cut = args165[1];
            V v_st = args165[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"strength"_k, v_rng.invoke(L"range"_k, {V(0.34), V(0.5)})}, {L"squash"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(0.7), V(0.85)})})}, {L"ripple"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"ticks"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args166) mutable -> V {
            V v_env = args166[0];
            V item167 = v_env;
            V v_W = item167[L"W"_k];
            V v_H = item167[L"H"_k];
            V v_sc = item167[L"sc"_k];
            V v_ctx = item167[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k), (v_port ? V(6) : V(12))});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * V(0.84)), (v_H * V(0.3)), v_o}), (v_u * V(0.22))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_RH = ((v_m[L"h"_k] * v_p[L"squash"_k]) + (v_size * V(0.1)));
            V v_cy = ((v_H / V(2)) - (v_RH * V(0.42)));
            V v_hz = ((v_cy + (v_m[L"h"_k] / V(2))) + (v_size * V(0.08)));
            V v_out = v_tout({v_env});
            V v_e = (v_tin({v_env, V(0), V(0.7), v_E[L"inOutCubic"_k]}) * v_out);
            if(V(v_e > V(0))){
                V v_hw = ((v_W * V(0.44)) * v_e);
                v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - v_hw), v_hz}), list({((v_W / V(2)) + v_hw), v_hz})}), v_sc[L"sub"_k], maximum({V(1.2), (v_u * V(0.0016))}), V(0.85), V(false)});
                if(v_p[L"ticks"_k]){
                    for(V v_k = (-V(8)); V(v_k <= V(8)); (v_k++)){
                        verifyBudget();
                        V v_x = ((v_W / V(2)) + ((v_k * v_W) * V(0.05)));
                        if(V(V(std::abs(((v_x - (v_W / V(2)))).number())) > v_hw)){
                            continue;
                        }
                        v_env.invoke(L"line"_k, {list({list({v_x, (v_hz - (v_u * V(0.006)))}), list({v_x, (v_hz + ((v_u * V(0.006)) * (V((v_k % V(4)) == V(0)) ? V(2) : V(1))))})}), v_sc[L"sub"_k], V(1.2), V(0.6), V(false)});
                    }
                }
                v_env.invoke(L"circle"_k, {((v_W / V(2)) - v_hw), v_hz, (v_u * V(0.005)), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
                v_env.invoke(L"circle"_k, {((v_W / V(2)) + v_hw), v_hz, (v_u * V(0.005)), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
            }
            V v_base = record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_cy}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_sc[L"fg"_k]}});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_K = V(9);
                for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                    verifyBudget();
                    V v_y0 = (v_hz + ((v_RH * v_k) / v_K));
                    V v_y1 = (v_hz + ((v_RH * (v_k + V(1))) / v_K));
                    V v_a = (v_p[L"strength"_k] * V(std::pow(((V(1) - ((v_k + V(0.5)) / v_K))).number(), (V(1.5)).number())));
                    V v_dx = (v_p[L"ripple"_k] ? ((((V(std::sin((((v_env[L"ltb"_k] * V(2.4)) + (v_k * V(0.9)))).number())) * v_size) * V(0.035)) * (v_k + V(1))) / v_K) : V(0));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(-v_W), v_y0, (v_W * V(3)), ((v_y1 - v_y0) + V(0.6))});
                    v_ctx.invoke(L"clip"_k);
                    v_ctx.invoke(L"translate"_k, {v_dx, v_hz});
                    v_ctx.invoke(L"scale"_k, {V(1), (-v_p[L"squash"_k])});
                    v_ctx.invoke(L"translate"_k, {V(0), (-v_hz)});
                    root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"alpha"_k, v_a}, {L"ghost"_k, V(false)}, {L"mi"_k, V(0)}})})});
                    v_ctx.invoke(L"restore"_k);
                }
            }
            V v_bb = root[L"mainDraw"_k]({v_env, assign({record(), v_base, record({{L"mi"_k, V(0)}})})});
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_W / V(2)) - (v_m[L"w"_k] / V(2))), (v_cy - (v_m[L"h"_k] / V(2))), ((v_W / V(2)) + (v_m[L"w"_k] / V(2))), (v_cy + (v_m[L"h"_k] / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"sideways"_v, record({
        {L"name"_k, L"縦倒し"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"emph"_k, V(1.3)},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.4)}, {L"slice"_k, V(1.3)}, {L"stretch"_k, V(1.3)}})},
        {L"fits"_k, formula([=](Arguments args168) mutable -> V {
            V v_n = args168[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"portrait"_k, V(1.3)},
        {L"plan"_k, formula([=](Arguments args169) mutable -> V {
            V v_rng = args169[0];
            V v_cut = args169[1];
            V v_st = args169[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"left"_v, L"right"_v})})}, {L"copy"_k, v_rng.invoke(L"pick"_k, {list({L"stack"_v, L"number"_v})})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args170) mutable -> V {
            V v_env = args170[0];
            V item171 = v_env;
            V v_W = item171[L"W"_k];
            V v_H = item171[L"H"_k];
            V v_sc = item171[L"sc"_k];
            V v_ctx = item171[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_text = ((v_port ? V(v_n > V(12)) : V(v_n > V(6))) ? v_brk({v_t0, V(std::ceil(((v_n / V(2))).number()))}) : v_t0);
            V v_o = record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.02)}});
            V v_L = (v_H * V(0.88));
            V v_T = (v_W * (v_port ? V(0.4) : V(0.3)));
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], v_L, v_T, v_o}), (v_u * (v_port ? V(0.34) : V(0.3)))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_left = V(v_p[L"side"_k] == L"left"_v);
            V v_mx = (v_W * V(0.05));
            V v_cx = (v_left ? (v_mx + (v_m[L"h"_k] / V(2))) : ((v_W - v_mx) - (v_m[L"h"_k] / V(2))));
            V v_rot = (v_left ? (-V(90)) : V(90));
            V v_out = v_tout({v_env});
            V v_rx = (v_left ? ((v_cx + (v_m[L"h"_k] / V(2))) + (v_W * V(0.035))) : ((v_cx - (v_m[L"h"_k] / V(2))) - (v_W * V(0.035))));
            if(v_p[L"rule"_k]){
                V v_e = (v_tin({v_env, V(0.05), V(0.6), v_E[L"inOutCubic"_k]}) * v_out);
                v_env.invoke(L"line"_k, {list({list({v_rx, (v_H * V(0.06))}), list({v_rx, ((v_H * V(0.06)) + ((v_H * V(0.88)) * v_e))})}), v_sc[L"accent"_k], maximum({V(2), (v_u * V(0.003))}), V(1), V(false)});
            }
            V v_ax0 = (v_left ? (v_rx + (v_W * V(0.04))) : (v_W * V(0.07)));
            V v_ax1 = (v_left ? (v_W * V(0.93)) : (v_rx - (v_W * V(0.04))));
            V v_aw = (v_ax1 - v_ax0);
            V v_ca = (v_tin({v_env, V(0.2), V(0.45), v_E[L"outCubic"_k]}) * v_out);
            if(([&](V t)->V{return bool(t) ? V(v_aw > (v_u * V(0.2))) : t;})(V(v_ca > V(0.01)))){
                V v_ls = v_smallSize({v_env});
                V v_copy = ([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"text"_k];})(v_env[L"cut"_k][L"lineText"_k]);
                V v_cs = minimum({(v_u * V(0.05)), root[L"fitSize"_k]({v_brk({v_copy, maximum({V(4), V(std::floor(((v_aw / (v_u * V(0.05)))).number()))})}), v_bodyF({v_env}), v_aw, (v_H * V(0.3)), record({{L"lead"_k, V(1.5)}})})});
                V v_ct = v_brk({v_copy, maximum({V(4), V(std::floor(((v_aw / (v_cs * V(1.02)))).number()))})});
                V v_cm = v_meas({v_ct, v_bodyF({v_env}), v_cs, record({{L"lead"_k, V(1.5)}})});
                V v_sl = (((V(1) - v_ca) * v_u) * V(0.03));
                if(V(v_p[L"copy"_k] == L"number"_v)){
                    V v_ns = minimum({(v_aw * V(0.5)), (v_H * V(0.3))});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_lineNo({v_env})}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_ns}, {L"align"_k, L"left"_v}, {L"x"_k, (v_ax0 - (v_ns * V(0.04)))}, {L"y"_k, (((v_H * V(0.1)) + (v_ns * V(0.45))) + v_sl)}, {L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.5), (v_ns * V(0.012))})}, {L"strokeColor"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                }else{
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.15)}, {L"align"_k, L"left"_v}, {L"x"_k, v_ax0}, {L"y"_k, ((v_H * V(0.1)) + v_sl)}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.15)}, {L"align"_k, L"left"_v}, {L"x"_k, v_ax0}, {L"y"_k, (((v_H * V(0.1)) + (v_ls * V(1.6))) + v_sl)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                }
                V v_by = ((v_H * V(0.9)) - (v_cm[L"h"_k] / V(2)));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ct}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_cs}, {L"lead"_k, V(1.5)}, {L"align"_k, L"left"_v}, {L"x"_k, v_ax0}, {L"y"_k, (v_by - v_sl)}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_ca * V(0.9))}, {L"ghost"_k, V(false)}})});
                V v_rom = v_romajiOf({v_env});
                if(([&](V t)->V{return bool(t) ? V(v_rom != v_copy) : t;})(v_rom)){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_rom}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.85))}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, v_ax0}, {L"y"_k, (((v_by - (v_cm[L"h"_k] / V(2))) - (v_ls * V(1.4))) - v_sl)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                }
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"track"_k, V(0.02)}, {L"lead"_k, V(1.02)}, {L"color"_k, v_sc[L"fg"_k]}})});
            v_ctx.invoke(L"restore"_k);
            V v_B = v_box({(v_cx - (v_m[L"h"_k] / V(2))), ((v_H / V(2)) - (v_m[L"w"_k] / V(2))), (v_cx + (v_m[L"h"_k] / V(2))), ((v_H / V(2)) + (v_m[L"w"_k] / V(2)))});
            return (v_bb ? v_B : V(nullptr));
        })}
    })});
    v_reg({L"edgeFrame"_v, record({
        {L"name"_k, L"外周"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args172) mutable -> V {
            V v_n = args172[0];
            return V(v_n <= V(16));
        })},
        {L"busy"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args173) mutable -> V {
            V v_rng = args173[0];
            V v_cut = args173[1];
            V v_st = args173[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"edgeFont"_k, v_rng.invoke(L"pick"_k, {list({L"body"_v, L"mono"_v})})}, {L"sep"_k, v_rng.invoke(L"pick"_k, {list({L"　／　"_v, L"　・　"_v, L"　—　"_v})})}, {L"speed"_k, ([&]()->V{V before71616=v_rng.invoke(L"range"_k, {V(0.6), V(1.2)});return before71616 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"corner"_k, v_rng.invoke(L"pick"_k, {list({L"square"_v, L"cross"_v})})}, {L"inner"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args174) mutable -> V {
            V v_env = args174[0];
            V item175 = v_env;
            V v_W = item175[L"W"_k];
            V v_H = item175[L"H"_k];
            V v_sc = item175[L"sc"_k];
            V v_ctx = item175[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_d = (v_u * V(0.045));
            V v_es = (v_u * V(0.024));
            V v_band = (v_es * V(1.7));
            V v_out = v_tout({v_env});
            V v_ef = (V(v_p[L"edgeFont"_k] == L"mono"_v) ? v_monoF({v_env}) : v_bodyF({v_env}));
            V v_unit = (v_flat({([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"text"_k];})(v_env[L"cut"_k][L"lineText"_k])}) + v_p[L"sep"_k]);
            V v_per = maximum({V(1), (v_rowW({v_unit, v_ef, v_es}) + ((flatten({v_unit})[L"length"_k] * v_es) * V(0.08)))});
            V v_edges = list({list({(v_d + v_band), v_d, ((v_W - (V(2) * v_d)) - (V(2) * v_band)), V(0)}), list({(v_W - v_d), (v_d + v_band), ((v_H - (V(2) * v_d)) - (V(2) * v_band)), V(90)}), list({((v_W - v_d) - v_band), (v_H - v_d), ((v_W - (V(2) * v_d)) - (V(2) * v_band)), V(180)}), list({v_d, ((v_H - v_d) - v_band), ((v_H - (V(2) * v_d)) - (V(2) * v_band)), V(270)})});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_edges.invoke(L"forEach"_k, {formula([&](Arguments args176) mutable -> V {
                    V item177 = args176[0];
                    V v_x = item177[0u];
                    V v_y = item177[1u];
                    V v_len = item177[2u];
                    V v_ang = item177[3u];
                    V v_k = args176[1];
                    V v_e = (v_tin({v_env, (v_k * V(0.07)), V(0.5), v_E[L"inOutCubic"_k]}) * v_out);
                    if(V(v_e <= V(0.001))){
                        return V{};
                    }
                    V v_reps = minimum({V(60), (V(std::ceil(((v_len / v_per)).number())) + V(2))});
                    V v_off = ((((((v_env[L"ltb"_k] * v_p[L"speed"_k]) * v_u) * V(0.07)) % v_per) + v_per) % v_per);
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_x, v_y});
                    v_ctx.invoke(L"rotate"_k, {(v_ang * root[L"DEG"_k])});
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {V(0), ((-v_band) / V(2)), (v_len * v_e), v_band});
                    v_ctx.invoke(L"clip"_k);
                    v_fastRow({v_env, v_unit.invoke(L"repeat"_k, {v_reps}), v_ef, v_es, ((-v_per) + v_off), V(0), (v_es * V(0.08)), v_sc[L"sub"_k], V(0.85)});
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
            }
            V v_cq = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.3))}), V(2)}) * v_out);
            if(V(v_cq > V(0))){
                list({list({v_d, v_d}), list({(v_W - v_d), v_d}), list({(v_W - v_d), (v_H - v_d)}), list({v_d, (v_H - v_d)})}).invoke(L"forEach"_k, {formula([&](Arguments args178) mutable -> V {
                    V item179 = args178[0];
                    V v_x = item179[0u];
                    V v_y = item179[1u];
                    if(V(v_p[L"corner"_k] == L"square"_v)){
                        V v_q = ((v_es * V(0.55)) * v_cq);
                        v_env.invoke(L"rect"_k, {(v_x - (v_q / V(2))), (v_y - (v_q / V(2))), v_q, v_q, v_sc[L"accent"_k], V(1), V(false)});
                    }else{
                        V v_q = ((v_es * V(0.6)) * v_cq);
                        V v_lw = maximum({V(1.5), (v_es * V(0.08))});
                        v_env.invoke(L"line"_k, {list({list({(v_x - v_q), v_y}), list({(v_x + v_q), v_y})}), v_sc[L"accent"_k], v_lw, V(1), V(false)});
                        v_env.invoke(L"line"_k, {list({list({v_x, (v_y - v_q)}), list({v_x, (v_y + v_q)})}), v_sc[L"accent"_k], v_lw, V(1), V(false)});
                    }
                    return {};
                })});
            }
            if(v_p[L"inner"_k]){
                V v_e = (v_tin({v_env, V(0.15), V(0.8), v_E[L"inOutCubic"_k]}) * v_out);
                V v_g = (v_d + (v_band * V(0.95)));
                v_env.invoke(L"polyPartial"_k, {list({list({v_g, v_g}), list({(v_W - v_g), v_g}), list({(v_W - v_g), (v_H - v_g)}), list({v_g, (v_H - v_g)}), list({v_g, v_g})}), v_e, v_sc[L"sub"_k], V(1.2), V(0.45), V(false)});
            }
            V v_text = v_brk({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k), (v_port ? V(6) : V(11))});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * V(0.72)), (v_H * V(0.5)), v_o}), (v_u * V(0.22))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_sc[L"fg"_k]}})});
            return ([&](V t)->V{return bool(t) ? t : root[L"centerBB"_k]({v_env, V(nullptr)});})(v_bb);
        })}
    })});
    v_reg({L"perspective"_v, record({
        {L"name"_k, L"奥行き"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"emph"_k, V(1.3)},
        {L"enterBias"_k, record({{L"zoom"_k, V(1.6)}, {L"stretch"_k, V(1.3)}})},
        {L"fits"_k, formula([=](Arguments args180) mutable -> V {
            V v_n = args180[0];
            return V(v_n <= V(14));
        })},
        {L"plan"_k, formula([=](Arguments args181) mutable -> V {
            V v_rng = args181[0];
            V v_cut = args181[1];
            V v_st = args181[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"floor"_v, L"side"_v, L"floor"_v})})}, {L"copies"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.45)})}, {L"guides"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"vx"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args182) mutable -> V {
            V v_env = args182[0];
            V item183 = v_env;
            V v_W = item183[L"W"_k];
            V v_H = item183[L"H"_k];
            V v_sc = item183[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k), (v_port ? V(6) : V(12))});
            V v_o = record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}});
            V v_side = V(v_p[L"mode"_k] == L"side"_v);
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * (v_side ? V(0.7) : V(0.84))), (v_H * V(0.22)), v_o}), (v_u * V(0.18))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_x0 = (v_side ? ((v_W / V(2)) - ((v_p[L"vx"_k] * v_W) * V(0.12))) : (v_W / V(2)));
            V v_y0 = (((v_H * V(0.74)) - (v_m[L"h"_k] / V(2))) + (v_size * V(0.5)));
            V v_V = (v_side ? list({((v_W / V(2)) + ((v_p[L"vx"_k] * v_W) * V(0.36))), (v_H * V(0.12))}) : list({(v_W / V(2)), (v_H * V(0.1))}));
            V v_out = v_tout({v_env});
            V v_K = v_p[L"copies"_k];
            V v_ph = ((v_env[L"ltb"_k] * v_p[L"speed"_k]) % V(1));
            V v_D = (V(std::hypot(((v_x0 - v_V[V(0)])).number(), ((v_y0 - v_V[V(1)])).number())) * (V(std::abs(((v_y0 - v_V[V(1)])).number())) / maximum({V(1), V(std::hypot(((v_x0 - v_V[V(0)])).number(), ((v_y0 - v_V[V(1)])).number()))})));
            V v_sy0 = (v_side ? V(1) : V(0.8));
            V v_X = ((V(2) * v_D) / ((v_m[L"h"_k] * v_sy0) * V(1.35)));
            V v_r = root[L"clamp"_k]({((v_X - V(1)) / (v_X + V(1))), V(0.45), V(0.8)});
            V v_at = formula([=](Arguments args184) mutable -> V {
                V v_z = args184[0];
                V v_k = V(std::pow((v_r).number(), (v_z).number()));
                return record({{L"k"_k, v_k}, {L"x"_k, (v_V[V(0)] + ((v_x0 - v_V[V(0)]) * v_k))}, {L"y"_k, (v_V[V(1)] + ((v_y0 - v_V[V(1)]) * v_k))}});
            });
            if(v_p[L"guides"_k]){
                V v_e = (v_tin({v_env, V(0), V(0.8), v_E[L"inOutCubic"_k]}) * v_out);
                if(V(v_e > V(0))){
                    V v_hw = ((v_m[L"w"_k] / V(2)) + (v_size * V(0.3)));
                    V v_yb = ((v_y0 + (v_m[L"h"_k] / V(2))) + (v_size * V(0.12)));
                    list({list({(v_x0 - v_hw), v_yb}), list({(v_x0 + v_hw), v_yb})}).invoke(L"forEach"_k, {formula([&](Arguments args185) mutable -> V {
                        V v_q = args185[0];
                        return v_env.invoke(L"polyPartial"_k, {list({v_q, v_V}), v_e, v_sc[L"sub"_k], V(1.2), V(0.4), V(false)});
                    })});
                    v_env.invoke(L"circle"_k, {v_V[V(0)], v_V[V(1)], (v_u * V(0.005)), v_sc[L"accent"_k], V(nullptr), V(0), v_e, V(false)});
                }
            }
            V v_ca = (v_tin({v_env, V(0.05), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            for(V v_j = v_K; V(v_j >= V(1)); (v_j--)){
                verifyBudget();
                V v_z = (v_j + v_ph);
                V v_q = v_at({v_z});
                V v_a = (((v_ca * root[L"clamp"_k]({((v_z - V(1)) / V(0.6))})) * root[L"clamp"_k]({(((v_K + V(1)) - v_z) / V(1.2))})) * (V(0.8) - (V(0.45) * (v_z / (v_K + V(1))))));
                if(V(v_a <= V(0.01))){
                    continue;
                }
                V v_sk = (v_side ? (((-v_p[L"vx"_k]) * V(14)) * (V(1) - v_q[L"k"_k])) : V(0));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_size * v_q[L"k"_k])}, {L"sy"_k, (v_side ? V(1) : V(0.8))}, {L"skew"_k, v_sk}, {L"x"_k, v_q[L"x"_k]}, {L"y"_k, v_q[L"y"_k]}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x0}, {L"y"_k, v_y0}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"fg"_k]}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_x0 - (v_m[L"w"_k] / V(2))), (v_y0 - (v_m[L"h"_k] / V(2))), (v_x0 + (v_m[L"w"_k] / V(2))), (v_y0 + (v_m[L"h"_k] / V(2)))});})(v_bb);
        })}
    })});
    bindFormula(v_sealGlyphs, [=](Arguments args186) mutable -> V {
        V v_text = args186[0];
        V v_g = flatten({v_strip({v_text})}).invoke(L"filter"_k, {formula([&](Arguments args187) mutable -> V {
            V v_c = args187[0];
            return ([&](V t)->V{return bool(t) ? V(!root[L"isSmallKana"_k]({v_c})) : t;})(V(!root[L"isPunct"_k]({v_c})));
        })});
        V v_kan = v_g.invoke(L"filter"_k, {formula([&](Arguments args188) mutable -> V {
            V v_c = args188[0];
            return root[L"isKanji"_k]({v_c});
        })});
        if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_g[L"length"_k] > V(4)) : t;})(V(v_kan[L"length"_k] == V(1)));})(V(v_kan[L"length"_k] >= V(2)))){
            return v_kan.invoke(L"slice"_k, {V(0), V(4)});
        }
        if(V(v_g[L"length"_k] <= V(4))){
            return (v_g[L"length"_k] ? v_g : flatten({v_strip({v_text})}).invoke(L"slice"_k, {V(0), V(1)}));
        }
        return v_g.invoke(L"slice"_k, {V(0), V(2)});
    });
    v_reg({L"hanko"_v, record({
        {L"name"_k, L"落款"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"emph"_k, V(1.3)},
        {L"enterBias"_k, record({{L"blur"_k, V(1.6)}, {L"wipe"_k, V(1.3)}, {L"type"_k, V(1.2)}})},
        {L"fits"_k, formula([=](Arguments args189) mutable -> V {
            V v_n = args189[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(10)) : t;})(V(v_n >= V(1)));
        })},
        {L"portrait"_k, V(1.2)},
        {L"plan"_k, formula([=](Arguments args190) mutable -> V {
            V v_rng = args190[0];
            V v_cut = args190[1];
            V v_st = args190[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v})})})}, {L"sealFont"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"vert"_k, (V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08))) ? V(true) : v_rng.invoke(L"chance"_k, {V(0.6)}))}, {L"seal"_k, v_rng.invoke(L"pick"_k, {list({L"haku"_v, L"shu"_v, L"haku"_v})})}, {L"rot"_k, v_rng.invoke(L"range"_k, {(-V(7)), V(7)})}});
        })},
        {L"render"_k, formula([=](Arguments args191) mutable -> V {
            V v_env = args191[0];
            V item192 = v_env;
            V v_W = item192[L"W"_k];
            V v_H = item192[L"H"_k];
            V v_sc = item192[L"sc"_k];
            V v_ctx = item192[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text = v_strip({v_env[L"cut"_k][L"text"_k]});
            V v_n = root[L"glyphCount"_k]({v_text});
            V v_out = v_tout({v_env});
            V v_size;
            V v_bbox;
            V v_sx;
            V v_sy;
            V v_S;
            V v_it;
            if(v_p[L"vert"_k]){
                V v_cols = (V(v_n > (v_port ? V(8) : V(6))) ? V(2) : V(1));
                V v_vt = (V(v_cols > V(1)) ? v_brk({v_text, V(std::ceil(((v_n / V(2))).number()))}) : v_text);
                V v_per = maximum(flatten({v_vt.invoke(L"split"_k, {L"\n"_v}).invoke(L"map"_k, {formula([&](Arguments args193) mutable -> V {
                    V v_l = args193[0];
                    return root[L"glyphCount"_k]({v_l});
                })})}).items());
                (v_size = minimum({((v_H * V(0.7)) / maximum({v_per, V(2.5)})), (v_u * V(0.2)), ((v_W * V(0.3)) / v_cols)}));
                (v_S = (v_size * (V(v_n <= V(2)) ? V(1.35) : V(1.5))));
                V v_lead = V(1.35);
                V v_bw = (v_size * (V(1) + ((v_cols - V(1)) * v_lead)));
                V v_colH = (v_per * v_size);
                V v_x = (((v_W / V(2)) + (v_S * V(0.45))) + ((((v_cols - V(1)) * v_size) * v_lead) / V(2)));
                V v_top = (((v_H / V(2)) - (v_colH / V(2))) - (v_S * V(0.25)));
                (v_it = record({{L"text"_k, v_vt}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_top}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, v_lead}, {L"color"_k, v_sc[L"fg"_k]}}));
                (v_bbox = v_box({(v_x - (v_bw / V(2))), v_top, (v_x + (v_bw / V(2))), (v_top + v_colH)}));
                V v_lastLen = root[L"glyphCount"_k]({v_vt.invoke(L"split"_k, {L"\n"_v}).invoke(L"pop"_k)});
                (v_sx = ((v_x - (v_bw / V(2))) - (v_S * V(0.72))));
                (v_sy = (maximum({(v_top + (v_lastLen * v_size)), (v_top + (v_S * V(0.5)))}) + (v_S * V(0.1))));
            }else{
                (v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * V(0.6)), (v_H * V(0.3))}), (v_u * V(0.17))}));
                (v_S = (v_size * V(1.7)));
                V v_m = v_meas({v_text, v_p[L"font"_k], v_size});
                V v_x = ((v_W / V(2)) - (v_S * V(0.5)));
                V v_y = (v_H / V(2));
                (v_it = record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}}));
                (v_bbox = v_box({(v_x - (v_m[L"w"_k] / V(2))), (v_y - (v_m[L"h"_k] / V(2))), (v_x + (v_m[L"w"_k] / V(2))), (v_y + (v_m[L"h"_k] / V(2)))}));
                (v_sx = ((v_x + (v_m[L"w"_k] / V(2))) + (v_S * V(0.75))));
                (v_sy = (v_y + (v_size * V(0.3))));
            }
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_t0 = ((v_env[L"cut"_k][L"inDur"_k] * V(0.7)) + V(0.08));
            V v_x = ((v_env[L"lt"_k] - v_t0) / V(0.2));
            if(([&](V t)->V{return bool(t) ? V(v_out > V(0)) : t;})(V(v_x > V(0)))){
                V v_sc2 = root[L"lerp"_k]({V(1.55), V(1), v_E[L"outBack"_k]({root[L"clamp"_k]({v_x}), V(1.4)})});
                V v_a = (root[L"clamp"_k]({(v_x * V(3))}) * v_out);
                V v_shake = (([&](V t)->V{return bool(t) ? V(v_x < V(1.8)) : t;})(V(v_x > V(1))) ? (((root[L"rs"_k]({v_env[L"step"_k], V(91)}) * v_S) * V(0.015)) * (V(1.8) - v_x)) : V(0));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_sx + v_shake), v_sy});
                v_ctx.invoke(L"rotate"_k, {(v_p[L"rot"_k] * root[L"DEG"_k])});
                v_ctx.invoke(L"scale"_k, {v_sc2, v_sc2});
                V v_pts = list({});
                V v_M = V(11);
                V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
                V v_jit = formula([=](Arguments args194) mutable -> V {
                    V v_i = args194[0];
                    V v_k = args194[1];
                    return ((root[L"rs"_k]({v_seed, v_i, v_k, V(3)}) * v_S) * V(0.014));
                });
                for(V v_i = V(0); V(v_i < v_M); (v_i++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({(((-v_S) / V(2)) + ((v_S * v_i) / v_M)), (((-v_S) / V(2)) + v_jit({v_i, V(1)}))})});
                }
                for(V v_i = V(0); V(v_i < v_M); (v_i++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({((v_S / V(2)) + v_jit({v_i, V(2)})), (((-v_S) / V(2)) + ((v_S * v_i) / v_M))})});
                }
                for(V v_i = V(0); V(v_i < v_M); (v_i++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({((v_S / V(2)) - ((v_S * v_i) / v_M)), ((v_S / V(2)) + v_jit({v_i, V(3)}))})});
                }
                for(V v_i = V(0); V(v_i < v_M); (v_i++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({(((-v_S) / V(2)) + v_jit({v_i, V(4)})), ((v_S / V(2)) - ((v_S * v_i) / v_M))})});
                }
                V v_G = v_sealGlyphs({v_text});
                V v_gn = v_G[L"length"_k];
                V v_cols = (V(v_gn >= V(3)) ? V(2) : V(1));
                V v_rows = V(std::ceil(((v_gn / v_cols)).number()));
                V v_inner = (v_S * (V(v_p[L"seal"_k] == L"haku"_v) ? V(0.8) : V(0.72)));
                V v_cw = (v_inner / v_cols);
                V v_chh = (v_inner / v_rows);
                V v_gs = (minimum({v_cw, v_chh}) * V(0.92));
                V v_gsx = root[L"clamp"_k]({(v_cw / v_chh), V(0.8), V(1.7)});
                V v_gcol = (V(v_p[L"seal"_k] == L"haku"_v) ? v_sc[L"bg"_k] : v_sc[L"accent"_k]);
                if(V(v_p[L"seal"_k] == L"haku"_v)){
                    v_env.invoke(L"poly"_k, {v_pts, v_sc[L"accent"_k], v_a, V(true)});
                }else{
                    v_env.invoke(L"line"_k, {v_closeLoop({v_pts}), v_sc[L"accent"_k], (v_S * V(0.07)), v_a, V(true)});
                }
                v_G.invoke(L"forEach"_k, {formula([&](Arguments args195) mutable -> V {
                    V v_ch = args195[0];
                    V v_i = args195[1];
                    V v_col = ((v_cols - V(1)) - V(std::floor(((v_i / v_rows)).number())));
                    V v_row = (v_i % v_rows);
                    V v_gx = (((-v_inner) / V(2)) + (v_cw * (v_col + V(0.5))));
                    V v_gy = (((-v_inner) / V(2)) + (v_chh * (v_row + V(0.5))));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_p[L"sealFont"_k]}, {L"size"_k, v_gs}, {L"sx"_k, (V((v_gs * v_gsx) > v_cw) ? (v_cw / v_gs) : v_gsx)}, {L"x"_k, v_gx}, {L"y"_k, v_gy}, {L"color"_k, v_gcol}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    return {};
                })});
                if(V(v_p[L"seal"_k] == L"haku"_v)){
                    for(V v_i = V(0); V(v_i < V(12)); (v_i++)){
                        verifyBudget();
                        v_env.invoke(L"circle"_k, {((root[L"rs"_k]({v_seed, v_i, V(5)}) * v_S) * V(0.46)), ((root[L"rs"_k]({v_seed, v_i, V(6)}) * v_S) * V(0.46)), (v_S * root[L"rr"_k]({V(0.004), V(0.012), v_seed, v_i, V(7)})), v_sc[L"bg"_k], V(nullptr), V(0), (v_a * V(0.9)), V(false)});
                    }
                }
                v_ctx.invoke(L"restore"_k);
            }
            return (v_bb ? v_bbox : V(nullptr));
        })}
    })});
    v_reg({L"genkou"_v, record({
        {L"name"_k, L"原稿用紙"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"enterBias"_k, record({{L"type"_k, V(2.2)}, {L"blur"_k, V(1.4)}, {L"assemble"_k, V(1.3)}})},
        {L"fits"_k, formula([=](Arguments args196) mutable -> V {
            V v_n = args196[0];
            return V(v_n <= V(22));
        })},
        {L"portrait"_k, V(1.2)},
        {L"plan"_k, formula([=](Arguments args197) mutable -> V {
            V v_rng = args197[0];
            V v_cut = args197[1];
            V v_st = args197[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v})})})}, {L"lineC"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"sub"_v})})}, {L"indent"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"pad"_k, v_rng.invoke(L"int"_k, {V(2), V(4)})}});
        })},
        {L"render"_k, formula([=](Arguments args198) mutable -> V {
            V v_env = args198[0];
            V item199 = v_env;
            V v_W = item199[L"W"_k];
            V v_H = item199[L"H"_k];
            V v_sc = item199[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_chars = flatten({v_strip({v_env[L"cut"_k][L"text"_k]})});
            V v_n = v_chars[L"length"_k];
            V v_ind = (v_p[L"indent"_k] ? V(1) : V(0));
            V v_maxR = (v_port ? V(14) : V(10));
            V v_used = V(std::ceil((((v_n + v_ind) / v_maxR)).number()));
            V v_R = maximum({V(7), (V(std::ceil((((v_n + v_ind) / v_used)).number())) + (([&](V t)->V{return bool(t) ? V((v_n + v_ind) < v_maxR) : t;})(V(v_used == V(1))) ? V(1) : V(0)))});
            V v_gapK = V(0.3);
            V v_cell = minimum({((v_H * V(0.78)) / v_R), ((v_W * V(0.9)) / ((v_used + V(2)) * (V(1) + v_gapK)))});
            V v_colW = (v_cell * (V(1) + v_gapK));
            V v_C = maximum({(v_used + V(2)), minimum({V(std::floor((((v_W * V(0.92)) / v_colW)).number())), (v_used + (v_p[L"pad"_k] * V(2)))})});
            V v_gw = ((v_C * v_colW) - (v_cell * v_gapK));
            V v_gh = (v_R * v_cell);
            V v_gx0 = ((v_W / V(2)) - (v_gw / V(2)));
            V v_gy0 = ((v_H / V(2)) - (v_gh / V(2)));
            V v_cStart = V(std::floor((((v_C - v_used) / V(2))).number()));
            V v_colX = formula([=](Arguments args200) mutable -> V {
                V v_c = args200[0];
                return (((v_gx0 + v_gw) - v_cell) - (v_c * v_colW));
            });
            V v_lc = (V(v_p[L"lineC"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"sub"_k]);
            V v_out = v_tout({v_env});
            V v_lw = maximum({V(1.5), (v_cell * V(0.02))});
            for(V v_c = V(0); V(v_c < v_C); (v_c++)){
                verifyBudget();
                V v_e = (v_tin({v_env, (v_c * V(0.035)), V(0.45), v_E[L"inOutCubic"_k]}) * v_out);
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_x = v_colX({v_c});
                V v_dist = (V(std::abs(((v_c - (v_cStart + ((v_used - V(1)) / V(2))))).number())) / maximum({V(1), (v_C / V(2))}));
                V v_a = (V(0.85) * (V(1) - (v_dist * V(0.6))));
                v_env.invoke(L"line"_k, {list({list({v_x, v_gy0}), list({v_x, (v_gy0 + (v_gh * v_e))})}), v_lc, v_lw, v_a, V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_x + v_cell), v_gy0}), list({(v_x + v_cell), (v_gy0 + (v_gh * v_e))})}), v_lc, v_lw, v_a, V(false)});
                for(V v_r = V(0); V(v_r <= v_R); (v_r++)){
                    verifyBudget();
                    V v_y = (v_gy0 + (v_r * v_cell));
                    if(V(v_y > ((v_gy0 + (v_gh * v_e)) + V(0.5)))){
                        break;
                    }
                    v_env.invoke(L"line"_k, {list({list({v_x, v_y}), list({(v_x + v_cell), v_y})}), v_lc, v_lw, (v_a * (([&](V t)->V{return bool(t) ? t : V(v_r == v_R);})(V(v_r == V(0))) ? V(1) : V(0.8))), V(false)});
                }
            }
            V v_fa = (v_tin({v_env, V(0.3), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            if(V(v_fa > V(0))){
                V v_fs = maximum({V(11), (v_cell * V(0.14))});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((((L"("_v + v_R) + L"×"_v) + v_C) + L")"_v)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_fs}, {L"align"_k, L"left"_v}, {L"x"_k, v_gx0}, {L"y"_k, ((v_gy0 + v_gh) + (v_fs * V(1.4)))}, {L"color"_k, v_lc}, {L"alpha"_k, (v_fa * V(0.8))}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_fs}, {L"align"_k, L"right"_v}, {L"x"_k, (v_gx0 + v_gw)}, {L"y"_k, ((v_gy0 + v_gh) + (v_fs * V(1.4)))}, {L"color"_k, v_lc}, {L"alpha"_k, (v_fa * V(0.8))}, {L"ghost"_k, V(false)}})});
            }
            V v_bb = V(nullptr);
            v_chars.invoke(L"forEach"_k, {formula([&](Arguments args201) mutable -> V {
                V v_ch = args201[0];
                V v_i = args201[1];
                V v_k = (v_i + v_ind);
                V v_c = (v_cStart + V(std::floor(((v_k / v_R)).number())));
                V v_r = (v_k % v_R);
                V v_x = (v_colX({v_c}) + (v_cell / V(2)));
                V v_y = (v_gy0 + ((v_r + V(0.5)) * v_cell));
                V v_rot = V(0);
                if(root[L"isSmallKana"_k]({v_ch})){
                    (v_x += (v_cell * V(0.1)));
                    (v_y -= (v_cell * V(0.1)));
                }
                if(L"、。，．"_v.invoke(L"includes"_k, {v_ch})){
                    (v_x += (v_cell * V(0.28)));
                    (v_y -= (v_cell * V(0.28)));
                }
                if(([&](V t)->V{return bool(t) ? t : root[L"isLatin"_k]({v_ch});})(root[L"VERT_ROTATE"_k].invoke(L"includes"_k, {v_ch}))){
                    (v_rot = V(90));
                }
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_cell * V(0.8))}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}})})}));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_colX({((v_cStart + v_used) - V(1))}), v_gy0, (v_colX({v_cStart}) + v_cell), (v_gy0 + v_gh)});})(v_bb);
        })}
    })});
    bindFormula(v_clipHalf, [=](Arguments args202) mutable -> V {
        V v_poly = args202[0];
        V v_nx = args202[1];
        V v_ny = args202[2];
        V v_c = args202[3];
        V v_out = list({});
        for(V v_i = V(0); V(v_i < v_poly[L"length"_k]); (v_i++)){
            verifyBudget();
            V v_a = v_poly[v_i];
            V v_b = v_poly[((v_i + V(1)) % v_poly[L"length"_k])];
            V v_da = (((v_nx * v_a[V(0)]) + (v_ny * v_a[V(1)])) - v_c);
            V v_db = (((v_nx * v_b[V(0)]) + (v_ny * v_b[V(1)])) - v_c);
            if(V(v_da <= V(0))){
                v_out.invoke(L"push"_k, {v_a});
            }
            if(V(V(v_da <= V(0)) != V(v_db <= V(0)))){
                V v_t = (v_da / (v_da - v_db));
                v_out.invoke(L"push"_k, {list({(v_a[V(0)] + ((v_b[V(0)] - v_a[V(0)]) * v_t)), (v_a[V(1)] + ((v_b[V(1)] - v_a[V(1)]) * v_t))})});
            }
        }
        return v_out;
    });
    V v_pathOf = formula([=](Arguments args203) mutable -> V {
        V v_ctx = args203[0];
        V v_poly = args203[1];
        v_ctx.invoke(L"beginPath"_k);
        v_poly.invoke(L"forEach"_k, {formula([&](Arguments args204) mutable -> V {
            V v_q = args204[0];
            V v_i = args204[1];
            return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_q[V(0)], v_q[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_q[V(0)], v_q[V(1)]}));
        })});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    v_reg({L"panels"_v, record({
        {L"name"_k, L"コマ割り"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"emph"_k, V(1.4)},
        {L"enterBias"_k, record({{L"pop"_k, V(1.4)}, {L"zoom"_k, V(1.3)}, {L"slice"_k, V(1.2)}})},
        {L"fits"_k, formula([=](Arguments args205) mutable -> V {
            V v_n = args205[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"busy"_k, V(true)},
        {L"treat"_k, L"safe"_v},
        {L"plan"_k, formula([=](Arguments args206) mutable -> V {
            V v_rng = args206[0];
            V v_cut = args206[1];
            V v_st = args206[2];
            V v_k = (V(v_cut[L"n"_k] >= V(6)) ? V(3) : V(2));
            return record({{L"chunks"_k, v_splitK({v_cut[L"text"_k], v_k, V(2)})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(2)})}, {L"fx"_k, v_rng.invoke(L"pick"_k, {list({L"focus"_v, L"tone"_v, L"focus"_v, L"none"_v})})}, {L"slant"_k, v_rng.invoke(L"range"_k, {V(5), V(11)})}, {L"widths"_k, list({v_rng.invoke(L"range"_k, {V(0.8), V(1.25)}), v_rng.invoke(L"range"_k, {V(0.8), V(1.25)}), v_rng.invoke(L"range"_k, {V(0.8), V(1.25)})})}});
        })},
        {L"render"_k, formula([=](Arguments args207) mutable -> V {
            V v_env = args207[0];
            V item208 = v_env;
            V v_W = item208[L"W"_k];
            V v_H = item208[L"H"_k];
            V v_sc = item208[L"sc"_k];
            V v_ctx = item208[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_ltr = ([&](V t)->V{return bool(t) ? root[L"isLatinText"_k]({v_env[L"cut"_k][L"text"_k]}) : t;})(([&](V t)->V{return bool(t) ? root[L"isLatinText"_k] : t;})(V(!v_port)));
            V v_ch = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : v_splitK({v_env[L"cut"_k][L"text"_k], V(2), V(2)}));
            V v_k = v_ch[L"length"_k];
            V v_m = (v_u * V(0.05));
            V v_g = (v_u * V(0.028));
            V v_lw = maximum({V(3), (v_u * V(0.0065))});
            V v_out = v_tout({v_env});
            V v_L = (v_port ? (v_H - (V(2) * v_m)) : (v_W - (V(2) * v_m)));
            V v_cross = (v_port ? (v_W - (V(2) * v_m)) : (v_H - (V(2) * v_m)));
            V v_ws = v_ch.invoke(L"map"_k, {formula([&](Arguments args209) mutable -> V {
                V v_c = args209[0];
                V v_i = args209[1];
                return (V(std::sqrt(((root[L"glyphCount"_k]({v_c}) + V(2))).number())) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_p[L"widths"_k][(v_i % V(3))]));
            })});
            V v_tot = v_ws.invoke(L"reduce"_k, {formula([&](Arguments args210) mutable -> V {
                V v_a = args210[0];
                V v_b = args210[1];
                return (v_a + v_b);
            }), V(0)});
            V v_sl = minimum({((V(std::tan(((v_p[L"slant"_k] * root[L"DEG"_k])).number())) * v_cross) / V(2)), ((v_L / v_k) * V(0.18))});
            V v_bounds = list({V(0)});
            V v_acc = V(0);
            v_ws.invoke(L"forEach"_k, {formula([&](Arguments args211) mutable -> V {
                V v_w = args211[0];
                (v_acc += v_w);
                v_bounds.invoke(L"push"_k, {((v_acc / v_tot) * v_L)});
                return {};
            })});
            V v_polys = list({});
            for(V v_i = V(0); V(v_i < v_k); (v_i++)){
                verifyBudget();
                V v_a = v_bounds[v_i];
                V v_b = v_bounds[(v_i + V(1))];
                V v_sa = (V(v_i == V(0)) ? V(0) : (v_sl * ((v_i % V(2)) ? V(1) : (-V(1)))));
                V v_sb = (V(v_i == (v_k - V(1))) ? V(0) : (v_sl * (((v_i + V(1)) % V(2)) ? V(1) : (-V(1)))));
                V v_a0 = (v_a + (V(v_i == V(0)) ? V(0) : (v_g / V(2))));
                V v_b0 = (v_b - (V(v_i == (v_k - V(1))) ? V(0) : (v_g / V(2))));
                V v_q = list({list({(v_a0 + v_sa), V(0)}), list({(v_b0 + v_sb), V(0)}), list({(v_b0 - v_sb), v_cross}), list({(v_a0 - v_sa), v_cross})});
                V v_poly = v_q.invoke(L"map"_k, {formula([&](Arguments args212) mutable -> V {
                    V item213 = args212[0];
                    V v_t = item213[0u];
                    V v_c = item213[1u];
                    return (v_port ? list({(v_m + v_c), (v_m + v_t)}) : (v_ltr ? list({(v_m + v_t), (v_m + v_c)}) : list({((v_W - v_m) - v_t), (v_m + v_c)})));
                })});
                (v_poly.at(L"along"_k) = minimum({((v_b0 + v_sb) - (v_a0 + v_sa)), ((v_b0 - v_sb) - (v_a0 - v_sa))}));
                v_polys.invoke(L"push"_k, {v_poly});
            }
            V v_stag = maximum({V(0.01), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])});
            V v_bb = V(nullptr);
            v_polys.invoke(L"forEach"_k, {formula([&](Arguments args214) mutable -> V {
                V v_poly = args214[0];
                V v_i = args214[1];
                V v_d = (V(0.06) + (v_i * V(0.16)));
                V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_d) / V(0.3))})});
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_rev = v_poly;
                if(V(v_e < V(1))){
                    V v_xs = v_poly.invoke(L"map"_k, {formula([&](Arguments args215) mutable -> V {
                        V v_q = args215[0];
                        return (v_port ? v_q[V(1)] : (v_ltr ? v_q[V(0)] : (-v_q[V(0)])));
                    })});
                    V v_lo = minimum(flatten({v_xs}).items());
                    V v_hi = maximum(flatten({v_xs}).items());
                    (v_rev = v_clipHalf({v_poly, (v_port ? V(0) : (v_ltr ? V(1) : (-V(1)))), (v_port ? V(1) : V(0)), (v_lo + ((v_hi - v_lo) * v_e))}));
                }
                if(V(v_rev[L"length"_k] < V(3))){
                    return V{};
                }
                V v_accent = V(v_i == (v_p[L"acc"_k] % v_k));
                V v_cx = (v_poly.invoke(L"reduce"_k, {formula([&](Arguments args216) mutable -> V {
                    V v_a = args216[0];
                    V v_q = args216[1];
                    return (v_a + v_q[V(0)]);
                }), V(0)}) / V(4));
                V v_cy = (v_poly.invoke(L"reduce"_k, {formula([&](Arguments args217) mutable -> V {
                    V v_a = args217[0];
                    V v_q = args217[1];
                    return (v_a + v_q[V(1)]);
                }), V(0)}) / V(4));
                V v_pw = (v_port ? v_cross : v_poly[L"along"_k]);
                V v_ph = (v_port ? v_poly[L"along"_k] : v_cross);
                V v_iw = (v_pw * V(0.8));
                V v_ih = (v_ph * V(0.8));
                V v_vert = ([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_ch[v_i]})) : t;})(V(v_ih > (v_iw * V(1.25))));
                V v_c0 = (v_vert ? v_strip({v_ch[v_i]}) : v_ch[v_i]);
                V v_cn = root[L"glyphCount"_k]({v_c0});
                V v_txt = v_c0;
                V v_size = root[L"fitSize"_k]({v_c0, v_p[L"font"_k], maximum({V(10), v_iw}), maximum({V(10), v_ih}), record({{L"vertical"_k, v_vert}, {L"lead"_k, V(1.15)}})});
                if(V(v_cn >= V(4))){
                    V v_t2 = v_brk({v_c0, V(std::ceil(((v_cn / V(2))).number()))});
                    V v_s2 = root[L"fitSize"_k]({v_t2, v_p[L"font"_k], maximum({V(10), v_iw}), maximum({V(10), v_ih}), record({{L"vertical"_k, v_vert}, {L"lead"_k, V(1.15)}})});
                    if(V(v_s2 > (v_size * V(1.15)))){
                        (v_txt = v_t2);
                        (v_size = v_s2);
                    }
                }
                (v_size = minimum({v_size, (v_u * V(0.24))}));
                if(v_accent){
                    v_env.invoke(L"poly"_k, {v_rev, v_sc[L"ink"_k], v_out, V(false)});
                }
                if(([&](V t)->V{return bool(t) ? V(v_out > V(0)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                    v_ctx.invoke(L"save"_k);
                    v_pathOf({v_ctx, v_rev});
                    v_ctx.invoke(L"clip"_k);
                    if(([&](V t)->V{return bool(t) ? V(v_p[L"fx"_k] == L"focus"_v) : t;})(v_accent)){
                        V v_R0 = V(std::hypot((v_pw).number(), (v_ph).number()));
                        V v_rin = ((v_size * (v_vert ? V(0.9) : V(0.75))) + maximum({V(0), ((v_vert ? (root[L"glyphCount"_k]({v_txt}) * v_size) : v_meas({v_txt, v_p[L"font"_k], v_size})[L"w"_k]) * V(0.35))}));
                        for(V v_j = V(0); V(v_j < V(48)); (v_j++)){
                            verifyBudget();
                            V v_ang = (((v_j / V(48)) + (root[L"r"_k]({v_env[L"cut"_k][L"seed"_k], v_j, V(61)}) * V(0.01))) * root[L"TAU"_k]);
                            V v_r1 = (v_rin * (V(1) + (root[L"r"_k]({v_env[L"cut"_k][L"seed"_k], v_j, V(62)}) * V(0.5))));
                            v_env.invoke(L"line"_k, {list({list({(v_cx + (V(std::cos((v_ang).number())) * v_R0)), (v_cy + (V(std::sin((v_ang).number())) * v_R0))}), list({(v_cx + (V(std::cos((v_ang).number())) * v_r1)), (v_cy + (V(std::sin((v_ang).number())) * v_r1))})}), v_onCol({v_sc, v_sc[L"ink"_k]}), (V(1) + (root[L"r"_k]({v_env[L"cut"_k][L"seed"_k], v_j, V(63)}) * V(2.5))), (V(0.22) * v_out), V(false)});
                        }
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_i == ((v_p[L"acc"_k] + V(1)) % v_k)) : t;})(([&](V t)->V{return bool(t) ? V(v_p[L"fx"_k] == L"tone"_v) : t;})(V(!v_accent)))){
                        (v_ctx.at(L"globalAlpha"_k) = (V(0.3) * v_out));
                        (v_ctx.at(L"fillStyle"_k) = root[L"textPattern"_k]({v_ctx, L"dots"_v, v_sc[L"sub"_k], V(nullptr), (v_u * V(0.12)), ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k])}));
                        v_pathOf({v_ctx, v_rev});
                        v_ctx.invoke(L"fill"_k);
                        (v_ctx.at(L"globalAlpha"_k) = V(1));
                    }
                    v_ctx.invoke(L"restore"_k);
                }
                v_env.invoke(L"line"_k, {v_closeLoop({v_rev}), v_sc[L"fg"_k], v_lw, v_out, V(false)});
                v_ctx.invoke(L"save"_k);
                v_pathOf({v_ctx, v_rev});
                v_ctx.invoke(L"clip"_k);
                V v_it = (v_vert ? record({{L"text"_k, v_txt}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"vertical"_k, V(true)}, {L"color"_k, (v_accent ? v_onCol({v_sc, v_sc[L"ink"_k]}) : v_sc[L"fg"_k])}, {L"mi"_k, ((v_d + V(0.08)) / v_stag)}}) : record({{L"text"_k, v_txt}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"lead"_k, V(1.15)}, {L"color"_k, (v_accent ? v_onCol({v_sc, v_sc[L"ink"_k]}) : v_sc[L"fg"_k])}, {L"mi"_k, ((v_d + V(0.08)) / v_stag)}}));
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_m, v_m, (v_W - v_m), (v_H - v_m)});})(v_bb);
        })}
    })});
    v_reg({L"filmstrip"_v, record({
        {L"name"_k, L"フィルム"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args218) mutable -> V {
            V v_n = args218[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(1)));
        })},
        {L"busy"_k, V(true)},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args219) mutable -> V {
            V v_rng = args219[0];
            V v_cut = args219[1];
            V v_st = args219[2];
            return record({{L"chunks"_k, v_splitK({v_cut[L"text"_k], minimum({V(3), v_cut[L"n"_k]}), (V(v_cut[L"n"_k] <= V(4)) ? V(3) : V(2))})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"tone"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"fg"_v})})}, {L"codes"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"tilt"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), (-V(3)), V(3)})})}});
        })},
        {L"render"_k, formula([=](Arguments args220) mutable -> V {
            V v_env = args220[0];
            V item221 = v_env;
            V v_W = item221[L"W"_k];
            V v_H = item221[L"H"_k];
            V v_sc = item221[L"sc"_k];
            V v_ctx = item221[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_ch = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k].invoke(L"slice"_k, {V(0), V(3)}) : list({v_env[L"cut"_k][L"text"_k]}));
            V v_slots = (V(v_ch[L"length"_k] == V(3)) ? v_ch : (V(v_ch[L"length"_k] == V(2)) ? list({v_ch[V(0)], v_ch[V(1)], V(nullptr)}) : list({V(nullptr), v_ch[V(0)], V(nullptr)})));
            V v_v = v_port;
            V v_A = (v_v ? v_H : v_W);
            V v_Bd = (v_v ? v_W : v_H);
            V v_fw0 = minimum({((v_A * V(0.88)) / V(3.2)), ((v_Bd * V(0.62)) * V(1.3))});
            V v_fh = (v_fw0 / V(1.3));
            V v_band = (v_fh / V(0.72));
            V v_gap = (v_fw0 * V(0.08));
            V v_pitch = (v_fw0 + v_gap);
            V v_stripC = (V(v_p[L"tone"_k] == L"fg"_v) ? v_sc[L"fg"_k] : v_sc[L"ink"_k]);
            V v_tcol = (V(v_onCol({v_sc, v_sc[L"bg"_k]}) == v_sc[L"bg"_k]) ? v_sc[L"fg"_k] : v_onCol({v_sc, v_sc[L"bg"_k]}));
            V v_eIn = v_tin({v_env, V(0), V(0.6), v_E[L"outExpo"_k]});
            V v_eOut = v_E[L"inExpo"_k]({v_env[L"pOut"_k]});
            V v_off = ((((((V(1) - v_eIn) * v_A) * V(0.9)) * v_p[L"dir"_k]) - (((v_eOut * v_A) * V(1.4)) * v_p[L"dir"_k])) + ((((v_env[L"ltb"_k] - (v_env[L"cut"_k][L"dur"_k] / V(2))) * v_u) * V(0.03)) * v_p[L"dir"_k]));
            V v_fa = (V(1) - root[L"smooth"_k]({V(0.55), V(1), v_env[L"pOut"_k]}));
            V v_P2 = formula([=](Arguments args222) mutable -> V {
                V v_a = args222[0];
                V v_b = args222[1];
                return (v_v ? list({((v_W / V(2)) + v_b), v_a}) : list({v_a, ((v_H / V(2)) + v_b)}));
            });
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {(v_p[L"tilt"_k] * root[L"DEG"_k])});
            v_ctx.invoke(L"translate"_k, {((-v_W) / V(2)), ((-v_H) / V(2))});
            V v_bandLen = (v_A * V(1.6));
            V v_c0 = ((v_A / V(2)) + v_off);
            if(v_v){
                v_env.invoke(L"rect"_k, {((v_W / V(2)) - (v_band / V(2))), (v_c0 - (v_bandLen / V(2))), v_band, v_bandLen, v_stripC, v_fa, V(false)});
            }else{
                v_env.invoke(L"rect"_k, {(v_c0 - (v_bandLen / V(2))), ((v_H / V(2)) - (v_band / V(2))), v_bandLen, v_band, v_stripC, v_fa, V(false)});
            }
            V v_hp = (v_band * V(0.11));
            V v_hw = (v_hp * V(0.55));
            V v_hh = (v_hp * V(0.72));
            V v_hm = ((v_band - v_fh) / V(4));
            V v_nH = minimum({V(120), V(std::ceil(((v_bandLen / v_hp)).number()))});
            for(V v_i = V(0); V(v_i < v_nH); (v_i++)){
                verifyBudget();
                V v_a = ((v_c0 - (v_bandLen / V(2))) + ((v_i + V(0.5)) * v_hp));
                if(([&](V t)->V{return bool(t) ? t : V(v_a > (v_A + v_hp));})(V(v_a < (-v_hp)))){
                    continue;
                }
                list({(-V(1)), V(1)}).invoke(L"forEach"_k, {formula([&](Arguments args223) mutable -> V {
                    V v_sd = args223[0];
                    V v_q = v_P2({v_a, (v_sd * ((v_band / V(2)) - v_hm))});
                    if(v_v){
                        v_env.invoke(L"rrect"_k, {(v_q[V(0)] - (v_hh / V(2))), (v_q[V(1)] - (v_hw / V(2))), v_hh, v_hw, (v_hw * V(0.25)), v_sc[L"bg"_k], v_fa, V(false)});
                    }else{
                        v_env.invoke(L"rrect"_k, {(v_q[V(0)] - (v_hw / V(2))), (v_q[V(1)] - (v_hh / V(2))), v_hw, v_hh, (v_hw * V(0.25)), v_sc[L"bg"_k], v_fa, V(false)});
                    }
                    return {};
                })});
            }
            if(v_p[L"codes"_k]){
                V v_cs = maximum({V(10), (v_hm * V(0.9))});
                V v_ca = (root[L"clamp"_k]({((v_eIn * V(2)) - V(1))}) * v_fa);
                for(V v_i = (-V(2)); V(v_i <= V(2)); (v_i++)){
                    verifyBudget();
                    V v_a = ((v_c0 + (v_i * v_pitch)) - (v_pitch / V(2)));
                    V v_q = v_P2({v_a, (((v_band / V(2)) - (v_hm * V(2.2))) * (v_v ? V(1) : (-V(1))))});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, ((L"▸"_v + ((V(12) + v_i) + (v_env[L"cut"_k][L"index"_k] | V(0)))) + ((v_i % V(2)) ? L"A"_v : L""_v))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_cs}, {L"x"_k, v_q[V(0)]}, {L"y"_k, v_q[V(1)]}, {L"rot"_k, (v_v ? V(90) : V(0))}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, (v_ca * V(0.9))}, {L"ghost"_k, V(false)}})});
                }
            }
            V v_stag = maximum({V(0.01), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])});
            V v_fwX0 = (v_v ? v_fh : v_fw0);
            V v_fhY0 = (v_v ? v_fw0 : v_fh);
            V v_fsz = minimum(flatten({list({(v_u * V(0.2))}), v_slots.invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}).invoke(L"map"_k, {formula([&](Arguments args224) mutable -> V {
                V v_t = args224[0];
                return root[L"fitSize"_k]({v_brk({v_t, (v_v ? V(6) : V(4))}), v_p[L"font"_k], (v_fwX0 * V(0.8)), (v_fhY0 * V(0.7)), record({{L"lead"_k, V(1.1)}})});
            })})}).items());
            V v_bb = V(nullptr);
            v_slots.invoke(L"forEach"_k, {formula([&](Arguments args225) mutable -> V {
                V v_t = args225[0];
                V v_i = args225[1];
                V v_a = (v_c0 + ((v_i - V(1)) * v_pitch));
                V v_q = v_P2({v_a, V(0)});
                V v_fx0 = (v_v ? (v_q[V(0)] - (v_fh / V(2))) : (v_q[V(0)] - (v_fw0 / V(2))));
                V v_fy0 = (v_v ? (v_q[V(1)] - (v_fw0 / V(2))) : (v_q[V(1)] - (v_fh / V(2))));
                V v_fwX = (v_v ? v_fh : v_fw0);
                V v_fhY = (v_v ? v_fw0 : v_fh);
                v_env.invoke(L"rrect"_k, {v_fx0, v_fy0, v_fwX, v_fhY, (v_fh * V(0.04)), v_sc[L"bg"_k], v_fa, V(false)});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_fx0, v_fy0, v_fwX, v_fhY});
                v_ctx.invoke(L"clip"_k);
                if(v_t){
                    V v_tt = v_brk({v_t, (v_v ? V(6) : V(4))});
                    V v_size = v_fsz;
                    (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_tt}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_q[V(0)]}, {L"y"_k, v_q[V(1)]}, {L"lead"_k, V(1.1)}, {L"color"_k, v_tcol}, {L"mi"_k, ((V(0.15) * v_i) / v_stag)}})})}));
                }else{
                    V v_r = (minimum({v_fwX, v_fhY}) * V(0.3));
                    V v_la = (root[L"clamp"_k]({((v_eIn * V(2)) - V(1))}) * v_fa);
                    v_env.invoke(L"circle"_k, {v_q[V(0)], v_q[V(1)], v_r, V(nullptr), v_sc[L"sub"_k], V(1.5), (V(0.5) * v_la), V(false)});
                    v_env.invoke(L"line"_k, {list({list({(v_q[V(0)] - (v_r * V(1.4))), v_q[V(1)]}), list({(v_q[V(0)] + (v_r * V(1.4))), v_q[V(1)]})}), v_sc[L"sub"_k], V(1.2), (V(0.4) * v_la), V(false)});
                    v_env.invoke(L"line"_k, {list({list({v_q[V(0)], (v_q[V(1)] - (v_r * V(1.4)))}), list({v_q[V(0)], (v_q[V(1)] + (v_r * V(1.4)))})}), v_sc[L"sub"_k], V(1.2), (V(0.4) * v_la), V(false)});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, string((V(v_i == V(0)) ? V(3) : V(1)))}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_r * V(1.1))}, {L"x"_k, v_q[V(0)]}, {L"y"_k, v_q[V(1)]}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (V(0.6) * v_la)}, {L"ghost"_k, V(false)}})});
                }
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            v_ctx.invoke(L"restore"_k);
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_W / V(2)) - ((v_v ? v_fh : (v_fw0 * V(1.6))) / V(2))), ((v_H / V(2)) - ((v_v ? (v_fw0 * V(1.6)) : v_fh) / V(2))), ((v_W / V(2)) + ((v_v ? v_fh : (v_fw0 * V(1.6))) / V(2))), ((v_H / V(2)) + ((v_v ? (v_fw0 * V(1.6)) : v_fh) / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"quote"_v, record({
        {L"name"_k, L"引用"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"emph"_k, V(1.2)},
        {L"enterBias"_k, record({{L"blur"_k, V(1.4)}, {L"type"_k, V(1.3)}, {L"wipe"_k, V(1.2)}})},
        {L"fits"_k, formula([=](Arguments args226) mutable -> V {
            V v_n = args226[0];
            return V(v_n <= V(20));
        })},
        {L"plan"_k, formula([=](Arguments args227) mutable -> V {
            V v_rng = args227[0];
            V v_cut = args227[1];
            V v_st = args227[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"markFont"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v})})})}, {L"marks"_k, (regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_cut[L"text"_k]}) ? L"latin"_v : v_rng.invoke(L"pick"_k, {list({L"kagi"_v, L"double"_v, L"kagi"_v})}))}, {L"markC"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"sub"_v})})}, {L"attrib"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args228) mutable -> V {
            V v_env = args228[0];
            V item229 = v_env;
            V v_W = item229[L"W"_k];
            V v_H = item229[L"H"_k];
            V v_sc = item229[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k), (v_port ? V(6) : V(11))});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.25)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * (v_port ? V(0.58) : V(0.62))), (v_H * V(0.4)), v_o}), (v_u * V(0.16))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_cy = ((v_H / V(2)) - (v_p[L"attrib"_k] ? (v_size * V(0.25)) : V(0)));
            V v_bx0 = ((v_W / V(2)) - (v_m[L"w"_k] / V(2)));
            V v_bx1 = ((v_W / V(2)) + (v_m[L"w"_k] / V(2)));
            V v_by0 = (v_cy - (v_m[L"h"_k] / V(2)));
            V v_by1 = (v_cy + (v_m[L"h"_k] / V(2)));
            V v_out = v_tout({v_env});
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.02)) / V(0.5))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_mc = (V(v_p[L"markC"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"sub"_k]);
            V v_latin = V(v_p[L"marks"_k] == L"latin"_v);
            V item230 = (v_latin ? list({L"“"_v, L"”"_v}) : (V(v_p[L"marks"_k] == L"double"_v) ? list({L"『"_v, L"』"_v}) : list({L"「"_v, L"」"_v})));
            V v_o1 = item230[0u];
            V v_c1 = item230[1u];
            V v_ia = v_inkBox({v_p[L"markFont"_k], v_o1});
            V v_ib = v_inkBox({v_p[L"markFont"_k], v_c1});
            V v_gap = (v_size * V(0.2));
            V v_inkW = maximum({V(0.05), (v_ia[L"r"_k] - v_ia[L"l"_k]), (v_ib[L"r"_k] - v_ib[L"l"_k])});
            V v_ms = minimum({maximum({(v_size * (v_latin ? V(3.2) : V(4))), (v_m[L"h"_k] * V(1.8))}), (v_u * V(0.5)), ((((v_W * V(0.94)) - v_m[L"w"_k]) - (v_gap * V(2))) / (V(2) * v_inkW))});
            V v_far = ((v_u * V(0.35)) * (V(1) - v_e));
            if(V(v_e > V(0.001))){
                V v_al = root[L"clamp"_k]({(v_e * V(1.5))});
                V v_ax = (((v_bx0 - v_gap) - (v_ia[L"r"_k] * v_ms)) - v_far);
                V v_ay = (((v_by0 - (v_size * V(0.1))) - (v_ia[L"t"_k] * v_ms)) - (v_far * V(0.6)));
                V v_bxx = (((v_bx1 + v_gap) - (v_ib[L"l"_k] * v_ms)) + v_far);
                V v_byy = ((v_latin ? ((v_by1 - (v_size * V(0.95))) - (v_ib[L"t"_k] * v_ms)) : ((v_by1 + (v_size * V(0.1))) - (v_ib[L"b"_k] * v_ms))) + (v_far * V(0.6)));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_o1}, {L"font"_k, v_p[L"markFont"_k]}, {L"size"_k, v_ms}, {L"x"_k, v_ax}, {L"y"_k, v_ay}, {L"color"_k, v_mc}, {L"alpha"_k, v_al}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_c1}, {L"font"_k, v_p[L"markFont"_k]}, {L"size"_k, v_ms}, {L"x"_k, v_bxx}, {L"y"_k, v_byy}, {L"color"_k, v_mc}, {L"alpha"_k, v_al}, {L"ghost"_k, V(false)}})});
            }
            if(v_p[L"attrib"_k]){
                V v_a = (v_tin({v_env, V(0.35), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                V v_ls = v_smallSize({v_env});
                V v_at = (L"— "_v + ([&](V t)->V{return bool(t) ? t : (L"No."_v + v_lineNo({v_env}));})(v_romajiOf({v_env})));
                V v_aw = minimum({(v_W * V(0.4)), v_meas({v_at, v_bodyF({v_env}), v_ls, record({{L"track"_k, V(0.12)}})})[L"w"_k]});
                v_env.invoke(L"line"_k, {list({list({(((v_W / V(2)) - (v_aw / V(2))) - (v_ls * V(2))), (v_by1 + (v_size * V(0.95)))}), list({(((v_W / V(2)) - (v_aw / V(2))) - (v_ls * V(0.8))), (v_by1 + (v_size * V(0.95)))})}), v_mc, V(1.5), v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_at.invoke(L"slice"_k, {V(2)})}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.12)}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_by1 + (v_size * V(0.95)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_cy}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.25)}, {L"color"_k, v_sc[L"fg"_k]}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_bx0, v_by0, v_bx1, v_by1});})(v_bb);
        })}
    })});
    bindFormula(v_arrowHead, [=](Arguments args231) mutable -> V {
        V v_env = args231[0];
        V v_x = args231[1];
        V v_y = args231[2];
        V v_ang = args231[3];
        V v_s = args231[4];
        V v_col = args231[5];
        V v_a = args231[6];
        V v_c = V(std::cos((v_ang).number()));
        V v_sn = V(std::sin((v_ang).number()));
        v_env.invoke(L"poly"_k, {list({list({v_x, v_y}), list({((v_x - (v_c * v_s)) + ((v_sn * v_s) * V(0.35))), ((v_y - (v_sn * v_s)) - ((v_c * v_s) * V(0.35)))}), list({((v_x - (v_c * v_s)) - ((v_sn * v_s) * V(0.35))), ((v_y - (v_sn * v_s)) + ((v_c * v_s) * V(0.35)))})}), v_col, v_a, V(false)});
        return {};
    });
    v_reg({L"ruler"_v, record({
        {L"name"_k, L"寸法線"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args232) mutable -> V {
            V v_n = args232[0];
            return V(v_n <= V(16));
        })},
        {L"plan"_k, formula([=](Arguments args233) mutable -> V {
            V v_rng = args233[0];
            V v_cut = args233[1];
            V v_st = args233[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"body"_v})})})}, {L"dims"_k, v_rng.invoke(L"pick"_k, {list({L"topRight"_v, L"bottomLeft"_v})})}, {L"ticks"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"guides"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"unit"_k, v_rng.invoke(L"pick"_k, {list({L"px"_v, L"pt"_v, L"px"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args234) mutable -> V {
            V v_env = args234[0];
            V item235 = v_env;
            V v_W = item235[L"W"_k];
            V v_H = item235[L"H"_k];
            V v_sc = item235[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text = v_brk({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k), (v_port ? V(6) : V(12))});
            V v_o = record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_W * V(0.66)), (v_H * V(0.34)), v_o}), (v_u * V(0.19))});
            V v_m = v_meas({v_text, v_p[L"font"_k], v_size, v_o});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_x0 = (v_cx - (v_m[L"w"_k] / V(2)));
            V v_x1 = (v_cx + (v_m[L"w"_k] / V(2)));
            V v_y0 = (v_cy - (v_m[L"h"_k] / V(2)));
            V v_y1 = (v_cy + (v_m[L"h"_k] / V(2)));
            V v_out = v_tout({v_env});
            V v_e = (v_tin({v_env, V(0.08), V(0.75), v_E[L"inOutCubic"_k]}) * v_out);
            V v_lw = maximum({V(1.2), (v_u * V(0.0016))});
            V v_ls = (v_smallSize({v_env}) * V(0.9));
            V v_ah = (v_ls * V(0.7));
            V v_top = V(v_p[L"dims"_k] == L"topRight"_v);
            if(V(v_e > V(0))){
                if(v_p[L"guides"_k]){
                    V v_gx = ((v_W * V(0.47)) * v_e);
                    V v_gy = ((v_H * V(0.47)) * v_e);
                    v_dash({v_env, v_x0, (v_cy - v_gy), v_x0, (v_cy + v_gy), V(8), V(8), v_sc[L"sub"_k], V(1), V(0.35)});
                    v_dash({v_env, v_x1, (v_cy - v_gy), v_x1, (v_cy + v_gy), V(8), V(8), v_sc[L"sub"_k], V(1), V(0.35)});
                    v_dash({v_env, (v_cx - v_gx), v_y0, (v_cx + v_gx), v_y0, V(8), V(8), v_sc[L"sub"_k], V(1), V(0.35)});
                    v_dash({v_env, (v_cx - v_gx), v_y1, (v_cx + v_gx), v_y1, V(8), V(8), v_sc[L"sub"_k], V(1), V(0.35)});
                }
                V v_dy = (v_top ? (v_y0 - (v_size * V(0.55))) : (v_y1 + (v_size * V(0.55))));
                V v_ext = (v_top ? (-V(1)) : V(1));
                V v_hx = ((v_m[L"w"_k] / V(2)) * v_e);
                v_env.invoke(L"line"_k, {list({list({v_x0, (v_top ? (v_y0 - (v_size * V(0.08))) : (v_y1 + (v_size * V(0.08))))}), list({v_x0, (v_dy + ((v_ext * v_ls) * V(0.6)))})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x1, (v_top ? (v_y0 - (v_size * V(0.08))) : (v_y1 + (v_size * V(0.08))))}), list({v_x1, (v_dy + ((v_ext * v_ls) * V(0.6)))})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_cx - v_hx), v_dy}), list({(v_cx + v_hx), v_dy})}), v_sc[L"sub"_k], v_lw, V(1), V(false)});
                v_arrowHead({v_env, (v_cx - v_hx), v_dy, V(3.141592653589793), v_ah, v_sc[L"sub"_k], V(1)});
                v_arrowHead({v_env, (v_cx + v_hx), v_dy, V(0), v_ah, v_sc[L"sub"_k], V(1)});
                V v_wv = round((v_m[L"w"_k] * v_e));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_wv + L" "_v) + v_p[L"unit"_k])}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.08)}, {L"x"_k, v_cx}, {L"y"_k, (v_dy + ((v_ext * v_ls) * V(0.95)))}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, root[L"clamp"_k]({((v_e * V(2)) - V(0.3))})}, {L"ghost"_k, V(false)}})});
                V v_dx = (v_top ? (v_x1 + (v_size * V(0.5))) : (v_x0 - (v_size * V(0.5))));
                V v_ex = (v_top ? V(1) : (-V(1)));
                V v_vy = ((v_m[L"h"_k] / V(2)) * v_e);
                v_env.invoke(L"line"_k, {list({list({(v_top ? (v_x1 + (v_size * V(0.08))) : (v_x0 - (v_size * V(0.08)))), v_y0}), list({(v_dx + ((v_ex * v_ls) * V(0.6))), v_y0})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_top ? (v_x1 + (v_size * V(0.08))) : (v_x0 - (v_size * V(0.08)))), v_y1}), list({(v_dx + ((v_ex * v_ls) * V(0.6))), v_y1})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                v_env.invoke(L"line"_k, {list({list({v_dx, (v_cy - v_vy)}), list({v_dx, (v_cy + v_vy)})}), v_sc[L"sub"_k], v_lw, V(1), V(false)});
                v_arrowHead({v_env, v_dx, (v_cy - v_vy), ((-V(3.141592653589793)) / V(2)), v_ah, v_sc[L"sub"_k], V(1)});
                v_arrowHead({v_env, v_dx, (v_cy + v_vy), (V(3.141592653589793) / V(2)), v_ah, v_sc[L"sub"_k], V(1)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((round((v_m[L"h"_k] * v_e)) + L" "_v) + v_p[L"unit"_k])}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.08)}, {L"x"_k, (v_dx + ((v_ex * v_ls) * V(1.1)))}, {L"y"_k, v_cy}, {L"rot"_k, (v_top ? V(90) : (-V(90)))}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, root[L"clamp"_k]({((v_e * V(2)) - V(0.3))})}, {L"ghost"_k, V(false)}})});
                if(v_p[L"ticks"_k]){
                    V v_ty = (v_top ? (v_y1 + (v_size * V(0.28))) : (v_y0 - (v_size * V(0.28))));
                    V v_sg = (v_top ? V(1) : (-V(1)));
                    V v_lay = v_m[L"lay"_k];
                    V v_a = root[L"clamp"_k]({((v_e * V(1.6)) - V(0.4))});
                    V v_li = (v_top ? v_lay[(v_lay[L"length"_k] - V(1))][L"li"_k] : V(0));
                    V v_gl = flatten({v_lay}).invoke(L"filter"_k, {formula([&](Arguments args236) mutable -> V {
                        V v_g = args236[0];
                        return ([&](V t)->V{return bool(t) ? V(v_g[L"ch"_k] != L" "_v) : t;})(V(v_g[L"li"_k] == v_li));
                    })});
                    if(v_gl[L"length"_k]){
                        V v_lx0 = (v_cx + minimum(flatten({v_gl.invoke(L"map"_k, {formula([&](Arguments args237) mutable -> V {
                            V v_g = args237[0];
                            return (v_g[L"x"_k] - (v_g[L"w"_k] / V(2)));
                        })})}).items()));
                        V v_lx1 = (v_cx + maximum(flatten({v_gl.invoke(L"map"_k, {formula([&](Arguments args238) mutable -> V {
                            V v_g = args238[0];
                            return (v_g[L"x"_k] + (v_g[L"w"_k] / V(2)));
                        })})}).items()));
                        v_env.invoke(L"line"_k, {list({list({v_lx0, v_ty}), list({(v_lx0 + ((v_lx1 - v_lx0) * v_e)), v_ty})}), v_sc[L"sub"_k], v_lw, (V(0.7) * v_a), V(false)});
                        v_gl.invoke(L"forEach"_k, {formula([&](Arguments args239) mutable -> V {
                            V v_g = args239[0];
                            V v_gx = ((v_cx + v_g[L"x"_k]) - (v_g[L"w"_k] / V(2)));
                            if(V(v_gx <= ((v_lx0 + ((v_lx1 - v_lx0) * v_e)) + V(0.5)))){
                                v_env.invoke(L"line"_k, {list({list({v_gx, v_ty}), list({v_gx, (v_ty + ((v_sg * v_ls) * V(0.5)))})}), v_sc[L"sub"_k], v_lw, v_a, V(false)});
                            }
                            return {};
                        })});
                        v_env.invoke(L"line"_k, {list({list({v_lx1, v_ty}), list({v_lx1, (v_ty + ((v_sg * v_ls) * V(0.5)))})}), v_sc[L"sub"_k], v_lw, v_a, V(false)});
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"n="_v + root[L"glyphCount"_k]({v_env[L"cut"_k][L"text"_k]}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.08)}, {L"align"_k, (v_top ? L"left"_v : L"right"_v)}, {L"x"_k, (v_top ? v_lx0 : v_lx1)}, {L"y"_k, (v_ty + ((v_sg * v_ls) * V(1.4)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    }
                }
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_sc[L"fg"_k]}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_x0, v_y0, v_x1, v_y1});})(v_bb);
        })}
    })});
    bindFormula(v_magnifier, [=](Arguments args240) mutable -> V {
        V v_env = args240[0];
        V v_x = args240[1];
        V v_y = args240[2];
        V v_r = args240[3];
        V v_col = args240[4];
        V v_lw = args240[5];
        V v_a = args240[6];
        v_env.invoke(L"circle"_k, {(v_x - (v_r * V(0.15))), (v_y - (v_r * V(0.15))), (v_r * V(0.62)), V(nullptr), v_col, v_lw, v_a, V(false)});
        v_env.invoke(L"line"_k, {list({list({(v_x + (v_r * V(0.3))), (v_y + (v_r * V(0.3)))}), list({(v_x + (v_r * V(0.8))), (v_y + (v_r * V(0.8)))})}), v_col, (v_lw * V(1.2)), v_a, V(false)});
        return {};
    });
    v_reg({L"searchBar"_v, record({
        {L"name"_k, L"検索窓"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"enterBias"_k, record({{L"type"_k, V(3)}, {L"scramble"_k, V(1.5)}, {L"cut"_k, V(1.5)}})},
        {L"fits"_k, formula([=](Arguments args241) mutable -> V {
            V v_n = args241[0];
            return V(v_n <= V(18));
        })},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args242) mutable -> V {
            V v_rng = args242[0];
            V v_cut = args242[1];
            V v_st = args242[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"pill"_v, L"rect"_v})})}, {L"fill"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"filled"_v})})}, {L"sugg"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"upper"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args243) mutable -> V {
            V v_env = args243[0];
            V item244 = v_env;
            V v_W = item244[L"W"_k];
            V v_H = item244[L"H"_k];
            V v_sc = item244[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_bw = (v_W * (v_port ? V(0.9) : V(0.7)));
            V v_ts = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], (v_bw - (v_u * V(0.22))), (v_u * V(0.11)), record({{L"track"_k, V(0.02)}})}), (v_u * V(0.095))});
            V v_bh = (v_ts * V(2.1));
            V v_r = (V(v_p[L"shape"_k] == L"pill"_v) ? (v_bh / V(2)) : (v_bh * V(0.16)));
            V v_by = (v_H * (V(v_p[L"pos"_k] == L"upper"_v) ? V(0.28) : V(0.38)));
            V v_out = v_tout({v_env});
            V v_e = (v_tin({v_env, V(0), V(0.45), v_E[L"outExpo"_k]}) * v_out);
            V v_filled = V(v_p[L"fill"_k] == L"filled"_v);
            V v_plate = v_sc[L"ink"_k];
            V v_tc = (v_filled ? v_onCol({v_sc, v_plate}) : v_sc[L"fg"_k]);
            V v_w = (v_bw * (V(0.3) + (V(0.7) * v_e)));
            V v_bx0 = ((v_W / V(2)) - (v_w / V(2)));
            if(V(v_e > V(0))){
                if(v_filled){
                    v_env.invoke(L"rrect"_k, {v_bx0, (v_by - (v_bh / V(2))), v_w, v_bh, v_r, v_plate, v_e, V(false)});
                }else{
                    v_env.invoke(L"rrect"_k, {v_bx0, (v_by - (v_bh / V(2))), v_w, v_bh, v_r, V(nullptr), v_e, V(false), v_sc[L"fg"_k], maximum({V(2), (v_ts * V(0.05))})});
                }
                v_magnifier({v_env, (v_bx0 + (v_bh * V(0.5))), v_by, (v_ts * V(0.55)), v_tc, maximum({V(2), (v_ts * V(0.06))}), v_e});
                V v_xr = ((v_bx0 + v_w) - (v_bh * V(0.45)));
                V v_q = (v_ts * V(0.2));
                v_env.invoke(L"line"_k, {list({list({(v_xr - v_q), (v_by - v_q)}), list({(v_xr + v_q), (v_by + v_q)})}), v_tc, maximum({V(1.5), (v_ts * V(0.04))}), (V(0.6) * v_e), V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_xr - v_q), (v_by + v_q)}), list({(v_xr + v_q), (v_by - v_q)})}), v_tc, maximum({V(1.5), (v_ts * V(0.04))}), (V(0.6) * v_e), V(false)});
            }
            V v_tx = (((v_W / V(2)) - (v_bw / V(2))) + (v_bh * V(0.95)));
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_ts}, {L"x"_k, v_tx}, {L"y"_k, v_by}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.02)}, {L"color"_k, v_tc}, {L"enter"_k, (V(v_env[L"cut"_k][L"enter"_k] == L"cut"_v) ? L"type"_v : V{})}})});
            V v_typed = (([&](V t)->V{return bool(t) ? t : V(v_env[L"cut"_k][L"enter"_k] == L"type"_v);})(V(v_env[L"cut"_k][L"enter"_k] == L"cut"_v)) ? (v_env[L"cut"_k][L"inDur"_k] + V(0.05)) : v_env[L"cut"_k][L"inDur"_k]);
            if(([&](V t)->V{return bool(t) ? V((v_env[L"step"_k] % V(2)) == V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_out > V(0.5)) : t;})(V(v_env[L"lt"_k] > v_typed)))){
                V v_tw = v_meas({v_text, v_p[L"font"_k], v_ts, record({{L"track"_k, V(0.02)}})})[L"w"_k];
                v_env.invoke(L"rect"_k, {((v_tx + v_tw) + (v_ts * V(0.12))), (v_by - (v_ts * V(0.55))), maximum({V(2), (v_ts * V(0.06))}), (v_ts * V(1.1)), v_sc[L"accent"_k], V(1), V(false)});
            }
            V v_rom = (v_hasLatin({v_text}) ? V(nullptr) : root[L"romaji"_k]({v_strip({v_text})}));
            V v_rows = list({(v_text + L" lyrics"_v), (([&](V t)->V{return bool(t) ? V(v_strip({v_env[L"cut"_k][L"lineText"_k]}) != v_strip({v_text})) : t;})(v_env[L"cut"_k][L"lineText"_k]) ? v_env[L"cut"_k][L"lineText"_k] : (v_text + L" meaning"_v)), (v_rom ? v_rom.invoke(L"toLowerCase"_k) : (v_text + L" mv"_v)), (v_text + L" cover"_v)}).invoke(L"slice"_k, {V(0), v_p[L"sugg"_k]});
            V v_rs = (v_ts * V(0.52));
            V v_rh = (v_rs * V(2.4));
            V v_py = ((v_by + (v_bh / V(2))) + (v_rs * V(0.8)));
            V v_t0 = maximum({V(0.3), v_typed});
            V v_pa = (v_tin({v_env, v_t0, V(0.3), v_E[L"outCubic"_k]}) * v_out);
            if(V(v_pa > V(0))){
                V v_ph = ((v_rows[L"length"_k] * v_rh) + (v_rs * V(0.6)));
                v_env.invoke(L"rrect"_k, {((v_W / V(2)) - (v_bw / V(2))), v_py, v_bw, (v_ph * v_pa), (v_bh * V(0.16)), (v_filled ? v_plate : V(nullptr)), (V(0.9) * v_pa), V(false), (v_filled ? V(nullptr) : v_sc[L"sub"_k]), V(1.2)});
                v_rows.invoke(L"forEach"_k, {formula([&](Arguments args245) mutable -> V {
                    V v_rt = args245[0];
                    V v_i = args245[1];
                    V v_a = (root[L"clamp"_k]({((((v_env[L"lt"_k] - v_t0) - V(0.05)) - (v_i * V(0.07))) / V(0.2))}) * v_out);
                    if(([&](V t)->V{return bool(t) ? t : V(((v_i + V(1)) * v_rh) > (v_ph * v_pa));})(V(v_a <= V(0)))){
                        return V{};
                    }
                    V v_y = ((v_py + (v_rs * V(0.3))) + ((v_i + V(0.5)) * v_rh));
                    v_magnifier({v_env, (((v_W / V(2)) - (v_bw / V(2))) + (v_bh * V(0.5))), v_y, (v_rs * V(0.7)), (v_filled ? v_onCol({v_sc, v_plate}) : v_sc[L"sub"_k]), V(1.5), (v_a * V(0.7))});
                    V v_xt = (((v_W / V(2)) - (v_bw / V(2))) + (v_bh * V(0.95)));
                    V v_pre = (v_rt.invoke(L"startsWith"_k, {v_text}) ? v_text : L""_v);
                    V v_rest = v_rt.invoke(L"slice"_k, {v_pre[L"length"_k]});
                    V v_pw = (v_pre ? v_meas({v_pre, v_p[L"font"_k], v_rs, record({{L"track"_k, V(0.02)}})})[L"w"_k] : V(0));
                    if(v_pre){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pre}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_rs}, {L"track"_k, V(0.02)}, {L"align"_k, L"left"_v}, {L"x"_k, v_xt}, {L"y"_k, v_y}, {L"color"_k, (v_filled ? v_onCol({v_sc, v_plate}) : v_sc[L"fg"_k])}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    }
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_rest}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_rs}, {L"track"_k, V(0.02)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_xt + v_pw)}, {L"y"_k, v_y}, {L"color"_k, (v_filled ? v_onCol({v_sc, v_plate}) : v_sc[L"sub"_k])}, {L"alpha"_k, (v_a * (v_filled ? V(0.65) : V(1)))}, {L"ghost"_k, V(false)}})});
                    return {};
                })});
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_W / V(2)) - (v_bw / V(2))), (v_by - (v_bh / V(2))), ((v_W / V(2)) + (v_bw / V(2))), (v_by + (v_bh / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"chat"_v, record({
        {L"name"_k, L"チャット"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"enterBias"_k, record({{L"pop"_k, V(2)}, {L"cut"_k, V(1.5)}, {L"type"_k, V(1.3)}})},
        {L"fits"_k, formula([=](Arguments args246) mutable -> V {
            V v_n = args246[0];
            return V(v_n <= V(22));
        })},
        {L"treat"_k, L"safe"_v},
        {L"plan"_k, formula([=](Arguments args247) mutable -> V {
            V v_rng = args247[0];
            V v_cut = args247[1];
            V v_st = args247[2];
            V v_nw = (root[L"chunkText"_k] ? root[L"chunkText"_k]({v_cut[L"text"_k]}) : list({v_cut[L"text"_k]}))[L"length"_k];
            return record({{L"msgs"_k, (V(v_cut[L"n"_k] <= V(4)) ? list({v_cut[L"text"_k].invoke(L"trim"_k)}) : v_splitK({v_cut[L"text"_k], root[L"clamp"_k]({v_nw, V(2), (V(v_cut[L"n"_k] > V(12)) ? V(4) : V(3))})}))}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"side0"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"alt"_k, v_rng.invoke(L"chance"_k, {V(0.55)})}});
        })},
        {L"render"_k, formula([=](Arguments args248) mutable -> V {
            V v_env = args248[0];
            V item249 = v_env;
            V v_W = item249[L"W"_k];
            V v_H = item249[L"H"_k];
            V v_sc = item249[L"sc"_k];
            V v_ctx = item249[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_msgs = (([&](V t)->V{return bool(t) ? v_p[L"msgs"_k][L"length"_k] : t;})(v_p[L"msgs"_k]) ? v_p[L"msgs"_k] : list({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)}));
            V v_colW = (v_W * (v_port ? V(0.86) : (V((v_W / v_H) < V(1.5)) ? V(0.66) : V(0.52))));
            V v_maxW = (v_colW * V(0.8));
            V v_sentC = v_sc[L"accent"_k];
            V v_recvC = (V(v_sc[L"ink"_k] != v_sc[L"accent"_k]) ? v_sc[L"ink"_k] : v_sc[L"sub"_k]);
            V v_list = list({});
            if(V(v_msgs[L"length"_k] == V(1))){
                v_list.invoke(L"push"_k, {record({{L"typing"_k, V(true)}, {L"side"_k, (-v_p[L"side0"_k])}})});
            }
            v_msgs.invoke(L"forEach"_k, {formula([&](Arguments args250) mutable -> V {
                V v_t = args250[0];
                V v_i = args250[1];
                return v_list.invoke(L"push"_k, {record({{L"t"_k, v_t}, {L"side"_k, (v_p[L"alt"_k] ? ((v_i % V(2)) ? (-v_p[L"side0"_k]) : v_p[L"side0"_k]) : v_p[L"side0"_k])}})});
            })});
            V v_nL = v_list[L"length"_k];
            V v_fs = minimum({(v_u * V(0.088)), ((v_H * V(0.62)) / (v_nL * V(2.2)))});
            V v_longest = maximum(flatten({list({V(1)}), v_list.invoke(L"map"_k, {formula([&](Arguments args251) mutable -> V {
                V v_q = args251[0];
                return (v_q[L"typing"_k] ? V(1) : root[L"glyphCount"_k]({v_q[L"t"_k]}));
            })})}).items());
            (v_fs = maximum({minimum({v_fs, ((v_maxW - (v_fs * V(1.4))) / (v_longest * V(1.02)))}), (v_fs * V(0.62))}));
            V v_lines = v_list.invoke(L"map"_k, {formula([&](Arguments args252) mutable -> V {
                V v_q = args252[0];
                return (v_q[L"typing"_k] ? L""_v : v_brk({v_q[L"t"_k], maximum({V(3), V(std::floor(((v_maxW / (v_fs * V(1.02)))).number()))})}));
            })});
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args253) mutable -> V {
                V v_l = args253[0];
                if(v_l){
                    (v_fs = minimum({v_fs, root[L"fitSize"_k]({v_l, v_p[L"font"_k], (v_maxW - (v_fs * V(1.4))), (v_H * V(0.3)), record({{L"lead"_k, V(1.25)}})})}));
                }
                return {};
            })});
            V v_pad = (v_fs * V(0.62));
            V v_sp = (v_fs * V(0.45));
            V v_dims = v_list.invoke(L"map"_k, {formula([&](Arguments args254) mutable -> V {
                V v_q = args254[0];
                V v_i = args254[1];
                if(v_q[L"typing"_k]){
                    return list({(v_fs * V(3)), (v_fs * V(1.9))});
                }
                V v_m = v_meas({v_lines[v_i], v_p[L"font"_k], v_fs, record({{L"lead"_k, V(1.25)}})});
                return list({(v_m[L"w"_k] + (v_pad * V(2))), (v_m[L"h"_k] + (v_pad * V(1.45)))});
            })});
            V v_gap = minimum({V(0.3), maximum({V(0.12), ((v_env[L"cut"_k][L"dur"_k] * V(0.45)) / v_nL)})});
            V v_tAt = formula([=](Arguments args255) mutable -> V {
                V v_i = args255[0];
                return (v_list[V(0)][L"typing"_k] ? (V(v_i == V(0)) ? V(0) : (V(0.35) + ((v_i - V(1)) * v_gap))) : (v_i * v_gap));
            });
            V v_stag = maximum({V(0.01), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])});
            V v_bottom = (v_H * (v_port ? V(0.78) : V(0.8)));
            V v_out = v_tout({v_env});
            V v_bb = V(nullptr);
            V v_lift = v_list.invoke(L"map"_k, {formula([&](Arguments args256) mutable -> V {
                V v_q = args256[0];
                V v_i = args256[1];
                V v_y = V(0);
                for(V v_j = (v_i + V(1)); V(v_j < v_nL); (v_j++)){
                    verifyBudget();
                    (v_y += ((v_dims[v_j][V(1)] + v_sp) * v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_tAt({v_j})) / V(0.28))})})));
                }
                return v_y;
            })});
            v_list.invoke(L"forEach"_k, {formula([&](Arguments args257) mutable -> V {
                V v_q = args257[0];
                V v_i = args257[1];
                V v_lt = (v_env[L"lt"_k] - v_tAt({v_i}));
                if(V(v_lt < V(0))){
                    return V{};
                }
                V v_pop = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_lt / V(0.25))}), V(1.6)}) * v_out);
                V item258 = v_dims[v_i];
                V v_bw = item258[0u];
                V v_bh = item258[1u];
                V v_right = V(v_q[L"side"_k] > V(0));
                V v_x0 = (v_right ? (((v_W / V(2)) + (v_colW / V(2))) - v_bw) : ((v_W / V(2)) - (v_colW / V(2))));
                V v_y1 = (v_bottom - v_lift[v_i]);
                V v_y0 = (v_y1 - v_bh);
                V v_col = (v_right ? v_sentC : v_recvC);
                V v_tc = v_onCol({v_sc, v_col});
                V v_px = (v_right ? (v_x0 + v_bw) : v_x0);
                V v_py = v_y1;
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_px, v_py});
                v_ctx.invoke(L"scale"_k, {maximum({V(0.001), v_pop}), maximum({V(0.001), v_pop})});
                v_ctx.invoke(L"translate"_k, {(-v_px), (-v_py)});
                v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_bw, v_bh, minimum({(v_bh / V(2)), (v_fs * V(0.9))}), v_col, V(1), V(false)});
                v_env.invoke(L"poly"_k, {(v_right ? list({list({((v_x0 + v_bw) - (v_fs * V(0.5))), (v_y1 - (v_fs * V(0.3)))}), list({((v_x0 + v_bw) + (v_fs * V(0.28))), (v_y1 + (v_fs * V(0.05)))}), list({((v_x0 + v_bw) - (v_fs * V(0.1))), (v_y1 - (v_fs * V(0.8)))})}) : list({list({(v_x0 + (v_fs * V(0.5))), (v_y1 - (v_fs * V(0.3)))}), list({(v_x0 - (v_fs * V(0.28))), (v_y1 + (v_fs * V(0.05)))}), list({(v_x0 + (v_fs * V(0.1))), (v_y1 - (v_fs * V(0.8)))})})), v_col, V(1), V(false)});
                if(v_q[L"typing"_k]){
                    for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                        verifyBudget();
                        V v_ph = ((V(std::sin((((v_env[L"ltb"_k] * V(9)) - (v_k * V(0.9)))).number())) * V(0.5)) + V(0.5));
                        v_env.invoke(L"circle"_k, {((v_x0 + (v_bw / V(2))) + (((v_k - V(1)) * v_fs) * V(0.62))), ((v_y0 + (v_bh / V(2))) - ((v_ph * v_fs) * V(0.12))), (v_fs * V(0.16)), v_tc, V(nullptr), V(0), (V(0.45) + (v_ph * V(0.5))), V(false)});
                    }
                }else{
                    (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_lines[v_i]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_fs}, {L"lead"_k, V(1.25)}, {L"x"_k, (v_x0 + (v_bw / V(2)))}, {L"y"_k, (v_y0 + (v_bh / V(2)))}, {L"color"_k, v_tc}, {L"mi"_k, (v_tAt({v_i}) / v_stag)}})})}));
                }
                v_ctx.invoke(L"restore"_k);
                if(([&](V t)->V{return bool(t) ? V(v_pop > V(0.9)) : t;})(V(v_i == (v_nL - V(1))))){
                    V v_ms = maximum({V(11), (v_fs * V(0.36))});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_right ? L"Read "_v : L""_v) + root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]}).invoke(L"slice"_k, {V(0), V(5)}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ms}, {L"align"_k, (v_right ? L"right"_v : L"left"_v)}, {L"x"_k, (v_right ? (v_x0 + v_bw) : v_x0)}, {L"y"_k, (v_y1 + (v_ms * V(1.4)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_out}, {L"ghost"_k, V(false)}})});
                }
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({((v_W / V(2)) - (v_colW / V(2))), (v_bottom - (v_H * V(0.3))), ((v_W / V(2)) + (v_colW / V(2))), v_bottom});})(v_bb);
        })}
    })});
    bindFormula(v_noteIcon, [=](Arguments args259) mutable -> V {
        V v_env = args259[0];
        V v_x = args259[1];
        V v_y = args259[2];
        V v_s = args259[3];
        V v_col = args259[4];
        V v_a = args259[5];
        v_env.invoke(L"circle"_k, {(v_x - (v_s * V(0.18))), (v_y + (v_s * V(0.2))), (v_s * V(0.17)), v_col, V(nullptr), V(0), v_a, V(false)});
        v_env.invoke(L"rect"_k, {(v_x - (v_s * V(0.03))), (v_y - (v_s * V(0.32))), (v_s * V(0.07)), (v_s * V(0.52)), v_col, v_a, V(false)});
        v_env.invoke(L"poly"_k, {list({list({(v_x + (v_s * V(0.04))), (v_y - (v_s * V(0.32)))}), list({(v_x + (v_s * V(0.3))), (v_y - (v_s * V(0.18)))}), list({(v_x + (v_s * V(0.04))), (v_y - (v_s * V(0.12)))})}), v_col, v_a, V(false)});
        return {};
    });
    v_reg({L"notification"_v, record({
        {L"name"_k, L"通知"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.5)},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"type"_k, V(1.3)}, {L"blur"_k, V(1.2)}})},
        {L"fits"_k, formula([=](Arguments args260) mutable -> V {
            V v_n = args260[0];
            return V(v_n <= V(24));
        })},
        {L"treat"_k, L"safe"_v},
        {L"plan"_k, formula([=](Arguments args261) mutable -> V {
            V v_rng = args261[0];
            V v_cut = args261[1];
            V v_st = args261[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({L"banner"_v, L"lock"_v, L"center"_v})})}, {L"stack"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"app"_k, v_rng.invoke(L"pick"_k, {list({L"MUSIC"_v, L"LYRICS"_v, L"MESSAGE"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args262) mutable -> V {
            V v_env = args262[0];
            V item263 = v_env;
            V v_W = item263[L"W"_k];
            V v_H = item263[L"H"_k];
            V v_sc = item263[L"sc"_k];
            V v_ctx = item263[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_text = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_cw = (v_W * (v_port ? V(0.9) : (V((v_W / v_H) < V(1.5)) ? V(0.66) : V(0.54))));
            V v_pd = (v_cw * V(0.05));
            V v_hs = maximum({V(12), (v_cw * V(0.032))});
            V v_plate = v_sc[L"ink"_k];
            V v_tc = v_onCol({v_sc, v_plate});
            V v_mt = v_text;
            V v_ms = minimum({root[L"fitSize"_k]({v_mt, v_p[L"font"_k], (v_cw - (v_pd * V(2))), (v_u * V(0.11)), record({{L"track"_k, V(0.02)}})}), (v_u * V(0.095))});
            if(([&](V t)->V{return bool(t) ? V(root[L"glyphCount"_k]({v_text}) > V(5)) : t;})(V(v_ms < (v_u * V(0.07))))){
                (v_mt = v_brk({v_text, V(std::ceil(((root[L"glyphCount"_k]({v_text}) / V(2))).number()))}));
                (v_ms = minimum({root[L"fitSize"_k]({v_mt, v_p[L"font"_k], (v_cw - (v_pd * V(2))), (v_u * V(0.2)), record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.3)}})}), (v_u * V(0.085))}));
            }
            V v_mm = v_meas({v_mt, v_p[L"font"_k], v_ms, record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.3)}})});
            V v_headH = (v_hs * V(2.2));
            V v_titleH = (v_hs * V(1.9));
            V v_ch = ((((v_pd + v_headH) + v_titleH) + v_mm[L"h"_k]) + (v_pd * V(1.1)));
            V v_out = v_tout({v_env});
            V v_clockY = (v_H * (v_port ? V(0.2) : V(0.22)));
            if(V(v_p[L"pos"_k] == L"lock"_v)){
                V v_a = (v_tin({v_env, V(0), V(0.5), v_E[L"outCubic"_k]}) * v_out);
                V v_hh = v_pad2({([&](V t)->V{return bool(t) ? t : V(12);})((V(std::floor(((v_env[L"cut"_k][L"start"_k] / V(60))).number())) % V(24)))});
                V v_mi2 = v_pad2({(V(std::floor((v_env[L"cut"_k][L"start"_k]).number())) % V(60))});
                V v_cs = minimum({(v_u * V(0.2)), (v_H * V(0.2))});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_hh + L":"_v) + v_mi2)}, {L"font"_k, v_fontsOf({v_env[L"st"_k], list({L"display"_v})})[V(0)]}, {L"size"_k, v_cs}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_clockY}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * V(0.8))}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (((L"LINE "_v + v_lineNo({v_env})) + L"  ·  "_v) + root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_hs}, {L"track"_k, V(0.2)}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_clockY - (v_cs * V(0.62)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * V(0.8))}, {L"ghost"_k, V(false)}})});
            }
            V v_target = (V(v_p[L"pos"_k] == L"banner"_v) ? (v_H * V(0.06)) : (V(v_p[L"pos"_k] == L"lock"_v) ? (v_clockY + (minimum({(v_u * V(0.2)), (v_H * V(0.2))}) * V(0.75))) : ((v_H / V(2)) - (v_ch / V(2)))));
            V v_eIn = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))}), V(1.1)});
            V v_eOut = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_y0 = ((v_target - ((V(1) - v_eIn) * ((v_target + v_ch) + V(30)))) - (v_eOut * ((v_target + v_ch) + V(30))));
            V v_x0 = ((v_W / V(2)) - (v_cw / V(2)));
            if(v_p[L"stack"_k]){
                V v_sw = (v_cw * V(0.92));
                v_env.invoke(L"rrect"_k, {((v_W / V(2)) - (v_sw / V(2))), ((v_y0 + v_ch) - (v_pd * V(0.4))), v_sw, (v_pd * V(1.4)), (v_pd * V(0.7)), v_plate, V(0.45), V(false)});
            }
            v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_cw, v_ch, (v_pd * V(0.9)), v_plate, V(0.96), V(false)});
            V v_iy = (((v_y0 + v_pd) + (v_headH / V(2))) - (v_hs * V(0.2)));
            V v_isz = (v_hs * V(1.7));
            v_env.invoke(L"rrect"_k, {(v_x0 + v_pd), (v_iy - (v_isz / V(2))), v_isz, v_isz, (v_isz * V(0.24)), v_sc[L"accent"_k], V(1), V(false)});
            v_noteIcon({v_env, ((v_x0 + v_pd) + (v_isz / V(2))), v_iy, (v_isz * V(0.8)), v_onCol({v_sc, v_sc[L"accent"_k]}), V(1)});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"app"_k]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_hs}, {L"track"_k, V(0.15)}, {L"align"_k, L"left"_v}, {L"x"_k, (((v_x0 + v_pd) + v_isz) + (v_hs * V(0.7)))}, {L"y"_k, v_iy}, {L"color"_k, v_tc}, {L"alpha"_k, V(0.6)}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, L"now"_v}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_hs}, {L"track"_k, V(0.1)}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_x0 + v_cw) - v_pd)}, {L"y"_k, v_iy}, {L"color"_k, v_tc}, {L"alpha"_k, V(0.5)}, {L"ghost"_k, V(false)}})});
            V v_ty = (((v_y0 + v_pd) + v_headH) + (v_titleH / V(2)));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ([&](V t)->V{return bool(t) ? t : (L"No."_v + v_lineNo({v_env}));})(v_romajiOf({v_env}))}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_hs * V(1.15))}, {L"track"_k, V(0.06)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + v_pd)}, {L"y"_k, v_ty}, {L"color"_k, v_tc}, {L"alpha"_k, V(0.9)}, {L"ghost"_k, V(false)}})});
            V v_my = ((v_ty + (v_titleH / V(2))) + (v_mm[L"h"_k] / V(2)));
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_ms}, {L"x"_k, (v_x0 + v_pd)}, {L"y"_k, v_my}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.02)}, {L"lead"_k, V(1.3)}, {L"color"_k, v_tc}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_x0 + v_pd), (v_my - (v_mm[L"h"_k] / V(2))), ((v_x0 + v_pd) + v_mm[L"w"_k]), (v_my + (v_mm[L"h"_k] / V(2)))});})(v_bb);
        })}
    })});
    bindFormula(v_ticketParts, [=](Arguments args264) mutable -> V {
        V v_x0 = args264[0];
        V v_y0 = args264[1];
        V v_w = args264[2];
        V v_h = args264[3];
        V v_px = args264[4];
        V v_nr = args264[5];
        V v_r = args264[6];
        V v_seg = V(6);
        V v_x1 = (v_x0 + v_w);
        V v_y1 = (v_y0 + v_h);
        V v_arc = formula([=](Arguments args265) mutable -> V {
            V v_cx = args265[0];
            V v_cy = args265[1];
            V v_rr = args265[2];
            V v_a0 = args265[3];
            V v_a1 = args265[4];
            V v_o = list({});
            for(V v_i = V(0); V(v_i <= v_seg); (v_i++)){
                verifyBudget();
                V v_a = ((v_a0 + (((v_a1 - v_a0) * v_i) / v_seg)) * root[L"DEG"_k]);
                v_o.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_rr)), (v_cy + (V(std::sin((v_a).number())) * v_rr))})});
            }
            return v_o;
        });
        V v_main = flatten({v_arc({(v_x0 + v_r), (v_y0 + v_r), v_r, V(180), V(270)}), list({list({(v_px - v_nr), v_y0})}), v_arc({v_px, v_y0, v_nr, V(180), V(90)}), list({list({v_px, (v_y1 - v_nr)})}), v_arc({v_px, v_y1, v_nr, V(270), V(180)}), v_arc({(v_x0 + v_r), (v_y1 - v_r), v_r, V(90), V(180)})});
        V v_stub = flatten({list({list({(v_px + v_nr), v_y0})}), v_arc({(v_x1 - v_r), (v_y0 + v_r), v_r, V(270), V(360)}), v_arc({(v_x1 - v_r), (v_y1 - v_r), v_r, V(0), V(90)}), list({list({(v_px + v_nr), v_y1})}), v_arc({v_px, v_y1, v_nr, V(360), V(270)}), list({list({v_px, (v_y0 + v_nr)})}), v_arc({v_px, v_y0, v_nr, V(90), V(0)})});
        return record({{L"main"_k, v_main}, {L"stub"_k, v_stub}});
    });
    v_reg({L"ticket"_v, record({
        {L"name"_k, L"チケット"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"fits"_k, formula([=](Arguments args266) mutable -> V {
            V v_n = args266[0];
            return V(v_n <= V(18));
        })},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args267) mutable -> V {
            V v_rng = args267[0];
            V v_cut = args267[1];
            V v_st = args267[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fill"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"outline"_v})})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(5)), V(5)})}, {L"label"_k, v_rng.invoke(L"pick"_k, {list({L"ADMIT ONE"_v, L"LIVE"_v, L"TICKET"_v})})}, {L"serial"_k, v_rng.invoke(L"int"_k, {V(1), V(999999)})}});
        })},
        {L"render"_k, formula([=](Arguments args268) mutable -> V {
            V v_env = args268[0];
            V item269 = v_env;
            V v_W = item269[L"W"_k];
            V v_H = item269[L"H"_k];
            V v_sc = item269[L"sc"_k];
            V v_ctx = item269[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_tw = minimum({(v_W * (v_port ? V(0.9) : V(0.74))), (v_H * V(1.9))});
            V v_th = minimum({(v_tw * (v_port ? V(0.46) : V(0.38))), (v_H * V(0.5))});
            V v_stubW = (v_tw * V(0.22));
            V v_px0 = ((((-v_tw) / V(2)) + v_tw) - v_stubW);
            V v_nr = (v_th * V(0.075));
            V v_r = (v_th * V(0.05));
            V v_outline = V(v_p[L"fill"_k] == L"outline"_v);
            V v_plate = (V(v_p[L"fill"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"ink"_k]);
            V v_tc = (v_outline ? v_sc[L"fg"_k] : v_onCol({v_sc, v_plate}));
            V v_lc = (v_outline ? v_sc[L"sub"_k] : v_tc);
            V v_eIn = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))}), V(1.2)});
            V v_eOut = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_cx = (v_W / V(2));
            V v_cy = ((v_H / V(2)) + (((V(1) - v_eIn) * v_H) * V(0.7)));
            V v_rot = ((v_p[L"tilt"_k] * (V(1) - (v_eOut * V(0.5)))) + ((V(1) - v_eIn) * V(10)));
            V v_T = v_ticketParts({((-v_tw) / V(2)), ((-v_th) / V(2)), v_tw, v_th, v_px0, v_nr, v_r});
            V v_a = (root[L"clamp"_k]({(v_eIn * V(3))}) * (V(1) - v_eOut));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
            V v_tear = v_eOut;
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {((v_tear * v_tw) * V(0.12)), ((v_tear * v_th) * V(0.2))});
            v_ctx.invoke(L"rotate"_k, {((v_tear * V(12)) * root[L"DEG"_k])});
            if(v_outline){
                v_env.invoke(L"line"_k, {v_closeLoop({v_T[L"stub"_k]}), v_sc[L"fg"_k], maximum({V(2), (v_th * V(0.012))}), v_a, V(false)});
            }else{
                v_env.invoke(L"poly"_k, {v_T[L"stub"_k], v_plate, v_a, V(false)});
            }
            V v_ls = maximum({V(11), (v_th * V(0.07))});
            V v_sx = (v_px0 + (v_stubW / V(2)));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"label"_k]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.25)}, {L"x"_k, (v_sx - (v_stubW * V(0.22)))}, {L"y"_k, V(0)}, {L"rot"_k, (-V(90))}, {L"color"_k, v_tc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + string(v_p[L"serial"_k]).invoke(L"padStart"_k, {V(6), L"0"_v}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.12)}, {L"x"_k, (v_sx + (v_stubW * V(0.02)))}, {L"y"_k, V(0)}, {L"rot"_k, (-V(90))}, {L"color"_k, v_lc}, {L"alpha"_k, (v_a * V(0.8))}, {L"ghost"_k, V(false)}})});
            V v_bx = (v_sx + (v_stubW * V(0.26)));
            V v_bh2 = (v_th * V(0.7));
            for(V v_i = V(0), v_y = ((-v_bh2) / V(2)); ([&](V t)->V{return bool(t) ? V(v_y < (v_bh2 / V(2))) : t;})(V(v_i < V(40))); (v_i++)){
                verifyBudget();
                V v_hgt = (v_th * (V(0.006) + (V(0.014) * root[L"r"_k]({v_p[L"serial"_k], v_i, V(3)}))));
                v_env.invoke(L"rect"_k, {(v_bx - (v_stubW * V(0.08))), v_y, (v_stubW * V(0.16)), v_hgt, v_tc, (v_a * V(0.85)), V(false)});
                (v_y += (v_hgt + (v_th * (V(0.006) + (V(0.01) * root[L"r"_k]({v_p[L"serial"_k], v_i, V(4)}))))));
            }
            v_ctx.invoke(L"restore"_k);
            if(v_outline){
                v_env.invoke(L"line"_k, {v_closeLoop({v_T[L"main"_k]}), v_sc[L"fg"_k], maximum({V(2), (v_th * V(0.012))}), v_a, V(false)});
            }else{
                v_env.invoke(L"poly"_k, {v_T[L"main"_k], v_plate, v_a, V(false)});
            }
            for(V v_y = (((-v_th) / V(2)) + (v_nr * V(1.6))); V(v_y < ((v_th / V(2)) - (v_nr * V(1.6)))); (v_y += (v_th * V(0.05)))){
                verifyBudget();
                v_env.invoke(L"rect"_k, {(v_px0 - V(1)), v_y, V(2.5), (v_th * V(0.025)), v_lc, (v_a * V(0.7)), V(false)});
            }
            V v_mx0 = (((-v_tw) / V(2)) + (v_th * V(0.12)));
            V v_mx1 = (v_px0 - (v_th * V(0.12)));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_p[L"label"_k] + L"  ·  No."_v) + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, v_mx0}, {L"y"_k, (((-v_th) / V(2)) + (v_th * V(0.14)))}, {L"color"_k, v_lc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"line"_k, {list({list({v_mx0, (((-v_th) / V(2)) + (v_th * V(0.24)))}), list({v_mx1, (((-v_th) / V(2)) + (v_th * V(0.24)))})}), v_lc, V(1.2), (v_a * V(0.6)), V(false)});
            v_env.invoke(L"line"_k, {list({list({v_mx0, ((v_th / V(2)) - (v_th * V(0.24)))}), list({v_mx1, ((v_th / V(2)) - (v_th * V(0.24)))})}), v_lc, V(1.2), (v_a * V(0.6)), V(false)});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (((((L"GATE "_v + fromCode((V(65) + (v_p[L"serial"_k] % V(6))))) + L"   ROW "_v) + v_pad2({(V(1) + (v_p[L"serial"_k] % V(30)))})) + L"   SEAT "_v) + v_pad2({(V(1) + ((v_p[L"serial"_k] >> V(3)) % V(40)))}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.9))}, {L"track"_k, V(0.15)}, {L"align"_k, L"left"_v}, {L"x"_k, v_mx0}, {L"y"_k, ((v_th / V(2)) - (v_th * V(0.14)))}, {L"color"_k, v_lc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.9))}, {L"track"_k, V(0.1)}, {L"align"_k, L"right"_v}, {L"x"_k, v_mx1}, {L"y"_k, ((v_th / V(2)) - (v_th * V(0.14)))}, {L"color"_k, v_lc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_text = v_brk({v_t0, (v_port ? V(6) : V(9))});
            V v_aw = (v_mx1 - v_mx0);
            V v_ah = (v_th * V(0.44));
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_p[L"font"_k], v_aw, v_ah, record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})}), (v_th * V(0.3))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_mx0}, {L"y"_k, V(0)}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_tc}})});
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({(v_cx - (v_tw / V(2))), (v_cy - (v_th / V(2))), (v_cx + (v_tw / V(2))), (v_cy + (v_th / V(2)))}) : V(nullptr));
        })}
    })});
}
}
