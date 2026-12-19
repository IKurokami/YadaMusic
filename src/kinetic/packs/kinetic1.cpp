// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_kinetic1
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_kinetic1(V root){
    V v_splitUnit=deferred();
    V v_unitsOf=deferred();
    V v_onsets=deferred();
    V v_partitions=deferred();
    V v_flowUnits=deferred();
    V v_loopPath=deferred();
    V v_pathAt=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"kinetic"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, assign({v_def, record({{L"set"_k, L"kinetic"_v}})}), v_P});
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
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t))});
    });
    V v_flat = formula([=](Arguments args6) mutable -> V {
        V v_t = args6[0];
        return (v_hasLatin({v_t}) ? string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}) : v_strip({v_t}));
    });
    V v_gcount = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        return flatten({v_strip({v_t})})[L"length"_k];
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
    V v_em = formula([=](Arguments args13) mutable -> V {
        V v_text = args13[0];
        V v_font = args13[1];
        V v_o = args13[2];
        return (v_meas({v_text, v_font, V(100), v_o})[L"w"_k] / V(100));
    });
    V v_box = formula([=](Arguments args14) mutable -> V {
        V v_x0 = args14[0];
        V v_y0 = args14[1];
        V v_x1 = args14[2];
        V v_y1 = args14[3];
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"boxes"_k, list({})}});
    });
    V v_UB = formula([=](Arguments args15) mutable -> V {
        V v_a = args15[0];
        V v_b = args15[1];
        return root[L"unionBB"_k]({v_a, v_b});
    });
    V v_miAt = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_t = args16[1];
        return (maximum({V(0), v_t}) / maximum({V(0.005), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])}));
    });
    V v_rotV = formula([=](Arguments args17) mutable -> V {
        V v_x = args17[0];
        V v_y = args17[1];
        V v_a = args17[2];
        V v_c = V(std::cos(((v_a * v_DEG)).number()));
        V v_s = V(std::sin(((v_a * v_DEG)).number()));
        return list({((v_x * v_c) - (v_y * v_s)), ((v_x * v_s) + (v_y * v_c))});
    });
    V v_sprg = formula([=](Arguments args18) mutable -> V {
        V v_t = args18[0];
        V v_k = fallback(args18[1], V(7));
        V v_f = fallback(args18[2], V(18));
        return (V(v_t <= V(0)) ? V(1) : (V(std::exp((((-v_k) * v_t)).number())) * V(std::cos(((v_f * v_t)).number()))));
    });
    V v_bellK = formula([=](Arguments args19) mutable -> V {
        V v_k = args19[0];
        return V(std::sin(((V(3.141592653589793) * v_clamp({v_k}))).number()));
    });
    V v_onCol = formula([=](Arguments args20) mutable -> V {
        V v_sc = args20[0];
        V v_fill = args20[1];
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry21 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"sub"_k]});
        for(V entry21 : sourceentry21.each()){
            verifyBudget();
            V v_c = entry21;
            if(([&](V t)->V{return bool(t) ? t : V(v_c == v_fill);})(V(!v_c))){
                continue;
            }
            V v_k = root[L"contrast"_k]({v_c, v_fill});
            if(V(v_k > v_bv)){
                (v_bv = v_k);
                (v_best = v_c);
            }
        }
        return (V(v_bv >= V(2.6)) ? v_best : (V(root[L"lum"_k]({v_fill}) > V(0.5)) ? L"#111111"_v : L"#FFFFFF"_v));
    });
    V v_accOn = formula([=](Arguments args22) mutable -> V {
        V v_sc = args22[0];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.7)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
    });
    V v_unitCache = cache();
    bindFormula(v_splitUnit, [=](Arguments args23) mutable -> V {
        V v_s = args23[0];
        V v_t = string(v_s).invoke(L"trim"_k);
        if(regex(L"\\s", L"").invoke(L"test"_k, {v_t})){
            V v_mid = (v_t[L"length"_k] / V(2));
            V v_bi = (-V(1));
            V v_bd = V(1000000000);
            for(V v_i = V(0); V(v_i < v_t[L"length"_k]); (v_i++)){
                verifyBudget();
                if(([&](V t)->V{return bool(t) ? V(V(std::abs(((v_i - v_mid)).number())) < v_bd) : t;})(V(v_t[v_i] == L" "_v))){
                    (v_bd = V(std::abs(((v_i - v_mid)).number())));
                    (v_bi = v_i);
                }
            }
            return list({v_t.invoke(L"slice"_k, {V(0), v_bi}).invoke(L"trim"_k), v_t.invoke(L"slice"_k, {(v_bi + V(1))}).invoke(L"trim"_k)});
        }
        V v_n = flatten({v_t})[L"length"_k];
        V v_parts = root[L"splitLines"_k]({v_t, V(std::ceil(((v_n / V(2))).number()))}).invoke(L"split"_k, {L"\n"_v});
        return (V(v_parts[L"length"_k] >= V(2)) ? list({v_parts[V(0)], v_parts.invoke(L"slice"_k, {V(1)}).invoke(L"join"_k, {L""_v})}) : list({v_t}));
    });
    bindFormula(v_unitsOf, [=](Arguments args24) mutable -> V {
        V v_cut = args24[0];
        V v_maxU = fallback(args24[1], V(6));
        V v_minU = fallback(args24[2], V(1));
        V v_text = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k]));
        V v_key = ((((((v_text + L"\u0002"_v) + ([&](V t)->V{return bool(t) ? t : list({});})(v_cut[L"words"_k]).invoke(L"join"_k, {L"\u0001"_v})) + L"\u0002"_v) + v_maxU) + L":"_v) + v_minU);
        V v_w = v_unitCache.invoke(L"get"_k, {v_key});
        if(v_w){
            return v_w;
        }
        V v_lat = v_hasLatin({v_text});
        (v_w = (([&](V t)->V{return bool(t) ? v_cut[L"words"_k][L"length"_k] : t;})(v_cut[L"words"_k]) ? v_cut[L"words"_k] : (root[L"chunkText"_k] ? root[L"chunkText"_k]({v_text}) : v_text.invoke(L"split"_k, {regex(L"\\s+", L"")}))).invoke(L"map"_k, {formula([&](Arguments args25) mutable -> V {
            V v_s = args25[0];
            return string(v_s).invoke(L"trim"_k);
        })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}));
        if(V(v_strip({v_w.invoke(L"join"_k, {L""_v})}) != v_strip({v_text}))){
            (v_w = (root[L"chunkText"_k] ? root[L"chunkText"_k]({v_text}).invoke(L"map"_k, {formula([&](Arguments args26) mutable -> V {
                V v_s = args26[0];
                return string(v_s).invoke(L"trim"_k);
            })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}) : list({v_text.invoke(L"trim"_k)})));
        }
        if(V(!v_w[L"length"_k])){
            (v_w = list({([&](V t)->V{return bool(t) ? t : L"…"_v;})(v_text.invoke(L"trim"_k))}));
        }
        while(V(v_w[L"length"_k] > v_maxU)){
            verifyBudget();
            V v_bi = V(0);
            V v_bv = V(1000000000);
            for(V v_i = V(0); V(v_i < (v_w[L"length"_k] - V(1))); (v_i++)){
                verifyBudget();
                V v_v = (v_gcount({v_w[v_i]}) + v_gcount({v_w[(v_i + V(1))]}));
                if(V(v_v < v_bv)){
                    (v_bv = v_v);
                    (v_bi = v_i);
                }
            }
            v_w.invoke(L"splice"_k, {v_bi, V(2), ((v_w[v_bi] + (v_lat ? L" "_v : L""_v)) + v_w[(v_bi + V(1))])});
        }
        for(V v_g = V(0); ([&](V t)->V{return bool(t) ? V(v_w[L"length"_k] < v_minU) : t;})(V(v_g < V(8))); (v_g++)){
            verifyBudget();
            V v_bi = (-V(1));
            V v_bv = V(1);
            v_w.invoke(L"forEach"_k, {formula([&](Arguments args27) mutable -> V {
                V v_s = args27[0];
                V v_i = args27[1];
                V v_n = v_gcount({v_s});
                V v_ok = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_n >= V(2)) : t;})(V(!v_hasLatin({v_s})));})(regex(L"\\s", L"").invoke(L"test"_k, {v_s}));
                if(([&](V t)->V{return bool(t) ? V(v_n > v_bv) : t;})(v_ok)){
                    (v_bv = v_n);
                    (v_bi = v_i);
                }
                return {};
            })});
            if(V(v_bi < V(0))){
                break;
            }
            V v_parts = v_splitUnit({v_w[v_bi]});
            if(([&](V t)->V{return bool(t) ? t : V(!v_parts[V(1)]);})(([&](V t)->V{return bool(t) ? t : V(!v_parts[V(0)]);})(V(v_parts[L"length"_k] < V(2))))){
                break;
            }
            v_w.invoke(L"splice"_k, {v_bi, V(1), v_parts[V(0)], v_parts[V(1)]});
        }
        if(V(v_unitCache[L"size"_k] > V(400))){
            v_unitCache.invoke(L"clear"_k);
        }
        v_unitCache.invoke(L"set"_k, {v_key, v_w});
        return v_w;
    });
    V v_clockCache = cache();
    bindFormula(v_onsets, [=](Arguments args28) mutable -> V {
        V v_env = args28[0];
        V v_n = args28[1];
        V v_o = fallback(args28[2], record());
        V v_c = v_env[L"cut"_k];
        V v_m = v_clockCache.invoke(L"get"_k, {v_c});
        if(V(!v_m)){
            (v_m = cache());
            v_clockCache.invoke(L"set"_k, {v_c, v_m});
        }
        V v_frac = ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_o[L"frac"_k]);
        V v_gap = ([&](V t)->V{return bool(t) ? t : V(0.38);})(v_o[L"gap"_k]);
        V v_t0 = ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"t0"_k]);
        V v_key = ((((((v_n + L":"_v) + v_frac) + L":"_v) + v_gap) + L":"_v) + v_t0);
        V v_v = v_m.invoke(L"get"_k, {v_key});
        if(v_v){
            return v_v;
        }
        V v_dur = v_c[L"dur"_k];
        V v_last = maximum({V(0), minimum({(v_dur * v_frac), ((v_n - V(1)) * v_gap)})});
        (v_v = list({}));
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            v_v.invoke(L"push"_k, {(v_t0 + (V(v_n > V(1)) ? ((v_last * v_i) / (v_n - V(1))) : V(0)))});
        }
        V v_beats = ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"beats"_k] : t;})(v_env[L"plan"_k]));
        if(([&](V t)->V{return bool(t) ? V(v_n > V(1)) : t;})(v_beats[L"length"_k])){
            V v_pick = list({});
            V v_prev = v_t0;
            V sourceentry29 = v_beats;
            for(V entry29 : sourceentry29.each()){
                verifyBudget();
                V v_b = entry29;
                V v_r = (v_b - v_c[L"start"_k]);
                if(V(v_r <= (v_t0 + V(0.12)))){
                    continue;
                }
                if(V(v_r > (v_dur * V(0.72)))){
                    break;
                }
                if(V((v_r - v_prev) >= V(0.2))){
                    v_pick.invoke(L"push"_k, {v_r});
                    (v_prev = v_r);
                }
                if(V(v_pick[L"length"_k] >= (v_n - V(1)))){
                    break;
                }
            }
            if(([&](V t)->V{return bool(t) ? V(v_pick[(v_n - V(2))] <= maximum({(v_last * V(1.35)), (v_dur * V(0.55))})) : t;})(V(v_pick[L"length"_k] >= (v_n - V(1))))){
                (v_v = list({v_t0}).invoke(L"concat"_k, {v_pick}));
            }
        }
        v_m.invoke(L"set"_k, {v_key, v_v});
        return v_v;
    });
    V v_curIdx = formula([=](Arguments args30) mutable -> V {
        V v_ts = args30[0];
        V v_t = args30[1];
        V v_k = (-V(1));
        for(V v_i = V(0); V(v_i < v_ts[L"length"_k]); (v_i++)){
            verifyBudget();
            if(V(v_t >= v_ts[v_i])){
                (v_k = v_i);
            }
        }
        return v_k;
    });
    bindFormula(v_partitions, [=](Arguments args31) mutable -> V {
        V v_n = args31[0];
        V v_L = args31[1];
        V v_out = list({});
        auto* state_v_rec_1 = pool->make(V{});
        (*state_v_rec_1) = formula([=](Arguments args32) mutable -> V {
            V v_start = args32[0];
            V v_left = args32[1];
            V v_acc = args32[2];
            if(V(v_left == V(1))){
                v_out.invoke(L"push"_k, {v_acc.invoke(L"concat"_k, {list({list({v_start, v_n})})})});
                return V{};
            }
            for(V v_e = (v_start + V(1)); V(v_e <= ((v_n - v_left) + V(1))); (v_e++)){
                verifyBudget();
                (*state_v_rec_1)({v_e, (v_left - V(1)), v_acc.invoke(L"concat"_k, {list({list({v_start, v_e})})})});
            }
            return {};
        });
        if(([&](V t)->V{return bool(t) ? V(v_L <= v_n) : t;})(V(v_L >= V(1)))){
            (*state_v_rec_1)({V(0), v_L, list({})});
        }
        return v_out;
    });
    bindFormula(v_flowUnits, [=](Arguments args33) mutable -> V {
        V v_units = args33[0];
        V v_font = args33[1];
        V v_maxW = args33[2];
        V v_maxH = args33[3];
        V v_o = fallback(args33[4], record());
        V v_lat = v_units.invoke(L"some"_k, {v_hasLatin});
        V v_sp = (V((v_o[L"sp"_k]).present()) ? v_o[L"sp"_k] : (v_lat ? V(0.32) : V(0.08)));
        V v_lead = ([&](V t)->V{return bool(t) ? t : V(1.22);})(v_o[L"lead"_k]);
        V v_track = ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"track"_k]);
        V v_ws = v_units.invoke(L"map"_k, {formula([&](Arguments args34) mutable -> V {
            V v_t = args34[0];
            return v_em({v_t, v_font, record({{L"track"_k, v_track}})});
        })});
        V v_n = v_units[L"length"_k];
        V v_best = V(nullptr);
        for(V v_L = V(1); V(v_L <= minimum({v_n, ([&](V t)->V{return bool(t) ? t : V(4);})(v_o[L"maxLines"_k])})); (v_L++)){
            verifyBudget();
            V v_bp = V(nullptr);
            V v_bw = V(1000000000);
            V sourceentry35 = v_partitions({v_n, v_L}).invoke(L"slice"_k, {V(0), V(80)});
            for(V entry35 : sourceentry35.each()){
                verifyBudget();
                V v_pt = entry35;
                V v_lw = v_pt.invoke(L"map"_k, {formula([&](Arguments args36) mutable -> V {
                    V item37 = args36[0];
                    V v_a = item37[0u];
                    V v_b = item37[1u];
                    V v_w = V(0);
                    for(V v_i = v_a; V(v_i < v_b); (v_i++)){
                        verifyBudget();
                        (v_w += (v_ws[v_i] + (V(v_i > v_a) ? v_sp : V(0))));
                    }
                    return v_w;
                })});
                V v_mw = maximum(flatten({v_lw}).items());
                if(V(v_mw < v_bw)){
                    (v_bw = v_mw);
                    (v_bp = record({{L"pt"_k, v_pt}, {L"lw"_k, v_lw}}));
                }
            }
            if(V(!v_bp)){
                continue;
            }
            V v_size = minimum({(v_maxW / v_bw), (v_maxH / ((v_L * v_lead) - (v_lead - V(1)))), ([&](V t)->V{return bool(t) ? t : V(1000000000);})(v_o[L"maxSize"_k])});
            if(([&](V t)->V{return bool(t) ? t : V(v_size > (v_best[L"size"_k] * ([&](V t)->V{return bool(t) ? t : V(1.1);})(v_o[L"lineBonus"_k])));})(V(!v_best))){
                (v_best = record({{L"size"_k, v_size}, {L"L"_k, v_L}, {L"pt"_k, v_bp[L"pt"_k]}, {L"lw"_k, v_bp[L"lw"_k]}}));
            }
        }
        V v_size = v_best[L"size"_k];
        V v_pos = array(v_n);
        v_best[L"pt"_k].invoke(L"forEach"_k, {formula([&](Arguments args38) mutable -> V {
            V item39 = args38[0];
            V v_a = item39[0u];
            V v_b = item39[1u];
            V v_li = args38[1];
            V v_y = (((v_li - ((v_best[L"L"_k] - V(1)) / V(2))) * v_lead) * v_size);
            V v_x = (((-v_best[L"lw"_k][v_li]) * v_size) / V(2));
            for(V v_i = v_a; V(v_i < v_b); (v_i++)){
                verifyBudget();
                V v_w = (v_ws[v_i] * v_size);
                (v_pos.at(v_i) = record({{L"x"_k, (v_x + (v_w / V(2)))}, {L"y"_k, v_y}, {L"w"_k, v_w}, {L"li"_k, v_li}}));
                (v_x += (v_w + (v_sp * v_size)));
            }
            return {};
        })});
        return record({{L"size"_k, v_size}, {L"pos"_k, v_pos}, {L"L"_k, v_best[L"L"_k]}, {L"w"_k, (maximum(flatten({v_best[L"lw"_k]}).items()) * v_size)}, {L"h"_k, (((v_best[L"L"_k] * v_lead) - (v_lead - V(1))) * v_size)}, {L"ws"_k, v_ws}});
    });
    v_reg({L"knSlamStack"_v, record({
        {L"name"_k, L"積み上げ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"justified"_v},
        {L"fits"_k, formula([=](Arguments args40) mutable -> V {
            V v_n = args40[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"blur"_k, V(0.7)}, {L"pop"_k, V(0.8)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args41) mutable -> V {
            V v_rng = args41[0];
            V v_cut = args41[1];
            V v_st = args41[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"align"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"center"_v, L"left"_v, L"right"_v})})}, {L"from"_k, v_rng.invoke(L"pick"_k, {list({L"scale"_v, L"scale"_v, L"drop"_v, L"side"_v})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"tilt"_k, (v_rng.invoke(L"chance"_k, {V(0.35)}) ? ([&]()->V{V before8031=v_rng.invoke(L"range"_k, {V(2), V(4)});return before8031 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}()) : V(0))}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.55)})}});
        })},
        {L"render"_k, formula([=](Arguments args42) mutable -> V {
            V v_env = args42[0];
            V item43 = v_env;
            V v_W = item43[L"W"_k];
            V v_H = item43[L"H"_k];
            V v_sc = item43[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_units = v_unitsOf({v_c, (v_isPort({v_env}) ? V(6) : V(5)), V(2)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.42)}, {L"gap"_k, V(0.32)}})});
            V v_ms = v_units.invoke(L"map"_k, {formula([&](Arguments args44) mutable -> V {
                V v_t = args44[0];
                return v_em({v_t, v_Pm[L"font"_k], record({{L"track"_k, V(0.02)}})});
            })});
            V v_maxW = (v_W * (v_Pm[L"tilt"_k] ? V(0.8) : V(0.86)));
            V v_Hb = (v_H * (v_isPort({v_env}) ? V(0.66) : V(0.8)));
            V v_cap = minimum({(v_H * V(0.34)), (v_W * V(0.44))});
            V v_gap = V(0.08);
            V v_lay = formula([=](Arguments args45) mutable -> V {
                V v_k = args45[0];
                V v_w = v_maxW;
                V v_sizes = list({});
                for(V v_q = V(0); V(v_q < V(5)); (v_q++)){
                    verifyBudget();
                    (v_sizes = v_ms.invoke(L"slice"_k, {V(0), v_k}).invoke(L"map"_k, {formula([&](Arguments args46) mutable -> V {
                        V v_m = args46[0];
                        return minimum({(v_w / v_m), v_cap});
                    })}));
                    V v_lo = (minimum(flatten({v_sizes}).items()) * V(2.2));
                    (v_sizes = v_sizes.invoke(L"map"_k, {formula([&](Arguments args47) mutable -> V {
                        V v_s = args47[0];
                        return minimum({v_s, v_lo});
                    })}));
                    V v_S = (v_sizes.invoke(L"reduce"_k, {formula([&](Arguments args48) mutable -> V {
                        V v_a = args48[0];
                        V v_b = args48[1];
                        return (v_a + v_b);
                    }), V(0)}) + ((v_gap * v_sizes[V(0)]) * (v_k - V(1))));
                    if(V(v_S <= v_Hb)){
                        break;
                    }
                    (v_w *= (v_Hb / v_S));
                }
                V v_g = (v_gap * v_sizes[V(0)]);
                V v_tot = (v_sizes.invoke(L"reduce"_k, {formula([&](Arguments args49) mutable -> V {
                    V v_a = args49[0];
                    V v_b = args49[1];
                    return (v_a + v_b);
                }), V(0)}) + (v_g * (v_k - V(1))));
                V v_y = ((-v_tot) / V(2));
                V v_ys = list({});
                v_sizes.invoke(L"forEach"_k, {formula([&](Arguments args50) mutable -> V {
                    V v_s = args50[0];
                    v_ys.invoke(L"push"_k, {(v_y + (v_s / V(2)))});
                    (v_y += (v_s + v_g));
                    return {};
                })});
                V v_sw = maximum(flatten({v_sizes.invoke(L"map"_k, {formula([&](Arguments args51) mutable -> V {
                    V v_s = args51[0];
                    V v_i = args51[1];
                    return (v_s * v_ms[v_i]);
                })})}).items());
                return record({{L"sizes"_k, v_sizes}, {L"ys"_k, v_ys}, {L"sw"_k, v_sw}});
            });
            V v_k = (v_curIdx({v_ts, v_lt}) + V(1));
            if(V(v_k <= V(0))){
                return V(nullptr);
            }
            V v_A = v_lay({v_k});
            V v_B = (V(v_k > V(1)) ? v_lay({(v_k - V(1))}) : v_A);
            V v_e = v_E[L"outExpo"_k]({v_clamp({((v_lt - v_ts[(v_k - V(1))]) / V(0.34))})});
            V v_sw = v_lerp({v_B[L"sw"_k], v_A[L"sw"_k], v_e});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_al = v_Pm[L"align"_k];
            V v_out = v_tout({v_env});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < v_k); (v_i++)){
                verifyBudget();
                V v_fresh = V(v_i == (v_k - V(1)));
                V v_size = (v_fresh ? v_A[L"sizes"_k][v_i] : v_lerp({v_B[L"sizes"_k][v_i], v_A[L"sizes"_k][v_i], v_e}));
                V v_y = (v_fresh ? v_A[L"ys"_k][v_i] : v_lerp({v_B[L"ys"_k][v_i], v_A[L"ys"_k][v_i], v_e}));
                V v_x = (V(v_al == L"left"_v) ? ((-v_sw) / V(2)) : (V(v_al == L"right"_v) ? (v_sw / V(2)) : V(0)));
                V v_rot = V(0);
                V v_alpha = V(1);
                V v_q = ((v_lt - v_ts[v_i]) / V(0.24));
                if(V(v_q < V(1))){
                    V v_f = (V(1) - v_E[L"outExpo"_k]({v_clamp({v_q})}));
                    if(V(v_Pm[L"from"_k] == L"scale"_v)){
                        (v_size *= (V(1) + (V(1.6) * v_f)));
                        (v_alpha = v_clamp({(v_q * V(5))}));
                        (v_rot = ((v_f * V(8)) * ((v_i % V(2)) ? V(1) : (-V(1)))));
                    }else{
                        if(V(v_Pm[L"from"_k] == L"drop"_v)){
                            (v_y -= ((v_H * V(0.7)) * V(std::pow(((V(1) - v_clamp({v_q}))).number(), (V(2)).number()))));
                        }else{
                            (v_x += (((((v_i % V(2)) ? V(1) : (-V(1))) * v_W) * V(0.9)) * v_f));
                        }
                    }
                }
                V v_land = ((v_lt - v_ts[(v_k - V(1))]) - V(0.12));
                if(([&](V t)->V{return bool(t) ? V(v_land > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_k > V(1)) : t;})(V(!v_fresh)))){
                    (v_y += (((v_A[L"sizes"_k][(v_k - V(1))] * V(0.07)) * v_sprg({v_land, V(9), V(26)})) * (V(v_land < V(0.6)) ? V(1) : V(0))));
                }
                V v_px = (v_cx + v_x);
                V v_py = (v_cy + v_y);
                if(v_Pm[L"tilt"_k]){
                    V v_r = v_rotV({v_x, v_y, v_Pm[L"tilt"_k]});
                    (v_px = (v_cx + v_r[V(0)]));
                    (v_py = (v_cy + v_r[V(1)]));
                    (v_rot += v_Pm[L"tilt"_k]);
                }
                V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_px}, {L"y"_k, v_py}, {L"align"_k, (V(v_al == L"left"_v) ? L"left"_v : (V(v_al == L"right"_v) ? L"right"_v : L"center"_v))}, {L"track"_k, V(0.02)}, {L"rot"_k, v_rot}, {L"alpha"_k, v_alpha}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_i == (v_Pm[L"acc"_k] % v_n)) : t;})(V(v_n > V(1))) ? v_accOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}});
                V v_r = root[L"mainDraw"_k]({v_env, v_it});
                (v_bb = v_UB({v_bb, v_r}));
                if(([&](V t)->V{return bool(t) ? V(v_i < (v_k - V(1))) : t;})(([&](V t)->V{return bool(t) ? V(!v_Pm[L"tilt"_k]) : t;})(([&](V t)->V{return bool(t) ? v_r : t;})(v_Pm[L"rule"_k])))){
                    V v_lw = maximum({V(1.5), (v_u * V(0.003))});
                    V v_gy = ((v_py + (v_size * V(0.5))) + ((v_A[L"sizes"_k][V(0)] * v_gap) * V(0.5)));
                    V v_w0 = (V(v_al == L"left"_v) ? (v_cx - (v_sw / V(2))) : (V(v_al == L"right"_v) ? ((v_cx + (v_sw / V(2))) - v_sw) : (v_cx - (v_sw / V(2)))));
                    V v_re = (v_E[L"outExpo"_k]({v_clamp({(((v_lt - v_ts[(v_i + V(1))]) - V(0.05)) / V(0.35))})}) * v_out);
                    if(V(v_re > V(0))){
                        v_env.invoke(L"line"_k, {list({list({v_w0, v_gy}), list({(v_w0 + (v_sw * v_re)), v_gy})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                    }
                }
            }
            return v_bb;
        })}
    }), v_P});
    v_reg({L"knQuarterTurn"_v, record({
        {L"name"_k, L"直角ターン"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"sideways"_v},
        {L"portrait"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args52) mutable -> V {
            V v_n = args52[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"pop"_k, V(0.8)}, {L"blur"_k, V(0.8)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args53) mutable -> V {
            V v_rng = args53[0];
            V v_cut = args53[1];
            V v_st = args53[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"sgn"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"end"_k, L"all"_v}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"joint"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args54) mutable -> V {
            V v_env = args54[0];
            V item55 = v_env;
            V v_W = item55[L"W"_k];
            V v_H = item55[L"H"_k];
            V v_sc = item55[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_units = v_unitsOf({v_c, V(4), V(2)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.46)}, {L"gap"_k, V(0.5)}})});
            V v_L = v_units.invoke(L"map"_k, {formula([&](Arguments args56) mutable -> V {
                V v_t = args56[0];
                return v_em({v_t, v_Pm[L"font"_k], record({{L"track"_k, V(0.03)}})});
            })});
            V v_lastAdv = v_units.invoke(L"map"_k, {formula([&](Arguments args57) mutable -> V {
                V v_t = args57[0];
                V v_ch = ([&](V t)->V{return bool(t) ? t : L"字"_v;})(flatten({v_t.invoke(L"trim"_k)}).invoke(L"pop"_k));
                return root[L"metrics"_k].invoke(L"adv"_k, {v_Pm[L"font"_k], v_ch});
            })});
            V v_ch = list({});
            V v_sx0 = V(0);
            V v_sy0 = V(0);
            V v_a = V(0);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                if(V(v_i > V(0))){
                    V v_pd = v_rotV({V(1), V(0), v_a});
                    V v_na = (v_a + ((V(90) * v_Pm[L"sgn"_k]) * ((v_i % V(2)) ? V(1) : (-V(1)))));
                    V v_nd = v_rotV({V(1), V(0), v_na});
                    V v_pe = v_ch[(v_i - V(1))];
                    (v_sx0 = ((v_pe[L"ex"_k] - ((v_pd[V(0)] * v_lastAdv[(v_i - V(1))]) * V(0.5))) + (v_nd[V(0)] * V(0.62))));
                    (v_sy0 = ((v_pe[L"ey"_k] - ((v_pd[V(1)] * v_lastAdv[(v_i - V(1))]) * V(0.5))) + (v_nd[V(1)] * V(0.62))));
                    (v_a = v_na);
                }
                V v_d = v_rotV({V(1), V(0), v_a});
                v_ch.invoke(L"push"_k, {record({{L"a"_k, v_a}, {L"cx"_k, (v_sx0 + ((v_d[V(0)] * v_L[v_i]) / V(2)))}, {L"cy"_k, (v_sy0 + ((v_d[V(1)] * v_L[v_i]) / V(2)))}, {L"ex"_k, (v_sx0 + (v_d[V(0)] * v_L[v_i]))}, {L"ey"_k, (v_sy0 + (v_d[V(1)] * v_L[v_i]))}})});
            }
            V v_zW = formula([=](Arguments args58) mutable -> V {
                V v_i = args58[0];
                return minimum({((v_W * V(0.76)) / v_L[v_i]), (v_H * V(0.3)), (v_W * V(0.42))});
            });
            V v_cams = v_ch.invoke(L"map"_k, {formula([&](Arguments args59) mutable -> V {
                V v_g = args59[0];
                V v_i = args59[1];
                return record({{L"r"_k, (-v_g[L"a"_k])}, {L"x"_k, v_g[L"cx"_k]}, {L"y"_k, v_g[L"cy"_k]}, {L"z"_k, v_zW({v_i})}});
            })});
            V v_x0 = V(1000000000);
            V v_y0 = V(1000000000);
            V v_x1 = (-V(1000000000));
            V v_y1 = (-V(1000000000));
            v_ch.invoke(L"forEach"_k, {formula([&](Arguments args60) mutable -> V {
                V v_g = args60[0];
                V v_i = args60[1];
                V v_hw = (v_L[v_i] / V(2));
                V v_hh = V(0.55);
                V v_v = V(V(std::abs(((v_g[L"a"_k] % V(180))).number())) > V(45));
                V v_w2 = (v_v ? v_hh : v_hw);
                V v_h2 = (v_v ? v_hw : v_hh);
                (v_x0 = minimum({v_x0, (v_g[L"cx"_k] - v_w2)}));
                (v_x1 = maximum({v_x1, (v_g[L"cx"_k] + v_w2)}));
                (v_y0 = minimum({v_y0, (v_g[L"cy"_k] - v_h2)}));
                (v_y1 = maximum({v_y1, (v_g[L"cy"_k] + v_h2)}));
                return {};
            })});
            V v_ov = record({{L"r"_k, V(0)}, {L"x"_k, ((v_x0 + v_x1) / V(2))}, {L"y"_k, ((v_y0 + v_y1) / V(2))}, {L"z"_k, minimum({((v_W * V(0.84)) / (v_x1 - v_x0)), ((v_H * V(0.78)) / (v_y1 - v_y0)), (v_H * V(0.3))})}});
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_tOv = minimum({(v_ts[(v_n - V(1))] + V(0.62)), maximum({(v_ts[(v_n - V(1))] + V(0.3)), ((v_c[L"dur"_k] - v_c[L"outDur"_k]) - V(0.55))})});
            V v_useOv = V(v_Pm[L"end"_k] != L"last"_v);
            V v_A = v_cams[maximum({V(0), (v_k - V(1))})];
            V v_B = v_cams[v_k];
            V v_e = (V(v_k > V(0)) ? v_E[L"inOutCubic"_k]({v_clamp({((v_lt - v_ts[v_k]) / V(0.36))})}) : V(1));
            if(([&](V t)->V{return bool(t) ? V(v_lt >= v_tOv) : t;})(v_useOv)){
                (v_A = v_cams[(v_n - V(1))]);
                (v_B = v_ov);
                (v_e = v_E[L"inOutCubic"_k]({v_clamp({((v_lt - v_tOv) / V(0.5))})}));
            }
            V v_dip = (V(1) - ((V(0.22) * v_bellK({v_e})) * (V(v_A == v_B) ? V(0) : V(1))));
            V v_cam = record({{L"r"_k, v_lerp({v_A[L"r"_k], v_B[L"r"_k], v_e})}, {L"x"_k, v_lerp({v_A[L"x"_k], v_B[L"x"_k], v_e})}, {L"y"_k, v_lerp({v_A[L"y"_k], v_B[L"y"_k], v_e})}, {L"z"_k, (V(std::exp((v_lerp({V(std::log((v_A[L"z"_k]).number())), V(std::log((v_B[L"z"_k]).number())), v_e})).number())) * v_dip)}});
            V v_bb = V(nullptr);
            V v_out = v_tout({v_env});
            for(V v_i = V(0); V(v_i <= v_k); (v_i++)){
                verifyBudget();
                V v_g = v_ch[v_i];
                V item61 = v_rotV({(v_g[L"cx"_k] - v_cam[L"x"_k]), (v_g[L"cy"_k] - v_cam[L"y"_k]), v_cam[L"r"_k]});
                V v_dx = item61[0u];
                V v_dy = item61[1u];
                V v_q = v_clamp({((v_lt - v_ts[v_i]) / V(0.22))});
                V v_pop = (V(v_i == V(0)) ? V(1) : v_lerp({V(0.3), V(1), v_E[L"outBack"_k]({v_q, V(2.2)})}));
                V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_cam[L"z"_k] * v_pop)}, {L"x"_k, ((v_W / V(2)) + (v_dx * v_cam[L"z"_k]))}, {L"y"_k, ((v_H / V(2)) + (v_dy * v_cam[L"z"_k]))}, {L"rot"_k, (v_g[L"a"_k] + v_cam[L"r"_k])}, {L"track"_k, V(0.03)}, {L"color"_k, (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accOn({v_sc}) : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}, {L"alpha"_k, (V(v_i == V(0)) ? V(1) : v_clamp({(v_q * V(4))}))}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                if(([&](V t)->V{return bool(t) ? V(v_i > V(0)) : t;})(v_Pm[L"joint"_k])){
                    V v_pg = v_ch[(v_i - V(1))];
                    V v_pd = v_rotV({V(1), V(0), v_pg[L"a"_k]});
                    V v_jx = (v_pg[L"ex"_k] + (v_pd[V(0)] * V(0.35)));
                    V v_jy = (v_pg[L"ey"_k] + (v_pd[V(1)] * V(0.35)));
                    V item62 = v_rotV({(v_jx - v_cam[L"x"_k]), (v_jy - v_cam[L"y"_k]), v_cam[L"r"_k]});
                    V v_ex = item62[0u];
                    V v_ey = item62[1u];
                    V v_s = (((v_cam[L"z"_k] * V(0.16)) * v_E[L"outBack"_k]({v_clamp({(v_q * V(1.3))}), V(2)})) * v_out);
                    if(V(v_s > V(0.5))){
                        V v_ctx = v_env[L"ctx"_k];
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {((v_W / V(2)) + (v_ex * v_cam[L"z"_k])), ((v_H / V(2)) + (v_ey * v_cam[L"z"_k]))});
                        v_ctx.invoke(L"rotate"_k, {((v_cam[L"r"_k] + V(45)) * v_DEG)});
                        v_env.invoke(L"rect"_k, {((-v_s) / V(2)), ((-v_s) / V(2)), v_s, v_s, v_sc[L"accent"_k], V(1), V(false)});
                        v_ctx.invoke(L"restore"_k);
                    }
                }
            }
            if(([&](V t)->V{return bool(t) ? v_u : t;})(v_bb)){
                return v_bb;
            }
            return v_box({(v_W * V(0.3)), (v_H * V(0.4)), (v_W * V(0.7)), (v_H * V(0.6))});
        })}
    }), v_P});
    v_reg({L"knSwapCenter"_v, record({
        {L"name"_k, L"入れ替わり"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slotMachine"_v},
        {L"fits"_k, formula([=](Arguments args63) mutable -> V {
            V v_n = args63[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"pop"_k, V(0.7)}, {L"blur"_k, V(0.8)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args64) mutable -> V {
            V v_rng = args64[0];
            V v_cut = args64[1];
            V v_st = args64[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"fontL"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"roll"_v, L"punch"_v, L"slide"_v, L"roll"_v})})}, {L"ticks"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V item66 = v_env;
            V v_W = item66[L"W"_k];
            V v_H = item66[L"H"_k];
            V v_sc = item66[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_unitsOf({v_c, V(6), V(2)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.4)}, {L"gap"_k, V(0.36)}})});
            V v_big = v_units.invoke(L"map"_k, {formula([&](Arguments args67) mutable -> V {
                V v_t = args67[0];
                return minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * V(0.4)), record({{L"track"_k, V(0.02)}})}), (v_H * V(0.34)), (v_W * V(0.6))});
            })});
            V v_F = v_flowUnits({v_units, v_Pm[L"fontL"_k], (v_W * V(0.84)), (v_H * (v_port ? V(0.46) : V(0.34))), record({{L"maxSize"_k, (v_H * (v_port ? V(0.13) : V(0.2)))}, {L"track"_k, V(0.03)}})});
            V v_tR = (v_ts[(v_n - V(1))] + V(0.5));
            V v_lim = ((v_c[L"dur"_k] - v_c[L"outDur"_k]) - V(0.4));
            if(V(v_tR > v_lim)){
                (v_tR = maximum({(v_ts[(v_n - V(1))] + V(0.18)), v_lim}));
            }
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_out = v_tout({v_env});
            auto* state_v_bb_2 = pool->make(V{});
            (*state_v_bb_2) = V(nullptr);
            V v_accC = v_accOn({v_sc});
            if(V(v_lt < v_tR)){
                V v_e = (V(v_k > V(0)) ? v_E[L"outExpo"_k]({v_clamp({((v_lt - v_ts[v_k]) / V(0.26))})}) : V(1));
                V v_draw = formula([=](Arguments args68) mutable -> V {
                    V v_i = args68[0];
                    V v_q = args68[1];
                    V v_old = args68[2];
                    V v_s0 = v_big[v_i];
                    V v_x = v_cx;
                    V v_y = v_cy;
                    V v_size = v_s0;
                    V v_sy = V(1);
                    V v_alpha = V(1);
                    if(V(v_Pm[L"mode"_k] == L"roll"_v)){
                        V v_d = ((v_s0 * V(1.05)) * (v_old ? (-v_q) : (V(1) - v_q)));
                        (v_y += v_d);
                        (v_sy = (v_old ? (V(1) - v_q) : v_q));
                    }else{
                        if(V(v_Pm[L"mode"_k] == L"punch"_v)){
                            (v_size = (v_s0 * (v_old ? v_lerp({V(1), V(0.45), v_q}) : v_lerp({V(1.9), V(1), v_q}))));
                            (v_alpha = (v_old ? (V(1) - v_q) : v_clamp({(v_q * V(3))})));
                        }else{
                            (v_x += (((v_old ? (-v_q) : (V(1) - v_E[L"outBack"_k]({v_q, V(1.3)}))) * v_W) * V(0.7)));
                            (v_alpha = (v_old ? (V(1) - (v_q * v_q)) : V(1)));
                        }
                    }
                    if(([&](V t)->V{return bool(t) ? t : V(v_alpha < V(0.01));})(V(v_sy < V(0.02)))){
                        return V{};
                    }
                    V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"sy"_k, v_sy}, {L"track"_k, V(0.02)}, {L"alpha"_k, v_alpha}, {L"color"_k, (([&](V t)->V{return bool(t) ? (v_i % V(2)) : t;})(v_Pm[L"acc"_k]) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}, {L"noHold"_k, v_old}});
                    ((*state_v_bb_2) = v_UB({(*state_v_bb_2), root[L"mainDraw"_k]({v_env, v_it})}));
                    return {};
                });
                if(([&](V t)->V{return bool(t) ? V(v_e < V(1)) : t;})(V(v_k > V(0)))){
                    v_draw({(v_k - V(1)), v_e, V(true)});
                }
                v_draw({v_k, v_e, V(false)});
                if(([&](V t)->V{return bool(t) ? V(v_n > V(1)) : t;})(v_Pm[L"ticks"_k])){
                    V v_tw = (v_u * V(0.035));
                    V v_th = maximum({V(3), (v_u * V(0.006))});
                    V v_gx = (v_tw * V(1.5));
                    V v_y = minimum({(v_H * V(0.9)), ((v_cy + (v_big[v_k] * V(0.5))) + (v_u * V(0.08)))});
                    for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                        verifyBudget();
                        V v_x = ((v_cx + ((v_i - ((v_n - V(1)) / V(2))) * v_gx)) - (v_tw / V(2)));
                        V v_on = V(v_i <= v_k);
                        v_env.invoke(L"rect"_k, {v_x, v_y, v_tw, v_th, (v_on ? v_accC : v_sc[L"sub"_k]), (((v_on ? V(1) : V(0.4)) * v_out) * v_clamp({(v_lt / V(0.2))})), V(false)});
                    }
                }
                return (*state_v_bb_2);
            }
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_last = V(v_i == (v_n - V(1)));
                V v_q = v_E[L"outExpo"_k]({v_clamp({(((v_lt - v_tR) - (v_last ? V(0) : (V(0.05) + (v_i * V(0.035))))) / V(0.42))})});
                V v_p = v_F[L"pos"_k][v_i];
                V v_size = (v_last ? v_lerp({v_big[v_i], v_F[L"size"_k], v_q}) : (v_F[L"size"_k] * v_lerp({V(0.3), V(1), v_q})));
                V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, (v_last ? (V(v_q > V(0.5)) ? v_Pm[L"fontL"_k] : v_Pm[L"font"_k]) : v_Pm[L"fontL"_k])}, {L"size"_k, v_size}, {L"x"_k, v_lerp({v_cx, (v_cx + v_p[L"x"_k]), v_q})}, {L"y"_k, v_lerp({v_cy, (v_cy + v_p[L"y"_k]), v_q})}, {L"track"_k, (v_last ? v_lerp({V(0.02), V(0.03), v_q}) : V(0.03))}, {L"alpha"_k, (v_last ? V(1) : v_clamp({(v_q * V(2.5))}))}, {L"color"_k, (([&](V t)->V{return bool(t) ? (v_i % V(2)) : t;})(v_Pm[L"acc"_k]) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, (v_last ? v_miAt({v_env, v_ts[v_i]}) : v_miAt({v_env, v_tR}))}});
                ((*state_v_bb_2) = v_UB({(*state_v_bb_2), root[L"mainDraw"_k]({v_env, v_it})}));
            }
            return (*state_v_bb_2);
        })}
    }), v_P});
    v_reg({L"knZoomDive"_v, record({
        {L"name"_k, L"文字へ潜る"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"zoomRepeat"_v},
        {L"fits"_k, formula([=](Arguments args69) mutable -> V {
            V v_n = args69[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"blur"_k, V(0.8)}, {L"pop"_k, V(0.5)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args70) mutable -> V {
            V v_rng = args70[0];
            V v_cut = args70[1];
            V v_st = args70[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"cap"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args71) mutable -> V {
            V v_env = args71[0];
            V item72 = v_env;
            V v_W = item72[L"W"_k];
            V v_H = item72[L"H"_k];
            V v_sc = item72[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_units = v_unitsOf({v_c, V(5), V(2)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.5)}, {L"gap"_k, V(0.55)}})});
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_size = formula([=](Arguments args73) mutable -> V {
                V v_i = args73[0];
                return minimum({root[L"fitSize"_k]({v_units[v_i], v_Pm[L"font"_k], (v_W * V(0.78)), (v_H * V(0.4)), record({{L"track"_k, V(0.02)}})}), (v_H * V(0.34)), (v_W * V(0.6))});
            });
            V v_focus = formula([=](Arguments args74) mutable -> V {
                V v_i = args74[0];
                V v_lay = root[L"layoutText"_k]({record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(1)}, {L"track"_k, V(0.02)}})});
                V v_gs = v_lay.invoke(L"filter"_k, {formula([&](Arguments args75) mutable -> V {
                    V v_g = args75[0];
                    return v_g[L"ch"_k].invoke(L"trim"_k);
                })});
                V v_g = ([&](V t)->V{return bool(t) ? t : record({{L"x"_k, V(0)}, {L"y"_k, V(0)}});})(([&](V t)->V{return bool(t) ? t : v_gs[V(std::floor(((v_gs[L"length"_k] / V(2))).number()))];})(v_gs.invoke(L"find"_k, {formula([&](Arguments args76) mutable -> V {
                    V v_q = args76[0];
                    return root[L"isKanji"_k]({v_q[L"ch"_k]});
                })})));
                return list({v_g[L"x"_k], v_g[L"y"_k]});
            });
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_accC = v_accOn({v_sc});
            V v_bb = V(nullptr);
            V v_T = V(0.42);
            if(V(v_k > V(0))){
                V v_e = v_clamp({((v_lt - v_ts[v_k]) / v_T)});
                if(V(v_e < V(1))){
                    V v_i = (v_k - V(1));
                    V v_s0 = v_size({v_i});
                    V item77 = v_focus({v_i});
                    V v_fx = item77[0u];
                    V v_fy = item77[1u];
                    V v_px = v_lerp({(v_cx + (v_fx * v_s0)), v_cx, v_E[L"inOutCubic"_k]({v_e})});
                    V v_py = v_lerp({(v_cy + (v_fy * v_s0)), v_cy, v_E[L"inOutCubic"_k]({v_e})});
                    V v_s = V(std::exp(((V(std::pow((v_e).number(), (V(1.6)).number())) * V(std::log((V(36)).number())))).number()));
                    V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_s0 * v_s)}, {L"x"_k, (v_px - ((v_fx * v_s0) * v_s))}, {L"y"_k, (v_py - ((v_fy * v_s0) * v_s))}, {L"track"_k, V(0.02)}, {L"alpha"_k, (V(1) - root[L"smooth"_k]({V(0.55), V(1), v_e}))}, {L"color"_k, (([&](V t)->V{return bool(t) ? (v_i % V(2)) : t;})(v_Pm[L"acc"_k]) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}, {L"noHold"_k, V(true)}});
                    root[L"mainDraw"_k]({v_env, v_it});
                }
            }
            V v_s1 = v_size({v_k});
            V v_q = (V(v_k > V(0)) ? v_E[L"outExpo"_k]({v_clamp({(((v_lt - v_ts[v_k]) - (v_T * V(0.35))) / V(0.45))})}) : V(1));
            if(V(v_q > V(0.001))){
                V v_it = record({{L"text"_k, v_units[v_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_s1 * v_lerp({V(0.03), V(1), v_q}))}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"track"_k, V(0.02)}, {L"alpha"_k, v_clamp({(v_q * V(3))})}, {L"color"_k, (([&](V t)->V{return bool(t) ? (v_k % V(2)) : t;})(v_Pm[L"acc"_k]) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_k]})}});
                (v_bb = root[L"mainDraw"_k]({v_env, v_it}));
            }
            if(([&](V t)->V{return bool(t) ? v_bb : t;})(([&](V t)->V{return bool(t) ? V(v_k == (v_n - V(1))) : t;})(([&](V t)->V{return bool(t) ? V(v_n > V(1)) : t;})(v_Pm[L"cap"_k])))){
                V v_a = (v_E[L"outCubic"_k]({v_clamp({(((v_lt - v_ts[v_k]) - V(0.55)) / V(0.35))})}) * v_tout({v_env}));
                if(V(v_a > V(0.01))){
                    V v_t = v_flat({v_c[L"text"_k]});
                    V v_fs = minimum({root[L"clamp"_k]({(v_u * V(0.034)), V(14), V(40)}), root[L"fitSize"_k]({v_t, v_bodyF({v_env}), (v_W * V(0.8)), (v_H * V(0.1)), record({{L"track"_k, V(0.18)}})})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_t}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_fs}, {L"track"_k, V(0.18)}, {L"x"_k, v_cx}, {L"y"_k, minimum({(v_H * V(0.92)), (v_bb[L"y1"_k] + (v_fs * V(1.6)))})}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    V v_lw = maximum({V(1), (v_u * V(0.002))});
                    V v_w = (root[L"measure"_k]({record({{L"text"_k, v_t}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_fs}, {L"track"_k, V(0.18)}})})[L"w"_k] * v_a);
                    v_env.invoke(L"line"_k, {list({list({(v_cx - (v_w / V(2))), (minimum({(v_H * V(0.92)), (v_bb[L"y1"_k] + (v_fs * V(1.6)))}) - (v_fs * V(1.1)))}), list({(v_cx + (v_w / V(2))), (minimum({(v_H * V(0.92)), (v_bb[L"y1"_k] + (v_fs * V(1.6)))}) - (v_fs * V(1.1)))})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
                }
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_W * V(0.3)), (v_H * V(0.4)), (v_W * V(0.7)), (v_H * V(0.6))});})(v_bb);
        })}
    }), v_P});
    v_reg({L"knFlowSnap"_v, record({
        {L"name"_k, L"流れて整列"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"gridCells"_v},
        {L"fits"_k, formula([=](Arguments args78) mutable -> V {
            V v_n = args78[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(3)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"blur"_k, V(0.6)}, {L"pop"_k, V(0.6)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args79) mutable -> V {
            V v_rng = args79[0];
            V v_cut = args79[1];
            V v_st = args79[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.16)})}, {L"lam"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.7)})}, {L"grid"_k, v_rng.invoke(L"pick"_k, {list({L"cells"_v, L"cells"_v, L"rules"_v})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(15)})}});
        })},
        {L"render"_k, formula([=](Arguments args80) mutable -> V {
            V v_env = args80[0];
            V v_cy0=deferred();
            V item81 = v_env;
            V v_W = item81[L"W"_k];
            V v_H = item81[L"H"_k];
            V v_sc = item81[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_lat = v_hasLatin({v_c[L"text"_k]});
            V v_t0 = v_flat({v_c[L"text"_k]});
            V v_chars = flatten({v_t0});
            V v_n = v_chars[L"length"_k];
            V v_ft;
            V v_trk;
            if(v_lat){
                (v_ft = root[L"splitLines"_k]({v_t0, (v_port ? V(10) : V(18))}));
                (v_trk = V(0.02));
            }else{
                V v_m = flatten({v_t0})[L"length"_k];
                V v_c0 = maximum({V(2), minimum({(v_port ? V(4) : V(6)), V(std::ceil((V(std::sqrt(((v_m * (v_port ? V(0.7) : V(1.6)))).number()))).number()))})});
                V v_cols = V(std::ceil(((v_m / V(std::ceil(((v_m / v_c0)).number())))).number()));
                V v_rows = list({});
                for(V v_i = V(0); V(v_i < v_m); (v_i += v_cols)){
                    verifyBudget();
                    v_rows.invoke(L"push"_k, {v_chars.invoke(L"slice"_k, {v_i, (v_i + v_cols)}).invoke(L"join"_k, {L""_v})});
                }
                (v_ft = v_rows.invoke(L"join"_k, {L"\n"_v}));
                (v_trk = V(0.3));
            }
            V v_lead = (v_lat ? V(1.25) : V(1.3));
            V v_fsz = minimum({root[L"fitSize"_k]({v_ft, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * (v_port ? V(0.5) : V(0.62))), record({{L"track"_k, v_trk}, {L"lead"_k, v_lead}})}), (v_H * V(0.2))});
            V v_lay = root[L"layoutText"_k]({record({{L"text"_k, v_ft}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_fsz}, {L"track"_k, v_trk}, {L"lead"_k, v_lead}, {L"align"_k, (v_lat ? L"center"_v : L"left"_v)}})});
            V v_mm = record({{L"w"_k, v_lay[L"W"_k]}, {L"h"_k, v_lay[L"H"_k]}});
            V v_ox = ((v_W / V(2)) - (v_lat ? V(0) : (v_mm[L"w"_k] / V(2))));
            V v_oy = (v_H / V(2));
            V v_gl = v_lay.invoke(L"filter"_k, {formula([&](Arguments args82) mutable -> V {
                V v_g = args82[0];
                return V(v_g[L"ch"_k] != L"\n"_v);
            })});
            V v_tS = v_clamp({(v_c[L"dur"_k] * V(0.42)), V(0.45), V(1.5)});
            V v_advs = v_gl.invoke(L"map"_k, {formula([&](Arguments args83) mutable -> V {
                V v_g = args83[0];
                V v_i = args83[1];
                return ((root[L"metrics"_k].invoke(L"adv"_k, {v_Pm[L"font"_k], v_g[L"ch"_k]}) * V(1.08)) + (([&](V t)->V{return bool(t) ? V(v_g[L"li"_k] != v_gl[(v_i - V(1))][L"li"_k]) : t;})(V(v_i > V(0))) ? V(0.35) : V(0)));
            })});
            V v_totA = v_advs.invoke(L"reduce"_k, {formula([&](Arguments args84) mutable -> V {
                V v_a = args84[0];
                V v_b = args84[1];
                return (v_a + v_b);
            }), V(0)});
            V v_fs = minimum({(v_H * V(0.15)), ((v_W * V(0.95)) / maximum({V(4), v_totA}))});
            V v_offs = list({});
            v_advs.invoke(L"reduce"_k, {formula([&](Arguments args85) mutable -> V {
                V v_a = args85[0];
                V v_b = args85[1];
                V v_i = args85[2];
                (v_offs.at(v_i) = ((v_a + (v_b / V(2))) * v_fs));
                return (v_a + v_b);
            }), V(0)});
            V v_Xs = ((v_W / V(2)) - ((v_totA * v_fs) / V(2)));
            V v_X0 = (v_W + (v_fs * V(0.8)));
            V v_A = minimum({(v_H * v_Pm[L"amp"_k]), (v_W * V(0.16))});
            V v_lam = ((v_W * v_Pm[L"lam"_k]) * (v_port ? V(1.7) : V(1)));
            V v_flowAt = formula([=](Arguments args86) mutable -> V {
                V v_i = args86[0];
                V v_t = args86[1];
                V v_x = (v_lerp({v_X0, v_Xs, v_E[L"outCubic"_k]({v_clamp({(v_t / v_tS)})})}) + ([&](V t)->V{return bool(t) ? t : V(0);})(v_offs[v_i]));
                V v_y = v_cy0({v_x, v_t});
                V v_sl = ((v_cy0({(v_x + V(2)), v_t}) - v_cy0({(v_x - V(2)), v_t})) / V(4));
                return list({v_x, v_y, (V(std::atan((v_sl).number())) / v_DEG)});
            });
            bindFormula(v_cy0, [=](Arguments args87) mutable -> V {
                V v_x = args87[0];
                V v_t = args87[1];
                return ((v_H / V(2)) + (v_A * V(std::sin(((((v_x / v_lam) * v_TAU) + (v_t * V(3.2)))).number()))));
            });
            V v_tf = minimum({v_lt, v_tS});
            V v_bb = V(nullptr);
            V v_out = v_tout({v_env});
            V v_accC = v_accOn({v_sc});
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args88) mutable -> V {
                V v_g = args88[0];
                V v_i = args88[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                    return V{};
                }
                V item89 = v_flowAt({v_i, v_tf});
                V v_fx = item89[0u];
                V v_fy = item89[1u];
                V v_fr = item89[2u];
                V v_q = v_E[L"outExpo"_k]({v_clamp({(((v_lt - v_tS) - (v_i * V(0.018))) / V(0.3))})});
                V v_x = v_lerp({v_fx, (v_ox + v_g[L"x"_k]), v_q});
                V v_y = v_lerp({v_fy, (v_oy + v_g[L"y"_k]), v_q});
                V v_rot = (v_fr * (V(1) - v_q));
                V v_size = v_lerp({v_fs, (v_fsz * ([&](V t)->V{return bool(t) ? t : V(1);})(v_g[L"fs"_k])), v_q});
                if(([&](V t)->V{return bool(t) ? V(v_q <= V(0)) : t;})(V(v_x > (v_W + v_size)))){
                    return V{};
                }
                V v_it = record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_i == (v_Pm[L"acc"_k] % v_n)) : t;})(V(!v_lat)) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, (v_i * V(0.3))}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                return {};
            })});
            V v_ge = (v_E[L"outExpo"_k]({v_clamp({(((v_lt - v_tS) - V(0.08)) / V(0.5))})}) * v_out);
            if(V(v_ge > V(0.01))){
                V v_lw = maximum({V(1), (v_u * V(0.0016))});
                if(([&](V t)->V{return bool(t) ? V(v_Pm[L"grid"_k] == L"cells"_v) : t;})(V(!v_lat))){
                    V v_cell = (v_fsz * (V(1) + v_trk));
                    V v_rows = v_ft.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
                    V v_cols = maximum(flatten({v_ft.invoke(L"split"_k, {L"\n"_v}).invoke(L"map"_k, {formula([&](Arguments args90) mutable -> V {
                        V v_r = args90[0];
                        return flatten({v_r})[L"length"_k];
                    })})}).items());
                    V v_gx0 = (v_ox - ((v_fsz * v_trk) / V(2)));
                    V v_gy0 = (((v_oy - (v_mm[L"h"_k] / V(2))) - ((v_cell - v_fsz) / V(2))) - (((v_fsz * v_lead) - v_cell) / V(2)));
                    V v_rh = (v_fsz * v_lead);
                    for(V v_r = V(0); V(v_r <= v_rows); (v_r++)){
                        verifyBudget();
                        V v_y = (v_gy0 + (v_r * v_rh));
                        v_env.invoke(L"line"_k, {list({list({v_gx0, v_y}), list({(v_gx0 + ((v_cols * v_cell) * v_ge)), v_y})}), v_sc[L"sub"_k], v_lw, V(0.55), V(false)});
                    }
                    for(V v_q2 = V(0); V(v_q2 <= v_cols); (v_q2++)){
                        verifyBudget();
                        V v_x = (v_gx0 + (v_q2 * v_cell));
                        v_env.invoke(L"line"_k, {list({list({v_x, v_gy0}), list({v_x, (v_gy0 + ((v_rows * v_rh) * v_ge))})}), v_sc[L"sub"_k], v_lw, V(0.55), V(false)});
                    }
                }else{
                    V v_lines = v_ft.invoke(L"split"_k, {L"\n"_v});
                    V v_rh = (v_fsz * v_lead);
                    v_lines.invoke(L"forEach"_k, {formula([&](Arguments args91) mutable -> V {
                        V v_ln = args91[0];
                        V v_li = args91[1];
                        V v_w = root[L"measure"_k]({record({{L"text"_k, v_ln}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_fsz}, {L"track"_k, v_trk}})})[L"w"_k];
                        V v_y = ((v_oy + ((v_li - ((v_lines[L"length"_k] - V(1)) / V(2))) * v_rh)) + (v_fsz * V(0.62)));
                        V v_x0 = (v_lat ? ((v_W / V(2)) - (v_w / V(2))) : v_ox);
                        v_env.invoke(L"line"_k, {list({list({v_x0, v_y}), list({(v_x0 + (v_w * v_ge)), v_y})}), v_sc[L"sub"_k], (v_lw * V(1.5)), V(0.7), V(false)});
                        return {};
                    })});
                }
            }
            V v_pa = (((V(1) - v_clamp({((v_lt - v_tS) / V(0.25))})) * v_clamp({(v_lt / V(0.15))})) * V(0.35));
            if(V(v_pa > V(0.01))){
                V v_pts = list({});
                for(V v_x = (-V(20)); V(v_x <= (v_W + V(20))); (v_x += (v_W / V(48)))){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({v_x, v_cy0({v_x, v_tf})})});
                }
                v_env.invoke(L"line"_k, {v_pts, v_sc[L"sub"_k], maximum({V(1), (v_u * V(0.0015))}), v_pa, V(false)});
            }
            return v_bb;
        })}
    }), v_P});
    v_reg({L"knSeesaw"_v, record({
        {L"name"_k, L"シーソー"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"bounceLine"_v},
        {L"portrait"_k, V(0.4)},
        {L"fits"_k, formula([=](Arguments args92) mutable -> V {
            V v_n = args92[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"pop"_k, V(0.6)}, {L"blur"_k, V(0.5)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args93) mutable -> V {
            V v_rng = args93[0];
            V v_cut = args93[1];
            V v_st = args93[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"order"_k, v_rng.invoke(L"pick"_k, {list({L"lr"_v, L"lr"_v, L"out"_v})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"fulc"_k, v_rng.invoke(L"pick"_k, {list({L"tri"_v, L"tri"_v, L"round"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args94) mutable -> V {
            V v_env = args94[0];
            V item95 = v_env;
            V v_W = item95[L"W"_k];
            V v_H = item95[L"H"_k];
            V v_sc = item95[L"sc"_k];
            V v_ctx = item95[L"ctx"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_unitsOf({v_c, V(6), V(2)});
            V v_n = v_units[L"length"_k];
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.78)), (v_H * V(0.2)), record({{L"maxLines"_k, V(1)}, {L"maxSize"_k, (v_H * V(0.17))}, {L"track"_k, V(0.03)}, {L"sp"_k, (v_hasLatin({v_c[L"text"_k]}) ? V(0.4) : V(0.22))}})});
            V v_size = v_F[L"size"_k];
            V v_th = maximum({V(4), (v_size * V(0.1))});
            V v_half = ((v_F[L"w"_k] / V(2)) + (v_size * V(0.6)));
            V v_px = (v_W / V(2));
            V v_py = (v_H * (v_port ? V(0.55) : V(0.6)));
            V v_ord = v_units.invoke(L"map"_k, {formula([&](Arguments args96) mutable -> V {
                V v__ = args96[0];
                V v_i = args96[1];
                return v_i;
            })});
            if(V(v_Pm[L"order"_k] == L"out"_v)){
                v_ord.invoke(L"sort"_k, {formula([&](Arguments args97) mutable -> V {
                    V v_a = args97[0];
                    V v_b = args97[1];
                    return (V(std::abs((v_F[L"pos"_k][v_a][L"x"_k]).number())) - V(std::abs((v_F[L"pos"_k][v_b][L"x"_k]).number())));
                })});
            }
            V v_ts0 = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.45)}, {L"gap"_k, V(0.4)}})});
            V v_fall = V(0.24);
            V v_tl = array(v_n);
            v_ord.invoke(L"forEach"_k, {formula([&](Arguments args98) mutable -> V {
                V v_i = args98[0];
                V v_r = args98[1];
                (v_tl.at(v_i) = (v_ts0[v_r] + v_fall));
                return {};
            })});
            V v_mass = v_units.invoke(L"map"_k, {formula([&](Arguments args99) mutable -> V {
                V v_t = args99[0];
                return v_gcount({v_t});
            })});
            V v_M = v_mass.invoke(L"reduce"_k, {formula([&](Arguments args100) mutable -> V {
                V v_a = args100[0];
                V v_b = args100[1];
                return (v_a + v_b);
            }), V(0)});
            V v_targ = list({V(0)});
            V v_tq = V(0);
            v_ord.invoke(L"forEach"_k, {formula([&](Arguments args101) mutable -> V {
                V v_i = args101[0];
                V v_r = args101[1];
                (v_tq += (v_mass[v_i] * v_F[L"pos"_k][v_i][L"x"_k]));
                v_targ.invoke(L"push"_k, {(V(v_r == (v_n - V(1))) ? V(0) : v_clamp({((v_tq / (v_M * v_half)) * V(30)), (-V(11)), V(11)}))});
                return {};
            })});
            V v_th0 = V(0);
            for(V v_r = V(0); V(v_r < v_n); (v_r++)){
                verifyBudget();
                V v_t0 = (v_ts0[v_r] + v_fall);
                if(V(v_lt < v_t0)){
                    break;
                }
                (v_th0 = (v_targ[(v_r + V(1))] + ((v_targ[v_r] - v_targ[(v_r + V(1))]) * v_sprg({(v_lt - v_t0), V(3.6), V(10)}))));
            }
            V v_ang = v_th0;
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.35))})});
            V v_out = v_tout({v_env});
            V v_plateC = v_sc[L"sub"_k];
            V v_accC = v_accOn({v_sc});
            V v_fh = (v_size * V(0.62));
            if(V(v_Pm[L"fulc"_k] == L"tri"_v)){
                v_env.invoke(L"poly"_k, {list({list({v_px, (v_py + (v_th / V(2)))}), list({(v_px - ((v_fh * V(0.62)) * v_e)), ((v_py + (v_th / V(2))) + (v_fh * v_e))}), list({(v_px + ((v_fh * V(0.62)) * v_e)), ((v_py + (v_th / V(2))) + (v_fh * v_e))})}), v_accC, v_out, V(false)});
            }else{
                v_env.invoke(L"circle"_k, {v_px, ((v_py + (v_th / V(2))) + (v_fh * V(0.45))), ((v_fh * V(0.45)) * v_e), v_accC, V(nullptr), V(0), v_out, V(false)});
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_px, v_py});
            v_ctx.invoke(L"rotate"_k, {(v_ang * v_DEG)});
            v_env.invoke(L"rect"_k, {((-v_half) * v_e), ((-v_th) / V(2)), ((v_half * V(2)) * v_e), v_th, v_plateC, (V(0.9) * v_out), V(false)});
            v_ctx.invoke(L"restore"_k);
            V v_bb = V(nullptr);
            V v_cr = V(std::cos(((v_ang * v_DEG)).number()));
            V v_sr = V(std::sin(((v_ang * v_DEG)).number()));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_t0 = (v_tl[v_i] - v_fall);
                if(V(v_lt < v_t0)){
                    continue;
                }
                V v_p = v_F[L"pos"_k][v_i];
                V v_v = (((-v_th) / V(2)) - (v_size * V(0.54)));
                V v_x = ((v_px + (v_p[L"x"_k] * v_cr)) - (v_v * v_sr));
                V v_y = ((v_py + (v_p[L"x"_k] * v_sr)) + (v_v * v_cr));
                V v_rot = v_ang;
                V v_sy = V(1);
                V v_sx = V(1);
                V v_d = (v_lt - v_tl[v_i]);
                if(V(v_d < V(0))){
                    V v_k = ((-v_d) / v_fall);
                    (v_y -= (((v_H * V(0.55)) * v_k) * v_k));
                    (v_rot = (v_ang * (V(1) - v_k)));
                }else{
                    V v_q = (V(std::exp((((-v_d) * V(11))).number())) * V(0.22));
                    (v_sy = (V(1) - v_q));
                    (v_sx = (V(1) + (v_q * V(0.6))));
                    (v_x += (((v_sr * v_size) * v_q) * V(0.5)));
                    (v_y += (((v_cr * v_size) * v_q) * V(0.5)));
                }
                V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"sx"_k, v_sx}, {L"sy"_k, v_sy}, {L"track"_k, V(0.03)}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_mass[v_i] == maximum(flatten({v_mass}).items())) : t;})(v_Pm[L"acc"_k]) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_t0})}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            return v_bb;
        })}
    }), v_P});
    v_reg({L"knTypeSlam"_v, record({
        {L"name"_k, L"タイプ→スラム"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"type"_v},
        {L"fits"_k, formula([=](Arguments args102) mutable -> V {
            V v_n = args102[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(24)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"blur"_k, V(0.5)}, {L"pop"_k, V(0.5)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args103) mutable -> V {
            V v_rng = args103[0];
            V v_cut = args103[1];
            V v_st = args103[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"key"_k, v_rng.invoke(L"pick"_k, {list({L"long"_v, L"long"_v, L"last"_v})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"below"_v, L"below"_v, L"above"_v})})}, {L"burst"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args104) mutable -> V {
            V v_env = args104[0];
            V item105 = v_env;
            V v_W = item105[L"W"_k];
            V v_H = item105[L"H"_k];
            V v_sc = item105[L"sc"_k];
            V v_ctx = item105[L"ctx"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_t0 = v_flat({v_c[L"text"_k]});
            V v_units = v_unitsOf({v_c, V(6), V(1)});
            V v_ki = (v_units[L"length"_k] - V(1));
            if(V(v_Pm[L"key"_k] == L"long"_v)){
                V v_bv = (-V(1));
                v_units.invoke(L"forEach"_k, {formula([&](Arguments args106) mutable -> V {
                    V v_t = args106[0];
                    V v_i = args106[1];
                    V v_v = (v_gcount({v_t}) + (regex(L"[一-鿿]", L"").invoke(L"test"_k, {v_t}) ? V(0.5) : V(0)));
                    if(V(v_v > v_bv)){
                        (v_bv = v_v);
                        (v_ki = v_i);
                    }
                    return {};
                })});
            }
            V v_key = v_units[v_ki];
            V v_tf = v_monoF({v_env});
            V v_ts = minimum({root[L"fitSize"_k]({v_t0, v_tf, (v_W * V(0.86)), (v_H * V(0.08)), record({{L"track"_k, V(0.06)}})}), (v_u * V(0.065))});
            V v_tm = root[L"measure"_k]({record({{L"text"_k, v_t0}, {L"font"_k, v_tf}, {L"size"_k, v_ts}, {L"track"_k, V(0.06)}})});
            V v_ks = minimum({root[L"fitSize"_k]({v_key, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * (v_port ? V(0.3) : V(0.44))), record({{L"track"_k, V(0.01)}})}), (v_H * V(0.34)), (v_W * V(0.5))});
            V v_above = V(v_Pm[L"side"_k] == L"above"_v);
            V v_ky = ((v_H / V(2)) + (v_above ? (v_ts * V(1.2)) : ((-v_ts) * V(1.2))));
            V v_ty = (v_above ? ((v_ky - (v_ks * V(0.62))) - (v_ts * V(1.5))) : ((v_ky + (v_ks * V(0.62))) + (v_ts * V(1.5))));
            V v_nG = flatten({v_t0})[L"length"_k];
            V v_tType = v_clamp({(v_nG * V(0.045)), V(0.25), minimum({V(1.1), (v_c[L"dur"_k] * V(0.4))})});
            V v_tS = (v_tType + V(0.14));
            V v_x0 = ((v_W / V(2)) - (v_tm[L"w"_k] / V(2)));
            V v_k = V(std::floor((((v_clamp({(v_lt / v_tType)}) * v_nG) + V(0.000001))).number()));
            V v_pre = flatten({v_t0}).invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v});
            V v_wk = (V(v_k >= v_nG) ? (v_tm[L"w"_k] + v_ts) : (root[L"measure"_k]({record({{L"text"_k, v_pre}, {L"font"_k, v_tf}, {L"size"_k, v_ts}, {L"track"_k, V(0.06)}})})[L"w"_k] + (V(v_k > V(0)) ? (v_ts * V(0.06)) : V(0))));
            V v_imp = ((v_lt - v_tS) - V(0.1));
            V v_shake = (V(v_imp > V(0)) ? ((V(std::exp((((-v_imp) * V(10))).number())) * v_ts) * V(0.35)) : V(0));
            V v_itT = record({{L"text"_k, v_t0}, {L"font"_k, v_tf}, {L"size"_k, v_ts}, {L"x"_k, (v_x0 + (root[L"rs"_k]({v_c[L"seed"_k], v_env[L"step"_k], V(3)}) * v_shake))}, {L"y"_k, (v_ty + (root[L"rs"_k]({v_c[L"seed"_k], v_env[L"step"_k], V(4)}) * v_shake))}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.06)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}});
            if(V(v_k < v_nG)){
                (v_itT.at(L"clip"_k) = list({(v_x0 - v_ts), (v_x0 + v_wk)}));
            }
            V v_bb = root[L"mainDraw"_k]({v_env, v_itT});
            V v_out = v_tout({v_env});
            V v_accC = v_accOn({v_sc});
            if(([&](V t)->V{return bool(t) ? t : V((v_env[L"step"_k] % V(2)) == V(0));})(V(v_k < v_nG))){
                if(V(v_lt < (v_tS + V(0.6)))){
                    v_env.invoke(L"rect"_k, {((v_x0 + v_wk) + (v_ts * V(0.1))), (v_ty - (v_ts * V(0.5))), (v_ts * V(0.55)), v_ts, v_accC, v_out, V(false)});
                }
            }
            if(V(v_lt >= v_tS)){
                V v_q = v_clamp({((v_lt - v_tS) / V(0.16))});
                V v_f = (V(1) - v_E[L"inQuad"_k]({v_q}));
                V v_land = ((v_lt - v_tS) - V(0.16));
                V v_sq = (V(v_land > V(0)) ? (V(std::exp((((-v_land) * V(12))).number())) * V(0.12)) : V(0));
                V v_it = record({{L"text"_k, v_key}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_ks * (V(1) + (V(2.4) * v_f)))}, {L"x"_k, (v_W / V(2))}, {L"y"_k, v_ky}, {L"sx"_k, (V(1) + (v_sq * V(0.5)))}, {L"sy"_k, (V(1) - v_sq)}, {L"track"_k, V(0.01)}, {L"alpha"_k, v_clamp({(v_q * V(4))})}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miAt({v_env, v_tS})}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                if(([&](V t)->V{return bool(t) ? V(v_land < V(0.5)) : t;})(([&](V t)->V{return bool(t) ? V(v_land > V(0)) : t;})(v_Pm[L"burst"_k]))){
                    V v_a = (V(1) - (v_land / V(0.5)));
                    V v_R0 = (v_ks * V(0.9));
                    V v_lw = maximum({V(2), (v_u * V(0.004))});
                    V v_mK = root[L"measure"_k]({record({{L"text"_k, v_key}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_ks}, {L"track"_k, V(0.01)}})});
                    for(V v_j = V(0); V(v_j < V(10)); (v_j++)){
                        verifyBudget();
                        V v_an = (((v_j / V(10)) * v_TAU) + (root[L"r"_k]({v_c[L"seed"_k], v_j, V(5)}) * V(0.4)));
                        V v_r0 = (((maximum({v_mK[L"w"_k], v_mK[L"h"_k]}) * V(0.55)) + (v_R0 * V(0.15))) + ((v_land * v_u) * V(0.25)));
                        V v_r1 = (v_r0 + ((v_u * V(0.05)) * v_a));
                        V v_sx = V(1);
                        V v_syy = ((v_mK[L"h"_k] / maximum({v_mK[L"w"_k], v_mK[L"h"_k]})) + V(0.35));
                        v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) + ((V(std::cos((v_an).number())) * v_r0) * v_sx)), (v_ky + ((V(std::sin((v_an).number())) * v_r0) * v_syy))}), list({((v_W / V(2)) + ((V(std::cos((v_an).number())) * v_r1) * v_sx)), (v_ky + ((V(std::sin((v_an).number())) * v_r1) * v_syy))})}), v_accC, v_lw, (v_a * v_out), V(false)});
                    }
                }
                V v_idx = v_t0.invoke(L"indexOf"_k, {v_key.invoke(L"trim"_k)});
                if(([&](V t)->V{return bool(t) ? V(v_land > V(0)) : t;})(V(v_idx >= V(0)))){
                    V v_a0 = ((root[L"measure"_k]({record({{L"text"_k, ([&](V t)->V{return bool(t) ? t : L" "_v;})(v_t0.invoke(L"slice"_k, {V(0), v_idx}))}, {L"font"_k, v_tf}, {L"size"_k, v_ts}, {L"track"_k, V(0.06)}})})[L"w"_k] * (v_idx ? V(1) : V(0))) + (v_idx ? (v_ts * V(0.06)) : V(0)));
                    V v_kw = root[L"measure"_k]({record({{L"text"_k, v_key.invoke(L"trim"_k)}, {L"font"_k, v_tf}, {L"size"_k, v_ts}, {L"track"_k, V(0.06)}})})[L"w"_k];
                    V v_e2 = (v_E[L"outExpo"_k]({v_clamp({(v_land / V(0.3))})}) * v_out);
                    v_env.invoke(L"rect"_k, {(v_x0 + v_a0), (v_ty + (v_ts * V(0.62))), (v_kw * v_e2), maximum({V(2), (v_ts * V(0.12))}), v_accC, V(1), V(false)});
                }
            }
            return v_bb;
        })}
    }), v_P});
    V v_SHOTS = list({L"huge"_v, L"vert"_v, L"small"_v, L"crop"_v, L"band"_v, L"tilt"_v});
    v_reg({L"knRhythmCuts"_v, record({
        {L"name"_k, L"語のカット割り"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"panels"_v},
        {L"fits"_k, formula([=](Arguments args107) mutable -> V {
            V v_n = args107[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3.5)}, {L"pop"_k, V(0.4)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args108) mutable -> V {
            V v_rng = args108[0];
            V v_cut = args108[1];
            V v_st = args108[2];
            V v_sh = v_SHOTS.invoke(L"slice"_k);
            for(V v_i = (v_sh[L"length"_k] - V(1)); V(v_i > V(0)); (v_i--)){
                verifyBudget();
                V v_j = v_rng.invoke(L"int"_k, {V(0), v_i});
                V v_t = v_sh[v_i];
                (v_sh.at(v_i) = v_sh[v_j]);
                (v_sh.at(v_j) = v_t);
            }
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"fontB"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"shots"_k, v_sh}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"fin"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"center"_v, L"left"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args109) mutable -> V {
            V v_env = args109[0];
            V item110 = v_env;
            V v_W = item110[L"W"_k];
            V v_H = item110[L"H"_k];
            V v_sc = item110[L"sc"_k];
            V v_ctx = item110[L"ctx"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_unitsOf({v_c, V(5), V(2)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.5)}, {L"gap"_k, V(0.46)}})});
            V v_tF = minimum({(v_ts[(v_n - V(1))] + V(0.55)), ((v_c[L"dur"_k] - v_c[L"outDur"_k]) - V(0.45))});
            (v_tF = maximum({v_tF, (v_ts[(v_n - V(1))] + V(0.28))}));
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_out = v_tout({v_env});
            V v_accC = v_accOn({v_sc});
            if(V(v_lt < v_tF)){
                V v_t = v_units[v_k];
                V v_shot = ([&](V t)->V{return bool(t) ? t : v_SHOTS;})(v_Pm[L"shots"_k])[(v_k % V(6))];
                V v_dt = (v_lt - v_ts[v_k]);
                V v_punch = (V(1) + (V(0.1) * V(std::exp((((-v_dt) * V(14))).number()))));
                V v_it = record({{L"text"_k, v_t}, {L"font"_k, v_Pm[L"font"_k]}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}, {L"track"_k, V(0.02)}, {L"mi"_k, v_miAt({v_env, v_ts[v_k]})}});
                V v_vtxt = (v_hasLatin({v_t}) ? v_t : v_strip({v_t}));
                if(V(v_shot == L"huge"_v)){
                    (v_it.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * V(0.6)), record({{L"track"_k, V(0.02)}})}), (v_H * V(0.54))}));
                }else{
                    if(([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_t})) : t;})(V(v_shot == L"vert"_v))){
                        assign({v_it, record({{L"text"_k, v_vtxt}, {L"vertical"_k, V(true)}, {L"x"_k, ((v_W / V(2)) + ((v_Pm[L"side"_k] * v_W) * (v_port ? V(0.18) : V(0.22))))}})});
                        (v_it.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_vtxt, v_Pm[L"font"_k], (v_W * V(0.4)), (v_H * V(0.8)), record({{L"vertical"_k, V(true)}, {L"track"_k, V(0.02)}})}), (v_W * (v_port ? V(0.34) : V(0.26)))}));
                    }else{
                        if(([&](V t)->V{return bool(t) ? t : V(v_shot == L"vert"_v);})(V(v_shot == L"small"_v))){
                            (v_it.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_t, v_Pm[L"fontB"_k], (v_W * V(0.4)), (v_H * V(0.12)), record({{L"track"_k, V(0.12)}})}), (v_H * V(0.1))}));
                            (v_it.at(L"font"_k) = v_Pm[L"fontB"_k]);
                            (v_it.at(L"track"_k) = V(0.12));
                            V v_m = root[L"measure"_k]({v_it});
                            V v_pw = ((v_m[L"w"_k] / V(2)) + (v_it[L"size"_k] * V(0.8)));
                            V v_ph = ((v_m[L"h"_k] / V(2)) + (v_it[L"size"_k] * V(0.6)));
                            V v_L = (v_it[L"size"_k] * V(0.6));
                            V v_lw = maximum({V(2), (v_u * V(0.003))});
                            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_dt / V(0.2))})});
                            list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})}).invoke(L"forEach"_k, {formula([&](Arguments args111) mutable -> V {
                                V item112 = args111[0];
                                V v_a = item112[0u];
                                V v_b = item112[1u];
                                V v_cx = ((v_W / V(2)) + ((v_a * v_pw) * (V(1.3) - (V(0.3) * v_e))));
                                V v_cy = ((v_H / V(2)) + ((v_b * v_ph) * (V(1.3) - (V(0.3) * v_e))));
                                v_env.invoke(L"line"_k, {list({list({(v_cx - (v_a * v_L)), v_cy}), list({v_cx, v_cy}), list({v_cx, (v_cy - (v_b * v_L))})}), v_accC, v_lw, v_out, V(false)});
                                return {};
                            })});
                        }else{
                            if(V(v_shot == L"crop"_v)){
                                (v_it.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_W * V(1.02)), (v_H * V(0.7)), record({{L"track"_k, V(0)}})}), (v_H * V(0.66))}));
                                (v_it.at(L"align"_k) = L"left"_v);
                                (v_it.at(L"track"_k) = V(0));
                                V v_m = root[L"measure"_k]({v_it});
                                (v_it.at(L"x"_k) = ((v_W * V(0.97)) - v_m[L"w"_k]));
                                (v_it.at(L"y"_k) = ((v_H / V(2)) + (v_H * V(0.04))));
                            }else{
                                if(V(v_shot == L"band"_v)){
                                    (v_it.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * V(0.24)), record({{L"track"_k, V(0.06)}})}), (v_H * V(0.22))}));
                                    (v_it.at(L"track"_k) = V(0.06));
                                    V v_bh = (v_it[L"size"_k] * V(1.55));
                                    V v_e = v_E[L"outExpo"_k]({v_clamp({(v_dt / V(0.18))})});
                                    v_env.invoke(L"rect"_k, {V(0), ((v_H / V(2)) - ((v_bh / V(2)) * v_e)), v_W, (v_bh * v_e), v_sc[L"ink"_k], v_out, V(false)});
                                    (v_it.at(L"color"_k) = v_onCol({v_sc, v_sc[L"ink"_k]}));
                                    (v_it.at(L"plain"_k) = V(true));
                                }else{
                                    (v_it.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_W * V(0.72)), (v_H * V(0.4)), record({{L"track"_k, V(0.02)}})}), (v_H * V(0.34))}));
                                    (v_it.at(L"rot"_k) = ((-V(8)) * v_Pm[L"side"_k]));
                                    (v_it.at(L"color"_k) = v_accC);
                                }
                            }
                        }
                    }
                }
                (v_it.at(L"size"_k) *= v_punch);
                return root[L"mainDraw"_k]({v_env, v_it});
            }
            V v_F = v_flowUnits({v_units, v_Pm[L"fontB"_k], (v_W * V(0.84)), (v_H * (v_port ? V(0.42) : V(0.34))), record({{L"maxSize"_k, (v_H * V(0.16))}, {L"track"_k, V(0.04)}})});
            V v_left = V(v_Pm[L"fin"_k] == L"left"_v);
            V v_ox = (v_left ? ((v_W * V(0.08)) + (v_F[L"w"_k] / V(2))) : (v_W / V(2)));
            V v_dt = (v_lt - v_tF);
            V v_punch = (V(1) + (V(0.06) * V(std::exp((((-v_dt) * V(14))).number()))));
            V v_bb = V(nullptr);
            v_units.invoke(L"forEach"_k, {formula([&](Arguments args113) mutable -> V {
                V v_t = args113[0];
                V v_i = args113[1];
                V v_p = v_F[L"pos"_k][v_i];
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_t}, {L"font"_k, v_Pm[L"fontB"_k]}, {L"size"_k, (v_F[L"size"_k] * v_punch)}, {L"x"_k, (v_ox + (v_p[L"x"_k] * v_punch))}, {L"y"_k, ((v_H / V(2)) + (v_p[L"y"_k] * v_punch))}, {L"track"_k, V(0.04)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miAt({v_env, (v_tF + (v_i * V(0.03)))})}})})}));
                return {};
            })});
            if(v_bb){
                V v_e = (v_E[L"outExpo"_k]({v_clamp({(v_dt / V(0.35))})}) * v_out);
                V v_lw = maximum({V(2), (v_u * V(0.004))});
                v_env.invoke(L"rect"_k, {(v_left ? (v_W * V(0.08)) : ((v_W / V(2)) - (v_F[L"w"_k] / V(2)))), (v_bb[L"y1"_k] + (v_F[L"size"_k] * V(0.25))), (v_F[L"w"_k] * v_e), v_lw, v_accC, V(1), V(false)});
            }
            return v_bb;
        })}
    }), v_P});
    V v_pathCache = cache();
    bindFormula(v_loopPath, [=](Arguments args114) mutable -> V {
        V v_W = args114[0];
        V v_H = args114[1];
        V v_xT = args114[2];
        V v_yL = args114[3];
        V v_R = args114[4];
        V v_side = args114[5];
        V v_key = list({v_W, v_H, (v_xT | V(0)), (v_yL | V(0)), (v_R | V(0)), v_side}).invoke(L"join"_k, {L":"_v});
        V v_P0 = v_pathCache.invoke(L"get"_k, {v_key});
        if(v_P0){
            return v_P0;
        }
        V v_pts = list({list({((-v_W) * V(0.9)), v_yL}), list({v_xT, v_yL})});
        V v_N = V(72);
        for(V v_i = V(1); V(v_i <= v_N); (v_i++)){
            verifyBudget();
            V v_a = ((v_i / v_N) * v_TAU);
            v_pts.invoke(L"push"_k, {list({(v_xT + (V(std::sin((v_a).number())) * v_R)), (v_yL - ((v_side * (V(1) - V(std::cos((v_a).number())))) * v_R))})});
        }
        v_pts.invoke(L"push"_k, {list({(v_W * V(2.2)), v_yL})});
        V v_L = list({V(0)});
        for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            v_L.invoke(L"push"_k, {(v_L[(v_i - V(1))] + V(std::hypot(((v_pts[v_i][V(0)] - v_pts[(v_i - V(1))][V(0)])).number(), ((v_pts[v_i][V(1)] - v_pts[(v_i - V(1))][V(1)])).number())))});
        }
        (v_P0 = record({{L"pts"_k, v_pts}, {L"L"_k, v_L}, {L"tot"_k, v_L[(v_L[L"length"_k] - V(1))]}, {L"sT"_k, v_L[V(1)]}, {L"sL"_k, (v_L[V(1)] + V(0))}}));
        if(V(v_pathCache[L"size"_k] > V(60))){
            v_pathCache.invoke(L"clear"_k);
        }
        v_pathCache.invoke(L"set"_k, {v_key, v_P0});
        return v_P0;
    });
    bindFormula(v_pathAt, [=](Arguments args115) mutable -> V {
        V v_P0 = args115[0];
        V v_s = args115[1];
        V item116 = v_P0;
        V v_pts = item116[L"pts"_k];
        V v_L = item116[L"L"_k];
        (v_s = v_clamp({v_s, V(0), (v_P0[L"tot"_k] - V(0.01))}));
        V v_lo = V(0);
        V v_hi = (v_L[L"length"_k] - V(1));
        while(V((v_hi - v_lo) > V(1))){
            verifyBudget();
            V v_m = ((v_lo + v_hi) >> V(1));
            if(V(v_L[v_m] <= v_s)){
                (v_lo = v_m);
            }else{
                (v_hi = v_m);
            }
        }
        V v_a = v_pts[v_lo];
        V v_b = v_pts[v_hi];
        V v_k = ((v_s - v_L[v_lo]) / maximum({V(0.000001), (v_L[v_hi] - v_L[v_lo])}));
        return list({v_lerp({v_a[V(0)], v_b[V(0)], v_k}), v_lerp({v_a[V(1)], v_b[V(1)], v_k}), (V(std::atan2(((v_b[V(1)] - v_a[V(1)])).number(), ((v_b[V(0)] - v_a[V(0)])).number())) / v_DEG)});
    });
    v_reg({L"knPathRide"_v, record({
        {L"name"_k, L"ループ軌道"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wave"_v},
        {L"portrait"_k, V(0.4)},
        {L"fits"_k, formula([=](Arguments args117) mutable -> V {
            V v_n = args117[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"blur"_k, V(0.6)}, {L"pop"_k, V(0.3)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args118) mutable -> V {
            V v_rng = args118[0];
            V v_cut = args118[1];
            V v_st = args118[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}, {L"rail"_k, v_rng.invoke(L"pick"_k, {list({L"dash"_v, L"line"_v, L"dots"_v})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args119) mutable -> V {
            V v_env = args119[0];
            V item120 = v_env;
            V v_W = item120[L"W"_k];
            V v_H = item120[L"H"_k];
            V v_sc = item120[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_t0 = v_flat({v_c[L"text"_k]});
            V v_chars = flatten({v_t0});
            V v_size = minimum({root[L"fitSize"_k]({v_t0, v_Pm[L"font"_k], (v_W * (v_port ? V(0.86) : V(0.72))), (v_H * V(0.2)), record({{L"track"_k, V(0.04)}})}), (v_H * V(0.17))});
            V v_adv = v_chars.invoke(L"map"_k, {formula([&](Arguments args121) mutable -> V {
                V v_ch = args121[0];
                return ((root[L"metrics"_k].invoke(L"adv"_k, {v_Pm[L"font"_k], v_ch}) * v_size) * V(1.04));
            })});
            V v_Lt = v_adv.invoke(L"reduce"_k, {formula([&](Arguments args122) mutable -> V {
                V v_a = args122[0];
                V v_b = args122[1];
                return (v_a + v_b);
            }), V(0)});
            V v_offs = list({});
            v_adv.invoke(L"reduce"_k, {formula([&](Arguments args123) mutable -> V {
                V v_a = args123[0];
                V v_b = args123[1];
                V v_i = args123[2];
                (v_offs.at(v_i) = (v_a + (v_b / V(2))));
                return (v_a + v_b);
            }), V(0)});
            V v_R = v_clamp({((v_Lt / v_TAU) * V(1.15)), (v_size * V(1.5)), minimum({(v_H * V(0.28)), (v_W * V(0.3))})});
            V v_side = v_Pm[L"side"_k];
            V v_yL = ((v_H / V(2)) + ((v_side * v_R) * (v_port ? V(0.5) : V(0.6))));
            V v_xT = maximum({((v_W * V(0.06)) + (v_R * V(0.2))), (((v_W / V(2)) - (v_Lt / V(2))) - (v_size * V(0.4)))});
            V v_P0 = v_loopPath({v_W, v_H, v_xT, v_yL, v_R, v_side});
            V v_sEnd = ((v_P0[L"sT"_k] + (v_TAU * v_R)) + (((v_W / V(2)) + (v_Lt / V(2))) - v_xT));
            V v_sStart = (v_P0[L"sT"_k] - (v_xT + (v_W * V(0.05))));
            V v_T = v_clamp({(v_c[L"dur"_k] * V(0.55)), V(0.7), V(1.8)});
            V v_q = v_clamp({(v_lt / v_T)});
            V v_sHead = v_lerp({v_sStart, v_sEnd, (V(1) - V(std::pow(((V(1) - v_q)).number(), (V(2.6)).number())))});
            (v_sHead += ((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * v_W) * V(1.3)));
            V v_out = v_tout({v_env});
            V v_accC = v_accOn({v_sc});
            V v_ra = ((v_E[L"outCubic"_k]({v_clamp({(v_lt / V(0.3))})}) * v_out) * (V(1) - (V(0.6) * root[L"smooth"_k]({v_T, (v_T + V(0.5)), v_lt}))));
            if(V(v_ra > V(0.01))){
                V v_lw = maximum({V(1.2), (v_u * V(0.0022))});
                V v_pts = v_P0[L"pts"_k].invoke(L"filter"_k, {formula([&](Arguments args124) mutable -> V {
                    V v_p = args124[0];
                    return ([&](V t)->V{return bool(t) ? V(v_p[V(0)] < (v_W * V(1.1))) : t;})(V(v_p[V(0)] > ((-v_W) * V(0.1))));
                })});
                if(V(v_Pm[L"rail"_k] == L"dots"_v)){
                    for(V v_i = V(0); V(v_i < v_pts[L"length"_k]); (v_i += V(3))){
                        verifyBudget();
                        v_env.invoke(L"circle"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)], (v_lw * V(1.3)), v_sc[L"sub"_k], V(nullptr), V(0), (v_ra * V(0.7)), V(false)});
                    }
                }else{
                    V v_ctx = v_env[L"ctx"_k];
                    if(V(v_Pm[L"rail"_k] == L"dash"_v)){
                        v_ctx.invoke(L"setLineDash"_k, {list({(v_lw * V(5)), (v_lw * V(4))})});
                    }
                    v_env.invoke(L"line"_k, {v_pts, v_sc[L"sub"_k], v_lw, (v_ra * V(0.85)), V(false)});
                    v_ctx.invoke(L"setLineDash"_k, {list({})});
                }
            }
            V v_bb = V(nullptr);
            v_chars.invoke(L"forEach"_k, {formula([&](Arguments args125) mutable -> V {
                V v_ch = args125[0];
                V v_i = args125[1];
                if(V(v_ch == L" "_v)){
                    return V{};
                }
                V v_sg = (v_sHead - (v_Lt - v_offs[v_i]));
                V item126 = v_pathAt({v_P0, v_sg});
                V v_x = item126[0u];
                V v_y = item126[1u];
                V v_a = item126[2u];
                if(([&](V t)->V{return bool(t) ? t : V(v_x > (v_W + v_size));})(V(v_x < (-v_size)))){
                    return V{};
                }
                V v_it = record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, (v_y - (v_side * V(0)))}, {L"rot"_k, v_a}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_i == (v_chars[L"length"_k] - V(1))) : t;})(v_Pm[L"acc"_k]) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, (v_i * V(0.2))}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({(v_W * V(0.3)), (v_H * V(0.4)), (v_W * V(0.7)), (v_H * V(0.6))});})(v_bb);
        })}
    }), v_P});
    v_reg({L"knGearWords"_v, record({
        {L"name"_k, L"歯車"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"circleWords"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args127) mutable -> V {
            V v_n = args127[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"pop"_k, V(0.5)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.1)}, {L"wipe"_k, V(0.1)}})},
        {L"plan"_k, formula([=](Arguments args128) mutable -> V {
            V v_rng = args128[0];
            V v_cut = args128[1];
            V v_st = args128[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"fillMode"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"ink"_v, L"ring"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args129) mutable -> V {
            V v_env = args129[0];
            V item130 = v_env;
            V v_W = item130[L"W"_k];
            V v_H = item130[L"H"_k];
            V v_sc = item130[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_unitsOf({v_c, (v_port ? V(4) : V(5)), minimum({(v_port ? V(4) : V(5)), maximum({V(2), V(std::ceil(((v_gcount({v_c[L"text"_k]}) / V(4))).number()))})})});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.45)}, {L"gap"_k, V(0.42)}})});
            V v_txt = v_units.invoke(L"map"_k, {formula([&](Arguments args131) mutable -> V {
                V v_t = args131[0];
                return (([&](V t)->V{return bool(t) ? V(v_gcount({v_t}) > V(3)) : t;})(V(!v_hasLatin({v_t}))) ? root[L"splitLines"_k]({v_strip({v_t}), V(std::ceil(((v_gcount({v_t}) / V(2))).number()))}) : v_t);
            })});
            V v_rs0 = v_txt.invoke(L"map"_k, {formula([&](Arguments args132) mutable -> V {
                V v_t = args132[0];
                V v_m = v_meas({v_t, v_Pm[L"font"_k], V(1), record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.05)}})});
                return (((V(std::hypot((v_m[L"w"_k]).number(), (v_m[L"h"_k]).number())) / V(2)) * V(1.12)) + V(0.18));
            })});
            V v_med = v_rs0.invoke(L"slice"_k).invoke(L"sort"_k, {formula([&](Arguments args133) mutable -> V {
                V v_a = args133[0];
                V v_b = args133[1];
                return (v_a - v_b);
            })})[V(std::floor(((v_n / V(2))).number()))];
            V v_rs = v_rs0.invoke(L"map"_k, {formula([&](Arguments args134) mutable -> V {
                V v_r = args134[0];
                return v_clamp({v_r, (v_med * V(0.75)), (v_med * V(1.3))});
            })});
            V v_tk = v_rs0.invoke(L"map"_k, {formula([&](Arguments args135) mutable -> V {
                V v_r = args135[0];
                V v_i = args135[1];
                return minimum({V(1), (v_rs[v_i] / v_r)});
            })});
            V v_gap = V(0.1);
            V v_tot = (v_rs.invoke(L"reduce"_k, {formula([&](Arguments args136) mutable -> V {
                V v_a = args136[0];
                V v_b = args136[1];
                return (v_a + (v_b * V(2)));
            }), V(0)}) + (v_gap * (v_n - V(1))));
            V v_mr = maximum(flatten({v_rs}).items());
            V v_k = (v_port ? minimum({((v_H * V(0.84)) / v_tot), ((v_W * V(0.62)) / (v_mr * V(2)))}) : minimum({((v_W * V(0.9)) / v_tot), ((v_H * V(0.6)) / (v_mr * V(2))), ((v_H * V(0.22)) / V(0.7))}));
            V v_cs = list({});
            V v_acc = ((-v_tot) / V(2));
            v_rs.invoke(L"forEach"_k, {formula([&](Arguments args137) mutable -> V {
                V v_r = args137[0];
                V v_i = args137[1];
                (v_acc += v_r);
                V v_z = (v_port ? ((((v_i % V(2)) ? V(1) : (-V(1))) * v_mr) * V(0.32)) : ((((v_i % V(2)) ? V(1) : (-V(1))) * v_mr) * V(0.12)));
                v_cs.invoke(L"push"_k, {(v_port ? list({((v_W / V(2)) + (v_z * v_k)), ((v_H / V(2)) + (v_acc * v_k))}) : list({((v_W / V(2)) + (v_acc * v_k)), ((v_H / V(2)) + (v_z * v_k))}))});
                (v_acc += (v_r + v_gap));
                return {};
            })});
            V v_out = v_tout({v_env});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                if(V(v_lt < v_ts[v_i])){
                    continue;
                }
                V v_ang = V(0);
                for(V v_j = v_i; V(v_j < v_n); (v_j++)){
                    verifyBudget();
                    if(V(v_lt >= v_ts[v_j])){
                        (v_ang += ((V(360) * (V(1) - v_E[L"inOutCubic"_k]({v_clamp({((v_lt - v_ts[v_j]) / V(0.62))})}))) * (V(v_j == v_i) ? V(1) : ((v_rs[v_j] / v_rs[v_i]) * V(0.35)))));
                    }
                }
                (v_ang *= (((v_i % V(2)) ? (-V(1)) : V(1)) * v_Pm[L"dir"_k]));
                V v_pop = v_E[L"outBack"_k]({v_clamp({((v_lt - v_ts[v_i]) / V(0.3))}), V(1.8)});
                V v_r = (((v_rs[v_i] * v_k) * v_pop) * v_out);
                V item138 = v_cs[v_i];
                V v_cx = item138[0u];
                V v_cy = item138[1u];
                V v_fill = (V(v_Pm[L"fillMode"_k] == L"ink"_v) ? v_sc[L"ink"_k] : (V(v_Pm[L"fillMode"_k] == L"ring"_v) ? V(nullptr) : ((v_i % V(2)) ? v_sc[L"accent"_k] : v_sc[L"ink"_k])));
                V v_rimC = ([&](V t)->V{return bool(t) ? t : v_accOn({v_sc});})(v_fill);
                if(V(v_r > V(1))){
                    V v_nt = maximum({V(10), round(((v_TAU * v_rs[v_i]) * V(6)))});
                    V v_th = (v_r * V(0.12));
                    V v_pts = list({});
                    for(V v_t = V(0); V(v_t < v_nt); (v_t++)){
                        verifyBudget();
                        V v_a0 = ((((v_t / v_nt) * V(360)) + v_ang) * v_DEG);
                        V v_w = (v_TAU / v_nt);
                        v_pts.invoke(L"push"_k, {list({(v_cx + (V(std::cos(((v_a0 - (v_w * V(0.25)))).number())) * v_r)), (v_cy + (V(std::sin(((v_a0 - (v_w * V(0.25)))).number())) * v_r))}), list({(v_cx + (V(std::cos(((v_a0 - (v_w * V(0.15)))).number())) * (v_r + v_th))), (v_cy + (V(std::sin(((v_a0 - (v_w * V(0.15)))).number())) * (v_r + v_th)))}), list({(v_cx + (V(std::cos(((v_a0 + (v_w * V(0.15)))).number())) * (v_r + v_th))), (v_cy + (V(std::sin(((v_a0 + (v_w * V(0.15)))).number())) * (v_r + v_th)))}), list({(v_cx + (V(std::cos(((v_a0 + (v_w * V(0.25)))).number())) * v_r)), (v_cy + (V(std::sin(((v_a0 + (v_w * V(0.25)))).number())) * v_r))})});
                    }
                    v_env.invoke(L"poly"_k, {v_pts, v_rimC, V(1), V(false)});
                    if(v_fill){
                        v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_r * V(0.96)), v_fill, V(nullptr), V(0), V(1), V(false)});
                    }else{
                        v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_r * V(0.93)), v_sc[L"bg"_k], V(nullptr), V(0), V(1), V(false)});
                    }
                    v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_r * V(0.86)), V(nullptr), (v_fill ? v_onCol({v_sc, v_fill}) : v_rimC), maximum({V(1), (v_r * V(0.02))}), V(0.35), V(false)});
                }
                V v_tc = (v_fill ? v_onCol({v_sc, v_fill}) : v_sc[L"fg"_k]);
                V v_it = record({{L"text"_k, v_txt[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, ((v_k * v_pop) * v_tk[v_i])}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"rot"_k, v_ang}, {L"lead"_k, V(1.05)}, {L"track"_k, V(0.02)}, {L"color"_k, v_tc}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            return v_bb;
        })}
    }), v_P});
    v_reg({L"knCollide"_v, record({
        {L"name"_k, L"正面衝突"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"splitHalves"_v},
        {L"fits"_k, formula([=](Arguments args139) mutable -> V {
            V v_n = args139[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3.5)}, {L"pop"_k, V(0.3)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args140) mutable -> V {
            V v_rng = args140[0];
            V v_cut = args140[1];
            V v_st = args140[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"acc"_k, v_rng.invoke(L"pick"_k, {list({L"A"_v, L"B"_v, L"none"_v})})}, {L"spark"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.28), V(0.36)})}});
        })},
        {L"render"_k, formula([=](Arguments args141) mutable -> V {
            V v_env = args141[0];
            V item142 = v_env;
            V v_W = item142[L"W"_k];
            V v_H = item142[L"H"_k];
            V v_sc = item142[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_all = v_unitsOf({v_c, V(8), V(2)});
            V v_lat = v_hasLatin({v_c[L"text"_k]});
            V v_best = V(1);
            V v_bd = V(1000000000);
            V v_tot = v_all.invoke(L"reduce"_k, {formula([&](Arguments args143) mutable -> V {
                V v_a = args143[0];
                V v_t = args143[1];
                return (v_a + v_gcount({v_t}));
            }), V(0)});
            V v_acc = V(0);
            for(V v_i = V(1); V(v_i < v_all[L"length"_k]); (v_i++)){
                verifyBudget();
                (v_acc += v_gcount({v_all[(v_i - V(1))]}));
                V v_d = V(std::abs(((v_acc - (v_tot / V(2)))).number()));
                if(V(v_d < v_bd)){
                    (v_bd = v_d);
                    (v_best = v_i);
                }
            }
            V v_A = v_all.invoke(L"slice"_k, {V(0), v_best}).invoke(L"join"_k, {(v_lat ? L" "_v : L""_v)});
            V v_B = v_all.invoke(L"slice"_k, {v_best}).invoke(L"join"_k, {(v_lat ? L" "_v : L""_v)});
            V v_tC = v_clamp({((v_c[L"dur"_k] * v_Pm[L"at"_k]) * V(0.65)), V(0.25), V(0.55)});
            V v_d = (v_lt - v_tC);
            V v_accC = v_accOn({v_sc});
            V v_out = v_tout({v_env});
            V v_size;
            V v_pa;
            V v_pb;
            V v_axis;
            if(V(!v_port)){
                V v_g = (v_lat ? V(0.35) : V(0.14));
                V v_full = ((v_A + (v_lat ? L" "_v : L""_v)) + v_B);
                (v_size = minimum({root[L"fitSize"_k]({v_full, v_Pm[L"font"_k], (v_W * V(0.86)), (v_H * V(0.3)), record({{L"track"_k, V(0.02)}})}), (v_H * V(0.24))}));
                V v_wa = (v_em({v_A, v_Pm[L"font"_k], record({{L"track"_k, V(0.02)}})}) * v_size);
                V v_wb = (v_em({v_B, v_Pm[L"font"_k], record({{L"track"_k, V(0.02)}})}) * v_size);
                V v_x0 = ((v_W / V(2)) - (((v_wa + v_wb) + (v_g * v_size)) / V(2)));
                (v_pa = list({(v_x0 + (v_wa / V(2))), (v_H / V(2))}));
                (v_pb = list({(((v_x0 + v_wa) + (v_g * v_size)) + (v_wb / V(2))), (v_H / V(2))}));
                (v_axis = V(0));
            }else{
                (v_size = minimum({root[L"fitSize"_k]({v_A, v_Pm[L"font"_k], (v_W * V(0.86)), (v_H * V(0.2)), record({{L"track"_k, V(0.02)}})}), root[L"fitSize"_k]({v_B, v_Pm[L"font"_k], (v_W * V(0.86)), (v_H * V(0.2)), record({{L"track"_k, V(0.02)}})}), (v_W * V(0.3))}));
                (v_pa = list({(v_W / V(2)), ((v_H / V(2)) - (v_size * V(0.62)))}));
                (v_pb = list({(v_W / V(2)), ((v_H / V(2)) + (v_size * V(0.62)))}));
                (v_axis = V(1));
            }
            V v_D = (v_axis ? (maximum({v_pa[V(1)], (v_H - v_pb[V(1)])}) + (v_size * V(0.7))) : (maximum({(v_pa[V(0)] + ((v_em({v_A, v_Pm[L"font"_k], record({{L"track"_k, V(0.02)}})}) * v_size) / V(2))), ((v_W - v_pb[V(0)]) + ((v_em({v_B, v_Pm[L"font"_k], record({{L"track"_k, V(0.02)}})}) * v_size) / V(2)))}) + (v_size * V(0.2))));
            V v_offA;
            V v_sqA = V(1);
            if(V(v_d < V(0))){
                V v_q = v_clamp({(v_lt / v_tC)});
                (v_offA = ((-v_D) * (V(1) - V(std::pow((v_q).number(), (V(1.6)).number())))));
            }else{
                (v_offA = ((((-v_size) * V(0.28)) * V(std::exp((((-v_d) * V(6))).number()))) * V(std::sin(((v_d * V(15))).number()))));
                (v_sqA = (V(1) - (V(0.22) * V(std::exp((((-v_d) * V(14))).number())))));
            }
            V v_jit = (V(v_d > V(0)) ? ((V(std::exp((((-v_d) * V(9))).number())) * v_size) * V(0.05)) : V(0));
            V v_mk = formula([=](Arguments args144) mutable -> V {
                V v_t = args144[0];
                V v_p = args144[1];
                V v_sgn = args144[2];
                V v_col = args144[3];
                V v_o = (v_offA * v_sgn);
                V v_it = record({{L"text"_k, v_t}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_p[V(0)] + (v_axis ? V(0) : v_o)) + (root[L"rs"_k]({v_c[L"seed"_k], v_env[L"step"_k], v_sgn, V(1)}) * v_jit))}, {L"y"_k, ((v_p[V(1)] + (v_axis ? v_o : V(0))) + (root[L"rs"_k]({v_c[L"seed"_k], v_env[L"step"_k], v_sgn, V(2)}) * v_jit))}, {L"track"_k, V(0.02)}, {L"color"_k, v_col}, {L"mi"_k, V(0)}});
                if(v_axis){
                    (v_it.at(L"sy"_k) = v_sqA);
                }else{
                    (v_it.at(L"sx"_k) = v_sqA);
                }
                return root[L"mainDraw"_k]({v_env, v_it});
            });
            V v_bb = v_mk({v_A, v_pa, V(1), (V(v_Pm[L"acc"_k] == L"A"_v) ? v_accC : v_sc[L"fg"_k])});
            (v_bb = v_UB({v_bb, v_mk({v_B, v_pb, (-V(1)), (V(v_Pm[L"acc"_k] == L"B"_v) ? v_accC : v_sc[L"fg"_k])})}));
            V v_lw = maximum({V(1.5), (v_u * V(0.0028))});
            if(([&](V t)->V{return bool(t) ? V(v_lt > V(0.02)) : t;})(V(v_d < V(0)))){
                V v_q = v_clamp({(v_lt / v_tC)});
                V v_a = ((V(0.7) * v_q) * v_out);
                for(V v_j = V(0); V(v_j < V(5)); (v_j++)){
                    verifyBudget();
                    V v_f = ((((v_j - V(2)) / V(2.2)) * v_size) * V(0.42));
                    V v_len = (v_size * (V(1.2) + (root[L"r"_k]({v_c[L"seed"_k], v_j, V(7)}) * V(1.6))));
                    if(V(!v_axis)){
                        V v_xa = (((v_pa[V(0)] + v_offA) - ((v_em({v_A, v_Pm[L"font"_k]}) * v_size) / V(2))) - (v_size * V(0.2)));
                        V v_xb = (((v_pb[V(0)] - v_offA) + ((v_em({v_B, v_Pm[L"font"_k]}) * v_size) / V(2))) + (v_size * V(0.2)));
                        v_env.invoke(L"line"_k, {list({list({(v_xa - v_len), (v_pa[V(1)] + v_f)}), list({v_xa, (v_pa[V(1)] + v_f)})}), v_sc[L"sub"_k], v_lw, v_a, V(false)});
                        v_env.invoke(L"line"_k, {list({list({v_xb, (v_pb[V(1)] - v_f)}), list({(v_xb + v_len), (v_pb[V(1)] - v_f)})}), v_sc[L"sub"_k], v_lw, v_a, V(false)});
                    }else{
                        V v_ya = ((v_pa[V(1)] + v_offA) - (v_size * V(0.7)));
                        V v_yb = ((v_pb[V(1)] - v_offA) + (v_size * V(0.7)));
                        v_env.invoke(L"line"_k, {list({list({(v_pa[V(0)] + (v_f * V(1.6))), (v_ya - v_len)}), list({(v_pa[V(0)] + (v_f * V(1.6))), v_ya})}), v_sc[L"sub"_k], v_lw, v_a, V(false)});
                        v_env.invoke(L"line"_k, {list({list({(v_pb[V(0)] - (v_f * V(1.6))), v_yb}), list({(v_pb[V(0)] - (v_f * V(1.6))), (v_yb + v_len)})}), v_sc[L"sub"_k], v_lw, v_a, V(false)});
                    }
                }
            }
            if(([&](V t)->V{return bool(t) ? V(v_d < V(0.45)) : t;})(([&](V t)->V{return bool(t) ? V(v_d > V(0)) : t;})(v_Pm[L"spark"_k]))){
                V v_a = ((V(1) - (v_d / V(0.45))) * v_out);
                V v_cx = (v_axis ? (v_W / V(2)) : ((((v_pa[V(0)] + ((v_em({v_A, v_Pm[L"font"_k]}) * v_size) / V(2))) + v_pb[V(0)]) - ((v_em({v_B, v_Pm[L"font"_k]}) * v_size) / V(2))) / V(2)));
                V v_cy = (v_axis ? (v_H / V(2)) : (v_H / V(2)));
                for(V v_j = V(0); V(v_j < V(12)); (v_j++)){
                    verifyBudget();
                    V v_an = (((v_j / V(12)) + (root[L"r"_k]({v_c[L"seed"_k], v_j, V(9)}) * V(0.05))) * v_TAU);
                    V v_r0 = (v_size * (V(0.25) + (v_d * V(2.2))));
                    V v_r1 = (v_r0 + ((v_size * V(0.5)) * v_a));
                    v_env.invoke(L"line"_k, {list({list({(v_cx + (V(std::cos((v_an).number())) * v_r0)), (v_cy + (V(std::sin((v_an).number())) * v_r0))}), list({(v_cx + (V(std::cos((v_an).number())) * v_r1)), (v_cy + (V(std::sin((v_an).number())) * v_r1))})}), v_accC, (v_lw * V(1.4)), v_a, V(false)});
                }
            }
            return v_bb;
        })}
    }), v_P});
    v_reg({L"knTumble"_v, record({
        {L"name"_k, L"箱転がし"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"dominoes"_v},
        {L"fits"_k, formula([=](Arguments args145) mutable -> V {
            V v_n = args145[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3.5)}, {L"pop"_k, V(0.3)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.1)}, {L"wipe"_k, V(0.1)}})},
        {L"plan"_k, formula([=](Arguments args146) mutable -> V {
            V v_rng = args146[0];
            V v_cut = args146[1];
            V v_st = args146[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"box"_k, v_rng.invoke(L"pick"_k, {list({L"plate"_v, L"frame"_v, L"none"_v})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"floor"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args147) mutable -> V {
            V v_env = args147[0];
            V item148 = v_env;
            V v_W = item148[L"W"_k];
            V v_H = item148[L"H"_k];
            V v_sc = item148[L"sc"_k];
            V v_ctx = item148[L"ctx"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_unitsOf({v_c, V(5), V(2)});
            V v_n = v_units[L"length"_k];
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * (v_port ? V(0.4) : V(0.3))), record({{L"maxSize"_k, (v_H * V(0.2))}, {L"track"_k, V(0.02)}, {L"sp"_k, (v_hasLatin({v_c[L"text"_k]}) ? V(0.5) : V(0.3))}, {L"lead"_k, V(1.6)}})});
            V v_size = v_F[L"size"_k];
            V v_pad = (v_size * V(0.14));
            V v_h = (v_size + (v_pad * V(2)));
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.42)}, {L"gap"_k, V(0.36)}})});
            V v_T = V(0.5);
            V v_out = v_tout({v_env});
            V v_accC = v_accOn({v_sc});
            V v_bb = V(nullptr);
            V v_lw = maximum({V(1.5), (v_u * V(0.0025))});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_p = v_F[L"pos"_k][v_i];
                V v_w = (v_p[L"w"_k] + (v_pad * V(2)));
                V v_base = (((v_H / V(2)) + v_p[L"y"_k]) + (v_h / V(2)));
                V v_xF = (((v_W / V(2)) + v_p[L"x"_k]) - (v_w / V(2)));
                if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_F[L"pos"_k][(v_i - V(1))][L"li"_k] != v_p[L"li"_k]);})(V(v_i == V(0))) : t;})(v_Pm[L"floor"_k])){
                    V v_row = v_F[L"pos"_k].invoke(L"filter"_k, {formula([&](Arguments args149) mutable -> V {
                        V v_q = args149[0];
                        return V(v_q[L"li"_k] == v_p[L"li"_k]);
                    })});
                    V v_x0 = ((((v_W / V(2)) + v_row[V(0)][L"x"_k]) - (v_row[V(0)][L"w"_k] / V(2))) - (v_pad * V(3)));
                    V v_x1 = ((((v_W / V(2)) + v_row[(v_row[L"length"_k] - V(1))][L"x"_k]) + (v_row[(v_row[L"length"_k] - V(1))][L"w"_k] / V(2))) + (v_pad * V(3)));
                    V v_e = (v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.4))})}) * v_out);
                    v_env.invoke(L"line"_k, {list({list({(v_x1 - ((v_x1 - v_x0) * v_e)), (v_base + v_lw)}), list({v_x1, (v_base + v_lw)})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                }
                if(V(v_lt < v_ts[v_i])){
                    continue;
                }
                V v_m = minimum({V(3), maximum({V(1), V(std::ceil((((v_W - v_xF) / (V(2) * (v_w + v_h)))).number()))})});
                V v_steps = (V(4) * v_m);
                V v_Tm = (v_T * (V(0.7) + (V(0.3) * v_m)));
                V v_q = (v_clamp({((v_lt - v_ts[v_i]) / v_Tm)}) * v_steps);
                V v_j = minimum({(v_steps - V(1)), V(std::floor((v_q).number()))});
                V v_f = (V(v_q >= v_steps) ? V(1) : (v_q - v_j));
                V v_xL = (v_xF + ((v_m * V(2)) * (v_w + v_h)));
                for(V v_s2 = V(0); V(v_s2 < v_j); (v_s2++)){
                    verifyBudget();
                    (v_xL -= ((v_s2 % V(2)) ? v_w : v_h));
                }
                V v_fw = ((v_j % V(2)) ? v_h : v_w);
                V v_fh = ((v_j % V(2)) ? v_w : v_h);
                V v_ph = ((-V(90)) * v_E[L"inOutSine"_k]({v_f}));
                V item150 = v_rotV({(v_fw / V(2)), ((-v_fh) / V(2)), v_ph});
                V v_dx = item150[0u];
                V v_dy = item150[1u];
                V v_cx = (v_xL + v_dx);
                V v_cy = (v_base + v_dy);
                V v_rot = (((-V(90)) * v_j) + v_ph);
                V v_done = V(v_q >= v_steps);
                V v_land = (v_done ? ((v_lt - v_ts[v_i]) - v_Tm) : (-V(1)));
                V v_sq = (V(v_land >= V(0)) ? (V(std::exp((((-v_land) * V(14))).number())) * V(0.1)) : V(0));
                if(V(v_Pm[L"box"_k] != L"none"_v)){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_cx, (v_cy + ((v_sq * v_h) * V(0.5)))});
                    v_ctx.invoke(L"rotate"_k, {(v_rot * v_DEG)});
                    v_ctx.invoke(L"scale"_k, {(V(1) + (v_sq * V(0.5))), (V(1) - v_sq)});
                    if(V(v_Pm[L"box"_k] == L"plate"_v)){
                        v_env.invoke(L"rect"_k, {((-v_w) / V(2)), ((-v_h) / V(2)), v_w, v_h, (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"ink"_k]), v_out, V(false)});
                    }else{
                        v_env.invoke(L"rrect"_k, {((-v_w) / V(2)), ((-v_h) / V(2)), v_w, v_h, V(2), V(nullptr), v_out, V(false), v_sc[L"fg"_k], v_lw});
                    }
                    v_ctx.invoke(L"restore"_k);
                }
                V v_plate = V(v_Pm[L"box"_k] == L"plate"_v);
                V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, (v_cy + ((v_sq * v_h) * V(0.5)))}, {L"rot"_k, v_rot}, {L"sx"_k, (V(1) + (v_sq * V(0.5)))}, {L"sy"_k, (V(1) - v_sq)}, {L"track"_k, V(0.02)}, {L"color"_k, (v_plate ? v_onCol({v_sc, (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"ink"_k])}) : (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"fg"_k]))}, {L"plain"_k, v_plate}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}, {L"noHold"_k, V(!v_done)}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            return v_bb;
        })}
    }), v_P});
    v_reg({L"knReflow"_v, record({
        {L"name"_k, L"縦から横へ"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"halfVertical"_v},
        {L"fits"_k, formula([=](Arguments args151) mutable -> V {
            V v_n = args151[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2.5)}, {L"blur"_k, V(1)}, {L"pop"_k, V(0.4)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args152) mutable -> V {
            V v_rng = args152[0];
            V v_cut = args152[1];
            V v_st = args152[2];
            V v_port = V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
            V v_lat = regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_cut[L"text"_k]});
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"dir"_k, (([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.5)}) : t;})(([&](V t)->V{return bool(t) ? v_port : t;})(V(!v_lat))) ? L"h2v"_v : L"v2h"_v)}, {L"swirl"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.36), V(0.46)})}});
        })},
        {L"render"_k, formula([=](Arguments args153) mutable -> V {
            V v_env = args153[0];
            V item154 = v_env;
            V v_W = item154[L"W"_k];
            V v_H = item154[L"H"_k];
            V v_sc = item154[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_lat = v_hasLatin({v_c[L"text"_k]});
            V v_t0 = (v_lat ? v_flat({v_c[L"text"_k]}) : v_strip({v_c[L"text"_k]}));
            V v_chars = flatten({v_t0});
            V v_n = v_chars[L"length"_k];
            V v_vCols = (V(v_n <= (v_port ? V(7) : V(5))) ? V(1) : (V(v_n <= V(12)) ? V(2) : V(3)));
            V v_per = V(std::ceil(((v_n / v_vCols)).number()));
            V v_vt = list({});
            for(V v_i = V(0); V(v_i < v_n); (v_i += v_per)){
                verifyBudget();
                v_vt.invoke(L"push"_k, {v_chars.invoke(L"slice"_k, {v_i, (v_i + v_per)}).invoke(L"join"_k, {L""_v})});
            }
            V v_vtext = v_vt.invoke(L"join"_k, {L"\n"_v});
            V v_htext = root[L"splitLines"_k]({v_t0, (v_lat ? (v_port ? V(13) : V(20)) : (v_port ? V(7) : V(14)))});
            V v_sv = minimum({root[L"fitSize"_k]({v_vtext, v_Pm[L"font"_k], (v_W * V(0.5)), (v_H * V(0.8)), record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.04)}})}), (v_W * V(0.3))});
            V v_sh = minimum({root[L"fitSize"_k]({v_htext, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.4)), record({{L"lead"_k, V(1.25)}, {L"track"_k, V(0.04)}})}), (v_H * V(0.24))});
            V v_LV = root[L"layoutText"_k]({record({{L"text"_k, v_vtext}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sv}, {L"vertical"_k, V(true)}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.04)}})}).invoke(L"filter"_k, {formula([&](Arguments args155) mutable -> V {
                V v_g = args155[0];
                return v_g[L"ch"_k].invoke(L"trim"_k);
            })});
            V v_LH = root[L"layoutText"_k]({record({{L"text"_k, v_htext}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sh}, {L"lead"_k, V(1.25)}, {L"track"_k, V(0.04)}})}).invoke(L"filter"_k, {formula([&](Arguments args156) mutable -> V {
                V v_g = args156[0];
                return v_g[L"ch"_k].invoke(L"trim"_k);
            })});
            V v_A = (V(v_Pm[L"dir"_k] == L"h2v"_v) ? v_LH : v_LV);
            V v_B = (V(v_Pm[L"dir"_k] == L"h2v"_v) ? v_LV : v_LH);
            V v_sA = (V(v_Pm[L"dir"_k] == L"h2v"_v) ? v_sh : v_sv);
            V v_sB = (V(v_Pm[L"dir"_k] == L"h2v"_v) ? v_sv : v_sh);
            V v_tR = v_clamp({(v_c[L"dur"_k] * v_Pm[L"at"_k]), V(0.5), V(1.5)});
            V v_m = minimum({v_A[L"length"_k], v_B[L"length"_k]});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < v_m); (v_i++)){
                verifyBudget();
                V v_a = v_A[v_i];
                V v_b = v_B[v_i];
                V v_q = v_E[L"inOutCubic"_k]({v_clamp({(((v_lt - v_tR) - (v_i * minimum({V(0.05), (V(0.5) / v_m)}))) / V(0.5))})});
                V v_ax = (((v_W / V(2)) + v_a[L"x"_k]) + v_a[L"vx"_k]);
                V v_ay = (((v_H / V(2)) + v_a[L"y"_k]) + v_a[L"vy"_k]);
                V v_bx = (((v_W / V(2)) + v_b[L"x"_k]) + v_b[L"vx"_k]);
                V v_by = (((v_H / V(2)) + v_b[L"y"_k]) + v_b[L"vy"_k]);
                V v_mx = ((v_ax + v_bx) / V(2));
                V v_my = ((v_ay + v_by) / V(2));
                V v_dx = (v_bx - v_ax);
                V v_dy = (v_by - v_ay);
                V v_L = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot((v_dx).number(), (v_dy).number())));
                V v_k = ((v_Pm[L"swirl"_k] * V(0.35)) * ((v_i % V(2)) ? V(1) : V(0.6)));
                V v_cx = (v_mx - (((v_dy / v_L) * v_L) * v_k));
                V v_cy = (v_my + (((v_dx / v_L) * v_L) * v_k));
                V v_x = (((((V(1) - v_q) * (V(1) - v_q)) * v_ax) + (((V(2) * (V(1) - v_q)) * v_q) * v_cx)) + ((v_q * v_q) * v_bx));
                V v_y = (((((V(1) - v_q) * (V(1) - v_q)) * v_ay) + (((V(2) * (V(1) - v_q)) * v_q) * v_cy)) + ((v_q * v_q) * v_by));
                V v_r0 = (v_a[L"r90"_k] ? V(90) : V(0));
                V v_r1 = (v_b[L"r90"_k] ? V(90) : V(0));
                V v_it = record({{L"text"_k, v_a[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_lerp({(v_sA * ([&](V t)->V{return bool(t) ? t : V(1);})(v_a[L"fs"_k])), (v_sB * ([&](V t)->V{return bool(t) ? t : V(1);})(v_b[L"fs"_k])), v_q})}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, (v_lerp({v_r0, v_r1, v_q}) + (((v_Pm[L"swirl"_k] * V(180)) * v_bellK({v_q})) * V(0.25)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(0.4))}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            return v_bb;
        })}
    }), v_P});
    v_reg({L"knPadGrid"_v, record({
        {L"name"_k, L"パッド"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"gridCells"_v},
        {L"fits"_k, formula([=](Arguments args157) mutable -> V {
            V v_n = args157[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"pop"_k, V(0.8)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args158) mutable -> V {
            V v_rng = args158[0];
            V v_cut = args158[1];
            V v_st = args158[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"round"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"flash"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"ink"_v})})}, {L"beat"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args159) mutable -> V {
            V v_env = args159[0];
            V item160 = v_env;
            V v_W = item160[L"W"_k];
            V v_H = item160[L"H"_k];
            V v_sc = item160[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_unitsOf({v_c, V(6), minimum({V(6), maximum({V(2), V(std::ceil(((v_gcount({v_c[L"text"_k]}) / V(4))).number()))})})});
            V v_n = v_units[L"length"_k];
            V v_cols = (v_port ? (V(v_n <= V(3)) ? V(1) : V(2)) : (V(v_n <= V(3)) ? v_n : (V(v_n == V(4)) ? V(2) : V(3))));
            V v_rows = V(std::ceil(((v_n / v_cols)).number()));
            V v_gw = (v_W * (v_port ? V(0.84) : V(0.86)));
            V v_gh = (v_H * (v_port ? V(0.62) : V(0.72)));
            V v_g = (v_u * V(0.02));
            V v_cw = ((v_gw - (v_g * (v_cols - V(1)))) / v_cols);
            V v_chh = minimum({((v_gh - (v_g * (v_rows - V(1)))) / v_rows), (v_cw * (v_port ? V(0.8) : V(0.75)))});
            V v_x0 = ((v_W / V(2)) - (v_gw / V(2)));
            V v_y0 = ((v_H / V(2)) - (((v_chh * v_rows) + (v_g * (v_rows - V(1)))) / V(2)));
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.45)}, {L"gap"_k, V(0.34)}})});
            V v_out = v_tout({v_env});
            V v_flashC = (V(v_Pm[L"flash"_k] == L"ink"_v) ? v_sc[L"ink"_k] : v_accOn({v_sc}));
            V v_lw = maximum({V(1.5), (v_u * V(0.003))});
            V v_bb = V(nullptr);
            V v_sizes = v_units.invoke(L"map"_k, {formula([&](Arguments args161) mutable -> V {
                V v_t = args161[0];
                return minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_cw * V(0.8)), (v_chh * V(0.62)), record({{L"track"_k, V(0.02)}})}), (v_chh * V(0.5))});
            })});
            V v_sz = (minimum(flatten({v_sizes}).items()) * V(1.25));
            for(V v_i = V(0); V(v_i < (v_cols * v_rows)); (v_i++)){
                verifyBudget();
                V v_r = V(std::floor(((v_i / v_cols)).number()));
                V v_q = (v_i % v_cols);
                V v_x = (v_x0 + (v_q * (v_cw + v_g)));
                V v_y = (v_y0 + (v_r * (v_chh + v_g)));
                V v_e = (v_E[L"outBack"_k]({v_clamp({((v_lt - (v_i * V(0.04))) / V(0.3))}), V(1.4)}) * v_out);
                if(V(v_e <= V(0.01))){
                    continue;
                }
                V v_ix = (v_x + ((v_cw / V(2)) * (V(1) - v_e)));
                V v_iy = (v_y + ((v_chh / V(2)) * (V(1) - v_e)));
                v_env.invoke(L"rrect"_k, {v_ix, v_iy, (v_cw * v_e), (v_chh * v_e), (v_Pm[L"round"_k] ? (v_chh * V(0.12)) : V(0)), V(nullptr), V(1), V(false), v_sc[L"sub"_k], v_lw});
                if(([&](V t)->V{return bool(t) ? t : V(v_lt < v_ts[v_i]);})(V(v_i >= v_n))){
                    continue;
                }
                V v_fl = V(std::exp((((-(v_lt - v_ts[v_i])) * V(6))).number()));
                if(([&](V t)->V{return bool(t) ? V((v_env[L"beat"_k][L"index"_k] % v_n) == v_i) : t;})(([&](V t)->V{return bool(t) ? V(v_lt > (v_ts[(v_n - V(1))] + V(0.4))) : t;})(([&](V t)->V{return bool(t) ? v_env[L"beat"_k] : t;})(v_Pm[L"beat"_k])))){
                    (v_fl = maximum({v_fl, (V(0.55) * V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(7))).number())))}));
                }
                V v_pf = (V(0.1) + (V(0.9) * v_fl));
                v_env.invoke(L"rrect"_k, {(v_x + v_lw), (v_y + v_lw), (v_cw - (v_lw * V(2))), (v_chh - (v_lw * V(2))), (v_Pm[L"round"_k] ? (v_chh * V(0.12)) : V(0)), v_flashC, (v_pf * v_out), V(false)});
                V v_tc = (V(v_pf > V(0.5)) ? v_onCol({v_sc, v_flashC}) : v_sc[L"fg"_k]);
                V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (minimum({v_sizes[v_i], v_sz}) * (V(1) + (V(0.12) * V(std::exp((((-(v_lt - v_ts[v_i])) * V(12))).number())))))}, {L"x"_k, (v_x + (v_cw / V(2)))}, {L"y"_k, (v_y + (v_chh / V(2)))}, {L"track"_k, V(0.02)}, {L"color"_k, v_tc}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            return v_bb;
        })}
    }), v_P});
}
}
