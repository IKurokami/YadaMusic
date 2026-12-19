// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_kineticA
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_kineticA(V root){
    V v_splitUnit=deferred();
    V v_unitsOf=deferred();
    V v_onsets=deferred();
    V v_partitions=deferred();
    V v_flowUnits=deferred();
    V v_wordTimes=deferred();
    V v_axis=deferred();
    V v_cornerSpot=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2kineticA"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_LAY = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, v_def, v_P});
    });
    V v_DEC = formula([=](Arguments args2) mutable -> V {
        V v_key = args2[0];
        V v_def = args2[1];
        return root[L"register"_k]({L"decor"_v, v_key, v_def, v_P});
    });
    V v_U = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_isPort = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return V(v_env[L"H"_k] > (v_env[L"W"_k] * V(1.08)));
    });
    V v_isTall = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return V(v_env[L"W"_k] < (v_env[L"H"_k] * V(1.45)));
    });
    V v_strip = formula([=](Arguments args6) mutable -> V {
        V v_t = args6[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_hasLatin = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t))});
    });
    V v_gcount = formula([=](Arguments args8) mutable -> V {
        V v_t = args8[0];
        return flatten({v_strip({v_t})})[L"length"_k];
    });
    V v_fontsOf = formula([=](Arguments args9) mutable -> V {
        V v_st = args9[0];
        V v_roles = args9[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_tout = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_em = formula([=](Arguments args11) mutable -> V {
        V v_text = args11[0];
        V v_font = args11[1];
        V v_o = args11[2];
        return (root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, V(100)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_o)})})[L"w"_k] / V(100));
    });
    V v_UB = formula([=](Arguments args12) mutable -> V {
        V v_a = args12[0];
        V v_b = args12[1];
        return root[L"unionBB"_k]({v_a, v_b});
    });
    V v_miAt = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        V v_t = args13[1];
        return (maximum({V(0), v_t}) / maximum({V(0.005), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])}));
    });
    V v_rotV = formula([=](Arguments args14) mutable -> V {
        V v_x = args14[0];
        V v_y = args14[1];
        V v_a = args14[2];
        V v_c = V(std::cos(((v_a * v_DEG)).number()));
        V v_s = V(std::sin(((v_a * v_DEG)).number()));
        return list({((v_x * v_c) - (v_y * v_s)), ((v_x * v_s) + (v_y * v_c))});
    });
    V v_sprg = formula([=](Arguments args15) mutable -> V {
        V v_t = args15[0];
        V v_k = fallback(args15[1], V(7));
        V v_f = fallback(args15[2], V(18));
        return (V(v_t <= V(0)) ? V(1) : (V(std::exp((((-v_k) * v_t)).number())) * V(std::cos(((v_f * v_t)).number()))));
    });
    V v_spr = formula([=](Arguments args16) mutable -> V {
        V v_t = args16[0];
        V v_k = fallback(args16[1], V(8));
        V v_f = fallback(args16[2], V(14));
        return (V(1) - v_sprg({v_t, v_k, v_f}));
    });
    V v_pls = formula([=](Arguments args17) mutable -> V {
        V v_t = args17[0];
        V v_k = fallback(args17[1], V(7));
        V v_f = fallback(args17[2], V(16));
        return (V(v_t <= V(0)) ? V(0) : (V(std::exp((((-v_k) * v_t)).number())) * V(std::sin(((v_f * v_t)).number()))));
    });
    V v_accOn = formula([=](Arguments args18) mutable -> V {
        V v_sc = args18[0];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.7)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
    });
    V v_subOn = formula([=](Arguments args19) mutable -> V {
        V v_sc = args19[0];
        return (V(root[L"contrast"_k]({v_sc[L"sub"_k], v_sc[L"bg"_k]}) >= V(1.4)) ? v_sc[L"sub"_k] : v_sc[L"fg"_k]);
    });
    V v_EB = record({{L"cut"_k, V(3)}, {L"blur"_k, V(0.7)}, {L"pop"_k, V(0.7)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.3)}});
    V v_unitCache = cache();
    bindFormula(v_splitUnit, [=](Arguments args20) mutable -> V {
        V v_s = args20[0];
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
    bindFormula(v_unitsOf, [=](Arguments args21) mutable -> V {
        V v_cut = args21[0];
        V v_maxU = fallback(args21[1], V(6));
        V v_minU = fallback(args21[2], V(1));
        V v_text = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k]));
        V v_key = ((((((v_text + L"\u0002"_v) + ([&](V t)->V{return bool(t) ? t : list({});})(v_cut[L"words"_k]).invoke(L"join"_k, {L"\u0001"_v})) + L"\u0002"_v) + v_maxU) + L":"_v) + v_minU);
        V v_w = v_unitCache.invoke(L"get"_k, {v_key});
        if(v_w){
            return v_w;
        }
        V v_lat = v_hasLatin({v_text});
        (v_w = (([&](V t)->V{return bool(t) ? v_cut[L"words"_k][L"length"_k] : t;})(v_cut[L"words"_k]) ? v_cut[L"words"_k] : (root[L"chunkText"_k] ? root[L"chunkText"_k]({v_text}) : v_text.invoke(L"split"_k, {regex(L"\\s+", L"")}))).invoke(L"map"_k, {formula([&](Arguments args22) mutable -> V {
            V v_s = args22[0];
            return string(v_s).invoke(L"trim"_k);
        })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}));
        if(V(v_strip({v_w.invoke(L"join"_k, {L""_v})}) != v_strip({v_text}))){
            (v_w = (root[L"chunkText"_k] ? root[L"chunkText"_k]({v_text}).invoke(L"map"_k, {formula([&](Arguments args23) mutable -> V {
                V v_s = args23[0];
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
            v_w.invoke(L"forEach"_k, {formula([&](Arguments args24) mutable -> V {
                V v_s = args24[0];
                V v_i = args24[1];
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
    bindFormula(v_onsets, [=](Arguments args25) mutable -> V {
        V v_env = args25[0];
        V v_n = args25[1];
        V v_o = fallback(args25[2], record());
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
            V sourceentry26 = v_beats;
            for(V entry26 : sourceentry26.each()){
                verifyBudget();
                V v_b = entry26;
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
    V v_curIdx = formula([=](Arguments args27) mutable -> V {
        V v_ts = args27[0];
        V v_t = args27[1];
        V v_k = (-V(1));
        for(V v_i = V(0); V(v_i < v_ts[L"length"_k]); (v_i++)){
            verifyBudget();
            if(V(v_t >= v_ts[v_i])){
                (v_k = v_i);
            }
        }
        return v_k;
    });
    bindFormula(v_partitions, [=](Arguments args28) mutable -> V {
        V v_n = args28[0];
        V v_L = args28[1];
        V v_out = list({});
        auto* state_v_rec_1 = pool->make(V{});
        (*state_v_rec_1) = formula([=](Arguments args29) mutable -> V {
            V v_start = args29[0];
            V v_left = args29[1];
            V v_acc = args29[2];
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
    bindFormula(v_flowUnits, [=](Arguments args30) mutable -> V {
        V v_units = args30[0];
        V v_font = args30[1];
        V v_maxW = args30[2];
        V v_maxH = args30[3];
        V v_o = fallback(args30[4], record());
        V v_lat = v_units.invoke(L"some"_k, {v_hasLatin});
        V v_sp = (V((v_o[L"sp"_k]).present()) ? v_o[L"sp"_k] : (v_lat ? V(0.32) : V(0.08)));
        V v_lead = ([&](V t)->V{return bool(t) ? t : V(1.22);})(v_o[L"lead"_k]);
        V v_track = ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"track"_k]);
        V v_ws = v_units.invoke(L"map"_k, {formula([&](Arguments args31) mutable -> V {
            V v_t = args31[0];
            return v_em({v_t, v_font, record({{L"track"_k, v_track}})});
        })});
        V v_n = v_units[L"length"_k];
        V v_best = V(nullptr);
        for(V v_L = V(1); V(v_L <= minimum({v_n, ([&](V t)->V{return bool(t) ? t : V(4);})(v_o[L"maxLines"_k])})); (v_L++)){
            verifyBudget();
            V v_bp = V(nullptr);
            V v_bw = V(1000000000);
            V sourceentry32 = v_partitions({v_n, v_L}).invoke(L"slice"_k, {V(0), V(80)});
            for(V entry32 : sourceentry32.each()){
                verifyBudget();
                V v_pt = entry32;
                V v_lw = v_pt.invoke(L"map"_k, {formula([&](Arguments args33) mutable -> V {
                    V item34 = args33[0];
                    V v_a = item34[0u];
                    V v_b = item34[1u];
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
        v_best[L"pt"_k].invoke(L"forEach"_k, {formula([&](Arguments args35) mutable -> V {
            V item36 = args35[0];
            V v_a = item36[0u];
            V v_b = item36[1u];
            V v_li = args35[1];
            V v_y = (((v_li - ((v_best[L"L"_k] - V(1)) / V(2))) * v_lead) * v_size);
            V v_x = (((-v_best[L"lw"_k][v_li]) * v_size) / V(2));
            for(V v_i = v_a; V(v_i < v_b); (v_i++)){
                verifyBudget();
                V v_w = (v_ws[v_i] * v_size);
                (v_pos.at(v_i) = record({{L"x"_k, (v_x + (v_w / V(2)))}, {L"y"_k, v_y}, {L"w"_k, v_w}, {L"li"_k, v_li}, {L"a"_k, v_a}, {L"b"_k, (v_b - V(1))}}));
                (v_x += (v_w + (v_sp * v_size)));
            }
            return {};
        })});
        return record({{L"size"_k, v_size}, {L"pos"_k, v_pos}, {L"L"_k, v_best[L"L"_k]}, {L"w"_k, (maximum(flatten({v_best[L"lw"_k]}).items()) * v_size)}, {L"h"_k, (((v_best[L"L"_k] * v_lead) - (v_lead - V(1))) * v_size)}, {L"ws"_k, v_ws}, {L"sp"_k, v_sp}, {L"lw"_k, v_best[L"lw"_k].invoke(L"map"_k, {formula([&](Arguments args37) mutable -> V {
            V v_v = args37[0];
            return (v_v * v_size);
        })})}, {L"pt"_k, v_best[L"pt"_k]}});
    });
    V v_keyOf = formula([=](Arguments args38) mutable -> V {
        V v_units = args38[0];
        V v_r = fallback(args38[1], V(0));
        V v_g = v_units.invoke(L"map"_k, {v_gcount});
        V v_m = maximum(flatten({v_g}).items());
        V v_c = list({});
        v_g.invoke(L"forEach"_k, {formula([&](Arguments args39) mutable -> V {
            V v_v = args39[0];
            V v_i = args39[1];
            if(V(v_v == v_m)){
                v_c.invoke(L"push"_k, {v_i});
            }
            return {};
        })});
        return v_c[((v_r | V(0)) % v_c[L"length"_k])];
    });
    V v_wu = formula([=](Arguments args40) mutable -> V {
        V v_env = args40[0];
        V v_mxL = args40[1];
        V v_mxP = args40[2];
        V v_mn = fallback(args40[3], V(2));
        V v_mx = (v_isPort({v_env}) ? v_mxP : v_mxL);
        return v_unitsOf({v_env[L"cut"_k], v_mx, v_clamp({V(std::ceil(((v_gcount({v_env[L"cut"_k][L"text"_k]}) / (v_isTall({v_env}) ? V(4) : V(6)))).number())), minimum({v_mn, v_mx}), v_mx})});
    });
    V v_fnt = formula([=](Arguments args41) mutable -> V {
        V v_rng = args41[0];
        V v_st = args41[1];
        V v_roles = args41[2];
        return v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, ([&](V t)->V{return bool(t) ? t : list({L"display"_v});})(v_roles)})});
    });
    v_LAY({L"kzShove"_v, record({
        {L"name"_k, L"押し出し列"_v},
        {L"en"_k, L"Shove Along"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"marquee"_v},
        {L"fits"_k, formula([=](Arguments args42) mutable -> V {
            V v_n = args42[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args43) mutable -> V {
            V v_rng = args43[0];
            V v_cut = args43[1];
            V v_st = args43[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st})}, {L"hot"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"mark"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"from"_k, v_rng.invoke(L"pick"_k, {list({L"side"_v, L"side"_v, L"diag"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args44) mutable -> V {
            V v_env = args44[0];
            V item45 = v_env;
            V v_W = item45[L"W"_k];
            V v_H = item45[L"H"_k];
            V v_sc = item45[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(5), V(6)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.45)}, {L"gap"_k, V(0.36)}})});
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * (v_port ? V(0.5) : V(0.44))), record({{L"maxLines"_k, (v_isTall({v_env}) ? V(4) : V(2))}, {L"maxSize"_k, (v_H * (v_port ? V(0.12) : V(0.2)))}, {L"track"_k, V(0.02)}})});
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_size = v_F[L"size"_k];
            V v_fly = V(0.13);
            V v_accC = v_accOn({v_sc});
            V v_out = v_tout({v_env});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_offOf = formula([=](Arguments args46) mutable -> V {
                V v_a = args46[0];
                V v_j = args46[1];
                return ((-(((v_F[L"pos"_k][v_a][L"x"_k] - (v_F[L"pos"_k][v_a][L"w"_k] / V(2))) + v_F[L"pos"_k][v_j][L"x"_k]) + (v_F[L"pos"_k][v_j][L"w"_k] / V(2)))) / V(2));
            });
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_k); (v_i++)){
                verifyBudget();
                V v_p = v_F[L"pos"_k][v_i];
                V v_a = v_p[L"a"_k];
                V v_j = minimum({v_k, v_p[L"b"_k]});
                V v_hit = (v_ts[v_j] + v_fly);
                V v_oNew = v_offOf({v_a, v_j});
                V v_oOld = (V(v_j > v_a) ? v_offOf({v_a, (v_j - V(1))}) : v_oNew);
                V v_d = (v_j - v_i);
                V v_tau = ((v_lt - v_hit) - (v_d * V(0.03)));
                V v_x = ((v_p[L"x"_k] + v_oNew) + ((v_oOld - v_oNew) * v_sprg({v_tau, V(8), V(15)})));
                V v_y = v_p[L"y"_k];
                V v_sx = V(1);
                V v_rot = V(0);
                if(V(v_i == v_j)){
                    V v_f = (V(1) - v_E[L"inQuad"_k]({v_clamp({((v_lt - v_ts[v_i]) / v_fly)})}));
                    (v_x += ((v_W * V(0.75)) * v_f));
                    if(V(v_Pm[L"from"_k] == L"diag"_v)){
                        (v_y -= ((v_size * V(1.2)) * v_f));
                    }
                    if(V(v_tau > V(0))){
                        (v_sx = (V(1) - (V(0.16) * V(std::exp((((-v_tau) * V(13))).number())))));
                        (v_x -= ((v_p[L"w"_k] * (V(1) - v_sx)) / V(2)));
                    }
                }else{
                    (v_rot = (((-V(3.5)) * v_pls({v_tau, V(8), V(18)})) * V(std::pow((V(0.7)).number(), ((v_d - V(1))).number()))));
                }
                V v_col = (V(!v_Pm[L"hot"_k]) ? v_sc[L"fg"_k] : (V(v_i == v_k) ? v_accC : root[L"mix"_k]({v_accC, v_sc[L"fg"_k], v_clamp({(((v_lt - v_ts[(v_i + V(1))]) - v_fly) / V(0.3))})})));
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_cx + v_x)}, {L"y"_k, (v_cy + v_y)}, {L"sx"_k, v_sx}, {L"rot"_k, v_rot}, {L"track"_k, V(0.02)}, {L"color"_k, v_col}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}})})}));
                if(([&](V t)->V{return bool(t) ? V(v_tau < V(0.32)) : t;})(([&](V t)->V{return bool(t) ? V(v_tau > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_j > v_a) : t;})(([&](V t)->V{return bool(t) ? V(v_i == v_j) : t;})(v_Pm[L"mark"_k]))))){
                    V v_q = (v_tau / V(0.32));
                    V v_e = v_E[L"outExpo"_k]({v_q});
                    V v_jx = ((((v_cx + v_p[L"x"_k]) - (v_p[L"w"_k] / V(2))) + v_oOld) - (v_size * V(0.03)));
                    V v_lw = maximum({V(2), (v_u * V(0.004))});
                    V sourceentry47 = list({(-V(1)), V(1)});
                    for(V entry47 : sourceentry47.each()){
                        verifyBudget();
                        V v_s = entry47;
                        V sourceentry48 = list({V(0), V(1)});
                        for(V entry48 : sourceentry48.each()){
                            verifyBudget();
                            V v_m = entry48;
                            V v_y0 = ((v_cy + v_y) + ((v_s * v_size) * (V(0.5) + (V(0.22) * v_e))));
                            V v_y1 = (v_y0 + (((v_s * v_size) * V(0.2)) * (V(1) - v_q)));
                            V v_dx = ((((v_m ? (-V(1)) : V(0.4)) * v_size) * V(0.16)) * (V(0.4) + v_e));
                            v_env.invoke(L"line"_k, {list({list({(v_jx + (v_dx * V(0.5))), v_y0}), list({(v_jx + v_dx), v_y1})}), v_accC, v_lw, ((V(1) - v_q) * v_out), V(false)});
                        }
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzConveyor"_v, record({
        {L"name"_k, L"コンベア"_v},
        {L"en"_k, L"Conveyor Belt"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"marquee"_v},
        {L"fits"_k, formula([=](Arguments args49) mutable -> V {
            V v_n = args49[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args50) mutable -> V {
            V v_rng = args50[0];
            V v_cut = args50[1];
            V v_st = args50[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"key"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"rollers"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"alt"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args51) mutable -> V {
            V v_env = args51[0];
            V item52 = v_env;
            V v_W = item52[L"W"_k];
            V v_H = item52[L"H"_k];
            V v_sc = item52[L"sc"_k];
            V v_ctx = item52[L"ctx"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(5), V(6), V(1)});
            V v_n = v_units[L"length"_k];
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * (v_port ? V(0.5) : V(0.42))), record({{L"maxLines"_k, (v_isTall({v_env}) ? V(3) : V(2))}, {L"maxSize"_k, (v_H * (v_port ? V(0.11) : V(0.17)))}, {L"lead"_k, V(1.75)}, {L"track"_k, V(0.02)}})});
            V v_size = v_F[L"size"_k];
            V v_T = v_clamp({(v_c[L"dur"_k] * V(0.34)), V(0.4), V(0.95)});
            V v_key = v_keyOf({v_units, v_Pm[L"key"_k]});
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_cx = (v_W / V(2));
            V v_cy = ((v_H / V(2)) - (v_size * V(0.12)));
            V v_th = maximum({V(3), (v_size * V(0.07))});
            V v_e0 = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.3))})});
            V v_tHop = (v_T + V(0.16));
            V v_hq = v_clamp({((v_lt - v_tHop) / V(0.36))});
            V v_bb = V(nullptr);
            for(V v_li = V(0); V(v_li < v_F[L"L"_k]); (v_li++)){
                verifyBudget();
                V v_dir = ((([&](V t)->V{return bool(t) ? (v_li % V(2)) : t;})(v_Pm[L"alt"_k]) ? (-V(1)) : V(1)) * v_Pm[L"dir"_k]);
                V v_s = (((v_dir * v_W) * V(1.15)) * (V(1) - v_E[L"outCubic"_k]({v_clamp({((v_lt - (v_li * V(0.06))) / v_T)})})));
                V v_ly = (v_cy + (((v_li - ((v_F[L"L"_k] - V(1)) / V(2))) * V(1.75)) * v_size));
                V v_by = (v_ly + (v_size * V(0.62)));
                v_env.invoke(L"rect"_k, {(V(v_dir > V(0)) ? (v_W * (V(1) - v_e0)) : V(0)), v_by, (v_W * v_e0), v_th, v_subC, (V(0.85) * v_out), V(false)});
                V v_g = (v_size * V(0.8));
                V v_m0 = (V(std::ceil(((v_W / v_g)).number())) + V(1));
                for(V v_m = V(0); V(v_m < minimum({v_m0, V(70)})); (v_m++)){
                    verifyBudget();
                    V v_x = ((((((v_m * v_g) + v_s) % (v_m0 * v_g)) + (v_m0 * v_g)) % (v_m0 * v_g)) - (v_g * V(0.5)));
                    v_env.invoke(L"rect"_k, {v_x, (v_by + v_th), maximum({V(2), (v_size * V(0.03))}), (v_size * V(0.09)), v_subC, ((V(0.55) * v_out) * v_e0), V(false)});
                }
                if(v_Pm[L"rollers"_k]){
                    V sourceentry53 = list({V(0.16), V(0.84)});
                    for(V entry53 : sourceentry53.each()){
                        verifyBudget();
                        V v_rx = entry53;
                        V v_r = (v_size * V(0.2));
                        V v_x = (v_W * v_rx);
                        V v_y = (((v_by + v_th) + (v_size * V(0.14))) + v_r);
                        V v_a = (v_s / v_r);
                        v_env.invoke(L"circle"_k, {v_x, v_y, (v_r * v_e0), V(nullptr), v_subC, maximum({V(2), (v_size * V(0.03))}), (V(0.8) * v_out), V(false)});
                        V sourceentry54 = list({v_a, (v_a + (V(3.141592653589793) / V(2)))});
                        for(V entry54 : sourceentry54.each()){
                            verifyBudget();
                            V v_b = entry54;
                            v_env.invoke(L"line"_k, {list({list({(v_x - ((V(std::cos((v_b).number())) * v_r) * v_e0)), (v_y - ((V(std::sin((v_b).number())) * v_r) * v_e0))}), list({(v_x + ((V(std::cos((v_b).number())) * v_r) * v_e0)), (v_y + ((V(std::sin((v_b).number())) * v_r) * v_e0))})}), v_subC, maximum({V(2), (v_size * V(0.03))}), (V(0.8) * v_out), V(false)});
                        }
                    }
                }
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_p = v_F[L"pos"_k][v_i];
                    if(V(v_p[L"li"_k] != v_li)){
                        continue;
                    }
                    V v_tau = ((v_lt - v_T) - (v_li * V(0.06)));
                    V v_x = ((v_cx + v_p[L"x"_k]) + v_s);
                    V v_y = v_ly;
                    V v_rot = (((-v_dir) * V(5)) * v_pls({v_tau, V(5.5), V(13)}));
                    V v_sy = V(1);
                    V v_col = v_sc[L"fg"_k];
                    if(([&](V t)->V{return bool(t) ? V(v_n > V(1)) : t;})(V(v_i == v_key))){
                        (v_y -= ((v_size * V(0.5)) * V(std::sin(((V(3.141592653589793) * v_hq)).number()))));
                        if(V(v_hq >= V(1))){
                            (v_sy = (V(1) - (V(0.2) * V(std::exp((((-((v_lt - v_tHop) - V(0.36))) * V(12))).number())))));
                            (v_y += ((v_size * (V(1) - v_sy)) * V(0.5)));
                        }
                        if(V(v_hq > V(0.5))){
                            (v_col = v_accC);
                        }
                        V v_me = v_E[L"outExpo"_k]({v_clamp({(((v_lt - v_tHop) - V(0.34)) / V(0.3))})});
                        if(V(v_me > V(0))){
                            v_env.invoke(L"rect"_k, {((v_cx + v_p[L"x"_k]) - ((v_p[L"w"_k] / V(2)) * v_me)), v_by, (v_p[L"w"_k] * v_me), v_th, v_accC, v_out, V(false)});
                        }
                    }
                    if(([&](V t)->V{return bool(t) ? t : V(v_x > (v_W + v_p[L"w"_k]));})(V(v_x < (-v_p[L"w"_k])))){
                        continue;
                    }
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"sy"_k, v_sy}, {L"track"_k, V(0.02)}, {L"color"_k, v_col}, {L"mi"_k, v_i}})})}));
                }
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzSwingKnock"_v, record({
        {L"name"_k, L"スイング打ち"_v},
        {L"en"_k, L"Swing Knock"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wave"_v},
        {L"fits"_k, formula([=](Arguments args55) mutable -> V {
            V v_n = args55[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args56) mutable -> V {
            V v_rng = args56[0];
            V v_cut = args56[1];
            V v_st = args56[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st})}, {L"R"_k, v_rng.invoke(L"pick"_k, {list({V(0.55), V(0.9), V(0.9)})})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(30), V(40)})}, {L"rod"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}});
        })},
        {L"render"_k, formula([=](Arguments args57) mutable -> V {
            V v_env = args57[0];
            V item58 = v_env;
            V v_W = item58[L"W"_k];
            V v_H = item58[L"H"_k];
            V v_sc = item58[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(5), V(6)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.46)}, {L"gap"_k, V(0.42)}})});
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * (v_port ? V(0.46) : V(0.4))), record({{L"maxLines"_k, (v_isTall({v_env}) ? V(4) : V(2))}, {L"maxSize"_k, (v_H * (v_port ? V(0.12) : V(0.19)))}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.02)}})});
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_size = v_F[L"size"_k];
            V v_R = (v_H * v_Pm[L"R"_k]);
            V v_fly = V(0.2);
            V v_cx = (v_W / V(2));
            V v_cy = ((v_H / V(2)) + (v_size * V(0.1)));
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_k); (v_i++)){
                verifyBudget();
                V v_p = v_F[L"pos"_k][v_i];
                V v_tau = (v_lt - v_ts[v_i]);
                V v_ang = (V(v_tau < v_fly) ? (v_Pm[L"amp"_k] * (V(1) - v_E[L"inQuad"_k]({(v_tau / v_fly)}))) : (((-v_Pm[L"amp"_k]) * V(0.2)) * v_pls({(v_tau - v_fly), V(5.5), V(12)})));
                V v_dx = V(0);
                if(([&](V t)->V{return bool(t) ? V(v_F[L"pos"_k][v_k][L"li"_k] == v_p[L"li"_k]) : t;})(V(v_i < v_k))){
                    V v_d = (v_k - v_i);
                    V v_t2 = (((v_lt - v_ts[v_k]) - v_fly) - ((v_d - V(1)) * V(0.05)));
                    V v_w = (v_pls({v_t2, V(6), V(15)}) * V(std::pow((V(0.72)).number(), ((v_d - V(1))).number())));
                    (v_ang += (V(7) * v_w));
                    (v_dx = (((-v_size) * V(0.08)) * v_w));
                }
                V v_px = (v_cx + v_p[L"x"_k]);
                V v_py = ((v_cy + v_p[L"y"_k]) - v_R);
                V v_x = ((v_px + (v_R * V(std::sin(((v_ang * v_DEG)).number())))) + v_dx);
                V v_y = (v_py + (v_R * V(std::cos(((v_ang * v_DEG)).number()))));
                if(v_Pm[L"rod"_k]){
                    V v_ra = ((V(0.7) * (V(1) - v_clamp({(((v_tau - v_fly) - V(0.3)) / V(0.35))}))) * v_out);
                    V v_r0 = (v_R - (v_size * V(0.58)));
                    if(V(v_ra > V(0.01))){
                        v_env.invoke(L"line"_k, {list({list({(v_px + v_dx), v_py}), list({((v_px + (v_r0 * V(std::sin(((v_ang * v_DEG)).number())))) + v_dx), (v_py + (v_r0 * V(std::cos(((v_ang * v_DEG)).number()))))})}), v_subC, maximum({V(1.5), (v_u * V(0.003))}), v_ra, V(false)});
                        v_env.invoke(L"circle"_k, {((v_px + (v_r0 * V(std::sin(((v_ang * v_DEG)).number())))) + v_dx), (v_py + (v_r0 * V(std::cos(((v_ang * v_DEG)).number())))), maximum({V(3), (v_size * V(0.045))}), v_accC, V(nullptr), V(0), v_ra, V(false)});
                    }
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, (-v_ang)}, {L"track"_k, V(0.02)}, {L"color"_k, (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}})})}));
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzReadLens"_v, record({
        {L"name"_k, L"読み点ズーム"_v},
        {L"en"_k, L"Reading Lens"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"mixed"_v},
        {L"fits"_k, formula([=](Arguments args59) mutable -> V {
            V v_n = args59[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args60) mutable -> V {
            V v_rng = args60[0];
            V v_cut = args60[1];
            V v_st = args60[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st, list({L"display"_v, L"serif"_v})})}, {L"mag"_k, v_rng.invoke(L"range"_k, {V(1.45), V(1.7)})}, {L"end"_k, v_rng.invoke(L"pick"_k, {list({L"key"_v, L"even"_v, L"key"_v})})}, {L"dim"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"bar"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"key"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}});
        })},
        {L"render"_k, formula([=](Arguments args61) mutable -> V {
            V v_env = args61[0];
            V item62 = v_env;
            V v_W = item62[L"W"_k];
            V v_H = item62[L"H"_k];
            V v_sc = item62[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(6), V(6)});
            V v_n = v_units[L"length"_k];
            V v_lat = v_hasLatin({v_c[L"text"_k]});
            V v_sp = (v_lat ? V(0.36) : V(0.16));
            V v_lead = V(1.62);
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.5)}, {L"gap"_k, V(0.42)}})});
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * (v_port ? V(0.5) : V(0.42))), record({{L"maxLines"_k, (v_isTall({v_env}) ? V(4) : V(2))}, {L"maxSize"_k, (v_H * (v_port ? V(0.1) : V(0.16)))}, {L"sp"_k, v_sp}, {L"lead"_k, v_lead}})});
            V v_M = v_Pm[L"mag"_k];
            V v_worst = V(0);
            v_F[L"pt"_k].invoke(L"forEach"_k, {formula([&](Arguments args63) mutable -> V {
                V item64 = args63[0];
                V v_a = item64[0u];
                V v_b = item64[1u];
                V v_lw = V(0);
                V v_mw = V(0);
                for(V v_i = v_a; V(v_i < v_b); (v_i++)){
                    verifyBudget();
                    (v_lw += (v_F[L"ws"_k][v_i] + (V(v_i > v_a) ? v_sp : V(0))));
                    (v_mw = maximum({v_mw, v_F[L"ws"_k][v_i]}));
                }
                (v_worst = maximum({v_worst, (v_lw + ((v_M - V(1)) * v_mw))}));
                return {};
            })});
            V v_size = minimum({v_F[L"size"_k], ((v_W * V(0.88)) / v_worst)});
            V v_key = v_keyOf({v_units, v_Pm[L"key"_k]});
            V v_k = maximum({V(0), v_curIdx({v_ts, v_lt})});
            V v_str = v_E[L"outCubic"_k]({v_clamp({(v_lt / V(0.25))})});
            V v_f = (V(v_k >= V(1)) ? ((v_k - V(1)) + v_E[L"inOutCubic"_k]({v_clamp({((v_lt - v_ts[v_k]) / V(0.22))})})) : V(0));
            V v_rf = v_f;
            V v_tE = maximum({(v_ts[(v_n - V(1))] + V(0.25)), minimum({(v_ts[(v_n - V(1))] + V(0.6)), ((v_c[L"dur"_k] - v_c[L"outDur"_k]) - V(0.35))})});
            V v_rel = v_E[L"inOutCubic"_k]({v_clamp({((v_lt - v_tE) / V(0.4))})});
            V v_mag = v_M;
            if(V(v_Pm[L"end"_k] == L"key"_v)){
                (v_f = v_lerp({v_f, v_key, v_rel}));
                (v_mag = v_lerp({v_M, (V(1) + ((v_M - V(1)) * V(0.7))), v_rel}));
            }else{
                (v_str *= (V(1) - v_rel));
            }
            V v_sca = v_units.invoke(L"map"_k, {formula([&](Arguments args65) mutable -> V {
                V v__ = args65[0];
                V v_i = args65[1];
                return (V(1) + (((v_mag - V(1)) * root[L"smooth"_k]({V(0), V(1), v_clamp({(V(1) - V(std::abs(((v_f - v_i)).number())))})})) * v_str));
            })});
            V v_X = list({});
            V v_Y = list({});
            V v_Wd = list({});
            v_F[L"pt"_k].invoke(L"forEach"_k, {formula([&](Arguments args66) mutable -> V {
                V item67 = args66[0];
                V v_a = item67[0u];
                V v_b = item67[1u];
                V v_li = args66[1];
                V v_tot = V(0);
                for(V v_i = v_a; V(v_i < v_b); (v_i++)){
                    verifyBudget();
                    (v_tot += (((v_F[L"ws"_k][v_i] * v_size) * v_sca[v_i]) + (V(v_i > v_a) ? (v_sp * v_size) : V(0))));
                }
                V v_x = ((-v_tot) / V(2));
                for(V v_i = v_a; V(v_i < v_b); (v_i++)){
                    verifyBudget();
                    V v_w = ((v_F[L"ws"_k][v_i] * v_size) * v_sca[v_i]);
                    (v_X.at(v_i) = (((v_W / V(2)) + v_x) + (v_w / V(2))));
                    (v_Wd.at(v_i) = v_w);
                    (v_Y.at(v_i) = ((v_H / V(2)) + (((v_li - ((v_F[L"L"_k] - V(1)) / V(2))) * v_lead) * v_size)));
                    (v_x += (v_w + (v_sp * v_size)));
                }
                return {};
            })});
            V v_accC = v_accOn({v_sc});
            V v_out = v_tout({v_env});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_g = (v_clamp({(V(1) - V(std::abs(((v_f - v_i)).number())))}) * v_str);
                V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * v_sca[v_i])}, {L"x"_k, v_X[v_i]}, {L"y"_k, (v_Y[v_i] - (((v_sca[v_i] - V(1)) * v_size) * V(0.3)))}, {L"color"_k, (V(v_g > V(0.5)) ? v_accC : v_sc[L"fg"_k])}, {L"alpha"_k, (v_Pm[L"dim"_k] ? v_lerp({V(0.42), V(1), maximum({v_clamp({((v_rf - v_i) + V(1))}), v_rel})}) : V(1))}, {L"mi"_k, v_i}});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            if(([&](V t)->V{return bool(t) ? V(v_str > V(0.01)) : t;})(v_Pm[L"bar"_k])){
                V v_a = minimum({(v_n - V(1)), V(std::floor((v_f).number()))});
                V v_b = minimum({(v_n - V(1)), (v_a + V(1))});
                V v_fr = (v_f - v_a);
                V v_hop = (V(v_Y[v_a] != v_Y[v_b]) ? V(std::sin(((V(3.141592653589793) * v_fr)).number())) : V(0));
                V v_ux = v_lerp({v_X[v_a], v_X[v_b], v_fr});
                V v_uw = (v_lerp({v_Wd[v_a], v_Wd[v_b], v_fr}) * (V(1) - (V(0.5) * v_hop)));
                V v_uy = (v_lerp({v_Y[v_a], v_Y[v_b], v_fr}) + (v_size * V(0.66)));
                V v_bh = maximum({V(3), (v_size * V(0.07))});
                v_env.invoke(L"rect"_k, {(v_ux - (v_uw / V(2))), v_uy, v_uw, v_bh, v_accC, ((v_str * v_out) * v_clamp({(v_lt / V(0.2))})), V(false)});
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzGateSwing"_v, record({
        {L"name"_k, L"ゲート開き"_v},
        {L"en"_k, L"Gate Swing"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stack"_v},
        {L"fits"_k, formula([=](Arguments args68) mutable -> V {
            V v_n = args68[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args69) mutable -> V {
            V v_rng = args69[0];
            V v_cut = args69[1];
            V v_st = args69[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st, list({L"display"_v, L"serif"_v})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"left"_v, L"right"_v})})}, {L"up"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"dots"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V item71 = v_env;
            V v_W = item71[L"W"_k];
            V v_H = item71[L"H"_k];
            V v_sc = item71[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(4), V(6)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.46)}, {L"gap"_k, V(0.4)}})});
            V v_ms = v_units.invoke(L"map"_k, {formula([&](Arguments args72) mutable -> V {
                V v_t = args72[0];
                return v_em({v_t, v_Pm[L"font"_k], record({{L"track"_k, V(0.02)}})});
            })});
            V v_mm = maximum(flatten({v_ms}).items());
            V v_g = V(0.3);
            V v_lead = V(1.24);
            V v_alt = ([&](V t)->V{return bool(t) ? V(!v_port) : t;})(([&](V t)->V{return bool(t) ? V(v_mm <= V(5.2)) : t;})(([&](V t)->V{return bool(t) ? V(v_n > V(2)) : t;})(V(v_Pm[L"mode"_k] == L"alt"_v))));
            V v_size = minimum({((v_alt ? (v_W * V(0.43)) : (v_W * V(0.8))) / (v_mm + v_g)), ((v_H * V(0.72)) / (v_n * v_lead)), (v_H * V(0.2))});
            V v_sideOf = formula([=](Arguments args73) mutable -> V {
                V v_i = args73[0];
                return (v_alt ? ((v_i % V(2)) ? (-V(1)) : V(1)) : (V(v_Pm[L"mode"_k] == L"right"_v) ? (-V(1)) : V(1)));
            });
            V v_spineX = (v_alt ? (v_W / V(2)) : ((v_W / V(2)) - (((v_sideOf({V(0)}) * (v_mm + v_g)) * v_size) / V(2))));
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_yOf = formula([=](Arguments args74) mutable -> V {
                V v_i = args74[0];
                return ((v_H / V(2)) + (((v_i - ((v_n - V(1)) / V(2))) * v_lead) * v_size));
            });
            V v_e = v_E[L"outExpo"_k]({v_clamp({((v_lt - v_ts[v_k]) / V(0.3))})});
            V v_yb = (v_lerp({v_yOf({maximum({V(0), (v_k - V(1))})}), v_yOf({v_k}), v_e}) + (v_size * V(0.62)));
            V v_yt = (v_yOf({V(0)}) - (v_size * V(0.62)));
            v_env.invoke(L"line"_k, {list({list({v_spineX, v_yt}), list({v_spineX, v_lerp({v_yt, v_yb, (V(v_k == V(0)) ? v_e : V(1))})})}), v_subC, maximum({V(2), (v_u * V(0.004))}), (V(0.9) * v_out), V(false)});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_k); (v_i++)){
                verifyBudget();
                V v_s = v_sideOf({v_i});
                V v_d = (v_k - v_i);
                V v_rot = ((((-V(90)) * v_s) * v_Pm[L"up"_k]) * v_sprg({(v_lt - v_ts[v_i]), V(5.5), V(12)}));
                if(V(v_d > V(0))){
                    (v_rot += (((V(3) * v_s) * v_pls({(((v_lt - v_ts[v_k]) - V(0.08)) - (v_d * V(0.03))), V(6), V(15)})) * V(std::pow((V(0.7)).number(), ((v_d - V(1))).number()))));
                }
                V v_y = v_yOf({v_i});
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_spineX + ((v_s * v_g) * v_size))}, {L"y"_k, v_y}, {L"align"_k, (V(v_s > V(0)) ? L"left"_v : L"right"_v)}, {L"rot"_k, v_rot}, {L"track"_k, V(0.02)}, {L"color"_k, (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}})})}));
                if(v_Pm[L"dots"_k]){
                    v_env.invoke(L"circle"_k, {v_spineX, v_y, ((v_size * V(0.075)) * v_E[L"outBack"_k]({v_clamp({((v_lt - v_ts[v_i]) / V(0.25))}), V(2)})), v_accC, V(nullptr), V(0), v_out, V(false)});
                }
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzHopSteps"_v, record({
        {L"name"_k, L"階段ホップ"_v},
        {L"en"_k, L"Hop Steps"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"diag"_v},
        {L"fits"_k, formula([=](Arguments args75) mutable -> V {
            V v_n = args75[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(15)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args76) mutable -> V {
            V v_rng = args76[0];
            V v_cut = args76[1];
            V v_st = args76[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st})}, {L"dx"_k, v_rng.invoke(L"range"_k, {V(0.6), V(1.05)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"riser"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args77) mutable -> V {
            V v_env = args77[0];
            V item78 = v_env;
            V v_W = item78[L"W"_k];
            V v_H = item78[L"H"_k];
            V v_sc = item78[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_units = v_wu({v_env, V(5), V(5)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.48)}, {L"gap"_k, V(0.42)}})});
            V v_ms = v_units.invoke(L"map"_k, {formula([&](Arguments args79) mutable -> V {
                V v_t = args79[0];
                return v_em({v_t, v_Pm[L"font"_k], record({{L"track"_k, V(0.02)}})});
            })});
            V v_lead = V(1.34);
            V v_lo = V(1000000000);
            V v_hi = (-V(1000000000));
            v_ms.invoke(L"forEach"_k, {formula([&](Arguments args80) mutable -> V {
                V v_m = args80[0];
                V v_i = args80[1];
                (v_lo = minimum({v_lo, ((v_i * v_Pm[L"dx"_k]) - (v_m / V(2)))}));
                (v_hi = maximum({v_hi, ((v_i * v_Pm[L"dx"_k]) + (v_m / V(2)))}));
                return {};
            })});
            V v_size = minimum({((v_W * V(0.82)) / (v_hi - v_lo)), ((v_H * V(0.74)) / (v_n * v_lead)), (v_H * V(0.2))});
            V v_dir = (-V(1));
            V v_xOf = formula([=](Arguments args81) mutable -> V {
                V v_i = args81[0];
                return ((v_W / V(2)) + (((v_i * v_Pm[L"dx"_k]) - ((v_lo + v_hi) / V(2))) * v_size));
            });
            V v_yOf = formula([=](Arguments args82) mutable -> V {
                V v_i = args82[0];
                return (((v_H / V(2)) - (((v_dir * (v_i - ((v_n - V(1)) / V(2)))) * v_lead) * v_size)) - (v_size * V(0.05)));
            });
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_hop = V(0.27);
            V v_lw = maximum({V(3), (v_size * V(0.06))});
            V v_pad = (v_size * V(0.14));
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= minimum({(v_n - V(1)), (v_k + V(1))})); (v_i++)){
                verifyBudget();
                V v_w = (v_ms[v_i] * v_size);
                V v_tau = ((v_lt - v_ts[v_i]) - v_hop);
                V v_dip = (V(v_tau > V(0)) ? (((v_size * V(0.07)) * V(std::exp((((-v_tau) * V(10))).number()))) * V(std::cos(((v_tau * V(19))).number()))) : V(0));
                V v_te = v_E[L"outExpo"_k]({v_clamp({((v_lt - (v_i ? (v_ts[v_i] - V(0.1)) : V(0))) / V(0.24))})});
                V v_ty = ((v_yOf({v_i}) + (v_size * V(0.6))) + v_dip);
                V v_x0 = ((v_xOf({v_i}) - (v_w / V(2))) - v_pad);
                if(V(v_te > V(0))){
                    v_env.invoke(L"line"_k, {list({list({v_x0, v_ty}), list({(v_x0 + ((v_w + (v_pad * V(2))) * v_te)), v_ty})}), v_subC, v_lw, (V(0.9) * v_out), V(false)});
                    if(([&](V t)->V{return bool(t) ? V(v_i > V(0)) : t;})(v_Pm[L"riser"_k])){
                        v_env.invoke(L"line"_k, {list({list({v_x0, v_ty}), list({v_x0, (v_ty + ((v_dir * ((v_lead * v_size) - v_lw)) * v_te))})}), v_subC, maximum({V(1.5), (v_lw * V(0.4))}), (V(0.6) * v_out), V(false)});
                    }
                }
                if(V(v_i > v_k)){
                    continue;
                }
                V v_q = v_clamp({((v_lt - v_ts[v_i]) / v_hop)});
                V v_sx0 = (v_i ? v_xOf({(v_i - V(1))}) : (v_xOf({V(0)}) - (v_size * V(2.2))));
                V v_sy0 = (v_i ? v_yOf({(v_i - V(1))}) : (v_yOf({V(0)}) + ((v_dir * v_lead) * v_size)));
                V v_x = v_lerp({v_sx0, v_xOf({v_i}), v_q});
                V v_y = ((v_lerp({v_sy0, v_yOf({v_i}), v_q}) - ((v_size * V(0.85)) * V(std::sin(((V(3.141592653589793) * v_q)).number())))) + v_dip);
                V v_sy = V(1);
                V v_sz = (v_size * v_lerp({V(0.45), V(1), v_E[L"outQuad"_k]({v_q})}));
                if(V(v_tau > V(0))){
                    (v_sy = (V(1) - ((V(0.22) * V(std::exp((((-v_tau) * V(12))).number()))) * V(std::cos(((v_tau * V(20))).number())))));
                    (v_y += ((v_size * (V(1) - v_sy)) * V(0.5)));
                }
                if(V(v_i < v_k)){
                    V v_pq = v_clamp({((v_lt - v_ts[(v_i + V(1))]) / V(0.16))});
                    (v_sy *= (V(1) - (V(0.12) * V(std::sin(((V(3.141592653589793) * v_pq)).number())))));
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"sy"_k, v_sy}, {L"rot"_k, (((-v_dir) * V(12)) * (V(1) - v_q))}, {L"alpha"_k, v_clamp({(v_q * V(5))})}, {L"track"_k, V(0.02)}, {L"color"_k, (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}})})}));
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzFoldOut"_v, record({
        {L"name"_k, L"折り出し"_v},
        {L"en"_k, L"Fold Out"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args83) mutable -> V {
            V v_n = args83[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args84) mutable -> V {
            V v_rng = args84[0];
            V v_cut = args84[1];
            V v_st = args84[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st, list({L"display"_v, L"serif"_v})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"chain"_v, L"chain"_v, L"stack"_v})})}, {L"crease"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}});
        })},
        {L"render"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V item86 = v_env;
            V v_W = item86[L"W"_k];
            V v_H = item86[L"H"_k];
            V v_sc = item86[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(5), V(6)});
            V v_n = v_units[L"length"_k];
            V v_lat = v_hasLatin({v_c[L"text"_k]});
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.46)}, {L"gap"_k, V(0.38)}})});
            V v_stack = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_n <= V(4)) : t;})(v_port);})(V(v_Pm[L"mode"_k] == L"stack"_v));
            V v_lead = V(1.36);
            V v_sp = (v_lat ? V(0.42) : V(0.26));
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * (v_stack ? V(0.72) : (v_port ? V(0.5) : V(0.44)))), record({{L"maxLines"_k, (v_stack ? v_n : (v_isTall({v_env}) ? V(4) : V(2)))}, {L"lineBonus"_k, (v_stack ? V(0.01) : V(1.1))}, {L"maxSize"_k, (v_H * (v_port ? V(0.13) : V(0.2)))}, {L"lead"_k, v_lead}, {L"sp"_k, v_sp}})});
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_size = v_F[L"size"_k];
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_lw = maximum({V(1.5), (v_u * V(0.0025))});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_k); (v_i++)){
                verifyBudget();
                V v_p = v_F[L"pos"_k][v_i];
                V v_f = maximum({V(0.001), v_spr({(v_lt - v_ts[v_i]), V(8.5), V(13)})});
                V v_vfold = V(v_i == v_p[L"a"_k]);
                V v_col = (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"fg"_k]);
                V v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_cx + v_p[L"x"_k])}, {L"y"_k, (v_cy + v_p[L"y"_k])}, {L"color"_k, root[L"mix"_k]({v_subC, v_col, v_clamp({((v_f * V(1.2)) - V(0.2))})})}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}});
                V v_ce = (v_E[L"outExpo"_k]({v_clamp({((v_lt - v_ts[v_i]) / V(0.3))})}) * v_out);
                if(v_vfold){
                    (v_it.at(L"sy"_k) = v_f);
                    (v_it.at(L"y"_k) = (((v_cy + v_p[L"y"_k]) - (v_size / V(2))) + ((v_size * v_f) / V(2))));
                    (v_it.at(L"skew"_k) = ((-V(14)) * (V(1) - minimum({V(1), v_f}))));
                    if(([&](V t)->V{return bool(t) ? V(v_p[L"li"_k] > V(0)) : t;})(v_Pm[L"crease"_k])){
                        V v_y = ((v_cy + v_p[L"y"_k]) - ((v_lead * v_size) / V(2)));
                        V v_hw = (v_F[L"lw"_k][v_p[L"li"_k]] / V(2));
                        v_env.invoke(L"line"_k, {list({list({(v_cx - (v_hw * v_ce)), v_y}), list({(v_cx + (v_hw * v_ce)), v_y})}), v_subC, v_lw, (V(0.6) * v_out), V(false)});
                    }
                }else{
                    (v_it.at(L"sx"_k) = v_f);
                    (v_it.at(L"x"_k) = (((v_cx + v_p[L"x"_k]) - (v_p[L"w"_k] / V(2))) + ((v_p[L"w"_k] * v_f) / V(2))));
                    if(v_Pm[L"crease"_k]){
                        V v_x = (((v_cx + v_p[L"x"_k]) - (v_p[L"w"_k] / V(2))) - ((v_sp * v_size) / V(2)));
                        v_env.invoke(L"line"_k, {list({list({v_x, ((v_cy + v_p[L"y"_k]) - ((v_size * V(0.55)) * v_ce))}), list({v_x, ((v_cy + v_p[L"y"_k]) + ((v_size * V(0.55)) * v_ce))})}), v_subC, v_lw, (V(0.6) * v_out), V(false)});
                    }
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzSagLine"_v, record({
        {L"name"_k, L"たわむ線"_v},
        {L"en"_k, L"Sagging Line"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wave"_v},
        {L"fits"_k, formula([=](Arguments args87) mutable -> V {
            V v_n = args87[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args88) mutable -> V {
            V v_rng = args88[0];
            V v_cut = args88[1];
            V v_st = args88[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st, list({L"display"_v, L"serif"_v})})}, {L"sag"_k, v_rng.invoke(L"range"_k, {V(0.8), V(1.2)})}, {L"clip"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}});
        })},
        {L"render"_k, formula([=](Arguments args89) mutable -> V {
            V v_env = args89[0];
            V item90 = v_env;
            V v_W = item90[L"W"_k];
            V v_H = item90[L"H"_k];
            V v_sc = item90[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(5), V(5)});
            V v_n = v_units[L"length"_k];
            V v_lat = v_hasLatin({v_c[L"text"_k]});
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.48)}, {L"gap"_k, V(0.42)}})});
            V v_ropes = (v_port ? V(3) : (V(v_gcount({v_c[L"text"_k]}) > (v_isTall({v_env}) ? V(6) : V(10))) ? V(2) : V(1)));
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.78)), (v_H * (v_port ? V(0.52) : (V(v_ropes > V(1)) ? V(0.46) : V(0.24)))), record({{L"maxLines"_k, v_ropes}, {L"maxSize"_k, (v_H * (v_port ? V(0.1) : V(0.17)))}, {L"lead"_k, V(2.5)}, {L"sp"_k, (v_lat ? V(0.5) : V(0.34))}})});
            V v_size = v_F[L"size"_k];
            V v_S = ((v_size * V(0.55)) * v_Pm[L"sag"_k]);
            V v_slide = V(0.44);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_gm = maximum(flatten({v_units.invoke(L"map"_k, {v_gcount})}).items());
            V v_e0 = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.4))})});
            V v_bb = V(nullptr);
            for(V v_li = V(0); V(v_li < v_F[L"L"_k]); (v_li++)){
                verifyBudget();
                V v_from = V(1);
                V v_loads = list({});
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_p = v_F[L"pos"_k][v_i];
                    if(([&](V t)->V{return bool(t) ? t : V(v_lt < v_ts[v_i]);})(V(v_p[L"li"_k] != v_li))){
                        continue;
                    }
                    V v_tau = (v_lt - v_ts[v_i]);
                    V v_q = v_E[L"outCubic"_k]({v_clamp({(v_tau / v_slide)})});
                    V v_a = v_lerp({(V(v_from > V(0)) ? ((v_W + (v_p[L"w"_k] / V(2))) + (v_size * V(0.2))) : (((-v_p[L"w"_k]) / V(2)) - (v_size * V(0.2)))), (v_cx + v_p[L"x"_k]), v_q});
                    v_loads.invoke(L"push"_k, {record({{L"i"_k, v_i}, {L"a"_k, v_a}, {L"m"_k, ((V(0.55) + ((V(0.45) * v_gcount({v_units[v_i]})) / v_gm)) * (V(1) + (V(0.5) * v_pls({(v_tau - (v_slide * V(0.55))), V(4.5), V(12)}))))}})});
                }
                V v_defl = formula([=](Arguments args91) mutable -> V {
                    V v_x = args91[0];
                    V v_d = V(0);
                    V sourceentry92 = v_loads;
                    for(V entry92 : sourceentry92.each()){
                        verifyBudget();
                        V v_l = entry92;
                        V v_aa = v_clamp({v_l[L"a"_k], V(0), v_W});
                        (v_d += (v_l[L"m"_k] * (V(v_x < v_aa) ? (v_x * (v_W - v_aa)) : (v_aa * (v_W - v_x)))));
                    }
                    return (((v_d * V(4)) / (v_W * v_W)) * v_S);
                });
                V v_yR = (((v_cy + v_F[L"pos"_k][v_F[L"pt"_k][v_li][V(0)]][L"y"_k]) - (v_size * V(0.78))) - (v_S * V(0.5)));
                V v_xs = list({V(0)}).invoke(L"concat"_k, {v_loads.invoke(L"map"_k, {formula([&](Arguments args93) mutable -> V {
                    V v_l = args93[0];
                    return v_clamp({v_l[L"a"_k], V(0), v_W});
                })}).invoke(L"sort"_k, {formula([&](Arguments args94) mutable -> V {
                    V v_a = args94[0];
                    V v_b = args94[1];
                    return (v_a - v_b);
                })}), list({v_W})});
                v_env.invoke(L"polyPartial"_k, {v_xs.invoke(L"map"_k, {formula([&](Arguments args95) mutable -> V {
                    V v_x = args95[0];
                    return list({v_x, (v_yR + v_defl({v_x}))});
                })}), v_e0, v_subC, maximum({V(2), (v_u * V(0.004))}), (V(0.9) * v_out), V(false)});
                V sourceentry96 = v_loads;
                for(V entry96 : sourceentry96.each()){
                    verifyBudget();
                    V v_l = entry96;
                    V v_p = v_F[L"pos"_k][v_l[L"i"_k]];
                    V v_ry = (v_yR + v_defl({v_l[L"a"_k]}));
                    V v_sl = ((v_defl({(v_l[L"a"_k] + V(4))}) - v_defl({(v_l[L"a"_k] - V(4))})) / V(8));
                    if(v_Pm[L"clip"_k]){
                        v_env.invoke(L"rect"_k, {(v_l[L"a"_k] - (v_size * V(0.04))), (v_ry - (v_size * V(0.07))), (v_size * V(0.08)), (v_size * V(0.24)), v_accC, v_out, V(false)});
                    }
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_l[L"i"_k]]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_l[L"a"_k]}, {L"y"_k, (v_ry + (v_size * V(0.74)))}, {L"rot"_k, ((V(std::atan((v_sl).number())) / v_DEG) * V(0.8))}, {L"color"_k, (V(v_l[L"i"_k] == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_l[L"i"_k]]})}})})}));
                }
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzSlingshot"_v, record({
        {L"name"_k, L"ゴム発射"_v},
        {L"en"_k, L"Slingshot"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"scatter"_v},
        {L"fits"_k, formula([=](Arguments args97) mutable -> V {
            V v_n = args97[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args98) mutable -> V {
            V v_rng = args98[0];
            V v_cut = args98[1];
            V v_st = args98[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st})}, {L"deep"_k, v_rng.invoke(L"range"_k, {V(0.6), V(1)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"posts"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"hot"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args99) mutable -> V {
            V v_env = args99[0];
            V item100 = v_env;
            V v_W = item100[L"W"_k];
            V v_H = item100[L"H"_k];
            V v_sc = item100[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(5), V(6)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.5)}, {L"gap"_k, V(0.44)}})});
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.5)), record({{L"maxLines"_k, (v_isTall({v_env}) ? V(4) : V(3))}, {L"maxSize"_k, (v_H * (v_port ? V(0.12) : V(0.18)))}})});
            V v_size = v_F[L"size"_k];
            V v_bx = (v_W / V(2));
            V v_by = (v_H * V(0.43));
            V v_band = (v_H * V(0.87));
            V v_half = maximum({((v_F[L"w"_k] / V(2)) + (v_size * V(0.2))), (v_W * V(0.24))});
            V v_pd = V(0.17);
            V v_pull = (v_size * v_Pm[L"deep"_k]);
            V v_accC = v_accOn({v_sc});
            V v_out = v_tout({v_env});
            V v_e0 = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.35))})});
            V v_k = v_curIdx({v_ts, v_lt});
            V v_ax = v_bx;
            V v_ay = v_band;
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_k); (v_i++)){
                verifyBudget();
                V v_p = v_F[L"pos"_k][v_i];
                V v_tau = (v_lt - v_ts[v_i]);
                V v_tx = (v_bx + v_p[L"x"_k]);
                V v_ty = (v_by + v_p[L"y"_k]);
                V v_q = v_E[L"outCubic"_k]({v_clamp({(v_tau / v_pd)})});
                V v_ry = ((v_band - (v_size * V(0.6))) + (v_pull * v_q));
                V v_f = (V(v_tau < v_pd) ? V(0) : v_spr({(v_tau - v_pd), V(9), V(12)}));
                V v_st = (V(v_tau < v_pd) ? (V(1) - (V(0.25) * v_q)) : (V(1) + (V(0.3) * V(std::exp((((-(v_tau - v_pd)) * V(9))).number())))));
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_tx}, {L"y"_k, v_lerp({v_ry, v_ty, v_f})}, {L"sy"_k, v_st}, {L"alpha"_k, v_clamp({(v_tau / V(0.05))})}, {L"color"_k, ((v_Pm[L"hot"_k] ? V(v_i == v_k) : V(v_i == (v_Pm[L"acc"_k] % v_n))) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}})})}));
                if(V(v_i == v_k)){
                    (v_ax = v_tx);
                    (v_ay = (V(v_tau < v_pd) ? (v_band + (v_pull * v_q)) : (v_band - ((v_size * V(0.4)) * v_pls({(v_tau - v_pd), V(8), V(34)})))));
                }
            }
            V v_x0 = (v_bx - (v_half * v_e0));
            V v_x1 = (v_bx + (v_half * v_e0));
            V v_lw = maximum({V(2.5), (v_u * V(0.005))});
            v_env.invoke(L"line"_k, {list({list({v_x0, v_band}), list({v_clamp({v_ax, v_x0, v_x1}), v_ay}), list({v_x1, v_band})}), v_accC, v_lw, (V(0.95) * v_out), V(false)});
            if(v_Pm[L"posts"_k]){
                V sourceentry101 = list({v_x0, v_x1});
                for(V entry101 : sourceentry101.each()){
                    verifyBudget();
                    V v_x = entry101;
                    v_env.invoke(L"line"_k, {list({list({v_x, (v_band - ((v_u * V(0.03)) * v_e0))}), list({v_x, (v_band + ((v_u * V(0.045)) * v_e0))})}), v_sc[L"fg"_k], (v_lw * V(1.3)), v_out, V(false)});
                }
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzWedge"_v, record({
        {L"name"_k, L"割り込み"_v},
        {L"en"_k, L"Wedge In"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"mixed"_v},
        {L"fits"_k, formula([=](Arguments args102) mutable -> V {
            V v_n = args102[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"emph"_k, V(1.3)},
        {L"plan"_k, formula([=](Arguments args103) mutable -> V {
            V v_rng = args103[0];
            V v_cut = args103[1];
            V v_st = args103[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st})}, {L"how"_k, v_rng.invoke(L"pick"_k, {list({L"drop"_v, L"drop"_v, L"rise"_v, L"inflate"_v})})}, {L"key"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"marks"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args104) mutable -> V {
            V v_env = args104[0];
            V item105 = v_env;
            V v_W = item105[L"W"_k];
            V v_H = item105[L"H"_k];
            V v_sc = item105[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(5), V(6)});
            V v_n = v_units[L"length"_k];
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * (v_port ? V(0.5) : V(0.44))), record({{L"maxLines"_k, (v_isTall({v_env}) ? V(4) : V(2))}, {L"maxSize"_k, (v_H * (v_port ? V(0.12) : V(0.2)))}, {L"track"_k, V(0.02)}})});
            V v_key = v_keyOf({v_units, v_Pm[L"key"_k]});
            V v_kv = (-V(1));
            v_units.invoke(L"forEach"_k, {formula([&](Arguments args106) mutable -> V {
                V v_t = args106[0];
                V v_i = args106[1];
                V v_p = v_F[L"pos"_k][v_i];
                if(V(v_p[L"a"_k] == v_p[L"b"_k])){
                    return V{};
                }
                V v_v = ((v_gcount({v_t}) + (([&](V t)->V{return bool(t) ? V(v_i < v_p[L"b"_k]) : t;})(V(v_i > v_p[L"a"_k])) ? V(0.5) : V(0))) + (((v_i + v_Pm[L"key"_k]) % v_n) * V(0.01)));
                if(V(v_v > v_kv)){
                    (v_kv = v_v);
                    (v_key = v_i);
                }
                return {};
            })});
            V v_size = v_F[L"size"_k];
            V v_kp = v_F[L"pos"_k][v_key];
            V v_tK = v_clamp({(v_c[L"dur"_k] * V(0.3)), V(0.3), V(0.9)});
            V v_fall = (V(v_Pm[L"how"_k] == L"inflate"_v) ? V(0) : V(0.17));
            V v_hit = (v_tK + v_fall);
            V v_open = v_spr({(v_lt - v_hit), V(7.5), V(14)});
            V v_kick = v_pls({(v_lt - v_hit), V(7), V(16)});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_accC = v_accOn({v_sc});
            V v_out = v_tout({v_env});
            V v_gapPx = (V(v_key < v_kp[L"b"_k]) ? ((v_F[L"pos"_k][(v_key + V(1))][L"x"_k] - (v_F[L"pos"_k][(v_key + V(1))][L"w"_k] / V(2))) - (v_kp[L"x"_k] + (v_kp[L"w"_k] / V(2)))) : (V(v_key > v_kp[L"a"_k]) ? ((v_kp[L"x"_k] - (v_kp[L"w"_k] / V(2))) - (v_F[L"pos"_k][(v_key - V(1))][L"x"_k] + (v_F[L"pos"_k][(v_key - V(1))][L"w"_k] / V(2)))) : V(0)));
            V v_half = ((v_kp[L"w"_k] + v_gapPx) / V(2));
            V v_mn = V(1000000000);
            V v_mx = (-V(1000000000));
            for(V v_i = v_kp[L"a"_k]; V(v_i <= v_kp[L"b"_k]); (v_i++)){
                verifyBudget();
                if(V(v_i != v_key)){
                    V v_p = v_F[L"pos"_k][v_i];
                    V v_x = (v_p[L"x"_k] + (V(v_i < v_key) ? v_half : (-v_half)));
                    (v_mn = minimum({v_mn, (v_x - (v_p[L"w"_k] / V(2)))}));
                    (v_mx = maximum({v_mx, (v_x + (v_p[L"w"_k] / V(2)))}));
                }
            }
            V v_corr = (V(v_mn < v_mx) ? ((-(v_mn + v_mx)) / V(2)) : V(0));
            V v_bb = V(nullptr);
            V v_mi = V(0);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                if(V(v_i == v_key)){
                    continue;
                }
                V v_p = v_F[L"pos"_k][v_i];
                V v_x = v_p[L"x"_k];
                V v_y = v_p[L"y"_k];
                V v_rot = V(0);
                if(V(v_p[L"li"_k] == v_kp[L"li"_k])){
                    V v_s = (V(v_i < v_key) ? V(1) : (-V(1)));
                    (v_x += (((v_s * v_half) + v_corr) * (V(1) - v_open)));
                    (v_rot = (((-v_s) * V(4)) * v_kick));
                }else{
                    (v_y += (((sign((v_p[L"li"_k] - v_kp[L"li"_k])) * v_size) * V(0.1)) * v_kick));
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_cx + v_x)}, {L"y"_k, (v_cy + v_y)}, {L"rot"_k, v_rot}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_mi++)}})})}));
            }
            V v_tau = (v_lt - v_tK);
            if(V(v_tau >= V(0))){
                V v_y = v_kp[L"y"_k];
                V v_sy = V(1);
                V v_sz = v_size;
                if(V(v_Pm[L"how"_k] == L"inflate"_v)){
                    (v_sz = (v_size * maximum({V(0.02), v_spr({v_tau, V(8), V(13)})})));
                }else{
                    (v_y += ((((V(v_Pm[L"how"_k] == L"rise"_v) ? V(1) : (-V(1))) * v_H) * V(0.62)) * (V(1) - v_E[L"inQuad"_k]({v_clamp({(v_tau / v_fall)})}))));
                    if(V(v_lt > v_hit)){
                        (v_sy = (V(1) - ((V(0.2) * V(std::exp((((-(v_lt - v_hit)) * V(12))).number()))) * V(std::cos((((v_lt - v_hit) * V(18))).number())))));
                    }
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_key]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz}, {L"x"_k, (v_cx + v_kp[L"x"_k])}, {L"y"_k, (v_cy + v_y)}, {L"sy"_k, v_sy}, {L"track"_k, V(0.02)}, {L"color"_k, v_accC}, {L"mi"_k, v_miAt({v_env, v_tK})}})})}));
                V v_t2 = (v_lt - v_hit);
                if(([&](V t)->V{return bool(t) ? V(v_t2 < V(0.35)) : t;})(([&](V t)->V{return bool(t) ? V(v_t2 > V(0)) : t;})(v_Pm[L"marks"_k]))){
                    V v_q = (v_t2 / V(0.35));
                    V v_e = v_E[L"outExpo"_k]({v_q});
                    V v_lw = maximum({V(2), (v_u * V(0.004))});
                    V sourceentry107 = list({(-V(1)), V(1)});
                    for(V entry107 : sourceentry107.each()){
                        verifyBudget();
                        V v_s = entry107;
                        V sourceentry108 = list({(-V(1)), V(1)});
                        for(V entry108 : sourceentry108.each()){
                            verifyBudget();
                            V v_v = entry108;
                            V v_x0 = ((v_cx + v_kp[L"x"_k]) + (v_s * ((v_kp[L"w"_k] / V(2)) + ((v_size * V(0.1)) * v_e))));
                            V v_y0 = ((v_cy + v_kp[L"y"_k]) + ((v_v * v_size) * (V(0.56) + (V(0.2) * v_e))));
                            v_env.invoke(L"line"_k, {list({list({v_x0, v_y0}), list({(v_x0 + (((v_s * v_size) * V(0.16)) * (V(1) - v_q))), (v_y0 + (((v_v * v_size) * V(0.16)) * (V(1) - v_q)))})}), v_accC, v_lw, ((V(1) - v_q) * v_out), V(false)});
                        }
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzTiltTray"_v, record({
        {L"name"_k, L"傾く盤"_v},
        {L"en"_k, L"Tilting Tray"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stack"_v},
        {L"fits"_k, formula([=](Arguments args109) mutable -> V {
            V v_n = args109[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args110) mutable -> V {
            V v_rng = args110[0];
            V v_cut = args110[1];
            V v_st = args110[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st, list({L"display"_v, L"serif"_v})})}, {L"th"_k, v_rng.invoke(L"range"_k, {V(4), V(6.5)})}, {L"sgn"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"frame"_k, v_rng.invoke(L"pick"_k, {list({L"tray"_v, L"tray"_v, L"floor"_v})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}});
        })},
        {L"render"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V item112 = v_env;
            V v_W = item112[L"W"_k];
            V v_H = item112[L"H"_k];
            V v_sc = item112[L"sc"_k];
            V v_ctx = item112[L"ctx"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(5), V(6), V(1)});
            V v_n = v_units[L"length"_k];
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * (v_port ? V(0.62) : V(0.56))), (v_H * V(0.5)), record({{L"maxLines"_k, (v_isTall({v_env}) ? V(5) : V(3))}, {L"lineBonus"_k, V(1.04)}, {L"maxSize"_k, (v_H * (v_port ? V(0.11) : V(0.17)))}, {L"lead"_k, V(1.3)}})});
            V v_size = v_F[L"size"_k];
            V v_TW = (v_W * V(0.84));
            V v_TH = maximum({(v_F[L"h"_k] + (v_size * V(0.7))), (v_H * V(0.26))});
            V v_T = v_clamp({(v_c[L"dur"_k] * V(0.52)), V(0.5), V(1.6)});
            V v_th = (v_Pm[L"th"_k] * v_Pm[L"sgn"_k]);
            V v_tilt = v_lerp({v_lerp({(-v_th), v_th, v_E[L"inOutCubic"_k]({v_clamp({((v_lt - (V(0.1) * v_T)) / (V(0.22) * v_T))})})}), V(0), (V(v_lt > (V(0.62) * v_T)) ? v_spr({(v_lt - (V(0.62) * v_T)), V(5), V(8)}) : V(0))});
            V v_sAt = formula([=](Arguments args113) mutable -> V {
                V v_l = args113[0];
                V v_t1 = ((V(0.16) * v_T) + (v_l * V(0.045)));
                V v_d1 = (V(0.26) * v_T);
                V v_t2 = ((V(0.66) * v_T) + (v_l * V(0.045)));
                V v_s = (-V(1));
                if(V(v_lt >= v_t1)){
                    V v_q = ((v_lt - v_t1) / v_d1);
                    V v_t3 = ((v_lt - v_t1) - v_d1);
                    (v_s = (V(v_q < V(1)) ? ((-V(1)) + (V(2) * v_E[L"inQuad"_k]({v_q}))) : (V(1) - ((V(0.13) * V(std::exp((((-v_t3) * V(9))).number()))) * V(std::abs((V(std::sin(((v_t3 * V(17))).number()))).number()))))));
                }
                if(V(v_lt >= v_t2)){
                    (v_s *= v_sprg({(v_lt - v_t2), V(5.5), V(9)}));
                }
                return (v_s * v_Pm[L"sgn"_k]);
            });
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_e0 = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.35))})});
            V v_lw = maximum({V(2.5), (v_u * V(0.005))});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {(v_tilt * v_DEG)});
            V v_hw = (v_TW / V(2));
            V v_hh = (v_TH / V(2));
            V v_wall = (V(v_Pm[L"frame"_k] == L"tray"_v) ? (v_TH * v_e0) : ((v_TH * V(0.3)) * v_e0));
            v_env.invoke(L"line"_k, {list({list({(-v_hw), (v_hh - v_wall)}), list({(-v_hw), v_hh}), list({v_hw, v_hh}), list({v_hw, (v_hh - v_wall)})}), v_subC, v_lw, ((V(0.9) * v_out) * v_e0), V(false)});
            v_ctx.invoke(L"restore"_k);
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_p = v_F[L"pos"_k][v_i];
                V v_R = maximum({V(0), (((v_TW - v_F[L"lw"_k][v_p[L"li"_k]]) / V(2)) - (v_size * V(0.22)))});
                V item114 = v_rotV({((v_sAt({v_p[L"li"_k]}) * v_R) + v_p[L"x"_k]), v_p[L"y"_k], v_tilt});
                V v_x = item114[0u];
                V v_y = item114[1u];
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_cx + v_x)}, {L"y"_k, (v_cy + v_y)}, {L"rot"_k, v_tilt}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_i == (v_Pm[L"acc"_k] % v_n)) : t;})(V(v_n > V(1))) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_i}})})}));
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzRelay"_v, record({
        {L"name"_k, L"主役リレー"_v},
        {L"en"_k, L"Lead Relay"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"mixed"_v},
        {L"fits"_k, formula([=](Arguments args115) mutable -> V {
            V v_n = args115[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(3)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args116) mutable -> V {
            V v_rng = args116[0];
            V v_cut = args116[1];
            V v_st = args116[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"al"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"center"_v, L"left"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args117) mutable -> V {
            V v_env = args117[0];
            V item118 = v_env;
            V v_W = item118[L"W"_k];
            V v_H = item118[L"H"_k];
            V v_sc = item118[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(5), V(6)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.5)}, {L"gap"_k, V(0.46)}})});
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_capY = (v_H * (v_port ? V(0.33) : V(0.25)));
            V v_bigY = (v_H * (v_port ? V(0.56) : V(0.6)));
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_big = v_units.invoke(L"map"_k, {formula([&](Arguments args119) mutable -> V {
                V v_t = args119[0];
                return minimum({root[L"fitSize"_k]({v_t, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.36)), record({{L"track"_k, V(0.02)}})}), (v_H * (v_port ? V(0.24) : V(0.36))), (v_W * V(0.56))});
            })});
            V v_Fc = (V(v_n > V(1)) ? v_flowUnits({v_units.invoke(L"slice"_k, {V(0), (v_n - V(1))}), v_Pm[L"font"_k], (v_W * V(0.8)), (v_H * V(0.15)), record({{L"maxLines"_k, V(2)}, {L"maxSize"_k, (v_H * (v_port ? V(0.055) : V(0.1)))}})}) : V(nullptr));
            V v_left = ([&](V t)->V{return bool(t) ? v_Fc : t;})(V(v_Pm[L"al"_k] == L"left"_v));
            V v_ox = (v_left ? ((v_W * V(0.1)) + (v_Fc[L"w"_k] / V(2))) : (v_W / V(2)));
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_k); (v_i++)){
                verifyBudget();
                V v_it;
                if(V(v_i < v_k)){
                    V v_q = v_E[L"outExpo"_k]({v_clamp({((v_lt - v_ts[(v_i + V(1))]) / V(0.34))})});
                    V v_p = v_Fc[L"pos"_k][v_i];
                    (v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(std::exp((v_lerp({V(std::log((v_big[v_i]).number())), V(std::log((v_Fc[L"size"_k]).number())), v_q})).number()))}, {L"x"_k, v_lerp({(v_left ? ((v_W * V(0.1)) + (root[L"measure"_k]({record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_big[v_i]}, {L"track"_k, V(0.02)}})})[L"w"_k] / V(2))) : (v_W / V(2))), (v_ox + v_p[L"x"_k]), v_q})}, {L"y"_k, v_lerp({v_bigY, (v_capY + v_p[L"y"_k]), v_q})}, {L"color"_k, (v_Pm[L"acc"_k] ? root[L"mix"_k]({v_accC, v_sc[L"fg"_k], v_q}) : v_sc[L"fg"_k])}}));
                }else{
                    V v_q = v_clamp({((v_lt - v_ts[v_i]) / V(0.22))});
                    V v_bw = root[L"measure"_k]({record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_big[v_i]}, {L"track"_k, V(0.02)}})})[L"w"_k];
                    (v_it = record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_big[v_i] * (v_i ? v_lerp({V(1.6), V(1), v_E[L"outExpo"_k]({v_q})}) : V(1)))}, {L"x"_k, (v_left ? ((v_W * V(0.1)) + (v_bw / V(2))) : (v_W / V(2)))}, {L"y"_k, v_bigY}, {L"track"_k, V(0.02)}, {L"alpha"_k, (v_i ? v_clamp({(v_q * V(4))}) : V(1))}, {L"color"_k, (v_Pm[L"acc"_k] ? v_accC : v_sc[L"fg"_k])}}));
                }
                (v_it.at(L"mi"_k) = v_miAt({v_env, v_ts[v_i]}));
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            if(([&](V t)->V{return bool(t) ? V(v_k > V(0)) : t;})(([&](V t)->V{return bool(t) ? v_Fc : t;})(v_Pm[L"rule"_k]))){
                V v_y = ((v_capY + (v_Fc[L"h"_k] / V(2))) + (v_Fc[L"size"_k] * V(0.45)));
                V v_w = (v_Fc[L"w"_k] * v_lerp({((v_k - V(1)) / (v_n - V(1))), (v_k / (v_n - V(1))), v_E[L"outExpo"_k]({v_clamp({((v_lt - v_ts[v_k]) / V(0.35))})})}));
                v_env.invoke(L"line"_k, {list({list({(v_ox - (v_Fc[L"w"_k] / V(2))), v_y}), list({((v_ox - (v_Fc[L"w"_k] / V(2))) + v_w), v_y})}), v_subC, maximum({V(2), (v_u * V(0.003))}), (V(0.85) * v_out), V(false)});
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzLineFeed"_v, record({
        {L"name"_k, L"行送り"_v},
        {L"en"_k, L"Line Feed"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"type"_v},
        {L"fits"_k, formula([=](Arguments args120) mutable -> V {
            V v_n = args120[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args121) mutable -> V {
            V v_rng = args121[0];
            V v_cut = args121[1];
            V v_st = args121[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st, list({L"display"_v, L"body"_v, L"mono"_v})})}, {L"al"_k, v_rng.invoke(L"pick"_k, {list({L"left"_v, L"left"_v, L"center"_v})})}, {L"paper"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"steps"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(3), V(3)})})}});
        })},
        {L"render"_k, formula([=](Arguments args122) mutable -> V {
            V v_env = args122[0];
            V item123 = v_env;
            V v_W = item123[L"W"_k];
            V v_H = item123[L"H"_k];
            V v_sc = item123[L"sc"_k];
            V v_ctx = item123[L"ctx"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_wu({v_env, V(4), V(6)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.5)}, {L"gap"_k, V(0.42)}})});
            V v_ms = v_units.invoke(L"map"_k, {formula([&](Arguments args124) mutable -> V {
                V v_t = args124[0];
                return v_em({v_t, v_Pm[L"font"_k], record({{L"track"_k, V(0.02)}})});
            })});
            V v_mm = maximum(flatten({v_ms}).items());
            V v_lead = V(1.3);
            V v_size = minimum({((v_W * V(0.76)) / v_mm), ((v_H * V(0.6)) / (v_n * v_lead)), (v_H * V(0.19))});
            V v_bh = ((v_n * v_lead) * v_size);
            V v_bw = (v_mm * v_size);
            V v_pad = (v_size * V(0.3));
            V v_slotY = minimum({(v_H * V(0.9)), (((v_H / V(2)) + (v_bh / V(2))) + (v_size * V(0.7)))});
            V v_Yf = ((v_H / V(2)) - (v_bh / V(2)));
            V v_Yk = formula([=](Arguments args125) mutable -> V {
                V v_k = args125[0];
                return ((v_slotY - (v_size * V(0.1))) - (((v_k + V(1)) * v_lead) * v_size));
            });
            V v_k = v_curIdx({v_ts, v_lt});
            V v_stepE = formula([=](Arguments args126) mutable -> V {
                V v_q = args126[0];
                (v_q = v_clamp({v_q}));
                V v_m = v_Pm[L"steps"_k];
                V v_a = V(std::floor(((v_q * v_m)).number()));
                return (V(v_q >= V(1)) ? V(1) : ((v_a + v_E[L"outExpo"_k]({((v_q * v_m) - v_a)})) / v_m));
            });
            V v_tE = maximum({(v_ts[(v_n - V(1))] + V(0.3)), minimum({(v_ts[(v_n - V(1))] + V(0.6)), ((v_c[L"dur"_k] - v_c[L"outDur"_k]) - V(0.4))})});
            V v_ge = v_E[L"inOutCubic"_k]({v_clamp({((v_lt - v_tE) / V(0.45))})});
            V v_Y = (V(v_k < V(0)) ? v_slotY : v_lerp({(V(v_k > V(0)) ? v_Yk({(v_k - V(1))}) : v_slotY), v_Yk({v_k}), v_stepE({((v_lt - v_ts[v_k]) / V(0.3))})}));
            (v_Y = v_lerp({v_Y, v_Yf, v_ge}));
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_e0 = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.3))})});
            V v_sa = ((V(1) - v_ge) * v_out);
            V v_x0 = ((v_W / V(2)) - (v_bw / V(2)));
            v_ctx.invoke(L"save"_k);
            if(V(v_sa > V(0.01))){
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(-v_W), (-v_H), (v_W * V(3)), (v_H + v_slotY)});
                v_ctx.invoke(L"clip"_k);
            }
            if(([&](V t)->V{return bool(t) ? V(v_k >= V(0)) : t;})(v_Pm[L"paper"_k])){
                v_env.invoke(L"rect"_k, {(v_x0 - v_pad), (v_Y - (v_pad * V(0.5))), (v_bw + (v_pad * V(2))), ((minimum({v_slotY, ((v_Y + v_bh) + (v_pad * V(0.5)))}) - v_Y) + (v_pad * V(0.5))), v_sc[L"dim"_k], (V(0.3) * v_out), V(false)});
            }
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_k); (v_i++)){
                verifyBudget();
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (V(v_Pm[L"al"_k] == L"left"_v) ? v_x0 : (v_W / V(2)))}, {L"y"_k, (v_Y + (((v_i + V(0.5)) * v_lead) * v_size))}, {L"align"_k, (V(v_Pm[L"al"_k] == L"left"_v) ? L"left"_v : L"center"_v)}, {L"track"_k, V(0.02)}, {L"color"_k, (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}})})}));
            }
            v_ctx.invoke(L"restore"_k);
            if(V(v_sa > V(0.01))){
                V v_sw = ((v_bw + (v_pad * V(4.4))) * v_e0);
                V v_sh = maximum({V(5), (v_size * V(0.13))});
                V v_busy = ([&](V t)->V{return bool(t) ? V((v_lt - v_ts[v_k]) < V(0.3)) : t;})(V(v_k >= V(0)));
                v_env.invoke(L"rrect"_k, {((v_W / V(2)) - (v_sw / V(2))), v_slotY, v_sw, v_sh, (v_sh / V(2)), v_subC, v_sa, V(false)});
                v_env.invoke(L"circle"_k, {(((v_W / V(2)) + (v_sw / V(2))) - (v_sh * V(1.6))), (v_slotY + (v_sh / V(2))), (v_sh * V(0.28)), (([&](V t)->V{return bool(t) ? (v_env[L"step"_k] % V(2)) : t;})(v_busy) ? v_sc[L"bg"_k] : v_accC), V(nullptr), V(0), (v_sa * v_e0), V(false)});
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzLob"_v, record({
        {L"name"_k, L"放物線"_v},
        {L"en"_k, L"Lob"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"scatter"_v},
        {L"fits"_k, formula([=](Arguments args127) mutable -> V {
            V v_n = args127[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, v_EB},
        {L"plan"_k, formula([=](Arguments args128) mutable -> V {
            V v_rng = args128[0];
            V v_cut = args128[1];
            V v_st = args128[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st})}, {L"from"_k, v_rng.invoke(L"pick"_k, {list({L"bl"_v, L"br"_v, L"alt"_v})})}, {L"spin"_k, v_rng.invoke(L"pick"_k, {list({V(180), V(270), V(360)})})}, {L"trail"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}});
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
            V v_units = v_wu({v_env, V(5), V(6)});
            V v_n = v_units[L"length"_k];
            V v_ts = v_onsets({v_env, v_n, record({{L"frac"_k, V(0.48)}, {L"gap"_k, V(0.42)}})});
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.82)), (v_H * (v_port ? V(0.5) : V(0.46))), record({{L"maxLines"_k, (v_isTall({v_env}) ? V(4) : V(3))}, {L"maxSize"_k, (v_H * (v_port ? V(0.12) : V(0.19)))}, {L"lead"_k, V(1.3)}})});
            V v_k = v_curIdx({v_ts, v_lt});
            if(V(v_k < V(0))){
                return V(nullptr);
            }
            V v_size = v_F[L"size"_k];
            V v_d = V(0.42);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H * V(0.47));
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_k); (v_i++)){
                verifyBudget();
                V v_p = v_F[L"pos"_k][v_i];
                V v_sd = (V(v_Pm[L"from"_k] == L"bl"_v) ? (-V(1)) : (V(v_Pm[L"from"_k] == L"br"_v) ? V(1) : ((v_i % V(2)) ? V(1) : (-V(1)))));
                V v_Lx = (v_W * (V(v_sd < V(0)) ? V(0.05) : V(0.95)));
                V v_Ly = (v_H * V(0.98));
                V v_tx = (v_cx + v_p[L"x"_k]);
                V v_ty = (v_cy + v_p[L"y"_k]);
                V v_hop = maximum({(v_H * V(0.2)), ((v_Ly - v_ty) * V(0.55))});
                V v_path = formula([=](Arguments args131) mutable -> V {
                    V v_q = args131[0];
                    return list({v_lerp({v_Lx, v_tx, v_q}), (v_lerp({v_Ly, v_ty, v_q}) - (((v_hop * V(4)) * v_q) * (V(1) - v_q)))});
                });
                V v_tau = (v_lt - v_ts[v_i]);
                V v_q = v_clamp({(v_tau / v_d)});
                V item132 = v_path({v_q});
                V v_x = item132[0u];
                V v_y = item132[1u];
                V v_t2 = (v_tau - v_d);
                if(v_Pm[L"trail"_k]){
                    for(V v_j = V(1); V(v_j <= V(11)); (v_j++)){
                        verifyBudget();
                        V v_qq = (v_j / V(12));
                        if(V(v_qq > v_q)){
                            break;
                        }
                        V v_a = ((V(0.6) * (V(1) - v_clamp({((v_tau - (v_qq * v_d)) / V(0.55))}))) * v_out);
                        if(V(v_a < V(0.02))){
                            continue;
                        }
                        V item133 = v_path({v_qq});
                        V v_dx = item133[0u];
                        V v_dy = item133[1u];
                        v_env.invoke(L"circle"_k, {v_dx, v_dy, maximum({V(2), (v_u * V(0.0045))}), v_subC, V(nullptr), V(0), v_a, V(false)});
                    }
                }
                if(V(v_tau < V(0.3))){
                    v_env.invoke(L"circle"_k, {v_Lx, v_Ly, (v_u * (V(0.015) + (V(0.06) * v_E[L"outExpo"_k]({(v_tau / V(0.3))})))), V(nullptr), v_accC, maximum({V(2), (v_u * V(0.004))}), ((V(1) - (v_tau / V(0.3))) * v_out), V(false)});
                }
                (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * v_lerp({V(0.3), V(1), v_E[L"outQuad"_k]({v_q})}))}, {L"x"_k, v_x}, {L"y"_k, (v_y + (V(v_t2 > V(0)) ? ((v_size * V(0.14)) * v_pls({v_t2, V(9), V(21)})) : V(0)))}, {L"rot"_k, ((((-v_sd) * v_Pm[L"spin"_k]) * (V(1) - v_E[L"outCubic"_k]({v_q}))) + (V(v_t2 > V(0)) ? ((v_sd * V(5)) * v_pls({v_t2, V(8), V(17)})) : V(0)))}, {L"color"_k, (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ts[v_i]})}})})}));
            }
            return v_bb;
        })}
    })});
    v_LAY({L"kzInchworm"_v, record({
        {L"name"_k, L"尺取り歩き"_v},
        {L"en"_k, L"Inchworm Crawl"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wave"_v},
        {L"fits"_k, formula([=](Arguments args134) mutable -> V {
            V v_n = args134[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args135) mutable -> V {
            V v_rng = args135[0];
            V v_cut = args135[1];
            V v_st = args135[2];
            return record({{L"font"_k, v_fnt({v_rng, v_st})}, {L"cyc"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(3), V(3)})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}, {L"acc"_k, v_rng.invoke(L"int"_k, {V(0), V(5)})}, {L"track"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args136) mutable -> V {
            V v_env = args136[0];
            V item137 = v_env;
            V v_W = item137[L"W"_k];
            V v_H = item137[L"H"_k];
            V v_sc = item137[L"sc"_k];
            V v_c = v_env[L"cut"_k];
            V v_Pm = v_c[L"params"_k];
            V v_lt = v_env[L"lt"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_lat = v_hasLatin({v_c[L"text"_k]});
            V v_units = v_wu({v_env, V(5), V(6)});
            V v_gm = ([&](V t)->V{return bool(t) ? V(v_gcount({v_c[L"text"_k]}) <= V(8)) : t;})(([&](V t)->V{return bool(t) ? V(v_units[L"length"_k] < V(3)) : t;})(V(!v_lat)));
            if(v_gm){
                (v_units = flatten({v_strip({v_c[L"text"_k]})}));
            }
            V v_n = v_units[L"length"_k];
            V v_F = v_flowUnits({v_units, v_Pm[L"font"_k], (v_W * V(0.74)), (v_H * (v_port ? V(0.5) : V(0.4))), record({{L"maxLines"_k, (v_gm ? V(1) : (v_isTall({v_env}) ? V(4) : V(2)))}, {L"sp"_k, (v_lat ? V(0.55) : (v_gm ? V(0.26) : V(0.4)))}, {L"maxSize"_k, (v_H * (v_port ? V(0.11) : V(0.17)))}, {L"lead"_k, V(1.7)}})});
            V v_size = v_F[L"size"_k];
            V v_T = v_clamp({(v_c[L"dur"_k] * V(0.5)), V(0.5), V(1.5)});
            V v_C = v_Pm[L"cyc"_k];
            V v_cmin = V(0.08);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_accC = v_accOn({v_sc});
            V v_subC = v_subOn({v_sc});
            V v_out = v_tout({v_env});
            V v_ph = (v_clamp({(v_lt / v_T)}) * v_C);
            V v_cyc = minimum({(v_C - V(1)), V(std::floor((v_ph).number()))});
            V v_fr = (V(v_lt >= v_T) ? V(1) : (v_ph - v_cyc));
            V v_cc = (V(v_fr < V(0.5)) ? v_lerp({V(1), v_cmin, v_E[L"inOutSine"_k]({(v_fr / V(0.5))})}) : v_lerp({v_cmin, V(1), v_E[L"inOutSine"_k]({((v_fr - V(0.5)) / V(0.5))})}));
            V v_pf = (V(v_fr < V(0.5)) ? V(0) : v_E[L"inOutSine"_k]({((v_fr - V(0.5)) / V(0.5))}));
            V v_arch = ((V(1) - v_cc) / (V(1) - v_cmin));
            V v_bb = V(nullptr);
            v_F[L"pt"_k].invoke(L"forEach"_k, {formula([&](Arguments args138) mutable -> V {
                V item139 = args138[0];
                V v_a = item139[0u];
                V v_b = item139[1u];
                V v_li = args138[1];
                V v_dir = (((v_li % V(2)) ? (-V(1)) : V(1)) * v_Pm[L"dir"_k]);
                V v_m = (v_b - v_a);
                V v_gaps = list({});
                V v_S = V(0);
                for(V v_i = v_a; V(v_i < (v_b - V(1))); (v_i++)){
                    verifyBudget();
                    V v_g = (((v_F[L"pos"_k][(v_i + V(1))][L"x"_k] - (v_F[L"pos"_k][(v_i + V(1))][L"w"_k] / V(2))) - v_F[L"pos"_k][v_i][L"x"_k]) - (v_F[L"pos"_k][v_i][L"w"_k] / V(2)));
                    v_gaps.invoke(L"push"_k, {v_g});
                    (v_S += (v_g * (V(1) - v_cmin)));
                }
                if(V(v_m == V(1))){
                    (v_S = (v_size * V(0.6)));
                }
                V v_off = ((((-v_dir) * v_S) * ((v_C - v_cyc) - v_pf)) * (V(v_lt >= v_T) ? V(0) : V(1)));
                V v_xs = list({});
                if(V(v_dir > V(0))){
                    (v_xs.at((v_b - V(1))) = (v_F[L"pos"_k][(v_b - V(1))][L"x"_k] + v_off));
                    for(V v_i = (v_b - V(2)); V(v_i >= v_a); (v_i--)){
                        verifyBudget();
                        (v_xs.at(v_i) = (((v_xs[(v_i + V(1))] - (v_F[L"pos"_k][(v_i + V(1))][L"w"_k] / V(2))) - (v_gaps[(v_i - v_a)] * v_cc)) - (v_F[L"pos"_k][v_i][L"w"_k] / V(2))));
                    }
                }else{
                    (v_xs.at(v_a) = (v_F[L"pos"_k][v_a][L"x"_k] + v_off));
                    for(V v_i = (v_a + V(1)); V(v_i < v_b); (v_i++)){
                        verifyBudget();
                        (v_xs.at(v_i) = (((v_xs[(v_i - V(1))] + (v_F[L"pos"_k][(v_i - V(1))][L"w"_k] / V(2))) + (v_gaps[((v_i - V(1)) - v_a)] * v_cc)) + (v_F[L"pos"_k][v_i][L"w"_k] / V(2))));
                    }
                }
                V v_yl = (v_cy + v_F[L"pos"_k][v_a][L"y"_k]);
                if(v_Pm[L"track"_k]){
                    V v_e = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.4))})});
                    V v_y = (v_yl + (v_size * V(0.64)));
                    v_env.invoke(L"line"_k, {list({list({((v_cx - ((v_F[L"w"_k] / V(2)) * v_e)) - (v_size * V(0.3))), v_y}), list({((v_cx + ((v_F[L"w"_k] / V(2)) * v_e)) + (v_size * V(0.3))), v_y})}), v_subC, maximum({V(1.5), (v_u * V(0.003))}), (V(0.7) * v_out), V(false)});
                }
                for(V v_i = v_a; V(v_i < v_b); (v_i++)){
                    verifyBudget();
                    V v_s = (V(v_m > V(1)) ? ((v_i - v_a) / (v_m - V(1))) : V(0.5));
                    V v_lift = (V(v_m > V(1)) ? V(std::sin(((V(3.141592653589793) * (V(0.12) + (V(0.76) * v_s)))).number())) : V(std::sin(((V(3.141592653589793) * v_fr)).number())));
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_units[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_cx + v_xs[v_i])}, {L"y"_k, (v_yl - (((v_size * V(0.42)) * v_arch) * v_lift))}, {L"rot"_k, (V(v_m > V(1)) ? (((-V(16)) * v_arch) * V(std::cos(((V(3.141592653589793) * v_s)).number()))) : V(0))}, {L"color"_k, (V(v_i == (v_Pm[L"acc"_k] % v_n)) ? v_accC : v_sc[L"fg"_k])}, {L"mi"_k, v_i}})})}));
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    V v_getBB = formula([=](Arguments args140) mutable -> V {
        V v_env = args140[0];
        V v_bb = args140[1];
        return root[L"centerBB"_k]({v_env, v_bb});
    });
    V v_dIO = formula([=](Arguments args141) mutable -> V {
        V v_env = args141[0];
        V v_d = fallback(args141[1], V(0.35));
        return (v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / v_d)})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
    });
    V v_dClock = cache();
    bindFormula(v_wordTimes, [=](Arguments args142) mutable -> V {
        V v_env = args142[0];
        V v_nMax = fallback(args142[1], V(6));
        V v_c = v_env[L"cut"_k];
        V v_v = v_dClock.invoke(L"get"_k, {v_c});
        if(v_v){
            return v_v;
        }
        V v_n = maximum({V(1), minimum({v_nMax, ([&](V t)->V{return bool(t) ? t : V(1);})(([&](V t)->V{return bool(t) ? t : list({});})(v_c[L"words"_k])[L"length"_k])})});
        if(([&](V t)->V{return bool(t) ? V(v_c[L"dur"_k] > V(1.2)) : t;})(V(v_n < V(2)))){
            (v_n = V(2));
        }
        V v_dur = v_c[L"dur"_k];
        V v_last = maximum({V(0), minimum({(v_dur * V(0.5)), ((v_n - V(1)) * V(0.38))})});
        (v_v = list({}));
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            v_v.invoke(L"push"_k, {(V(v_n > V(1)) ? ((v_last * v_i) / (v_n - V(1))) : V(0))});
        }
        V v_beats = ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"beats"_k] : t;})(v_env[L"plan"_k]));
        if(([&](V t)->V{return bool(t) ? V(v_n > V(1)) : t;})(v_beats[L"length"_k])){
            V v_pick = list({});
            V v_prev = V(0);
            V sourceentry143 = v_beats;
            for(V entry143 : sourceentry143.each()){
                verifyBudget();
                V v_b = entry143;
                V v_r = (v_b - v_c[L"start"_k]);
                if(V(v_r <= V(0.12))){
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
                (v_v = list({V(0)}).invoke(L"concat"_k, {v_pick}));
            }
        }
        v_dClock.invoke(L"set"_k, {v_c, v_v});
        return v_v;
    });
    V v_isVert = formula([=](Arguments args144) mutable -> V {
        V v_bb = args144[0];
        return V((v_bb[L"y1"_k] - v_bb[L"y0"_k]) > ((v_bb[L"x1"_k] - v_bb[L"x0"_k]) * V(1.3)));
    });
    bindFormula(v_axis, [=](Arguments args145) mutable -> V {
        V v_env = args145[0];
        V v_bb = args145[1];
        V v_pref = args145[2];
        V v_v = v_isVert({v_bb});
        V item146 = v_env;
        V v_W = item146[L"W"_k];
        V v_H = item146[L"H"_k];
        V v_u = minimum({v_W, v_H});
        V v_roomA = (v_v ? (v_W - v_bb[L"x1"_k]) : v_bb[L"y0"_k]);
        V v_roomB = (v_v ? v_bb[L"x0"_k] : (v_H - v_bb[L"y1"_k]));
        V v_s = v_pref;
        if(([&](V t)->V{return bool(t) ? V((V(v_s < V(0)) ? v_roomB : v_roomA) > (V(v_s < V(0)) ? v_roomA : v_roomB)) : t;})(V((V(v_s < V(0)) ? v_roomA : v_roomB) < (v_u * V(0.13))))){
            (v_s = (-v_s));
        }
        V v_room = (V(v_s < V(0)) ? v_roomA : v_roomB);
        V v_at = formula([=](Arguments args147) mutable -> V {
            V v_t = args147[0];
            V v_d = args147[1];
            return (v_v ? list({(V(v_s < V(0)) ? (v_bb[L"x1"_k] + v_d) : (v_bb[L"x0"_k] - v_d)), v_lerp({v_bb[L"y0"_k], v_bb[L"y1"_k], v_t})}) : list({v_lerp({v_bb[L"x0"_k], v_bb[L"x1"_k], v_t}), (V(v_s < V(0)) ? (v_bb[L"y0"_k] - v_d) : (v_bb[L"y1"_k] + v_d))}));
        });
        V v_nrm = (v_v ? list({(V(v_s < V(0)) ? V(1) : (-V(1))), V(0)}) : list({V(0), (V(v_s < V(0)) ? (-V(1)) : V(1))}));
        V v_dirv = (v_v ? list({V(0), V(1)}) : list({V(1), V(0)}));
        return record({{L"v"_k, v_v}, {L"s"_k, v_s}, {L"at"_k, v_at}, {L"nrm"_k, v_nrm}, {L"dirv"_k, v_dirv}, {L"len"_k, (v_v ? (v_bb[L"y1"_k] - v_bb[L"y0"_k]) : (v_bb[L"x1"_k] - v_bb[L"x0"_k]))}, {L"room"_k, v_room}});
    });
    v_DEC({L"kzImpactTicks"_v, record({
        {L"name"_k, L"着地の火花"_v},
        {L"en"_k, L"Impact Ticks"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"sparks"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args148) mutable -> V {
            V v_env = args148[0];
            V v_bb0 = args148[1];
            V v_D = args148[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item149 = v_env;
            V v_sc = item149[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.1)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_n = v_ts[L"length"_k];
            V v_A = v_axis({v_env, v_bb, (v_D[L"low"_k] ? (-V(1)) : V(1))});
            V v_col = v_accOn({v_sc});
            V v_N = (V(5) + (v_D[L"n"_k] | V(0)));
            V v_lw = maximum({V(2), (v_u * V(0.0065))});
            V v_base = (V(std::atan2((v_A[L"nrm"_k][V(1)]).number(), (v_A[L"nrm"_k][V(0)]).number())) / v_DEG);
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                V v_tau = ((v_env[L"lt"_k] - v_ts[v_j]) - V(0.04));
                if(([&](V t)->V{return bool(t) ? t : V(v_tau > V(0.5));})(V(v_tau < V(0)))){
                    continue;
                }
                V v_q = (v_tau / V(0.5));
                V v_e = v_E[L"outExpo"_k]({v_q});
                V item150 = v_A.invoke(L"at"_k, {((v_j + V(0.5)) / v_n), (v_u * V(0.02))});
                V v_x = item150[0u];
                V v_y = item150[1u];
                for(V v_m = V(0); V(v_m < v_N); (v_m++)){
                    verifyBudget();
                    V v_a = (((v_base + v_lerp({(-V(72)), V(72), ((v_m + V(0.5)) / v_N)})) + (root[L"rs"_k]({v_D[L"seed"_k], v_j, v_m}) * V(7))) * v_DEG);
                    V v_r0 = (v_u * (V(0.016) + ((V(0.065) + (V(0.04) * root[L"r"_k]({v_D[L"seed"_k], v_m, v_j, V(2)}))) * v_e)));
                    V v_len = (((v_u * V(0.06)) * (V(1) - v_q)) * (V(0.6) + (V(0.6) * root[L"r"_k]({v_D[L"seed"_k], v_m, v_j, V(3)}))));
                    v_env.invoke(L"line"_k, {list({list({(v_x + (V(std::cos((v_a).number())) * v_r0)), (v_y + (V(std::sin((v_a).number())) * v_r0))}), list({(v_x + (V(std::cos((v_a).number())) * (v_r0 + v_len))), (v_y + (V(std::sin((v_a).number())) * (v_r0 + v_len)))})}), v_col, v_lw, ((V(1) - (v_q * v_q)) * v_o), V(false)});
                }
                V v_hw = ((v_u * V(0.07)) * v_e);
                v_env.invoke(L"line"_k, {list({list({(v_x - (v_A[L"dirv"_k][V(0)] * v_hw)), (v_y - (v_A[L"dirv"_k][V(1)] * v_hw))}), list({(v_x + (v_A[L"dirv"_k][V(0)] * v_hw)), (v_y + (v_A[L"dirv"_k][V(1)] * v_hw))})}), v_col, v_lw, ((V(1) - v_q) * v_o), V(false)});
            }
            return {};
        })}
    })});
    v_DEC({L"kzBounceDot"_v, record({
        {L"name"_k, L"読み玉"_v},
        {L"en"_k, L"Bouncing Ball"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"dots"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args151) mutable -> V {
            V v_env = args151[0];
            V v_bb0 = args151[1];
            V v_D = args151[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item152 = v_env;
            V v_sc = item152[L"sc"_k];
            V v_ctx = item152[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.15)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_n = v_ts[L"length"_k];
            V v_A = v_axis({v_env, v_bb, (v_D[L"low"_k] ? V(1) : (-V(1)))});
            V v_col = v_accOn({v_sc});
            V v_sub = v_subOn({v_sc});
            V v_lt = v_env[L"lt"_k];
            V v_r = (v_u * V(0.019));
            V v_gap = (v_u * V(0.024));
            V v_hopH = minimum({(v_u * V(0.075)), maximum({(v_u * V(0.02)), ((v_A[L"room"_k] - v_gap) - (v_r * V(3)))})});
            V v_k = V(0);
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                if(V(v_lt >= (v_ts[v_j] - minimum({V(0.3), (v_j ? ((v_ts[v_j] - v_ts[(v_j - V(1))]) * V(0.8)) : V(0.3))})))){
                    (v_k = v_j);
                }
            }
            V v_hd = (v_k ? minimum({V(0.3), ((v_ts[v_k] - v_ts[(v_k - V(1))]) * V(0.8))}) : V(0.22));
            V v_q = v_clamp({((v_lt - (v_ts[v_k] - v_hd)) / v_hd)});
            V v_t0 = (v_k ? ((v_k - V(0.5)) / v_n) : (V(0.5) / v_n));
            V v_t1 = ((v_k + V(0.5)) / v_n);
            V v_h = (v_k ? (((v_hopH * V(4)) * v_q) * (V(1) - v_q)) : (((v_hopH * V(2.4)) * (V(1) - v_q)) * (V(1) - v_q)));
            V v_tl = (v_lt - v_ts[v_k]);
            V v_last = V(v_k == (v_n - V(1)));
            if(([&](V t)->V{return bool(t) ? v_last : t;})(V(v_q >= V(1)))){
                (v_h = (((v_hopH * V(0.45)) * V(std::abs((V(std::sin(((v_tl * V(6.5))).number()))).number()))) * V(std::exp((((-v_tl) * V(1.3))).number()))));
            }
            V v_sq = (V(v_q >= V(1)) ? (V(0.35) * V(std::exp((((-v_tl) * V(14))).number()))) : V(0));
            V item153 = v_A.invoke(L"at"_k, {v_lerp({v_t0, v_t1, (v_k ? v_q : V(1))}), ((v_gap + v_r) + v_h)});
            V v_x = item153[0u];
            V v_y = item153[1u];
            for(V v_j = V(0); V(v_j <= v_k); (v_j++)){
                verifyBudget();
                V v_tj = (v_lt - v_ts[v_j]);
                if(V(v_tj < V(0))){
                    continue;
                }
                V item154 = v_A.invoke(L"at"_k, {((v_j + V(0.5)) / v_n), (v_gap * V(0.45))});
                V v_mx = item154[0u];
                V v_my = item154[1u];
                V v_hw = ((v_u * V(0.016)) * v_E[L"outBack"_k]({v_clamp({(v_tj / V(0.2))}), V(2.5)}));
                v_env.invoke(L"line"_k, {list({list({(v_mx - (v_A[L"dirv"_k][V(0)] * v_hw)), (v_my - (v_A[L"dirv"_k][V(1)] * v_hw))}), list({(v_mx + (v_A[L"dirv"_k][V(0)] * v_hw)), (v_my + (v_A[L"dirv"_k][V(1)] * v_hw))})}), (V(v_j == v_k) ? v_col : v_sub), maximum({V(2), (v_u * V(0.004))}), (v_o * (V(v_j == v_k) ? V(1) : V(0.6))), V(false)});
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_x - ((v_A[L"nrm"_k][V(0)] * v_r) * v_sq)), (v_y - ((v_A[L"nrm"_k][V(1)] * v_r) * v_sq))});
            v_ctx.invoke(L"scale"_k, {(v_A[L"v"_k] ? (V(1) - v_sq) : (V(1) + (v_sq * V(0.7)))), (v_A[L"v"_k] ? (V(1) + (v_sq * V(0.7))) : (V(1) - v_sq))});
            v_env.invoke(L"circle"_k, {V(0), V(0), v_r, v_col, V(nullptr), V(0), v_o, V(false)});
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    v_DEC({L"kzUnderRun"_v, record({
        {L"name"_k, L"走る下線"_v},
        {L"en"_k, L"Running Underline"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"arrows"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args155) mutable -> V {
            V v_env = args155[0];
            V v_bb0 = args155[1];
            V v_D = args155[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item156 = v_env;
            V v_sc = item156[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.25)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_n = v_ts[L"length"_k];
            V v_A = v_axis({v_env, v_bb, (v_D[L"low"_k] ? (-V(1)) : V(1))});
            V v_col = v_accOn({v_sc});
            V v_sub = v_subOn({v_sc});
            V v_lt = v_env[L"lt"_k];
            V v_k = maximum({V(0), v_curIdx({v_ts, v_lt})});
            V v_f = v_lerp({(v_k / v_n), ((v_k + V(1)) / v_n), v_spr({(v_lt - v_ts[v_k]), V(9), V(15)})});
            V v_d = (v_u * V(0.035));
            V v_lw = maximum({V(3), (v_u * V(0.007))});
            V v_p0 = v_A.invoke(L"at"_k, {V(0), v_d});
            V v_pe = v_A.invoke(L"at"_k, {V(1), v_d});
            V v_p1 = v_A.invoke(L"at"_k, {v_clamp({v_f, V(0), V(1.03)}), v_d});
            V v_ah = (v_u * V(0.018));
            v_env.invoke(L"line"_k, {list({v_p0, v_pe}), v_sub, maximum({V(1.5), (v_u * V(0.002))}), (V(0.45) * v_o), V(false)});
            for(V v_j = V(1); V(v_j < v_n); (v_j++)){
                verifyBudget();
                V item157 = v_A.invoke(L"at"_k, {(v_j / v_n), v_d});
                V v_x = item157[0u];
                V v_y = item157[1u];
                v_env.invoke(L"line"_k, {list({list({(v_x - ((v_A[L"nrm"_k][V(0)] * v_ah) * V(0.4))), (v_y - ((v_A[L"nrm"_k][V(1)] * v_ah) * V(0.4)))}), list({(v_x + ((v_A[L"nrm"_k][V(0)] * v_ah) * V(0.4))), (v_y + ((v_A[L"nrm"_k][V(1)] * v_ah) * V(0.4)))})}), v_sub, maximum({V(1.5), (v_u * V(0.002))}), (V(0.6) * v_o), V(false)});
            }
            v_env.invoke(L"line"_k, {list({v_p0, v_p1}), v_col, v_lw, v_o, V(false)});
            V v_tip = list({(v_p1[V(0)] + ((v_A[L"dirv"_k][V(0)] * v_ah) * V(1.3))), (v_p1[V(1)] + ((v_A[L"dirv"_k][V(1)] * v_ah) * V(1.3)))});
            v_env.invoke(L"poly"_k, {list({v_tip, list({(v_p1[V(0)] + ((v_A[L"nrm"_k][V(0)] * v_ah) * V(0.8))), (v_p1[V(1)] + ((v_A[L"nrm"_k][V(1)] * v_ah) * V(0.8)))}), list({(v_p1[V(0)] - ((v_A[L"nrm"_k][V(0)] * v_ah) * V(0.8))), (v_p1[V(1)] - ((v_A[L"nrm"_k][V(1)] * v_ah) * V(0.8)))})}), v_col, v_o, V(false)});
            return {};
        })}
    })});
    v_DEC({L"kzWobbleArcs"_v, record({
        {L"name"_k, L"揺れマーク"_v},
        {L"en"_k, L"Wobble Marks"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"rings"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args158) mutable -> V {
            V v_env = args158[0];
            V v_bb0 = args158[1];
            V v_D = args158[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item159 = v_env;
            V v_sc = item159[L"sc"_k];
            V v_W = item159[L"W"_k];
            V v_H = item159[L"H"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.2)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_k = maximum({V(0), v_curIdx({v_ts, v_env[L"lt"_k]})});
            V v_tau = (v_env[L"lt"_k] - v_ts[v_k]);
            V v_col = (v_D[L"accent"_k] ? v_accOn({v_sc}) : v_subOn({v_sc}));
            V v_v = v_isVert({v_bb});
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_span = (v_v ? (v_bb[L"x1"_k] - v_bb[L"x0"_k]) : (v_bb[L"y1"_k] - v_bb[L"y0"_k]));
            V v_R = maximum({(v_u * V(0.13)), (v_span * V(0.85))});
            V v_N = (V(2) + minimum({V(2), (v_D[L"n"_k] | V(0))}));
            for(V v_m = V(0); V(v_m < v_N); (v_m++)){
                verifyBudget();
                V v_kick = V(std::exp((((-maximum({V(0), (v_tau - (v_m * V(0.04)))})) * V(6))).number()));
                V v_d = ((v_u * (V(0.034) + (V(0.036) * v_m))) + (((v_u * V(0.04)) * v_kick) * (V(v_tau >= (v_m * V(0.04))) ? V(1) : V(0))));
                V v_half = ((V(30) - (v_m * V(5))) * (V(0.75) + (V(0.25) * v_kick)));
                V v_a = (((V(0.4) + (V(0.6) * v_kick)) * v_o) * (V(1) - (v_m * V(0.18))));
                V v_lw = maximum({V(2.5), (v_u * (V(0.009) - (v_m * V(0.002))))});
                V v_wob = ((root[L"rs"_k]({v_D[L"seed"_k], v_env[L"step"_k], v_m}) * V(2.5)) * v_kick);
                V sourceentry160 = list({(-V(1)), V(1)});
                for(V entry160 : sourceentry160.each()){
                    verifyBudget();
                    V v_s = entry160;
                    if(v_v){
                        V v_y = (V(v_s < V(0)) ? (v_bb[L"y0"_k] - v_d) : (v_bb[L"y1"_k] + v_d));
                        if(([&](V t)->V{return bool(t) ? t : V(v_y > (v_H * V(0.98)));})(V(v_y < (v_H * V(0.02))))){
                            continue;
                        }
                        v_env.invoke(L"arc"_k, {v_cx, (v_y - (v_s * v_R)), v_R, (((V(90) * v_s) - v_half) + v_wob), (((V(90) * v_s) + v_half) + v_wob), v_col, v_lw, v_a, V(false)});
                    }else{
                        V v_x = (V(v_s < V(0)) ? (v_bb[L"x0"_k] - v_d) : (v_bb[L"x1"_k] + v_d));
                        if(([&](V t)->V{return bool(t) ? t : V(v_x > (v_W * V(0.98)));})(V(v_x < (v_W * V(0.02))))){
                            continue;
                        }
                        v_env.invoke(L"arc"_k, {(v_x - (v_s * v_R)), v_cy, v_R, (((V(v_s < V(0)) ? V(180) : V(0)) - v_half) + v_wob), (((V(v_s < V(0)) ? V(180) : V(0)) + v_half) + v_wob), v_col, v_lw, v_a, V(false)});
                    }
                }
            }
            return {};
        })}
    })});
    v_DEC({L"kzMarchFrame"_v, record({
        {L"name"_k, L"行進する破線"_v},
        {L"en"_k, L"Marching Frame"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"brackets"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args161) mutable -> V {
            V v_env = args161[0];
            V v_bb0 = args161[1];
            V v_D = args161[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item162 = v_env;
            V v_sc = item162[L"sc"_k];
            V v_ctx = item162[L"ctx"_k];
            V v_W = item162[L"W"_k];
            V v_H = item162[L"H"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.3)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_pad = (v_u * V(0.045));
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_env[L"lt"_k] / V(0.4))})});
            V v_x0 = maximum({(v_W * V(0.025)), (v_bb[L"x0"_k] - (v_pad * (V(2) - v_e)))});
            V v_y0 = maximum({(v_H * V(0.025)), (v_bb[L"y0"_k] - (v_pad * (V(2) - v_e)))});
            V v_x1 = minimum({(v_W * V(0.975)), (v_bb[L"x1"_k] + (v_pad * (V(2) - v_e)))});
            V v_y1 = minimum({(v_H * V(0.975)), (v_bb[L"y1"_k] + (v_pad * (V(2) - v_e)))});
            V v_dash = (v_u * V(0.022));
            V v_per = (v_dash * V(2));
            V v_ph = ((v_env[L"ltb"_k] * v_u) * V(0.02));
            V sourceentry163 = v_ts;
            for(V entry163 : sourceentry163.each()){
                verifyBudget();
                V v_t = entry163;
                if(V(v_env[L"ltb"_k] > v_t)){
                    (v_ph += ((v_per * V(2.5)) * (V(1) - V(std::exp((((-(v_env[L"ltb"_k] - v_t)) * V(5))).number())))));
                }
            }
            (v_ph *= (v_D[L"right"_k] ? (-V(1)) : V(1)));
            V v_r = minimum({(v_u * V(0.02)), ((v_x1 - v_x0) / V(2)), ((v_y1 - v_y0) / V(2))});
            V v_path = formula([=](Arguments ) mutable -> V {
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(v_x0 + v_r), v_y0});
                v_ctx.invoke(L"arcTo"_k, {v_x1, v_y0, v_x1, v_y1, v_r});
                v_ctx.invoke(L"arcTo"_k, {v_x1, v_y1, v_x0, v_y1, v_r});
                v_ctx.invoke(L"arcTo"_k, {v_x0, v_y1, v_x0, v_y0, v_r});
                v_ctx.invoke(L"arcTo"_k, {v_x0, v_y0, v_x1, v_y0, v_r});
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"lineCap"_k) = L"butt"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.8) * v_o));
            (v_ctx.at(L"strokeStyle"_k) = v_subOn({v_sc}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(2), (v_u * V(0.004))}));
            v_ctx.invoke(L"setLineDash"_k, {list({v_dash, v_dash})});
            (v_ctx.at(L"lineDashOffset"_k) = (-v_ph));
            v_path({});
            v_ctx.invoke(L"stroke"_k);
            V v_L = (V(2) * (((v_x1 - v_x0) + v_y1) - v_y0));
            (v_ctx.at(L"globalAlpha"_k) = v_o);
            (v_ctx.at(L"strokeStyle"_k) = v_accOn({v_sc}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(3), (v_u * V(0.007))}));
            v_ctx.invoke(L"setLineDash"_k, {list({(v_dash * V(3)), maximum({V(1), (v_L - (v_dash * V(3)))})})});
            (v_ctx.at(L"lineDashOffset"_k) = ((-v_ph) * V(2)));
            v_path({});
            v_ctx.invoke(L"stroke"_k);
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    bindFormula(v_cornerSpot, [=](Arguments args165) mutable -> V {
        V v_env = args165[0];
        V v_bb = args165[1];
        V v_w = args165[2];
        V v_h = args165[3];
        V v_D = args165[4];
        V item166 = v_env;
        V v_W = item166[L"W"_k];
        V v_H = item166[L"H"_k];
        V v_mx = (v_W * V(0.05));
        V v_my = (v_H * V(0.05));
        V v_cand = list({list({v_D[L"right"_k], v_D[L"low"_k]}), list({V(!v_D[L"right"_k]), v_D[L"low"_k]}), list({v_D[L"right"_k], V(!v_D[L"low"_k])}), list({V(!v_D[L"right"_k]), V(!v_D[L"low"_k])})});
        V sourceentry167 = v_cand;
        for(V entry167 : sourceentry167.each()){
            verifyBudget();
            V item168 = entry167;
            V v_r = item168[0u];
            V v_l = item168[1u];
            V v_x = (v_r ? ((v_W - v_mx) - (v_w / V(2))) : (v_mx + (v_w / V(2))));
            V v_y = (v_l ? ((v_H - v_my) - (v_h / V(2))) : (v_my + (v_h / V(2))));
            if(([&](V t)->V{return bool(t) ? t : V((v_y - (v_h / V(2))) > v_bb[L"y1"_k]);})(([&](V t)->V{return bool(t) ? t : V((v_y + (v_h / V(2))) < v_bb[L"y0"_k]);})(([&](V t)->V{return bool(t) ? t : V((v_x - (v_w / V(2))) > v_bb[L"x1"_k]);})(V((v_x + (v_w / V(2))) < v_bb[L"x0"_k]))))){
                return list({v_x, v_y});
            }
        }
        return V(nullptr);
    });
    v_DEC({L"kzMetronome"_v, record({
        {L"name"_k, L"拍の針"_v},
        {L"en"_k, L"Metronome Arm"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"shapes"_v},
        {L"layer"_k, L"front"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args169) mutable -> V {
            V v_env = args169[0];
            V v_bb0 = args169[1];
            V v_D = args169[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item170 = v_env;
            V v_sc = item170[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.3)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_Lr = (v_u * V(0.18));
            V v_sp = v_cornerSpot({v_env, v_bb, (v_Lr * V(1.5)), (v_Lr * V(1.2)), v_D});
            if(V(!v_sp)){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_k = maximum({V(0), v_curIdx({v_ts, v_env[L"lt"_k]})});
            V v_A0 = V(30);
            V v_sub = v_subOn({v_sc});
            V v_col = v_accOn({v_sc});
            V v_lw = maximum({V(2.5), (v_u * V(0.006))});
            V v_tg = formula([=](Arguments args171) mutable -> V {
                V v_j = args171[0];
                return (((v_j % V(2)) ? V(1) : (-V(1))) * v_A0);
            });
            V v_tau = (v_env[L"lt"_k] - v_ts[v_k]);
            V v_ang = (V(v_k == V(0)) ? (v_tg({V(0)}) * v_E[L"outBack"_k]({v_clamp({(v_env[L"lt"_k] / V(0.3))}), V(1.6)})) : (v_lerp({v_tg({(v_k - V(1))}), v_tg({v_k}), v_E[L"inOutCubic"_k]({v_clamp({(v_tau / V(0.2))})})}) + (V(v_tau > V(0.2)) ? ((v_tg({v_k}) * V(0.12)) * v_pls({(v_tau - V(0.2)), V(7), V(22)})) : V(0))));
            V v_px = v_sp[V(0)];
            V v_py = (v_sp[V(1)] + (v_Lr * V(0.5)));
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_env[L"lt"_k] / V(0.35))})});
            v_env.invoke(L"arc"_k, {v_px, v_py, (v_Lr * v_e), (((-V(90)) - v_A0) - V(4)), (((-V(90)) + v_A0) + V(4)), v_sub, maximum({V(1.5), (v_u * V(0.0025))}), (V(0.7) * v_o), V(false)});
            for(V v_m = (-V(2)); V(v_m <= V(2)); (v_m++)){
                verifyBudget();
                V v_a = (((-V(90)) + ((v_m * v_A0) / V(2))) * v_DEG);
                V v_r0 = ((v_Lr * ((v_m % V(2)) ? V(0.95) : V(0.9))) * v_e);
                v_env.invoke(L"line"_k, {list({list({(v_px + (V(std::cos((v_a).number())) * v_r0)), (v_py + (V(std::sin((v_a).number())) * v_r0))}), list({(v_px + ((V(std::cos((v_a).number())) * v_Lr) * v_e)), (v_py + ((V(std::sin((v_a).number())) * v_Lr) * v_e))})}), v_sub, maximum({V(1.5), (v_u * V(0.0025))}), (V(0.7) * v_o), V(false)});
            }
            V v_a = (((-V(90)) + v_ang) * v_DEG);
            V v_ex = (v_px + (((V(std::cos((v_a).number())) * v_Lr) * V(0.9)) * v_e));
            V v_ey = (v_py + (((V(std::sin((v_a).number())) * v_Lr) * V(0.9)) * v_e));
            v_env.invoke(L"line"_k, {list({list({v_px, v_py}), list({v_ex, v_ey})}), v_sc[L"fg"_k], v_lw, v_o, V(false)});
            v_env.invoke(L"circle"_k, {v_lerp({v_px, v_ex, V(0.62)}), v_lerp({v_py, v_ey, V(0.62)}), ((v_u * V(0.018)) * v_e), v_col, V(nullptr), V(0), v_o, V(false)});
            v_env.invoke(L"circle"_k, {v_px, v_py, (v_u * V(0.007)), v_sc[L"fg"_k], V(nullptr), V(0), v_o, V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_px - ((v_Lr * V(0.3)) * v_e)), (v_py + (v_u * V(0.012)))}), list({(v_px + ((v_Lr * V(0.3)) * v_e)), (v_py + (v_u * V(0.012)))})}), v_sub, v_lw, (V(0.8) * v_o), V(false)});
            return {};
        })}
    })});
    v_DEC({L"kzSpringCoils"_v, record({
        {L"name"_k, L"ばね支え"_v},
        {L"en"_k, L"Spring Coils"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"waveform"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args172) mutable -> V {
            V v_env = args172[0];
            V v_bb0 = args172[1];
            V v_D = args172[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item173 = v_env;
            V v_sc = item173[L"sc"_k];
            V v_W = item173[L"W"_k];
            V v_H = item173[L"H"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.3)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_k = maximum({V(0), v_curIdx({v_ts, v_env[L"lt"_k]})});
            V v_jig = v_pls({(v_env[L"lt"_k] - v_ts[v_k]), V(6), V(26)});
            V v_sub = v_subOn({v_sc});
            V v_col = v_accOn({v_sc});
            V v_horiz = v_isVert({v_bb});
            V v_gap = (v_u * V(0.03));
            V v_lw = maximum({V(2), (v_u * V(0.004))});
            V v_N = (V(7) + (V(2) * minimum({V(2), (v_D[L"n"_k] | V(0))})));
            V v_amp = (v_u * V(0.022));
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_env[L"lt"_k] / V(0.4))})});
            V v_c = (v_horiz ? v_clamp({((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2)), (v_H * V(0.08)), (v_H * V(0.92))}) : v_clamp({((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)), (v_W * V(0.08)), (v_W * V(0.92))}));
            V sourceentry174 = list({(-V(1)), V(1)});
            for(V entry174 : sourceentry174.each()){
                verifyBudget();
                V v_s = entry174;
                V v_wall = (v_horiz ? (V(v_s < V(0)) ? (v_W * V(0.03)) : (v_W * V(0.97))) : (V(v_s < V(0)) ? (v_H * V(0.03)) : (v_H * V(0.97))));
                V v_inner0 = ((v_horiz ? (V(v_s < V(0)) ? v_bb[L"x0"_k] : v_bb[L"x1"_k]) : (V(v_s < V(0)) ? v_bb[L"y0"_k] : v_bb[L"y1"_k])) + (v_s * v_gap));
                V v_inner = (v_lerp({v_wall, v_inner0, v_e}) + ((((v_s * v_u) * V(0.018)) * v_jig) * (V(v_s < V(0)) ? V(1) : (-V(1)))));
                if(V(((v_inner - v_wall) * (-v_s)) < (v_u * V(0.04)))){
                    continue;
                }
                V v_pts = list({});
                V v_L = (v_inner - v_wall);
                V v_pt = formula([=](Arguments args175) mutable -> V {
                    V v_a = args175[0];
                    V v_b = args175[1];
                    return (v_horiz ? list({v_a, v_b}) : list({v_b, v_a}));
                });
                v_pts.invoke(L"push"_k, {v_pt({v_wall, v_c})});
                v_pts.invoke(L"push"_k, {v_pt({(v_wall + (v_L * V(0.06))), v_c})});
                for(V v_m = V(0); V(v_m < v_N); (v_m++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {v_pt({(v_wall + (v_L * (V(0.08) + ((V(0.84) * (v_m + V(0.5))) / v_N)))), (v_c + ((((v_m % V(2)) ? V(1) : (-V(1))) * v_amp) * v_clamp({(((v_u * V(0.3)) / V(std::abs((v_L).number()))) + V(0.5)), V(0.7), V(1.5)})))})});
                }
                v_pts.invoke(L"push"_k, {v_pt({(v_wall + (v_L * V(0.94))), v_c})});
                v_pts.invoke(L"push"_k, {v_pt({v_inner, v_c})});
                v_env.invoke(L"line"_k, {v_pts, v_sub, v_lw, (V(0.9) * v_o), V(false)});
                V v_ph = (v_u * V(0.035));
                v_env.invoke(L"line"_k, {list({v_pt({v_inner, (v_c - v_ph)}), v_pt({v_inner, (v_c + v_ph)})}), v_col, (v_lw * V(1.6)), v_o, V(false)});
                v_env.invoke(L"line"_k, {list({v_pt({v_wall, (v_c - (v_ph * V(1.3)))}), v_pt({v_wall, (v_c + (v_ph * V(1.3)))})}), v_sub, (v_lw * V(1.6)), (V(0.9) * v_o), V(false)});
            }
            return {};
        })}
    })});
    v_DEC({L"kzChevronRun"_v, record({
        {L"name"_k, L"流れる山形"_v},
        {L"en"_k, L"Chevron Lane"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"arrows"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args176) mutable -> V {
            V v_env = args176[0];
            V v_bb0 = args176[1];
            V v_D = args176[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item177 = v_env;
            V v_sc = item177[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.3)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_n = v_ts[L"length"_k];
            V v_A = v_axis({v_env, v_bb, (v_D[L"low"_k] ? (-V(1)) : V(1))});
            V v_lt = v_env[L"ltb"_k];
            V v_k = maximum({V(0), v_curIdx({v_ts, v_lt})});
            V v_g = (v_u * V(0.036));
            V v_M = maximum({V(3), minimum({V(40), V(std::floor(((v_A[L"len"_k] / v_g)).number()))})});
            V v_sz = (v_u * V(0.015));
            V v_lw = maximum({V(2), (v_u * V(0.005))});
            V v_d = (v_u * V(0.05));
            V v_ph = (v_lt * V(0.55));
            V sourceentry178 = v_ts;
            for(V entry178 : sourceentry178.each()){
                verifyBudget();
                V v_t = entry178;
                if(V(v_lt > v_t)){
                    (v_ph += (V(1.2) * (V(1) - V(std::exp((((-(v_lt - v_t)) * V(6))).number())))));
                }
            }
            V v_head = (v_lerp({(v_k / v_n), ((v_k + V(1)) / v_n), V(0.5)}) + (v_k ? ((-(V(1) / v_n)) * v_sprg({(v_lt - v_ts[v_k]), V(8), V(12)})) : V(0)));
            V v_col = v_accOn({v_sc});
            V v_sub = v_subOn({v_sc});
            for(V v_m = V(0); V(v_m < v_M); (v_m++)){
                verifyBudget();
                V v_t = ((v_m + (v_ph % V(1))) / v_M);
                V v_edge = v_clamp({(minimum({v_t, (V(1) - v_t)}) * V(7))});
                V v_hot = V(std::exp(((-V(std::pow(((((v_t - v_head) * v_n) * V(1.3))).number(), (V(2)).number())))).number()));
                V item179 = v_A.invoke(L"at"_k, {v_t, v_d});
                V v_x = item179[0u];
                V v_y = item179[1u];
                V v_a = (((V(0.3) + (V(0.7) * v_hot)) * v_edge) * v_o);
                if(V(v_a < V(0.02))){
                    continue;
                }
                V v_tip = list({(v_x + ((v_A[L"dirv"_k][V(0)] * v_sz) * V(0.6))), (v_y + ((v_A[L"dirv"_k][V(1)] * v_sz) * V(0.6)))});
                V v_b0 = list({(v_x - ((v_A[L"dirv"_k][V(0)] * v_sz) * V(0.6))), (v_y - ((v_A[L"dirv"_k][V(1)] * v_sz) * V(0.6)))});
                v_env.invoke(L"line"_k, {list({list({(v_b0[V(0)] + (v_A[L"nrm"_k][V(0)] * v_sz)), (v_b0[V(1)] + (v_A[L"nrm"_k][V(1)] * v_sz))}), v_tip, list({(v_b0[V(0)] - (v_A[L"nrm"_k][V(0)] * v_sz)), (v_b0[V(1)] - (v_A[L"nrm"_k][V(1)] * v_sz))})}), (V(v_hot > V(0.5)) ? v_col : v_sub), v_lw, v_a, V(false)});
            }
            return {};
        })}
    })});
    v_DEC({L"kzWhooshCurls"_v, record({
        {L"name"_k, L"巻き風"_v},
        {L"en"_k, L"Whoosh Curls"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"slash"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args180) mutable -> V {
            V v_env = args180[0];
            V v_bb0 = args180[1];
            V v_D = args180[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item181 = v_env;
            V v_sc = item181[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.1)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_n = v_ts[L"length"_k];
            V v_col = (v_D[L"accent"_k] ? v_accOn({v_sc}) : v_subOn({v_sc}));
            V v_lw = maximum({V(2.5), (v_u * V(0.006))});
            V v_lt = v_env[L"lt"_k];
            V v_life = V(0.8);
            V v_ev = v_ts.invoke(L"map"_k, {formula([&](Arguments args182) mutable -> V {
                V v_t = args182[0];
                V v_j = args182[1];
                return list({v_t, v_j});
            })});
            for(V v_m = V(1), v_t = (v_ts[(v_n - V(1))] + V(0.9)); ([&](V t)->V{return bool(t) ? V(v_t < (v_env[L"cut"_k][L"dur"_k] - V(0.4))) : t;})(V(v_m <= V(6))); ((v_m++), (v_t += V(0.9)))){
                verifyBudget();
                v_ev.invoke(L"push"_k, {list({v_t, (v_n + v_m)})});
            }
            V sourceentry183 = v_ev;
            for(V entry183 : sourceentry183.each()){
                verifyBudget();
                V item184 = entry183;
                V v_t0 = item184[0u];
                V v_j = item184[1u];
                V v_tau = ((v_lt - v_t0) - V(0.03));
                if(([&](V t)->V{return bool(t) ? t : V(v_tau > v_life);})(V(v_tau < V(0)))){
                    continue;
                }
                V v_q = (v_tau / v_life);
                V v_side = (((v_j + (v_D[L"low"_k] ? V(1) : V(0))) % V(2)) ? V(1) : (-V(1)));
                V v_A = v_axis({v_env, v_bb, v_side});
                V v_late = V(v_j >= v_n);
                V v_f = (v_late ? root[L"r"_k]({v_D[L"seed"_k], v_j, V(1)}) : ((v_j + V(0.5)) / v_n));
                V item185 = v_A.invoke(L"at"_k, {v_f, (v_u * V(0.035))});
                V v_ox = item185[0u];
                V v_oy = item185[1u];
                V v_sc0 = ((v_u * (V(0.032) + (V(0.012) * root[L"r"_k]({v_D[L"seed"_k], v_j, V(2)})))) * (v_late ? V(0.8) : V(1)));
                V v_bk = (v_D[L"right"_k] ? V(1) : (-V(1)));
                V v_pts = list({});
                for(V v_s = V(0); V(v_s <= V(40)); (v_s++)){
                    verifyBudget();
                    V v_th = v_lerp({(-V(1.4)), V(7.7), (v_s / V(40))});
                    V v_a = (v_th - (V(1.9) * V(std::sin((v_th).number()))));
                    V v_b = ((V(1) - (V(1.9) * V(std::cos((v_th).number())))) + V(0.9));
                    v_pts.invoke(L"push"_k, {list({((v_ox + ((((v_A[L"dirv"_k][V(0)] * v_a) * v_bk) + ((v_A[L"nrm"_k][V(0)] * v_b) * V(0.55))) * v_sc0)) + ((((v_A[L"dirv"_k][V(0)] * v_bk) * v_sc0) * V(2)) * v_q)), ((v_oy + ((((v_A[L"dirv"_k][V(1)] * v_a) * v_bk) + ((v_A[L"nrm"_k][V(1)] * v_b) * V(0.55))) * v_sc0)) + ((((v_A[L"dirv"_k][V(1)] * v_bk) * v_sc0) * V(2)) * v_q))})});
                }
                V v_hd = round((V(40) * v_E[L"outCubic"_k]({v_clamp({(v_q * V(1.7))})})));
                V v_tl = round((V(40) * v_E[L"inCubic"_k]({v_clamp({((v_q * V(1.25)) - V(0.25))})})));
                if(V((v_hd - v_tl) >= V(1))){
                    v_env.invoke(L"line"_k, {v_pts.invoke(L"slice"_k, {v_tl, (v_hd + V(1))}), v_col, v_lw, ((v_late ? V(0.55) : V(0.9)) * v_o), V(false)});
                }
            }
            return {};
        })}
    })});
    v_DEC({L"kzPushRods"_v, record({
        {L"name"_k, L"押しピストン"_v},
        {L"en"_k, L"Push Rods"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"bars"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args186) mutable -> V {
            V v_env = args186[0];
            V v_bb0 = args186[1];
            V v_D = args186[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item187 = v_env;
            V v_sc = item187[L"sc"_k];
            V v_W = item187[L"W"_k];
            V v_H = item187[L"H"_k];
            V v_u = v_U({v_env});
            V v_o = v_dIO({v_env, V(0.3)});
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_sub = v_subOn({v_sc});
            V v_col = v_accOn({v_sc});
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_lt / V(0.4))})});
            V v_horiz = V(v_isVert({v_bb}) != V(!V(!([&](V t)->V{return bool(t) ? V(minimum({v_bb[L"y0"_k], (v_H - v_bb[L"y1"_k])}) > (v_u * V(0.16))) : t;})(([&](V t)->V{return bool(t) ? V(minimum({v_bb[L"x0"_k], (v_W - v_bb[L"x1"_k])}) > (v_u * V(0.16))) : t;})((v_D[L"v"_k] % V(2)))))));
            V v_th = maximum({V(4), (v_u * V(0.012))});
            V v_rest = (v_u * V(0.06));
            V v_span = (v_horiz ? (v_bb[L"y1"_k] - v_bb[L"y0"_k]) : (v_bb[L"x1"_k] - v_bb[L"x0"_k]));
            V v_hp = v_clamp({(v_span * V(0.3)), (v_u * V(0.03)), (v_u * V(0.09))});
            V v_c = (v_horiz ? v_clamp({((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2)), (v_H * V(0.08)), (v_H * V(0.92))}) : v_clamp({((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)), (v_W * V(0.08)), (v_W * V(0.92))}));
            V sourceentry188 = list({(-V(1)), V(1)});
            for(V entry188 : sourceentry188.each()){
                verifyBudget();
                V v_s = entry188;
                V v_push = V(0);
                v_ts.invoke(L"forEach"_k, {formula([&](Arguments args189) mutable -> V {
                    V v_t = args189[0];
                    V v_j = args189[1];
                    if(([&](V t)->V{return bool(t) ? V(((v_j % V(2)) ? V(1) : (-V(1))) != v_s) : t;})(v_j)){
                        return V{};
                    }
                    V v_tau = ((v_lt - v_t) + V(0.05));
                    if(V(v_tau > V(0))){
                        (v_push = maximum({v_push, (V(v_tau < V(0.05)) ? (v_tau / V(0.05)) : V(std::exp((((-(v_tau - V(0.05))) * V(6))).number())))}));
                    }
                    return {};
                })});
                V v_edge = (v_horiz ? (V(v_s < V(0)) ? V(0) : v_W) : (V(v_s < V(0)) ? V(0) : v_H));
                V v_tgt = ((v_horiz ? (V(v_s < V(0)) ? v_bb[L"x0"_k] : v_bb[L"x1"_k]) : (V(v_s < V(0)) ? v_bb[L"y0"_k] : v_bb[L"y1"_k])) + (v_s * ((v_u * V(0.014)) + (v_rest * (V(1) - v_push)))));
                if(V(((v_tgt - v_edge) * (-v_s)) < (v_u * V(0.03)))){
                    continue;
                }
                V v_tip = v_lerp({v_edge, v_tgt, v_e});
                V v_a = minimum({v_edge, v_tip});
                V v_b = V(std::abs(((v_tip - v_edge)).number()));
                if(v_horiz){
                    v_env.invoke(L"rect"_k, {v_a, (v_c - (v_th / V(2))), v_b, v_th, v_sub, (V(0.9) * v_o), V(false)});
                    v_env.invoke(L"rect"_k, {(v_tip - (V(v_s < V(0)) ? v_th : V(0))), (v_c - v_hp), v_th, (v_hp * V(2)), v_col, v_o, V(false)});
                }else{
                    v_env.invoke(L"rect"_k, {(v_c - (v_th / V(2))), v_a, v_th, v_b, v_sub, (V(0.9) * v_o), V(false)});
                    v_env.invoke(L"rect"_k, {(v_c - v_hp), (v_tip - (V(v_s < V(0)) ? v_th : V(0))), (v_hp * V(2)), v_th, v_col, v_o, V(false)});
                }
            }
            return {};
        })}
    })});
    V v_Ac = formula([=](Arguments args190) mutable -> V {
        V v_c = args190[0];
        V v_a = args190[1];
        return root[L"rgba"_k]({v_c, (round((v_clamp({v_a}) * V(1000))) / V(1000))});
    });
    V v_wrap = formula([=](Arguments args191) mutable -> V {
        V v_v = args191[0];
        V v_m = args191[1];
        return (((v_v % v_m) + v_m) % v_m);
    });
    V v_bgRun = cache();
    V v_bgT = formula([=](Arguments args192) mutable -> V {
        V v_env = args192[0];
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
    V v_fadeIn = formula([=](Arguments args193) mutable -> V {
        V v_env = args193[0];
        V v_d = fallback(args193[1], V(0.6));
        return v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / v_d)})});
    });
    V v_BG = formula([=](Arguments args194) mutable -> V {
        V v_k = args194[0];
        V v_d = args194[1];
        return root[L"register"_k]({L"bg"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args195) mutable -> V {
                V v_env = args195[0];
                V v_Q = args195[1];
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup196{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_env, ([&](V t)->V{return bool(t) ? t : record();})(v_Q), v_ctx});
                }}
                return {};
            })}
        })}), v_P});
    });
    V v_bs = formula([=](Arguments args197) mutable -> V {
        V v_rng = args197[0];
        return v_rng.invoke(L"int"_k, {V(1), V(1000000000)});
    });
    v_BG({L"kzKickStreaks"_v, record({
        {L"name"_k, L"加速する筋"_v},
        {L"en"_k, L"Kick Streaks"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args198) mutable -> V {
            V v_rng = args198[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), V(180), (-V(18)), V(162), V(90)})})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(12), V(18)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.1)})}});
        })},
        {L"draw"_k, formula([=](Arguments args199) mutable -> V {
            V v_env = args199[0];
            V v_Q = args199[1];
            V v_ctx = args199[2];
            V item200 = v_env;
            V v_W = item200[L"W"_k];
            V v_H = item200[L"H"_k];
            V v_sc = item200[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_u = minimum({v_W, v_H});
            V v_c = v_env[L"cut"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(14);})(v_Q[L"n"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.06);})(v_Q[L"k"_k]);
            V v_lt = (v_c ? maximum({V(0), (v_env[L"t"_k] - v_c[L"start"_k])}) : V(0));
            V v_idx = (v_c ? (v_c[L"index"_k] | V(0)) : V(0));
            V v_trav = ((v_env[L"t"_k] * V(0.05)) + (V(0.3) * ((v_idx + V(1)) - V(std::exp((((-v_lt) * V(5))).number())))));
            V v_D = V(std::hypot((v_W).number(), (v_H).number()));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {(([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"ang"_k]) * v_DEG)});
            V v_speed = V(std::exp((((-v_lt) * V(5))).number()));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_dep = (V(0.5) + root[L"r"_k]({v_s, v_i, V(1)}));
                V v_len = ((v_D * (V(0.08) + (V(0.2) * root[L"r"_k]({v_s, v_i, V(2)})))) * (V(1) + (V(0.8) * v_speed)));
                V v_th = maximum({V(2), (v_u * (V(0.004) + ((V(0.02) * root[L"r"_k]({v_s, v_i, V(3)})) * root[L"r"_k]({v_s, v_i, V(6)}))))});
                V v_x = ((v_wrap({((root[L"r"_k]({v_s, v_i, V(4)}) * (v_D + v_len)) + ((v_trav * v_dep) * v_D)), (v_D + v_len)}) - v_len) - (v_D / V(2)));
                V v_y = ((root[L"r"_k]({v_s, v_i, V(5)}) - V(0.5)) * v_D);
                (v_ctx.at(L"fillStyle"_k) = (V((v_i % V(6)) == V(2)) ? v_Ac({v_sc[L"accent"_k], (v_k * V(1.3))}) : v_Ac({v_sc[L"fg"_k], (v_k * (V(0.6) + (V(0.7) * root[L"r"_k]({v_s, v_i, V(7)}))))})));
                v_ctx.invoke(L"fillRect"_k, {v_x, (v_y - (v_th / V(2))), v_len, v_th});
            }
            return {};
        })}
    })});
    v_BG({L"kzRollSquare"_v, record({
        {L"name"_k, L"転がる四角"_v},
        {L"en"_k, L"Rolling Square"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args201) mutable -> V {
            V v_rng = args201[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(2.6), V(3.6)})}, {L"s"_k, v_rng.invoke(L"range"_k, {V(0.5), V(0.66)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.055)})}, {L"two"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"draw"_k, formula([=](Arguments args202) mutable -> V {
            V v_env = args202[0];
            V v_Q = args202[1];
            V v_ctx = args202[2];
            V item203 = v_env;
            V v_W = item203[L"W"_k];
            V v_H = item203[L"H"_k];
            V v_sc = item203[L"sc"_k];
            V v_u = minimum({v_W, v_H});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.045);})(v_Q[L"k"_k]);
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            V v_fl = (v_H * V(0.9));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env, V(0.8)}));
            (v_ctx.at(L"fillStyle"_k) = v_Ac({v_sc[L"fg"_k], (v_k * V(1.6))}));
            v_ctx.invoke(L"fillRect"_k, {V(0), v_fl, v_W, maximum({V(2), (v_u * V(0.003))})});
            V v_roll = formula([=](Arguments args204) mutable -> V {
                V v_S = args204[0];
                V v_per = args204[1];
                V v_d = args204[2];
                V v_ph = args204[3];
                V v_fillA = args204[4];
                V v_accent = args204[5];
                V v_tt = ((v_env[L"t"_k] / v_per) + v_ph);
                V v_st = V(std::floor((v_tt).number()));
                V v_fr = v_clamp({((v_tt - v_st) / V(0.82))});
                V v_a = (V(90) * V(std::pow((v_fr).number(), (V(2.3)).number())));
                V v_span = (V(std::ceil((((v_W + (v_S * V(2))) / v_S)).number())) * v_S);
                V v_px = (v_wrap({(((v_st + V(2)) + V(std::floor(((v_ph * V(2))).number()))) * v_S), v_span}) - v_S);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(V(v_d > V(0)) ? v_px : (v_W - v_px)), v_fl});
                v_ctx.invoke(L"rotate"_k, {((v_a * v_d) * v_DEG)});
                (v_ctx.at(L"fillStyle"_k) = v_Ac({(v_accent ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), v_fillA}));
                (v_ctx.at(L"strokeStyle"_k) = v_Ac({v_sc[L"fg"_k], (v_fillA * V(2.2))}));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(2), (v_u * V(0.003))}));
                V v_x0 = (V(v_d > V(0)) ? (-v_S) : V(0));
                v_ctx.invoke(L"fillRect"_k, {v_x0, (-v_S), v_S, v_S});
                v_ctx.invoke(L"strokeRect"_k, {v_x0, (-v_S), v_S, v_S});
                v_ctx.invoke(L"strokeRect"_k, {(v_x0 + (v_S * V(0.2))), ((-v_S) * V(0.8)), (v_S * V(0.6)), (v_S * V(0.6))});
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            if(v_Q[L"two"_k]){
                v_roll({(v_u * V(0.26)), (([&](V t)->V{return bool(t) ? t : V(3);})(v_Q[L"per"_k]) * V(0.55)), (-v_dir), ((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(97)) / V(97)), (v_k * V(0.9)), V(true)});
            }
            v_roll({(v_u * ([&](V t)->V{return bool(t) ? t : V(0.58);})(v_Q[L"s"_k])), ([&](V t)->V{return bool(t) ? t : V(3);})(v_Q[L"per"_k]), v_dir, ((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(53)) / V(53)), v_k, V(false)});
            return {};
        })}
    })});
    v_BG({L"kzBounceDiscs"_v, record({
        {L"name"_k, L"弾む円"_v},
        {L"en"_k, L"Bouncing Discs"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args205) mutable -> V {
            V v_rng = args205[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.06)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"draw"_k, formula([=](Arguments args206) mutable -> V {
            V v_env = args206[0];
            V v_Q = args206[1];
            V v_ctx = args206[2];
            V item207 = v_env;
            V v_W = item207[L"W"_k];
            V v_H = item207[L"H"_k];
            V v_sc = item207[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_u = minimum({v_W, v_H});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.05);})(v_Q[L"k"_k]);
            V v_n = ([&](V t)->V{return bool(t) ? t : V(3);})(v_Q[L"n"_k]);
            V v_fl = (v_H * V(0.97));
            V v_t = v_env[L"t"_k];
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env, V(0.8)}));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_r = (v_u * (V(0.1) + (V(0.16) * root[L"r"_k]({v_s, v_i, V(1)}))));
                V v_Tb = ((V(1.7) + (V(1.3) * root[L"r"_k]({v_s, v_i, V(2)}))) + ((v_r / v_u) * V(2)));
                V v_f = v_wrap({((v_t / v_Tb) + root[L"r"_k]({v_s, v_i, V(3)})), V(1)});
                V v_hgt = (v_H * (V(0.35) + (V(0.4) * root[L"r"_k]({v_s, v_i, V(4)}))));
                V v_vx = (((V(0.03) + (V(0.03) * root[L"r"_k]({v_s, v_i, V(5)}))) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k])) * ((v_i % V(2)) ? V(1) : (-V(0.7))));
                V v_x = (v_wrap({((root[L"r"_k]({v_s, v_i, V(6)}) * (v_W + (v_r * V(2)))) + ((v_t * v_vx) * v_W)), (v_W + (v_r * V(2)))}) - v_r);
                V v_h = (((v_hgt * V(4)) * v_f) * (V(1) - v_f));
                V v_near = V(std::exp(((((-minimum({v_f, (V(1) - v_f)})) * v_Tb) * V(14))).number()));
                V v_sq = (V(0.16) * v_near);
                (v_ctx.at(L"fillStyle"_k) = v_Ac({v_sc[L"fg"_k], ((v_k * V(0.7)) * (V(1) - ((v_h / v_hgt) * V(0.8))))}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {v_x, v_fl, (v_r * (V(1.1) - ((V(0.5) * v_h) / v_hgt))), (v_r * V(0.07)), V(0), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"fillStyle"_k) = (V(v_i == V(1)) ? v_Ac({v_sc[L"accent"_k], (v_k * V(1.1))}) : v_Ac({v_sc[L"fg"_k], v_k})));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {v_x, ((v_fl - (v_r * (V(1) - v_sq))) - v_h), (v_r * (V(1) + (v_sq * V(0.7)))), (v_r * (V(1) - v_sq)), V(0), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_BG({L"kzRockHorizon"_v, record({
        {L"name"_k, L"揺れる地平"_v},
        {L"en"_k, L"Rocking Horizon"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args208) mutable -> V {
            V v_rng = args208[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(3.5), V(6.5)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(5), V(8)})}, {L"y"_k, v_rng.invoke(L"pick"_k, {list({V(0.64), V(0.7), V(0.74)})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.06)})}, {L"ball"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"draw"_k, formula([=](Arguments args209) mutable -> V {
            V v_env = args209[0];
            V v_Q = args209[1];
            V v_ctx = args209[2];
            V item210 = v_env;
            V v_W = item210[L"W"_k];
            V v_H = item210[L"H"_k];
            V v_sc = item210[L"sc"_k];
            V v_u = minimum({v_W, v_H});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.05);})(v_Q[L"k"_k]);
            V v_w = (v_TAU / ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"per"_k]));
            V v_ph = (((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(100)) / V(100)) * v_TAU);
            V v_t = v_env[L"t"_k];
            V v_a = ((([&](V t)->V{return bool(t) ? t : V(5);})(v_Q[L"amp"_k]) * V(std::sin((((v_t * v_w) + v_ph)).number()))) * v_DEG);
            V v_D = V(std::hypot((v_W).number(), (v_H).number()));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env, V(0.8)}));
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H * ([&](V t)->V{return bool(t) ? t : V(0.66);})(v_Q[L"y"_k]))});
            v_ctx.invoke(L"rotate"_k, {v_a});
            (v_ctx.at(L"fillStyle"_k) = v_Ac({v_sc[L"fg"_k], v_k}));
            v_ctx.invoke(L"fillRect"_k, {(-v_D), V(0), (v_D * V(2)), v_D});
            (v_ctx.at(L"fillStyle"_k) = v_Ac({v_sc[L"fg"_k], (v_k * V(2.2))}));
            v_ctx.invoke(L"fillRect"_k, {(-v_D), V(0), (v_D * V(2)), maximum({V(2), (v_u * V(0.003))})});
            (v_ctx.at(L"fillStyle"_k) = v_Ac({v_sc[L"fg"_k], (v_k * V(1.2))}));
            v_ctx.invoke(L"fillRect"_k, {(-v_D), (v_u * V(0.03)), (v_D * V(2)), maximum({V(1.5), (v_u * V(0.0015))})});
            if(V(v_Q[L"ball"_k] != V(false))){
                V v_r = (v_u * V(0.055));
                V v_sx = (((-v_W) * V(0.36)) * V(std::cos((((v_t * v_w) + v_ph)).number())));
                (v_ctx.at(L"fillStyle"_k) = v_Ac({v_sc[L"accent"_k], (v_k * V(1.5))}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_sx, (-v_r), v_r, V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"strokeStyle"_k) = v_Ac({v_sc[L"bg"_k], V(0.5)}));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(2), (v_u * V(0.003))}));
                v_ctx.invoke(L"beginPath"_k);
                V v_ra = (v_sx / v_r);
                v_ctx.invoke(L"moveTo"_k, {v_sx, (-v_r)});
                v_ctx.invoke(L"lineTo"_k, {(v_sx + (V(std::cos((v_ra).number())) * v_r)), ((-v_r) + (V(std::sin((v_ra).number())) * v_r))});
                v_ctx.invoke(L"stroke"_k);
            }
            (v_ctx.at(L"fillStyle"_k) = v_Ac({v_sc[L"fg"_k], (v_k * V(1.6))}));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {V(0), V(0)});
            v_ctx.invoke(L"lineTo"_k, {((-v_u) * V(0.05)), (v_u * V(0.085))});
            v_ctx.invoke(L"lineTo"_k, {(v_u * V(0.05)), (v_u * V(0.085))});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    V v_gearPath = formula([=](Arguments args211) mutable -> V {
        V v_ctx = args211[0];
        V v_cx = args211[1];
        V v_cy = args211[2];
        V v_R = args211[3];
        V v_n = args211[4];
        V v_rot = args211[5];
        V v_m = (((v_R * V(3.141592653589793)) / v_n) * V(0.55));
        V v_st = (v_TAU / v_n);
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_a = (v_rot + (v_i * v_st));
            list({list({(v_a - (v_st * V(0.18))), (v_R + v_m)}), list({(v_a + (v_st * V(0.18))), (v_R + v_m)}), list({(v_a + (v_st * V(0.32))), (v_R - v_m)}), list({(v_a + (v_st * V(0.68))), (v_R - v_m)})}).invoke(L"forEach"_k, {formula([&](Arguments args212) mutable -> V {
                V item213 = args212[0];
                V v_q = item213[0u];
                V v_r = item213[1u];
                V v_j = args212[1];
                V v_x = (v_cx + (V(std::cos((v_q).number())) * v_r));
                V v_y = (v_cy + (V(std::sin((v_q).number())) * v_r));
                if(([&](V t)->V{return bool(t) ? t : v_j;})(v_i)){
                    v_ctx.invoke(L"lineTo"_k, {v_x, v_y});
                }else{
                    v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
                }
                return {};
            })});
        }
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    v_BG({L"kzBigGears"_v, record({
        {L"name"_k, L"噛み合う歯車"_v},
        {L"en"_k, L"Meshing Gears"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args214) mutable -> V {
            V v_rng = args214[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"spd"_k, ([&]()->V{V before72953=v_rng.invoke(L"range"_k, {V(3), V(6)});return before72953 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.05)})}, {L"nA"_k, v_rng.invoke(L"pick"_k, {list({V(16), V(18), V(22)})})}, {L"ang"_k, v_rng.invoke(L"range"_k, {(-V(50)), (-V(20))})}});
        })},
        {L"draw"_k, formula([=](Arguments args215) mutable -> V {
            V v_env = args215[0];
            V v_Q = args215[1];
            V v_ctx = args215[2];
            V item216 = v_env;
            V v_W = item216[L"W"_k];
            V v_H = item216[L"H"_k];
            V v_sc = item216[L"sc"_k];
            V v_u = minimum({v_W, v_H});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_Q[L"k"_k]);
            V v_nA = ([&](V t)->V{return bool(t) ? t : V(18);})(v_Q[L"nA"_k]);
            V v_nB = round((v_nA * V(0.6)));
            V v_nC = round((v_nA * V(0.42)));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env, V(0.8)}));
            if(v_Q[L"flip"_k]){
                v_ctx.invoke(L"translate"_k, {v_W, V(0)});
                v_ctx.invoke(L"scale"_k, {(-V(1)), V(1)});
            }
            V v_RA = (v_u * V(0.5));
            V v_RB = ((v_RA * v_nB) / v_nA);
            V v_RC = ((v_RA * v_nC) / v_nA);
            V v_ax = (v_W * V(0.1));
            V v_ay = (v_H * V(0.9));
            V v_thA = ((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(4);})(v_Q[L"spd"_k])) * v_DEG);
            V v_gear = formula([=](Arguments args217) mutable -> V {
                V v_x = args217[0];
                V v_y = args217[1];
                V v_R = args217[2];
                V v_n = args217[3];
                V v_th = args217[4];
                V v_fa = args217[5];
                (v_ctx.at(L"fillStyle"_k) = v_Ac({v_sc[L"fg"_k], v_fa}));
                (v_ctx.at(L"strokeStyle"_k) = v_Ac({v_sc[L"fg"_k], (v_fa * V(2.2))}));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(2), (v_u * V(0.003))}));
                v_ctx.invoke(L"beginPath"_k);
                v_gearPath({v_ctx, v_x, v_y, v_R, v_n, v_th});
                v_ctx.invoke(L"moveTo"_k, {(v_x + (v_R * V(0.3))), v_y});
                v_ctx.invoke(L"arc"_k, {v_x, v_y, (v_R * V(0.3)), V(0), v_TAU, V(true)});
                v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
                v_ctx.invoke(L"stroke"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_x, v_y, (v_R * V(0.72)), V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                    verifyBudget();
                    V v_a = (v_th + ((v_i * v_TAU) / V(4)));
                    v_ctx.invoke(L"moveTo"_k, {(v_x + ((V(std::cos((v_a).number())) * v_R) * V(0.3))), (v_y + ((V(std::sin((v_a).number())) * v_R) * V(0.3)))});
                    v_ctx.invoke(L"lineTo"_k, {(v_x + ((V(std::cos((v_a).number())) * v_R) * V(0.72))), (v_y + ((V(std::sin((v_a).number())) * v_R) * V(0.72)))});
                }
                v_ctx.invoke(L"stroke"_k);
                return {};
            });
            V v_mesh = formula([=](Arguments args218) mutable -> V {
                V v_x = args218[0];
                V v_y = args218[1];
                V v_R = args218[2];
                V v_n = args218[3];
                V v_th = args218[4];
                V v_R2 = args218[5];
                V v_n2 = args218[6];
                V v_phi = args218[7];
                return list({(v_x + (V(std::cos((v_phi).number())) * (v_R + v_R2))), (v_y + (V(std::sin((v_phi).number())) * (v_R + v_R2))), (((v_phi + V(3.141592653589793)) + (V(3.141592653589793) / v_n2)) - (((v_th - v_phi) * v_n) / v_n2))});
            });
            v_gear({v_ax, v_ay, v_RA, v_nA, v_thA, v_k});
            V v_phi = (([&](V t)->V{return bool(t) ? t : (-V(35));})(v_Q[L"ang"_k]) * v_DEG);
            V item219 = v_mesh({v_ax, v_ay, v_RA, v_nA, v_thA, v_RB, v_nB, v_phi});
            V v_bx = item219[0u];
            V v_by = item219[1u];
            V v_thB = item219[2u];
            v_gear({v_bx, v_by, v_RB, v_nB, v_thB, (v_k * V(1.15))});
            V item220 = v_mesh({v_bx, v_by, v_RB, v_nB, v_thB, v_RC, v_nC, (v_phi - V(1.15))});
            V v_cx2 = item220[0u];
            V v_cy2 = item220[1u];
            V v_thC = item220[2u];
            v_gear({v_cx2, v_cy2, v_RC, v_nC, v_thC, (v_k * V(0.9))});
            return {};
        })}
    })});
    v_BG({L"kzSqueezeLines"_v, record({
        {L"name"_k, L"疎密の波"_v},
        {L"en"_k, L"Compression Wave"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args221) mutable -> V {
            V v_rng = args221[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(30), V(40)})}, {L"per"_k, ([&]()->V{V before74894=v_rng.invoke(L"range"_k, {V(4.5), V(7)});return before74894 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"lam"_k, v_rng.invoke(L"range"_k, {V(0.55), V(0.85)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.14)})}});
        })},
        {L"draw"_k, formula([=](Arguments args222) mutable -> V {
            V v_env = args222[0];
            V v_Q = args222[1];
            V v_ctx = args222[2];
            V item223 = v_env;
            V v_W = item223[L"W"_k];
            V v_H = item223[L"H"_k];
            V v_sc = item223[L"sc"_k];
            V v_u = minimum({v_W, v_H});
            V v_vert = V(v_Q[L"vert"_k] != V(false));
            V v_L = (v_vert ? v_W : v_H);
            V v_n = ([&](V t)->V{return bool(t) ? t : V(36);})(v_Q[L"n"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_Q[L"k"_k]);
            V v_lam = (v_L * ([&](V t)->V{return bool(t) ? t : V(0.7);})(v_Q[L"lam"_k]));
            V v_amp = ((v_lam / v_TAU) * V(0.78));
            V v_lw = maximum({V(2), (v_u * V(0.0035))});
            V v_t = (v_env[L"t"_k] / ([&](V t)->V{return bool(t) ? t : V(5);})(v_Q[L"per"_k]));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            for(V v_i = (-V(4)); V(v_i < (v_n + V(4))); (v_i++)){
                verifyBudget();
                V v_x0 = (((v_i + V(0.5)) / v_n) * v_L);
                V v_x = (v_x0 + (v_amp * V(std::sin(((v_TAU * ((v_x0 / v_lam) - v_t))).number()))));
                V v_dens = (V(1) - (V(0.78) * V(std::cos(((v_TAU * ((v_x0 / v_lam) - v_t))).number()))));
                (v_ctx.at(L"fillStyle"_k) = (V((v_i % V(9)) == V(4)) ? v_Ac({v_sc[L"accent"_k], (v_k * V(1.3))}) : v_Ac({v_sc[L"fg"_k], (v_k * (V(0.55) + (V(0.25) * v_dens)))})));
                if(v_vert){
                    v_ctx.invoke(L"fillRect"_k, {(v_x - (v_lw / V(2))), V(0), v_lw, v_H});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {V(0), (v_x - (v_lw / V(2))), v_W, v_lw});
                }
            }
            return {};
        })}
    })});
}
}
