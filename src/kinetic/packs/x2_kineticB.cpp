// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_kineticB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_kineticB(V root){
    V v_bounceE=deferred();
    V v_wordsFor=deferred();
    V v_wgeo=deferred();
    V v_wordTimes=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2kineticB"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_PI = V(3.141592653589793);
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_EN = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"enter"_v, v_key, v_def, v_P});
    });
    V v_EX = formula([=](Arguments args2) mutable -> V {
        V v_key = args2[0];
        V v_def = args2[1];
        return root[L"register"_k]({L"exit"_v, v_key, v_def, v_P});
    });
    V v_HO = formula([=](Arguments args3) mutable -> V {
        V v_key = args3[0];
        V v_def = args3[1];
        return root[L"register"_k]({L"hold"_v, v_key, v_def, v_P});
    });
    V v_TREAT = formula([=](Arguments args4) mutable -> V {
        V v_key = args4[0];
        V v_def = args4[1];
        return root[L"register"_k]({L"treat"_v, v_key, v_def, v_P});
    });
    V v_CAM = formula([=](Arguments args5) mutable -> V {
        V v_key = args5[0];
        V v_def = args5[1];
        return root[L"register"_k]({L"cam"_v, v_key, v_def, v_P});
    });
    V v_strip = formula([=](Arguments args6) mutable -> V {
        V v_t = args6[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_hasLatin = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t))});
    });
    V v_isBlank = formula([=](Arguments args8) mutable -> V {
        V v_ch = args8[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_bellK = formula([=](Arguments args9) mutable -> V {
        V v_k = args9[0];
        return V(std::sin(((v_PI * v_clamp({v_k}))).number()));
    });
    V v_kick = formula([=](Arguments args10) mutable -> V {
        V v_t = args10[0];
        V v_k = fallback(args10[1], V(9));
        V v_f = fallback(args10[2], V(26));
        return (V(v_t <= V(0)) ? V(0) : (V(std::exp((((-v_k) * v_t)).number())) * V(std::sin(((v_f * v_t)).number()))));
    });
    V v_spring1 = formula([=](Arguments args11) mutable -> V {
        V v_t = args11[0];
        V v_k = args11[1];
        V v_f = args11[2];
        (v_t = v_clamp({v_t}));
        return ((V(std::exp((((-v_k) * v_t)).number())) * V(std::cos((((v_f * v_PI) * v_t)).number()))) * (V(1) - ((v_t * v_t) * v_t)));
    });
    bindFormula(v_bounceE, [=](Arguments args12) mutable -> V {
        V v_x = args12[0];
        V v_n1 = V(7.5625);
        V v_d1 = V(2.75);
        if(V(v_x < (V(1) / v_d1))){
            return ((v_n1 * v_x) * v_x);
        }
        if(V(v_x < (V(2) / v_d1))){
            return ([&]()->V{V before1522=([&]()->V{V before1522=(v_n1 * (v_x -= (V(1.5) / v_d1)));return before1522 * v_x;}());return before1522 + V(0.75);}());
        }
        if(V(v_x < (V(2.5) / v_d1))){
            return ([&]()->V{V before1583=([&]()->V{V before1583=(v_n1 * (v_x -= (V(2.25) / v_d1)));return before1583 * v_x;}());return before1583 + V(0.9375);}());
        }
        return ([&]()->V{V before1629=([&]()->V{V before1629=(v_n1 * (v_x -= (V(2.625) / v_d1)));return before1629 * v_x;}());return before1629 + V(0.984375);}());
    });
    V v_stg = formula([=](Arguments args13) mutable -> V {
        V v_p = args13[0];
        V v_k = args13[1];
        V v_n = args13[2];
        V v_spread = args13[3];
        return v_clamp({((v_p - ((V(v_n > V(1)) ? (v_k / (v_n - V(1))) : V(0)) * v_spread)) / (V(1) - v_spread))});
    });
    V v_glyphs = formula([=](Arguments args14) mutable -> V {
        V v_it = args14[0];
        V v_fn = args14[1];
        ([&](V t)->V{return bool(t) ? t : (v_it.at(L"charFns"_k) = list({}));})(v_it[L"charFns"_k]).invoke(L"push"_k, {v_fn});
        return {};
    });
    V v_mot = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        return ([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]);
    });
    V v_beatSince = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_per = args16[1];
        return (([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.15)) : t;})(v_env[L"beat"_k]) ? v_env[L"beat"_k][L"since"_k] : (((([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]) % v_per) + v_per) % v_per));
    });
    V v_beatIdx = formula([=](Arguments args17) mutable -> V {
        V v_env = args17[0];
        V v_per = args17[1];
        return (([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.15)) : t;})(v_env[L"beat"_k]) ? v_env[L"beat"_k][L"index"_k] : V(std::floor(((([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]) / v_per)).number())));
    });
    V v_sideOf = formula([=](Arguments args18) mutable -> V {
        V v_env = args18[0];
        V v_it = args18[1];
        V v_salt = args18[2];
        return ((root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), (v_it[L"mi"_k] | V(0)), v_salt}) & V(1)) ? V(1) : (-V(1)));
    });
    V v_geoCache = cache();
    bindFormula(v_wordsFor, [=](Arguments args19) mutable -> V {
        V v_env = args19[0];
        V v_text = args19[1];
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
    bindFormula(v_wgeo, [=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        V v_it = args20[1];
        V v_text = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k]));
        V v_key = list({v_text, v_it[L"font"_k], ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]), ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"lead"_k]), (v_it[L"vertical"_k] ? V(1) : V(0)), ([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"align"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]), ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]), (root[L"TYPESET"_k] ? V(1) : V(0)), ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"words"_k] : t;})(v_env[L"cut"_k])).invoke(L"join"_k, {L"\u0001"_v})}).invoke(L"join"_k, {L"\u0002"_v});
        V v_G = v_geoCache.invoke(L"get"_k, {v_key});
        if(v_G){
            return v_G;
        }
        V v_L1 = root[L"layoutText"_k]({assign({record(), v_it, record({{L"size"_k, V(1)}, {L"_lay"_k, V(nullptr)}, {L"_m"_k, V(nullptr)}})})});
        V item21 = v_wordsFor({v_env, v_text});
        V v_ws = item21[L"ws"_k];
        V v_off = item21[L"off"_k];
        V v_bnd = list({});
        V v_acc = V(0);
        v_ws.invoke(L"forEach"_k, {formula([&](Arguments args22) mutable -> V {
            V v_w = args22[0];
            (v_acc += flatten({v_w})[L"length"_k]);
            v_bnd.invoke(L"push"_k, {v_acc});
            return {};
        })});
        V v_map = array(v_L1[L"length"_k]).invoke(L"fill"_k, {(-V(1))});
        V v_inW = array(v_L1[L"length"_k]).invoke(L"fill"_k, {V(0)});
        V v_k = V(0);
        V v_jmin = V(1000000000);
        V v_jmax = (-V(1));
        V sourceentry23 = v_L1;
        for(V entry23 : sourceentry23.each()){
            verifyBudget();
            V v_g = entry23;
            if(v_isBlank({v_g[L"ch"_k]})){
                continue;
            }
            V v_pos = (v_off + v_k);
            V v_j = v_bnd.invoke(L"findIndex"_k, {formula([&](Arguments args24) mutable -> V {
                V v_b = args24[0];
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
        V sourceentry25 = v_L1;
        for(V entry25 : sourceentry25.each()){
            verifyBudget();
            V v_g = entry25;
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
        v_wb.invoke(L"forEach"_k, {formula([&](Arguments args26) mutable -> V {
            V v_b = args26[0];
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
        v_wb.invoke(L"forEach"_k, {formula([&](Arguments args27) mutable -> V {
            V v_b = args27[0];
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
    V v_kOf = formula([=](Arguments args28) mutable -> V {
        V v_G = args28[0];
        V v_g = args28[1];
        V v_it = args28[2];
        V v_r = v_G[L"L1"_k][v_g[L"i"_k]];
        return (([&](V t)->V{return bool(t) ? V(v_r[L"w"_k] > V(0.000001)) : t;})(v_r) ? (v_g[L"w"_k] / v_r[L"w"_k]) : v_it[L"size"_k]);
    });
    V v_gpos = formula([=](Arguments args29) mutable -> V {
        V v_g = args29[0];
        V v_it = args29[1];
        return list({((v_g[L"x"_k] + v_g[L"vx"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])), ((v_g[L"y"_k] + v_g[L"vy"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))});
    });
    V v_axis = formula([=](Arguments args30) mutable -> V {
        V v_G = args30[0];
        return (v_G[L"vert"_k] ? list({v_G[L"box"_k][L"y0"_k], maximum({V(0.001), (v_G[L"box"_k][L"y1"_k] - v_G[L"box"_k][L"y0"_k])})}) : list({v_G[L"box"_k][L"x0"_k], maximum({V(0.001), (v_G[L"box"_k][L"x1"_k] - v_G[L"box"_k][L"x0"_k])})}));
    });
    V v_rigid = formula([=](Arguments args31) mutable -> V {
        V v_G = args31[0];
        V v_g = args31[1];
        V v_it = args31[2];
        V v_b = args31[3];
        V v_o = args31[4];
        V v_k = v_kOf({v_G, v_g, v_it});
        V v_gx = ((v_g[L"x"_k] + v_g[L"vx"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]));
        V v_gy = ((v_g[L"y"_k] + v_g[L"vy"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]));
        V v_px = ((V((v_o[L"px"_k]).present()) ? v_o[L"px"_k] : v_b[L"cx"_k]) * v_k);
        V v_py = ((V((v_o[L"py"_k]).present()) ? v_o[L"py"_k] : v_b[L"cy"_k]) * v_k);
        V v_s = (V((v_o[L"s"_k]).present()) ? v_o[L"s"_k] : V(1));
        V v_rx = (((v_gx - v_px) * v_s) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_o[L"sx"_k]));
        V v_ry = (((v_gy - v_py) * v_s) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_o[L"sy"_k]));
        if(v_o[L"rot"_k]){
            V v_c = V(std::cos(((v_o[L"rot"_k] * v_DEG)).number()));
            V v_sn = V(std::sin(((v_o[L"rot"_k] * v_DEG)).number()));
            V v_x = v_rx;
            (v_rx = ((v_x * v_c) - (v_ry * v_sn)));
            (v_ry = ((v_x * v_sn) + (v_ry * v_c)));
        }
        V v_r = record({{L"dx"_k, (((v_px + v_rx) - v_gx) + ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"tx"_k]))}, {L"dy"_k, (((v_py + v_ry) - v_gy) + ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"ty"_k]))}});
        if(v_o[L"rot"_k]){
            (v_r.at(L"rot"_k) = v_o[L"rot"_k]);
        }
        if(V(v_s != V(1))){
            (v_r.at(L"s"_k) = v_s);
        }
        if(v_o[L"sx"_k]){
            (v_r.at(L"sx"_k) = v_o[L"sx"_k]);
        }
        if(v_o[L"sy"_k]){
            (v_r.at(L"sy"_k) = v_o[L"sy"_k]);
        }
        if(V((v_o[L"a"_k]).present())){
            (v_r.at(L"a"_k) = v_o[L"a"_k]);
        }
        if(v_o[L"skew"_k]){
            (v_r.at(L"skew"_k) = v_o[L"skew"_k]);
        }
        if(v_o[L"color"_k]){
            (v_r.at(L"color"_k) = v_o[L"color"_k]);
        }
        if(v_o[L"outline"_k]){
            (v_r.at(L"outline"_k) = V(true));
        }
        return v_r;
    });
    V v_WIN = formula([=](Arguments args32) mutable -> V {
        V v_dur = args32[0];
        return v_clamp({(v_dur * V(0.45)), V(0.34), V(1)});
    });
    V v_WIN2 = formula([=](Arguments args33) mutable -> V {
        V v_dur = args33[0];
        return v_clamp({(v_dur * V(0.5)), V(0.45), V(1.15)});
    });
    v_EN({L"kzSideVolley"_v, record({
        {L"name"_k, L"左右から語"_v},
        {L"en"_k, L"Side Volley"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"slice"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args34) mutable -> V {
            V v_env = args34[0];
            V v_it = args34[1];
            V v_p = args34[2];
            V v_ctx = args34[3];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_vert = v_G[L"vert"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.6) : V(0));
            V v_secs = (v_ctx[L"inDur"_k] * (V(1) - v_sp));
            V v_d0 = v_sideOf({v_env, v_it, V(811)});
            V v_D = ((v_vert ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.62));
            V v_fade = v_clamp({((V(1) - v_p) * V(10))});
            V v_sgn = formula([=](Arguments args35) mutable -> V {
                V v_j = args35[0];
                return ((v_j % V(2)) ? (-v_d0) : v_d0);
            });
            V v_q = list({});
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                v_q.invoke(L"push"_k, {v_stg({v_p, v_j, v_n, v_sp})});
            }
            V v_sh = array(v_n).invoke(L"fill"_k, {V(0)});
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                for(V v_j2 = (v_j + V(1)); V(v_j2 < v_n); (v_j2++)){
                    verifyBudget();
                    if(V(v_q[v_j2] > V(0.45))){
                        (v_sh.at(v_j) -= ((v_sgn({v_j2}) * V(0.14)) * v_kick({((v_q[v_j2] - V(0.45)) * v_secs), V(10), V(30)})));
                    }
                }
            }
            v_glyphs({v_it, formula([=](Arguments args36) mutable -> V {
                V v_i = args36[0];
                V v_g = args36[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                if(V(v_q[v_j] <= V(0))){
                    return v_HIDE;
                }
                V v_e = v_E[L"outBack"_k]({v_clamp({(v_q[v_j] * V(1.3))}), V(1.5)});
                V v_fast = V(std::pow(((V(1) - v_clamp({(v_q[v_j] * V(1.7))}))).number(), (V(2)).number()));
                V v_a = (((v_sgn({v_j}) * v_D) * (V(1) - v_e)) + ((v_sh[v_j] * v_it[L"size"_k]) * v_fade));
                V v_st = (V(1) + (V(0.7) * v_fast));
                V v_al = v_clamp({(v_q[v_j] * V(8))});
                return v_rigid({v_G, v_g, v_it, v_G[L"wb"_k][v_j], (v_vert ? record({{L"ty"_k, v_a}, {L"sy"_k, v_st}, {L"a"_k, v_al}}) : record({{L"tx"_k, v_a}, {L"sx"_k, v_st}, {L"a"_k, v_al}}))});
            })});
            return {};
        })}
    })});
    v_EN({L"kzWordWheel"_v, record({
        {L"name"_k, L"語の車輪"_v},
        {L"en"_k, L"Word Wheel"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"spin"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, v_WIN2},
        {L"apply"_k, formula([=](Arguments args37) mutable -> V {
            V v_env = args37[0];
            V v_it = args37[1];
            V v_p = args37[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_vert = v_G[L"vert"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.5) : V(0));
            v_glyphs({v_it, formula([=](Arguments args38) mutable -> V {
                V v_i = args38[0];
                V v_g = args38[1];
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
                V v_R = maximum({V(0.45), (V(std::hypot(((v_b[L"x1"_k] - v_b[L"x0"_k])).number(), ((v_b[L"y1"_k] - v_b[L"y0"_k])).number())) * V(0.4))});
                V v_d = ((v_TAU * v_R) * (V(1) - v_E[L"outBack"_k]({v_q, V(1.1)})));
                V v_ang = ((v_d / v_R) / v_DEG);
                V v_al = v_clamp({(v_q * V(7))});
                return v_rigid({v_G, v_g, v_it, v_b, (v_vert ? record({{L"ty"_k, (v_d * v_k)}, {L"rot"_k, (-v_ang)}, {L"a"_k, v_al}}) : record({{L"tx"_k, (v_d * v_k)}, {L"rot"_k, v_ang}, {L"a"_k, v_al}}))});
            })});
            return {};
        })}
    })});
    v_EN({L"kzPunchThrough"_v, record({
        {L"name"_k, L"突き抜け戻り"_v},
        {L"en"_k, L"Punch Through"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"zoom"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args39) mutable -> V {
            V v_env = args39[0];
            V v_it = args39[1];
            V v_p = args39[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.55) : V(0));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_T = V(0.46);
            v_glyphs({v_it, formula([=](Arguments args40) mutable -> V {
                V v_i = args40[0];
                V v_g = args40[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q < v_T)){
                    return v_rigid({v_G, v_g, v_it, v_G[L"wb"_k][v_j], record({{L"s"_k, v_lerp({V(0.15), V(1.6), v_E[L"outCubic"_k]({(v_q / v_T)})})}, {L"a"_k, v_clamp({(v_q * V(12))})}, {L"outline"_k, V(true)}})});
                }
                V v_t = ((v_q - v_T) / (V(1) - v_T));
                return v_rigid({v_G, v_g, v_it, v_G[L"wb"_k][v_j], record({{L"s"_k, (V(1) + (V(0.6) * v_spring1({v_t, V(4.5), V(3.4)})))}, {L"color"_k, (V(v_t < V(0.2)) ? v_acc : V(nullptr))}})});
            })});
            return {};
        })}
    })});
    v_EN({L"kzTowerUnstack"_v, record({
        {L"name"_k, L"塔からほどく"_v},
        {L"en"_k, L"Tower Unstack"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"assemble"_v},
        {L"minDur"_k, V(0.75)},
        {L"inDur"_k, formula([=](Arguments args41) mutable -> V {
            V v_dur = args41[0];
            return v_clamp({(v_dur * V(0.52)), V(0.5), V(1.25)});
        })},
        {L"apply"_k, formula([=](Arguments args42) mutable -> V {
            V v_env = args42[0];
            V v_it = args42[1];
            V v_p = args42[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_vert = v_G[L"vert"_k];
            V v_B = v_G[L"box"_k];
            if(V(v_n < V(2))){
                v_glyphs({v_it, formula([=](Arguments args43) mutable -> V {
                    V v_i = args43[0];
                    return (V(v_G[L"map"_k][v_i] < V(0)) ? V(nullptr) : record({{L"dy"_k, (((-(V(1) - v_bounceE({v_p}))) * v_it[L"size"_k]) * V(1.5))}, {L"a"_k, v_clamp({(v_p * V(7))})}}));
                })});
                return V{};
            }
            V v_lh = V(0);
            V sourceentry44 = v_G[L"wb"_k];
            for(V entry44 : sourceentry44.each()){
                verifyBudget();
                V v_b = entry44;
                (v_lh = maximum({v_lh, (v_vert ? (v_b[L"x1"_k] - v_b[L"x0"_k]) : (v_b[L"y1"_k] - v_b[L"y0"_k]))}));
            }
            (v_lh *= V(1.1));
            V v_fit = minimum({V(1), (((v_vert ? v_env[L"W"_k] : v_env[L"H"_k]) * V(0.78)) / maximum({V(1), ((v_n * v_lh) * v_it[L"size"_k])}))});
            V v_T = V(0.5);
            v_glyphs({v_it, formula([=](Arguments args45) mutable -> V {
                V v_i = args45[0];
                V v_g = args45[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_aIn = v_stg({v_clamp({(v_p / v_T)}), v_j, v_n, V(0.72)});
                if(V(v_aIn <= V(0))){
                    return v_HIDE;
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V v_off = (((v_j - ((v_n - V(1)) / V(2))) * v_lh) * v_fit);
                V v_sx0 = (v_vert ? (v_B[L"cx"_k] - v_off) : v_B[L"cx"_k]);
                V v_sy0 = (v_vert ? v_B[L"cy"_k] : (v_B[L"cy"_k] + v_off));
                V v_e = v_E[L"outBack"_k]({v_E[L"inOutSine"_k]({v_stg({v_clamp({((v_p - v_T) / (V(1) - v_T))}), v_j, v_n, V(0.4)})}), V(1.25)});
                V v_pop = v_E[L"outBack"_k]({v_aIn, V(2.2)});
                V v_s = v_lerp({(v_fit * v_lerp({V(0.55), V(1), v_pop})), V(1), v_clamp({v_e})});
                return v_rigid({v_G, v_g, v_it, v_b, record({{L"s"_k, v_s}, {L"rot"_k, (((V(4) * v_e) * (V(1) - v_e)) * ((v_j % V(2)) ? V(9) : (-V(9))))}, {L"tx"_k, (((v_sx0 - v_b[L"cx"_k]) * v_k) * (V(1) - v_e))}, {L"ty"_k, (((v_sy0 - v_b[L"cy"_k]) * v_k) * (V(1) - v_e))}, {L"a"_k, v_clamp({(v_aIn * V(7))})}})});
            })});
            return {};
        })}
    })});
    v_EN({L"kzSkipStone"_v, record({
        {L"name"_k, L"水切り"_v},
        {L"en"_k, L"Skipping Stone"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, v_WIN2},
        {L"apply"_k, formula([=](Arguments args46) mutable -> V {
            V v_env = args46[0];
            V v_it = args46[1];
            V v_p = args46[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.5) : V(0));
            V v_sg = v_sideOf({v_env, v_it, V(815)});
            V v_D = minimum({(v_env[L"W"_k] * V(0.5)), (v_it[L"size"_k] * V(5.5))});
            V v_H0 = (v_it[L"size"_k] * V(1.05));
            v_glyphs({v_it, formula([=](Arguments args47) mutable -> V {
                V v_i = args47[0];
                V v_g = args47[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_u = (V(1) - V(std::pow(((V(1) - v_q)).number(), (V(1.7)).number())));
                V v_ph = (v_u * V(3));
                V v_fr = (v_ph - V(std::floor((v_ph).number())));
                V v_h = ((V(std::abs((V(std::sin(((v_PI * v_ph)).number()))).number())) * v_H0) * V(std::pow(((V(1) - v_u)).number(), (V(1.1)).number())));
                V v_touch = (maximum({V(0), (V(1) - (minimum({v_fr, (V(1) - v_fr)}) * V(7)))}) * (V(1) - v_u));
                return v_rigid({v_G, v_g, v_it, v_b, record({{L"py"_k, v_b[L"y1"_k]}, {L"tx"_k, ((v_sg * v_D) * (V(1) - v_u))}, {L"ty"_k, (-v_h)}, {L"sy"_k, (V(1) - (V(0.32) * v_touch))}, {L"sx"_k, (V(1) + (V(0.2) * v_touch))}, {L"rot"_k, ((((-v_sg) * V(7)) * (V(1) - v_u)) * (V(1) - v_touch))}, {L"a"_k, v_clamp({(v_q * V(9))})}})});
            })});
            return {};
        })}
    })});
    v_EN({L"kzSeesaw"_v, record({
        {L"name"_k, L"シーソー着地"_v},
        {L"en"_k, L"Seesaw Landing"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.65)},
        {L"inDur"_k, v_WIN2},
        {L"apply"_k, formula([=](Arguments args48) mutable -> V {
            V v_env = args48[0];
            V v_it = args48[1];
            V v_p = args48[2];
            V v_ctx = args48[3];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_vert = v_G[L"vert"_k];
            V v_B = v_G[L"box"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.45) : V(0));
            V v_fd = ((V(1) - v_sp) * V(0.34));
            V v_secs = v_ctx[L"inDur"_k];
            V v_half = (v_axis({v_G})[V(1)] / V(2));
            V v_st = list({});
            V v_th = V(0);
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                V v_p0 = ((V(v_n > V(1)) ? (v_j / (v_n - V(1))) : V(0)) * v_sp);
                v_st.invoke(L"push"_k, {v_p0});
                V v_u = (V(v_n > V(1)) ? ((v_vert ? (v_G[L"wb"_k][v_j][L"cy"_k] - v_B[L"cy"_k]) : (v_G[L"wb"_k][v_j][L"cx"_k] - v_B[L"cx"_k])) / v_half) : (V(0.5) * v_sideOf({v_env, v_it, V(817)})));
                (v_th += ((V(9) * v_u) * v_kick({(((v_p - v_p0) - v_fd) * v_secs), V(6.5), V(20)})));
            }
            (v_th = (v_clamp({v_th, (-V(13)), V(13)}) * v_clamp({((V(1) - v_p) * V(8))})));
            v_glyphs({v_it, formula([=](Arguments args49) mutable -> V {
                V v_i = args49[0];
                V v_g = args49[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                if(V(v_p <= v_st[v_j])){
                    return v_HIDE;
                }
                V v_q = v_clamp({((v_p - v_st[v_j]) / v_fd)});
                V v_fall = (((V(1) - (v_q * v_q)) * v_it[L"size"_k]) * V(2.4));
                return v_rigid({v_G, v_g, v_it, V(nullptr), record({{L"px"_k, v_B[L"cx"_k]}, {L"py"_k, v_B[L"cy"_k]}, {L"rot"_k, v_th}, {L"tx"_k, (v_vert ? v_fall : V(0))}, {L"ty"_k, (v_vert ? V(0) : (-v_fall))}, {L"a"_k, v_clamp({(v_q * V(5))})}})});
            })});
            return {};
        })}
    })});
    v_EN({L"kzTrampoline"_v, record({
        {L"name"_k, L"トランポリン"_v},
        {L"en"_k, L"Trampoline"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, v_WIN2},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_p = args50[2];
            V v_ctx = args50[3];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_vert = v_G[L"vert"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.5) : V(0));
            V v_fd = ((V(1) - v_sp) * V(0.4));
            V v_secs = v_ctx[L"inDur"_k];
            V v_A = ((v_it[L"size"_k] * V(0.3)) * v_clamp({((V(1) - v_p) * V(9))}));
            V v_st = list({});
            V v_pos = list({});
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                v_st.invoke(L"push"_k, {((V(v_n > V(1)) ? (v_j / (v_n - V(1))) : V(0)) * v_sp)});
                v_pos.invoke(L"push"_k, {(v_vert ? v_G[L"wb"_k][v_j][L"cy"_k] : v_G[L"wb"_k][v_j][L"cx"_k])});
            }
            v_glyphs({v_it, formula([=](Arguments args51) mutable -> V {
                V v_i = args51[0];
                V v_g = args51[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                if(V(v_p <= v_st[v_j])){
                    return v_HIDE;
                }
                V v_q = v_clamp({((v_p - v_st[v_j]) / v_fd)});
                V v_k = v_kOf({v_G, v_g, v_it});
                V item52 = v_gpos({v_g, v_it});
                V v_gx = item52[0u];
                V v_gy = item52[1u];
                V v_x = ((v_vert ? v_gy : v_gx) / v_k);
                V v_w = V(0);
                for(V v_j2 = V(0); V(v_j2 < v_n); (v_j2++)){
                    verifyBudget();
                    V v_d = V(std::abs(((v_x - v_pos[v_j2])).number()));
                    V v_t = ((((v_p - v_st[v_j2]) - v_fd) * v_secs) - (v_d / V(28)));
                    if(V(v_t > V(0))){
                        (v_w += (V(std::exp((((-v_d) * V(0.28))).number())) * v_kick({v_t, V(6), V(19)})));
                    }
                }
                V v_fly = (V(v_q < V(0.55)) ? v_lerp({V(2.4), (-V(0.75)), v_E[L"outQuad"_k]({(v_q / V(0.55))})}) : ((-V(0.75)) * (V(1) - V(std::pow((((v_q - V(0.55)) / V(0.45))).number(), (V(2)).number())))));
                V v_v = ((v_fly * v_it[L"size"_k]) + (v_A * v_w));
                V v_al = v_clamp({(v_q * V(5))});
                V v_st2 = (V(1) + (V(0.22) * (V(v_q < V(1)) ? V(std::sin(((v_PI * v_q)).number())) : V(0))));
                return (v_vert ? record({{L"dx"_k, (-v_v)}, {L"sx"_k, v_st2}, {L"a"_k, v_al}}) : record({{L"dy"_k, v_v}, {L"sy"_k, v_st2}, {L"a"_k, v_al}}));
            })});
            return {};
        })}
    })});
    v_EN({L"kzOverrun"_v, record({
        {L"name"_k, L"行き過ぎ戻り"_v},
        {L"en"_k, L"Overrun"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, v_WIN2},
        {L"apply"_k, formula([=](Arguments args53) mutable -> V {
            V v_env = args53[0];
            V v_it = args53[1];
            V v_p = args53[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_vert = v_G[L"vert"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.48) : V(0));
            V v_D = ((v_vert ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.55));
            V v_O = (v_it[L"size"_k] * V(0.95));
            V v_T = V(0.55);
            v_glyphs({v_it, formula([=](Arguments args54) mutable -> V {
                V v_i = args54[0];
                V v_g = args54[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_a;
                V v_lean;
                V v_st = V(1);
                if(V(v_q < v_T)){
                    V v_t = (v_q / v_T);
                    (v_a = v_lerp({v_D, (-v_O), v_E[L"outQuad"_k]({v_t})}));
                    (v_lean = v_lerp({V(17), (-V(21)), (v_t * v_t)}));
                    (v_st = (V(1) + ((V(0.4) * (V(1) - v_t)) * (V(1) - v_t))));
                }else{
                    V v_t = ((v_q - v_T) / (V(1) - v_T));
                    (v_a = ((-v_O) * (V(1) - v_E[L"inOutCubic"_k]({v_t}))));
                    (v_lean = ((((-V(21)) * (V(1) - v_t)) * (V(1) - v_t)) + ((V(7) * V(std::sin(((v_PI * v_t)).number()))) * (V(1) - v_t))));
                }
                V v_al = v_clamp({(v_q * V(9))});
                return v_rigid({v_G, v_g, v_it, v_G[L"wb"_k][v_j], (v_vert ? record({{L"ty"_k, v_a}, {L"sy"_k, v_st}, {L"rot"_k, ((-v_lean) * V(0.3))}, {L"a"_k, v_al}}) : record({{L"tx"_k, v_a}, {L"sx"_k, v_st}, {L"skew"_k, v_lean}, {L"a"_k, v_al}}))});
            })});
            return {};
        })}
    })});
    v_EN({L"kzBowSnap"_v, record({
        {L"name"_k, L"弓なり戻り"_v},
        {L"en"_k, L"Bow Release"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, v_WIN},
        {L"apply"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V v_it = args55[1];
            V v_p = args55[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_vert = v_G[L"vert"_k];
            V v_B = v_G[L"box"_k];
            V v_half = (v_axis({v_G})[V(1)] / V(2));
            V v_sg = v_sideOf({v_env, v_it, V(823)});
            V v_A = ((minimum({(v_it[L"size"_k] * V(1.5)), ((v_vert ? v_env[L"W"_k] : v_env[L"H"_k]) * V(0.2))}) * v_sg) * v_spring1({((v_p - V(0.14)) / V(0.86)), V(2.1), V(3.2)}));
            v_glyphs({v_it, formula([=](Arguments args56) mutable -> V {
                V v_i = args56[0];
                V v_g = args56[1];
                if(V(v_G[L"map"_k][v_i] < V(0))){
                    return V(nullptr);
                }
                V v_k = v_kOf({v_G, v_g, v_it});
                V item57 = v_gpos({v_g, v_it});
                V v_gx = item57[0u];
                V v_gy = item57[1u];
                V v_u = v_clamp({((v_vert ? ((v_gy / v_k) - v_B[L"cy"_k]) : ((v_gx / v_k) - v_B[L"cx"_k])) / v_half), (-V(1)), V(1)});
                V v_al = v_clamp({(((v_p * V(1.8)) - (V(std::abs((v_u).number())) * V(0.22))) * V(8))});
                if(V(v_al <= V(0))){
                    return v_HIDE;
                }
                V v_d = (v_A * (V(1) - (v_u * v_u)));
                V v_sl = (V(std::atan(((((V(2) * v_u) * v_A) / (v_half * v_k))).number())) / v_DEG);
                return (v_vert ? record({{L"dx"_k, v_d}, {L"rot"_k, v_sl}, {L"a"_k, v_al}}) : record({{L"dy"_k, (-v_d)}, {L"rot"_k, v_sl}, {L"a"_k, v_al}}));
            })});
            return {};
        })}
    })});
    V v_OUT = formula([=](Arguments args58) mutable -> V {
        V v_dur = args58[0];
        return v_clamp({(v_dur * V(0.32)), V(0.3), V(0.75)});
    });
    V v_OUT2 = formula([=](Arguments args59) mutable -> V {
        V v_dur = args59[0];
        return v_clamp({(v_dur * V(0.38)), V(0.36), V(0.9)});
    });
    v_EX({L"kzBatAway"_v, record({
        {L"name"_k, L"打ち飛ばし"_v},
        {L"en"_k, L"Batted Away"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"scatter"_v},
        {L"outDur"_k, v_OUT},
        {L"apply"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_it = args60[1];
            V v_p = args60[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_B = v_G[L"box"_k];
            V v_sg = v_sideOf({v_env, v_it, V(831)});
            V v_T = V(0.16);
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_o;
            if(V(v_p < v_T)){
                V v_bl = v_bellK({(v_p / v_T)});
                (v_o = record({{L"px"_k, v_B[L"cx"_k]}, {L"py"_k, v_B[L"cy"_k]}, {L"sx"_k, (V(1) - (V(0.16) * v_bl))}, {L"sy"_k, (V(1) + (V(0.1) * v_bl))}, {L"tx"_k, (((v_sg * v_it[L"size"_k]) * V(0.14)) * v_bl)}, {L"color"_k, (V(v_p > (v_T * V(0.35))) ? v_acc : V(nullptr))}}));
            }else{
                V v_t = ((v_p - v_T) / (V(1) - v_T));
                V v_e = V(std::pow((v_t).number(), (V(0.85)).number()));
                (v_o = record({{L"px"_k, v_B[L"cx"_k]}, {L"py"_k, v_B[L"cy"_k]}, {L"tx"_k, (((v_sg * v_env[L"W"_k]) * V(1)) * v_e)}, {L"ty"_k, ((((-v_env[L"H"_k]) * V(0.55)) * v_e) + (((v_env[L"H"_k] * V(0.5)) * v_e) * v_e))}, {L"rot"_k, ((v_sg * V(230)) * v_e)}, {L"s"_k, (V(1) - (V(0.35) * v_e))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.72), V(1), v_t}))}}));
            }
            V v_gone = V(v_p >= V(0.999));
            v_glyphs({v_it, formula([=](Arguments args61) mutable -> V {
                V v_i = args61[0];
                V v_g = args61[1];
                return (V(v_G[L"map"_k][v_i] < V(0)) ? V(nullptr) : (v_gone ? v_HIDE : v_rigid({v_G, v_g, v_it, V(nullptr), v_o})));
            })});
            return {};
        })}
    })});
    v_EX({L"kzYankOut"_v, record({
        {L"name"_k, L"引っこ抜き"_v},
        {L"en"_k, L"Yanked Out"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"stretch"_v},
        {L"outDur"_k, v_OUT2},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_p = args62[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_vert = v_G[L"vert"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.55) : V(0));
            V v_d0 = v_sideOf({v_env, v_it, V(833)});
            V v_D = ((v_vert ? v_env[L"H"_k] : v_env[L"W"_k]) * V(1.1));
            v_glyphs({v_it, formula([=](Arguments args63) mutable -> V {
                V v_i = args63[0];
                V v_g = args63[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_r = ((v_n - V(1)) - v_j);
                V v_q = v_stg({v_p, v_r, v_n, v_sp});
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_sg = ((v_r % V(2)) ? (-v_d0) : v_d0);
                V v_piv = (v_vert ? record({{L"py"_k, (V(v_sg > V(0)) ? v_b[L"y0"_k] : v_b[L"y1"_k])}}) : record({{L"px"_k, (V(v_sg > V(0)) ? v_b[L"x0"_k] : v_b[L"x1"_k])}}));
                V v_st;
                V v_a = V(0);
                V v_al = V(1);
                if(V(v_q < V(0.4))){
                    (v_st = (V(1) + (V(0.55) * v_E[L"outCubic"_k]({(v_q / V(0.4))}))));
                }else{
                    V v_t = ((v_q - V(0.4)) / V(0.6));
                    (v_st = (V(1.55) + (V(0.9) * v_t)));
                    (v_a = (((v_sg * v_D) * V(1.2)) * V(std::pow((v_t).number(), (V(1.7)).number()))));
                    (v_al = (V(1) - root[L"smooth"_k]({V(0.7), V(1), v_t})));
                }
                return v_rigid({v_G, v_g, v_it, v_b, assign({v_piv, (v_vert ? record({{L"sy"_k, v_st}, {L"ty"_k, v_a}, {L"a"_k, v_al}}) : record({{L"sx"_k, v_st}, {L"tx"_k, v_a}, {L"a"_k, v_al}}))})});
            })});
            return {};
        })}
    })});
    v_EX({L"kzSwingFling"_v, record({
        {L"name"_k, L"振って放る"_v},
        {L"en"_k, L"Swing And Fling"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args64) mutable -> V {
            V v_dur = args64[0];
            return v_clamp({(v_dur * V(0.42)), V(0.45), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V v_it = args65[1];
            V v_p = args65[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_B = v_G[L"box"_k];
            V v_sg = v_sideOf({v_env, v_it, V(835)});
            V v_L = V(3.2);
            V v_T = V(0.66);
            V v_o;
            if(V(v_p < v_T)){
                V v_u = (v_p / v_T);
                (v_o = record({{L"px"_k, v_B[L"cx"_k]}, {L"py"_k, (v_B[L"y0"_k] - v_L)}, {L"rot"_k, (((v_sg * V(24)) * V(std::pow((v_u).number(), (V(1.3)).number()))) * V(std::sin((((v_TAU * V(1.5)) * v_u)).number())))}}));
            }else{
                V v_t = ((v_p - v_T) / (V(1) - v_T));
                V v_v0 = (V(6.5) * v_it[L"size"_k]);
                (v_o = record({{L"px"_k, v_B[L"cx"_k]}, {L"py"_k, v_B[L"cy"_k]}, {L"tx"_k, (v_sg * ((v_v0 * v_t) + ((maximum({V(0), ((v_env[L"W"_k] * V(1.15)) - v_v0)}) * v_t) * v_t)))}, {L"ty"_k, ((((-v_it[L"size"_k]) * V(1.6)) * v_t) + ((((v_env[L"H"_k] * V(0.45)) + (v_it[L"size"_k] * V(1.6))) * v_t) * v_t))}, {L"rot"_k, ((-v_sg) * ((V(116) * v_t) + ((V(70) * v_t) * v_t)))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.78), V(1), v_t}))}}));
            }
            V v_gone = V(v_p >= V(0.999));
            v_glyphs({v_it, formula([=](Arguments args66) mutable -> V {
                V v_i = args66[0];
                V v_g = args66[1];
                return (V(v_G[L"map"_k][v_i] < V(0)) ? V(nullptr) : (v_gone ? v_HIDE : v_rigid({v_G, v_g, v_it, V(nullptr), v_o})));
            })});
            return {};
        })}
    })});
    v_EX({L"kzCrouchDive"_v, record({
        {L"name"_k, L"屈んで飛び込む"_v},
        {L"en"_k, L"Crouch Dive"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"fall"_v},
        {L"outDur"_k, v_OUT2},
        {L"apply"_k, formula([=](Arguments args67) mutable -> V {
            V v_env = args67[0];
            V v_it = args67[1];
            V v_p = args67[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.4) : V(0));
            v_glyphs({v_it, formula([=](Arguments args68) mutable -> V {
                V v_i = args68[0];
                V v_g = args68[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_q = v_stg({v_p, v_j, v_n, v_sp});
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                V v_b = v_G[L"wb"_k][v_j];
                if(V(v_q < V(0.3))){
                    V v_c = v_E[L"outCubic"_k]({(v_q / V(0.3))});
                    return v_rigid({v_G, v_g, v_it, v_b, record({{L"py"_k, v_b[L"y1"_k]}, {L"sy"_k, (V(1) - (V(0.42) * v_c))}, {L"sx"_k, (V(1) + (V(0.31) * v_c))}})});
                }
                V v_t = ((v_q - V(0.3)) / V(0.7));
                V v_v = (V(7) * v_it[L"size"_k]);
                V v_acc = maximum({(V(17.5) * v_it[L"size"_k]), ((v_env[L"H"_k] * V(1.2)) + v_v)});
                V v_sy = (V(0.58) + (V(0.8) * v_E[L"outCubic"_k]({v_clamp({(v_t / V(0.12))})})));
                return v_rigid({v_G, v_g, v_it, v_b, record({{L"py"_k, v_b[L"y1"_k]}, {L"ty"_k, (((-v_v) * v_t) + ((v_acc * v_t) * v_t))}, {L"sy"_k, v_sy}, {L"sx"_k, (V(1) / V(std::sqrt((v_sy).number())))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.7), V(1), v_t}))}})});
            })});
            return {};
        })}
    })});
    v_EX({L"kzSlingAway"_v, record({
        {L"name"_k, L"引き絞り発射"_v},
        {L"en"_k, L"Sling Away"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"outDur"_k, v_OUT2},
        {L"apply"_k, formula([=](Arguments args69) mutable -> V {
            V v_env = args69[0];
            V v_it = args69[1];
            V v_p = args69[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_vert = v_G[L"vert"_k];
            V v_B = v_G[L"box"_k];
            V v_half = (v_axis({v_G})[V(1)] / V(2));
            V v_sg = v_sideOf({v_env, v_it, V(837)});
            V v_T = V(0.58);
            V v_A;
            V v_shoot = V(0);
            V v_st = V(1);
            V v_al = V(1);
            if(V(v_p < v_T)){
                V v_c = v_E[L"inOutSine"_k]({(v_p / v_T)});
                (v_A = (((v_it[L"size"_k] * V(1.25)) * v_c) * (V(1) + ((V(0.035) * V(std::sin(((v_p * V(90))).number()))) * v_c))));
            }else{
                V v_t = ((v_p - v_T) / (V(1) - v_T));
                (v_A = ((v_it[L"size"_k] * V(1.25)) * v_lerp({V(1), (-V(0.55)), v_E[L"outCubic"_k]({v_clamp({(v_t * V(3.5))})})})));
                (v_shoot = (((v_vert ? v_env[L"W"_k] : v_env[L"H"_k]) * V(1.3)) * V(std::pow((v_t).number(), (V(1.5)).number()))));
                (v_st = (V(1) + (V(0.5) * v_t)));
                (v_al = (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_t})));
            }
            V v_gone = V(v_p >= V(0.999));
            v_glyphs({v_it, formula([=](Arguments args70) mutable -> V {
                V v_i = args70[0];
                V v_g = args70[1];
                if(V(v_G[L"map"_k][v_i] < V(0))){
                    return V(nullptr);
                }
                if(v_gone){
                    return v_HIDE;
                }
                V v_k = v_kOf({v_G, v_g, v_it});
                V item71 = v_gpos({v_g, v_it});
                V v_gx = item71[0u];
                V v_gy = item71[1u];
                V v_u = v_clamp({((v_vert ? ((v_gy / v_k) - v_B[L"cy"_k]) : ((v_gx / v_k) - v_B[L"cx"_k])) / v_half), (-V(1)), V(1)});
                V v_d = (v_sg * ((v_A * (V(1) - (v_u * v_u))) - v_shoot));
                V v_sl = (V(std::atan(((((((-V(2)) * v_u) * v_sg) * v_A) / (v_half * v_k))).number())) / v_DEG);
                return (v_vert ? record({{L"dx"_k, (-v_d)}, {L"rot"_k, v_sl}, {L"sx"_k, v_st}, {L"a"_k, v_al}}) : record({{L"dy"_k, v_d}, {L"rot"_k, v_sl}, {L"sy"_k, v_st}, {L"a"_k, v_al}}));
            })});
            return {};
        })}
    })});
    v_EX({L"kzHammerDown"_v, record({
        {L"name"_k, L"打ち込み"_v},
        {L"en"_k, L"Hammered In"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args72) mutable -> V {
            V v_dur = args72[0];
            return v_clamp({(v_dur * V(0.42)), V(0.42), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V v_it = args73[1];
            V v_p = args73[2];
            V v_ctx = args73[3];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_sp = (V(v_n > V(1)) ? V(0.4) : V(0));
            V v_gap = ((V(1) - v_sp) / V(3.4));
            V v_secs = v_ctx[L"outDur"_k];
            V v_hit = formula([=](Arguments args74) mutable -> V {
                V v_j = args74[0];
                V v_m = args74[1];
                return ((((V(v_n > V(1)) ? (v_j / (v_n - V(1))) : V(0)) * v_sp) + (v_m * v_gap)) + V(0.02));
            });
            V v_depth = list({});
            V v_jolt = V(0);
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                V v_d = V(0);
                for(V v_m = V(0); V(v_m < V(3)); (v_m++)){
                    verifyBudget();
                    (v_d += v_E[L"outExpo"_k]({v_clamp({((v_p - v_hit({v_j, v_m})) / V(0.07))})}));
                    if(V(v_j < V(12))){
                        (v_jolt += V(std::abs((v_kick({((v_p - v_hit({v_j, v_m})) * v_secs), V(13), V(38)})).number())));
                    }
                }
                v_depth.invoke(L"push"_k, {(v_d / V(3))});
            }
            (v_jolt = ((minimum({V(1.2), v_jolt}) * v_it[L"size"_k]) * V(0.07)));
            v_glyphs({v_it, formula([=](Arguments args75) mutable -> V {
                V v_i = args75[0];
                V v_g = args75[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_d = v_depth[v_j];
                if(V(v_d >= V(0.999))){
                    return v_HIDE;
                }
                if(V(v_d <= V(0))){
                    return (V(v_jolt > V(0.3)) ? record({{L"dy"_k, (-v_jolt)}}) : V(nullptr));
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V v_gy = v_gpos({v_g, v_it})[V(1)];
                V v_ty = (((v_d * (v_b[L"y1"_k] - v_b[L"y0"_k])) * v_k) * V(1.06));
                V v_floor = ((v_b[L"y1"_k] * v_k) + (v_it[L"size"_k] * V(0.06)));
                V v_c1 = ((v_floor - (v_gy + v_ty)) / maximum({V(1), v_g[L"h"_k]}));
                if(V(v_c1 <= (-V(0.6)))){
                    return v_HIDE;
                }
                return record({{L"dy"_k, v_ty}, {L"clipY"_k, list({(-V(0.95)), minimum({V(0.95), v_c1})})}});
            })});
            return {};
        })}
    })});
    v_EX({L"kzCrashApart"_v, record({
        {L"name"_k, L"激突して散る"_v},
        {L"en"_k, L"Crash Apart"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"scatter"_v},
        {L"outDur"_k, v_OUT2},
        {L"apply"_k, formula([=](Arguments args76) mutable -> V {
            V v_env = args76[0];
            V v_it = args76[1];
            V v_p = args76[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_n = v_G[L"nW"_k];
            V v_B = v_G[L"box"_k];
            V v_T = V(0.36);
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_sd = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_far = (maximum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.8));
            V v_gone = V(v_p >= V(0.999));
            v_glyphs({v_it, formula([=](Arguments args77) mutable -> V {
                V v_i = args77[0];
                V v_g = args77[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                if(v_gone){
                    return v_HIDE;
                }
                V v_b = v_G[L"wb"_k][v_j];
                V v_k = v_kOf({v_G, v_g, v_it});
                V v_hx = (((v_B[L"cx"_k] - v_b[L"cx"_k]) * v_k) * V(0.8));
                V v_hy = (((v_B[L"cy"_k] - v_b[L"cy"_k]) * v_k) * V(0.8));
                if(V(v_p < v_T)){
                    V v_c = v_E[L"inCubic"_k]({(v_p / v_T)});
                    return v_rigid({v_G, v_g, v_it, v_b, record({{L"tx"_k, (v_hx * v_c)}, {L"ty"_k, (v_hy * v_c)}, {L"s"_k, (V(1) - (V(0.12) * v_c))}})});
                }
                V v_t = ((v_p - v_T) / (V(1) - v_T));
                V v_e = v_E[L"outCubic"_k]({v_t});
                V v_tw = ((v_j % V(2)) ? V(1) : (-V(1)));
                V v_ang = (V(v_n > V(1)) ? (V(std::atan2(((v_b[L"cy"_k] - v_B[L"cy"_k])).number(), ((v_b[L"cx"_k] - v_B[L"cx"_k])).number())) + (v_tw * (V(0.45) + (V(0.5) * root[L"r"_k]({v_sd, v_j, V(3)}))))) : (v_TAU * root[L"r"_k]({v_sd, (v_it[L"mi"_k] | V(0)), V(5)})));
                return v_rigid({v_G, v_g, v_it, v_b, record({{L"tx"_k, (v_hx + ((V(std::cos((v_ang).number())) * v_far) * v_e))}, {L"ty"_k, (v_hy + ((V(std::sin((v_ang).number())) * v_far) * v_e))}, {L"rot"_k, ((v_tw * V(250)) * v_e)}, {L"s"_k, (V(0.88) + (V(0.3) * v_bellK({(v_t * V(2.5))})))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.55), V(1), v_t}))}, {L"color"_k, (V(v_t < V(0.16)) ? v_acc : V(nullptr))}})});
            })});
            return {};
        })}
    })});
    v_EX({L"kzPinchShoot"_v, record({
        {L"name"_k, L"細めて発射"_v},
        {L"en"_k, L"Pinch Shoot"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"outDur"_k, v_OUT},
        {L"apply"_k, formula([=](Arguments args78) mutable -> V {
            V v_env = args78[0];
            V v_it = args78[1];
            V v_p = args78[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_vert = v_G[L"vert"_k];
            V v_B = v_G[L"box"_k];
            V v_sg = v_sideOf({v_env, v_it, V(841)});
            V v_T = V(0.44);
            V v_c;
            V v_shoot = V(0);
            V v_lng;
            V v_al = V(1);
            if(V(v_p < v_T)){
                V v_t = (v_p / v_T);
                (v_c = (V(v_t < V(0.25)) ? ((-V(0.07)) * V(std::sin((((v_PI * v_t) / V(0.25))).number()))) : v_E[L"inOutCubic"_k]({((v_t - V(0.25)) / V(0.75))})));
                (v_lng = (V(1) + (V(0.3) * maximum({V(0), v_c}))));
            }else{
                V v_t = ((v_p - v_T) / (V(1) - v_T));
                (v_c = V(1));
                (v_shoot = (((v_vert ? v_env[L"W"_k] : v_env[L"H"_k]) * V(1.3)) * V(std::pow((v_t).number(), (V(1.6)).number()))));
                (v_lng = (V(1.3) + (V(1.7) * v_t)));
                (v_al = (V(1) - root[L"smooth"_k]({V(0.7), V(1), v_t})));
            }
            V v_thin = (V(1) - (V(0.93) * v_c));
            V v_gone = V(v_p >= V(0.999));
            v_glyphs({v_it, formula([=](Arguments args79) mutable -> V {
                V v_i = args79[0];
                V v_g = args79[1];
                if(V(v_G[L"map"_k][v_i] < V(0))){
                    return V(nullptr);
                }
                if(v_gone){
                    return v_HIDE;
                }
                V v_k = v_kOf({v_G, v_g, v_it});
                V item80 = v_gpos({v_g, v_it});
                V v_gx = item80[0u];
                V v_gy = item80[1u];
                return (v_vert ? record({{L"dy"_k, ((v_gy - (v_B[L"cy"_k] * v_k)) * (v_thin - V(1)))}, {L"sy"_k, v_thin}, {L"sx"_k, v_lng}, {L"dx"_k, (v_sg * v_shoot)}, {L"a"_k, v_al}}) : record({{L"dx"_k, ((v_gx - (v_B[L"cx"_k] * v_k)) * (v_thin - V(1)))}, {L"sx"_k, v_thin}, {L"sy"_k, v_lng}, {L"dy"_k, ((-v_sg) * v_shoot)}, {L"a"_k, v_al}}));
            })});
            return {};
        })}
    })});
    v_HO({L"kzSquashWave"_v, record({
        {L"name"_k, L"つぶれ波"_v},
        {L"en"_k, L"Squash Wave"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V v_it = args81[1];
            V v_amt = args81[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_vert = v_G[L"vert"_k];
            V v_M = (v_amt * (V(0.4) + v_mot({v_env})));
            if(V(v_M < V(0.01))){
                return V{};
            }
            V v_t = ([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]);
            V item82 = v_axis({v_G});
            V v_start = item82[0u];
            V v_len = item82[1u];
            V v_per = V(1.7);
            V v_fr = ((((v_t % v_per) + v_per) % v_per) / v_per);
            V v_xw = ((v_start - V(2)) + (v_fr * (v_len + V(4))));
            v_glyphs({v_it, formula([=](Arguments args83) mutable -> V {
                V v_i = args83[0];
                V v_g = args83[1];
                if(V(v_G[L"map"_k][v_i] < V(0))){
                    return V(nullptr);
                }
                V v_k = v_kOf({v_G, v_g, v_it});
                V item84 = v_gpos({v_g, v_it});
                V v_gx = item84[0u];
                V v_gy = item84[1u];
                V v_d = (((v_vert ? v_gy : v_gx) / v_k) - v_xw);
                V v_b0 = V(std::exp(((((-v_d) * v_d) / V(0.8))).number()));
                V v_b1 = (V(std::exp(((((-(v_d - V(1.5))) * (v_d - V(1.5))) / V(0.9))).number())) + V(std::exp(((((-(v_d + V(1.5))) * (v_d + V(1.5))) / V(0.9))).number())));
                V v_sy = ((V(1) - ((V(0.32) * v_M) * v_b0)) + ((V(0.1) * v_M) * v_b1));
                if(V(V(std::abs(((v_sy - V(1))).number())) < V(0.004))){
                    return V(nullptr);
                }
                return record({{L"sy"_k, v_sy}, {L"sx"_k, ((V(1) + ((V(0.2) * v_M) * v_b0)) - ((V(0.04) * v_M) * v_b1))}, {L"dy"_k, ((v_g[L"h"_k] * (V(1) - v_sy)) / V(2))}});
            })});
            return {};
        })}
    })});
    v_HO({L"kzInertiaSway"_v, record({
        {L"name"_k, L"慣性ゆれ"_v},
        {L"en"_k, L"Inertia Sway"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_it = args85[1];
            V v_amt = args85[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_vert = v_G[L"vert"_k];
            V v_M = (v_amt * (V(0.4) + v_mot({v_env})));
            if(V(v_M < V(0.01))){
                return V{};
            }
            V v_t = ([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]);
            V v_w = (v_TAU * V(0.42));
            V v_A = ((v_it[L"size"_k] * V(0.2)) * v_M);
            v_glyphs({v_it, formula([=](Arguments args86) mutable -> V {
                V v_i = args86[0];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_ph = (v_w * (v_t - (v_j * V(0.15))));
                V v_off = (v_A * V(std::sin((v_ph).number())));
                V v_v = V(std::cos((v_ph).number()));
                return (v_vert ? record({{L"dy"_k, v_off}, {L"rot"_k, ((V(3) * v_M) * v_v)}}) : record({{L"dx"_k, v_off}, {L"skew"_k, ((V(6.5) * v_M) * v_v)}}));
            })});
            return {};
        })}
    })});
    v_HO({L"kzDivingBoard"_v, record({
        {L"name"_k, L"飛び込み板"_v},
        {L"en"_k, L"Diving Board"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args87) mutable -> V {
            V v_env = args87[0];
            V v_it = args87[1];
            V v_amt = args87[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_vert = v_G[L"vert"_k];
            V v_M = (v_amt * (V(0.4) + v_mot({v_env})));
            V v_s0 = v_beatSince({v_env, V(1.15)});
            V v_A = ((((v_it[L"size"_k] * V(0.45)) * v_M) * V(std::exp((((-v_s0) * V(2.5))).number()))) * V(std::sin(((v_s0 * V(12.5))).number())));
            if(V(V(std::abs((v_A).number())) < V(0.25))){
                return V{};
            }
            V item88 = v_axis({v_G});
            V v_start = item88[0u];
            V v_len = item88[1u];
            V v_end = V(v_sideOf({v_env, v_it, V(851)}) > V(0));
            v_glyphs({v_it, formula([=](Arguments args89) mutable -> V {
                V v_i = args89[0];
                V v_g = args89[1];
                if(V(v_G[L"map"_k][v_i] < V(0))){
                    return V(nullptr);
                }
                V v_k = v_kOf({v_G, v_g, v_it});
                V item90 = v_gpos({v_g, v_it});
                V v_gx = item90[0u];
                V v_gy = item90[1u];
                V v_v = v_clamp({((((v_vert ? v_gy : v_gx) / v_k) - v_start) / v_len)});
                if(v_end){
                    (v_v = (V(1) - v_v));
                }
                V v_d = ((v_A * v_v) * v_v);
                V v_sl = (V(std::atan((((((V(2) * v_A) * v_v) / (v_len * v_k)) * (v_end ? (-V(1)) : V(1)))).number())) / v_DEG);
                return (v_vert ? record({{L"dx"_k, (-v_d)}, {L"rot"_k, v_sl}}) : record({{L"dy"_k, v_d}, {L"rot"_k, v_sl}}));
            })});
            return {};
        })}
    })});
    v_HO({L"kzSlinky"_v, record({
        {L"name"_k, L"疎密パルス"_v},
        {L"en"_k, L"Slinky Pulse"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args91) mutable -> V {
            V v_env = args91[0];
            V v_it = args91[1];
            V v_amt = args91[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_vert = v_G[L"vert"_k];
            V v_M = (v_amt * (V(0.4) + v_mot({v_env})));
            V v_s0 = v_beatSince({v_env, V(0.95)});
            V v_fr = (v_s0 / V(0.5));
            if(([&](V t)->V{return bool(t) ? t : V(v_fr > V(1.5));})(V(v_M < V(0.01)))){
                return V{};
            }
            V item92 = v_axis({v_G});
            V v_start = item92[0u];
            V v_len = item92[1u];
            V v_fwd = V((v_beatIdx({v_env, V(0.95)}) % V(2)) == V(0));
            V v_xp = (v_fwd ? ((v_start - V(1)) + (v_fr * (v_len + V(2)))) : (((v_start + v_len) + V(1)) - (v_fr * (v_len + V(2)))));
            V v_A = ((((v_it[L"size"_k] * V(0.3)) * v_M) * (v_fwd ? V(1) : (-V(1)))) * v_clamp({((V(1.5) - v_fr) * V(2.5))}));
            v_glyphs({v_it, formula([=](Arguments args93) mutable -> V {
                V v_i = args93[0];
                V v_g = args93[1];
                if(V(v_G[L"map"_k][v_i] < V(0))){
                    return V(nullptr);
                }
                V v_k = v_kOf({v_G, v_g, v_it});
                V item94 = v_gpos({v_g, v_it});
                V v_gx = item94[0u];
                V v_gy = item94[1u];
                V v_d = ((((v_vert ? v_gy : v_gx) / v_k) - v_xp) / V(1.25));
                V v_u = (v_A * V(std::exp((((-v_d) * v_d)).number())));
                if(V(V(std::abs((v_u).number())) < V(0.3))){
                    return V(nullptr);
                }
                return (v_vert ? record({{L"dy"_k, v_u}}) : record({{L"dx"_k, v_u}}));
            })});
            return {};
        })}
    })});
    v_HO({L"kzBeatSquat"_v, record({
        {L"name"_k, L"拍で屈伸"_v},
        {L"en"_k, L"Beat Squat"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args95) mutable -> V {
            V v_env = args95[0];
            V v_it = args95[1];
            V v_amt = args95[2];
            V v_G = v_wgeo({v_env, v_it});
            V v_M = (v_amt * (V(0.4) + v_mot({v_env})));
            V v_s0 = v_beatSince({v_env, V(0.6)});
            if(V(v_M < V(0.01))){
                return V{};
            }
            v_glyphs({v_it, formula([=](Arguments args96) mutable -> V {
                V v_i = args96[0];
                V v_g = args96[1];
                V v_j = v_G[L"map"_k][v_i];
                if(V(v_j < V(0))){
                    return V(nullptr);
                }
                V v_s = (v_s0 - (minimum({v_j, V(6)}) * V(0.045)));
                if(V(v_s < V(0))){
                    return V(nullptr);
                }
                V v_v = (((V(0.2) * v_M) * V(std::exp((((-v_s) * V(4.2))).number()))) * V(std::cos(((v_s * V(13))).number())));
                if(V(V(std::abs((v_v).number())) < V(0.003))){
                    return V(nullptr);
                }
                V v_b = v_G[L"wb"_k][v_j];
                return v_rigid({v_G, v_g, v_it, v_b, record({{L"py"_k, v_b[L"y1"_k]}, {L"sy"_k, (V(1) - v_v)}, {L"sx"_k, (V(1) + (v_v * V(0.5)))}})});
            })});
            return {};
        })}
    })});
    V v_ctr = formula([=](Arguments args97) mutable -> V {
        V v_a = args97[0];
        V v_b = args97[1];
        return root[L"contrast"_k]({v_a, v_b});
    });
    V v_firstOK = formula([=](Arguments args98) mutable -> V {
        V v_list = args98[0];
        V v_test = args98[1];
        V v_fb = args98[2];
        V sourceentry99 = v_list;
        for(V entry99 : sourceentry99.each()){
            verifyBudget();
            V v_c = entry99;
            if(([&](V t)->V{return bool(t) ? v_test({v_c}) : t;})(v_c)){
                return v_c;
            }
        }
        return v_fb;
    });
    V v_accentFor = formula([=](Arguments args100) mutable -> V {
        V v_sc = args100[0];
        V v_col = args100[1];
        V v_min = fallback(args100[2], V(1.6));
        return v_firstOK({list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}), formula([=](Arguments args101) mutable -> V {
            V v_c = args101[0];
            return ([&](V t)->V{return bool(t) ? V(v_ctr({v_c, v_sc[L"bg"_k]}) >= V(1.5)) : t;})(V(v_ctr({v_c, v_col}) >= v_min));
        }), root[L"fitContrast"_k]({v_sc[L"accent"_k], v_col, (v_min + V(0.3))})});
    });
    V v_alive = formula([=](Arguments args102) mutable -> V {
        V v_it = args102[0];
        V v_amin = fallback(args102[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    V v_colOf = formula([=](Arguments args103) mutable -> V {
        V v_env = args103[0];
        V v_it = args103[1];
        return ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"fg"_k];})(v_it[L"color"_k]);
    });
    V v_addPre = formula([=](Arguments args104) mutable -> V {
        V v_it = args104[0];
        V v_f = args104[1];
        V v_p = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_p ? formula([=](Arguments args105) mutable -> V {
            V v_e = args105[0];
            V v_i = args105[1];
            v_p({v_e, v_i});
            v_f({v_e, v_i});
            return {};
        }) : v_f));
        return {};
    });
    V v_inP = formula([=](Arguments args106) mutable -> V {
        V v_env = args106[0];
        V v_it = args106[1];
        V v_d = args106[2];
        V v_len = args106[3];
        return v_clamp({(((v_env[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k])) - v_d) / v_len)});
    });
    V v_inPieces = formula([=](Arguments args107) mutable -> V {
        V v_env = args107[0];
        V v_it = args107[1];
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
    V v_bare = formula([=](Arguments args108) mutable -> V {
        V v_i = args108[0];
        V v_extra = args108[1];
        return assign({record(), v_i, record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"patternBg"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}, {L"strokeDash"_k, V(nullptr)}, {L"strokeUnder"_k, V(false)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"clip"_k, V(nullptr)}, {L"clipY"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"blend"_k, V(nullptr)}, {L"_lay"_k, V(nullptr)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)});
    });
    V v_masked = formula([=](Arguments args109) mutable -> V {
        V v_i = args109[0];
        return V(!V(!([&](V t)->V{return bool(t) ? t : v_i[L"vbands"_k];})(([&](V t)->V{return bool(t) ? t : v_i[L"bands"_k];})(([&](V t)->V{return bool(t) ? t : v_i[L"clipFn"_k];})(([&](V t)->V{return bool(t) ? t : v_i[L"clipY"_k];})(v_i[L"clip"_k]))))));
    });
    v_TREAT({L"kzSpeedShadow"_v, record({
        {L"name"_k, L"流線影"_v},
        {L"en"_k, L"Speed Shadow"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args110) mutable -> V {
            V v_rng = args110[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.36), V(0.52)})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"gap"_k, v_rng.invoke(L"range"_k, {V(0.17), V(0.21)})}});
        })},
        {L"apply"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V v_it = args111[1];
            V v_P = args111[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_tc = v_accentFor({v_env[L"sc"_k], v_colOf({v_env, v_it}), V(1.5)});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"n"_k]);
            v_addPre({v_it, formula([=](Arguments args112) mutable -> V {
                V v_e = args112[0];
                V v_i = args112[1];
                if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_e, v_i});})(([&](V t)->V{return bool(t) ? t : v_masked({v_i});})(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_i[L"dash"_k] < V(1)) : t;})(V((v_i[L"dash"_k]).present()));})(V(v_e[L"pass"_k] != L"main"_v))))){
                    return V{};
                }
                V v_q = (v_E[L"outCubic"_k]({v_inP({v_e, v_it, V(0.02), V(0.4)})}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                if(V(v_q < V(0.02))){
                    return V{};
                }
                V v_ctx = v_e[L"ctx"_k];
                V v_s = v_i[L"size"_k];
                V v_vert = V(!V(!v_i[L"vertical"_k]));
                V v_m = ([&](V t)->V{return bool(t) ? t : root[L"measure"_k]({v_i});})(v_i[L"_m"_k]);
                V v_L = ((v_s * ([&](V t)->V{return bool(t) ? t : V(0.44);})(v_P[L"d"_k])) * v_q);
                V v_th = (v_s * V(0.07));
                V v_gp = (v_s * ([&](V t)->V{return bool(t) ? t : V(0.19);})(v_P[L"gap"_k]));
                V v_ca = V(std::cos(((([&](V t)->V{return bool(t) ? t : V(0);})(v_i[L"rot"_k]) * v_DEG)).number()));
                V v_sa = V(std::sin(((([&](V t)->V{return bool(t) ? t : V(0);})(v_i[L"rot"_k]) * v_DEG)).number()));
                V v_ex = ((v_m[L"w"_k] + v_L) + v_s);
                V v_ey = ((v_m[L"h"_k] + v_L) + v_s);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_i[L"x"_k], v_i[L"y"_k]});
                if(v_i[L"rot"_k]){
                    v_ctx.invoke(L"rotate"_k, {(v_i[L"rot"_k] * v_DEG)});
                }
                v_ctx.invoke(L"beginPath"_k);
                if(V(!v_vert)){
                    V v_c = V(0);
                    for(V v_y = ((-v_ey) + (v_gp * V(0.35))); ([&](V t)->V{return bool(t) ? V(v_c < V(200)) : t;})(V(v_y < v_ey)); ((v_y += v_gp), (v_c++))){
                        verifyBudget();
                        v_ctx.invoke(L"rect"_k, {(-v_ex), v_y, (v_ex * V(2)), v_th});
                    }
                }else{
                    V v_c = V(0);
                    for(V v_x = ((-v_ex) + (v_gp * V(0.35))); ([&](V t)->V{return bool(t) ? V(v_c < V(200)) : t;})(V(v_x < v_ex)); ((v_x += v_gp), (v_c++))){
                        verifyBudget();
                        v_ctx.invoke(L"rect"_k, {v_x, (-v_ey), v_th, (v_ey * V(2))});
                    }
                }
                if(v_i[L"rot"_k]){
                    v_ctx.invoke(L"rotate"_k, {((-v_i[L"rot"_k]) * v_DEG)});
                }
                v_ctx.invoke(L"translate"_k, {(-v_i[L"x"_k]), (-v_i[L"y"_k])});
                v_ctx.invoke(L"clip"_k);
                for(V v_c = v_n; V(v_c >= V(1)); (v_c--)){
                    verifyBudget();
                    V v_o = ((v_L * v_c) / v_n);
                    V v_dx = (v_vert ? (v_o * v_sa) : ((-v_o) * v_ca));
                    V v_dy = (v_vert ? ((-v_o) * v_ca) : ((-v_o) * v_sa));
                    root[L"drawItem"_k]({v_e, v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + v_dx)}, {L"y"_k, (v_i[L"y"_k] + v_dy)}, {L"color"_k, v_tc}, {L"stroke"_k, V(0)}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * (V(1) - ((V(0.7) * (v_c - V(1))) / maximum({V(1), (v_n - V(1))}))))}})})});
                }
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    })});
    v_TREAT({L"kzOnionSkin"_v, record({
        {L"name"_k, L"前コマ残し"_v},
        {L"en"_k, L"Onion Skin"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args113) mutable -> V {
            V v_rng = args113[0];
            return record({{L"r"_k, ([&]()->V{V before33696=v_rng.invoke(L"range"_k, {V(2.6), V(3.8)});return before33696 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(2), V(3)})})}});
        })},
        {L"apply"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V v_it = args114[1];
            V v_P = args114[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_tc = v_accentFor({v_env[L"sc"_k], v_colOf({v_env, v_it}), V(1.4)});
            V v_r0 = ([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"r"_k]);
            V v_f = formula([=](Arguments args115) mutable -> V {
                V v_i = args115[0];
                V v_e = args115[1];
                V v_amt = (v_E[L"outBack"_k]({v_inP({v_e, v_it, V(0.08), V(0.5)}), V(1.6)}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                if(V(v_amt <= V(0.01))){
                    (v_i.at(L"echo"_k) = V(nullptr));
                    return V{};
                }
                V v_m = ([&](V t)->V{return bool(t) ? t : root[L"measure"_k]({v_i});})(v_i[L"_m"_k]);
                V v_th = (((v_r0 * v_amt) * (V(0.9) + (V(0.1) * V(std::sin(((v_e[L"ltb"_k] * V(2.6))).number()))))) * v_DEG);
                V v_w = minimum({v_m[L"w"_k], (v_i[L"size"_k] * V(9))});
                V v_h = v_m[L"h"_k];
                (v_i.at(L"echo"_k) = record({{L"n"_k, ([&](V t)->V{return bool(t) ? t : V(2);})(v_P[L"n"_k])}, {L"rot"_k, (v_th / v_DEG)}, {L"dx"_k, ((v_th * v_h) / V(2))}, {L"dy"_k, (((-V(std::abs((v_th).number()))) * v_w) / V(2))}, {L"a"_k, V(0.85)}, {L"decay"_k, V(0.62)}, {L"outline"_k, V(true)}, {L"color"_k, v_tc}}));
                return {};
            });
            v_f({v_it, v_env});
            v_addPre({v_it, formula([=](Arguments args116) mutable -> V {
                V v_e = args116[0];
                V v_i = args116[1];
                return v_f({v_i, v_e});
            })});
            return {};
        })}
    })});
    V v_crCache = cache();
    v_TREAT({L"kzCrescendo"_v, record({
        {L"name"_k, L"加速組み"_v},
        {L"en"_k, L"Crescendo"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args117) mutable -> V {
            V v_rng = args117[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.34), V(0.46)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.22)})}});
        })},
        {L"apply"_k, formula([=](Arguments args118) mutable -> V {
            V v_env = args118[0];
            V v_it = args118[1];
            V v_P = args118[2];
            if(V(!v_alive({v_it, V(0.5)}))){
                return V{};
            }
            V v_kk = ([&](V t)->V{return bool(t) ? t : V(0.4);})(v_P[L"k"_k]);
            V v_key = list({v_it[L"text"_k], v_it[L"font"_k], ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]), ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"lead"_k]), (v_it[L"vertical"_k] ? V(1) : V(0)), ([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"align"_k]), v_kk, (v_P[L"rev"_k] ? V(1) : V(0)), (root[L"TYPESET"_k] ? V(1) : V(0))}).invoke(L"join"_k, {L"\u0002"_v});
            V v_R = v_crCache.invoke(L"get"_k, {v_key});
            if(V(!v_R)){
                V v_L1 = root[L"layoutText"_k]({assign({record(), v_it, record({{L"size"_k, V(1)}, {L"sx"_k, V(1)}, {L"sy"_k, V(1)}, {L"_lay"_k, V(nullptr)}, {L"_m"_k, V(nullptr)}})})});
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_lines = cache();
                v_L1.invoke(L"forEach"_k, {formula([&](Arguments args119) mutable -> V {
                    V v_g = args119[0];
                    V v_a = ([&](V t)->V{return bool(t) ? t : list({});})(v_lines.invoke(L"get"_k, {v_g[L"li"_k]}));
                    v_a.invoke(L"push"_k, {v_g});
                    v_lines.invoke(L"set"_k, {v_g[L"li"_k], v_a});
                    return {};
                })});
                V v_out = array(v_L1[L"length"_k]).invoke(L"fill"_k, {V(nullptr)});
                V sourceentry120 = v_lines.invoke(L"values"_k);
                for(V entry120 : sourceentry120.each()){
                    verifyBudget();
                    V v_Lg = entry120;
                    V v_m = v_Lg[L"length"_k];
                    if(V(v_m < V(2))){
                        continue;
                    }
                    V v_first = v_Lg[V(0)];
                    V v_last = v_Lg[(v_m - V(1))];
                    V v_a0 = (v_vert ? (v_first[L"y"_k] - (v_first[L"h"_k] / V(2))) : (v_first[L"x"_k] - (v_first[L"w"_k] / V(2))));
                    V v_a1 = (v_vert ? (v_last[L"y"_k] + (v_last[L"h"_k] / V(2))) : (v_last[L"x"_k] + (v_last[L"w"_k] / V(2))));
                    V v_old = (v_a1 - v_a0);
                    V v_sc0 = formula([=](Arguments args121) mutable -> V {
                        V v_q = args121[0];
                        V v_u = (v_q / (v_m - V(1)));
                        return v_lerp({(V(1) - (v_kk * V(0.55))), (V(1) + (v_kk * V(0.45))), (v_P[L"rev"_k] ? (V(1) - v_u) : v_u)});
                    });
                    V v_tot = V(0);
                    v_Lg.invoke(L"forEach"_k, {formula([&](Arguments args122) mutable -> V {
                        V v_g = args122[0];
                        V v_q = args122[1];
                        (v_tot += ((v_vert ? v_g[L"h"_k] : v_g[L"w"_k]) * v_sc0({v_q})));
                        return {};
                    })});
                    V v_gapSum = (v_old - v_Lg.invoke(L"reduce"_k, {formula([&](Arguments args123) mutable -> V {
                        V v_s = args123[0];
                        V v_g = args123[1];
                        return (v_s + (v_vert ? v_g[L"h"_k] : v_g[L"w"_k]));
                    }), V(0)}));
                    V v_norm = minimum({V(1), ((v_old - v_gapSum) / maximum({V(0.000001), v_tot}))});
                    V v_pos = V(0);
                    V v_np = list({});
                    v_Lg.invoke(L"forEach"_k, {formula([&](Arguments args124) mutable -> V {
                        V v_g = args124[0];
                        V v_q = args124[1];
                        V v_adv = (((v_vert ? v_g[L"h"_k] : v_g[L"w"_k]) * v_sc0({v_q})) * v_norm);
                        if(V(v_q > V(0))){
                            V v_pv = v_Lg[(v_q - V(1))];
                            (v_pos += (v_vert ? ((v_g[L"y"_k] - (v_g[L"h"_k] / V(2))) - (v_pv[L"y"_k] + (v_pv[L"h"_k] / V(2)))) : ((v_g[L"x"_k] - (v_g[L"w"_k] / V(2))) - (v_pv[L"x"_k] + (v_pv[L"w"_k] / V(2))))));
                        }
                        v_np.invoke(L"push"_k, {(v_pos + (v_adv / V(2)))});
                        (v_pos += v_adv);
                        return {};
                    })});
                    V v_start = (V(v_it[L"align"_k] == L"left"_v) ? v_a0 : (([&](V t)->V{return bool(t) ? V(!v_vert) : t;})(V(v_it[L"align"_k] == L"right"_v)) ? (v_a1 - v_pos) : (v_a0 + ((v_old - v_pos) / V(2)))));
                    v_Lg.invoke(L"forEach"_k, {formula([&](Arguments args125) mutable -> V {
                        V v_g = args125[0];
                        V v_q = args125[1];
                        V v_s = (v_sc0({v_q}) * v_norm);
                        V v_na = (v_start + v_np[v_q]);
                        (v_out.at(v_g[L"i"_k]) = (v_vert ? record({{L"dx"_k, V(0)}, {L"dy"_k, (v_na - v_g[L"y"_k])}, {L"s"_k, v_s}}) : record({{L"dx"_k, (v_na - v_g[L"x"_k])}, {L"dy"_k, ((V(1) - v_s) * V(0.36))}, {L"s"_k, v_s}})));
                        return {};
                    })});
                }
                (v_R = record({{L"out"_k, v_out}, {L"L1"_k, v_L1}}));
                if(V(v_crCache[L"size"_k] > V(300))){
                    v_crCache.invoke(L"clear"_k);
                }
                v_crCache.invoke(L"set"_k, {v_key, v_R});
            }
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args126) mutable -> V {
                V v_i = args126[0];
                V v_g = args126[1];
                V v_o = v_R[L"out"_k][v_i];
                if(V(!v_o)){
                    return V(nullptr);
                }
                V v_r = v_R[L"L1"_k][v_i];
                V v_k = (([&](V t)->V{return bool(t) ? V(v_r[L"w"_k] > V(0.000001)) : t;})(v_r) ? (v_g[L"w"_k] / v_r[L"w"_k]) : v_it[L"size"_k]);
                return record({{L"dx"_k, ((v_o[L"dx"_k] * v_k) * v_sx)}, {L"dy"_k, ((v_o[L"dy"_k] * v_k) * v_sy)}, {L"s"_k, v_o[L"s"_k]}});
            })});
            return {};
        })}
    })});
    v_TREAT({L"kzHopArc"_v, record({
        {L"name"_k, L"跳ね組み"_v},
        {L"en"_k, L"Hop Arcs"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args127) mutable -> V {
            V v_rng = args127[0];
            return record({{L"h"_k, v_rng.invoke(L"range"_k, {V(0.17), V(0.25)})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {V(9), V(14)})}});
        })},
        {L"apply"_k, formula([=](Arguments args128) mutable -> V {
            V v_env = args128[0];
            V v_it = args128[1];
            V v_P = args128[2];
            if(V(!v_alive({v_it, V(0.5)}))){
                return V{};
            }
            V v_G = v_wgeo({v_env, v_it});
            V v_vert = v_G[L"vert"_k];
            V v_hh = ([&](V t)->V{return bool(t) ? t : V(0.2);})(v_P[L"h"_k]);
            V v_tl = ([&](V t)->V{return bool(t) ? t : V(11);})(v_P[L"tilt"_k]);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args129) mutable -> V {
                V v_i = args129[0];
                V v_g = args129[1];
                V v_j = v_G[L"map"_k][v_i];
                if(([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_g[L"ch"_k]});})(V(v_j < V(0)))){
                    return V(nullptr);
                }
                V v_m = v_G[L"wb"_k][v_j][L"n"_k];
                if(V(v_m < V(2))){
                    return V(nullptr);
                }
                V v_u = (V(0.12) + ((V(0.76) * v_G[L"inW"_k][v_i]) / (v_m - V(1))));
                V v_k = v_kOf({v_G, v_g, v_it});
                V v_lift = ((((V(std::sin(((v_PI * v_u)).number())) - V(0.55)) * v_hh) * v_k) * minimum({V(1), (V(0.55) + (v_m * V(0.15)))}));
                V v_rot = ((-V(std::cos(((v_PI * v_u)).number()))) * v_tl);
                return (v_vert ? record({{L"dx"_k, v_lift}, {L"rot"_k, (v_rot * V(0.6))}}) : record({{L"dy"_k, (-v_lift)}, {L"rot"_k, (-v_rot)}}));
            })});
            return {};
        })}
    })});
    v_TREAT({L"kzStepShear"_v, record({
        {L"name"_k, L"段々斜体"_v},
        {L"en"_k, L"Stepped Lean"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args130) mutable -> V {
            V v_rng = args130[0];
            return record({{L"n"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(4), V(4), V(5)})})}, {L"d"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.075)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}});
        })},
        {L"apply"_k, formula([=](Arguments args131) mutable -> V {
            V v_env = args131[0];
            V v_it = args131[1];
            V v_P = args131[2];
            if(([&](V t)->V{return bool(t) ? t : v_inPieces({v_env, v_it});})(V(!v_alive({v_it, V(0.5)})))){
                return V{};
            }
            V v_n = ([&](V t)->V{return bool(t) ? t : V(4);})(v_P[L"n"_k]);
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_d = ([&](V t)->V{return bool(t) ? t : V(0.06);})(v_P[L"d"_k]);
            if(v_it[L"vertical"_k]){
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return record({{L"rot"_k, (V(5) * v_dir)}});
                })});
                return V{};
            }
            if(V(V(std::abs((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k])).number())) > V(0.5))){
                (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) - (V(9) * v_dir)));
                return V{};
            }
            v_addPre({v_it, formula([=](Arguments args133) mutable -> V {
                V v_e = args133[0];
                V v_i = args133[1];
                if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_i[L"dash"_k] < V(1)) : t;})(V((v_i[L"dash"_k]).present()));})(([&](V t)->V{return bool(t) ? t : V(V(std::abs((([&](V t)->V{return bool(t) ? t : V(0);})(v_i[L"rot"_k])).number())) > V(0.5));})(v_masked({v_i})))){
                    return V{};
                }
                V v_q = (v_E[L"outBack"_k]({v_inP({v_e, v_it, V(0.05), V(0.4)}), V(1.8)}) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                if(V(V(std::abs((v_q).number())) < V(0.02))){
                    return V{};
                }
                V v_lines = string(v_i[L"text"_k]).invoke(L"split"_k, {L"\n"_v})[L"length"_k];
                V v_lead = ((([&](V t)->V{return bool(t) ? t : V(1.3);})(v_i[L"lead"_k]) * v_i[L"size"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]));
                V v_bands = list({});
                for(V v_li = V(0); V(v_li < v_lines); (v_li++)){
                    verifyBudget();
                    V v_y0 = ((v_i[L"y"_k] + ((v_li - ((v_lines - V(1)) / V(2))) * v_lead)) - (v_lead / V(2)));
                    for(V v_b = V(0); V(v_b < v_n); (v_b++)){
                        verifyBudget();
                        v_bands.invoke(L"push"_k, {list({(v_y0 + ((v_b * v_lead) / v_n)), (v_y0 + (((v_b + V(1)) * v_lead) / v_n)), ((((v_dir * v_d) * v_i[L"size"_k]) * v_q) * (((v_n - V(1)) / V(2)) - v_b))})});
                    }
                }
                (v_i.at(L"bands"_k) = v_bands);
                return {};
            })});
            return {};
        })}
    })});
    V v_KM = formula([=](Arguments args134) mutable -> V {
        V v_env = args134[0];
        return v_clamp({(([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]) * V(1.25)), V(0), V(1.25)});
    });
    V v_clockCache = cache();
    bindFormula(v_wordTimes, [=](Arguments args135) mutable -> V {
        V v_env = args135[0];
        V v_nMax = fallback(args135[1], V(6));
        V v_c = v_env[L"cut"_k];
        V v_v = v_clockCache.invoke(L"get"_k, {v_c});
        if(([&](V t)->V{return bool(t) ? V(v_v[L"nMax"_k] == v_nMax) : t;})(v_v)){
            return v_v[L"t"_k];
        }
        V v_n = maximum({V(1), minimum({v_nMax, ([&](V t)->V{return bool(t) ? t : V(1);})(([&](V t)->V{return bool(t) ? t : list({});})(v_c[L"words"_k])[L"length"_k])})});
        if(([&](V t)->V{return bool(t) ? V(v_c[L"dur"_k] > V(1.2)) : t;})(V(v_n < V(2)))){
            (v_n = V(2));
        }
        V v_dur = v_c[L"dur"_k];
        V v_last = maximum({V(0), minimum({(v_dur * V(0.5)), ((v_n - V(1)) * V(0.38))})});
        V v_t = list({});
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            v_t.invoke(L"push"_k, {(V(v_n > V(1)) ? ((v_last * v_i) / (v_n - V(1))) : V(0))});
        }
        V v_beats = ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"beats"_k] : t;})(v_env[L"plan"_k]));
        if(([&](V t)->V{return bool(t) ? V(v_n > V(1)) : t;})(v_beats[L"length"_k])){
            V v_pick = list({});
            V v_prev = V(0);
            V sourceentry136 = v_beats;
            for(V entry136 : sourceentry136.each()){
                verifyBudget();
                V v_b = entry136;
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
                (v_t = list({V(0)}).invoke(L"concat"_k, {v_pick}));
            }
        }
        v_clockCache.invoke(L"set"_k, {v_c, record({{L"nMax"_k, v_nMax}, {L"t"_k, v_t}})});
        return v_t;
    });
    v_CAM({L"kzRecoil"_v, record({
        {L"name"_k, L"被弾の反動"_v},
        {L"en"_k, L"Hit Recoil"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"strong"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args137) mutable -> V {
            V v_rng = args137[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0), v_TAU})}, {L"r"_k, ([&]()->V{V before40901=v_rng.invoke(L"range"_k, {V(2.4), V(3.5)});return before40901 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}});
        })},
        {L"get"_k, formula([=](Arguments args138) mutable -> V {
            V v_env = args138[0];
            V v_P = args138[1];
            V v_K = minimum({V(1), v_KM({v_env})});
            V v_lt = v_env[L"lt"_k];
            V v_ts = v_wordTimes({v_env});
            V v_ca = V(std::cos((([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"a"_k])).number()));
            V v_sa = V(std::sin((([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"a"_k])).number()));
            V v_x = V(0);
            V v_y = V(0);
            V v_rot = V(0);
            V v_z = V(0);
            for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(6)) : t;})(V(v_i < v_ts[L"length"_k])); (v_i++)){
                verifyBudget();
                V v_d = (v_lt - v_ts[v_i]);
                if(V(v_d < V(0))){
                    break;
                }
                V v_g = (V(v_i == V(0)) ? V(1) : V(0.36));
                V v_sg = ((v_i % V(2)) ? (-V(1)) : V(1));
                V v_r = (V(std::exp((((-v_d) * V(7.5))).number())) * V(std::cos(((v_d * V(19))).number())));
                (v_x += (((v_sg * v_ca) * v_g) * v_r));
                (v_y += (((v_sg * v_sa) * v_g) * v_r));
                (v_rot += (((v_sg * v_g) * V(std::exp((((-v_d) * V(6.5))).number()))) * V(std::cos(((v_d * V(15))).number()))));
                (v_z += (v_g * V(std::exp((((-v_d) * V(9))).number()))));
            }
            return record({{L"x"_k, (((v_clamp({v_x, (-V(1)), V(1)}) * v_env[L"W"_k]) * V(0.042)) * v_K)}, {L"y"_k, (((v_clamp({v_y, (-V(1)), V(1)}) * v_env[L"H"_k]) * V(0.036)) * v_K)}, {L"rot"_k, ((v_clamp({v_rot, (-V(1.2)), V(1.2)}) * ([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"r"_k])) * v_K)}, {L"s"_k, (V(1.03) + ((V(0.045) * v_K) * minimum({V(1), v_z})))}, {L"blur"_k, ((V(5) * v_K) * V(std::exp((((-v_lt) * V(14))).number())))}});
        })}
    })});
    v_CAM({L"kzKnockback"_v, record({
        {L"name"_k, L"ノックバック"_v},
        {L"en"_k, L"Knockback"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"strong"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args139) mutable -> V {
            V v_rng = args139[0];
            return record({{L"r"_k, v_rng.invoke(L"range"_k, {(-V(1.6)), V(1.6)})}, {L"z"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.075)})}});
        })},
        {L"get"_k, formula([=](Arguments args140) mutable -> V {
            V v_env = args140[0];
            V v_P = args140[1];
            V v_K = minimum({V(1), v_KM({v_env})});
            V v_lt = v_env[L"lt"_k];
            V v_a = V(0.07);
            V v_kb;
            if(V(v_lt < v_a)){
                (v_kb = v_E[L"outCubic"_k]({(v_lt / v_a)}));
            }else{
                V v_d = (v_lt - v_a);
                (v_kb = (V(std::exp((((-v_d) * V(6))).number())) * V(std::cos(((v_d * V(13.5))).number()))));
            }
            V v_drift = (V(0.02) * v_clamp({((v_lt - V(0.6)) / maximum({V(0.6), (v_env[L"cut"_k][L"dur"_k] - V(0.6))}))}));
            return record({{L"s"_k, ((V(1) - ((([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"z"_k]) * v_K) * v_kb)) + v_drift)}, {L"rot"_k, ((([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"r"_k]) * v_K) * v_kb)}, {L"blur"_k, (((V(6) * v_K) * maximum({V(0), v_kb})) * V(std::exp((((-v_lt) * V(9))).number())))}});
        })}
    })});
    v_CAM({L"kzWordNod"_v, record({
        {L"name"_k, L"語でうなずく"_v},
        {L"en"_k, L"Word Nod"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args141) mutable -> V {
            V v_rng = args141[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.018), V(0.026)})}, {L"up"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"get"_k, formula([=](Arguments args142) mutable -> V {
            V v_env = args142[0];
            V v_P = args142[1];
            V v_K = minimum({V(1), v_KM({v_env})});
            V v_lt = v_env[L"lt"_k];
            V v_ts = v_wordTimes({v_env});
            V v_nod = formula([=](Arguments args143) mutable -> V {
                V v_d = args143[0];
                return (V(v_d < V(0)) ? V(0) : (V(v_d < V(0.08)) ? v_E[L"outCubic"_k]({(v_d / V(0.08))}) : (V(std::exp((((-(v_d - V(0.08))) * V(8))).number())) * V(std::cos((((v_d - V(0.08)) * V(14))).number())))));
            });
            V v_v = V(0);
            for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(6)) : t;})(V(v_i < v_ts[L"length"_k])); (v_i++)){
                verifyBudget();
                (v_v += ((V(v_i == V(0)) ? V(0.6) : V(1)) * v_nod({(v_lt - v_ts[v_i])})));
            }
            if(([&](V t)->V{return bool(t) ? V(v_lt > (v_ts[(v_ts[L"length"_k] - V(1))] + V(0.4))) : t;})(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k]))){
                (v_v += (V(0.55) * v_nod({v_env[L"beat"_k][L"since"_k]})));
            }
            (v_v = v_clamp({v_v, (-V(1)), V(1.2)}));
            return record({{L"y"_k, (((((v_P[L"up"_k] ? (-V(1)) : V(1)) * v_env[L"H"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.022);})(v_P[L"a"_k])) * v_K) * v_v)}, {L"s"_k, (V(1.02) + ((V(0.02) * v_K) * maximum({V(0), v_v})))}, {L"sy"_k, (V(1) - ((V(0.012) * v_K) * v_v))}});
        })}
    })});
    v_CAM({L"kzSkidStop"_v, record({
        {L"name"_k, L"横滑り停止"_v},
        {L"en"_k, L"Skid Stop"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args144) mutable -> V {
            V v_rng = args144[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.05)})}});
        })},
        {L"get"_k, formula([=](Arguments args145) mutable -> V {
            V v_env = args145[0];
            V v_P = args145[1];
            V v_K = minimum({V(1), v_KM({v_env})});
            V v_lt = v_env[L"lt"_k];
            V v_T = V(0.46);
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_rem = (V(1) - v_E[L"outCubic"_k]({v_clamp({(v_lt / v_T)})}));
            V v_d = (v_lt - (v_T * V(0.8)));
            V v_back = (V(v_d > V(0)) ? (V(std::exp((((-v_d) * V(8))).number())) * V(std::sin(((v_d * V(19))).number()))) : V(0));
            return record({{L"x"_k, (((((-v_dir) * v_env[L"W"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.045);})(v_P[L"a"_k])) * v_K) * v_rem)}, {L"skx"_k, ((v_dir * v_K) * ((V(7) * V(std::pow((v_rem).number(), (V(0.7)).number()))) - (V(3) * v_back)))}, {L"sx"_k, (V(1) + ((V(0.04) * v_K) * v_rem))}, {L"s"_k, V(1.02)}, {L"blur"_k, (((V(4) * v_K) * v_rem) * v_rem)}});
        })}
    })});
    V v_isDark = formula([=](Arguments args146) mutable -> V {
        V v_c = args146[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_evS = formula([=](Arguments args147) mutable -> V {
        V v_ev = args147[0];
        return root[L"h"_k]({round((v_ev[L"t"_k] * V(1000))), V(6841)});
    });
    V v_amp1 = formula([=](Arguments args148) mutable -> V {
        V v_ev = args148[0];
        return v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_ev[L"amp"_k]), V(0.5), V(1.3)});
    });
    V v_pop = formula([=](Arguments args149) mutable -> V {
        V v_sc = args149[0];
        return ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}).invoke(L"find"_k, {formula([&](Arguments args150) mutable -> V {
            V v_c = args150[0];
            return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) > V(1.6)) : t;})(v_c);
        })}));
    });
    V v_bgFill = formula([=](Arguments args151) mutable -> V {
        V v_ctx = args151[0];
        V v_I = args151[1];
        (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
        v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_I[L"cw"_k], v_I[L"ch"_k]});
        return {};
    });
    V v_ring = formula([=](Arguments args152) mutable -> V {
        V v_q = args152[0];
        V v_turns = fallback(args152[1], V(1.5));
        V v_k = fallback(args152[2], V(3.2));
        return ((V(std::exp((((-v_k) * v_q)).number())) * V(std::cos((((v_q * v_TAU) * v_turns)).number()))) * (V(1) - v_q));
    });
    V v_FX = formula([=](Arguments args153) mutable -> V {
        V v_key = args153[0];
        V v_d = args153[1];
        return root[L"register"_k]({L"fx"_v, v_key, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args154) mutable -> V {
                V v_ctx = args154[0];
                V v_ev = args154[1];
                V v_k2 = args154[2];
                V v_I = args154[3];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup155{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_ctx, v_ev, v_clamp({(V(std::isfinite((v_k2).number())) ? v_k2 : V(1))}), v_I});
                }}
                return {};
            })}
        })}), v_P});
    });
    v_FX({L"kzEdgeHit"_v, record({
        {L"name"_k, L"端からの一撃"_v},
        {L"en"_k, L"Edge Hit"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args156) mutable -> V {
            V v_ctx = args156[0];
            V v_ev = args156[1];
            V v_k = args156[2];
            V v_I = args156[3];
            V item157 = v_I;
            V v_cw = item157[L"cw"_k];
            V v_ch = item157[L"ch"_k];
            V v_S = item157[L"S"_k];
            V v_sc = item157[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_M = minimum({v_cw, v_ch});
            V v_a = v_amp1({v_ev});
            V v_side = (root[L"h"_k]({v_s, V(1)}) % V(4));
            V v_u = (V(0.3) + (V(0.4) * root[L"r"_k]({v_s, V(2)})));
            V v_hx = (V(v_side == V(0)) ? V(0) : (V(v_side == V(1)) ? v_cw : (v_cw * v_u)));
            V v_hy = (V(v_side == V(2)) ? V(0) : (V(v_side == V(3)) ? v_ch : (v_ch * v_u)));
            V v_nx = (V(v_side == V(0)) ? V(1) : (V(v_side == V(1)) ? (-V(1)) : V(0)));
            V v_ny = (V(v_side == V(2)) ? V(1) : (V(v_side == V(3)) ? (-V(1)) : V(0)));
            V v_rec = ((((V(v_k < V(0.14)) ? v_E[L"outExpo"_k]({(v_k / V(0.14))}) : v_ring({((v_k - V(0.14)) / V(0.86))})) * v_M) * V(0.035)) * v_a);
            v_bgFill({v_ctx, v_I});
            v_ctx.invoke(L"drawImage"_k, {v_S, round((v_nx * v_rec)), round((v_ny * v_rec))});
            V v_g = (V(v_k < V(0.22)) ? v_E[L"outExpo"_k]({(v_k / V(0.22))}) : V(1));
            V v_out = v_E[L"outCubic"_k]({v_clamp({((v_k - V(0.18)) / V(0.82))})});
            V v_n = V(9);
            V v_base = V(std::atan2((v_ny).number(), (v_nx).number()));
            V v_pc = v_pop({v_sc});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_an = ((v_base + ((((v_i + V(0.5)) / v_n) - V(0.5)) * V(2.5))) + (root[L"rs"_k]({v_s, v_i, V(3)}) * V(0.08)));
                V v_len = (((v_M * root[L"rr"_k]({V(0.2), V(0.48), v_s, v_i, V(4)})) * v_a) * v_g);
                V v_r0 = ((v_M * V(0.03)) + ((v_len * V(1.1)) * v_out));
                V v_r1 = (v_r0 + (v_len * (V(1) - v_out)));
                V v_w = ((v_M * root[L"rr"_k]({V(0.012), V(0.028), v_s, v_i, V(5)})) * (V(1) - v_out));
                if(([&](V t)->V{return bool(t) ? t : V(v_w < V(0.4));})(V((v_r1 - v_r0) < V(1)))){
                    continue;
                }
                V v_c = V(std::cos((v_an).number()));
                V v_sn = V(std::sin((v_an).number()));
                (v_ctx.at(L"fillStyle"_k) = (V((v_i % V(3)) == V(1)) ? v_sc[L"fg"_k] : v_pc));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {((v_hx + (v_c * v_r0)) - (v_sn * v_w)), ((v_hy + (v_sn * v_r0)) + (v_c * v_w))});
                v_ctx.invoke(L"lineTo"_k, {((v_hx + (v_c * v_r0)) + (v_sn * v_w)), ((v_hy + (v_sn * v_r0)) - (v_c * v_w))});
                v_ctx.invoke(L"lineTo"_k, {(v_hx + (v_c * v_r1)), (v_hy + (v_sn * v_r1))});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
            }
            V v_fr = ((((v_M * V(0.06)) * v_a) * v_g) * (V(1) - v_out));
            if(V(v_fr > V(0.5))){
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"fg"_k]);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_hx, v_hy, v_fr, V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_FX({L"kzKnockSmear"_v, record({
        {L"name"_k, L"小突きスミア"_v},
        {L"en"_k, L"Knock Smear"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args158) mutable -> V {
            V v_ctx = args158[0];
            V v_ev = args158[1];
            V v_k = args158[2];
            V v_I = args158[3];
            V item159 = v_I;
            V v_cw = item159[L"cw"_k];
            V v_ch = item159[L"ch"_k];
            V v_S = item159[L"S"_k];
            V v_sc = item159[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_vert = (V(v_cw < v_ch) ? V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) : V(root[L"r"_k]({v_s, V(1)}) < V(0.2)));
            V v_dir = (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_L = (v_vert ? v_ch : v_cw);
            V v_v = (V(v_k < V(0.16)) ? v_E[L"outExpo"_k]({(v_k / V(0.16))}) : v_ring({((v_k - V(0.16)) / V(0.84)), V(1.5), V(2.6)}));
            V v_o = round(((((v_dir * v_L) * V(0.065)) * v_amp1({v_ev})) * v_v));
            if(V(V(std::abs((v_o).number())) < V(1))){
                return V{};
            }
            v_bgFill({v_ctx, v_I});
            v_ctx.invoke(L"drawImage"_k, {v_S, (v_vert ? V(0) : v_o), (v_vert ? v_o : V(0))});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_isDark({v_sc[L"bg"_k]}) ? L"lighten"_v : L"darken"_v));
            V v_n = V(6);
            for(V v_i = V(1); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_f = (v_i / v_n);
                V v_q = round((v_o * (V(1) - (v_f * V(1.6)))));
                (v_ctx.at(L"globalAlpha"_k) = (V(0.42) * (V(1) - v_f)));
                v_ctx.invoke(L"drawImage"_k, {v_S, (v_vert ? V(0) : v_q), (v_vert ? v_q : V(0))});
            }
            return {};
        })}
    })});
    v_FX({L"kzCardSlam"_v, record({
        {L"name"_k, L"浮かせて叩く"_v},
        {L"en"_k, L"Card Slam"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(10)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args160) mutable -> V {
            V v_ctx = args160[0];
            V v_ev = args160[1];
            V v_k = args160[2];
            V v_I = args160[3];
            V item161 = v_I;
            V v_cw = item161[L"cw"_k];
            V v_ch = item161[L"ch"_k];
            V v_S = item161[L"S"_k];
            V v_sc = item161[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_M = minimum({v_cw, v_ch});
            V v_a = v_amp1({v_ev});
            if(V(v_k >= V(0.68))){
                V v_q = ((v_k - V(0.68)) / V(0.32));
                V v_z = (V(1) + ((V(0.035) * v_a) * v_ring({v_q, V(1.5), V(3)})));
                if(V(V(std::abs(((v_z - V(1))).number())) < V(0.0015))){
                    return V{};
                }
                v_bgFill({v_ctx, v_I});
                v_ctx.invoke(L"drawImage"_k, {v_S, ((v_cw / V(2)) - ((v_cw * v_z) / V(2))), ((v_ch / V(2)) - ((v_ch * v_z) / V(2))), (v_cw * v_z), (v_ch * v_z)});
                return V{};
            }
            V v_lift = (V(v_k < V(0.28)) ? v_E[L"outBack"_k]({(v_k / V(0.28)), V(1.8)}) : (V(v_k < V(0.56)) ? V(1) : (V(1) - v_E[L"inCubic"_k]({((v_k - V(0.56)) / V(0.12))}))));
            if(V(v_lift < V(0.004))){
                return V{};
            }
            V v_z = (V(1) - ((V(0.11) * v_a) * v_lift));
            V v_d = (((v_M * V(0.035)) * v_a) * v_lift);
            V v_sg = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1)));
            v_bgFill({v_ctx, v_I});
            (v_ctx.at(L"fillStyle"_k) = L"#000"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.28) * v_clamp({v_lift})));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            v_ctx.invoke(L"translate"_k, {(v_cw / V(2)), (v_ch / V(2))});
            v_ctx.invoke(L"rotate"_k, {((((-V(1.6)) * v_sg) * v_lift) * v_DEG)});
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {((((-v_cw) * v_z) / V(2)) + (v_d * v_sg)), ((((-v_ch) * v_z) / V(2)) + v_d), (v_cw * v_z), (v_ch * v_z)});
            v_ctx.invoke(L"drawImage"_k, {v_S, (((-v_cw) * v_z) / V(2)), (((-v_ch) * v_z) / V(2)), (v_cw * v_z), (v_ch * v_z)});
            (v_ctx.at(L"strokeStyle"_k) = v_sc[L"fg"_k]);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.6) * v_clamp({v_lift})));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_M * V(0.003))}));
            v_ctx.invoke(L"strokeRect"_k, {(((-v_cw) * v_z) / V(2)), (((-v_ch) * v_z) / V(2)), (v_cw * v_z), (v_ch * v_z)});
            return {};
        })}
    })});
    v_FX({L"kzShockArcs"_v, record({
        {L"name"_k, L"衝撃の弧"_v},
        {L"en"_k, L"Shock Arcs"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args162) mutable -> V {
            V v_ctx = args162[0];
            V v_ev = args162[1];
            V v_k = args162[2];
            V v_I = args162[3];
            V item163 = v_I;
            V v_cw = item163[L"cw"_k];
            V v_ch = item163[L"ch"_k];
            V v_S = item163[L"S"_k];
            V v_sc = item163[L"sc"_k];
            V v_M = minimum({v_cw, v_ch});
            V v_a = v_amp1({v_ev});
            V v_vert = V(v_cw < (v_ch * V(0.9)));
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            V v_L = (v_vert ? v_ch : v_cw);
            V v_pu = (V(v_k < V(0.15)) ? v_E[L"outExpo"_k]({(v_k / V(0.15))}) : (V(1) - v_E[L"inOutCubic"_k]({((v_k - V(0.15)) / V(0.85))})));
            V v_st = (V(1) + ((V(0.035) * v_a) * v_pu));
            if(([&](V t)->V{return bool(t) ? V(v_st > V(1.002)) : t;})(v_S)){
                v_bgFill({v_ctx, v_I});
                if(v_vert){
                    v_ctx.invoke(L"drawImage"_k, {v_S, V(0), (v_cy - ((v_ch * v_st) / V(2))), v_cw, (v_ch * v_st)});
                }else{
                    v_ctx.invoke(L"drawImage"_k, {v_S, (v_cx - ((v_cw * v_st) / V(2))), V(0), (v_cw * v_st), v_ch});
                }
            }
            (v_ctx.at(L"strokeStyle"_k) = v_pop({v_sc}));
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                V v_q = v_clamp({((v_k - (v_i * V(0.11))) / V(0.7))});
                if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                    continue;
                }
                V v_R = (v_L * (V(0.2) + (V(0.28) * v_E[L"outCubic"_k]({v_q}))));
                V v_span = V(std::asin((minimum({V(0.95), ((v_M * V(0.36)) / v_R)})).number()));
                V v_lw = ((((v_M * V(0.024)) * (V(1) - v_q)) * v_a) * (V(1) - (v_i * V(0.22))));
                if(V(v_lw < V(0.5))){
                    continue;
                }
                (v_ctx.at(L"lineWidth"_k) = v_lw);
                (v_ctx.at(L"globalAlpha"_k) = (V(1) - (v_q * v_q)));
                V sourceentry164 = (v_vert ? list({(v_PI / V(2)), ((-v_PI) / V(2))}) : list({V(0), v_PI}));
                for(V entry164 : sourceentry164.each()){
                    verifyBudget();
                    V v_b = entry164;
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, (v_b - v_span), (v_b + v_span)});
                    v_ctx.invoke(L"stroke"_k);
                }
            }
            return {};
        })}
    })});
    v_FX({L"kzDustLanding"_v, record({
        {L"name"_k, L"着地の土煙"_v},
        {L"en"_k, L"Dust Landing"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(9)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args165) mutable -> V {
            V v_ctx = args165[0];
            V v_ev = args165[1];
            V v_k = args165[2];
            V v_I = args165[3];
            V item166 = v_I;
            V v_cw = item166[L"cw"_k];
            V v_ch = item166[L"ch"_k];
            V v_S = item166[L"S"_k];
            V v_sc = item166[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_M = minimum({v_cw, v_ch});
            V v_a = v_amp1({v_ev});
            V v_drop = (V(v_k < V(0.1)) ? v_E[L"outCubic"_k]({(v_k / V(0.1))}) : v_ring({((v_k - V(0.1)) / V(0.9)), V(1.75), V(3.5)}));
            V v_o = round((((v_M * V(0.028)) * v_a) * v_drop));
            if(v_o){
                v_bgFill({v_ctx, v_I});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_o});
            }
            V v_q = v_clamp({((v_k - V(0.05)) / V(0.95))});
            if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                return V{};
            }
            V v_e = v_E[L"outCubic"_k]({v_q});
            (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.45)}));
            V sourceentry167 = list({(-V(1)), V(1)});
            for(V entry167 : sourceentry167.each()){
                verifyBudget();
                V v_sd = entry167;
                for(V v_i = V(0); V(v_i < V(6)); (v_i++)){
                    verifyBudget();
                    V v_u = ((v_i + V(1)) / V(6));
                    V v_r = ((((v_M * (V(0.02) + (V(0.04) * root[L"r"_k]({v_s, v_i, (v_sd + V(2))})))) * (V(0.45) + (V(0.9) * v_e))) * (V(1) - (V(0.55) * v_q))) * v_a);
                    V v_x = ((v_cw / V(2)) + (v_sd * ((v_cw * V(0.06)) + (((v_cw * V(0.38)) * v_u) * v_e))));
                    V v_y = ((v_ch - (v_r * V(0.5))) - ((((v_M * V(0.07)) * v_u) * v_e) * root[L"r"_k]({v_s, v_i, V(7)})));
                    (v_ctx.at(L"globalAlpha"_k) = ((V(0.9) * (V(1) - v_q)) * (V(1) - (V(0.4) * v_u))));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                }
            }
            return {};
        })}
    })});
    v_FX({L"kzBulldoze"_v, record({
        {L"name"_k, L"押しのけバー"_v},
        {L"en"_k, L"Bulldoze"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args168) mutable -> V {
            V v_ctx = args168[0];
            V v_ev = args168[1];
            V v_k = args168[2];
            V v_I = args168[3];
            V item169 = v_I;
            V v_cw = item169[L"cw"_k];
            V v_ch = item169[L"ch"_k];
            V v_S = item169[L"S"_k];
            V v_sc = item169[L"sc"_k];
            if(([&](V t)->V{return bool(t) ? t : V(v_k >= V(1));})(([&](V t)->V{return bool(t) ? t : V(v_k <= V(0));})(V(!v_S)))){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_M = minimum({v_cw, v_ch});
            V v_vert = (V(v_cw < v_ch) ? V(root[L"r"_k]({v_s, V(1)}) < V(0.6)) : V(root[L"r"_k]({v_s, V(1)}) < V(0.15)));
            V v_rev = V(root[L"r"_k]({v_s, V(2)}) < V(0.5));
            V v_L = (v_vert ? v_ch : v_cw);
            V v_b = round((v_L * v_E[L"inOutSine"_k]({v_k})));
            V v_rest = (v_L - v_b);
            V v_bw = maximum({V(3), (((v_M * V(0.03)) * v_amp1({v_ev})) * V(std::sin(((v_PI * v_k)).number())))});
            if(V(v_rest < V(1))){
                return V{};
            }
            V v_at = (v_rev ? V(0) : v_b);
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            if(v_vert){
                v_ctx.invoke(L"fillRect"_k, {V(0), v_at, v_cw, v_rest});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_ch, V(0), v_at, v_cw, v_rest});
            }else{
                v_ctx.invoke(L"fillRect"_k, {v_at, V(0), v_rest, v_ch});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_ch, v_at, V(0), v_rest, v_ch});
            }
            V v_seam = (v_rev ? v_rest : v_b);
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            if(v_vert){
                v_ctx.invoke(L"fillRect"_k, {V(0), (v_seam - (v_bw / V(2))), v_cw, v_bw});
            }else{
                v_ctx.invoke(L"fillRect"_k, {(v_seam - (v_bw / V(2))), V(0), v_bw, v_ch});
            }
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"fg"_k]);
            (v_ctx.at(L"globalAlpha"_k) = V(0.8));
            V v_lw = maximum({V(1), (v_bw * V(0.16))});
            V v_lead = (v_rev ? ((v_seam - (v_bw / V(2))) - (v_lw * V(2))) : ((v_seam + (v_bw / V(2))) + v_lw));
            if(v_vert){
                v_ctx.invoke(L"fillRect"_k, {V(0), v_lead, v_cw, v_lw});
            }else{
                v_ctx.invoke(L"fillRect"_k, {v_lead, V(0), v_lw, v_ch});
            }
            return {};
        })}
    })});
    V v_minD = formula([=](Arguments args170) mutable -> V {
        V v_I = args170[0];
        return minimum({v_I[L"cw"_k], v_I[L"ch"_k]});
    });
    V v_tAcc = formula([=](Arguments args171) mutable -> V {
        V v_I = args171[0];
        V v_sc = v_I[L"sc"_k];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.6)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
    });
    V v_TR = formula([=](Arguments args172) mutable -> V {
        V v_k = args172[0];
        V v_d = args172[1];
        return root[L"register"_k]({L"trans"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args173) mutable -> V {
                V v_ctx = args173[0];
                V v_A = args173[1];
                V v_B = args173[2];
                V v_p = args173[3];
                V v_I = args173[4];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup174{[&](){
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
        })}), v_P});
    });
    v_TR({L"kzShoveOff"_v, record({
        {L"name"_k, L"突き飛ばし"_v},
        {L"en"_k, L"Shove Off"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.42)},
        {L"plan"_k, formula([=](Arguments args175) mutable -> V {
            V v_rng = args175[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"draw"_k, formula([=](Arguments args176) mutable -> V {
            V v_ctx = args176[0];
            V v_A = args176[1];
            V v_B = args176[2];
            V v_p = args176[3];
            V v_I = args176[4];
            V v_P = args176[5];
            V item177 = v_I;
            V v_cw = item177[L"cw"_k];
            V v_ch = item177[L"ch"_k];
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_vert = V(!V(!v_P[L"vert"_k]));
            V v_L = (v_vert ? v_ch : v_cw);
            V v_eB = v_E[L"outBack"_k]({v_p, V(1.5)});
            V v_eA = v_E[L"outCubic"_k]({v_clamp({(v_p * V(1.15))})});
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            V v_dA = ((((-v_dir) * v_L) * V(1.15)) * v_eA);
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {((v_cw / V(2)) + (v_vert ? (((v_cw * V(0.1)) * v_eA) * v_eA) : v_dA)), ((v_ch / V(2)) + (v_vert ? v_dA : (((v_ch * V(0.12)) * v_eA) * v_eA)))});
            v_ctx.invoke(L"rotate"_k, {((((-v_dir) * V(14)) * v_eA) * v_DEG)});
            v_ctx.invoke(L"drawImage"_k, {v_A, ((-v_cw) / V(2)), ((-v_ch) / V(2))});
            v_ctx.invoke(L"restore"_k);
            V v_dB = round(((v_dir * v_L) * (V(1) - v_eB)));
            v_ctx.invoke(L"drawImage"_k, {v_B, (v_vert ? V(0) : v_dB), (v_vert ? v_dB : V(0))});
            V v_lw = (maximum({V(2), (v_minD({v_I}) * V(0.012))}) * (V(1) - v_p));
            V v_edge = (V(v_dir > V(0)) ? (v_dB - v_lw) : (v_dB + v_L));
            (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({((V(1) - v_p) * V(1.4))}));
            if(v_vert){
                v_ctx.invoke(L"fillRect"_k, {V(0), v_edge, v_cw, v_lw});
            }else{
                v_ctx.invoke(L"fillRect"_k, {v_edge, V(0), v_lw, v_ch});
            }
            return {};
        })}
    })});
    v_TR({L"kzCrushDown"_v, record({
        {L"name"_k, L"押し潰し"_v},
        {L"en"_k, L"Crush Down"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.45)},
        {L"plan"_k, formula([=](Arguments args178) mutable -> V {
            V v_rng = args178[0];
            return record({{L"from"_k, v_rng.invoke(L"pick"_k, {list({L"top"_v, L"top"_v, L"left"_v, L"right"_v, L"bottom"_v})})}});
        })},
        {L"draw"_k, formula([=](Arguments args179) mutable -> V {
            V v_ctx = args179[0];
            V v_A = args179[1];
            V v_B = args179[2];
            V v_p = args179[3];
            V v_I = args179[4];
            V v_P = args179[5];
            V item180 = v_I;
            V v_cw = item180[L"cw"_k];
            V v_ch = item180[L"ch"_k];
            V v_from = ([&](V t)->V{return bool(t) ? t : L"top"_v;})(v_P[L"from"_k]);
            V v_hor = ([&](V t)->V{return bool(t) ? t : V(v_from == L"right"_v);})(V(v_from == L"left"_v));
            V v_L = (v_hor ? v_cw : v_ch);
            V v_tl = V(0.62);
            V v_f;
            if(V(v_p < v_tl)){
                V v_q = (v_p / v_tl);
                (v_f = (v_q * v_q));
            }else{
                V v_t = ((v_p - v_tl) / (V(1) - v_tl));
                (v_f = (V(1) - ((V(0.075) * V(std::abs((V(std::sin((((v_t * v_PI) * V(2))).number()))).number()))) * (V(1) - v_t))));
            }
            V v_d = round((v_L * v_f));
            V v_rest = (v_L - v_d);
            V v_lw = maximum({V(2), (v_minD({v_I}) * V(0.007))});
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            if(V(v_from == L"top"_v)){
                if(V(v_rest >= V(1))){
                    v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0), v_cw, v_ch, V(0), v_d, v_cw, v_rest});
                }
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), (v_d - v_ch)});
            }else{
                if(V(v_from == L"bottom"_v)){
                    if(V(v_rest >= V(1))){
                        v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0), v_cw, v_ch, V(0), V(0), v_cw, v_rest});
                    }
                    v_ctx.invoke(L"drawImage"_k, {v_B, V(0), v_rest});
                }else{
                    if(V(v_from == L"left"_v)){
                        if(V(v_rest >= V(1))){
                            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0), v_cw, v_ch, v_d, V(0), v_rest, v_ch});
                        }
                        v_ctx.invoke(L"drawImage"_k, {v_B, (v_d - v_cw), V(0)});
                    }else{
                        if(V(v_rest >= V(1))){
                            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0), v_cw, v_ch, V(0), V(0), v_rest, v_ch});
                        }
                        v_ctx.invoke(L"drawImage"_k, {v_B, v_rest, V(0)});
                    }
                }
            }
            (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({((V(1) - v_p) * V(3))}));
            V v_seam = (([&](V t)->V{return bool(t) ? t : V(v_from == L"left"_v);})(V(v_from == L"top"_v)) ? v_d : (v_rest - v_lw));
            if(v_hor){
                v_ctx.invoke(L"fillRect"_k, {v_seam, V(0), v_lw, v_ch});
            }else{
                v_ctx.invoke(L"fillRect"_k, {V(0), v_seam, v_cw, v_lw});
            }
            return {};
        })}
    })});
    v_TR({L"kzCarousel"_v, record({
        {L"name"_k, L"大回し"_v},
        {L"en"_k, L"Carousel"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args181) mutable -> V {
            V v_rng = args181[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"top"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args182) mutable -> V {
            V v_ctx = args182[0];
            V v_A = args182[1];
            V v_B = args182[2];
            V v_p = args182[3];
            V v_I = args182[4];
            V v_P = args182[5];
            V item183 = v_I;
            V v_cw = item183[L"cw"_k];
            V v_ch = item183[L"ch"_k];
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_R = (maximum({v_cw, v_ch}) * V(1.3));
            V v_px = (v_cw / V(2));
            V v_py = (v_P[L"top"_k] ? ((v_ch / V(2)) - v_R) : ((v_ch / V(2)) + v_R));
            V v_th = ((V(2) * V(std::atan((((v_cw / V(2)) / (v_R - (v_ch / V(2))))).number()))) * V(1.05));
            V v_e = (v_E[L"inOutCubic"_k]({v_clamp({(v_p / V(0.78))})}) + (V(0.035) * V(std::sin(((v_PI * v_clamp({((v_p - V(0.55)) / V(0.45))}))).number()))));
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            V v_put = formula([=](Arguments args184) mutable -> V {
                V v_C = args184[0];
                V v_ang = args184[1];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_px, v_py});
                v_ctx.invoke(L"rotate"_k, {v_ang});
                v_ctx.invoke(L"translate"_k, {(-v_px), (-v_py)});
                v_ctx.invoke(L"drawImage"_k, {v_C, V(0), V(0)});
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            v_put({v_A, (((-v_dir) * v_th) * v_e)});
            v_put({v_B, ((v_dir * v_th) * (V(1) - v_e))});
            return {};
        })}
    })});
}
}
