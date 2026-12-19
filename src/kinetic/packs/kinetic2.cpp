// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_kinetic2
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_kinetic2(V root){
    V v_bounceE=deferred();
    V v_wordsFor=deferred();
    V v_wgeo=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"kinetic"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_key = args1[1];
        V v_def = args1[2];
        return root[L"register"_k]({v_g, v_key, assign({v_def, record({{L"set"_k, L"kinetic"_v}})}), v_P});
    });
    V v_strip = formula([=](Arguments args2) mutable -> V {
        V v_t = args2[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_hasLatin = formula([=](Arguments args3) mutable -> V {
        V v_t = args3[0];
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t))});
    });
    V v_isBlank = formula([=](Arguments args4) mutable -> V {
        V v_ch = args4[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_bellK = formula([=](Arguments args5) mutable -> V {
        V v_k = args5[0];
        return V(std::sin(((V(3.141592653589793) * v_clamp({v_k}))).number()));
    });
    V v_rotV = formula([=](Arguments args6) mutable -> V {
        V v_x = args6[0];
        V v_y = args6[1];
        V v_a = args6[2];
        V v_c = V(std::cos(((v_a * v_DEG)).number()));
        V v_s = V(std::sin(((v_a * v_DEG)).number()));
        return list({((v_x * v_c) - (v_y * v_s)), ((v_x * v_s) + (v_y * v_c))});
    });
    V v_kick = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        V v_k = fallback(args7[1], V(9));
        V v_f = fallback(args7[2], V(26));
        return (V(v_t <= V(0)) ? V(0) : (V(std::exp((((-v_k) * v_t)).number())) * V(std::sin(((v_f * v_t)).number()))));
    });
    bindFormula(v_bounceE, [=](Arguments args8) mutable -> V {
        V v_x = args8[0];
        V v_n1 = V(7.5625);
        V v_d1 = V(2.75);
        if(V(v_x < (V(1) / v_d1))){
            return ((v_n1 * v_x) * v_x);
        }
        if(V(v_x < (V(2) / v_d1))){
            return ([&]()->V{V before1029=([&]()->V{V before1029=(v_n1 * (v_x -= (V(1.5) / v_d1)));return before1029 * v_x;}());return before1029 + V(0.75);}());
        }
        if(V(v_x < (V(2.5) / v_d1))){
            return ([&]()->V{V before1090=([&]()->V{V before1090=(v_n1 * (v_x -= (V(2.25) / v_d1)));return before1090 * v_x;}());return before1090 + V(0.9375);}());
        }
        return ([&]()->V{V before1136=([&]()->V{V before1136=(v_n1 * (v_x -= (V(2.625) / v_d1)));return before1136 * v_x;}());return before1136 + V(0.984375);}());
    });
    V v_stg = formula([=](Arguments args9) mutable -> V {
        V v_p = args9[0];
        V v_k = args9[1];
        V v_n = args9[2];
        V v_spread = args9[3];
        return v_clamp({((v_p - ((V(v_n > V(1)) ? (v_k / (v_n - V(1))) : V(0)) * v_spread)) / (V(1) - v_spread))});
    });
    V v_glyphs = formula([=](Arguments args10) mutable -> V {
        V v_it = args10[0];
        V v_fn = args10[1];
        ([&](V t)->V{return bool(t) ? t : (v_it.at(L"charFns"_k) = list({}));})(v_it[L"charFns"_k]).invoke(L"push"_k, {v_fn});
        return {};
    });
    V v_mot = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        return ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]);
    });
    V v_beatSince = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        V v_per = args12[1];
        return (([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.15)) : t;})(v_env[L"beat"_k]) ? v_env[L"beat"_k][L"since"_k] : (((([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]) % v_per) + v_per) % v_per));
    });
    V v_beatIdx = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        V v_per = args13[1];
        return (([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.15)) : t;})(v_env[L"beat"_k]) ? v_env[L"beat"_k][L"index"_k] : V(std::floor(((([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]) / v_per)).number())));
    });
    V v_geoCache = cache();
    bindFormula(v_wordsFor, [=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        V v_text = args14[1];
        V v_lat = v_hasLatin({v_text});
        V v_ws = (([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"words"_k] : t;})(v_env[L"cut"_k]) ? v_env[L"cut"_k][L"words"_k] : list({})).invoke(L"map"_k, {v_strip}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
        V v_flatS = v_strip({v_text});
        V v_all = v_ws.invoke(L"join"_k, {L""_v});
        V v_off = (v_ws[L"length"_k] ? v_all.invoke(L"indexOf"_k, {v_flatS}) : (-V(1)));
        if(V(v_off < V(0))){
            (v_ws = (v_lat ? string(v_text).invoke(L"split"_k, {regex(L"\\s+", L"")}) : (root[L"chunkText"_k] ? root[L"chunkText"_k]({string(v_text).invoke(L"replace"_k, {regex(L"\\n", L"g"), L""_v})}) : list({v_text}))).invoke(L"map"_k, {v_strip}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}));
            (v_off = V(0));
        }
        return record({{L"ws"_k, v_ws}, {L"off"_k, v_off}});
    });
    bindFormula(v_wgeo, [=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        V v_it = args15[1];
        V v_text = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k]));
        V v_key = list({v_text, v_it[L"font"_k], ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]), ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"lead"_k]), (v_it[L"vertical"_k] ? V(1) : V(0)), ([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"align"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]), (root[L"TYPESET"_k] ? V(1) : V(0)), ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"words"_k] : t;})(v_env[L"cut"_k])).invoke(L"join"_k, {L"\u0001"_v})}).invoke(L"join"_k, {L"\u0002"_v});
        V v_G = v_geoCache.invoke(L"get"_k, {v_key});
        if(v_G){
            return v_G;
        }
        V v_L1 = root[L"layoutText"_k]({assign({record(), v_it, record({{L"size"_k, V(1)}, {L"_lay"_k, V(nullptr)}, {L"_m"_k, V(nullptr)}})})});
        V item16 = v_wordsFor({v_env, v_text});
        V v_ws = item16[L"ws"_k];
        V v_off = item16[L"off"_k];
        V v_bnd = list({});
        V v_acc = V(0);
        v_ws.invoke(L"forEach"_k, {formula([&](Arguments args17) mutable -> V {
            V v_w = args17[0];
            (v_acc += flatten({v_w})[L"length"_k]);
            v_bnd.invoke(L"push"_k, {v_acc});
            return {};
        })});
        V v_map = array(v_L1[L"length"_k]).invoke(L"fill"_k, {(-V(1))});
        V v_inW = array(v_L1[L"length"_k]).invoke(L"fill"_k, {V(0)});
        V v_k = V(0);
        V v_jmin = V(1000000000);
        V v_jmax = (-V(1));
        V sourceentry18 = v_L1;
        for(V entry18 : sourceentry18.each()){
            verifyBudget();
            V v_g = entry18;
            if(v_isBlank({v_g[L"ch"_k]})){
                continue;
            }
            V v_pos = (v_off + v_k);
            V v_j = v_bnd.invoke(L"findIndex"_k, {formula([&](Arguments args19) mutable -> V {
                V v_b = args19[0];
                return V(v_pos < v_b);
            })});
            if(V(v_j < V(0))){
                (v_j = maximum({V(0), (v_bnd[L"length"_k] - V(1))}));
            }
            (v_map.at(v_g[L"i"_k]) = v_j);
            (v_jmin = minimum({v_jmin, v_j}));
            (v_jmax = maximum({v_jmax, v_j}));
            (v_k++);
        }
        if(V(v_jmax < V(0))){
            (v_jmin = V(0));
            (v_jmax = V(0));
        }
        V v_nW = ((v_jmax - v_jmin) + V(1));
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_wb = list({});
        for(V v_j = V(0); V(v_j < v_nW); (v_j++)){
            verifyBudget();
            v_wb.invoke(L"push"_k, {record({{L"x0"_k, V(1000000000)}, {L"x1"_k, (-V(1000000000))}, {L"y0"_k, V(1000000000)}, {L"y1"_k, (-V(1000000000))}, {L"n"_k, V(0)}})});
        }
        V sourceentry20 = v_L1;
        for(V entry20 : sourceentry20.each()){
            verifyBudget();
            V v_g = entry20;
            if(V(v_map[v_g[L"i"_k]] < V(0))){
                continue;
            }
            V v_j = (v_map[v_g[L"i"_k]] - v_jmin);
            (v_map.at(v_g[L"i"_k]) = v_j);
            V v_b = v_wb[v_j];
            V v_x = ((v_g[L"x"_k] + v_g[L"vx"_k]) * v_sx);
            V v_y = ((v_g[L"y"_k] + v_g[L"vy"_k]) * v_sy);
            if(V(!v_b[L"n"_k])){
                (v_b.at(L"li"_k) = v_g[L"li"_k]);
            }
            (v_inW.at(v_g[L"i"_k]) = (v_b.at(L"n"_k)++));
            (v_b.at(L"x0"_k) = minimum({v_b[L"x0"_k], (v_x - ((v_g[L"w"_k] * v_sx) / V(2)))}));
            (v_b.at(L"x1"_k) = maximum({v_b[L"x1"_k], (v_x + ((v_g[L"w"_k] * v_sx) / V(2)))}));
            (v_b.at(L"y0"_k) = minimum({v_b[L"y0"_k], (v_y - ((v_g[L"h"_k] * v_sy) / V(2)))}));
            (v_b.at(L"y1"_k) = maximum({v_b[L"y1"_k], (v_y + ((v_g[L"h"_k] * v_sy) / V(2)))}));
        }
        v_wb.invoke(L"forEach"_k, {formula([&](Arguments args21) mutable -> V {
            V v_b = args21[0];
            if(V(!v_b[L"n"_k])){
                (v_b.at(L"x0"_k) = (v_b.at(L"x1"_k) = (v_b.at(L"y0"_k) = (v_b.at(L"y1"_k) = V(0)))));
            }
            (v_b.at(L"cx"_k) = ((v_b[L"x0"_k] + v_b[L"x1"_k]) / V(2)));
            (v_b.at(L"cy"_k) = ((v_b[L"y0"_k] + v_b[L"y1"_k]) / V(2)));
            return {};
        })});
        V v_X0 = V(1000000000);
        V v_X1 = (-V(1000000000));
        V v_Y0 = V(1000000000);
        V v_Y1 = (-V(1000000000));
        v_wb.invoke(L"forEach"_k, {formula([&](Arguments args22) mutable -> V {
            V v_b = args22[0];
            if(V(!v_b[L"n"_k])){
                return V{};
            }
            (v_X0 = minimum({v_X0, v_b[L"x0"_k]}));
            (v_X1 = maximum({v_X1, v_b[L"x1"_k]}));
            (v_Y0 = minimum({v_Y0, v_b[L"y0"_k]}));
            (v_Y1 = maximum({v_Y1, v_b[L"y1"_k]}));
            return {};
        })});
        if(V(v_X0 > v_X1)){
            (v_X0 = (v_X1 = (v_Y0 = (v_Y1 = V(0)))));
        }
        (v_G = record({{L"L1"_k, v_L1}, {L"map"_k, v_map}, {L"inW"_k, v_inW}, {L"nW"_k, v_nW}, {L"wb"_k, v_wb}, {L"box"_k, record({{L"x0"_k, v_X0}, {L"x1"_k, v_X1}, {L"y0"_k, v_Y0}, {L"y1"_k, v_Y1}, {L"cx"_k, ((v_X0 + v_X1) / V(2))}, {L"cy"_k, ((v_Y0 + v_Y1) / V(2))}})}, {L"vert"_k, V(!V(!v_it[L"vertical"_k]))}}));
        if(V(v_geoCache[L"size"_k] > V(300))){
            v_geoCache.invoke(L"clear"_k);
        }
        v_geoCache.invoke(L"set"_k, {v_key, v_G});
        return v_G;
    });
    V v_lineWords = formula([=](Arguments args23) mutable -> V {
        V v_G = args23[0];
        if(v_G[L"_lw"_k]){
            return v_G[L"_lw"_k];
        }
        V v_m = cache();
        for(V v_j = V(0); V(v_j < v_G[L"nW"_k]); (v_j++)){
            verifyBudget();
            V v_li = (v_G[L"wb"_k][v_j][L"li"_k] | V(0));
            if(V(!v_m.invoke(L"has"_k, {v_li}))){
                v_m.invoke(L"set"_k, {v_li, list({})});
            }
            v_m.invoke(L"get"_k, {v_li}).invoke(L"push"_k, {v_j});
        }
        return (v_G.at(L"_lw"_k) = flatten({v_m.invoke(L"entries"_k)}));
    });
    V v_kOf = formula([=](Arguments args24) mutable -> V {
        V v_G = args24[0];
        V v_g = args24[1];
        V v_it = args24[2];
        V v_r = v_G[L"L1"_k][v_g[L"i"_k]];
        return (([&](V t)->V{return bool(t) ? V(v_r[L"w"_k] > V(0.000001)) : t;})(v_r) ? (v_g[L"w"_k] / v_r[L"w"_k]) : v_it[L"size"_k]);
    });
    V v_gpos = formula([=](Arguments args25) mutable -> V {
        V v_g = args25[0];
        V v_it = args25[1];
        return list({((v_g[L"x"_k] + v_g[L"vx"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])), ((v_g[L"y"_k] + v_g[L"vy"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))});
    });
    V v_WIN = formula([=](Arguments args26) mutable -> V {
        V v_dur = args26[0];
        return v_clamp({(v_dur * V(0.45)), V(0.32), V(1)});
    });
    v_reg({L"enter"_v, L"knWordSlam"_v, record({
        {L"name"_k, L"語ごとスラム"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"pop"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args27) mutable -> V {
            V v_env = args27[0];
            V v_it = args27[1];
            V v_p = args27[2];
            V v_ctx = args27[3];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.62) : V(0));
            V v_secs = (v_ctx[L"inDur"_k] * (V(1) - v_sp));
            V v_land = formula([=](Arguments args28) mutable -> V {
                V v_j = args28[0];
                return v_stg({v_p, v_j, v_n, v_sp});
            });
            v_glyphs({v_it, formula([=](Arguments args29) mutable -> V {
                V v_i = args29[0];
                V v_g = args29[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_land({v_j});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_k = v_kOf({v_G, v_g, v_it});
                V v_b = v_G[L"wb"_k][v_j];
                V item30 = v_gpos({v_g, v_it});
                V v_gx = item30[0u];
                V v_gy = item30[1u];
                V v_e = v_E[L"outExpo"_k]({v_clamp({(v_q * V(1.35))})});
                V v_s = (V(1) + (V(2.1) * (V(1) - v_e)));
                V v_dy = V(0);
                for(V v_j2 = (v_n - V(1)); V(v_j2 > v_j); (v_j2--)){
                    verifyBudget();
                    V v_q2 = v_land({v_j2});
                    if(V(v_q2 >= V(0.74))){
                        (v_dy = ((v_it[L"size"_k] * V(0.09)) * v_kick({((v_q2 - V(0.74)) * v_secs), V(11), V(30)})));
                        break;
                    }
                }
                (v_dy *= v_clamp({((V(1) - v_p) * V(10))}));
                return record({{L"s"_k, v_s}, {L"dx"_k, ((v_gx - (v_b[L"cx"_k] * v_k)) * (v_s - V(1)))}, {L"dy"_k, (((v_gy - (v_b[L"cy"_k] * v_k)) * (v_s - V(1))) + v_dy)}, {L"a"_k, v_clamp({(v_q * V(7))})}, {L"rot"_k, ((V(1) - v_e) * ((v_j % V(2)) ? V(7) : (-V(7))))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"knTypeToSlam"_v, record({
        {L"name"_k, L"打鍵→拡大"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"type"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args31) mutable -> V {
            V v_env = args31[0];
            V v_it = args31[1];
            V v_p = args31[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.55) : V(0));
            v_glyphs({v_it, formula([=](Arguments args32) mutable -> V {
                V v_i = args32[0];
                V v_g = args32[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_cnt = v_b[L"n"_k];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item33 = v_gpos({v_g, v_it});
                V v_gx = item33[0u];
                V v_gy = item33[1u];
                V v_tq = V(0.55);
                if(([&](V t)->V{return bool(t) ? V(v_G[L"inW"_k][v_i] >= (V(std::floor(((((v_q / v_tq) * v_cnt) + V(0.000001))).number())) + V(1))) : t;})(V(v_q < v_tq))){
                    return v_HIDE;
                }
                V v_e = (V(v_q < v_tq) ? V(0) : v_E[L"outBack"_k]({v_clamp({((v_q - v_tq) / (V(1) - v_tq))}), V(2.2)}));
                V v_s = v_lerp({V(0.42), V(1), v_e});
                V v_ax = (v_G[L"vert"_k] ? (v_b[L"cx"_k] * v_k) : (v_b[L"x0"_k] * v_k));
                V v_ay = (v_G[L"vert"_k] ? (v_b[L"y0"_k] * v_k) : (v_b[L"cy"_k] * v_k));
                return record({{L"s"_k, v_s}, {L"dx"_k, ((v_gx - v_ax) * (v_s - V(1)))}, {L"dy"_k, ((v_gy - v_ay) * (v_s - V(1)))}, {L"a"_k, (V(v_q < v_tq) ? V(0.85) : V(1))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"knReplaceIn"_v, record({
        {L"name"_k, L"入れ替わり登場"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"scramble"_v},
        {L"minDur"_k, V(0.7)},
        {L"inDur"_k, formula([=](Arguments args34) mutable -> V {
            V v_dur = args34[0];
            return v_clamp({(v_dur * V(0.5)), V(0.45), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args35) mutable -> V {
            V v_env = args35[0];
            V v_it = args35[1];
            V v_p = args35[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_T = (V(v_n > V(1)) ? V(0.7) : V(0.2));
            V v_B = v_G[L"box"_k];
            V v_bw = maximum({V(0.001), (v_G[L"vert"_k] ? (v_B[L"y1"_k] - v_B[L"y0"_k]) : (v_B[L"x1"_k] - v_B[L"x0"_k]))});
            V v_fly = v_E[L"outExpo"_k]({v_clamp({((v_p - v_T) / (V(1) - v_T))})});
            v_glyphs({v_it, formula([=](Arguments args36) mutable -> V {
                V v_i = args36[0];
                V v_g = args36[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item37 = v_gpos({v_g, v_it});
                V v_gx = item37[0u];
                V v_gy = item37[1u];
                V v_ww = maximum({V(0.001), (v_G[L"vert"_k] ? (v_b[L"y1"_k] - v_b[L"y0"_k]) : (v_b[L"x1"_k] - v_b[L"x0"_k]))});
                V v_big = minimum({V(2.4), maximum({V(1), ((v_bw / v_ww) * V(0.8))})});
                V v_w0 = ((v_j / v_n) * v_T);
                V v_w1 = (((v_j + V(1)) / v_n) * v_T);
                V v_s;
                V v_cx;
                V v_cy;
                V v_a = V(1);
                if(V(v_p < v_T)){
                    if(([&](V t)->V{return bool(t) ? t : V(v_p >= v_w1);})(V(v_p < v_w0))){
                        return v_HIDE;
                    }
                    V v_q = ((v_p - v_w0) / (v_w1 - v_w0));
                    (v_s = (v_big * (V(1) + (V(0.35) * V(std::exp((((-v_q) * V(9))).number()))))));
                    (v_cx = (v_B[L"cx"_k] * v_k));
                    (v_cy = (v_B[L"cy"_k] * v_k));
                    (v_a = v_clamp({(v_q * V(8))}));
                }else{
                    V v_last = V(v_j == (v_n - V(1)));
                    V v_s0 = (v_last ? v_big : V(0.3));
                    (v_s = v_lerp({v_s0, V(1), v_fly}));
                    (v_cx = (v_lerp({v_B[L"cx"_k], v_b[L"cx"_k], v_fly}) * v_k));
                    (v_cy = (v_lerp({v_B[L"cy"_k], v_b[L"cy"_k], v_fly}) * v_k));
                    (v_a = (v_last ? V(1) : v_clamp({(v_fly * V(3))})));
                }
                return record({{L"s"_k, v_s}, {L"dx"_k, ((v_cx + ((v_gx - (v_b[L"cx"_k] * v_k)) * v_s)) - v_gx)}, {L"dy"_k, ((v_cy + ((v_gy - (v_b[L"cy"_k] * v_k)) * v_s)) - v_gy)}, {L"a"_k, v_a}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"knHingeDrop"_v, record({
        {L"name"_k, L"蝶番おろし"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args38) mutable -> V {
            V v_env = args38[0];
            V v_it = args38[1];
            V v_p = args38[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.5) : V(0));
            V v_dir = ((root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), (v_it[L"mi"_k] | V(0)), V(61)}) & V(1)) ? V(1) : (-V(1)));
            v_glyphs({v_it, formula([=](Arguments args39) mutable -> V {
                V v_i = args39[0];
                V v_g = args39[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item40 = v_gpos({v_g, v_it});
                V v_gx = item40[0u];
                V v_gy = item40[1u];
                V v_th = (((-V(88)) * v_dir) * (V(1) - v_bounceE({v_q})));
                V v_px = ((V(v_dir > V(0)) ? v_b[L"x0"_k] : v_b[L"x1"_k]) * v_k);
                V v_py = (v_b[L"y1"_k] * v_k);
                V item41 = v_rotV({(v_gx - v_px), (v_gy - v_py), v_th});
                V v_rx = item41[0u];
                V v_ry = item41[1u];
                return record({{L"dx"_k, ((v_px + v_rx) - v_gx)}, {L"dy"_k, ((v_py + v_ry) - v_gy)}, {L"rot"_k, v_th}, {L"a"_k, v_clamp({(v_q * V(6))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"knLoopIn"_v, record({
        {L"name"_k, L"ループ入り"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"spin"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args42) mutable -> V {
            V v_dur = args42[0];
            return v_clamp({(v_dur * V(0.5)), V(0.4), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args43) mutable -> V {
            V v_env = args43[0];
            V v_it = args43[1];
            V v_p = args43[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_dir = ((root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), (v_it[L"mi"_k] | V(0)), V(63)}) & V(1)) ? V(1) : (-V(1)));
            V v_D = (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.55));
            V v_R = ((v_D / v_TAU) * V(1.5));
            v_glyphs({v_it, formula([=](Arguments args44) mutable -> V {
                V v_i = args44[0];
                V v_g = args44[1];
                V v_n = args44[2];
                V v_q = v_stg({v_p, (V(v_dir > V(0)) ? v_i : ((v_n - V(1)) - v_i)), v_n, V(0.5)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_v = (V(1) - v_E[L"outCubic"_k]({v_q}));
                V v_ph = (v_TAU * v_v);
                V v_a0 = ((v_v * v_D) - (v_R * V(std::sin((v_ph).number()))));
                V v_b0 = ((-v_R) * (V(1) - V(std::cos((v_ph).number()))));
                V v_ta = (v_D - ((v_TAU * v_R) * V(std::cos((v_ph).number()))));
                V v_tb = (((-v_TAU) * v_R) * V(std::sin((v_ph).number())));
                V v_ang = ((V(std::atan2((v_tb).number(), ((v_ta * v_dir)).number())) / v_DEG) * minimum({V(1), (v_v * V(4))}));
                return (v_vert ? record({{L"dx"_k, v_b0}, {L"dy"_k, ((-v_a0) * v_dir)}, {L"rot"_k, v_ang}, {L"a"_k, v_clamp({(v_q * V(6))})}}) : record({{L"dx"_k, (v_a0 * v_dir)}, {L"dy"_k, v_b0}, {L"rot"_k, v_ang}, {L"a"_k, v_clamp({(v_q * V(6))})}}));
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"knPushIn"_v, record({
        {L"name"_k, L"押し込み"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"type"_v},
        {L"minDur"_k, V(0.45)},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args45) mutable -> V {
            V v_env = args45[0];
            V v_it = args45[1];
            V v_p = args45[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_vert = v_G[L"vert"_k];
            V v_f = (v_p * v_n);
            V v_k0 = minimum({(v_n - V(1)), V(std::floor((v_f).number()))});
            V v_e = v_E[L"outBack"_k]({v_clamp({((v_f - v_k0) / V(0.75))}), V(1.5)});
            V v_S = cache();
            V sourceentry46 = v_lineWords({v_G});
            for(V entry46 : sourceentry46.each()){
                verifyBudget();
                V item47 = entry46;
                V v_li = item47[0u];
                V v_js = item47[1u];
                V v_end = (v_vert ? v_G[L"wb"_k][v_js[(v_js[L"length"_k] - V(1))]][L"y1"_k] : v_G[L"wb"_k][v_js[(v_js[L"length"_k] - V(1))]][L"x1"_k]);
                V v_far = formula([=](Arguments args48) mutable -> V {
                    V v_j = args48[0];
                    return (v_end - (v_vert ? v_G[L"wb"_k][v_j][L"y1"_k] : v_G[L"wb"_k][v_j][L"x1"_k]));
                });
                V v_vis = v_js.invoke(L"filter"_k, {formula([&](Arguments args49) mutable -> V {
                    V v_j = args49[0];
                    return V(v_j <= v_k0);
                })});
                if(V(!v_vis[L"length"_k])){
                    continue;
                }
                V v_last = v_vis[(v_vis[L"length"_k] - V(1))];
                V v_prev = (V(v_vis[L"length"_k] > V(1)) ? v_vis[(v_vis[L"length"_k] - V(2))] : (-V(1)));
                V v_v = v_far({v_last});
                if(V(v_last == v_k0)){
                    (v_v += (V(v_prev >= V(0)) ? ((v_far({v_prev}) - v_far({v_last})) * (V(1) - v_e)) : (((v_end - (v_vert ? v_G[L"wb"_k][v_last][L"y0"_k] : v_G[L"wb"_k][v_last][L"x0"_k])) * V(0.6)) * (V(1) - v_e))));
                }
                v_S.invoke(L"set"_k, {v_li, v_v});
            }
            v_glyphs({v_it, formula([=](Arguments args50) mutable -> V {
                V v_i = args50[0];
                V v_g = args50[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                if(V(v_j > v_k0)){
                    return v_HIDE;
                }
                V v_k = v_kOf({v_G, v_g, v_it});
                V v_a = (V(v_j == v_k0) ? v_clamp({(v_e * V(3))}) : V(1));
                V v_v = ([&](V t)->V{return bool(t) ? t : V(0);})(v_S.invoke(L"get"_k, {(v_G[L"wb"_k][v_j][L"li"_k] | V(0))}));
                return (v_vert ? record({{L"dy"_k, (v_v * v_k)}, {L"a"_k, v_a}}) : record({{L"dx"_k, (v_v * v_k)}, {L"a"_k, v_a}}));
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"knInertia"_v, record({
        {L"name"_k, L"急ブレーキ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.45)},
        {L"inDur"_k, formula([=](Arguments args51) mutable -> V {
            V v_dur = args51[0];
            return v_clamp({(v_dur * V(0.4)), V(0.3), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_it = args52[1];
            V v_p = args52[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_dir = ((root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), (v_it[L"mi"_k] | V(0)), V(67)}) & V(1)) ? V(1) : (-V(1)));
            V v_D = ((v_vert ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.6));
            v_glyphs({v_it, formula([=](Arguments args53) mutable -> V {
                V v_i = args53[0];
                V v_g = args53[1];
                V v_n = args53[2];
                V v_back = (V(v_n > V(1)) ? (V(v_dir > V(0)) ? (((v_n - V(1)) - v_i) / (v_n - V(1))) : (v_i / (v_n - V(1)))) : V(0));
                V v_q = v_clamp({((v_p - (v_back * V(0.3))) / V(0.7))});
                V v_e = v_E[L"outBack"_k]({v_q, V(2.1)});
                V v_v = ((v_E[L"outBack"_k]({minimum({V(1), (v_q + V(0.02))}), V(2.1)}) - v_e) / V(0.02));
                V v_off = (((-v_dir) * v_D) * (V(1) - v_e));
                V v_st = (V(1) + minimum({V(0.5), (V(std::abs((v_v).number())) * V(0.08))}));
                V v_sq = (V(v_q > V(0.55)) ? (V(1) - ((V(0.18) * v_back) * v_bellK({((v_q - V(0.55)) / V(0.45))}))) : V(1));
                return (v_vert ? record({{L"dy"_k, v_off}, {L"sy"_k, (v_st * v_sq)}, {L"sx"_k, (V(1) / v_st)}}) : record({{L"dx"_k, v_off}, {L"sx"_k, (v_st * v_sq)}, {L"sy"_k, (V(1) / v_st)}}));
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"knWordSpin"_v, record({
        {L"name"_k, L"語ごと回転"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"spin"_v},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args54) mutable -> V {
            V v_env = args54[0];
            V v_it = args54[1];
            V v_p = args54[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.5) : V(0));
            v_glyphs({v_it, formula([=](Arguments args55) mutable -> V {
                V v_i = args55[0];
                V v_g = args55[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item56 = v_gpos({v_g, v_it});
                V v_gx = item56[0u];
                V v_gy = item56[1u];
                V v_e = v_E[L"outBack"_k]({v_q, V(1.6)});
                V v_th = (((V(1) - v_E[L"outCubic"_k]({v_q})) * V(200)) * ((v_j % V(2)) ? (-V(1)) : V(1)));
                V v_s = v_lerp({V(0.15), V(1), v_e});
                V item57 = v_rotV({((v_gx - (v_b[L"cx"_k] * v_k)) * v_s), ((v_gy - (v_b[L"cy"_k] * v_k)) * v_s), v_th});
                V v_rx = item57[0u];
                V v_ry = item57[1u];
                return record({{L"dx"_k, (((v_b[L"cx"_k] * v_k) + v_rx) - v_gx)}, {L"dy"_k, (((v_b[L"cy"_k] * v_k) + v_ry) - v_gy)}, {L"rot"_k, v_th}, {L"s"_k, v_s}, {L"a"_k, v_clamp({(v_q * V(5))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"knDiveIn"_v, record({
        {L"name"_k, L"手前から語"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"zoom"_v},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_p = args58[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.55) : V(0));
            v_glyphs({v_it, formula([=](Arguments args59) mutable -> V {
                V v_i = args59[0];
                V v_g = args59[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item60 = v_gpos({v_g, v_it});
                V v_gx = item60[0u];
                V v_gy = item60[1u];
                V v_e = v_E[L"outCubic"_k]({v_q});
                V v_s = v_lerp({V(5.5), V(1), v_e});
                return record({{L"s"_k, v_s}, {L"dx"_k, (((v_gx - (v_b[L"cx"_k] * v_k)) * (v_s - V(1))) + ((((v_b[L"cx"_k] - v_G[L"box"_k][L"cx"_k]) * v_k) * (v_s - V(1))) * V(0.6)))}, {L"dy"_k, ((v_gy - (v_b[L"cy"_k] * v_k)) * (v_s - V(1)))}, {L"a"_k, (v_clamp({(v_q * V(2.2))}) * v_lerp({V(0.35), V(1), v_e}))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"knStretchOut"_v, record({
        {L"name"_k, L"伸び出し"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stretch"_v},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args61) mutable -> V {
            V v_env = args61[0];
            V v_it = args61[1];
            V v_p = args61[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.55) : V(0));
            v_glyphs({v_it, formula([=](Arguments args62) mutable -> V {
                V v_i = args62[0];
                V v_g = args62[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item63 = v_gpos({v_g, v_it});
                V v_gx = item63[0u];
                V v_gy = item63[1u];
                V v_s = (V(v_q >= V(1)) ? V(1) : maximum({V(0.02), v_E[L"outElastic"_k]({v_q})}));
                return (v_G[L"vert"_k] ? record({{L"dy"_k, ((v_gy - (v_b[L"y0"_k] * v_k)) * (v_s - V(1)))}, {L"sy"_k, v_s}, {L"a"_k, v_clamp({(v_q * V(8))})}}) : record({{L"dx"_k, ((v_gx - (v_b[L"x0"_k] * v_k)) * (v_s - V(1)))}, {L"sx"_k, v_s}, {L"a"_k, v_clamp({(v_q * V(8))})}}));
            })});
            return {};
        })}
    })});
    V v_WOUT = formula([=](Arguments args64) mutable -> V {
        V v_dur = args64[0];
        return v_clamp({(v_dur * V(0.32)), V(0.3), V(0.75)});
    });
    v_reg({L"exit"_v, L"knWordKick"_v, record({
        {L"name"_k, L"語ごと蹴り出し"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"scatter"_v},
        {L"outDur"_k, v_WOUT},
        {L"apply"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V v_it = args65[1];
            V v_p = args65[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.4) : V(0));
            V v_H = v_env[L"H"_k];
            v_glyphs({v_it, formula([=](Arguments args66) mutable -> V {
                V v_i = args66[0];
                V v_g = args66[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item67 = v_gpos({v_g, v_it});
                V v_gx = item67[0u];
                V v_gy = item67[1u];
                V v_up = ((v_j % V(2)) ? V(1) : (-V(1)));
                V v_e = v_E[L"inCubic"_k]({v_q});
                V v_th = ((v_up * V(70)) * v_e);
                V item68 = v_rotV({(v_gx - (v_b[L"cx"_k] * v_k)), (v_gy - (v_b[L"cy"_k] * v_k)), v_th});
                V v_rx = item68[0u];
                V v_ry = item68[1u];
                return record({{L"dx"_k, ((((v_b[L"cx"_k] * v_k) + v_rx) - v_gx) + (((v_up * v_it[L"size"_k]) * V(0.6)) * v_e))}, {L"dy"_k, (((((v_b[L"cy"_k] * v_k) + v_ry) - v_gy) + (((v_up * v_H) * V(0.9)) * v_e)) - (((v_up * v_it[L"size"_k]) * V(0.25)) * v_bellK({(v_q * V(2))})))}, {L"rot"_k, v_th}, {L"a"_k, (V(1) - v_E[L"inQuad"_k]({v_clamp({((v_q - V(0.45)) / V(0.55))})}))}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"knPushOut"_v, record({
        {L"name"_k, L"押し出し退場"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, v_WOUT},
        {L"apply"_k, formula([=](Arguments args69) mutable -> V {
            V v_env = args69[0];
            V v_it = args69[1];
            V v_p = args69[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_vert = v_G[L"vert"_k];
            V v_st = formula([=](Arguments args70) mutable -> V {
                V v_j = args70[0];
                return (v_vert ? v_G[L"wb"_k][v_j][L"y0"_k] : v_G[L"wb"_k][v_j][L"x0"_k]);
            });
            V v_en = formula([=](Arguments args71) mutable -> V {
                V v_j = args71[0];
                return (v_vert ? v_G[L"wb"_k][v_j][L"y1"_k] : v_G[L"wb"_k][v_j][L"x1"_k]);
            });
            V v_S = cache();
            V v_start = cache();
            V sourceentry72 = v_lineWords({v_G});
            for(V entry72 : sourceentry72.each()){
                verifyBudget();
                V item73 = entry72;
                V v_li = item73[0u];
                V v_js = item73[1u];
                V v_m = v_js[L"length"_k];
                V v_s0 = v_st({v_js[V(0)]});
                V v_f = (v_p * v_m);
                V v_k0 = minimum({(v_m - V(1)), V(std::floor((v_f).number()))});
                V v_e = v_E[L"outBack"_k]({v_clamp({((v_f - v_k0) / V(0.8))}), V(1.6)});
                V v_to = formula([=](Arguments args74) mutable -> V {
                    V v_q = args74[0];
                    return (V(v_q >= v_m) ? ((v_en({v_js[(v_m - V(1))]}) - v_s0) + V(0.2)) : (v_st({v_js[v_q]}) - v_s0));
                });
                v_S.invoke(L"set"_k, {v_li, v_lerp({v_to({v_k0}), v_to({(v_k0 + V(1))}), v_e})});
                v_start.invoke(L"set"_k, {v_li, v_s0});
            }
            v_glyphs({v_it, formula([=](Arguments args75) mutable -> V {
                V v_i = args75[0];
                V v_g = args75[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_li = (v_G[L"wb"_k][v_j][L"li"_k] | V(0));
                V v_sh = ([&](V t)->V{return bool(t) ? t : V(0);})(v_S.invoke(L"get"_k, {v_li}));
                V v_k = v_kOf({v_G, v_g, v_it});
                V item76 = v_gpos({v_g, v_it});
                V v_gx = item76[0u];
                V v_gy = item76[1u];
                V v_pos = ((v_vert ? (v_gy / v_k) : (v_gx / v_k)) - v_sh);
                V v_over = (([&](V t)->V{return bool(t) ? t : V(0);})(v_start.invoke(L"get"_k, {v_li})) - v_pos);
                V v_a = ((V(1) - v_clamp({(v_over / V(0.45))})) * (V(1) - root[L"smooth"_k]({V(0.72), V(1), v_p})));
                if(V(v_a <= V(0.01))){
                    return v_HIDE;
                }
                return (v_vert ? record({{L"dy"_k, ((-v_sh) * v_k)}, {L"a"_k, v_a}}) : record({{L"dx"_k, ((-v_sh) * v_k)}, {L"a"_k, v_a}}));
            })});
            if(V(v_p > V(0.97))){
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - v_clamp({((v_p - V(0.97)) / V(0.03))}))));
            }
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"knDiveGlyph"_v, record({
        {L"name"_k, L"一字へ突入"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"shrink"_v},
        {L"outDur"_k, formula([=](Arguments args77) mutable -> V {
            V v_dur = args77[0];
            return v_clamp({(v_dur * V(0.3)), V(0.3), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args78) mutable -> V {
            V v_env = args78[0];
            V v_it = args78[1];
            V v_p = args78[2];
            V v_lay = root[L"layoutText"_k]({assign({record(), v_it, record({{L"size"_k, V(1)}, {L"_lay"_k, V(nullptr)}, {L"_m"_k, V(nullptr)}})})}).invoke(L"filter"_k, {formula([&](Arguments args79) mutable -> V {
                V v_g = args79[0];
                return V(!v_isBlank({v_g[L"ch"_k]}));
            })});
            if(V(!v_lay[L"length"_k])){
                return V{};
            }
            V v_f = ([&](V t)->V{return bool(t) ? t : v_lay[V(std::floor(((v_lay[L"length"_k] / V(2))).number()))];})(v_lay.invoke(L"find"_k, {formula([&](Arguments args80) mutable -> V {
                V v_g = args80[0];
                return root[L"isKanji"_k]({v_g[L"ch"_k]});
            })}));
            V v_one = V(v_lay[L"length"_k] <= V(1));
            V v_fi = v_f[L"i"_k];
            V v_S = V(std::exp(((V(std::pow((v_p).number(), (V(1.7)).number())) * V(std::log(((v_one ? V(3) : V(34))).number())))).number()));
            if(v_one){
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.3), V(1), v_p}))));
            }else{
                V v_e = v_E[L"inOutCubic"_k]({v_p});
                V v_fx0 = (((v_f[L"x"_k] + v_f[L"vx"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])) * v_it[L"size"_k]);
                V v_fy0 = (((v_f[L"y"_k] + v_f[L"vy"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k])) * v_it[L"size"_k]);
                if(V(!v_it[L"rot"_k])){
                    (v_it.at(L"x"_k) += (((v_env[L"W"_k] / V(2)) - (v_it[L"x"_k] + v_fx0)) * v_e));
                    (v_it.at(L"y"_k) += (((v_env[L"H"_k] / V(2)) - (v_it[L"y"_k] + v_fy0)) * v_e));
                }
            }
            auto* state_v_fx_1 = pool->make(V{});
            (*state_v_fx_1) = V(nullptr);
            auto* state_v_fy_2 = pool->make(V{});
            (*state_v_fy_2) = V(nullptr);
            v_glyphs({v_it, formula([=](Arguments args81) mutable -> V {
                V v_i = args81[0];
                V v_g = args81[1];
                V v_n = args81[2];
                if(V(!((*state_v_fx_1)).present())){
                    V v_k = (v_g[L"w"_k] / maximum({V(0.000001), ([&](V t)->V{return bool(t) ? t : v_f;})(v_lay.invoke(L"find"_k, {formula([&](Arguments args82) mutable -> V {
                        V v_q = args82[0];
                        return V(v_q[L"i"_k] == v_g[L"i"_k]);
                    })}))[L"w"_k]}));
                    ((*state_v_fx_1) = (((v_f[L"x"_k] + v_f[L"vx"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])) * v_k));
                    ((*state_v_fy_2) = (((v_f[L"y"_k] + v_f[L"vy"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k])) * v_k));
                }
                V item83 = v_gpos({v_g, v_it});
                V v_gx = item83[0u];
                V v_gy = item83[1u];
                V v_a = (V(v_i == v_fi) ? (V(1) - root[L"smooth"_k]({V(0.6), V(1), v_p})) : (V(1) - root[L"smooth"_k]({V(0.25), V(0.7), v_p})));
                if(V(v_a <= V(0.01))){
                    return v_HIDE;
                }
                return record({{L"s"_k, v_S}, {L"dx"_k, ((v_gx - (*state_v_fx_1)) * (v_S - V(1)))}, {L"dy"_k, ((v_gy - (*state_v_fy_2)) * (v_S - V(1)))}, {L"a"_k, v_a}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"knLaunch"_v, record({
        {L"name"_k, L"急発進"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stretch"_v},
        {L"outDur"_k, formula([=](Arguments args84) mutable -> V {
            V v_dur = args84[0];
            return v_clamp({(v_dur * V(0.3)), V(0.3), V(0.65)});
        })},
        {L"apply"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_it = args85[1];
            V v_p = args85[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_dir = ((root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), (v_it[L"mi"_k] | V(0)), V(71)}) & V(1)) ? V(1) : (-V(1)));
            V v_D = ((v_vert ? v_env[L"H"_k] : v_env[L"W"_k]) * V(1.25));
            v_glyphs({v_it, formula([=](Arguments args86) mutable -> V {
                V v_i = args86[0];
                V v_g = args86[1];
                V v_n = args86[2];
                V v_back = (V(v_n > V(1)) ? (V(v_dir > V(0)) ? (((v_n - V(1)) - v_i) / (v_n - V(1))) : (v_i / (v_n - V(1)))) : V(0));
                V v_q = v_clamp({((v_p - (v_back * V(0.35))) / V(0.65))});
                V v_antic = ((-V(0.06)) * v_bellK({v_clamp({(v_p / V(0.18))})}));
                V v_e = (v_E[L"inCubic"_k]({v_q}) + v_antic);
                V v_v = ((V(3) * v_q) * v_q);
                V v_st = (V(1) + minimum({V(1.2), (v_v * V(0.35))}));
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                return (v_vert ? record({{L"dy"_k, ((v_dir * v_D) * v_e)}, {L"sy"_k, v_st}, {L"sx"_k, (V(1) / V(std::sqrt((v_st).number())))}}) : record({{L"dx"_k, ((v_dir * v_D) * v_e)}, {L"sx"_k, v_st}, {L"sy"_k, (V(1) / V(std::sqrt((v_st).number())))}}));
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"knWordBlink"_v, record({
        {L"name"_k, L"一語ずつ消灯"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"cut"_v},
        {L"outDur"_k, formula([=](Arguments args87) mutable -> V {
            V v_dur = args87[0];
            return v_clamp({(v_dur * V(0.35)), V(0.3), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args88) mutable -> V {
            V v_env = args88[0];
            V v_it = args88[1];
            V v_p = args88[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_rev = V((root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(73)}) & V(1)) == V(1));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            v_glyphs({v_it, formula([=](Arguments args89) mutable -> V {
                V v_i = args89[0];
                V v_g = args89[1];
                V v_j0 = v_G[L"map"_k][v_i];
                if(V(v_j0 < V(0))){
                    return V(nullptr);
                }
                V v_j = (v_rev ? ((v_n - V(1)) - v_j0) : v_j0);
                V v_w0 = (V(v_n > V(1)) ? (v_j / v_n) : (root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), (v_it[L"mi"_k] | V(0)), V(74)}) * V(0.6)));
                V v_w1 = (V(v_n > V(1)) ? ((v_j + V(1)) / v_n) : (v_w0 + V(0.4)));
                if(([&](V t)->V{return bool(t) ? t : V(v_p >= V(0.999));})(V(v_p >= v_w1))){
                    return v_HIDE;
                }
                if(V(v_p < v_w0)){
                    return V(nullptr);
                }
                V v_q = ((v_p - v_w0) / (v_w1 - v_w0));
                V v_b = v_G[L"wb"_k][v_j0];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item90 = v_gpos({v_g, v_it});
                V v_gx = item90[0u];
                V v_gy = item90[1u];
                V v_s = (V(1) + (V(0.16) * v_bellK({(v_q * V(1.4))})));
                return record({{L"s"_k, v_s}, {L"dx"_k, ((v_gx - (v_b[L"cx"_k] * v_k)) * (v_s - V(1)))}, {L"dy"_k, ((v_gy - (v_b[L"cy"_k] * v_k)) * (v_s - V(1)))}, {L"color"_k, (V(v_q > V(0.25)) ? v_acc : V(nullptr))}, {L"a"_k, (V(v_q > V(0.7)) ? V(0.35) : V(1))}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"knCloseGap"_v, record({
        {L"name"_k, L"詰めて消える"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"shrink"_v},
        {L"outDur"_k, formula([=](Arguments args91) mutable -> V {
            V v_dur = args91[0];
            return v_clamp({(v_dur * V(0.35)), V(0.35), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args92) mutable -> V {
            V v_env = args92[0];
            V v_it = args92[1];
            V v_p = args92[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_vert = v_G[L"vert"_k];
            V v_lo = formula([=](Arguments args93) mutable -> V {
                V v_j = args93[0];
                return (v_vert ? v_G[L"wb"_k][v_j][L"y0"_k] : v_G[L"wb"_k][v_j][L"x0"_k]);
            });
            V v_hi = formula([=](Arguments args94) mutable -> V {
                V v_j = args94[0];
                return (v_vert ? v_G[L"wb"_k][v_j][L"y1"_k] : v_G[L"wb"_k][v_j][L"x1"_k]);
            });
            V v_ord = list({});
            for(V v_a = V(0), v_b = (v_n - V(1)); V(v_a <= v_b); ((v_a++), (v_b--))){
                verifyBudget();
                v_ord.invoke(L"push"_k, {v_a});
                if(V(v_b != v_a)){
                    v_ord.invoke(L"push"_k, {v_b});
                }
            }
            V v_rank = array(v_n);
            v_ord.invoke(L"forEach"_k, {formula([&](Arguments args95) mutable -> V {
                V v_j = args95[0];
                V v_r = args95[1];
                (v_rank.at(v_j) = v_r);
                return {};
            })});
            V v_c = array(v_n);
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                (v_c.at(v_j) = v_E[L"inOutCubic"_k]({v_clamp({((v_p * v_n) - v_rank[v_j])})}));
            }
            V v_ctr = array(v_n).invoke(L"fill"_k, {V(0)});
            V v_byLine = cache();
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                V v_li = (v_G[L"wb"_k][v_j][L"li"_k] | V(0));
                if(V(!v_byLine.invoke(L"has"_k, {v_li}))){
                    v_byLine.invoke(L"set"_k, {v_li, list({})});
                }
                v_byLine.invoke(L"get"_k, {v_li}).invoke(L"push"_k, {v_j});
            }
            V sourceentry96 = v_byLine.invoke(L"values"_k);
            for(V entry96 : sourceentry96.each()){
                verifyBudget();
                V v_js = entry96;
                V v_m = v_js[L"length"_k];
                V v_wid = v_js.invoke(L"map"_k, {formula([&](Arguments args97) mutable -> V {
                    V v_j = args97[0];
                    return (v_hi({v_j}) - v_lo({v_j}));
                })});
                V v_gap = v_js.invoke(L"map"_k, {formula([&](Arguments args98) mutable -> V {
                    V v_j = args98[0];
                    V v_q = args98[1];
                    return (V(v_q < (v_m - V(1))) ? (v_lo({v_js[(v_q + V(1))]}) - v_hi({v_j})) : V(0));
                })});
                V v_cc = formula([=](Arguments args99) mutable -> V {
                    V v_q = args99[0];
                    return (V(v_q < (v_m - V(1))) ? (v_gap[v_q] * (V(1) - maximum({v_c[v_js[v_q]], v_c[v_js[(v_q + V(1))]]}))) : V(0));
                });
                V v_tot = V(0);
                for(V v_q = V(0); V(v_q < v_m); (v_q++)){
                    verifyBudget();
                    (v_tot += ((v_wid[v_q] * (V(1) - v_c[v_js[v_q]])) + v_cc({v_q})));
                }
                V v_x = (((v_lo({v_js[V(0)]}) + v_hi({v_js[(v_m - V(1))]})) / V(2)) - (v_tot / V(2)));
                for(V v_q = V(0); V(v_q < v_m); (v_q++)){
                    verifyBudget();
                    V v_w = (v_wid[v_q] * (V(1) - v_c[v_js[v_q]]));
                    (v_ctr.at(v_js[v_q]) = (v_x + (v_w / V(2))));
                    (v_x += (v_w + v_cc({v_q})));
                }
            }
            v_glyphs({v_it, formula([=](Arguments args100) mutable -> V {
                V v_i = args100[0];
                V v_g = args100[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                if(V(v_c[v_j] >= V(0.999))){
                    return v_HIDE;
                }
                V v_k = v_kOf({v_G, v_g, v_it});
                V item101 = v_gpos({v_g, v_it});
                V v_gx = item101[0u];
                V v_gy = item101[1u];
                V v_s = (V(1) - v_c[v_j]);
                V v_wc = ((v_lo({v_j}) + v_hi({v_j})) / V(2));
                V v_along = (v_vert ? v_gy : v_gx);
                V v_cross = (v_vert ? v_gx : v_gy);
                V v_cc = (v_vert ? v_G[L"wb"_k][v_j][L"cx"_k] : v_G[L"wb"_k][v_j][L"cy"_k]);
                V v_na = ((v_ctr[v_j] * v_k) + ((v_along - (v_wc * v_k)) * v_s));
                V v_nc = ((v_cc * v_k) + ((v_cross - (v_cc * v_k)) * v_s));
                return (v_vert ? record({{L"dx"_k, (v_nc - v_gx)}, {L"dy"_k, (v_na - v_gy)}, {L"s"_k, maximum({V(0.01), v_s})}}) : record({{L"dx"_k, (v_na - v_gx)}, {L"dy"_k, (v_nc - v_gy)}, {L"s"_k, maximum({V(0.01), v_s})}}));
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"knJumpCutOut"_v, record({
        {L"name"_k, L"ジャンプカット"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"glitch"_v},
        {L"outDur"_k, formula([=](Arguments args102) mutable -> V {
            V v_dur = args102[0];
            return v_clamp({(v_dur * V(0.3)), V(0.3), V(0.6)});
        })},
        {L"apply"_k, formula([=](Arguments args103) mutable -> V {
            V v_env = args103[0];
            V v_it = args103[1];
            V v_p = args103[2];
            V v_sd = root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), (v_it[L"mi"_k] | V(0)), V(79)});
            V v_side = ((v_sd & V(1)) ? V(1) : (-V(1)));
            V v_st = V(std::floor(((v_clamp({v_p}) * V(4))).number()));
            if(V(v_st >= V(3))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_S = list({list({V(1.22), (V(0.05) * v_side), (-V(0.02)), V(0)}), list({V(0.8), ((-V(0.07)) * v_side), V(0.03), V(0)}), list({V(1.5), (V(0.02) * v_side), V(0), (V(3) * v_side)})})[v_st];
            (v_it.at(L"size"_k) *= v_S[V(0)]);
            (v_it.at(L"x"_k) += (v_S[V(1)] * v_env[L"W"_k]));
            (v_it.at(L"y"_k) += (v_S[V(2)] * v_env[L"H"_k]));
            (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_S[V(3)]));
            (v_it.at(L"_lay"_k) = V(nullptr));
            (v_it.at(L"_m"_k) = V(nullptr));
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"knStackAway"_v, record({
        {L"name"_k, L"積んで落とす"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"fall"_v},
        {L"outDur"_k, formula([=](Arguments args104) mutable -> V {
            V v_dur = args104[0];
            return v_clamp({(v_dur * V(0.4)), V(0.45), V(0.9)});
        })},
        {L"minDur"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args105) mutable -> V {
            V v_env = args105[0];
            V v_it = args105[1];
            V v_p = args105[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_T = V(0.62);
            V v_H = v_env[L"H"_k];
            V v_lh = (v_G[L"vert"_k] ? V(nullptr) : (v_G[L"box"_k][L"y1"_k] - v_G[L"box"_k][L"y0"_k]));
            v_glyphs({v_it, formula([=](Arguments args106) mutable -> V {
                V v_i = args106[0];
                V v_g = args106[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item107 = v_gpos({v_g, v_it});
                V v_gx = item107[0u];
                V v_gy = item107[1u];
                V v_q = v_E[L"inOutCubic"_k]({v_clamp({((((v_p * (V(1) / v_T)) - ((v_j / maximum({V(1), v_n})) * V(0.7))) / V(0.3)) + V(0))})});
                V v_h = (v_G[L"vert"_k] ? (v_b[L"x1"_k] - v_b[L"x0"_k]) : maximum({V(0.001), (v_b[L"y1"_k] - v_b[L"y0"_k])}));
                V v_tx = (v_G[L"vert"_k] ? (v_G[L"box"_k][L"cx"_k] - (((v_j - ((v_n - V(1)) / V(2))) * v_h) * V(1.05))) : v_G[L"box"_k][L"cx"_k]);
                V v_ty = (v_G[L"vert"_k] ? v_G[L"box"_k][L"cy"_k] : (v_G[L"box"_k][L"cy"_k] - (((v_j - ((v_n - V(1)) / V(2))) * v_h) * V(1.05))));
                V v_hop = (((-v_bellK({v_q})) * ([&](V t)->V{return bool(t) ? t : v_h;})(v_lh)) * V(0.8));
                V v_dx = (((v_tx - v_b[L"cx"_k]) * v_k) * v_q);
                V v_dy = ((((v_ty - v_b[L"cy"_k]) * v_k) * v_q) + (v_hop * v_k));
                V v_fall = v_clamp({((v_p - v_T) / (V(1) - v_T))});
                (v_dy += ((v_E[L"inQuad"_k]({v_fall}) * v_H) * V(1.2)));
                V v_rot = (v_fall * ((v_j % V(2)) ? V(8) : (-V(8))));
                if(V(v_fall >= V(1))){
                    return v_HIDE;
                }
                return record({{L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"rot"_k, v_rot}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_fall}))}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"knWordPulse"_v, record({
        {L"name"_k, L"語ごとの拍"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_it = args108[1];
            V v_amt = args108[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            if(V(v_n < V(1))){
                return V{};
            }
            V v_per = V(0.52);
            V v_s0 = v_beatSince({v_env, v_per});
            V v_cur = (((v_beatIdx({v_env, v_per}) % v_n) + v_n) % v_n);
            V v_pulse = (((V(std::exp((((-v_s0) * V(4))).number())) * V(0.14)) * v_amt) * (V(0.4) + v_mot({v_env})));
            if(V(v_pulse < V(0.002))){
                return V{};
            }
            v_glyphs({v_it, formula([=](Arguments args109) mutable -> V {
                V v_i = args109[0];
                V v_g = args109[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j != v_cur)){
                    return V(nullptr);
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item110 = v_gpos({v_g, v_it});
                V v_gx = item110[0u];
                V v_gy = item110[1u];
                V v_s = (V(1) + v_pulse);
                return record({{L"s"_k, v_s}, {L"dx"_k, ((v_gx - (v_b[L"cx"_k] * v_k)) * (v_s - V(1)))}, {L"dy"_k, ((v_gy - (v_b[L"cy"_k] * v_k)) * (v_s - V(1)))}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"knCounterRock"_v, record({
        {L"name"_k, L"逆回転ゆれ"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V v_it = args111[1];
            V v_amt = args111[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_t = ([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]);
            V v_A = (((V(4) * v_amt) * (V(0.4) + v_mot({v_env}))) * V(std::sin((((v_t * v_TAU) * V(0.55))).number())));
            if(V(V(std::abs((v_A).number())) < V(0.05))){
                return V{};
            }
            v_glyphs({v_it, formula([=](Arguments args112) mutable -> V {
                V v_i = args112[0];
                V v_g = args112[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_th = ((v_A * ((v_j % V(2)) ? (-V(1)) : V(1))) * (V(v_n == V(1)) ? V(0.6) : V(1)));
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item113 = v_gpos({v_g, v_it});
                V v_gx = item113[0u];
                V v_gy = item113[1u];
                V item114 = v_rotV({(v_gx - (v_b[L"cx"_k] * v_k)), (v_gy - (v_b[L"cy"_k] * v_k)), v_th});
                V v_rx = item114[0u];
                V v_ry = item114[1u];
                return record({{L"dx"_k, (((v_b[L"cx"_k] * v_k) + v_rx) - v_gx)}, {L"dy"_k, (((v_b[L"cy"_k] * v_k) + v_ry) - v_gy)}, {L"rot"_k, v_th}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"knWordRide"_v, record({
        {L"name"_k, L"語の波乗り"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args115) mutable -> V {
            V v_env = args115[0];
            V v_it = args115[1];
            V v_amt = args115[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_t = ([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]);
            V v_A = (((v_it[L"size"_k] * V(0.07)) * v_amt) * (V(0.4) + v_mot({v_env})));
            if(V(v_A < V(0.2))){
                return V{};
            }
            v_glyphs({v_it, formula([=](Arguments args116) mutable -> V {
                V v_i = args116[0];
                V v_g = args116[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V item117 = v_gpos({v_g, v_it});
                V v_gx = item117[0u];
                V v_gy = item117[1u];
                V v_ph = ((v_t * V(3.1)) - (v_j * V(1.25)));
                V v_off = (v_A * V(std::sin((v_ph).number())));
                V v_th = ((V(std::cos((v_ph).number())) * V(3.5)) * v_amt);
                V item118 = v_rotV({(v_gx - (v_b[L"cx"_k] * v_k)), (v_gy - (v_b[L"cy"_k] * v_k)), v_th});
                V v_rx = item118[0u];
                V v_ry = item118[1u];
                return (v_G[L"vert"_k] ? record({{L"dx"_k, ((((v_b[L"cx"_k] * v_k) + v_rx) - v_gx) + v_off)}, {L"dy"_k, (((v_b[L"cy"_k] * v_k) + v_ry) - v_gy)}, {L"rot"_k, v_th}}) : record({{L"dx"_k, (((v_b[L"cx"_k] * v_k) + v_rx) - v_gx)}, {L"dy"_k, ((((v_b[L"cy"_k] * v_k) + v_ry) - v_gy) + v_off)}, {L"rot"_k, v_th}}));
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"knTickShift"_v, record({
        {L"name"_k, L"刻みシフト"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args119) mutable -> V {
            V v_env = args119[0];
            V v_it = args119[1];
            V v_amt = args119[2];
            V v_per = V(0.5);
            V v_s0 = v_beatSince({v_env, v_per});
            V v_idx = v_beatIdx({v_env, v_per});
            V v_d = (((v_it[L"size"_k] * V(0.05)) * v_amt) * (V(0.4) + v_mot({v_env})));
            if(V(v_d < V(0.2))){
                return V{};
            }
            V v_from = ((v_idx % V(2)) ? V(1) : (-V(1)));
            V v_e = v_E[L"outBack"_k]({v_clamp({(v_s0 / V(0.09))}), V(2.6)});
            V v_x = (v_lerp({(-v_from), v_from, v_e}) * v_d);
            if(v_it[L"vertical"_k]){
                (v_it.at(L"y"_k) += v_x);
            }else{
                (v_it.at(L"x"_k) += v_x);
            }
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"knBeatLean"_v, record({
        {L"name"_k, L"拍で傾く"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args120) mutable -> V {
            V v_env = args120[0];
            V v_it = args120[1];
            V v_amt = args120[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_s0 = v_beatSince({v_env, V(0.55)});
            V v_idx = v_beatIdx({v_env, V(0.55)});
            V v_A = ((((V(18) * v_amt) * (V(0.4) + v_mot({v_env}))) * V(std::exp((((-v_s0) * V(4.5))).number()))) * V(std::cos(((v_s0 * V(15))).number())));
            if(V(V(std::abs((v_A).number())) < V(0.1))){
                return V{};
            }
            v_glyphs({v_it, formula([=](Arguments args121) mutable -> V {
                V v_i = args121[0];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                return record({{L"skew"_k, (v_A * (((v_j + v_idx) % V(2)) ? V(1) : (-V(1))))}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"knGapBreath"_v, record({
        {L"name"_k, L"語間の呼吸"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args122) mutable -> V {
            V v_env = args122[0];
            V v_it = args122[1];
            V v_amt = args122[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_t = ([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]);
            if(V(v_n < V(2))){
                return V{};
            }
            V v_A = ((((v_it[L"size"_k] * V(0.16)) * v_amt) * (V(0.4) + v_mot({v_env}))) * (V(0.5) - (V(0.5) * V(std::cos((((v_t * v_TAU) * V(0.4))).number())))));
            if(V(v_A < V(0.2))){
                return V{};
            }
            v_glyphs({v_it, formula([=](Arguments args123) mutable -> V {
                V v_i = args123[0];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_o = ((v_j - ((v_n - V(1)) / V(2))) * v_A);
                return (v_G[L"vert"_k] ? record({{L"dy"_k, v_o}}) : record({{L"dx"_k, v_o}}));
            })});
            return {};
        })}
    })});
}
}
