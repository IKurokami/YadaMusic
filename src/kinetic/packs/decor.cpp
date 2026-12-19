// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_decor
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_decor(V root){
    V v_nearBB=deferred();
    V v_cornerSpot=deferred();
    V v_stroke=deferred();
    V v_segs=deferred();
    V v_dots=deferred();
    V v_rects=deferred();
    V v_polys=deferred();
    V v_dash=deferred();
    V v_part=deferred();
    V v_lyricChar=deferred();
    V v_segDigit=deferred();
    V v_freeBand=deferred();
    V v_handLoop=deferred();
    V v_lentil=deferred();
    V v_E = root[L"E"_k];
    V v_PK = L"decor"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_U = formula([=](Arguments args1) mutable -> V {
        V v_env = args1[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) / V(1080));
    });
    V v_MG = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return round((minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.05)));
    });
    V v_monoF = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_bodyF = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_serifF = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return ([&](V t)->V{return bool(t) ? t : L"mincho"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"serif"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"serif"_k]));
    });
    V v_dark = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        return V(root[L"lum"_k]({v_env[L"sc"_k][L"bg"_k]}) < V(0.5));
    });
    V v_inE = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        V v_d = fallback(args7[1], V(0.4));
        V v_delay = fallback(args7[2], V(0));
        V v_ease = fallback(args7[3], v_E[L"outExpo"_k]);
        return v_ease({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_outE = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_L2 = formula([=](Arguments args9) mutable -> V {
        V v_a = args9[0];
        V v_b = args9[1];
        V v_t = args9[2];
        return list({(v_a[V(0)] + ((v_b[V(0)] - v_a[V(0)]) * v_t)), (v_a[V(1)] + ((v_b[V(1)] - v_a[V(1)]) * v_t))});
    });
    V v_colOf = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        V v_c = args10[1];
        V v_g = args10[2];
        return (V(v_env[L"pass"_k] == L"main"_v) ? v_c : (v_g ? v_env[L"passColor"_k] : V(nullptr)));
    });
    V v_FS = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        return maximum({V(12), (V(16) * v_U({v_env}))});
    });
    V v_BBC = cache();
    V v_getBB = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        V v_bb = args12[1];
        if(([&](V t)->V{return bool(t) ? V(v_bb[L"y1"_k] > v_bb[L"y0"_k]) : t;})(([&](V t)->V{return bool(t) ? V(v_bb[L"x1"_k] > v_bb[L"x0"_k]) : t;})(([&](V t)->V{return bool(t) ? V(std::isfinite(((((v_bb[L"x0"_k] + v_bb[L"x1"_k]) + v_bb[L"y0"_k]) + v_bb[L"y1"_k])).number())) : t;})(v_bb)))){
            V v_b = record({{L"x0"_k, maximum({v_bb[L"x0"_k], ((-v_env[L"W"_k]) * V(0.1))})}, {L"x1"_k, minimum({v_bb[L"x1"_k], (v_env[L"W"_k] * V(1.1))})}, {L"y0"_k, maximum({v_bb[L"y0"_k], ((-v_env[L"H"_k]) * V(0.1))})}, {L"y1"_k, minimum({v_bb[L"y1"_k], (v_env[L"H"_k] * V(1.1))})}, {L"boxes"_k, ([&](V t)->V{return bool(t) ? t : list({});})(v_bb[L"boxes"_k])}, {L"cx"_k, v_bb[L"cx"_k]}, {L"cy"_k, v_bb[L"cy"_k]}});
            if(V(v_b[L"x1"_k] <= v_b[L"x0"_k])){
                (v_b.at(L"x0"_k) = v_bb[L"x0"_k]);
                (v_b.at(L"x1"_k) = v_bb[L"x1"_k]);
            }
            if(V(v_b[L"y1"_k] <= v_b[L"y0"_k])){
                (v_b.at(L"y0"_k) = v_bb[L"y0"_k]);
                (v_b.at(L"y1"_k) = v_bb[L"y1"_k]);
            }
            if(v_env[L"cut"_k]){
                v_BBC.invoke(L"set"_k, {v_env[L"cut"_k], v_b});
            }
            return v_b;
        }
        V v_c = ([&](V t)->V{return bool(t) ? v_BBC.invoke(L"get"_k, {v_env[L"cut"_k]}) : t;})(v_env[L"cut"_k]);
        return ([&](V t)->V{return bool(t) ? t : assign({record({{L"boxes"_k, list({})}}), root[L"centerBB"_k]({v_env, V(nullptr)})});})(v_c);
    });
    V v_bw = formula([=](Arguments args13) mutable -> V {
        V v_bb = args13[0];
        return (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
    });
    V v_bh = formula([=](Arguments args14) mutable -> V {
        V v_bb = args14[0];
        return (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
    });
    V v_hitBB = formula([=](Arguments args15) mutable -> V {
        V v_x0 = args15[0];
        V v_y0 = args15[1];
        V v_x1 = args15[2];
        V v_y1 = args15[3];
        V v_bb = args15[4];
        V v_pad = fallback(args15[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    bindFormula(v_nearBB, [=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_bb = args16[1];
        V v_w = args16[2];
        V v_h = args16[3];
        V v_P = args16[4];
        V v_gap = args16[5];
        V item17 = v_env;
        V v_W = item17[L"W"_k];
        V v_H = item17[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.8));
        V v_sx0 = (v_P[L"right"_k] ? V(1) : (-V(1)));
        V v_sy0 = (v_P[L"low"_k] ? V(1) : (-V(1)));
        V v_order = (v_P[L"corner"_k] ? list({list({v_sx0, v_sy0}), list({(-v_sx0), v_sy0}), list({v_sx0, (-v_sy0)}), list({(-v_sx0), (-v_sy0)})}) : list({list({v_sx0, v_sy0}), list({v_sx0, (-v_sy0)}), list({(-v_sx0), v_sy0}), list({(-v_sx0), (-v_sy0)})}));
        V v_tries = list({});
        V sourceentry18 = v_order;
        for(V entry18 : sourceentry18.each()){
            verifyBudget();
            V item19 = entry18;
            V v_sx = item19[0u];
            V v_sy = item19[1u];
            V v_ax = (V(v_sx > V(0)) ? (v_bb[L"x1"_k] - v_w) : v_bb[L"x0"_k]);
            V v_ox = (V(v_sx > V(0)) ? (v_bb[L"x1"_k] + v_gap) : ((v_bb[L"x0"_k] - v_gap) - v_w));
            V v_ay = (V(v_sy > V(0)) ? (v_bb[L"y1"_k] + v_gap) : ((v_bb[L"y0"_k] - v_gap) - v_h));
            V v_iy = (V(v_sy > V(0)) ? (v_bb[L"y1"_k] - v_h) : v_bb[L"y0"_k]);
            if(((v_P[L"v"_k] | V(0)) % V(2))){
                v_tries.invoke(L"push"_k, {list({v_ox, v_iy, v_sx, v_sy}), list({v_ax, v_ay, v_sx, v_sy}), list({v_ox, v_ay, v_sx, v_sy})});
            }else{
                v_tries.invoke(L"push"_k, {list({v_ax, v_ay, v_sx, v_sy}), list({v_ox, v_iy, v_sx, v_sy}), list({v_ox, v_ay, v_sx, v_sy})});
            }
        }
        V sourceentry20 = v_tries;
        for(V entry20 : sourceentry20.each()){
            verifyBudget();
            V item21 = entry20;
            V v_x = item21[0u];
            V v_y = item21[1u];
            V v_sx = item21[2u];
            V v_sy = item21[3u];
            V v_X = root[L"clamp"_k]({v_x, v_m, maximum({v_m, ((v_W - v_m) - v_w)})});
            V v_Y = root[L"clamp"_k]({v_y, v_m, maximum({v_m, ((v_H - v_m) - v_h)})});
            if(V(!v_hitBB({v_X, v_Y, (v_X + v_w), (v_Y + v_h), v_bb, (v_gap * V(0.4))}))){
                return record({{L"x"_k, v_X}, {L"y"_k, v_Y}, {L"cx"_k, (v_X + (v_w / V(2)))}, {L"cy"_k, (v_Y + (v_h / V(2)))}, {L"ok"_k, V(true)}, {L"sx"_k, v_sx}, {L"sy"_k, v_sy}});
            }
        }
        return v_cornerSpot({v_env, v_bb, v_w, v_h, v_P});
    });
    bindFormula(v_cornerSpot, [=](Arguments args22) mutable -> V {
        V v_env = args22[0];
        V v_bb = args22[1];
        V v_w = args22[2];
        V v_h = args22[3];
        V v_P = args22[4];
        V v_mk = fallback(args22[5], V(1));
        V item23 = v_env;
        V v_W = item23[L"W"_k];
        V v_H = item23[L"H"_k];
        V v_m = (v_MG({v_env}) * v_mk);
        V v_sx0 = (v_P[L"right"_k] ? V(1) : (-V(1)));
        V v_sy0 = (v_P[L"low"_k] ? V(1) : (-V(1)));
        V v_order = list({list({v_sx0, v_sy0}), list({(-v_sx0), v_sy0}), list({v_sx0, (-v_sy0)}), list({(-v_sx0), (-v_sy0)})});
        V v_best = V(nullptr);
        V v_bestA = V(1000000000000000000);
        V sourceentry24 = v_order;
        for(V entry24 : sourceentry24.each()){
            verifyBudget();
            V item25 = entry24;
            V v_sx = item25[0u];
            V v_sy = item25[1u];
            V v_X = (V(v_sx > V(0)) ? ((v_W - v_m) - v_w) : v_m);
            V v_Y = (V(v_sy > V(0)) ? ((v_H - v_m) - v_h) : v_m);
            if(V(!v_hitBB({v_X, v_Y, (v_X + v_w), (v_Y + v_h), v_bb, V(8)}))){
                return record({{L"x"_k, v_X}, {L"y"_k, v_Y}, {L"cx"_k, (v_X + (v_w / V(2)))}, {L"cy"_k, (v_Y + (v_h / V(2)))}, {L"ok"_k, V(true)}, {L"sx"_k, v_sx}, {L"sy"_k, v_sy}});
            }
            V v_ov = (maximum({V(0), (minimum({(v_X + v_w), v_bb[L"x1"_k]}) - maximum({v_X, v_bb[L"x0"_k]}))}) * maximum({V(0), (minimum({(v_Y + v_h), v_bb[L"y1"_k]}) - maximum({v_Y, v_bb[L"y0"_k]}))}));
            if(V(v_ov < v_bestA)){
                (v_bestA = v_ov);
                (v_best = record({{L"x"_k, v_X}, {L"y"_k, v_Y}, {L"cx"_k, (v_X + (v_w / V(2)))}, {L"cy"_k, (v_Y + (v_h / V(2)))}, {L"ok"_k, V(false)}, {L"sx"_k, v_sx}, {L"sy"_k, v_sy}}));
            }
        }
        return v_best;
    });
    bindFormula(v_stroke, [=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        V v_pts = args26[1];
        V v_c = args26[2];
        V v_lw = args26[3];
        V v_a = fallback(args26[4], V(1));
        V v_g = fallback(args26[5], V(false));
        V v_o = args26[6];
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(v_pts[L"length"_k] < V(2));})(([&](V t)->V{return bool(t) ? t : V(!v_pts);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_k);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        (v_ctx.at(L"lineCap"_k) = ([&](V t)->V{return bool(t) ? t : L"butt"_v;})(([&](V t)->V{return bool(t) ? v_o[L"cap"_k] : t;})(v_o)));
        (v_ctx.at(L"lineJoin"_k) = ([&](V t)->V{return bool(t) ? t : L"miter"_v;})(([&](V t)->V{return bool(t) ? v_o[L"join"_k] : t;})(v_o)));
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
        for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            v_ctx.invoke(L"lineTo"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)]});
        }
        if(([&](V t)->V{return bool(t) ? v_o[L"close"_k] : t;})(v_o)){
            v_ctx.invoke(L"closePath"_k);
        }
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        (v_ctx.at(L"lineJoin"_k) = L"miter"_v);
        return {};
    });
    bindFormula(v_segs, [=](Arguments args27) mutable -> V {
        V v_env = args27[0];
        V v_list = args27[1];
        V v_c = args27[2];
        V v_lw = args27[3];
        V v_a = fallback(args27[4], V(1));
        V v_g = fallback(args27[5], V(false));
        V v_cap = args27[6];
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_k);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        (v_ctx.at(L"lineCap"_k) = ([&](V t)->V{return bool(t) ? t : L"butt"_v;})(v_cap));
        v_ctx.invoke(L"beginPath"_k);
        V sourceentry28 = v_list;
        for(V entry28 : sourceentry28.each()){
            verifyBudget();
            V v_s = entry28;
            v_ctx.invoke(L"moveTo"_k, {v_s[V(0)], v_s[V(1)]});
            v_ctx.invoke(L"lineTo"_k, {v_s[V(2)], v_s[V(3)]});
        }
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        return {};
    });
    bindFormula(v_dots, [=](Arguments args29) mutable -> V {
        V v_env = args29[0];
        V v_list = args29[1];
        V v_c = args29[2];
        V v_a = fallback(args29[3], V(1));
        V v_g = fallback(args29[4], V(false));
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_k);
        v_ctx.invoke(L"beginPath"_k);
        V sourceentry30 = v_list;
        for(V entry30 : sourceentry30.each()){
            verifyBudget();
            V v_d = entry30;
            if(V(v_d[V(2)] <= V(0.05))){
                continue;
            }
            v_ctx.invoke(L"moveTo"_k, {(v_d[V(0)] + v_d[V(2)]), v_d[V(1)]});
            v_ctx.invoke(L"arc"_k, {v_d[V(0)], v_d[V(1)], v_d[V(2)], V(0), v_TAU});
        }
        v_ctx.invoke(L"fill"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_rects, [=](Arguments args31) mutable -> V {
        V v_env = args31[0];
        V v_list = args31[1];
        V v_c = args31[2];
        V v_a = fallback(args31[3], V(1));
        V v_g = fallback(args31[4], V(false));
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_k);
        v_ctx.invoke(L"beginPath"_k);
        V sourceentry32 = v_list;
        for(V entry32 : sourceentry32.each()){
            verifyBudget();
            V v_r = entry32;
            if(([&](V t)->V{return bool(t) ? V(v_r[V(3)] > V(0)) : t;})(V(v_r[V(2)] > V(0)))){
                v_ctx.invoke(L"rect"_k, {v_r[V(0)], v_r[V(1)], v_r[V(2)], v_r[V(3)]});
            }
        }
        v_ctx.invoke(L"fill"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_polys, [=](Arguments args33) mutable -> V {
        V v_env = args33[0];
        V v_list = args33[1];
        V v_c = args33[2];
        V v_a = fallback(args33[3], V(1));
        V v_g = fallback(args33[4], V(false));
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_k);
        v_ctx.invoke(L"beginPath"_k);
        V sourceentry34 = v_list;
        for(V entry34 : sourceentry34.each()){
            verifyBudget();
            V v_pts = entry34;
            if(V(v_pts[L"length"_k] < V(3))){
                continue;
            }
            v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
            for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"lineTo"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)]});
            }
            v_ctx.invoke(L"closePath"_k);
        }
        v_ctx.invoke(L"fill"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_dash, [=](Arguments args35) mutable -> V {
        V v_env = args35[0];
        V v_x0 = args35[1];
        V v_y0 = args35[2];
        V v_x1 = args35[3];
        V v_y1 = args35[4];
        V v_on = args35[5];
        V v_off = args35[6];
        V v_c = args35[7];
        V v_lw = args35[8];
        V v_a = fallback(args35[9], V(1));
        V v_phase = fallback(args35[10], V(0));
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        V v_L = V(std::hypot(((v_x1 - v_x0)).number(), ((v_y1 - v_y0)).number()));
        if(V(v_L < V(1))){
            return V{};
        }
        V v_dx = ((v_x1 - v_x0) / v_L);
        V v_dy = ((v_y1 - v_y0) / v_L);
        V v_per = (v_on + v_off);
        V v_list = list({});
        V v_s = (-(((v_phase % v_per) + v_per) % v_per));
        for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_s < v_L) : t;})(V(v_i < V(600))); ((v_i++), (v_s += v_per))){
            verifyBudget();
            V v_a0 = maximum({V(0), v_s});
            V v_a1 = minimum({v_L, (v_s + v_on)});
            if(V(v_a1 > v_a0)){
                v_list.invoke(L"push"_k, {list({(v_x0 + (v_dx * v_a0)), (v_y0 + (v_dy * v_a0)), (v_x0 + (v_dx * v_a1)), (v_y0 + (v_dy * v_a1))})});
            }
        }
        v_segs({v_env, v_list, v_c, v_lw, v_a, V(false)});
        return {};
    });
    bindFormula(v_part, [=](Arguments args36) mutable -> V {
        V v_pts = args36[0];
        V v_e0 = args36[1];
        V v_e1 = args36[2];
        (v_e0 = root[L"clamp"_k]({v_e0}));
        (v_e1 = root[L"clamp"_k]({v_e1}));
        if(([&](V t)->V{return bool(t) ? t : V(v_pts[L"length"_k] < V(2));})(V(v_e1 <= v_e0))){
            return list({});
        }
        V v_d = list({V(0)});
        for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            v_d.invoke(L"push"_k, {(v_d[(v_i - V(1))] + V(std::hypot(((v_pts[v_i][V(0)] - v_pts[(v_i - V(1))][V(0)])).number(), ((v_pts[v_i][V(1)] - v_pts[(v_i - V(1))][V(1)])).number())))});
        }
        V v_L = v_d[(v_d[L"length"_k] - V(1))];
        if(V(v_L <= V(0))){
            return list({});
        }
        V v_A = (v_e0 * v_L);
        V v_B = (v_e1 * v_L);
        V v_at = formula([=](Arguments args37) mutable -> V {
            V v_s = args37[0];
            V v_i = V(1);
            while(([&](V t)->V{return bool(t) ? V(v_d[v_i] < v_s) : t;})(V(v_i < (v_d[L"length"_k] - V(1))))){
                verifyBudget();
                (v_i++);
            }
            V v_k = ((v_s - v_d[(v_i - V(1))]) / maximum({V(0.000001), (v_d[v_i] - v_d[(v_i - V(1))])}));
            return v_L2({v_pts[(v_i - V(1))], v_pts[v_i], root[L"clamp"_k]({v_k})});
        });
        V v_out = list({v_at({v_A})});
        for(V v_i = V(1); V(v_i < (v_pts[L"length"_k] - V(1))); (v_i++)){
            verifyBudget();
            if(([&](V t)->V{return bool(t) ? V(v_d[v_i] < v_B) : t;})(V(v_d[v_i] > v_A))){
                v_out.invoke(L"push"_k, {v_pts[v_i]});
            }
        }
        v_out.invoke(L"push"_k, {v_at({v_B})});
        return v_out;
    });
    V v_label = formula([=](Arguments args38) mutable -> V {
        V v_env = args38[0];
        V v_text = args38[1];
        V v_x = args38[2];
        V v_y = args38[3];
        V v_o = args38[4];
        return v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, string(v_text)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_FS({v_env})}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_env[L"sc"_k][L"sub"_k]}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.08)}, {L"ghost"_k, V(false)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_o)})});
    });
    V v_textW = formula([=](Arguments args39) mutable -> V {
        V v_text = args39[0];
        V v_font = args39[1];
        V v_size = args39[2];
        V v_track = fallback(args39[3], V(0.08));
        return root[L"measure"_k]({record({{L"text"_k, string(v_text)}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"track"_k, v_track}})})[L"w"_k];
    });
    V v_pad2 = formula([=](Arguments args40) mutable -> V {
        V v_n = args40[0];
        V v_k = fallback(args40[1], V(2));
        return string(maximum({V(0), V(std::floor((v_n).number()))})).invoke(L"padStart"_k, {v_k, L"0"_v});
    });
    bindFormula(v_lyricChar, [=](Arguments args41) mutable -> V {
        V v_env = args41[0];
        V v_salt = args41[1];
        V v_arr = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"lineText"_k];})(v_env[L"cut"_k][L"text"_k])))}).invoke(L"filter"_k, {formula([&](Arguments args42) mutable -> V {
            V v_c = args42[0];
            return ([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(v_c.invoke(L"trim"_k));
        })});
        if(V(!v_arr[L"length"_k])){
            return L""_v;
        }
        V v_kan = v_arr.invoke(L"filter"_k, {formula([&](Arguments args43) mutable -> V {
            V v_c = args43[0];
            return root[L"isKanji"_k]({v_c});
        })});
        V v_pool = (v_kan[L"length"_k] ? v_kan : v_arr.invoke(L"filter"_k, {formula([&](Arguments args44) mutable -> V {
            V v_c = args44[0];
            return ([&](V t)->V{return bool(t) ? t : root[L"isLatin"_k]({v_c});})(([&](V t)->V{return bool(t) ? t : root[L"isHira"_k]({v_c});})(root[L"isKata"_k]({v_c})));
        })}));
        V v_p = (v_pool[L"length"_k] ? v_pool : v_arr);
        return v_p[(root[L"h"_k]({v_env[L"cut"_k][L"seed"_k], (v_salt | V(0)), V(5)}) % v_p[L"length"_k])];
    });
    V v_star5 = formula([=](Arguments args45) mutable -> V {
        V v_cx = args45[0];
        V v_cy = args45[1];
        V v_R = args45[2];
        V v_r = args45[3];
        V v_rot = fallback(args45[4], (-V(90)));
        V v_o = list({});
        for(V v_i = V(0); V(v_i < V(10)); (v_i++)){
            verifyBudget();
            V v_a = ((v_rot + (v_i * V(36))) * v_DEG);
            V v_q = ((v_i % V(2)) ? v_r : v_R);
            v_o.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_q)), (v_cy + (V(std::sin((v_a).number())) * v_q))})});
        }
        return v_o;
    });
    V v_glint = formula([=](Arguments args46) mutable -> V {
        V v_cx = args46[0];
        V v_cy = args46[1];
        V v_R = args46[2];
        V v_w = args46[3];
        V v_rot = fallback(args46[4], V(0));
        V v_o = list({});
        V v_n = V(4);
        for(V v_i = V(0); V(v_i < (v_n * V(2))); (v_i++)){
            verifyBudget();
            V v_a = ((v_rot * v_DEG) + ((v_i * V(3.141592653589793)) / v_n));
            V v_q = ((v_i % V(2)) ? v_w : v_R);
            v_o.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_q)), (v_cy + (V(std::sin((v_a).number())) * v_q))})});
        }
        V v_out = list({});
        for(V v_i = V(0); V(v_i < v_o[L"length"_k]); (v_i++)){
            verifyBudget();
            v_out.invoke(L"push"_k, {v_o[v_i]});
            v_out.invoke(L"push"_k, {v_L2({v_L2({v_o[v_i], v_o[((v_i + V(1)) % v_o[L"length"_k])], V(0.5)}), list({v_cx, v_cy}), V(0.35)})});
        }
        return v_out;
    });
    V v_heart = formula([=](Arguments args47) mutable -> V {
        V v_cx = args47[0];
        V v_cy = args47[1];
        V v_s = args47[2];
        V v_o = list({});
        for(V v_i = V(0); V(v_i < V(28)); (v_i++)){
            verifyBudget();
            V v_t = ((v_i / V(28)) * v_TAU);
            V v_x = (V(16) * V(std::pow((V(std::sin((v_t).number()))).number(), (V(3)).number())));
            V v_y = ((((V(13) * V(std::cos((v_t).number()))) - (V(5) * V(std::cos(((V(2) * v_t)).number())))) - (V(2) * V(std::cos(((V(3) * v_t)).number())))) - V(std::cos(((V(4) * v_t)).number())));
            v_o.invoke(L"push"_k, {list({(v_cx + ((v_x * v_s) / V(17))), (v_cy - ((v_y * v_s) / V(17)))})});
        }
        return v_o;
    });
    V v_DEF = record();
    (v_DEF.at(L"crosshair"_k) = record({
        {L"name"_k, L"照準線"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args48) mutable -> V {
            V v_env = args48[0];
            V v_bb0 = args48[1];
            V v_P = args48[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item49 = v_env;
            V v_W = item49[L"W"_k];
            V v_H = item49[L"H"_k];
            V v_sc = item49[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_gx = ((V(26) * v_u) + (v_bw({v_bb}) * V(0.02)));
            V v_gy = ((V(22) * v_u) + (v_bh({v_bb}) * V(0.1)));
            V v_v = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_lw = maximum({V(1), (V(1.3) * v_u)});
            V v_arms = list({list({list({v_cx, (v_bb[L"y0"_k] - v_gy)}), list({v_cx, (v_m * V(0.5))})}), list({list({v_cx, (v_bb[L"y1"_k] + v_gy)}), list({v_cx, (v_H - (v_m * V(0.5)))})}), list({list({(v_bb[L"x0"_k] - v_gx), v_cy}), list({(v_m * V(0.5)), v_cy})}), list({list({(v_bb[L"x1"_k] + v_gx), v_cy}), list({(v_W - (v_m * V(0.5))), v_cy})})});
            V v_pOut = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            v_arms.invoke(L"forEach"_k, {formula([&](Arguments args50) mutable -> V {
                V item51 = args50[0];
                V v_a = item51[0u];
                V v_b = item51[1u];
                V v_i = args50[1];
                V v_len = V(std::hypot(((v_b[V(0)] - v_a[V(0)])).number(), ((v_b[V(1)] - v_a[V(1)])).number()));
                if(V(v_len < (V(40) * v_u))){
                    return V{};
                }
                V v_ee = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.06))) / V(0.6))})});
                if(V(v_ee <= v_pOut)){
                    return V{};
                }
                v_stroke({v_env, list({v_L2({v_a, v_b, v_pOut}), v_L2({v_a, v_b, v_ee})}), v_sc[L"sub"_k], v_lw, V(0.75)});
                V v_dx = ((v_b[V(0)] - v_a[V(0)]) / v_len);
                V v_dy = ((v_b[V(1)] - v_a[V(1)]) / v_len);
                V v_nx = (-v_dy);
                V v_ny = v_dx;
                if(([&](V t)->V{return bool(t) ? t : V(v_i < V(2));})(V(v_v != V(2)))){
                    V v_st = (V(10) * v_u);
                    V v_nt = minimum({V(20), V(std::floor((((v_len * V(0.5)) / v_st)).number()))});
                    V v_list = list({});
                    for(V v_t = V(1); V(v_t <= v_nt); (v_t++)){
                        verifyBudget();
                        V v_d = (v_t * v_st);
                        if(([&](V t)->V{return bool(t) ? t : V(v_d < (v_len * v_pOut));})(V(v_d > (v_len * v_ee)))){
                            continue;
                        }
                        V v_tl = (((V((v_t % V(5)) == V(0)) ? V(8) : V(3.5)) * v_u) * root[L"clamp"_k]({(((v_ee * v_len) - v_d) / (V(40) * v_u))}));
                        v_list.invoke(L"push"_k, {list({((v_a[V(0)] + (v_dx * v_d)) - (v_nx * v_tl)), ((v_a[V(1)] + (v_dy * v_d)) - (v_ny * v_tl)), ((v_a[V(0)] + (v_dx * v_d)) + (v_nx * v_tl)), ((v_a[V(1)] + (v_dy * v_d)) + (v_ny * v_tl))})});
                    }
                    v_segs({v_env, v_list, v_sc[L"fg"_k], v_lw, (V(0.8) * v_o)});
                }
                V v_cap = ((V(9) * v_u) * v_ee);
                if(V(v_pOut < V(0.02))){
                    v_stroke({v_env, list({list({(v_a[V(0)] - (v_nx * v_cap)), (v_a[V(1)] - (v_ny * v_cap))}), list({(v_a[V(0)] + (v_nx * v_cap)), (v_a[V(1)] + (v_ny * v_cap))})}), (([&](V t)->V{return bool(t) ? t : v_P[L"accent"_k];})(V(v_i < V(2))) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (V(2.4) * v_u), (v_ee * v_o)});
                }
                if(V(v_v == V(1))){
                    v_env.invoke(L"circle"_k, {v_b[V(0)], v_b[V(1)], ((V(3) * v_u) * v_ee), V(nullptr), v_sc[L"fg"_k], v_lw, (v_o * v_ee), V(false)});
                }
                return {};
            })});
            if(V(v_v != V(2))){
                V v_e = (v_inE({v_env, V(0.3), V(0.35)}) * v_o);
                V v_fs = (v_FS({v_env}) * V(0.85));
                v_label({v_env, (L"Y "_v + string(v_pad2({v_bb[L"y0"_k], V(4)}))), (v_cx + (V(12) * v_u)), ((v_bb[L"y0"_k] - v_gy) - (v_fs * V(0.9))), record({{L"size"_k, v_fs}, {L"alpha"_k, v_e}})});
                v_label({v_env, (L"Y "_v + string(v_pad2({v_bb[L"y1"_k], V(4)}))), (v_cx + (V(12) * v_u)), ((v_bb[L"y1"_k] + v_gy) + (v_fs * V(0.9))), record({{L"size"_k, v_fs}, {L"alpha"_k, v_e}})});
                v_label({v_env, (L"X "_v + string(v_pad2({v_cx, V(4)}))), (v_cx - (V(12) * v_u)), ((v_H - (v_m * V(0.5))) - (v_fs * V(0.6))), record({{L"size"_k, v_fs}, {L"align"_k, L"right"_v}, {L"alpha"_k, v_e}, {L"color"_k, v_sc[L"fg"_k]}})});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"cropMarks"_k) = record({
        {L"name"_k, L"トンボ"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1.1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_bb0 = args52[1];
            V v_P = args52[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item53 = v_env;
            V v_sc = item53[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_pad = (((V(14) * v_u) + (minimum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.08))) + ((v_P[L"r"_k] * V(10)) * v_u));
            V v_cm = (V(12) * v_u);
            V v_X0 = maximum({v_cm, (v_bb[L"x0"_k] - v_pad)});
            V v_X1 = minimum({(v_env[L"W"_k] - v_cm), (v_bb[L"x1"_k] + v_pad)});
            V v_Y0 = maximum({v_cm, (v_bb[L"y0"_k] - v_pad)});
            V v_Y1 = minimum({(v_env[L"H"_k] - v_cm), (v_bb[L"y1"_k] + v_pad)});
            V v_g = (V(8) * v_u);
            V v_Lm = ((V(26) * v_u) + (minimum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.05)));
            V v_b = (V(9) * v_u);
            V v_lw = maximum({V(1), (V(1) * v_u)});
            V v_col = v_sc[L"fg"_k];
            list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})}).invoke(L"forEach"_k, {formula([&](Arguments args54) mutable -> V {
                V item55 = args54[0];
                V v_sx = item55[0u];
                V v_sy = item55[1u];
                V v_k = args54[1];
                V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_k * V(0.05))) / V(0.45))})});
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_X = (V(v_sx < V(0)) ? v_X0 : v_X1);
                V v_Y = (V(v_sy < V(0)) ? v_Y0 : v_Y1);
                V v_hl = formula([=](Arguments args56) mutable -> V {
                    V v_y = args56[0];
                    return list({list({(v_X + (v_sx * v_g)), v_y}), list({(v_X + (v_sx * (v_g + (v_Lm * v_e)))), v_y})});
                });
                V v_vl = formula([=](Arguments args57) mutable -> V {
                    V v_x = args57[0];
                    return list({list({v_x, (v_Y + (v_sy * v_g))}), list({v_x, (v_Y + (v_sy * (v_g + (v_Lm * v_e))))})});
                });
                v_segs({v_env, list({flatten({v_hl({v_Y})[V(0)], v_hl({v_Y})[V(1)]}), flatten({v_vl({v_X})[V(0)], v_vl({v_X})[V(1)]})}), v_col, v_lw, (V(0.9) * v_o)});
                v_segs({v_env, list({flatten({v_hl({(v_Y + (v_sy * v_b))})[V(0)], v_hl({(v_Y + (v_sy * v_b))})[V(1)]}), flatten({v_vl({(v_X + (v_sx * v_b))})[V(0)], v_vl({(v_X + (v_sx * v_b))})[V(1)]})}), v_col, v_lw, (V(0.55) * v_o)});
                return {};
            })});
            V v_e2 = v_inE({v_env, V(0.45), V(0.15)});
            if(V(v_e2 <= V(0))){
                return V{};
            }
            V v_cx = ((v_X0 + v_X1) / V(2));
            V v_cy = ((v_Y0 + v_Y1) / V(2));
            V v_cl = ((V(20) * v_u) * v_e2);
            V v_rr = (V(6) * v_u);
            V v_rc = (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
            V v_marks = list({list({v_cx, (v_Y0 - v_g), V(0), (-V(1))}), list({v_cx, (v_Y1 + v_g), V(0), V(1)})});
            if(([&](V t)->V{return bool(t) ? t : V(v_bh({v_bb}) > v_bw({v_bb}));})(v_P[L"big"_k])){
                v_marks.invoke(L"push"_k, {list({(v_X0 - v_g), v_cy, (-V(1)), V(0)}), list({(v_X1 + v_g), v_cy, V(1), V(0)})});
            }
            V sourceentry58 = v_marks;
            for(V entry58 : sourceentry58.each()){
                verifyBudget();
                V item59 = entry58;
                V v_x = item59[0u];
                V v_y = item59[1u];
                V v_dx = item59[2u];
                V v_dy = item59[3u];
                V v_ex = (v_x + (v_dx * v_cl));
                V v_ey = (v_y + (v_dy * v_cl));
                V v_mx = (v_x + ((v_dx * v_cl) * V(0.55)));
                V v_my = (v_y + ((v_dy * v_cl) * V(0.55)));
                v_segs({v_env, list({list({v_x, v_y, v_ex, v_ey}), list({(v_mx - ((v_dy * v_cl) * V(0.45))), (v_my - ((v_dx * v_cl) * V(0.45))), (v_mx + ((v_dy * v_cl) * V(0.45))), (v_my + ((v_dx * v_cl) * V(0.45)))})}), v_rc, v_lw, (V(0.85) * v_o)});
                if(v_P[L"big"_k]){
                    v_env.invoke(L"circle"_k, {v_mx, v_my, (v_rr * v_e2), V(nullptr), v_rc, v_lw, (V(0.85) * v_o), V(false)});
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"reticle"_k) = record({
        {L"name"_k, L"ロックオン"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_bb0 = args60[1];
            V v_P = args60[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item61 = v_env;
            V v_sc = item61[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.3)), (V(40) * v_u), (V(72) * v_u)});
            V v_LW = (v_FS({v_env}) * V(3.6));
            V v_sp = v_nearBB({v_env, v_bb, ((v_R * V(2.8)) + v_LW), (v_R * V(2.6)), v_P, (V(18) * v_u)});
            V v_lLeft = V(v_sp[L"cx"_k] > (v_env[L"W"_k] / V(2)));
            V v_cx = (v_lLeft ? ((v_sp[L"x"_k] + v_LW) + (v_R * V(1.4))) : (v_sp[L"x"_k] + (v_R * V(1.4))));
            V v_cy = v_sp[L"cy"_k];
            V v_lock = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})});
            V v_r = ((v_R * (V(2.1) - (V(1.1) * v_lock))) * (V(1) + (V(0.25) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_rot = ((((V(1) - v_lock) * V(140)) + (v_env[L"ltb"_k] * V(16))) + (v_P[L"r"_k] * V(90)));
            V v_lw = maximum({V(1.2), (V(1.6) * v_u)});
            V v_a = (minimum({V(1), (v_env[L"lt"_k] / V(0.12))}) * v_o);
            V v_on = ([&](V t)->V{return bool(t) ? t : V((v_env[L"step"_k] % V(2)) == V(0));})(V(v_lock > V(0.97)));
            for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                verifyBudget();
                v_env.invoke(L"arc"_k, {v_cx, v_cy, v_r, ((v_rot + (v_k * V(90))) - V(28)), ((v_rot + (v_k * V(90))) + V(28)), v_sc[L"fg"_k], v_lw, (v_a * (v_on ? V(1) : V(0.5))), V(false)});
            }
            v_env.invoke(L"arc"_k, {v_cx, v_cy, (v_r * V(0.62)), (-V(90)), ((-V(90)) + (V(360) * v_lock)), v_sc[L"sub"_k], maximum({V(1), v_u}), (v_a * V(0.6)), V(false)});
            V v_tk = list({});
            for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                verifyBudget();
                V v_an = ((v_k * V(90)) * v_DEG);
                v_tk.invoke(L"push"_k, {list({(v_cx + ((V(std::cos((v_an).number())) * v_r) * V(0.74))), (v_cy + ((V(std::sin((v_an).number())) * v_r) * V(0.74))), (v_cx + ((V(std::cos((v_an).number())) * v_r) * V(1.16))), (v_cy + ((V(std::sin((v_an).number())) * v_r) * V(1.16)))})});
            }
            v_segs({v_env, v_tk, v_sc[L"fg"_k], maximum({V(1), v_u}), (v_a * V(0.9))});
            V v_tri = list({});
            V v_r2 = (v_r * V(1.32));
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                V v_an = (((((-v_env[L"ltb"_k]) * V(30)) + (v_k * V(120))) + (v_P[L"r"_k] * V(60))) * v_DEG);
                V v_px = (v_cx + (V(std::cos((v_an).number())) * v_r2));
                V v_py = (v_cy + (V(std::sin((v_an).number())) * v_r2));
                V v_s = (V(5) * v_u);
                V v_ix = (-V(std::cos((v_an).number())));
                V v_iy = (-V(std::sin((v_an).number())));
                V v_nx = (-v_iy);
                V v_ny = v_ix;
                v_tri.invoke(L"push"_k, {list({list({(v_px + (v_ix * v_s)), (v_py + (v_iy * v_s))}), list({((v_px - ((v_ix * v_s) * V(0.6))) + ((v_nx * v_s) * V(0.8))), ((v_py - ((v_iy * v_s) * V(0.6))) + ((v_ny * v_s) * V(0.8)))}), list({((v_px - ((v_ix * v_s) * V(0.6))) - ((v_nx * v_s) * V(0.8))), ((v_py - ((v_iy * v_s) * V(0.6))) - ((v_ny * v_s) * V(0.8)))})})});
            }
            v_polys({v_env, v_tri, v_sc[L"accent"_k], v_a});
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (V(2.6) * v_u), v_sc[L"accent"_k], V(nullptr), V(0), (v_a * (V(v_lock > V(0.97)) ? V(1) : ((v_env[L"step"_k] % V(2)) ? V(1) : V(0.2)))), V(false)});
            V v_fs = (v_FS({v_env}) * V(0.9));
            V v_lx = (v_lLeft ? (v_cx - (v_R * V(1.5))) : (v_cx + (v_R * V(1.5))));
            V v_al = (v_lLeft ? L"right"_v : L"left"_v);
            v_label({v_env, (V(v_lock > V(0.97)) ? L"LOCK"_v : L"SCAN"_v), v_lx, (v_cy - (v_R * V(0.9))), record({{L"size"_k, v_fs}, {L"align"_k, v_al}, {L"color"_k, (V(v_lock > V(0.97)) ? v_sc[L"accent"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, v_a}})});
            v_label({v_env, (v_lock * V(100)).invoke(L"toFixed"_k, {V(1)}).invoke(L"padStart"_k, {V(5), L"0"_v}), v_lx, ((v_cy - (v_R * V(0.9))) + (v_fs * V(1.3))), record({{L"size"_k, v_fs}, {L"align"_k, v_al}, {L"alpha"_k, (v_a * V(0.8))}})});
            return {};
        })}
    }));
    (v_DEF.at(L"radar"_k) = record({
        {L"name"_k, L"レーダー"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_bb0 = args62[1];
            V v_P = args62[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item63 = v_env;
            V v_sc = item63[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.07)), (V(40) * v_u), (V(96) * v_u)});
            V v_fs = (v_FS({v_env}) * V(0.85));
            V v_sp = v_cornerSpot({v_env, v_bb, ((v_R * V(2)) + (V(8) * v_u)), ((v_R * V(2)) + (v_fs * V(2.2))), v_P});
            V v_cx = v_sp[L"cx"_k];
            V v_cy = ((v_sp[L"y"_k] + v_R) + (V(4) * v_u));
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_s = (v_e * (V(1) - (V(0.15) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_rr = (v_R * v_s);
            V v_lw = maximum({V(1), v_u});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            list({V(1), V(0.66), V(0.33)}).invoke(L"forEach"_k, {formula([&](Arguments args64) mutable -> V {
                V v_k = args64[0];
                V v_i = args64[1];
                return v_env.invoke(L"arc"_k, {v_cx, v_cy, (v_rr * v_k), (-V(90)), ((-V(90)) + (V(360) * root[L"clamp"_k]({((v_e * V(1.4)) - (v_i * V(0.15)))}))), v_sc[L"sub"_k], v_lw, (V(0.55) * v_a), V(false)});
            })});
            v_segs({v_env, list({list({(v_cx - v_rr), v_cy, (v_cx + v_rr), v_cy}), list({v_cx, (v_cy - v_rr), v_cx, (v_cy + v_rr)})}), v_sc[L"sub"_k], v_lw, (V(0.3) * v_a)});
            V v_tk = list({});
            for(V v_i = V(0); V(v_i < V(36)); (v_i++)){
                verifyBudget();
                V v_an = ((v_i * V(10)) * v_DEG);
                V v_l = (V((v_i % V(3)) == V(0)) ? (V(5) * v_u) : (V(2.5) * v_u));
                v_tk.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_an).number())) * v_rr)), (v_cy + (V(std::sin((v_an).number())) * v_rr)), (v_cx + (V(std::cos((v_an).number())) * (v_rr + v_l))), (v_cy + (V(std::sin((v_an).number())) * (v_rr + v_l)))})});
            }
            v_segs({v_env, v_tk, v_sc[L"fg"_k], v_lw, (V(0.6) * v_a)});
            V v_sw = (((v_env[L"ltb"_k] * V(150)) + (v_P[L"r"_k] * V(360))) % V(360));
            for(V v_k = V(14); V(v_k >= V(0)); (v_k--)){
                verifyBudget();
                V v_an = ((v_sw - (v_k * V(3.2))) * v_DEG);
                v_stroke({v_env, list({list({v_cx, v_cy}), list({(v_cx + (V(std::cos((v_an).number())) * v_rr)), (v_cy + (V(std::sin((v_an).number())) * v_rr))})}), v_sc[L"accent"_k], (v_k ? v_lw : (V(1.6) * v_lw)), (v_a * (v_k ? (V(0.3) * (V(1) - (v_k / V(15)))) : V(0.95)))});
            }
            V v_bl = list({});
            for(V v_i = V(0); V(v_i < (V(3) + (v_P[L"n"_k] | V(0)))); (v_i++)){
                verifyBudget();
                V v_ang = (root[L"r"_k]({v_P[L"seed"_k], v_i, V(1)}) * V(360));
                V v_rad = root[L"rr"_k]({V(0.2), V(0.9), v_P[L"seed"_k], v_i, V(2)});
                V v_since = ((((v_sw - v_ang) % V(360)) + V(360)) % V(360));
                V v_glow = V(std::exp((((-v_since) / V(70))).number()));
                if(V(v_glow > V(0.03))){
                    v_bl.invoke(L"push"_k, {list({(v_cx + ((V(std::cos(((v_ang * v_DEG)).number())) * v_rr) * v_rad)), (v_cy + ((V(std::sin(((v_ang * v_DEG)).number())) * v_rr) * v_rad)), ((V(2) + (V(2.2) * v_glow)) * v_u), v_glow})});
                }
            }
            V sourceentry65 = v_bl;
            for(V entry65 : sourceentry65.each()){
                verifyBudget();
                V v_b = entry65;
                v_env.invoke(L"circle"_k, {v_b[V(0)], v_b[V(1)], v_b[V(2)], v_sc[L"fg"_k], V(nullptr), V(0), (v_a * v_b[V(3)]), V(false)});
            }
            V v_ea = (v_inE({v_env, V(0.3), V(0.3)}) * v_a);
            v_label({v_env, (L"RDR-"_v + string(v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))}))), (v_cx - v_R), ((v_sp[L"y"_k] + (v_R * V(2))) + (v_fs * V(1.4))), record({{L"size"_k, v_fs}, {L"alpha"_k, v_ea}})});
            v_label({v_env, (L""_v + string(v_pad2({v_sw, V(3)})) + L"°"_v), (v_cx + v_R), ((v_sp[L"y"_k] + (v_R * V(2))) + (v_fs * V(1.4))), record({{L"size"_k, v_fs}, {L"align"_k, L"right"_v}, {L"alpha"_k, v_ea}, {L"color"_k, v_sc[L"fg"_k]}})});
            return {};
        })}
    }));
    (v_DEF.at(L"progressRing"_k) = record({
        {L"name"_k, L"進行リング"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V v_bb0 = args66[1];
            V v_P = args66[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item67 = v_env;
            V v_sc = item67[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.05)), (V(34) * v_u), (V(64) * v_u)});
            V v_sp = v_nearBB({v_env, v_bb, ((v_R * V(2)) + (V(24) * v_u)), ((v_R * V(2)) + (V(24) * v_u)), v_P, (V(22) * v_u)});
            V v_cx = v_sp[L"cx"_k];
            V v_cy = v_sp[L"cy"_k];
            V v_lw = maximum({V(1), v_u});
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.4)));
            V v_prog = root[L"clamp"_k]({(v_env[L"lt"_k] / maximum({V(0.1), v_env[L"cut"_k][L"dur"_k]}))});
            V v_tk = list({});
            V v_nT = V(60);
            for(V v_i = V(0); V(v_i < (v_nT * v_e)); (v_i++)){
                verifyBudget();
                V v_an = (((-V(90)) + (v_i * V(6))) * v_DEG);
                V v_l = (V((v_i % V(5)) == V(0)) ? (V(6) * v_u) : (V(3) * v_u));
                V v_r0 = (v_R + (V(6) * v_u));
                v_tk.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_an).number())) * v_r0)), (v_cy + (V(std::sin((v_an).number())) * v_r0)), (v_cx + (V(std::cos((v_an).number())) * (v_r0 + v_l))), (v_cy + (V(std::sin((v_an).number())) * (v_r0 + v_l)))})});
            }
            v_segs({v_env, v_tk, v_sc[L"sub"_k], v_lw, (V(0.55) * v_a)});
            if(((v_P[L"v"_k] | V(0)) % V(2))){
                V v_nS = V(24);
                for(V v_i = V(0); V(v_i < v_nS); (v_i++)){
                    verifyBudget();
                    V v_a0 = (((-V(90)) + ((v_i * V(360)) / v_nS)) + V(2));
                    V v_a1 = ((v_a0 + (V(360) / v_nS)) - V(4));
                    V v_lit = V(((v_i + V(1)) / v_nS) <= (v_prog + V(0.001)));
                    if(V((v_i / v_nS) > v_e)){
                        break;
                    }
                    v_env.invoke(L"arc"_k, {v_cx, v_cy, v_R, v_a0, v_a1, (v_lit ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), (v_lit ? (V(3) * v_u) : v_lw), (v_a * (v_lit ? V(1) : V(0.35))), V(false)});
                }
            }else{
                v_env.invoke(L"arc"_k, {v_cx, v_cy, v_R, (-V(90)), ((-V(90)) + (V(360) * v_e)), v_sc[L"sub"_k], v_lw, (V(0.35) * v_a), V(false)});
                v_env.invoke(L"arc"_k, {v_cx, v_cy, v_R, (-V(90)), ((-V(90)) + ((V(360) * v_prog) * v_e)), v_sc[L"accent"_k], (V(2.6) * v_u), v_a, V(false)});
                V v_ha = (((-V(90)) + ((V(360) * v_prog) * v_e)) * v_DEG);
                v_env.invoke(L"circle"_k, {(v_cx + (V(std::cos((v_ha).number())) * v_R)), (v_cy + (V(std::sin((v_ha).number())) * v_R)), (V(3.2) * v_u), v_sc[L"accent"_k], V(nullptr), V(0), v_a, V(false)});
            }
            V v_fs = (v_R * V(0.52));
            v_label({v_env, v_pad2({(v_prog * V(100))}), (v_cx - (v_fs * V(0.12))), v_cy, record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * v_e)}, {L"track"_k, V(0.02)}})});
            v_label({v_env, L"%"_v, (v_cx + (v_fs * V(0.72))), (v_cy + (v_fs * V(0.12))), record({{L"size"_k, (v_fs * V(0.42))}, {L"align"_k, L"left"_v}, {L"alpha"_k, (v_a * v_e)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"timecodeBar"_k) = record({
        {L"name"_k, L"タイムコード"_v},
        {L"tags"_k, list({L"editorial"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args68) mutable -> V {
            V v_env = args68[0];
            V v_bb0 = args68[1];
            V v_P = args68[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item69 = v_env;
            V v_W = item69[L"W"_k];
            V v_H = item69[L"H"_k];
            V v_sc = item69[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fs = v_FS({v_env});
            V v_w = minimum({(v_W * V(0.38)), (V(460) * v_u)});
            V v_h = (v_fs * V(3.4));
            V v_low = V(!V(!v_P[L"low"_k]));
            V v_x0 = (v_P[L"right"_k] ? ((v_W - v_m) - v_w) : v_m);
            V v_y0 = (v_low ? ((v_H - v_m) - v_h) : v_m);
            if(v_hitBB({v_x0, v_y0, (v_x0 + v_w), (v_y0 + v_h), v_bb, (V(10) * v_u)})){
                (v_low = V(!v_low));
                (v_y0 = (v_low ? ((v_H - v_m) - v_h) : v_m));
            }
            V v_a = (v_o * (v_hitBB({v_x0, v_y0, (v_x0 + v_w), (v_y0 + v_h), v_bb, V(0)}) ? V(0.3) : V(1)));
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_t = maximum({V(0), ([&](V t)->V{return bool(t) ? t : V(0);})(v_env[L"t"_k])});
            V v_fr = V(std::floor(((v_t * V(24))).number()));
            V v_tc = (L""_v + string(v_pad2({(v_t / V(3600))})) + L":"_v + string(v_pad2({((v_t / V(60)) % V(60))})) + L":"_v + string(v_pad2({(v_t % V(60))})) + L":"_v + string(v_pad2({(v_fr % V(24))})));
            V v_n = V(std::ceil(((v_tc[L"length"_k] * root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.35))}))).number()));
            V v_ty = (v_y0 + (v_fs * V(0.8)));
            V v_tcW = v_textW({L"TC "_v, v_monoF({v_env}), (v_fs * V(0.8)), V(0.1)});
            v_label({v_env, L"TC"_v, v_x0, (v_ty + (v_fs * V(0.12))), record({{L"size"_k, (v_fs * V(0.8))}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_a}})});
            v_label({v_env, v_tc.invoke(L"slice"_k, {V(0), v_n}), (v_x0 + v_tcW), v_ty, record({{L"size"_k, (v_fs * V(1.25))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_a}, {L"track"_k, V(0.06)}})});
            v_label({v_env, (L"F "_v + string(v_pad2({V(std::floor(((v_env[L"lt"_k] * V(24))).number())), V(4)}))), (v_x0 + v_w), (v_ty + (v_fs * V(0.12))), record({{L"size"_k, (v_fs * V(0.8))}, {L"align"_k, L"right"_v}, {L"alpha"_k, (v_a * v_e)}})});
            V v_by = ((v_y0 + v_h) - (v_fs * V(0.6)));
            V v_lw = maximum({V(1), v_u});
            V v_prog = root[L"clamp"_k]({(v_env[L"lt"_k] / maximum({V(0.1), v_env[L"cut"_k][L"dur"_k]}))});
            v_stroke({v_env, list({list({v_x0, v_by}), list({(v_x0 + (v_w * v_e)), v_by})}), v_sc[L"sub"_k], v_lw, (V(0.6) * v_a)});
            V v_tk = list({});
            for(V v_i = V(0); V(v_i <= V(48)); (v_i++)){
                verifyBudget();
                V v_x = (v_x0 + ((v_w * v_i) / V(48)));
                if(V(v_x > (v_x0 + (v_w * v_e)))){
                    break;
                }
                V v_l = (V((v_i % V(12)) == V(0)) ? (V(7) * v_u) : (V((v_i % V(4)) == V(0)) ? (V(4) * v_u) : (V(2) * v_u)));
                v_tk.invoke(L"push"_k, {list({v_x, v_by, v_x, (v_by - v_l)})});
            }
            v_segs({v_env, v_tk, v_sc[L"sub"_k], v_lw, (V(0.6) * v_a)});
            V v_px = (v_x0 + ((v_w * v_prog) * v_e));
            v_stroke({v_env, list({list({v_x0, v_by}), list({v_px, v_by})}), v_sc[L"fg"_k], (V(2.2) * v_u), v_a});
            v_polys({v_env, list({list({list({(v_px - (V(5) * v_u)), (v_by - (V(12) * v_u))}), list({(v_px + (V(5) * v_u)), (v_by - (V(12) * v_u))}), list({v_px, (v_by - (V(4) * v_u))})})}), v_sc[L"accent"_k], v_a});
            V v_ib = list({list({v_x0, (v_by + (V(4) * v_u)), v_x0, (v_by + (V(10) * v_u))}), list({(v_x0 + (v_w * v_e)), (v_by + (V(4) * v_u)), (v_x0 + (v_w * v_e)), (v_by + (V(10) * v_u))})});
            v_segs({v_env, v_ib, v_sc[L"fg"_k], v_lw, (v_a * v_e)});
            v_label({v_env, L"IN"_v, (v_x0 + (V(4) * v_u)), ((v_by + (V(9) * v_u)) + (v_fs * V(0.35))), record({{L"size"_k, (v_fs * V(0.6))}, {L"alpha"_k, ((v_a * v_e) * V(0.8))}})});
            v_label({v_env, L"OUT"_v, ((v_x0 + (v_w * v_e)) - (V(4) * v_u)), ((v_by + (V(9) * v_u)) + (v_fs * V(0.35))), record({{L"size"_k, (v_fs * V(0.6))}, {L"align"_k, L"right"_v}, {L"alpha"_k, ((v_a * v_e) * V(0.8))}})});
            return {};
        })}
    }));
    (v_DEF.at(L"rulerEdge"_k) = record({
        {L"name"_k, L"端の定規"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V v_bb0 = args70[1];
            V v_P = args70[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item71 = v_env;
            V v_W = item71[L"W"_k];
            V v_H = item71[L"H"_k];
            V v_sc = item71[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_vert = (v_P[L"corner"_k] ? V(true) : V(false));
            V v_fs = (v_FS({v_env}) * V(0.72));
            V v_lw = maximum({V(1), v_u});
            V v_st = (V(10) * v_u);
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.55))})});
            V v_len = (v_vert ? v_H : v_W);
            V v_a0 = v_m;
            V v_a1 = (v_len - v_m);
            V v_side = (v_vert ? (v_P[L"right"_k] ? V(1) : (-V(1))) : (v_P[L"low"_k] ? V(1) : (-V(1))));
            V v_base = (v_vert ? (V(v_side > V(0)) ? (v_W - (v_m * V(0.55))) : (v_m * V(0.55))) : (V(v_side > V(0)) ? (v_H - (v_m * V(0.55))) : (v_m * V(0.55))));
            V v_inward = (-v_side);
            V v_P2 = formula([=](Arguments args72) mutable -> V {
                V v_along = args72[0];
                V v_off = args72[1];
                return (v_vert ? list({(v_base + (v_inward * v_off)), v_along}) : list({v_along, (v_base + (v_inward * v_off))}));
            });
            V v_n = V(std::floor((((v_a1 - v_a0) / v_st)).number()));
            V v_list = list({});
            V v_head = (v_a0 + ((v_a1 - v_a0) * v_e));
            for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                V v_s = (v_a0 + (v_i * v_st));
                if(V(v_s > v_head)){
                    break;
                }
                V v_l = (((V((v_i % V(10)) == V(0)) ? V(14) : (V((v_i % V(5)) == V(0)) ? V(9) : V(4.5))) * v_u) * root[L"clamp"_k]({((v_head - v_s) / (V(60) * v_u))}));
                V v_p = v_P2({v_s, V(0)});
                V v_q = v_P2({v_s, v_l});
                v_list.invoke(L"push"_k, {list({v_p[V(0)], v_p[V(1)], v_q[V(0)], v_q[V(1)]})});
            }
            V v_a = v_o;
            v_segs({v_env, v_list, v_sc[L"sub"_k], v_lw, (V(0.7) * v_a)});
            V v_bl0 = v_P2({v_a0, V(0)});
            V v_bl1 = v_P2({v_head, V(0)});
            v_stroke({v_env, list({v_bl0, v_bl1}), v_sc[L"sub"_k], v_lw, (V(0.5) * v_a)});
            for(V v_i = V(0); V(v_i <= v_n); (v_i += V(10))){
                verifyBudget();
                V v_s = (v_a0 + (v_i * v_st));
                if(V(v_s > (v_head - (V(20) * v_u)))){
                    break;
                }
                V v_q = v_P2({(v_s + (v_vert ? V(0) : (V(3) * v_u))), ((V(20) * v_u) + (v_fs * V(0.4)))});
                v_label({v_env, v_pad2({v_i, V(3)}), (v_vert ? v_q[V(0)] : v_q[V(0)]), (v_vert ? (v_q[V(1)] + V(0)) : v_q[V(1)]), record({{L"size"_k, v_fs}, {L"align"_k, (v_vert ? (V(v_inward > V(0)) ? L"left"_v : L"right"_v) : L"left"_v)}, {L"alpha"_k, (V(0.7) * v_a)}})});
            }
            V v_em = (v_inE({v_env, V(0.5), V(0.2), v_E[L"outCubic"_k]}) * v_o);
            if(V(v_em <= V(0))){
                return V{};
            }
            V v_lo = (v_vert ? v_bb[L"y0"_k] : v_bb[L"x0"_k]);
            V v_hi = (v_vert ? v_bb[L"y1"_k] : v_bb[L"x1"_k]);
            V v_mid = ((v_lo + v_hi) / V(2));
            V v_from = (v_vert ? (v_H / V(2)) : (v_W / V(2)));
            V v_Lo = root[L"lerp"_k]({v_from, root[L"clamp"_k]({v_lo, v_a0, v_a1}), v_em});
            V v_Hi = root[L"lerp"_k]({v_from, root[L"clamp"_k]({v_hi, v_a0, v_a1}), v_em});
            V v_Mid = root[L"lerp"_k]({v_from, root[L"clamp"_k]({v_mid, v_a0, v_a1}), v_em});
            V v_off = (V(26) * v_u);
            v_stroke({v_env, list({v_P2({v_Lo, v_off}), v_P2({v_Hi, v_off})}), v_sc[L"accent"_k], (V(2) * v_u), (V(0.9) * v_em)});
            v_segs({v_env, list({flatten({v_P2({v_Lo, (v_off - (V(5) * v_u))}), v_P2({v_Lo, (v_off + (V(5) * v_u))})}), flatten({v_P2({v_Hi, (v_off - (V(5) * v_u))}), v_P2({v_Hi, (v_off + (V(5) * v_u))})})}), v_sc[L"accent"_k], (V(2) * v_u), (V(0.9) * v_em)});
            V v_tp = v_P2({v_Mid, (V(3) * v_u)});
            V v_s5 = (V(5) * v_u);
            V v_tri = (v_vert ? list({list({v_tp[V(0)], v_tp[V(1)]}), list({(v_tp[V(0)] + ((v_inward * v_s5) * V(1.6))), (v_tp[V(1)] - v_s5)}), list({(v_tp[V(0)] + ((v_inward * v_s5) * V(1.6))), (v_tp[V(1)] + v_s5)})}) : list({list({v_tp[V(0)], v_tp[V(1)]}), list({(v_tp[V(0)] - v_s5), (v_tp[V(1)] + ((v_inward * v_s5) * V(1.6)))}), list({(v_tp[V(0)] + v_s5), (v_tp[V(1)] + ((v_inward * v_s5) * V(1.6)))})}));
            v_polys({v_env, list({v_tri}), v_sc[L"fg"_k], v_em});
            V v_lp = v_P2({v_Mid, ((v_off + (V(8) * v_u)) + v_fs)});
            v_label({v_env, (L""_v + string(v_pad2({(v_hi - v_lo), V(4)}))), (v_lp[V(0)] + (v_vert ? V(0) : (V(6) * v_u))), v_lp[V(1)], record({{L"size"_k, v_fs}, {L"color"_k, v_sc[L"fg"_k]}, {L"align"_k, (v_vert ? (V(v_inward > V(0)) ? L"left"_v : L"right"_v) : L"left"_v)}, {L"alpha"_k, v_em}})});
            return {};
        })}
    }));
    (v_DEF.at(L"dimension"_k) = record({
        {L"name"_k, L"寸法線"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V v_bb0 = args73[1];
            V v_P = args73[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item74 = v_env;
            V v_W = item74[L"W"_k];
            V v_H = item74[L"H"_k];
            V v_sc = item74[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_lw = maximum({V(1), v_u});
            V v_fs = (v_FS({v_env}) * V(0.85));
            V v_arch = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_gap = ((V(20) * v_u) + (v_bh({v_bb}) * V(0.1)));
            V v_below = V(!V(!v_P[L"low"_k]));
            V v_y = (v_below ? (v_bb[L"y1"_k] + v_gap) : (v_bb[L"y0"_k] - v_gap));
            if(([&](V t)->V{return bool(t) ? t : V(v_y > (v_H - (v_m * V(0.6))));})(V(v_y < (v_m * V(0.6))))){
                (v_below = V(!v_below));
                (v_y = (v_below ? (v_bb[L"y1"_k] + v_gap) : (v_bb[L"y0"_k] - v_gap)));
            }
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.55))})});
            V v_e2 = v_inE({v_env, V(0.35), V(0.05)});
            V v_x0 = v_bb[L"x0"_k];
            V v_x1 = v_bb[L"x1"_k];
            V v_cx = ((v_x0 + v_x1) / V(2));
            V v_sy = (v_below ? V(1) : (-V(1)));
            V v_lab = (L""_v + string(round((v_x1 - v_x0))));
            V v_lwid = (v_textW({v_lab, v_monoF({v_env}), v_fs, V(0.08)}) + (V(14) * v_u));
            V v_X0 = root[L"lerp"_k]({v_cx, v_x0, v_e});
            V v_X1 = root[L"lerp"_k]({v_cx, v_x1, v_e});
            V v_ext = list({list({v_x0, ((v_below ? v_bb[L"y1"_k] : v_bb[L"y0"_k]) + ((v_sy * V(6)) * v_u)), v_x0, (v_y + ((v_sy * V(8)) * v_u))}), list({v_x1, ((v_below ? v_bb[L"y1"_k] : v_bb[L"y0"_k]) + ((v_sy * V(6)) * v_u)), v_x1, (v_y + ((v_sy * V(8)) * v_u))})});
            v_segs({v_env, v_ext.invoke(L"map"_k, {formula([&](Arguments args75) mutable -> V {
                V v_s = args75[0];
                return list({v_s[V(0)], v_s[V(1)], v_s[V(2)], root[L"lerp"_k]({v_s[V(1)], v_s[V(3)], v_e2})});
            })}), v_sc[L"sub"_k], v_lw, (V(0.7) * v_o)});
            if(V((v_X1 - v_X0) > v_lwid)){
                v_segs({v_env, list({list({v_X0, v_y, (v_cx - (v_lwid / V(2))), v_y}), list({(v_cx + (v_lwid / V(2))), v_y, v_X1, v_y})}), v_sc[L"fg"_k], v_lw, (V(0.9) * v_o)});
            }
            V v_ea = (root[L"clamp"_k]({((v_e - V(0.7)) / V(0.3))}) * v_o);
            if(v_arch){
                v_segs({v_env, list({list({(v_x0 - (V(5) * v_u)), (v_y + (V(5) * v_u)), (v_x0 + (V(5) * v_u)), (v_y - (V(5) * v_u))}), list({(v_x1 - (V(5) * v_u)), (v_y + (V(5) * v_u)), (v_x1 + (V(5) * v_u)), (v_y - (V(5) * v_u))})}), v_sc[L"fg"_k], (V(1.6) * v_u), v_ea});
            }else{
                v_polys({v_env, list({list({list({v_x0, v_y}), list({(v_x0 + (V(10) * v_u)), (v_y - (V(3.5) * v_u))}), list({(v_x0 + (V(10) * v_u)), (v_y + (V(3.5) * v_u))})}), list({list({v_x1, v_y}), list({(v_x1 - (V(10) * v_u)), (v_y - (V(3.5) * v_u))}), list({(v_x1 - (V(10) * v_u)), (v_y + (V(3.5) * v_u))})})}), v_sc[L"fg"_k], v_ea});
            }
            v_label({v_env, v_lab, v_cx, v_y, record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"color"_k, (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"alpha"_k, (v_e2 * v_o)}})});
            if(([&](V t)->V{return bool(t) ? t : V(((v_P[L"v"_k] | V(0)) % V(3)) == V(0));})(v_P[L"big"_k])){
                V v_gx = ((V(20) * v_u) + (v_bw({v_bb}) * V(0.02)));
                V v_right = V(!V(!v_P[L"right"_k]));
                V v_x = (v_right ? (v_bb[L"x1"_k] + v_gx) : (v_bb[L"x0"_k] - v_gx));
                if(([&](V t)->V{return bool(t) ? t : V(v_x > (v_W - v_m));})(V(v_x < v_m))){
                    (v_right = V(!v_right));
                    (v_x = (v_right ? (v_bb[L"x1"_k] + v_gx) : (v_bb[L"x0"_k] - v_gx)));
                }
                V v_sx = (v_right ? V(1) : (-V(1)));
                V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
                V v_Y0 = root[L"lerp"_k]({v_cy, v_bb[L"y0"_k], v_e});
                V v_Y1 = root[L"lerp"_k]({v_cy, v_bb[L"y1"_k], v_e});
                V v_labH = (L""_v + string(round(v_bh({v_bb}))));
                V v_lh = (v_textW({v_labH, v_monoF({v_env}), v_fs, V(0.08)}) + (V(14) * v_u));
                V v_ex2 = list({list({((v_right ? v_bb[L"x1"_k] : v_bb[L"x0"_k]) + ((v_sx * V(6)) * v_u)), v_bb[L"y0"_k], (v_x + ((v_sx * V(8)) * v_u)), v_bb[L"y0"_k]}), list({((v_right ? v_bb[L"x1"_k] : v_bb[L"x0"_k]) + ((v_sx * V(6)) * v_u)), v_bb[L"y1"_k], (v_x + ((v_sx * V(8)) * v_u)), v_bb[L"y1"_k]})});
                v_segs({v_env, v_ex2.invoke(L"map"_k, {formula([&](Arguments args76) mutable -> V {
                    V v_s = args76[0];
                    return list({v_s[V(0)], v_s[V(1)], root[L"lerp"_k]({v_s[V(0)], v_s[V(2)], v_e2}), v_s[V(3)]});
                })}), v_sc[L"sub"_k], v_lw, (V(0.7) * v_o)});
                if(V((v_Y1 - v_Y0) > v_lh)){
                    v_segs({v_env, list({list({v_x, v_Y0, v_x, (v_cy - (v_lh / V(2)))}), list({v_x, (v_cy + (v_lh / V(2))), v_x, v_Y1})}), v_sc[L"fg"_k], v_lw, (V(0.9) * v_o)});
                }
                if(v_arch){
                    v_segs({v_env, list({list({(v_x - (V(5) * v_u)), (v_bb[L"y0"_k] + (V(5) * v_u)), (v_x + (V(5) * v_u)), (v_bb[L"y0"_k] - (V(5) * v_u))}), list({(v_x - (V(5) * v_u)), (v_bb[L"y1"_k] + (V(5) * v_u)), (v_x + (V(5) * v_u)), (v_bb[L"y1"_k] - (V(5) * v_u))})}), v_sc[L"fg"_k], (V(1.6) * v_u), v_ea});
                }else{
                    v_polys({v_env, list({list({list({v_x, v_bb[L"y0"_k]}), list({(v_x - (V(3.5) * v_u)), (v_bb[L"y0"_k] + (V(10) * v_u))}), list({(v_x + (V(3.5) * v_u)), (v_bb[L"y0"_k] + (V(10) * v_u))})}), list({list({v_x, v_bb[L"y1"_k]}), list({(v_x - (V(3.5) * v_u)), (v_bb[L"y1"_k] - (V(10) * v_u))}), list({(v_x + (V(3.5) * v_u)), (v_bb[L"y1"_k] - (V(10) * v_u))})})}), v_sc[L"fg"_k], v_ea});
                }
                v_label({v_env, v_labH, v_x, v_cy, record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"rot"_k, (-V(90))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_e2 * v_o)}})});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"indexNum"_k) = record({
        {L"name"_k, L"通し番号"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args77) mutable -> V {
            V v_env = args77[0];
            V v_bb0 = args77[1];
            V v_P = args77[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item78 = v_env;
            V v_sc = item78[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_lines = (([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"lines"_k] : t;})(v_env[L"plan"_k]) ? v_env[L"plan"_k][L"lines"_k][L"length"_k] : V(0));
            V v_idx = (V(v_env[L"cut"_k][L"line"_k] >= V(0)) ? ((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1)) : ((v_env[L"cut"_k][L"index"_k] | V(0)) + V(1)));
            V v_num = v_pad2({v_idx});
            V v_tot = (L"/"_v + v_pad2({maximum({v_lines, v_idx})}));
            V v_font = (((v_P[L"v"_k] | V(0)) % V(2)) ? L"mincho_light"_v : L"gothic_light"_v);
            V v_S = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.1)), (V(64) * v_u), (V(132) * v_u)});
            V v_ts = (v_S * V(0.3));
            V v_nw = v_textW({v_num, v_font, v_S, V(0.02)});
            V v_tw = v_textW({v_tot, v_font, v_ts, V(0.06)});
            V v_w = ((v_nw + v_tw) + (v_S * V(0.12)));
            V v_h = (v_S * V(1.25));
            V v_sp = v_cornerSpot({v_env, v_bb, v_w, v_h, v_P, V(1.1)});
            V v_a = ((v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35))) * v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.2))})}));
            V v_x0 = v_sp[L"x"_k];
            V v_base = (v_sp[L"y"_k] + (v_S * V(0.8)));
            V v_ctx = v_env[L"ctx"_k];
            V v_digits = flatten({v_num});
            V v_x = v_x0;
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_digits.invoke(L"forEach"_k, {formula([&](Arguments args79) mutable -> V {
                    V v_d = args79[0];
                    V v_i = args79[1];
                    V v_dw = v_textW({v_d, v_font, v_S, V(0.02)});
                    V v_p = v_E[L"outExpo"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.04)) - (v_i * V(0.08))) / V(0.55))})});
                    V v_steps = (V(v_P[L"mode"_k] == L"count"_v) ? (V(6) + (v_i * V(3))) : V(3));
                    V v_off = ((V(1) - v_p) * v_steps);
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(v_x - V(2)), (v_base - (v_S * V(0.5))), (v_dw + V(4)), (v_S * V(0.98))});
                    v_ctx.invoke(L"clip"_k);
                    V v_fl = V(std::floor((v_off).number()));
                    V v_frac = (v_off - v_fl);
                    for(V v_k = V(0); V(v_k <= (V(v_frac > V(0.001)) ? V(1) : V(0))); (v_k++)){
                        verifyBudget();
                        V v_val = (((((+v_d) - (v_fl + v_k)) % V(10)) + V(10)) % V(10));
                        V v_dy = (((v_k - v_frac) * v_S) * V(1.25));
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_val)}, {L"font"_k, v_font}, {L"size"_k, v_S}, {L"x"_k, (v_x + (v_dw / V(2)))}, {L"y"_k, (v_base + v_dy)}, {L"color"_k, v_sc[L"fg"_k]}, {L"align"_k, L"center"_v}, {L"track"_k, V(0.02)}, {L"alpha"_k, (v_a * (V(1) - (V(std::abs(((v_k - v_frac)).number())) * V(0.6))))}, {L"ghost"_k, V(false)}})});
                    }
                    v_ctx.invoke(L"restore"_k);
                    (v_x += v_dw);
                    return {};
                })});
            }else{
                (v_x += v_nw);
            }
            V v_e2 = v_inE({v_env, V(0.4), V(0.25)});
            v_label({v_env, v_tot, (v_x + (v_S * V(0.1))), (v_base + (v_S * V(0.26))), record({{L"font"_k, v_font}, {L"size"_k, v_ts}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * v_e2)}, {L"track"_k, V(0.06)}})});
            V v_ry = (v_base + (v_S * V(0.52)));
            v_stroke({v_env, list({list({v_x0, v_ry}), list({(v_x0 + (v_w * v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.5))})}))), v_ry})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.8) * v_a)});
            v_env.invoke(L"rect"_k, {v_x0, (v_ry - (V(1.5) * v_u)), ((v_S * V(0.22)) * v_e2), (V(3) * v_u), v_sc[L"accent"_k], v_a, V(false)});
            v_label({v_env, (V(v_env[L"cut"_k][L"line"_k] >= V(0)) ? L"LYRIC"_v : L"INTRO"_v), v_x0, (v_ry + (v_FS({v_env}) * V(0.9))), record({{L"size"_k, (v_FS({v_env}) * V(0.72))}, {L"alpha"_k, (v_a * v_e2)}, {L"track"_k, V(0.3)}})});
            return {};
        })}
    }));
    V v_SEG = record({{L"0"_k, L"abcdef"_v}, {L"1"_k, L"bc"_v}, {L"2"_k, L"abged"_v}, {L"3"_k, L"abgcd"_v}, {L"4"_k, L"fgbc"_v}, {L"5"_k, L"afgcd"_v}, {L"6"_k, L"afgedc"_v}, {L"7"_k, L"abc"_v}, {L"8"_k, L"abcdefg"_v}, {L"9"_k, L"abcdfg"_v}});
    bindFormula(v_segDigit, [=](Arguments args80) mutable -> V {
        V v_x = args80[0];
        V v_y = args80[1];
        V v_dw = args80[2];
        V v_dh = args80[3];
        V v_t = args80[4];
        V v_d = args80[5];
        V v_sk = args80[6];
        V v_out = list({});
        V v_h2 = (v_dh / V(2));
        V v_k = (v_t / V(2));
        V v_hs = formula([=](Arguments args81) mutable -> V {
            V v_x0 = args81[0];
            V v_x1 = args81[1];
            V v_yy = args81[2];
            return list({list({(v_x0 + v_k), v_yy}), list({(v_x0 + (V(2) * v_k)), (v_yy - v_k)}), list({(v_x1 - (V(2) * v_k)), (v_yy - v_k)}), list({(v_x1 - v_k), v_yy}), list({(v_x1 - (V(2) * v_k)), (v_yy + v_k)}), list({(v_x0 + (V(2) * v_k)), (v_yy + v_k)})});
        });
        V v_vs = formula([=](Arguments args82) mutable -> V {
            V v_xx = args82[0];
            V v_y0 = args82[1];
            V v_y1 = args82[2];
            return list({list({v_xx, (v_y0 + v_k)}), list({(v_xx + v_k), (v_y0 + (V(2) * v_k))}), list({(v_xx + v_k), (v_y1 - (V(2) * v_k))}), list({v_xx, (v_y1 - v_k)}), list({(v_xx - v_k), (v_y1 - (V(2) * v_k))}), list({(v_xx - v_k), (v_y0 + (V(2) * v_k))})});
        });
        V v_S2 = record({{L"a"_k, v_hs({v_x, (v_x + v_dw), v_y})}, {L"g"_k, v_hs({v_x, (v_x + v_dw), (v_y + v_h2)})}, {L"d"_k, v_hs({v_x, (v_x + v_dw), (v_y + v_dh)})}, {L"f"_k, v_vs({v_x, v_y, (v_y + v_h2)})}, {L"b"_k, v_vs({(v_x + v_dw), v_y, (v_y + v_h2)})}, {L"e"_k, v_vs({v_x, (v_y + v_h2), (v_y + v_dh)})}, {L"c"_k, v_vs({(v_x + v_dw), (v_y + v_h2), (v_y + v_dh)})}});
        V sourceentry83 = ([&](V t)->V{return bool(t) ? t : L""_v;})(v_SEG[v_d]);
        for(V entry83 : sourceentry83.each()){
            verifyBudget();
            V v_s = entry83;
            v_out.invoke(L"push"_k, {list({v_s, v_S2[v_s].invoke(L"map"_k, {formula([&](Arguments args84) mutable -> V {
                V v_p = args84[0];
                return list({(v_p[V(0)] + (((v_y + (v_dh / V(2))) - v_p[V(1)]) * v_sk)), v_p[V(1)]});
            })})})});
        }
        return v_out;
    });
    (v_DEF.at(L"dateStamp"_k) = record({
        {L"name"_k, L"日付写真"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_bb0 = args85[1];
            V v_P = args85[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item86 = v_env;
            V v_sc = item86[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_yy = ((root[L"h"_k]({v_P[L"seed"_k], V(1)}) % V(2)) ? (V(90) + (root[L"h"_k]({v_P[L"seed"_k], V(2)}) % V(10))) : (root[L"h"_k]({v_P[L"seed"_k], V(3)}) % V(27)));
            V v_mm = (V(1) + (root[L"h"_k]({v_P[L"seed"_k], V(4)}) % V(12)));
            V v_dd = (V(1) + (root[L"h"_k]({v_P[L"seed"_k], V(5)}) % V(28)));
            V v_groups = list({v_pad2({v_yy}), string(v_mm), v_pad2({v_dd})});
            V v_dh = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.034)), (V(24) * v_u), (V(46) * v_u)});
            V v_dw = (v_dh * V(0.52));
            V v_t = (v_dh * V(0.12));
            V v_gapD = (v_dw * V(0.42));
            V v_gapG = (v_dw * V(1.35));
            V v_width = ((v_groups.invoke(L"reduce"_k, {formula([&](Arguments args87) mutable -> V {
                V v_s = args87[0];
                V v_g = args87[1];
                return (v_s + (v_g[L"length"_k] * (v_dw + v_gapD)));
            }), V(0)}) + (v_gapG * V(2))) + (v_dw * V(0.5)));
            V v_sp = v_cornerSpot({v_env, v_bb, v_width, (v_dh * V(1.4)), record({{L"right"_k, (V(((v_P[L"v"_k] | V(0)) % V(3)) == V(2)) ? V(!v_P[L"right"_k]) : V(true))}, {L"low"_k, V(true)}}), V(1.2)});
            V v_x = (v_sp[L"x"_k] + (v_dw * V(0.5)));
            V v_y = (v_sp[L"y"_k] + (v_dh * V(0.2)));
            V v_pieces = list({});
            v_pieces.invoke(L"push"_k, {list({L"q"_v, list({list({(v_x - (v_dw * V(0.1))), (v_y - (v_t * V(0.2)))}), list({(v_x + (v_t * V(0.9))), (v_y - (v_t * V(0.2)))}), list({(v_x + (v_t * V(0.2))), (v_y + (v_dh * V(0.32)))}), list({((v_x - (v_dw * V(0.1))) - (v_t * V(0.6))), (v_y + (v_dh * V(0.32)))})})})});
            (v_x += (v_dw * V(0.35)));
            v_groups.invoke(L"forEach"_k, {formula([&](Arguments args88) mutable -> V {
                V v_g = args88[0];
                V sourceentry89 = v_g;
                for(V entry89 : sourceentry89.each()){
                    verifyBudget();
                    V v_ch = entry89;
                    v_segDigit({v_x, v_y, v_dw, v_dh, v_t, (+v_ch), V(0.1)}).invoke(L"forEach"_k, {formula([&](Arguments args90) mutable -> V {
                        V v_s = args90[0];
                        return v_pieces.invoke(L"push"_k, {v_s});
                    })});
                    (v_x += (v_dw + v_gapD));
                }
                (v_x += (v_gapG - v_gapD));
                return {};
            })});
            V v_ctx = v_env[L"ctx"_k];
            V v_col = v_sc[L"accent"_k];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_on = list({});
            v_pieces.invoke(L"forEach"_k, {formula([&](Arguments args91) mutable -> V {
                V v_pc = args91[0];
                V v_i = args91[1];
                V v_t0 = (V(0.05) + (root[L"r"_k]({v_P[L"seed"_k], v_i, V(7)}) * V(0.35)));
                if(V(v_env[L"lt"_k] < v_t0)){
                    return V{};
                }
                V v_fl = (V((v_env[L"lt"_k] - v_t0) < V(0.12)) ? (V(root[L"r"_k]({v_P[L"seed"_k], v_i, v_env[L"step"_k]}) < V(0.5)) ? V(0.3) : V(1)) : V(1));
                v_on.invoke(L"push"_k, {list({v_pc[V(1)], v_fl})});
                return {};
            })});
            v_ctx.invoke(L"save"_k);
            if(v_env[L"allowFilter"_k]){
                (v_ctx.at(L"shadowColor"_k) = root[L"rgba"_k]({v_col, V(0.8)}));
                (v_ctx.at(L"shadowBlur"_k) = ((V(10) * v_u) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k])));
            }
            v_polys({v_env, v_on.invoke(L"filter"_k, {formula([&](Arguments args92) mutable -> V {
                V v_p = args92[0];
                return V(v_p[V(1)] == V(1));
            })}).invoke(L"map"_k, {formula([&](Arguments args93) mutable -> V {
                V v_p = args93[0];
                return v_p[V(0)];
            })}), v_col, ((V(0.92) * v_o) * (v_sp[L"ok"_k] ? V(1) : V(0.4)))});
            v_polys({v_env, v_on.invoke(L"filter"_k, {formula([&](Arguments args94) mutable -> V {
                V v_p = args94[0];
                return V(v_p[V(1)] != V(1));
            })}).invoke(L"map"_k, {formula([&](Arguments args95) mutable -> V {
                V v_p = args95[0];
                return v_p[V(0)];
            })}), v_col, (V(0.3) * v_o)});
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    }));
    (v_DEF.at(L"qrBlock"_k) = record({
        {L"name"_k, L"QR風ブロック"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args96) mutable -> V {
            V v_env = args96[0];
            V v_bb0 = args96[1];
            V v_P = args96[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item97 = v_env;
            V v_sc = item97[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_N = V(21);
            V v_S = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.1)), (V(76) * v_u), (V(140) * v_u)});
            V v_c = (v_S / v_N);
            V v_fs = (v_FS({v_env}) * V(0.72));
            V v_sp = v_cornerSpot({v_env, v_bb, v_S, (v_S + (v_fs * V(2))), v_P, V(1.1)});
            V v_x0 = v_sp[L"x"_k];
            V v_y0 = v_sp[L"y"_k];
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_e = root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.55))});
            V v_pOut = v_env[L"pOut"_k];
            V v_fg = list({});
            V v_acc = list({});
            V v_finder = formula([=](Arguments args98) mutable -> V {
                V v_i = args98[0];
                V v_j = args98[1];
                V sourceentry99 = list({list({V(0), V(0)}), list({(v_N - V(7)), V(0)}), list({V(0), (v_N - V(7))})});
                for(V entry99 : sourceentry99.each()){
                    verifyBudget();
                    V item100 = entry99;
                    V v_fi = item100[0u];
                    V v_fj = item100[1u];
                    V v_di = (v_i - v_fi);
                    V v_dj = (v_j - v_fj);
                    if(([&](V t)->V{return bool(t) ? V(v_dj < V(7)) : t;})(([&](V t)->V{return bool(t) ? V(v_dj >= V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_di < V(7)) : t;})(V(v_di >= V(0)))))){
                        V v_r = maximum({V(std::abs(((v_di - V(3))).number())), V(std::abs(((v_dj - V(3))).number()))});
                        return (([&](V t)->V{return bool(t) ? t : V(v_r <= V(1));})(V(v_r == V(3))) ? (V(v_r <= V(1)) ? V(2) : V(1)) : V(0));
                    }
                }
                return (-V(1));
            });
            for(V v_j = V(0); V(v_j < v_N); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                    verifyBudget();
                    V v_f = v_finder({v_i, v_j});
                    if(V(v_f == (-V(1)))){
                        if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_j > (v_N - V(9))) : t;})(V(v_i < V(8)));})(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_j < V(8)) : t;})(V(v_i > (v_N - V(9))));})(([&](V t)->V{return bool(t) ? V(v_j < V(8)) : t;})(V(v_i < V(8))))) : t;})(([&](V t)->V{return bool(t) ? t : V(v_j == V(7));})(V(v_i == V(7))))){
                            (v_f = V(0));
                        }else{
                            if(([&](V t)->V{return bool(t) ? t : V(v_j == V(6));})(V(v_i == V(6)))){
                                (v_f = (V(((v_i + v_j) % V(2)) == V(0)) ? V(1) : V(0)));
                            }else{
                                (v_f = (V(root[L"r"_k]({v_P[L"seed"_k], v_i, v_j, V(3)}) < V(0.48)) ? V(1) : V(0)));
                            }
                        }
                    }
                    if(V(!v_f)){
                        continue;
                    }
                    V v_d = ((v_i + v_j) / ((V(2) * v_N) - V(2)));
                    if(V(v_d > (((v_e * V(1.25)) - V(0.1)) + ((root[L"r"_k]({v_P[L"seed"_k], v_i, v_j, V(9)}) - V(0.5)) * V(0.1))))){
                        continue;
                    }
                    if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_P[L"seed"_k], v_i, v_j, V(11)}) < (v_pOut * V(1.1))) : t;})(V(v_pOut > V(0)))){
                        continue;
                    }
                    (([&](V t)->V{return bool(t) ? v_P[L"accent"_k] : t;})(V(v_f == V(2))) ? v_acc : v_fg).invoke(L"push"_k, {list({(v_x0 + (v_i * v_c)), (v_y0 + (v_j * v_c)), (v_c + V(0.35)), (v_c + V(0.35))})});
                }
            }
            v_rects({v_env, v_fg, v_sc[L"fg"_k], v_a});
            v_rects({v_env, v_acc, v_sc[L"accent"_k], v_a});
            if(V(v_e < V(1))){
                V v_sy = (v_y0 + ((v_S * v_e) * V(1.1)));
                if(V(v_sy < (v_y0 + v_S))){
                    v_stroke({v_env, list({list({(v_x0 - (V(6) * v_u)), v_sy}), list({((v_x0 + v_S) + (V(6) * v_u)), v_sy})}), v_sc[L"accent"_k], (V(1.5) * v_u), v_a});
                }
            }
            v_label({v_env, (L"ID "_v + string((root[L"h"_k]({v_P[L"seed"_k], V(12)}) % V(16777215)).invoke(L"toString"_k, {V(16)}).invoke(L"toUpperCase"_k).invoke(L"padStart"_k, {V(6), L"0"_v}))), v_x0, ((v_y0 + v_S) + (v_fs * V(1.2))), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.4)}))}, {L"track"_k, V(0.14)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"glitchRects"_k) = record({
        {L"name"_k, L"グリッチ片"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args101) mutable -> V {
            V v_env = args101[0];
            V v_bb0 = args101[1];
            V v_P = args101[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item102 = v_env;
            V v_W = item102[L"W"_k];
            V v_H = item102[L"H"_k];
            V v_sc = item102[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_burst = maximum({(V(1) - root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})), (V(v_env[L"pOut"_k] > V(0)) ? (V(1) - (v_env[L"pOut"_k] * V(0.6))) : V(0))});
            V v_st = v_env[L"step"_k];
            V v_idle = V((root[L"h"_k]({v_P[L"seed"_k], v_st, V(1)}) % V(5)) == V(0));
            V v_n = round(((V(v_burst > V(0)) ? (V(7) + (V(6) * v_burst)) : (v_idle ? V(3) : V(1))) * (V(0.7) + (V(0.2) * (v_P[L"n"_k] | V(0))))));
            V v_gap = ((V(10) * v_u) + (v_bh({v_bb}) * V(0.06)));
            V v_cols = list({v_sc[L"fg"_k], v_sc[L"accent"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[L"ghostA"_k]), ([&](V t)->V{return bool(t) ? t : v_sc[L"sub"_k];})(v_sc[L"ghostB"_k])});
            V v_solid = list({list({}), list({}), list({}), list({})});
            V v_hollow = list({});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args103) mutable -> V {
                    V v_k = args103[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_st, v_i, v_k});
                });
                V v_right = V(v_r({V(1)}) < V(0.5));
                V v_h = ((V(1.5) + (v_r({V(3)}) * V(9))) * v_u);
                V v_room = (v_right ? ((v_W - v_bb[L"x1"_k]) - v_gap) : (v_bb[L"x0"_k] - v_gap));
                V v_w = ((V(18) + ((v_r({V(4)}) * v_r({V(4)})) * V(220))) * v_u);
                V v_x;
                V v_y;
                if(([&](V t)->V{return bool(t) ? V(v_r({V(8)}) < V(0.75)) : t;})(V(v_room > (V(60) * v_u)))){
                    (v_y = root[L"lerp"_k]({v_bb[L"y0"_k], v_bb[L"y1"_k], v_r({V(2)})}));
                    (v_w = minimum({v_w, (v_room - (V(8) * v_u))}));
                    (v_x = (v_right ? ((v_bb[L"x1"_k] + v_gap) + ((v_r({V(5)}) * maximum({V(0), ((v_room - v_w) - (V(8) * v_u))})) * V(0.5))) : (((v_bb[L"x0"_k] - v_gap) - v_w) - ((v_r({V(5)}) * maximum({V(0), ((v_room - v_w) - (V(8) * v_u))})) * V(0.5)))));
                }else{
                    V v_top = V(v_r({V(9)}) < V(0.5));
                    (v_y = (v_top ? ((v_bb[L"y0"_k] - v_gap) - ((v_r({V(2)}) * V(40)) * v_u)) : ((v_bb[L"y1"_k] + v_gap) + ((v_r({V(2)}) * V(40)) * v_u))));
                    (v_x = root[L"lerp"_k]({v_bb[L"x0"_k], (v_bb[L"x1"_k] - v_w), v_r({V(5)})}));
                }
                (v_x = root[L"clamp"_k]({v_x, (V(4) * v_u), ((v_W - v_w) - (V(4) * v_u))}));
                if(v_hitBB({v_x, v_y, (v_x + v_w), (v_y + v_h), v_bb, V(2)})){
                    continue;
                }
                if(V(v_r({V(6)}) < V(0.25))){
                    v_hollow.invoke(L"push"_k, {list({v_x, (v_y - (v_h * V(1.5))), (v_w * V(0.7)), (v_h * V(3.5))})});
                }else{
                    v_solid[V(std::floor(((v_r({V(7)}) * V(4))).number()))].invoke(L"push"_k, {list({v_x, v_y, v_w, v_h})});
                }
            }
            v_solid.invoke(L"forEach"_k, {formula([&](Arguments args104) mutable -> V {
                V v_l = args104[0];
                V v_k = args104[1];
                return v_rects({v_env, v_l, v_cols[v_k], (V(0.9) * v_o), V(v_k < V(2))});
            })});
            V sourceentry105 = v_hollow;
            for(V entry105 : sourceentry105.each()){
                verifyBudget();
                V v_hr = entry105;
                v_stroke({v_env, list({list({v_hr[V(0)], v_hr[V(1)]}), list({(v_hr[V(0)] + v_hr[V(2)]), v_hr[V(1)]}), list({(v_hr[V(0)] + v_hr[V(2)]), (v_hr[V(1)] + v_hr[V(3)])}), list({v_hr[V(0)], (v_hr[V(1)] + v_hr[V(3)])})}), v_sc[L"fg"_k], maximum({V(1), v_u}), (V(0.8) * v_o), V(false), record({{L"close"_k, V(true)}})});
            }
            if(([&](V t)->V{return bool(t) ? t : v_idle;})(V(v_burst > V(0.2)))){
                V v_r = formula([=](Arguments args106) mutable -> V {
                    V v_k = args106[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_st, V(99), v_k});
                });
                V v_right = V(v_r({V(1)}) < V(0.5));
                V v_x = (v_right ? (v_bb[L"x1"_k] + v_gap) : (v_bb[L"x0"_k] - v_gap));
                V v_y = root[L"lerp"_k]({v_bb[L"y0"_k], v_bb[L"y1"_k], v_r({V(2)})});
                v_label({v_env, (L"0x"_v + string((root[L"h"_k]({v_P[L"seed"_k], v_st, V(5)}) % V(65535)).invoke(L"toString"_k, {V(16)}).invoke(L"toUpperCase"_k).invoke(L"padStart"_k, {V(4), L"0"_v}))), v_x, (v_y - (V(10) * v_u)), record({{L"size"_k, (v_FS({v_env}) * V(0.75))}, {L"align"_k, (v_right ? L"left"_v : L"right"_v)}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_o}})});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"concentricSquares"_k) = record({
        {L"name"_k, L"同心四角"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args107) mutable -> V {
            V v_env = args107[0];
            V v_bb0 = args107[1];
            V v_P = args107[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item108 = v_env;
            V v_sc = item108[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_S = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.17)), (V(100) * v_u), (V(220) * v_u)});
            V v_sp = (v_P[L"corner"_k] ? v_cornerSpot({v_env, v_bb, (v_S * V(1.2)), (v_S * V(1.2)), v_P}) : v_nearBB({v_env, v_bb, (v_S * V(1.2)), (v_S * V(1.2)), v_P, (V(24) * v_u)}));
            V v_cx = v_sp[L"cx"_k];
            V v_cy = v_sp[L"cy"_k];
            V v_n = (V(5) + (v_P[L"n"_k] | V(0)));
            V v_lw = maximum({V(1), (V(1.2) * v_u)});
            V v_tunnel = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_s;
                V v_rot;
                V v_al = V(1);
                if(v_tunnel){
                    V v_f = (((v_i / v_n) + (v_env[L"ltb"_k] * V(0.18))) % V(1));
                    (v_s = ((v_S * V(0.5)) * (V(0.08) + (V(0.92) * v_f))));
                    (v_rot = (V(45) * (V(v_P[L"r"_k] > V(0.5)) ? V(1) : V(0))));
                    (v_al = V(std::sin(((V(3.141592653589793) * v_f)).number())));
                }else{
                    (v_s = ((v_S * V(0.5)) * (V(1) - ((v_i / v_n) * V(0.86)))));
                    (v_rot = ((v_i * (V(6) + (v_P[L"r"_k] * V(8)))) + ((v_env[L"ltb"_k] * V(7)) * (v_P[L"right"_k] ? V(1) : (-V(1))))));
                }
                V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.045))) / V(0.5))})});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_pts = list({});
                for(V v_k = V(0); V(v_k <= V(4)); (v_k++)){
                    verifyBudget();
                    V v_an = (((v_rot + V(45)) + (v_k * V(90))) * v_DEG);
                    v_pts.invoke(L"push"_k, {list({(v_cx + ((V(std::cos((v_an).number())) * v_s) * V(1.4142135623730951))), (v_cy + ((V(std::sin((v_an).number())) * v_s) * V(1.4142135623730951)))})});
                }
                v_stroke({v_env, v_part({v_pts, V(0), v_e}), (V(v_i == (v_P[L"n"_k] | V(0))) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (V(v_i == (v_P[L"n"_k] | V(0))) ? (v_lw * V(1.6)) : v_lw), ((v_a * v_al) * (V(0.45) + (V(0.55) * (V(1) - (v_i / v_n)))))});
            }
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (V(2.4) * v_u), v_sc[L"accent"_k], V(nullptr), V(0), (v_a * v_inE({v_env, V(0.3), V(0.3)})), V(false)});
            return {};
        })}
    }));
    (v_DEF.at(L"triangleSpin"_k) = record({
        {L"name"_k, L"回転三角"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args109) mutable -> V {
            V v_env = args109[0];
            V v_bb0 = args109[1];
            V v_P = args109[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item110 = v_env;
            V v_W = item110[L"W"_k];
            V v_H = item110[L"H"_k];
            V v_sc = item110[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})});
            V v_lw = maximum({V(1), (V(1.4) * v_u)});
            V v_tri = formula([=](Arguments args111) mutable -> V {
                V v_cx = args111[0];
                V v_cy = args111[1];
                V v_R = args111[2];
                V v_rot = args111[3];
                V v_p = list({});
                for(V v_k = V(0); V(v_k <= V(3)); (v_k++)){
                    verifyBudget();
                    V v_an = (((v_rot - V(90)) + (v_k * V(120))) * v_DEG);
                    v_p.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_an).number())) * v_R)), (v_cy + (V(std::sin((v_an).number())) * v_R))})});
                }
                return v_p;
            });
            V v_dir = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_rin = (V(std::hypot(((v_bw({v_bb}) / V(2))).number(), ((v_bh({v_bb}) / V(2))).number())) + (V(18) * v_u));
            if(([&](V t)->V{return bool(t) ? V((v_rin * V(2)) < (maximum({v_W, v_H}) * V(0.62))) : t;})(v_P[L"big"_k])){
                V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
                V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
                V v_R = ((v_rin * V(2)) * (V(1) + (V(0.08) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
                V v_rot = ((v_dir * (((V(1) - v_e) * (-V(70))) + (v_env[L"ltb"_k] * V(5)))) + (v_P[L"r"_k] * V(120)));
                if(V(v_env[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_stroke({v_env, v_part({v_tri({v_cx, v_cy, v_R, v_rot}), V(0), v_e}), v_sc[L"fg"_k], v_lw, (V(0.75) * v_o)});
                v_stroke({v_env, v_part({v_tri({v_cx, v_cy, (v_R * V(1.07)), (((-v_rot) * V(0.6)) + V(60))}), V(0), v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.12)) / V(0.6))})})}), (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), v_lw, (V(0.45) * v_o)});
                return V{};
            }
            V v_S = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.19)), (V(110) * v_u), (V(230) * v_u)});
            V v_sp = (v_P[L"corner"_k] ? v_cornerSpot({v_env, v_bb, v_S, v_S, v_P}) : v_nearBB({v_env, v_bb, v_S, v_S, v_P, (V(24) * v_u)}));
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_cx = v_sp[L"cx"_k];
            V v_cy = (v_sp[L"cy"_k] + (v_S * V(0.06)));
            V v_R = (v_S * V(0.42));
            V v_r1 = ((v_dir * ((v_env[L"ltb"_k] * V(16)) + ((V(1) - v_e) * (-V(90))))) + (v_P[L"r"_k] * V(120)));
            V v_r2 = (((-v_dir) * ((v_env[L"ltb"_k] * V(24)) + ((V(1) - v_e) * (-V(140))))) + V(60));
            v_stroke({v_env, v_part({v_tri({v_cx, v_cy, v_R, v_r1}), V(0), v_e}), v_sc[L"fg"_k], (v_lw * V(1.1)), v_a});
            v_stroke({v_env, v_part({v_tri({v_cx, v_cy, (v_R * V(0.62)), v_r2}), V(0), v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.6))})})}), v_sc[L"sub"_k], v_lw, (V(0.8) * v_a)});
            V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.25)) / V(0.35))}), V(1.8)});
            if(V(v_q > V(0))){
                V v_an = ((((v_env[L"ltb"_k] * V(50)) * v_dir) + (v_P[L"r"_k] * V(360))) * v_DEG);
                V v_rr = (v_R * V(1.18));
                v_polys({v_env, list({v_tri({(v_cx + (V(std::cos((v_an).number())) * v_rr)), (v_cy + (V(std::sin((v_an).number())) * v_rr)), ((v_R * V(0.13)) * v_q), ((v_env[L"ltb"_k] * V(90)) * v_dir)})}), v_sc[L"accent"_k], v_a, V(true)});
            }
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (V(2.2) * v_u), v_sc[L"accent"_k], V(nullptr), V(0), (v_a * v_e), V(false)});
            return {};
        })}
    }));
    V v_superR = formula([=](Arguments args112) mutable -> V {
        V v_a = args112[0];
        V v_b = args112[1];
        V v_p = args112[2];
        V v_th = args112[3];
        V v_c = V(std::abs((V(std::cos((v_th).number()))).number()));
        V v_s = V(std::abs((V(std::sin((v_th).number()))).number()));
        return (V(1) / V(std::pow(((V(std::pow(((v_c / v_a)).number(), (v_p).number())) + V(std::pow(((v_s / v_b)).number(), (v_p).number())))).number(), ((V(1) / v_p)).number())));
    });
    (v_DEF.at(L"lineBurst"_k) = record({
        {L"name"_k, L"放射線"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1.1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V v_bb0 = args113[1];
            V v_P = args113[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item114 = v_env;
            V v_sc = item114[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003))))){
                return V{};
            }
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_pad = ((V(18) * v_u) + (v_bh({v_bb}) * V(0.14)));
            V v_A = (((v_bw({v_bb}) / V(2)) * V(1.08)) + v_pad);
            V v_B = (((v_bh({v_bb}) / V(2)) * V(1.12)) + v_pad);
            V v_M = V(180);
            V v_pts = list({});
            V v_cum = list({V(0)});
            for(V v_i = V(0); V(v_i <= v_M); (v_i++)){
                verifyBudget();
                V v_th = ((v_i / v_M) * v_TAU);
                V v_r = v_superR({v_A, v_B, V(4), v_th});
                v_pts.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_th).number())) * v_r)), (v_cy + (V(std::sin((v_th).number())) * v_r))})});
                if(v_i){
                    v_cum.invoke(L"push"_k, {(v_cum[(v_i - V(1))] + V(std::hypot(((v_pts[v_i][V(0)] - v_pts[(v_i - V(1))][V(0)])).number(), ((v_pts[v_i][V(1)] - v_pts[(v_i - V(1))][V(1)])).number())))});
                }
            }
            V v_L = v_cum[v_M];
            V v_N = round((root[L"clamp"_k]({(v_L / (V(34) * v_u)), V(24), V(76)}) * (V(0.8) + (V(0.1) * (v_P[L"n"_k] | V(0))))));
            V v_beat = (v_env[L"beat"_k] ? V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(7))).number())) : (V(0.5) + (V(0.5) * V(std::sin(((v_env[L"ltb"_k] * V(5))).number())))));
            V v_main = list({});
            V v_acc = list({});
            V v_pOut = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_j = V(1);
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_s = ((((v_i + V(0.5)) + (root[L"rs"_k]({v_P[L"seed"_k], v_i, V(1)}) * V(0.3))) / v_N) * v_L);
                while(([&](V t)->V{return bool(t) ? V(v_cum[v_j] < v_s) : t;})(V(v_j < v_M))){
                    verifyBudget();
                    (v_j++);
                }
                V v_k = ((v_s - v_cum[(v_j - V(1))]) / maximum({V(0.000001), (v_cum[v_j] - v_cum[(v_j - V(1))])}));
                V v_p = v_L2({v_pts[(v_j - V(1))], v_pts[v_j], v_k});
                V v_tx = (v_pts[v_j][V(0)] - v_pts[(v_j - V(1))][V(0)]);
                V v_ty = (v_pts[v_j][V(1)] - v_pts[(v_j - V(1))][V(1)]);
                V v_tl = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot((v_tx).number(), (v_ty).number())));
                (v_tx /= v_tl);
                (v_ty /= v_tl);
                V v_nx = v_ty;
                V v_ny = (-v_tx);
                if(V(((v_nx * (v_p[V(0)] - v_cx)) + (v_ny * (v_p[V(1)] - v_cy))) < V(0))){
                    (v_nx = (-v_nx));
                    (v_ny = (-v_ny));
                }
                V v_len = (((root[L"rr"_k]({V(10), V(30), v_P[L"seed"_k], v_i, V(3)}) * v_u) * (v_P[L"big"_k] ? V(1.5) : V(1))) * (V(1) + ((V(0.2) * v_beat) * root[L"r"_k]({v_P[L"seed"_k], v_i, V(4)}))));
                V v_sE = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (root[L"r"_k]({v_P[L"seed"_k], v_i, V(5)}) * V(0.18))) / V(0.35))})});
                if(V(v_sE <= V(0))){
                    continue;
                }
                V v_d0 = (((root[L"r"_k]({v_P[L"seed"_k], v_i, V(2)}) * V(8)) * v_u) + ((v_pOut * V(60)) * v_u));
                V v_d1 = (v_d0 + (v_len * v_sE));
                (V((v_i % V(6)) == V(0)) ? v_acc : v_main).invoke(L"push"_k, {list({(v_p[V(0)] + (v_nx * v_d0)), (v_p[V(1)] + (v_ny * v_d0)), (v_p[V(0)] + (v_nx * v_d1)), (v_p[V(1)] + (v_ny * v_d1))})});
            }
            v_segs({v_env, v_main, v_sc[L"fg"_k], (V(1.6) * v_u), (V(0.85) * v_o), V(false), L"round"_v});
            v_segs({v_env, v_acc, v_sc[L"accent"_k], (V(2.4) * v_u), v_o, V(false), L"round"_v});
            return {};
        })}
    }));
    (v_DEF.at(L"plusGrid"_k) = record({
        {L"name"_k, L"プラス格子"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args115) mutable -> V {
            V v_env = args115[0];
            V v_bb0 = args115[1];
            V v_P = args115[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item116 = v_env;
            V v_sc = item116[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_cols = ((V(4) + (v_P[L"n"_k] | V(0))) + ((v_P[L"v"_k] | V(0)) % V(3)));
            V v_rows = ((V(2) + ((v_P[L"v"_k] | V(0)) % V(2))) + (v_P[L"big"_k] ? V(1) : V(0)));
            V v_s = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.034)), (V(24) * v_u), (V(44) * v_u)});
            V v_ps = (v_s * V(0.22));
            V v_w = (((v_cols - V(1)) * v_s) + (v_ps * V(2)));
            V v_h = (((v_rows - V(1)) * v_s) + (v_ps * V(2)));
            V v_sp = (v_P[L"corner"_k] ? v_cornerSpot({v_env, v_bb, v_w, v_h, v_P}) : v_nearBB({v_env, v_bb, v_w, v_h, v_P, (V(26) * v_u)}));
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_list = list({});
            V v_hl = (V(std::floor((((v_env[L"ltb"_k] * V(7)) + (v_P[L"r"_k] * V(50)))).number())) % (v_cols * v_rows));
            V v_hx = V(0);
            V v_hy = V(0);
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - ((v_i + v_j) * V(0.03))) / V(0.3))}), V(2)});
                    if(V(v_q <= V(0))){
                        continue;
                    }
                    V v_x = ((v_sp[L"x"_k] + v_ps) + (v_i * v_s));
                    V v_y = ((v_sp[L"y"_k] + v_ps) + (v_j * v_s));
                    V v_k = (v_ps * v_q);
                    if(([&](V t)->V{return bool(t) ? V(v_env[L"lt"_k] > V(0.5)) : t;})(V(((v_j * v_cols) + v_i) == v_hl))){
                        (v_hx = v_x);
                        (v_hy = v_y);
                        continue;
                    }
                    v_list.invoke(L"push"_k, {list({(v_x - v_k), v_y, (v_x + v_k), v_y}), list({v_x, (v_y - v_k), v_x, (v_y + v_k)})});
                }
            }
            v_segs({v_env, v_list, v_sc[L"sub"_k], maximum({V(1), (V(1.3) * v_u)}), v_a});
            if(v_hx){
                V v_k = (v_ps * V(1.5));
                v_segs({v_env, list({list({(v_hx - v_k), (v_hy - v_k), (v_hx + v_k), (v_hy + v_k)}), list({(v_hx - v_k), (v_hy + v_k), (v_hx + v_k), (v_hy - v_k)})}), v_sc[L"accent"_k], (V(1.8) * v_u), v_a});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"guides"_k) = record({
        {L"name"_k, L"ガイド線"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args117) mutable -> V {
            V v_env = args117[0];
            V v_bb0 = args117[1];
            V v_P = args117[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item118 = v_env;
            V v_W = item118[L"W"_k];
            V v_H = item118[L"H"_k];
            V v_sc = item118[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_pad = ((V(10) * v_u) + (v_bh({v_bb}) * V(0.05)));
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})});
            V v_lw = maximum({V(1), (V(1.1) * v_u)});
            V v_X0 = (v_bb[L"x0"_k] - v_pad);
            V v_X1 = (v_bb[L"x1"_k] + v_pad);
            V v_Y0 = (v_bb[L"y0"_k] - v_pad);
            V v_Y1 = (v_bb[L"y1"_k] + v_pad);
            V v_cx = ((v_X0 + v_X1) / V(2));
            V v_cy = ((v_Y0 + v_Y1) / V(2));
            V v_col = (v_P[L"accent"_k] ? v_sc[L"accent"_k] : (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_sc[L"bg"_k]}) > V(2)) : t;})(v_sc[L"accent2"_k]) ? v_sc[L"accent2"_k] : v_sc[L"accent"_k]));
            V v_hw = ((v_W * V(0.55)) * v_e);
            V v_hh = ((v_H * V(0.55)) * v_e);
            V v_a = (V(0.75) * v_o);
            V v_vert = ([&](V t)->V{return bool(t) ? t : V(v_bh({v_bb}) > v_bw({v_bb}));})(([&](V t)->V{return bool(t) ? t : V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));})(v_P[L"big"_k]));
            V sourceentry119 = list({v_Y0, v_Y1});
            for(V entry119 : sourceentry119.each()){
                verifyBudget();
                V v_y = entry119;
                if(([&](V t)->V{return bool(t) ? V(v_y < v_H) : t;})(V(v_y > V(0)))){
                    v_dash({v_env, (v_cx - v_hw), v_y, (v_cx + v_hw), v_y, (V(7) * v_u), (V(5) * v_u), v_col, v_lw, v_a});
                }
            }
            if(v_vert){
                V sourceentry120 = list({v_X0, v_X1});
                for(V entry120 : sourceentry120.each()){
                    verifyBudget();
                    V v_x = entry120;
                    if(([&](V t)->V{return bool(t) ? V(v_x < v_W) : t;})(V(v_x > V(0)))){
                        v_dash({v_env, v_x, (v_cy - v_hh), v_x, (v_cy + v_hh), (V(7) * v_u), (V(5) * v_u), v_col, v_lw, v_a});
                    }
                }
            }
            V v_ea = (v_inE({v_env, V(0.3), V(0.3)}) * v_o);
            V v_hs = (V(3.5) * v_u);
            V sourceentry121 = list({list({v_X0, v_Y0}), list({v_X1, v_Y0}), list({v_X0, v_Y1}), list({v_X1, v_Y1})});
            for(V entry121 : sourceentry121.each()){
                verifyBudget();
                V item122 = entry121;
                V v_x = item122[0u];
                V v_y = item122[1u];
                v_stroke({v_env, list({list({(v_x - v_hs), (v_y - v_hs)}), list({(v_x + v_hs), (v_y - v_hs)}), list({(v_x + v_hs), (v_y + v_hs)}), list({(v_x - v_hs), (v_y + v_hs)})}), v_sc[L"fg"_k], v_lw, v_ea, V(false), record({{L"close"_k, V(true)}})});
            }
            V v_fs = (v_FS({v_env}) * V(0.75));
            V v_m = (v_MG({v_env}) * V(0.5));
            v_label({v_env, (L"Y "_v + string(v_pad2({v_Y0, V(4)}))), v_m, (v_Y0 - (v_fs * V(0.8))), record({{L"size"_k, v_fs}, {L"color"_k, v_col}, {L"alpha"_k, v_ea}})});
            v_label({v_env, (L"Y "_v + string(v_pad2({v_Y1, V(4)}))), v_m, (v_Y1 + (v_fs * V(0.9))), record({{L"size"_k, v_fs}, {L"color"_k, v_col}, {L"alpha"_k, v_ea}})});
            if(v_vert){
                v_label({v_env, (L"X "_v + string(v_pad2({v_X1, V(4)}))), (v_X1 + (V(6) * v_u)), (v_m + (v_fs * V(0.6))), record({{L"size"_k, v_fs}, {L"color"_k, v_col}, {L"alpha"_k, v_ea}})});
            }
            return {};
        })}
    }));
    bindFormula(v_freeBand, [=](Arguments args123) mutable -> V {
        V v_env = args123[0];
        V v_bb = args123[1];
        V v_low = args123[2];
        V item124 = v_env;
        V v_H = item124[L"H"_k];
        V v_m = v_MG({v_env});
        V v_above = (v_bb[L"y0"_k] - (v_m * V(0.5)));
        V v_below = ((v_H - (v_m * V(0.5))) - v_bb[L"y1"_k]);
        V v_lo = v_low;
        if(([&](V t)->V{return bool(t) ? V((v_lo ? v_above : v_below) > (v_lo ? v_below : v_above)) : t;})(V((v_lo ? v_below : v_above) < (V(60) * v_U({v_env}))))){
            (v_lo = V(!v_lo));
        }
        V v_room = (v_lo ? v_below : v_above);
        V v_d = minimum({(v_room * V(0.5)), ((V(40) * v_U({v_env})) + (v_room * V(0.22)))});
        return record({{L"low"_k, v_lo}, {L"room"_k, v_room}, {L"y"_k, (v_lo ? (v_bb[L"y1"_k] + v_d) : (v_bb[L"y0"_k] - v_d))}});
    });
    (v_DEF.at(L"waveLine"_k) = record({
        {L"name"_k, L"波線"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args125) mutable -> V {
            V v_env = args125[0];
            V v_bb0 = args125[1];
            V v_P = args125[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item126 = v_env;
            V v_W = item126[L"W"_k];
            V v_sc = item126[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fb = v_freeBand({v_env, v_bb, V(!V(!v_P[L"low"_k]))});
            if(V(v_fb[L"room"_k] < (V(30) * v_u))){
                return V{};
            }
            V v_A = root[L"clamp"_k]({(v_fb[L"room"_k] * V(0.1)), (V(5) * v_u), (V(14) * v_u)});
            V v_lam = root[L"clamp"_k]({(minimum({v_W, v_env[L"H"_k]}) * V(0.07)), (V(44) * v_u), (V(96) * v_u)});
            V v_dir = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_ph = ((v_env[L"ltb"_k] * V(2.4)) * v_dir);
            V v_x0 = v_m;
            V v_x1 = (v_W - v_m);
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.7))})});
            V v_pOut = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_mk = formula([=](Arguments args127) mutable -> V {
                V v_amp = args127[0];
                V v_off = args127[1];
                V v_p = list({});
                for(V v_x = v_x0; V(v_x <= (v_x1 + V(0.1))); (v_x += (V(6) * v_u))){
                    verifyBudget();
                    V v_env2 = minimum({V(1), ((v_x - v_x0) / (v_lam * V(1.5))), ((v_x1 - v_x) / (v_lam * V(1.5)))});
                    v_p.invoke(L"push"_k, {list({v_x, (v_fb[L"y"_k] + ((V(std::sin(((((((v_x - v_x0) / v_lam) * v_TAU) + v_ph) + v_off)).number())) * v_amp) * v_env2))})});
                }
                return v_p;
            });
            if(V(((v_P[L"v"_k] | V(0)) % V(3)) == V(2))){
                V v_pts = v_mk({v_A, V(0)});
                V v_d = list({});
                for(V v_i = V(0); V(v_i < v_pts[L"length"_k]); (v_i += V(2))){
                    verifyBudget();
                    V v_f = (v_i / v_pts[L"length"_k]);
                    if(([&](V t)->V{return bool(t) ? V(v_f >= v_pOut) : t;})(V(v_f <= v_e))){
                        v_d.invoke(L"push"_k, {list({v_pts[v_i][V(0)], v_pts[v_i][V(1)], (V(1.8) * v_u)})});
                    }
                }
                v_dots({v_env, v_d, v_sc[L"fg"_k], (V(0.85) * v_o)});
            }else{
                v_stroke({v_env, v_part({v_mk({v_A, V(0)}), v_pOut, v_e}), v_sc[L"fg"_k], (V(1.4) * v_u), (V(0.85) * v_o)});
                v_stroke({v_env, v_part({v_mk({(v_A * V(0.55)), (V(3.141592653589793) * V(0.6))}), v_pOut, v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.12)) / V(0.7))})})}), (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), maximum({V(1), v_u}), (V(0.6) * v_o)});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"spiralLine"_k) = record({
        {L"name"_k, L"渦巻き"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args128) mutable -> V {
            V v_env = args128[0];
            V v_bb0 = args128[1];
            V v_P = args128[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item129 = v_env;
            V v_sc = item129[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.085)), (V(54) * v_u), (V(104) * v_u)});
            V v_sp = v_nearBB({v_env, v_bb, (v_R * V(2.3)), (v_R * V(2.3)), v_P, (V(20) * v_u)});
            V v_cx = v_sp[L"cx"_k];
            V v_cy = v_sp[L"cy"_k];
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_turns = (V(3) + ((v_P[L"n"_k] | V(0)) * V(0.5)));
            V v_pts = list({});
            V v_sq = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_rot = ((((v_env[L"ltb"_k] * V(18)) * (v_P[L"right"_k] ? V(1) : (-V(1)))) * v_DEG) + (v_P[L"r"_k] * v_TAU));
            if(v_sq){
                V v_n = round((v_turns * V(4)));
                V v_d = (v_R / (v_n / V(2)));
                V v_x = V(0);
                V v_y = V(0);
                v_pts.invoke(L"push"_k, {list({V(0), V(0)})});
                for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                    verifyBudget();
                    V v_L = (v_d * (V(std::floor(((v_k / V(2))).number())) + V(1)));
                    V v_dirs = list({list({V(1), V(0)}), list({V(0), V(1)}), list({(-V(1)), V(0)}), list({V(0), (-V(1))})})[(v_k % V(4))];
                    (v_x += (v_dirs[V(0)] * v_L));
                    (v_y += (v_dirs[V(1)] * v_L));
                    v_pts.invoke(L"push"_k, {list({v_x, v_y})});
                }
            }else{
                V v_M = round((v_turns * V(40)));
                for(V v_k = V(0); V(v_k <= v_M); (v_k++)){
                    verifyBudget();
                    V v_th = (((v_k / v_M) * v_turns) * v_TAU);
                    V v_r = ((v_R * v_k) / v_M);
                    v_pts.invoke(L"push"_k, {list({(V(std::cos((v_th).number())) * v_r), (V(std::sin((v_th).number())) * v_r)})});
                }
            }
            V v_tp = v_pts.invoke(L"map"_k, {formula([&](Arguments args130) mutable -> V {
                V item131 = args130[0];
                V v_x = item131[0u];
                V v_y = item131[1u];
                return list({((v_cx + (v_x * V(std::cos((v_rot).number())))) - (v_y * V(std::sin((v_rot).number())))), ((v_cy + (v_x * V(std::sin((v_rot).number())))) + (v_y * V(std::cos((v_rot).number()))))});
            })});
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.7))})});
            V v_pOut = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_seg = v_part({v_tp, v_pOut, v_e});
            v_stroke({v_env, v_seg, v_sc[L"fg"_k], (V(1.4) * v_u), (V(0.85) * v_a), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
            if(v_seg[L"length"_k]){
                V v_q = v_seg[(v_seg[L"length"_k] - V(1))];
                v_env.invoke(L"circle"_k, {v_q[V(0)], v_q[V(1)], (V(3.2) * v_u), v_sc[L"accent"_k], V(nullptr), V(0), v_a, V(false)});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"halftonePatch"_k) = record({
        {L"name"_k, L"網点"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args132) mutable -> V {
            V v_env = args132[0];
            V v_bb = args132[1];
            V v_P = args132[2];
            V item133 = v_env;
            V v_W = item133[L"W"_k];
            V v_H = item133[L"H"_k];
            V v_sc = item133[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003))))){
                return V{};
            }
            V v_sx = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_sy = (v_P[L"low"_k] ? V(1) : (-V(1)));
            V v_ox = (V(v_sx > V(0)) ? v_W : V(0));
            V v_oy = (V(v_sy > V(0)) ? v_H : V(0));
            V v_pw = (v_W * root[L"rr"_k]({V(0.38), V(0.58), v_P[L"seed"_k], V(1)}));
            V v_ph = (v_H * root[L"rr"_k]({V(0.38), V(0.6), v_P[L"seed"_k], V(2)}));
            V v_g = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.018)), (V(12) * v_u), (V(22) * v_u)});
            while(V(((v_pw / v_g) * (v_ph / v_g)) > V(1100))){
                verifyBudget();
                (v_g *= V(1.15));
            }
            V v_col = (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"sub"_k]);
            V v_al = (((v_P[L"accent"_k] ? V(0.3) : V(0.2)) * (v_dark({v_env}) ? V(1) : V(0.8))) * v_o);
            V v_lines = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_grow = (root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.7))}) * V(1.3));
            V v_f = formula([=](Arguments args134) mutable -> V {
                V v_x = args134[0];
                V v_y = args134[1];
                V v_d = V(std::hypot((((v_x - v_ox) / v_pw)).number(), (((v_y - v_oy) / v_ph)).number()));
                return (root[L"clamp"_k]({(V(1) - v_d)}) * root[L"clamp"_k]({((v_grow - v_d) * V(3))}));
            });
            if(v_lines){
                V v_list = list({});
                for(V v_y = (v_oy - ((v_sy * v_g) * V(0.5))); V(V(std::abs(((v_y - v_oy)).number())) < v_ph); (v_y -= (v_sy * v_g))){
                    verifyBudget();
                    V v_top = list({});
                    V v_bot = list({});
                    for(V v_x = v_ox; V(V(std::abs(((v_x - v_ox)).number())) <= v_pw); (v_x -= ((v_sx * v_g) * V(0.5)))){
                        verifyBudget();
                        V v_t = ((v_g * V(0.46)) * V(std::pow((v_f({v_x, v_y})).number(), (V(1.1)).number())));
                        v_top.invoke(L"push"_k, {list({v_x, (v_y - v_t)})});
                        v_bot.invoke(L"push"_k, {list({v_x, (v_y + v_t)})});
                    }
                    v_list.invoke(L"push"_k, {v_top.invoke(L"concat"_k, {v_bot.invoke(L"reverse"_k)})});
                }
                v_polys({v_env, v_list, v_col, v_al});
            }else{
                V v_list = list({});
                V v_row = V(0);
                for(V v_y = (v_oy - ((v_sy * v_g) * V(0.5))); V(V(std::abs(((v_y - v_oy)).number())) < v_ph); ((v_y -= (v_sy * v_g)), (v_row++))){
                    verifyBudget();
                    for(V v_x = (v_ox - (v_sx * ((v_row % V(2)) ? v_g : (v_g * V(0.5))))); V(V(std::abs(((v_x - v_ox)).number())) <= v_pw); (v_x -= (v_sx * v_g))){
                        verifyBudget();
                        V v_r = ((v_g * V(0.5)) * V(std::pow((v_f({v_x, v_y})).number(), (V(1.2)).number())));
                        if(V(v_r > V(0.4))){
                            v_list.invoke(L"push"_k, {list({v_x, v_y, v_r})});
                        }
                    }
                }
                v_dots({v_env, v_list, v_col, v_al});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"checkerStrip"_k) = record({
        {L"name"_k, L"市松の帯"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args135) mutable -> V {
            V v_env = args135[0];
            V v_bb0 = args135[1];
            V v_P = args135[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item136 = v_env;
            V v_W = item136[L"W"_k];
            V v_sc = item136[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_v = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_rows = (V(v_v == V(1)) ? V(3) : (V(v_v == V(2)) ? V(1) : V(2)));
            V v_c = root[L"clamp"_k]({(minimum({v_W, v_env[L"H"_k]}) * V(0.016)), (V(10) * v_u), (V(18) * v_u)});
            V v_L = minimum({(v_W * V(0.32)), (V(400) * v_u)});
            V v_h = (v_rows * v_c);
            V v_sp = v_cornerSpot({v_env, v_bb, v_L, (v_h + (V(v_v == V(2)) ? (V(10) * v_u) : V(0))), v_P, V(1)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_x0 = v_sp[L"x"_k];
            V v_y0 = (v_sp[L"y"_k] + (V(v_v == V(2)) ? (V(5) * v_u) : V(0)));
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.55))})});
            V v_vis = (v_L * v_e);
            V v_off = ((((v_env[L"ltb"_k] * v_c) * V(1.6)) * (v_P[L"right"_k] ? (-V(1)) : V(1))) % (V(2) * v_c));
            V v_list = list({});
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                for(V v_i = (-V(2)); V((v_i * v_c) < (v_L + (V(2) * v_c))); (v_i++)){
                    verifyBudget();
                    if(V(((v_i + v_j) % V(2)) != V(0))){
                        continue;
                    }
                    V v_x = ((v_x0 + (v_i * v_c)) + v_off);
                    V v_w = v_c;
                    V v_k = (V(v_v == V(1)) ? root[L"clamp"_k]({(V(1) - (((v_i * v_c) / v_L) * V(0.95)))}) : V(1));
                    V v_cw = (v_w * v_k);
                    V v_ch = (v_c * v_k);
                    V v_cx0 = (v_x + ((v_w - v_cw) / V(2)));
                    V v_xa = maximum({v_cx0, v_x0});
                    V v_xb = minimum({(v_cx0 + v_cw), (v_x0 + v_vis)});
                    if(V(v_xb <= v_xa)){
                        continue;
                    }
                    v_list.invoke(L"push"_k, {list({v_xa, ((v_y0 + (v_j * v_c)) + ((v_c - v_ch) / V(2))), (v_xb - v_xa), v_ch})});
                }
            }
            v_rects({v_env, v_list, (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (V(0.9) * v_a)});
            if(V(v_v == V(2))){
                V v_lw = maximum({V(1), v_u});
                v_segs({v_env, list({list({v_x0, (v_y0 - (V(5) * v_u)), (v_x0 + v_vis), (v_y0 - (V(5) * v_u))}), list({v_x0, ((v_y0 + v_h) + (V(5) * v_u)), (v_x0 + v_vis), ((v_y0 + v_h) + (V(5) * v_u))})}), v_sc[L"fg"_k], v_lw, (V(0.8) * v_a)});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"beatRing"_k) = record({
        {L"name"_k, L"拍の輪"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args137) mutable -> V {
            V v_env = args137[0];
            V v_bb = args137[1];
            V v_P = args137[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V item138 = v_env;
            V v_W = item138[L"W"_k];
            V v_H = item138[L"H"_k];
            V v_sc = item138[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = (v_outE({v_env}) * v_inE({v_env, V(0.4), V(0), v_E[L"outCubic"_k]}));
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_since;
            V v_len;
            if(v_env[L"beat"_k]){
                (v_since = v_env[L"beat"_k][L"since"_k]);
                (v_len = v_env[L"beat"_k][L"len"_k]);
            }else{
                (v_len = V(0.5));
                (v_since = (((v_env[L"ltb"_k] % v_len) + v_len) % v_len));
            }
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_r0 = (minimum({v_W, v_H}) * V(0.2));
            V v_r1 = (V(std::hypot((v_W).number(), (v_H).number())) * V(0.55));
            V v_col = (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"sub"_k]);
            V v_base = ((v_P[L"accent"_k] ? V(0.45) : V(0.4)) * v_o);
            V v_dashed = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                V v_p = ((v_since + (v_k * v_len)) / (v_len * V(3)));
                if(V(v_p >= V(1))){
                    continue;
                }
                V v_r = root[L"lerp"_k]({v_r0, v_r1, v_E[L"outCubic"_k]({v_p})});
                V v_al = (v_base * V(std::pow(((V(1) - v_p)).number(), (V(1.6)).number())));
                if(v_dashed){
                    for(V v_s = V(0); V(v_s < V(48)); (v_s++)){
                        verifyBudget();
                        v_env.invoke(L"arc"_k, {v_cx, v_cy, v_r, (v_s * V(7.5)), ((v_s * V(7.5)) + V(4)), v_col, (V(1.4) * v_u), v_al, V(false)});
                    }
                }else{
                    v_env.invoke(L"circle"_k, {v_cx, v_cy, v_r, V(nullptr), v_col, ((V(1) + (V(1.5) * (V(1) - v_p))) * v_u), v_al, V(false)});
                }
            }
            V v_pulse = V(std::exp((((-v_since) * V(9))).number()));
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_r0 * (V(1) + (V(0.03) * v_pulse))), V(nullptr), v_col, ((V(1) + (V(2.2) * v_pulse)) * v_u), (v_base * V(0.6)), V(false)});
            return {};
        })}
    }));
    (v_DEF.at(L"orbitDots"_k) = record({
        {L"name"_k, L"周回する点"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args139) mutable -> V {
            V v_env = args139[0];
            V v_bb0 = args139[1];
            V v_P = args139[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item140 = v_env;
            V v_W = item140[L"W"_k];
            V v_sc = item140[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_tall = V(v_bh({v_bb}) > (v_bw({v_bb}) * V(1.2)));
            V v_rx = (v_tall ? maximum({(v_bw({v_bb}) * V(0.9)), (V(50) * v_u)}) : minimum({(((v_bw({v_bb}) / V(2)) + (V(50) * v_u)) + (v_bw({v_bb}) * V(0.08))), (v_W * V(0.47))}));
            V v_ry = (v_tall ? minimum({(((v_bh({v_bb}) / V(2)) + (V(50) * v_u)) + (v_bh({v_bb}) * V(0.08))), (v_env[L"H"_k] * V(0.47))}) : maximum({(v_bh({v_bb}) * V(0.9)), (V(50) * v_u)}));
            V v_tilt = (((v_P[L"r"_k] - V(0.5)) * V(22)) * v_DEG);
            V v_ct = V(std::cos((v_tilt).number()));
            V v_st = V(std::sin((v_tilt).number()));
            V v_pt = formula([=](Arguments args141) mutable -> V {
                V v_th = args141[0];
                V v_x = (V(std::cos((v_th).number())) * v_rx);
                V v_y = (V(std::sin((v_th).number())) * v_ry);
                return list({((v_cx + (v_x * v_ct)) - (v_y * v_st)), ((v_cy + (v_x * v_st)) + (v_y * v_ct))});
            });
            V v_pad = (V(8) * v_u);
            V v_inside = formula([=](Arguments args142) mutable -> V {
                V v_p = args142[0];
                return ([&](V t)->V{return bool(t) ? V(v_p[V(1)] < (v_bb[L"y1"_k] + v_pad)) : t;})(([&](V t)->V{return bool(t) ? V(v_p[V(1)] > (v_bb[L"y0"_k] - v_pad)) : t;})(([&](V t)->V{return bool(t) ? V(v_p[V(0)] < (v_bb[L"x1"_k] + v_pad)) : t;})(V(v_p[V(0)] > (v_bb[L"x0"_k] - v_pad)))));
            });
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.7))})});
            V v_th0 = (v_P[L"r"_k] * v_TAU);
            V v_M = V(160);
            V v_segsL = list({});
            V v_prev = V(nullptr);
            for(V v_k = V(0); V(v_k <= (v_M * v_e)); (v_k++)){
                verifyBudget();
                V v_p = v_pt({(v_th0 + ((v_k / v_M) * v_TAU))});
                if(([&](V t)->V{return bool(t) ? V(!v_inside({v_prev})) : t;})(([&](V t)->V{return bool(t) ? V(!v_inside({v_p})) : t;})(v_prev))){
                    v_segsL.invoke(L"push"_k, {list({v_prev[V(0)], v_prev[V(1)], v_p[V(0)], v_p[V(1)]})});
                }
                (v_prev = v_p);
            }
            v_segs({v_env, v_segsL, v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.55) * v_o)});
            V v_nd = (V(2) + ((v_P[L"n"_k] | V(0)) % V(3)));
            V v_dir = (v_P[L"right"_k] ? V(1) : (-V(1)));
            for(V v_d = V(0); V(v_d < v_nd); (v_d++)){
                verifyBudget();
                V v_w = (((V(0.35) + (v_d * V(0.22))) * v_dir) * (V(1) + (V(2) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
                V v_th = ((v_th0 + ((v_d * v_TAU) / v_nd)) + (v_env[L"ltb"_k] * v_w));
                V v_sz = ((V(v_d == V(0)) ? V(5) : V(3.2)) * v_u);
                V v_trail = list({});
                for(V v_k = V(0); V(v_k < V(10)); (v_k++)){
                    verifyBudget();
                    V v_a1 = (v_th - ((v_k * V(0.045)) * sign(v_w)));
                    V v_a2 = (v_th - (((v_k + V(1)) * V(0.045)) * sign(v_w)));
                    V v_p1 = v_pt({v_a1});
                    V v_p2 = v_pt({v_a2});
                    if(([&](V t)->V{return bool(t) ? V(!v_inside({v_p2})) : t;})(V(!v_inside({v_p1})))){
                        v_trail.invoke(L"push"_k, {list({v_p1, v_p2, (V(1) - (v_k / V(10)))})});
                    }
                }
                V sourceentry143 = v_trail;
                for(V entry143 : sourceentry143.each()){
                    verifyBudget();
                    V item144 = entry143;
                    V v_p1 = item144[0u];
                    V v_p2 = item144[1u];
                    V v_f = item144[2u];
                    v_stroke({v_env, list({v_p1, v_p2}), (V(v_d == V(0)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), ((v_sz * V(0.8)) * v_f), (((V(0.6) * v_f) * v_o) * v_e)});
                }
                V v_p = v_pt({v_th});
                if(V(!v_inside({v_p}))){
                    v_env.invoke(L"circle"_k, {v_p[V(0)], v_p[V(1)], (v_sz * v_e), (V(v_d == V(0)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), V(nullptr), V(0), v_o, V(false)});
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"constellation"_k) = record({
        {L"name"_k, L"星座"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args145) mutable -> V {
            V v_env = args145[0];
            V v_bb0 = args145[1];
            V v_P = args145[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item146 = v_env;
            V v_sc = item146[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_w = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.3)), (V(190) * v_u), (V(340) * v_u)});
            V v_h = (v_w * V(0.62));
            V v_sp = (v_P[L"corner"_k] ? v_cornerSpot({v_env, v_bb, v_w, v_h, v_P}) : v_nearBB({v_env, v_bb, v_w, v_h, v_P, (V(30) * v_u)}));
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_n = (V(5) + (v_P[L"n"_k] | V(0)));
            V v_cells = list({});
            for(V v_i = V(0); V(v_i < V(12)); (v_i++)){
                verifyBudget();
                v_cells.invoke(L"push"_k, {list({(v_i % V(4)), V(std::floor(((v_i / V(4))).number())), root[L"r"_k]({v_P[L"seed"_k], v_i, V(1)})})});
            }
            v_cells.invoke(L"sort"_k, {formula([&](Arguments args147) mutable -> V {
                V v_a = args147[0];
                V v_b = args147[1];
                return (v_a[V(2)] - v_b[V(2)]);
            })});
            V v_raw = v_cells.invoke(L"slice"_k, {V(0), v_n}).invoke(L"map"_k, {formula([&](Arguments args148) mutable -> V {
                V item149 = args148[0];
                V v_cx = item149[0u];
                V v_cy = item149[1u];
                V v_i = args148[1];
                return list({(v_sp[L"x"_k] + ((v_w * ((v_cx + V(0.5)) + (root[L"rs"_k]({v_P[L"seed"_k], v_i, V(2)}) * V(0.35)))) / V(4))), (v_sp[L"y"_k] + ((v_h * ((v_cy + V(0.5)) + (root[L"rs"_k]({v_P[L"seed"_k], v_i, V(3)}) * V(0.35)))) / V(3)))});
            })});
            v_raw.invoke(L"sort"_k, {formula([&](Arguments args150) mutable -> V {
                V v_a = args150[0];
                V v_b = args150[1];
                return (v_a[V(0)] - v_b[V(0)]);
            })});
            V v_pts = list({v_raw.invoke(L"shift"_k)});
            while(v_raw[L"length"_k]){
                verifyBudget();
                V v_q = v_pts[(v_pts[L"length"_k] - V(1))];
                V v_bi = V(0);
                V v_bd = V(1000000000000000000);
                v_raw.invoke(L"forEach"_k, {formula([&](Arguments args151) mutable -> V {
                    V v_r = args151[0];
                    V v_i = args151[1];
                    V v_d = (V(std::pow(((v_r[V(0)] - v_q[V(0)])).number(), (V(2)).number())) + V(std::pow(((v_r[V(1)] - v_q[V(1)])).number(), (V(2)).number())));
                    if(V(v_d < v_bd)){
                        (v_bd = v_d);
                        (v_bi = v_i);
                    }
                    return {};
                })});
                v_pts.invoke(L"push"_k, {v_raw.invoke(L"splice"_k, {v_bi, V(1)})[V(0)]});
            }
            V v_path = v_pts.invoke(L"slice"_k);
            V v_branch = list({v_pts[V(std::floor(((v_n / V(2))).number()))], list({(v_sp[L"x"_k] + (v_w * root[L"rr"_k]({V(0.3), V(0.7), v_P[L"seed"_k], V(9)}))), (v_sp[L"y"_k] + (v_h * (V((v_pts[V(std::floor(((v_n / V(2))).number()))][V(1)] - v_sp[L"y"_k]) > (v_h / V(2))) ? V(0.08) : V(0.92))))})});
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.8))})});
            v_stroke({v_env, v_part({v_path, V(0), v_e}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.7) * v_a)});
            v_stroke({v_env, v_part({v_branch, V(0), root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.6)) / V(0.4))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.7) * v_a)});
            V v_all = v_pts.invoke(L"concat"_k, {list({v_branch[V(1)]})});
            V v_stars = list({});
            V v_big = list({});
            v_all.invoke(L"forEach"_k, {formula([&](Arguments args152) mutable -> V {
                V v_p = args152[0];
                V v_i = args152[1];
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.06))) / V(0.3))}), V(2)});
                if(V(v_q <= V(0))){
                    return V{};
                }
                V v_tw = (V(0.65) + (V(0.35) * root[L"noise1"_k]({((v_env[L"ltb"_k] * V(2.5)) + (v_i * V(3))), v_P[L"seed"_k]})));
                V v_r = (((V(root[L"r"_k]({v_P[L"seed"_k], v_i, V(4)}) < V(0.3)) ? V(3.6) : V(2.2)) * v_u) * v_q);
                v_stars.invoke(L"push"_k, {list({v_p[V(0)], v_p[V(1)], v_r})});
                if(([&](V t)->V{return bool(t) ? V((v_i % V(2)) == V(0)) : t;})(V(v_r > ((V(3) * v_u) * v_q)))){
                    v_big.invoke(L"push"_k, {list({v_p, v_tw})});
                }
                return {};
            })});
            v_dots({v_env, v_stars, v_sc[L"fg"_k], v_a});
            V sourceentry153 = v_big;
            for(V entry153 : sourceentry153.each()){
                verifyBudget();
                V item154 = entry153;
                V v_p = item154[0u];
                V v_tw = item154[1u];
                V v_L = ((V(11) * v_u) * v_tw);
                v_segs({v_env, list({list({(v_p[V(0)] - v_L), v_p[V(1)], (v_p[V(0)] + v_L), v_p[V(1)]}), list({v_p[V(0)], (v_p[V(1)] - v_L), v_p[V(0)], (v_p[V(1)] + v_L)})}), v_sc[L"accent"_k], maximum({V(1), v_u}), (v_a * v_tw)});
            }
            v_label({v_env, (L"C-"_v + string(v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))}))), (v_all[V(0)][V(0)] + (V(8) * v_u)), (v_all[V(0)][V(1)] - (V(12) * v_u)), record({{L"size"_k, (v_FS({v_env}) * V(0.72))}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.5)}))}})});
            return {};
        })}
    }));
    V v_clearOf = formula([=](Arguments args155) mutable -> V {
        V v_bb = args155[0];
        V v_x = args155[1];
        V v_y = args155[2];
        V v_pad = args155[3];
        V v_soft = args155[4];
        V v_dx = maximum({((v_bb[L"x0"_k] - v_pad) - v_x), V(0), ((v_x - v_bb[L"x1"_k]) - v_pad)});
        V v_dy = maximum({((v_bb[L"y0"_k] - v_pad) - v_y), V(0), ((v_y - v_bb[L"y1"_k]) - v_pad)});
        return root[L"clamp"_k]({(V(std::hypot((v_dx).number(), (v_dy).number())) / v_soft)});
    });
    V v_wrap = formula([=](Arguments args156) mutable -> V {
        V v_v = args156[0];
        V v_lo = args156[1];
        V v_span = args156[2];
        return (v_lo + ((((v_v - v_lo) % v_span) + v_span) % v_span));
    });
    (v_DEF.at(L"confetti"_k) = record({
        {L"name"_k, L"紙吹雪"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args157) mutable -> V {
            V v_env = args157[0];
            V v_bb0 = args157[1];
            V v_P = args157[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item158 = v_env;
            V v_W = item158[L"W"_k];
            V v_H = item158[L"H"_k];
            V v_sc = item158[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_N = minimum({V(56), (V(26) + ((v_P[L"n"_k] | V(0)) * V(9)))});
            V v_cols = list({v_sc[L"accent"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"accent2"_k]), v_sc[L"fg"_k], v_sc[L"sub"_k]});
            V v_buckets = list({list({}), list({}), list({}), list({})});
            V v_pad = (V(10) * v_u);
            V v_soft = (V(24) * v_u);
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args159) mutable -> V {
                    V v_k = args159[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r({V(1)}) * V(0.35))) / V(0.3))}), V(1.8)});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_vy = (((V(70) + (v_r({V(2)}) * V(110))) * v_u) * (V(1) + v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                V v_span = (v_H + (V(80) * v_u));
                V v_y = v_wrap({((v_r({V(3)}) * v_H) + (v_vy * v_env[L"ltb"_k])), ((-V(40)) * v_u), v_span});
                V v_x = ((v_r({V(4)}) * v_W) + ((V(std::sin((((v_env[L"ltb"_k] * (V(1) + (v_r({V(5)}) * V(1.8)))) + (v_r({V(6)}) * V(6)))).number())) * (V(10) + (v_r({V(7)}) * V(30)))) * v_u));
                V v_al = v_clearOf({v_bb, v_x, v_y, v_pad, v_soft});
                if(V(v_al <= V(0.02))){
                    continue;
                }
                V v_w = (((V(11) + (v_r({V(8)}) * V(11))) * v_u) * v_q);
                V v_h = (v_w * (V(0.4) + (v_r({V(9)}) * V(0.3))));
                V v_rot = ((v_r({V(10)}) * v_TAU) + ((v_env[L"ltb"_k] * (v_r({V(11)}) - V(0.5))) * V(8)));
                V v_flip = maximum({V(0.15), V(std::abs((V(std::cos((((v_env[L"ltb"_k] * (V(2) + (v_r({V(12)}) * V(4)))) + (v_r({V(13)}) * V(6)))).number()))).number()))});
                V v_c = V(std::cos((v_rot).number()));
                V v_s = V(std::sin((v_rot).number()));
                V v_hw = ((v_w / V(2)) * v_flip);
                V v_hh = (v_h / V(2));
                V v_pts = list({list({(-v_hw), (-v_hh)}), list({v_hw, (-v_hh)}), list({v_hw, v_hh}), list({(-v_hw), v_hh})}).invoke(L"map"_k, {formula([&](Arguments args160) mutable -> V {
                    V item161 = args160[0];
                    V v_px = item161[0u];
                    V v_py = item161[1u];
                    return list({((v_x + (v_px * v_c)) - (v_py * v_s)), ((v_y + (v_px * v_s)) + (v_py * v_c))});
                })});
                if(V(v_al < V(1))){
                    if(V(v_al > V(0.5))){
                        v_buckets[(v_i % V(4))].invoke(L"push"_k, {v_pts});
                    }
                }else{
                    v_buckets[(v_i % V(4))].invoke(L"push"_k, {v_pts});
                }
            }
            v_buckets.invoke(L"forEach"_k, {formula([&](Arguments args162) mutable -> V {
                V v_l = args162[0];
                V v_k = args162[1];
                return v_polys({v_env, v_l, v_cols[v_k], (V(0.95) * v_o)});
            })});
            return {};
        })}
    }));
    V v_PETAL = formula([=](Arguments ) mutable -> V {
        V v_h = list({list({V(0), (-V(0.5))}), list({V(0.16), (-V(0.38))}), list({V(0.3), (-V(0.18))}), list({V(0.36), V(0.04)}), list({V(0.32), V(0.24)}), list({V(0.22), V(0.42)}), list({V(0.1), V(0.5)}), list({V(0), V(0.4)})});
        return v_h.invoke(L"concat"_k, {v_h.invoke(L"slice"_k, {V(1), (-V(1))}).invoke(L"reverse"_k).invoke(L"map"_k, {formula([&](Arguments args164) mutable -> V {
            V item165 = args164[0];
            V v_x = item165[0u];
            V v_y = item165[1u];
            return list({(-v_x), v_y});
        })})});
    })({});
    (v_DEF.at(L"petals"_k) = record({
        {L"name"_k, L"花びら"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args166) mutable -> V {
            V v_env = args166[0];
            V v_bb0 = args166[1];
            V v_P = args166[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item167 = v_env;
            V v_W = item167[L"W"_k];
            V v_H = item167[L"H"_k];
            V v_sc = item167[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_N = minimum({V(26), (V(10) + ((v_P[L"n"_k] | V(0)) * V(5)))});
            V v_dir = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_cA = list({});
            V v_cB = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args168) mutable -> V {
                    V v_k = args168[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_q = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r({V(1)}) * V(0.4))) / V(0.35))})});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_vy = ((V(40) + (v_r({V(2)}) * V(60))) * v_u);
                V v_vx = ((v_dir * (V(30) + (v_r({V(3)}) * V(50)))) * v_u);
                V v_x = v_wrap({(((v_r({V(4)}) * v_W) + (v_vx * v_env[L"ltb"_k])) + ((V(std::sin((((v_env[L"ltb"_k] * (V(0.8) + v_r({V(5)}))) + (v_r({V(6)}) * V(6)))).number())) * V(30)) * v_u)), ((-V(60)) * v_u), (v_W + (V(120) * v_u))});
                V v_y = v_wrap({((v_r({V(7)}) * v_H) + (v_vy * v_env[L"ltb"_k])), ((-V(60)) * v_u), (v_H + (V(120) * v_u))});
                V v_al = v_clearOf({v_bb, v_x, v_y, (V(12) * v_u), (V(28) * v_u)});
                if(V(v_al <= V(0.5))){
                    continue;
                }
                V v_L = (((V(24) + (v_r({V(8)}) * V(20))) * v_u) * v_q);
                V v_rot = ((v_r({V(9)}) * v_TAU) + ((v_env[L"ltb"_k] * (v_r({V(10)}) - V(0.5))) * V(3)));
                V v_fx = maximum({V(0.2), V(std::abs((V(std::cos((((v_env[L"ltb"_k] * (V(1.2) + (v_r({V(11)}) * V(2)))) + (v_r({V(12)}) * V(6)))).number()))).number()))});
                V v_c = V(std::cos((v_rot).number()));
                V v_s = V(std::sin((v_rot).number()));
                V v_pts = v_PETAL.invoke(L"map"_k, {formula([&](Arguments args169) mutable -> V {
                    V item170 = args169[0];
                    V v_px = item170[0u];
                    V v_py = item170[1u];
                    V v_X = ((v_px * v_L) * v_fx);
                    V v_Y = (v_py * v_L);
                    return list({((v_x + (v_X * v_c)) - (v_Y * v_s)), ((v_y + (v_X * v_s)) + (v_Y * v_c))});
                })});
                (V(v_r({V(13)}) < V(0.7)) ? v_cA : v_cB).invoke(L"push"_k, {v_pts});
            }
            v_polys({v_env, v_cA, v_sc[L"accent"_k], (V(0.9) * v_o)});
            v_polys({v_env, v_cB, (v_dark({v_env}) ? v_sc[L"fg"_k] : v_sc[L"sub"_k]), (V(0.85) * v_o)});
            return {};
        })}
    }));
    (v_DEF.at(L"rainStreaks"_k) = record({
        {L"name"_k, L"雨の筋"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args171) mutable -> V {
            V v_env = args171[0];
            V v_bb = args171[1];
            V v_P = args171[2];
            V item172 = v_env;
            V v_W = item172[L"W"_k];
            V v_H = item172[L"H"_k];
            V v_sc = item172[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = (v_outE({v_env}) * v_inE({v_env, V(0.45), V(0), v_E[L"outCubic"_k]}));
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003))))){
                return V{};
            }
            V v_N = minimum({V(110), (V(60) + ((v_P[L"n"_k] | V(0)) * V(16)))});
            V v_sl = (((v_P[L"right"_k] ? V(1) : (-V(1))) * (V(8) + (v_P[L"r"_k] * V(10)))) * v_DEG);
            V v_tn = V(std::tan((v_sl).number()));
            V v_b = list({list({}), list({}), list({})});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args173) mutable -> V {
                    V v_k = args173[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_z = v_r({V(1)});
                V v_v = ((V(1200) + (v_z * V(1300))) * v_u);
                V v_len = ((V(36) + (v_z * V(80))) * v_u);
                V v_span = ((v_H + v_len) + (V(80) * v_u));
                V v_y = v_wrap({((v_r({V(2)}) * v_span) + (v_v * v_env[L"ltb"_k])), ((-v_len) - (V(40) * v_u)), v_span});
                V v_x = (((v_r({V(3)}) * (v_W + (v_H * V(std::abs((v_tn).number()))))) - (V(v_tn > V(0)) ? (v_H * v_tn) : V(0))) + (v_y * v_tn));
                v_b[(V(v_z < V(0.4)) ? V(0) : (V(v_z < V(0.8)) ? V(1) : V(2)))].invoke(L"push"_k, {list({v_x, v_y, (v_x + (v_len * v_tn)), (v_y + v_len)})});
            }
            V v_col = (v_dark({v_env}) ? v_sc[L"sub"_k] : v_sc[L"fg"_k]);
            V v_k = (v_dark({v_env}) ? V(1) : V(0.75));
            v_segs({v_env, v_b[V(0)], v_col, maximum({V(1), (V(0.9) * v_u)}), ((V(0.18) * v_o) * v_k)});
            v_segs({v_env, v_b[V(1)], v_col, maximum({V(1), (V(1.2) * v_u)}), ((V(0.3) * v_o) * v_k)});
            v_segs({v_env, v_b[V(2)], v_col, (V(1.6) * v_u), ((V(0.46) * v_o) * v_k)});
            return {};
        })}
    }));
    (v_DEF.at(L"snow"_k) = record({
        {L"name"_k, L"雪"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args174) mutable -> V {
            V v_env = args174[0];
            V v_bb = args174[1];
            V v_P = args174[2];
            V item175 = v_env;
            V v_W = item175[L"W"_k];
            V v_H = item175[L"H"_k];
            V v_sc = item175[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = (v_outE({v_env}) * v_inE({v_env, V(0.5), V(0), v_E[L"outCubic"_k]}));
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003))))){
                return V{};
            }
            V v_N = minimum({V(90), (V(46) + ((v_P[L"n"_k] | V(0)) * V(14)))});
            V v_L = list({list({}), list({}), list({})});
            V v_halo = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args176) mutable -> V {
                    V v_k = args176[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_z = v_r({V(1)});
                V v_lay = (V(v_z < V(0.5)) ? V(0) : (V(v_z < V(0.85)) ? V(1) : V(2)));
                V v_rad = ((list({V(2), V(3.4), V(5.6)})[v_lay] * v_u) * (V(0.8) + (v_r({V(2)}) * V(0.4))));
                V v_vy = (((V(22) + (v_lay * V(22))) + (v_r({V(3)}) * V(14))) * v_u);
                V v_y = v_wrap({((v_r({V(4)}) * v_H) + (v_vy * v_env[L"ltb"_k])), ((-V(10)) * v_u), (v_H + (V(20) * v_u))});
                V v_x = v_wrap({(((v_r({V(5)}) * v_W) + ((V(std::sin((((v_env[L"ltb"_k] * (V(0.6) + v_r({V(6)}))) + (v_r({V(7)}) * V(6)))).number())) * (V(8) + (v_lay * V(10)))) * v_u)) + ((((v_P[L"right"_k] ? V(1) : (-V(1))) * v_env[L"ltb"_k]) * V(8)) * v_u)), ((-V(10)) * v_u), (v_W + (V(20) * v_u))});
                v_L[v_lay].invoke(L"push"_k, {list({v_x, v_y, v_rad})});
                if(v_lay){
                    v_halo.invoke(L"push"_k, {list({v_x, v_y, (v_rad * V(2.2))})});
                }
            }
            V v_col = (v_dark({v_env}) ? v_sc[L"fg"_k] : v_sc[L"sub"_k]);
            V v_k = (v_dark({v_env}) ? V(1) : V(0.55));
            v_dots({v_env, v_halo, v_col, ((V(0.08) * v_o) * v_k)});
            v_dots({v_env, v_L[V(0)], v_col, ((V(0.35) * v_o) * v_k)});
            v_dots({v_env, v_L[V(1)], v_col, ((V(0.55) * v_o) * v_k)});
            v_dots({v_env, v_L[V(2)], v_col, ((V(0.75) * v_o) * v_k)});
            return {};
        })}
    }));
    (v_DEF.at(L"lightLeak"_k) = record({
        {L"name"_k, L"光漏れ"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args177) mutable -> V {
            V v_env = args177[0];
            V v_bb = args177[1];
            V v_P = args177[2];
            V item178 = v_env;
            V v_W = item178[L"W"_k];
            V v_H = item178[L"H"_k];
            V v_sc = item178[L"sc"_k];
            V v_ctx = item178[L"ctx"_k];
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V v_o = (v_outE({v_env}) * v_inE({v_env, V(0.6), V(0), v_E[L"outCubic"_k]}));
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_dk = v_dark({v_env});
            V v_pick = formula([=](Arguments args179) mutable -> V {
                V v_c = args179[0];
                return (([&](V t)->V{return bool(t) ? (v_dk ? V(root[L"lum"_k]({v_c}) > V(0.2)) : V(root[L"lum"_k]({v_c}) < V(0.85))) : t;})(v_c) ? v_c : V(nullptr));
            });
            V v_c1 = ([&](V t)->V{return bool(t) ? t : v_sc[L"sub"_k];})(([&](V t)->V{return bool(t) ? t : v_pick({v_sc[L"accent2"_k]});})(v_pick({v_sc[L"accent"_k]})));
            V v_c2 = ([&](V t)->V{return bool(t) ? t : v_c1;})(v_pick({v_sc[L"accent2"_k]}));
            V v_breathe = (V(0.85) + (V(0.15) * V(std::sin((((v_env[L"ltb"_k] * V(1.4)) + (v_P[L"r"_k] * V(6)))).number()))));
            V v_sx = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_sy = (v_P[L"low"_k] ? V(1) : (-V(1)));
            V v_blob = formula([=](Arguments args180) mutable -> V {
                V v_x = args180[0];
                V v_y = args180[1];
                V v_R = args180[2];
                V v_c = args180[3];
                V v_a = args180[4];
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_x, v_y, V(0), v_x, v_y, v_R});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_c, v_a})});
                v_g.invoke(L"addColorStop"_k, {V(0.35), root[L"rgba"_k]({v_c, (v_a * V(0.5))})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_c, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {(v_x - v_R), (v_y - v_R), (v_R * V(2)), (v_R * V(2))});
                return {};
            });
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            V v_A = (((v_dk ? V(0.5) : V(0.28)) * v_o) * v_breathe);
            V v_M = maximum({v_W, v_H});
            V v_drift = ((v_env[L"ltb"_k] * V(18)) * (v_P[L"corner"_k] ? V(1) : (-V(1))));
            v_blob({((V(v_sx > V(0)) ? v_W : V(0)) + ((v_sx * v_M) * V(0.05))), ((((V(v_sy > V(0)) ? v_H : V(0)) * V(0.9)) + (v_H * V(0.05))) + v_drift), (v_M * root[L"rr"_k]({V(0.42), V(0.6), v_P[L"seed"_k], V(1)})), v_c1, v_A});
            v_blob({((V(v_sx > V(0)) ? v_W : V(0)) - ((v_sx * v_M) * V(0.02))), ((v_H * root[L"rr"_k]({V(0.3), V(0.7), v_P[L"seed"_k], V(2)})) - v_drift), (v_M * root[L"rr"_k]({V(0.22), V(0.32), v_P[L"seed"_k], V(3)})), v_c2, (v_A * V(0.8))});
            if(((v_P[L"v"_k] | V(0)) % V(2))){
                v_ctx.invoke(L"translate"_k, {(V(v_sx > V(0)) ? (v_W * V(0.82)) : (v_W * V(0.18))), (v_H / V(2))});
                v_ctx.invoke(L"rotate"_k, {((v_sx * V(14)) * v_DEG)});
                V v_w = (v_W * V(0.12));
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {(-v_w), V(0), v_w, V(0)});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_c1, V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_c1, (v_A * V(0.5))})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_c1, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {((-v_w) + (v_drift * V(0.5))), (-v_H), (v_w * V(2)), (v_H * V(2))});
            }
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    }));
    (v_DEF.at(L"bokeh"_k) = record({
        {L"name"_k, L"ボケ玉"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args181) mutable -> V {
            V v_env = args181[0];
            V v_bb = args181[1];
            V v_P = args181[2];
            V item182 = v_env;
            V v_W = item182[L"W"_k];
            V v_H = item182[L"H"_k];
            V v_sc = item182[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003))))){
                return V{};
            }
            V v_N = minimum({V(18), (V(8) + ((v_P[L"n"_k] | V(0)) * V(3)))});
            V v_hex = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_M = minimum({v_W, v_H});
            V v_cols = list({v_sc[L"accent"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"accent2"_k]), v_sc[L"fg"_k]});
            V v_dk = v_dark({v_env});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args183) mutable -> V {
                    V v_k = args183[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_f = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r({V(1)}) * V(0.4))) / V(0.6))})});
                if(V(v_f <= V(0))){
                    continue;
                }
                V v_R0 = (v_M * (V(0.025) + ((v_r({V(2)}) * v_r({V(2)})) * V(0.075))));
                V v_R = (v_R0 * (V(1.5) - (V(0.5) * v_f)));
                V v_x = ((v_r({V(3)}) * v_W) + ((V(std::sin((((v_env[L"ltb"_k] * V(0.5)) + (v_r({V(4)}) * V(6)))).number())) * V(14)) * v_u));
                V v_y = v_wrap({((v_r({V(5)}) * v_H) - ((v_env[L"ltb"_k] * (V(6) + (v_r({V(6)}) * V(12)))) * v_u)), (-v_R0), (v_H + (v_R0 * V(2)))});
                V v_c = v_cols[(v_i % V(3))];
                V v_al = (((v_dk ? (V(0.06) + (v_r({V(7)}) * V(0.1))) : (V(0.05) + (v_r({V(7)}) * V(0.07)))) * v_f) * v_o);
                if(v_hex){
                    V v_pts = list({});
                    for(V v_k = V(0); V(v_k < V(6)); (v_k++)){
                        verifyBudget();
                        V v_an = (((v_k * V(60)) + V(15)) * v_DEG);
                        v_pts.invoke(L"push"_k, {list({(v_x + (V(std::cos((v_an).number())) * v_R)), (v_y + (V(std::sin((v_an).number())) * v_R))})});
                    }
                    v_polys({v_env, list({v_pts}), v_c, v_al});
                    v_stroke({v_env, v_pts, v_c, (V(1.4) * v_u), (v_al * V(1.4)), V(false), record({{L"close"_k, V(true)}})});
                }else{
                    v_env.invoke(L"circle"_k, {v_x, v_y, v_R, v_c, V(nullptr), V(0), v_al, V(false)});
                    v_env.invoke(L"circle"_k, {v_x, v_y, (v_R * V(0.97)), V(nullptr), v_c, (V(1.6) * v_u), (v_al * V(1.3)), V(false)});
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"speedCorner"_k) = record({
        {L"name"_k, L"集中線"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args184) mutable -> V {
            V v_env = args184[0];
            V v_bb0 = args184[1];
            V v_P = args184[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item185 = v_env;
            V v_W = item185[L"W"_k];
            V v_H = item185[L"H"_k];
            V v_sc = item185[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003))))){
                return V{};
            }
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_pad = ((V(30) * v_u) + (v_bh({v_bb}) * V(0.2)));
            V v_A = (((v_bw({v_bb}) / V(2)) * V(1.1)) + v_pad);
            V v_B = (((v_bh({v_bb}) / V(2)) * V(1.15)) + v_pad);
            V v_N = minimum({V(150), (V(80) + ((v_P[L"n"_k] | V(0)) * V(22)))});
            V v_corners = V(!V(!v_P[L"corner"_k]));
            V v_pOut = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_list = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args186) mutable -> V {
                    V v_k = args186[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_th = (v_r({V(1)}) * v_TAU);
                if(v_corners){
                    V v_q = V(std::floor(((v_r({V(2)}) * V(4))).number()));
                    V v_base = V(std::atan2((((V(v_q < V(2)) ? (-V(1)) : V(1)) * v_H)).number(), ((((v_q % V(2)) ? V(1) : (-V(1))) * v_W)).number()));
                    (v_th = (v_base + ((v_r({V(3)}) - V(0.5)) * V(0.7))));
                }
                V v_c = V(std::cos((v_th).number()));
                V v_s = V(std::sin((v_th).number()));
                V v_tx = (V(v_c > V(0)) ? (((v_W + V(4)) - v_cx) / v_c) : (V(v_c < V(0)) ? (((-V(4)) - v_cx) / v_c) : V(1000000000)));
                V v_ty = (V(v_s > V(0)) ? (((v_H + V(4)) - v_cy) / v_s) : (V(v_s < V(0)) ? (((-V(4)) - v_cy) / v_s) : V(1000000000)));
                V v_dEdge = minimum({v_tx, v_ty});
                V v_dIn = (v_superR({v_A, v_B, V(4), v_th}) + (((V(20) + ((v_r({V(4)}) * V(0.35)) * maximum({V(0), (v_dEdge - v_superR({v_A, v_B, V(4), v_th}))}))) * v_u) / v_u));
                if(V((v_dEdge - v_dIn) < (V(30) * v_u))){
                    continue;
                }
                V v_jit = (V(0.85) + (V(0.15) * root[L"r"_k]({v_P[L"seed"_k], v_i, v_env[L"step"_k]})));
                V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r({V(5)}) * V(0.15))) / V(0.3))})});
                V v_tip = root[L"lerp"_k]({v_dEdge, root[L"lerp"_k]({v_dEdge, v_dIn, v_jit}), v_e});
                V v_tipO = root[L"lerp"_k]({v_tip, v_dEdge, v_pOut});
                if(V((v_dEdge - v_tipO) < (V(4) * v_u))){
                    continue;
                }
                V v_wd = ((V(1.2) + (v_r({V(6)}) * V(4.5))) * v_u);
                V v_nx = ((-v_s) * v_wd);
                V v_ny = (v_c * v_wd);
                V v_ex = (v_cx + (v_c * v_dEdge));
                V v_ey = (v_cy + (v_s * v_dEdge));
                v_list.invoke(L"push"_k, {list({list({(v_ex + v_nx), (v_ey + v_ny)}), list({(v_ex - v_nx), (v_ey - v_ny)}), list({(v_cx + (v_c * v_tipO)), (v_cy + (v_s * v_tipO))})})});
            }
            v_polys({v_env, v_list, (v_dark({v_env}) ? v_sc[L"fg"_k] : ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"ink"_k])), (V(0.8) * v_o)});
            return {};
        })}
    }));
    (v_DEF.at(L"risingParticles"_k) = record({
        {L"name"_k, L"立ち上る粒"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args187) mutable -> V {
            V v_env = args187[0];
            V v_bb = args187[1];
            V v_P = args187[2];
            V item188 = v_env;
            V v_W = item188[L"W"_k];
            V v_H = item188[L"H"_k];
            V v_sc = item188[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = (v_outE({v_env}) * v_inE({v_env, V(0.45), V(0), v_E[L"outCubic"_k]}));
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003))))){
                return V{};
            }
            V v_N = minimum({V(54), (V(24) + ((v_P[L"n"_k] | V(0)) * V(10)))});
            V v_shape = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_col = (([&](V t)->V{return bool(t) ? t : V(v_shape == V(1));})(v_P[L"accent"_k]) ? v_sc[L"accent"_k] : (v_dark({v_env}) ? v_sc[L"fg"_k] : v_sc[L"sub"_k]));
            V v_heads = list({list({}), list({}), list({})});
            V v_trails = list({list({}), list({}), list({})});
            V v_glow = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args189) mutable -> V {
                    V v_k = args189[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_vy = ((V(40) + (v_r({V(1)}) * V(90))) * v_u);
                V v_span = (v_H + (V(120) * v_u));
                V v_y = ((v_H + (V(60) * v_u)) - v_wrap({((v_r({V(2)}) * v_span) + (v_vy * v_env[L"ltb"_k])), V(0), v_span}));
                V v_p = root[L"clamp"_k]({(V(1) - (v_y / v_H))});
                V v_fade = V(std::pow((V(std::sin(((V(3.141592653589793) * root[L"clamp"_k]({v_p}))).number()))).number(), (V(0.7)).number()));
                if(V(v_fade <= V(0.05))){
                    continue;
                }
                V v_ph = (v_r({V(5)}) * V(6));
                V v_f = (V(0.7) + v_r({V(4)}));
                V v_sw = (V(14) * v_u);
                V v_x = ((v_r({V(3)}) * v_W) + (V(std::sin((((v_env[L"ltb"_k] * v_f) + v_ph)).number())) * v_sw));
                V v_dx = ((V(std::cos((((v_env[L"ltb"_k] * v_f) + v_ph)).number())) * v_f) * v_sw);
                V v_s = ((V(1.6) + (v_r({V(6)}) * V(2.6))) * v_u);
                V v_b = (V(v_fade > V(0.66)) ? V(2) : (V(v_fade > V(0.33)) ? V(1) : V(0)));
                V v_tl = (v_vy * V(0.28));
                if(V(v_shape == V(2))){
                    v_heads[v_b].invoke(L"push"_k, {list({list({v_x, (v_y - (v_s * V(1.6)))}), list({(v_x + v_s), v_y}), list({v_x, (v_y + (v_s * V(1.6)))}), list({(v_x - v_s), v_y})})});
                }else{
                    v_heads[v_b].invoke(L"push"_k, {list({v_x, v_y, v_s})});
                }
                v_trails[v_b].invoke(L"push"_k, {list({v_x, (v_y + (v_s * V(1.5))), (v_x - ((v_dx * v_tl) / v_vy)), ((v_y + (v_s * V(1.5))) + v_tl)})});
                if(V(v_s > (V(3) * v_u))){
                    v_glow.invoke(L"push"_k, {list({v_x, v_y, (v_s * V(3.2))})});
                }
            }
            v_dots({v_env, v_glow, v_col, (V(0.06) * v_o)});
            V v_lw = maximum({V(1), v_u});
            for(V v_b = V(0); V(v_b < V(3)); (v_b++)){
                verifyBudget();
                v_segs({v_env, v_trails[v_b], v_col, v_lw, (list({V(0.08), V(0.16), V(0.26)})[v_b] * v_o), V(false), L"round"_v});
                (V(v_shape == V(2)) ? v_polys : v_dots)({v_env, v_heads[v_b], v_col, (list({V(0.25), V(0.5), V(0.85)})[v_b] * v_o)});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"twinkle"_k) = record({
        {L"name"_k, L"きらめき"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args190) mutable -> V {
            V v_env = args190[0];
            V v_bb0 = args190[1];
            V v_P = args190[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item191 = v_env;
            V v_W = item191[L"W"_k];
            V v_H = item191[L"H"_k];
            V v_sc = item191[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_K = minimum({V(7), ((V(3) + (v_P[L"n"_k] | V(0))) + (v_P[L"big"_k] ? V(1) : V(0)))});
            V v_pad = ((V(16) * v_u) + (v_bh({v_bb}) * V(0.12)));
            V v_X0 = (v_bb[L"x0"_k] - v_pad);
            V v_X1 = (v_bb[L"x1"_k] + v_pad);
            V v_Y0 = (v_bb[L"y0"_k] - v_pad);
            V v_Y1 = (v_bb[L"y1"_k] + v_pad);
            V v_per = (V(2) * (((v_X1 - v_X0) + v_Y1) - v_Y0));
            V v_fills = list({list({}), list({})});
            V v_lines = list({});
            for(V v_i = V(0); V(v_i < v_K); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args192) mutable -> V {
                    V v_k = args192[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_t = (((v_i + (v_r({V(1)}) * V(0.6))) / v_K) * v_per);
                V v_x;
                V v_y;
                if(V(v_t < (v_X1 - v_X0))){
                    (v_x = (v_X0 + v_t));
                    (v_y = v_Y0);
                }else{
                    if(V((v_t -= (v_X1 - v_X0)) < (v_Y1 - v_Y0))){
                        (v_x = v_X1);
                        (v_y = (v_Y0 + v_t));
                    }else{
                        if(V((v_t -= (v_Y1 - v_Y0)) < (v_X1 - v_X0))){
                            (v_x = (v_X1 - v_t));
                            (v_y = v_Y1);
                        }else{
                            (v_t -= (v_X1 - v_X0));
                            (v_x = v_X0);
                            (v_y = (v_Y1 - v_t));
                        }
                    }
                }
                (v_x += ((root[L"rs"_k]({v_P[L"seed"_k], v_i, V(2)}) * V(14)) * v_u));
                (v_y += ((root[L"rs"_k]({v_P[L"seed"_k], v_i, V(3)}) * V(14)) * v_u));
                (v_x = root[L"clamp"_k]({v_x, (V(16) * v_u), (v_W - (V(16) * v_u))}));
                (v_y = root[L"clamp"_k]({v_y, (V(16) * v_u), (v_H - (V(16) * v_u))}));
                if(V(v_clearOf({v_bb, v_x, v_y, (V(4) * v_u), V(1)}) < V(1))){
                    continue;
                }
                V v_R = ((V(v_i == V(0)) ? V(30) : (V(13) + (v_r({V(4)}) * V(12)))) * v_u);
                V v_cyc = (V(1.3) + (v_r({V(5)}) * V(0.8)));
                V v_ph = ((((v_env[L"ltb"_k] - (v_r({V(6)}) * V(0.3))) / v_cyc) + v_r({V(7)})) % V(1));
                V v_intro = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r({V(6)}) * V(0.3))) / V(0.3))}), V(2)});
                V v_s = (minimum({v_intro, (V(v_env[L"lt"_k] > V(0.6)) ? (V(0.25) + (V(0.75) * V(std::pow((V(std::sin(((V(3.141592653589793) * v_ph)).number()))).number(), (V(2)).number())))) : v_intro)}) * v_o);
                if(V(v_s <= V(0.02))){
                    continue;
                }
                v_fills[(V((v_i % V(3)) == V(0)) ? V(1) : V(0))].invoke(L"push"_k, {v_glint({v_x, v_y, (v_R * v_s), ((v_R * v_s) * V(0.2)), V(0)})});
                V v_L = ((v_R * V(1.9)) * v_s);
                v_lines.invoke(L"push"_k, {list({(v_x - v_L), v_y, (v_x + v_L), v_y}), list({v_x, (v_y - v_L), v_x, (v_y + v_L)})});
            }
            v_segs({v_env, v_lines, v_sc[L"fg"_k], maximum({V(1), (V(0.9) * v_u)}), (V(0.5) * v_o)});
            v_polys({v_env, v_fills[V(0)], v_sc[L"fg"_k], v_o});
            v_polys({v_env, v_fills[V(1)], v_sc[L"accent"_k], v_o});
            return {};
        })}
    }));
    (v_DEF.at(L"brushStroke"_k) = record({
        {L"name"_k, L"筆の払い"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"back"_v},
        {L"draw"_k, formula([=](Arguments args193) mutable -> V {
            V v_env = args193[0];
            V v_bb = args193[1];
            V v_P = args193[2];
            V item194 = v_env;
            V v_W = item194[L"W"_k];
            V v_H = item194[L"H"_k];
            V v_sc = item194[L"sc"_k];
            V v_ctx = item194[L"ctx"_k];
            V v_u = v_U({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_v = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_cands = (V(v_v == V(1)) ? list({v_sc[L"dim"_k], v_sc[L"accent2"_k], v_sc[L"sub"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"sub"_k], v_sc[L"dim"_k]}));
            V v_col = V(nullptr);
            V v_al = V(0);
            V sourceentry195 = v_cands.invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            for(V entry195 : sourceentry195.each()){
                verifyBudget();
                V v_c = entry195;
                if(V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) < V(1.15))){
                    continue;
                }
                for(V v_a = (V(v_v == V(1)) ? V(0.9) : V(0.55)); V(v_a >= V(0.2)); (v_a -= V(0.07))){
                    verifyBudget();
                    if(V(root[L"contrast"_k]({root[L"mix"_k]({v_sc[L"bg"_k], v_c, v_a}), v_sc[L"fg"_k]}) >= V(3))){
                        (v_col = v_c);
                        (v_al = v_a);
                        break;
                    }
                }
                if(v_col){
                    break;
                }
            }
            if(V(!v_col)){
                return V{};
            }
            (v_al *= v_o);
            V v_T = (minimum({v_W, v_H}) * root[L"rr"_k]({V(0.11), V(0.16), v_P[L"seed"_k], V(1)}));
            V v_yc = (((v_H * V(0.5)) + (((v_P[L"low"_k] ? V(1) : (-V(1))) * v_H) * root[L"rr"_k]({V(0), V(0.05), v_P[L"seed"_k], V(2)}))) + (V(v_W < v_H) ? V(0) : (v_T * V(0.1))));
            V v_ltr = V(!V(!v_P[L"right"_k]));
            V v_xa = (v_W * root[L"rr"_k]({V(0.06), V(0.16), v_P[L"seed"_k], V(3)}));
            V v_xb = (v_W * root[L"rr"_k]({V(0.84), V(0.95), v_P[L"seed"_k], V(4)}));
            V v_tilt = ((root[L"rs"_k]({v_P[L"seed"_k], V(5)}) * v_T) * V(0.35));
            V v_bow = ((root[L"rs"_k]({v_P[L"seed"_k], V(6)}) * v_T) * V(0.25));
            V v_head = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_K = V(22);
            V v_S = V(26);
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            (v_ctx.at(L"globalAlpha"_k) = v_al);
            (v_ctx.at(L"strokeStyle"_k) = v_col);
            V v_bands = list({list({}), list({})});
            for(V v_j = V(0); V(v_j < v_K); (v_j++)){
                verifyBudget();
                V v_f = ((v_j / (v_K - V(1))) - V(0.5));
                V v_r = formula([=](Arguments args196) mutable -> V {
                    V v_k = args196[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_j, v_k});
                });
                V v_edge = (V(std::abs((v_f).number())) * V(2));
                V v_t0 = ((v_r({V(1)}) * V(0.05)) + ((v_edge * v_edge) * V(0.06)));
                V v_t1 = ((V(1) - (v_edge * root[L"rr"_k]({V(0.12), V(0.4), v_P[L"seed"_k], v_j, V(2)}))) - (v_r({V(3)}) * V(0.06)));
                V v_te = minimum({v_t1, v_head});
                if(V(v_te <= v_t0)){
                    continue;
                }
                V v_gapAt = (V(v_r({V(4)}) < V(0.45)) ? root[L"rr"_k]({V(0.55), V(0.9), v_P[L"seed"_k], v_j, V(5)}) : V(2));
                V v_gapL = (V(0.03) + (v_r({V(6)}) * V(0.05)));
                V v_pl = list({});
                V v_cur = V(nullptr);
                for(V v_k = V(0); V(v_k <= v_S); (v_k++)){
                    verifyBudget();
                    V v_t = (v_t0 + (((v_te - v_t0) * v_k) / v_S));
                    if(([&](V t)->V{return bool(t) ? V(v_t < (v_gapAt + v_gapL)) : t;})(V(v_t > v_gapAt))){
                        (v_cur = V(nullptr));
                        continue;
                    }
                    V v_tt = (v_ltr ? v_t : (V(1) - v_t));
                    V v_x = root[L"lerp"_k]({v_xa, v_xb, v_tt});
                    V v_taper = (V(1) - (V(std::pow((v_t).number(), (V(3)).number())) * V(0.55)));
                    V v_y = ((((v_yc + (v_tilt * (v_tt - V(0.5)))) + (v_bow * V(std::sin(((v_tt * V(3.141592653589793))).number())))) + ((v_f * v_T) * v_taper)) + ((root[L"rs"_k]({v_P[L"seed"_k], v_j, v_k, V(8)}) * V(0.8)) * v_u));
                    if(V(!v_cur)){
                        (v_cur = list({}));
                        v_pl.invoke(L"push"_k, {v_cur});
                    }
                    v_cur.invoke(L"push"_k, {list({v_x, v_y})});
                }
                v_bands[(([&](V t)->V{return bool(t) ? t : V(v_r({V(7)}) < V(0.3));})(V(v_edge > V(0.6))) ? V(1) : V(0))].call(L"push"_k, flatten({v_pl}).items());
            }
            v_bands.invoke(L"forEach"_k, {formula([&](Arguments args197) mutable -> V {
                V v_list = args197[0];
                V v_bi = args197[1];
                (v_ctx.at(L"lineWidth"_k) = ((v_T / v_K) * (v_bi ? V(1.3) : V(2.2))));
                v_ctx.invoke(L"beginPath"_k);
                V sourceentry198 = v_list;
                for(V entry198 : sourceentry198.each()){
                    verifyBudget();
                    V v_pts = entry198;
                    if(V(v_pts[L"length"_k] < V(2))){
                        continue;
                    }
                    v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
                    for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
                        verifyBudget();
                        v_ctx.invoke(L"lineTo"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)]});
                    }
                }
                v_ctx.invoke(L"stroke"_k);
                return {};
            })});
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    }));
    (v_DEF.at(L"tapePieces"_k) = record({
        {L"name"_k, L"マスキングテープ"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args199) mutable -> V {
            V v_env = args199[0];
            V v_bb0 = args199[1];
            V v_P = args199[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item200 = v_env;
            V v_sc = item200[L"sc"_k];
            V v_ctx = item200[L"ctx"_k];
            V v_u = v_U({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_Lt = (root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.115)), (V(90) * v_u), (V(150) * v_u)}) * (V(0.9) + (v_P[L"r"_k] * V(0.2))));
            V v_Ht = (v_Lt * V(0.4));
            V v_v = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_cs = (v_P[L"big"_k] ? list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})}) : (v_P[L"right"_k] ? list({list({V(1), (-V(1))}), list({(-V(1)), V(1)})}) : list({list({(-V(1)), (-V(1))}), list({V(1), V(1)})})));
            V v_col = list({(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_sc[L"bg"_k]}) > V(1.6)) : t;})(v_sc[L"accent2"_k]) ? v_sc[L"accent2"_k] : v_sc[L"sub"_k]), v_sc[L"accent"_k], v_sc[L"sub"_k]})[v_v];
            v_cs.invoke(L"forEach"_k, {formula([&](Arguments args201) mutable -> V {
                V item202 = args201[0];
                V v_sx = item202[0u];
                V v_sy = item202[1u];
                V v_k = args201[1];
                V v_q = root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.08)) - (v_k * V(0.1))) / V(0.25))});
                if(V(v_q <= V(0))){
                    return V{};
                }
                V v_eq = v_E[L"outCubic"_k]({v_q});
                V v_X = (V(v_sx < V(0)) ? v_bb[L"x0"_k] : v_bb[L"x1"_k]);
                V v_Y = (V(v_sy < V(0)) ? v_bb[L"y0"_k] : v_bb[L"y1"_k]);
                V v_cx = (v_X + ((v_sx * v_Ht) * V(0.55)));
                V v_cy = (v_Y + ((v_sy * v_Ht) * V(0.55)));
                V v_ang = ((((((-v_sx) * v_sy) * V(40)) + (root[L"rs"_k]({v_P[L"seed"_k], v_k, V(1)}) * V(10))) + (((V(1) - v_eq) * V(10)) * v_sx)) * v_DEG);
                V v_s = (V(1) + (V(0.2) * (V(1) - v_eq)));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
                v_ctx.invoke(L"rotate"_k, {v_ang});
                v_ctx.invoke(L"scale"_k, {v_s, v_s});
                V v_hl = (v_Lt / V(2));
                V v_hh = (v_Ht / V(2));
                V v_teeth = V(5);
                V v_pts = list({});
                for(V v_i = V(0); V(v_i <= v_teeth); (v_i++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({(((-v_hl) + (((v_i % V(2)) ? V(3) : V(0)) * v_u)) + ((root[L"rs"_k]({v_P[L"seed"_k], v_k, v_i, V(2)}) * V(2)) * v_u)), ((-v_hh) + ((v_i / v_teeth) * v_Ht))})});
                }
                for(V v_i = v_teeth; V(v_i >= V(0)); (v_i--)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({((v_hl - (((v_i % V(2)) ? V(3) : V(0)) * v_u)) + ((root[L"rs"_k]({v_P[L"seed"_k], v_k, v_i, V(3)}) * V(2)) * v_u)), ((-v_hh) + ((v_i / v_teeth) * v_Ht))})});
                }
                v_polys({v_env, list({v_pts}), v_col, ((V(0.62) * v_eq) * v_o)});
                if(V(v_v != V(1))){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {((-v_hl) + (V(3) * v_u)), (-v_hh), (v_Lt - (V(6) * v_u)), v_Ht});
                    v_ctx.invoke(L"clip"_k);
                    V v_list = list({});
                    for(V v_x = ((-v_hl) - v_Ht); V(v_x < (v_hl + v_Ht)); (v_x += (V(9) * v_u))){
                        verifyBudget();
                        v_list.invoke(L"push"_k, {list({v_x, v_hh, (v_x + v_Ht), (-v_hh)})});
                    }
                    v_segs({v_env, v_list, (v_dark({v_env}) ? v_sc[L"bg"_k] : v_sc[L"fg"_k]), (V(2) * v_u), ((V(0.14) * v_eq) * v_o)});
                    v_ctx.invoke(L"restore"_k);
                }
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    }));
    bindFormula(v_handLoop, [=](Arguments args203) mutable -> V {
        V v_env = args203[0];
        V v_bb = args203[1];
        V v_P = args203[2];
        V v_turns = args203[3];
        V v_u = v_U({v_env});
        V item204 = v_env;
        V v_W = item204[L"W"_k];
        V v_H = item204[L"H"_k];
        V v_pad = ((V(14) * v_u) + (minimum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.08)));
        V v_hw = (v_bw({v_bb}) / V(2));
        V v_hh = (v_bh({v_bb}) / V(2));
        V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
        V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
        V v_lx = maximum({(v_hw * V(0.9)), (minimum({v_cx, (v_W - v_cx)}) - (V(10) * v_u))});
        V v_ly = maximum({(v_hh * V(0.9)), (minimum({v_cy, (v_H - v_cy)}) - (V(10) * v_u))});
        V v_A = minimum({((v_hw * V(1.22)) + v_pad), v_lx});
        V v_B = minimum({((v_hh * V(1.22)) + v_pad), v_ly});
        if(V((V(std::pow(((v_hw / v_A)).number(), (V(2)).number())) + V(std::pow(((v_hh / v_B)).number(), (V(2)).number()))) > V(1))){
            if(V(v_A < ((v_hw * V(1.22)) + v_pad))){
                (v_B = minimum({v_ly, (((v_hh / V(std::sqrt((maximum({V(0.06), (V(1) - V(std::pow(((v_hw / v_A)).number(), (V(2)).number())))})).number()))) * V(0.96)) + (v_pad * V(0.3)))}));
            }else{
                (v_A = minimum({v_lx, (((v_hw / V(std::sqrt((maximum({V(0.06), (V(1) - V(std::pow(((v_hh / v_B)).number(), (V(2)).number())))})).number()))) * V(0.96)) + (v_pad * V(0.3)))}));
            }
        }
        V v_th0 = (((v_P[L"right"_k] ? (-V(0.3)) : V(0.3)) * V(3.141592653589793)) - (V(3.141592653589793) / V(2)));
        V v_dir = (v_P[L"right"_k] ? V(1) : (-V(1)));
        V v_M = V(140);
        V v_pts = list({});
        V v_tilt = ((root[L"rs"_k]({v_P[L"seed"_k], V(1)}) * V(2)) * v_DEG);
        for(V v_i = V(0); V(v_i <= v_M); (v_i++)){
            verifyBudget();
            V v_t = (v_i / v_M);
            V v_th = (v_th0 + (((v_dir * v_t) * v_turns) * v_TAU));
            V v_k = ((V(1) + (V(0.03) * root[L"noise1"_k]({((v_t * V(6)) + (v_P[L"seed"_k] % V(97))), v_P[L"seed"_k]}))) + (V(0.05) * maximum({V(0), ((v_t * v_turns) - V(0.85))})));
            V v_x = ((V(std::cos((v_th).number())) * v_A) * v_k);
            V v_y = ((V(std::sin((v_th).number())) * v_B) * v_k);
            v_pts.invoke(L"push"_k, {list({((v_cx + (v_x * V(std::cos((v_tilt).number())))) - (v_y * V(std::sin((v_tilt).number())))), ((v_cy + (v_x * V(std::sin((v_tilt).number())))) + (v_y * V(std::cos((v_tilt).number()))))})});
        }
        return v_pts;
    });
    (v_DEF.at(L"scribbleCircle"_k) = record({
        {L"name"_k, L"手描きの囲み"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args205) mutable -> V {
            V v_env = args205[0];
            V v_bb0 = args205[1];
            V v_P = args205[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item206 = v_env;
            V v_sc = item206[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_pts = v_handLoop({v_env, v_bb, v_P, (((v_P[L"v"_k] | V(0)) % V(2)) ? V(1.85) : V(1.12))});
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.05)) / V(0.6))})});
            v_stroke({v_env, v_part({v_pts, V(0), v_e}), (([&](V t)->V{return bool(t) ? t : V(!v_dark({v_env}));})(v_P[L"accent"_k]) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (V(3) * v_u), (V(0.95) * v_o), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
            return {};
        })}
    }));
    (v_DEF.at(L"scribbleUnder"_k) = record({
        {L"name"_k, L"手描き下線"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args207) mutable -> V {
            V v_env = args207[0];
            V v_bb0 = args207[1];
            V v_P = args207[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item208 = v_env;
            V v_sc = item208[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_vert = V(v_bh({v_bb}) > (v_bw({v_bb}) * V(1.3)));
            V v_v = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_L0 = (v_vert ? v_bb[L"y0"_k] : v_bb[L"x0"_k]);
            V v_L1 = (v_vert ? v_bb[L"y1"_k] : v_bb[L"x1"_k]);
            V v_len = (v_L1 - v_L0);
            V v_base = (v_vert ? ((v_bb[L"x1"_k] + (V(14) * v_u)) + (v_bw({v_bb}) * V(0.1))) : ((v_bb[L"y1"_k] + (V(14) * v_u)) + (v_bh({v_bb}) * V(0.14))));
            V v_map = formula([=](Arguments args209) mutable -> V {
                V item210 = args209[0];
                V v_a = item210[0u];
                V v_c = item210[1u];
                return (v_vert ? list({(v_base + v_c), v_a}) : list({v_a, (v_base + v_c)}));
            });
            V v_n = formula([=](Arguments args211) mutable -> V {
                V v_t = args211[0];
                V v_k = args211[1];
                return ((root[L"noise1"_k]({((v_t * V(3)) + (v_k * V(7))), v_P[L"seed"_k]}) * V(3)) * v_u);
            });
            V v_strokes = list({});
            if(V(v_v == V(0))){
                V v_s1 = list({});
                V v_s2 = list({});
                for(V v_i = V(0); V(v_i <= V(24)); (v_i++)){
                    verifyBudget();
                    V v_t = (v_i / V(24));
                    v_s1.invoke(L"push"_k, {list({((v_L0 - (V(8) * v_u)) + ((v_len + (V(16) * v_u)) * v_t)), ((((V(std::sin(((v_t * V(3.141592653589793))).number())) * V(5)) * v_u) + v_n({v_t, V(1)})) - ((v_t * V(4)) * v_u))})});
                }
                for(V v_i = V(0); V(v_i <= V(16)); (v_i++)){
                    verifyBudget();
                    V v_t = (v_i / V(16));
                    v_s2.invoke(L"push"_k, {list({((v_L0 + (v_len * V(0.18))) + ((v_len * V(0.78)) * v_t)), (((V(11) * v_u) + ((V(std::sin(((v_t * V(3.141592653589793))).number())) * V(4)) * v_u)) + v_n({v_t, V(2)}))})});
                }
                v_strokes.invoke(L"push"_k, {v_s1, v_s2});
            }else{
                if(V(v_v == V(1))){
                    V v_s = list({});
                    V v_lam = root[L"clamp"_k]({(v_len / V(22)), (V(30) * v_u), (V(64) * v_u)});
                    for(V v_x = V(0); V(v_x <= (v_len + V(0.1))); (v_x += (V(5) * v_u))){
                        verifyBudget();
                        v_s.invoke(L"push"_k, {list({(v_L0 + v_x), (((V(std::sin((((v_x / v_lam) * v_TAU)).number())) * V(5)) * v_u) + v_n({(v_x / v_len), V(3)}))})});
                    }
                    v_strokes.invoke(L"push"_k, {v_s});
                }else{
                    V v_s = list({});
                    V v_passes = V(5);
                    for(V v_i = V(0); V(v_i <= v_passes); (v_i++)){
                        verifyBudget();
                        V v_t = (v_i / v_passes);
                        v_s.invoke(L"push"_k, {list({((v_L0 + ((v_i % V(2)) ? (v_len * V(0.96)) : (v_len * V(0.04)))) + ((root[L"rs"_k]({v_P[L"seed"_k], v_i, V(4)}) * V(8)) * v_u)), (((v_t * V(14)) * v_u) + v_n({v_t, V(5)}))})});
                    }
                    v_strokes.invoke(L"push"_k, {v_s});
                }
            }
            V v_col = (([&](V t)->V{return bool(t) ? t : V(!v_dark({v_env}));})(v_P[L"accent"_k]) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
            v_strokes.invoke(L"forEach"_k, {formula([&](Arguments args212) mutable -> V {
                V v_s = args212[0];
                V v_k = args212[1];
                V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.05)) - (v_k * V(0.28))) / (V(v_v == V(2)) ? V(0.55) : V(0.35)))})});
                v_stroke({v_env, v_part({v_s.invoke(L"map"_k, {v_map}), V(0), v_e}), v_col, ((v_k ? V(2.6) : V(3.4)) * v_u), (V(0.95) * v_o), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
                return {};
            })});
            return {};
        })}
    }));
    (v_DEF.at(L"crossOut"_k) = record({
        {L"name"_k, L"推敲の走り書き"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.4)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args213) mutable -> V {
            V v_env = args213[0];
            V v_bb0 = args213[1];
            V v_P = args213[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item214 = v_env;
            V v_sc = item214[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_txt = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_arr = flatten({v_txt});
            if(V(v_arr[L"length"_k] < V(1))){
                return V{};
            }
            V v_w0 = ([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"words"_k][V(0)] : t;})(v_env[L"cut"_k][L"words"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_word = (([&](V t)->V{return bool(t) ? V(flatten({v_w0})[L"length"_k] <= V(4)) : t;})(V(flatten({v_w0})[L"length"_k] >= V(2))) ? v_w0 : v_arr.invoke(L"slice"_k, {V(0), minimum({v_arr[L"length"_k], (V(2) + ((v_P[L"v"_k] | V(0)) % V(3)))})}).invoke(L"join"_k, {L""_v}));
            V v_font = v_serifF({v_env});
            V v_fs = root[L"clamp"_k]({(v_bh({v_bb}) * V(0.3)), (V(22) * v_u), (V(46) * v_u)});
            V v_tw = v_textW({v_word, v_font, v_fs, V(0.1)});
            V v_sp = v_nearBB({v_env, v_bb, (v_tw + (V(24) * v_u)), (v_fs * V(1.8)), assign({record(), v_P, record({{L"low"_k, V(false)}})}), (V(16) * v_u)});
            V v_cx = v_sp[L"cx"_k];
            V v_cy = v_sp[L"cy"_k];
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.4)));
            v_label({v_env, v_word, v_cx, v_cy, record({{L"font"_k, v_font}, {L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.2)}))}, {L"track"_k, V(0.1)}})});
            V v_col = v_sc[L"accent"_k];
            V v_x0 = ((v_cx - (v_tw / V(2))) - (V(6) * v_u));
            V v_x1 = ((v_cx + (v_tw / V(2))) + (V(6) * v_u));
            V v_strikes = (((v_P[L"v"_k] | V(0)) % V(2)) ? list({list({list({v_x0, (v_cy - (v_fs * V(0.05)))}), list({v_x1, (v_cy - (v_fs * V(0.12)))})}), list({list({(v_x0 + (V(4) * v_u)), (v_cy + (v_fs * V(0.1)))}), list({(v_x1 - (V(2) * v_u)), (v_cy + (v_fs * V(0.02)))})})}) : list({formula([=](Arguments ) mutable -> V {
                V v_s = list({});
                for(V v_i = V(0); V(v_i <= V(6)); (v_i++)){
                    verifyBudget();
                    v_s.invoke(L"push"_k, {list({root[L"lerp"_k]({v_x0, v_x1, (v_i / V(6))}), (v_cy + ((((v_i % V(2)) ? (-V(1)) : V(1)) * v_fs) * V(0.28)))})});
                }
                return v_s;
            })({})}));
            v_strikes.invoke(L"forEach"_k, {formula([&](Arguments args216) mutable -> V {
                V v_s = args216[0];
                V v_k = args216[1];
                return v_stroke({v_env, v_part({v_s, V(0), v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.3)) - (v_k * V(0.14))) / V(0.25))})})}), v_col, (V(2.4) * v_u), (V(0.95) * v_a), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
            })});
            V v_e3 = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.6)) / V(0.3))})});
            if(V(v_e3 <= V(0))){
                return V{};
            }
            V v_c1;
            V v_c3;
            if(V((v_cy + (v_fs * V(0.6))) < v_bb[L"y0"_k])){
                (v_c1 = list({(v_cx + (v_tw * V(0.25))), (v_cy + (v_fs * V(0.75)))}));
                (v_c3 = list({root[L"clamp"_k]({(v_cx + (v_tw * V(0.35))), (v_bb[L"x0"_k] + (V(10) * v_u)), (v_bb[L"x1"_k] - (V(10) * v_u))}), (v_bb[L"y0"_k] - (V(6) * v_u))}));
            }else{
                if(V((v_cy - (v_fs * V(0.6))) > v_bb[L"y1"_k])){
                    (v_c1 = list({(v_cx + (v_tw * V(0.25))), (v_cy - (v_fs * V(0.75)))}));
                    (v_c3 = list({root[L"clamp"_k]({(v_cx + (v_tw * V(0.35))), (v_bb[L"x0"_k] + (V(10) * v_u)), (v_bb[L"x1"_k] - (V(10) * v_u))}), (v_bb[L"y1"_k] + (V(6) * v_u))}));
                }else{
                    if(V(v_cx < v_bb[L"x0"_k])){
                        (v_c1 = list({((v_cx + (v_tw / V(2))) + (V(8) * v_u)), (v_cy + (v_fs * V(0.3)))}));
                        (v_c3 = list({(v_bb[L"x0"_k] - (V(6) * v_u)), root[L"clamp"_k]({(v_cy + v_fs), (v_bb[L"y0"_k] + (V(10) * v_u)), (v_bb[L"y1"_k] - (V(10) * v_u))})}));
                    }else{
                        (v_c1 = list({((v_cx - (v_tw / V(2))) - (V(8) * v_u)), (v_cy + (v_fs * V(0.3)))}));
                        (v_c3 = list({(v_bb[L"x1"_k] + (V(6) * v_u)), root[L"clamp"_k]({(v_cy + v_fs), (v_bb[L"y0"_k] + (V(10) * v_u)), (v_bb[L"y1"_k] - (V(10) * v_u))})}));
                    }
                }
            }
            V v_dd = V(std::hypot(((v_c3[V(0)] - v_c1[V(0)])).number(), ((v_c3[V(1)] - v_c1[V(1)])).number()));
            if(([&](V t)->V{return bool(t) ? V(v_dd < (V(260) * v_u)) : t;})(V(v_dd > (V(14) * v_u)))){
                V v_nx = ((-(v_c3[V(1)] - v_c1[V(1)])) / v_dd);
                V v_ny = ((v_c3[V(0)] - v_c1[V(0)]) / v_dd);
                V v_bend = (v_dd * V(0.25));
                V v_c2 = list({(((v_c1[V(0)] + v_c3[V(0)]) / V(2)) + (v_nx * v_bend)), (((v_c1[V(1)] + v_c3[V(1)]) / V(2)) + (v_ny * v_bend))});
                V v_pts = list({});
                for(V v_i = V(0); V(v_i <= V(12)); (v_i++)){
                    verifyBudget();
                    V v_t = (v_i / V(12));
                    v_pts.invoke(L"push"_k, {list({(((((V(1) - v_t) * (V(1) - v_t)) * v_c1[V(0)]) + (((V(2) * v_t) * (V(1) - v_t)) * v_c2[V(0)])) + ((v_t * v_t) * v_c3[V(0)])), (((((V(1) - v_t) * (V(1) - v_t)) * v_c1[V(1)]) + (((V(2) * v_t) * (V(1) - v_t)) * v_c2[V(1)])) + ((v_t * v_t) * v_c3[V(1)]))})});
                }
                v_stroke({v_env, v_part({v_pts, V(0), v_e3}), v_col, (V(2) * v_u), (V(0.9) * v_a), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
                if(V(v_e3 > V(0.95))){
                    V v_p = v_pts[(v_pts[L"length"_k] - V(1))];
                    V v_q = v_pts[(v_pts[L"length"_k] - V(3))];
                    V v_an = V(std::atan2(((v_p[V(1)] - v_q[V(1)])).number(), ((v_p[V(0)] - v_q[V(0)])).number()));
                    V v_L = (V(9) * v_u);
                    v_stroke({v_env, list({list({(v_p[V(0)] - (V(std::cos(((v_an - V(0.5))).number())) * v_L)), (v_p[V(1)] - (V(std::sin(((v_an - V(0.5))).number())) * v_L))}), v_p, list({(v_p[V(0)] - (V(std::cos(((v_an + V(0.5))).number())) * v_L)), (v_p[V(1)] - (V(std::sin(((v_an + V(0.5))).number())) * v_L))})}), v_col, (V(2) * v_u), (V(0.9) * v_a), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"highlightMark"_k) = record({
        {L"name"_k, L"蛍光マーカー"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args217) mutable -> V {
            V v_env = args217[0];
            V v_bb0 = args217[1];
            V v_P = args217[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item218 = v_env;
            V v_sc = item218[L"sc"_k];
            V v_ctx = item218[L"ctx"_k];
            V v_u = v_U({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_dk = v_dark({v_env});
            V v_cands = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"sub"_k]}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_lighten = V(root[L"lum"_k]({v_sc[L"fg"_k]}) > root[L"lum"_k]({v_sc[L"bg"_k]}));
            V v_lb = root[L"lum"_k]({v_sc[L"bg"_k]});
            V v_side = formula([=](Arguments args219) mutable -> V {
                V v_c = args219[0];
                return (v_lighten ? V(root[L"lum"_k]({v_c}) > (v_lb + V(0.06))) : V(root[L"lum"_k]({v_c}) < (v_lb - V(0.06))));
            });
            V v_pool = v_cands.invoke(L"filter"_k, {v_side});
            V v_col = v_pool.invoke(L"find"_k, {formula([&](Arguments args220) mutable -> V {
                V v_c = args220[0];
                return V(root[L"contrast"_k]({v_c, v_sc[L"fg"_k]}) >= V(1.6));
            })});
            V v_weak = V(1);
            if(V(!v_col)){
                if(V(!v_pool[L"length"_k])){
                    return V{};
                }
                (v_col = v_pool.invoke(L"sort"_k, {formula([&](Arguments args221) mutable -> V {
                    V v_x = args221[0];
                    V v_y = args221[1];
                    return (root[L"contrast"_k]({v_y, v_sc[L"fg"_k]}) - root[L"contrast"_k]({v_x, v_sc[L"fg"_k]}));
                })})[V(0)]);
                (v_weak = V(0.7));
            }
            V v_vert = V(v_bh({v_bb}) > (v_bw({v_bb}) * V(1.25)));
            V v_lines = list({});
            if(([&](V t)->V{return bool(t) ? V((v_bb[L"cx"_k]).present()) : t;})(([&](V t)->V{return bool(t) ? v_bb[L"boxes"_k][L"length"_k] : t;})(v_bb[L"boxes"_k]))){
                V v_bx = v_bb[L"boxes"_k].invoke(L"map"_k, {formula([&](Arguments args222) mutable -> V {
                    V v_b = args222[0];
                    return record({{L"x0"_k, ((v_bb[L"cx"_k] + v_b[L"x"_k]) - (v_b[L"w"_k] / V(2)))}, {L"x1"_k, ((v_bb[L"cx"_k] + v_b[L"x"_k]) + (v_b[L"w"_k] / V(2)))}, {L"y0"_k, ((v_bb[L"cy"_k] + v_b[L"y"_k]) - (v_b[L"h"_k] / V(2)))}, {L"y1"_k, ((v_bb[L"cy"_k] + v_b[L"y"_k]) + (v_b[L"h"_k] / V(2)))}});
                })});
                V sourceentry223 = v_bx;
                for(V entry223 : sourceentry223.each()){
                    verifyBudget();
                    V v_b = entry223;
                    V v_key = (v_vert ? ((v_b[L"x0"_k] + v_b[L"x1"_k]) / V(2)) : ((v_b[L"y0"_k] + v_b[L"y1"_k]) / V(2)));
                    V v_sz = (v_vert ? (v_b[L"x1"_k] - v_b[L"x0"_k]) : (v_b[L"y1"_k] - v_b[L"y0"_k]));
                    V v_L = v_lines.invoke(L"find"_k, {formula([&](Arguments args224) mutable -> V {
                        V v_l = args224[0];
                        return V(V(std::abs(((v_l[L"k"_k] - v_key)).number())) < (v_sz * V(0.4)));
                    })});
                    if(V(!v_L)){
                        (v_L = record({{L"k"_k, v_key}, {L"x0"_k, v_b[L"x0"_k]}, {L"x1"_k, v_b[L"x1"_k]}, {L"y0"_k, v_b[L"y0"_k]}, {L"y1"_k, v_b[L"y1"_k]}}));
                        v_lines.invoke(L"push"_k, {v_L});
                    }else{
                        (v_L.at(L"x0"_k) = minimum({v_L[L"x0"_k], v_b[L"x0"_k]}));
                        (v_L.at(L"x1"_k) = maximum({v_L[L"x1"_k], v_b[L"x1"_k]}));
                        (v_L.at(L"y0"_k) = minimum({v_L[L"y0"_k], v_b[L"y0"_k]}));
                        (v_L.at(L"y1"_k) = maximum({v_L[L"y1"_k], v_b[L"y1"_k]}));
                    }
                }
                v_lines.invoke(L"sort"_k, {formula([&](Arguments args225) mutable -> V {
                    V v_a = args225[0];
                    V v_b = args225[1];
                    return (v_vert ? (v_b[L"k"_k] - v_a[L"k"_k]) : (v_a[L"k"_k] - v_b[L"k"_k]));
                })});
            }
            if(V(!v_lines[L"length"_k])){
                (v_lines = list({record({{L"x0"_k, v_bb[L"x0"_k]}, {L"x1"_k, v_bb[L"x1"_k]}, {L"y0"_k, v_bb[L"y0"_k]}, {L"y1"_k, v_bb[L"y1"_k]}})}));
            }
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_lighten ? L"screen"_v : L"multiply"_v));
            v_lines.invoke(L"slice"_k, {V(0), V(4)}).invoke(L"forEach"_k, {formula([&](Arguments args226) mutable -> V {
                V v_L = args226[0];
                V v_k = args226[1];
                V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.1)) - (v_k * V(0.22))) / V(0.4))})});
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_pts = list({});
                V v_s = (v_vert ? (v_L[L"x1"_k] - v_L[L"x0"_k]) : (v_L[L"y1"_k] - v_L[L"y0"_k]));
                V v_M = V(14);
                V v_a0 = ((v_vert ? v_L[L"y0"_k] : v_L[L"x0"_k]) - (v_s * V(0.12)));
                V v_a1 = ((v_vert ? v_L[L"y1"_k] : v_L[L"x1"_k]) + (v_s * V(0.12)));
                V v_aE = root[L"lerp"_k]({v_a0, v_a1, v_e});
                V v_c0 = (v_vert ? (v_L[L"x0"_k] + (v_s * V(0.52))) : (v_L[L"y0"_k] + (v_s * V(0.46))));
                V v_c1 = (v_vert ? (v_L[L"x1"_k] + (v_s * V(0.06))) : (v_L[L"y1"_k] + (v_s * V(0.06))));
                V v_sl = (v_s * V(0.18));
                for(V v_i = V(0); V(v_i <= v_M); (v_i++)){
                    verifyBudget();
                    V v_t = (v_i / v_M);
                    V v_a = root[L"lerp"_k]({(v_a0 + v_sl), v_aE, v_t});
                    v_pts.invoke(L"push"_k, {(v_vert ? list({(v_c1 + ((root[L"noise1"_k]({(v_t * V(4)), v_P[L"seed"_k]}) * V(1.5)) * v_u)), v_a}) : list({v_a, (v_c0 + ((root[L"noise1"_k]({(v_t * V(4)), v_P[L"seed"_k]}) * V(1.5)) * v_u))}))});
                }
                for(V v_i = v_M; V(v_i >= V(0)); (v_i--)){
                    verifyBudget();
                    V v_t = (v_i / v_M);
                    V v_a = root[L"lerp"_k]({v_a0, (v_aE - (V(v_e < V(1)) ? V(0) : v_sl)), v_t});
                    v_pts.invoke(L"push"_k, {(v_vert ? list({(v_c0 + ((root[L"noise1"_k]({((v_t * V(4)) + V(9)), v_P[L"seed"_k]}) * V(1.5)) * v_u)), v_a}) : list({v_a, (v_c1 + ((root[L"noise1"_k]({((v_t * V(4)) + V(9)), v_P[L"seed"_k]}) * V(1.5)) * v_u))}))});
                }
                v_polys({v_env, list({v_pts}), v_col, (((v_dk ? V(0.6) : V(0.62)) * v_o) * v_weak)});
                return {};
            })});
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    }));
    (v_DEF.at(L"heartsStars"_k) = record({
        {L"name"_k, L"ハートと星"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args227) mutable -> V {
            V v_env = args227[0];
            V v_bb0 = args227[1];
            V v_P = args227[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item228 = v_env;
            V v_W = item228[L"W"_k];
            V v_H = item228[L"H"_k];
            V v_sc = item228[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_K = minimum({V(7), ((V(3) + (v_P[L"n"_k] | V(0))) + (v_P[L"big"_k] ? V(1) : V(0)))});
            V v_v = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_pad = ((V(26) * v_u) + (v_bh({v_bb}) * V(0.15)));
            V v_X0 = (v_bb[L"x0"_k] - v_pad);
            V v_X1 = (v_bb[L"x1"_k] + v_pad);
            V v_Y0 = (v_bb[L"y0"_k] - v_pad);
            V v_Y1 = (v_bb[L"y1"_k] + v_pad);
            V v_per = (V(2) * (((v_X1 - v_X0) + v_Y1) - v_Y0));
            V v_cols = list({v_sc[L"accent"_k], v_sc[L"fg"_k], (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_sc[L"bg"_k]}) > V(1.8)) : t;})(v_sc[L"accent2"_k]) ? v_sc[L"accent2"_k] : v_sc[L"accent"_k])});
            for(V v_i = V(0); V(v_i < v_K); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args229) mutable -> V {
                    V v_k = args229[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_t = ((((v_i + V(0.3)) + (v_r({V(1)}) * V(0.4))) / v_K) * v_per);
                V v_x;
                V v_y;
                if(V(v_t < (v_X1 - v_X0))){
                    (v_x = (v_X0 + v_t));
                    (v_y = v_Y0);
                }else{
                    if(V((v_t -= (v_X1 - v_X0)) < (v_Y1 - v_Y0))){
                        (v_x = v_X1);
                        (v_y = (v_Y0 + v_t));
                    }else{
                        if(V((v_t -= (v_Y1 - v_Y0)) < (v_X1 - v_X0))){
                            (v_x = (v_X1 - v_t));
                            (v_y = v_Y1);
                        }else{
                            (v_t -= (v_X1 - v_X0));
                            (v_x = v_X0);
                            (v_y = (v_Y1 - v_t));
                        }
                    }
                }
                (v_x = root[L"clamp"_k]({v_x, (V(24) * v_u), (v_W - (V(24) * v_u))}));
                (v_y = root[L"clamp"_k]({v_y, (V(24) * v_u), (v_H - (V(24) * v_u))}));
                if(V(v_clearOf({v_bb, v_x, v_y, (V(6) * v_u), V(1)}) < V(1))){
                    continue;
                }
                V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.05)) - (v_i * V(0.07))) / V(0.3))}), V(2.4)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                if(V(v_q <= V(0.01))){
                    continue;
                }
                V v_s = (((V(v_i == V(0)) ? V(36) : (V(18) + (v_r({V(2)}) * V(14)))) * v_u) * v_q);
                V v_yy = (v_y + ((V(std::sin((((v_env[L"ltb"_k] * V(3)) + (v_i * V(1.7)))).number())) * V(3)) * v_u));
                V v_rot = ((V(std::sin((((v_env[L"ltb"_k] * V(2)) + v_i)).number())) * V(10)) + (root[L"rs"_k]({v_P[L"seed"_k], v_i, V(3)}) * V(15)));
                V v_isHeart = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V((v_i % V(2)) == V(0)) : t;})(V(v_v == V(2)));})(V(v_v == V(0)));
                V v_pts = (v_isHeart ? v_heart({V(0), V(0), v_s}) : v_star5({V(0), V(0), v_s, (v_s * V(0.45))}));
                V v_c = V(std::cos(((v_rot * v_DEG)).number()));
                V v_sn = V(std::sin(((v_rot * v_DEG)).number()));
                (v_pts = v_pts.invoke(L"map"_k, {formula([&](Arguments args230) mutable -> V {
                    V item231 = args230[0];
                    V v_px = item231[0u];
                    V v_py = item231[1u];
                    return list({((v_x + (v_px * v_c)) - (v_py * v_sn)), ((v_yy + (v_px * v_sn)) + (v_py * v_c))});
                })}));
                V v_col = v_cols[(v_i % V(3))];
                if(V(v_r({V(4)}) < V(0.35))){
                    v_stroke({v_env, v_pts, v_col, (V(2.2) * v_u), v_o, V(false), record({{L"close"_k, V(true)}, {L"join"_k, L"round"_v}})});
                }else{
                    v_polys({v_env, list({v_pts}), v_col, v_o, V(true)});
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"watermarkKanji"_k) = record({
        {L"name"_k, L"透かし大漢字"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"back"_v},
        {L"draw"_k, formula([=](Arguments args232) mutable -> V {
            V v_env = args232[0];
            V v_bb = args232[1];
            V v_P = args232[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V item233 = v_env;
            V v_W = item233[L"W"_k];
            V v_H = item233[L"H"_k];
            V v_sc = item233[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_ch = v_lyricChar({v_env, v_P[L"v"_k]});
            if(V(!v_ch)){
                return V{};
            }
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})});
            V v_S = (minimum({(v_H * V(0.86)), (v_W * V(0.92))}) * (V(1.06) - (V(0.06) * v_e)));
            V v_x = (v_P[L"right"_k] ? (v_W - (v_S * V(0.3))) : (v_S * V(0.3)));
            V v_y = (((v_H * V(0.5)) + (((v_P[L"low"_k] ? V(1) : (-V(1))) * v_H) * V(0.06))) - ((v_env[L"ltb"_k] * V(5)) * v_u));
            V v_outline = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_font = (V(((v_P[L"v"_k] | V(0)) % V(3)) == V(0)) ? v_env[L"st"_k][L"fonts"_k][L"display"_k][V(0)] : v_serifF({v_env}));
            if(v_outline){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_font}, {L"size"_k, v_S}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"sub"_k]}, {L"fill"_k, V(false)}, {L"stroke"_k, (V(1.6) * v_u)}, {L"alpha"_k, ((V(0.32) * v_e) * v_o)}, {L"ghost"_k, V(false)}})});
            }else{
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_font}, {L"size"_k, v_S}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"dim"_k]}, {L"alpha"_k, (v_e * v_o)}, {L"ghost"_k, V(false)}})});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"verticalStrip"_k) = record({
        {L"name"_k, L"縦書き帯"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args234) mutable -> V {
            V v_env = args234[0];
            V v_bb0 = args234[1];
            V v_P = args234[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item235 = v_env;
            V v_W = item235[L"W"_k];
            V v_H = item235[L"H"_k];
            V v_sc = item235[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_all = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"text"_k];})(v_env[L"cut"_k][L"lineText"_k]))).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L"　"_v})}).invoke(L"slice"_k, {V(0), V(26)});
            if(V(!v_all.invoke(L"join"_k, {L""_v}).invoke(L"trim"_k))){
                return V{};
            }
            V v_fs = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.022)), (V(15) * v_u), (V(24) * v_u)});
            V v_track = V(0.28);
            V v_step = (v_fs * (V(1) + v_track));
            V v_clear = (V(44) * v_u);
            V v_font = (((v_P[L"v"_k] | V(0)) % V(2)) ? v_serifF({v_env}) : v_bodyF({v_env}));
            V v_best = V(nullptr);
            V sourceentry236 = list({V(!V(!v_P[L"right"_k])), V(!v_P[L"right"_k])});
            for(V entry236 : sourceentry236.each()){
                verifyBudget();
                V v_right = entry236;
                V sourceentry237 = list({V(!v_P[L"low"_k]), V(!V(!v_P[L"low"_k]))});
                for(V entry237 : sourceentry237.each()){
                    verifyBudget();
                    V v_top = entry237;
                    V v_x = (v_right ? (v_W - (v_m * V(0.95))) : (v_m * V(0.95)));
                    V v_hClear = ([&](V t)->V{return bool(t) ? t : V((v_x - (v_fs * V(1.8))) > (v_bb[L"x1"_k] + v_clear));})(V((v_x + (v_fs * V(1.8))) < (v_bb[L"x0"_k] - v_clear)));
                    V v_y0 = (v_top ? ((v_m * V(1.6)) + v_fs) : V(nullptr));
                    V v_yEnd = (v_top ? V(nullptr) : (v_H - (v_m * V(1.3))));
                    V v_avail = (v_hClear ? ((v_H - (v_m * V(2.9))) - v_fs) : (v_top ? ((v_bb[L"y0"_k] - v_clear) - v_y0) : (v_yEnd - (v_bb[L"y1"_k] + v_clear))));
                    V v_n = minimum({v_all[L"length"_k], V(std::floor(((v_avail / v_step)).number()))});
                    if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_n > (v_best[L"n"_k] + V(1)));})(V(!v_best)) : t;})(V(v_n >= V(4)))){
                        (v_best = record({{L"right"_k, v_right}, {L"top"_k, v_top}, {L"x"_k, v_x}, {L"y0"_k, v_y0}, {L"yEnd"_k, v_yEnd}, {L"n"_k, v_n}}));
                    }
                }
            }
            if(V(!v_best)){
                return V{};
            }
            V v_chars = v_all.invoke(L"slice"_k, {V(0), v_best[L"n"_k]});
            V v_text = v_chars.invoke(L"join"_k, {L""_v});
            V v_th = ((v_best[L"n"_k] * v_step) - (v_fs * v_track));
            V v_y0 = (v_best[L"top"_k] ? v_best[L"y0"_k] : (v_best[L"yEnd"_k] - v_th));
            V v_x = v_best[L"x"_k];
            V v_shown = V(std::ceil(((v_best[L"n"_k] * root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.08)) / V(0.55))}))).number()));
            if(V(v_shown > V(0))){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_chars.invoke(L"slice"_k, {V(0), v_shown}).invoke(L"join"_k, {L""_v})}, {L"font"_k, v_font}, {L"size"_k, v_fs}, {L"x"_k, v_x}, {L"y"_k, v_y0}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, v_track}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (V(0.9) * v_o)}, {L"ghost"_k, V(false)}})});
            }
            V v_rx = (v_x + (((v_best[L"right"_k] ? (-V(1)) : V(1)) * v_fs) * V(1.1)));
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})});
            v_stroke({v_env, list({list({v_rx, (v_y0 - (v_fs * V(0.2)))}), list({v_rx, ((v_y0 - (v_fs * V(0.2))) + ((v_th + (v_fs * V(0.4))) * v_e))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.7) * v_o)});
            v_env.invoke(L"rect"_k, {(v_rx - (V(2) * v_u)), ((v_y0 - (v_fs * V(0.2))) - (V(12) * v_u)), (V(4) * v_u), (V(8) * v_u), v_sc[L"accent"_k], (v_o * v_e), V(false)});
            v_label({v_env, v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))}), v_x, (v_y0 - (v_fs * V(1.6))), record({{L"size"_k, (v_FS({v_env}) * V(0.75))}, {L"align"_k, L"center"_v}, {L"alpha"_k, (v_o * v_e)}})});
            return {};
        })}
    }));
    V v_AZ = L"ABCDEFGHIJKLMNOPQRSTUVWXYZ"_v;
    (v_DEF.at(L"romajiLine"_k) = record({
        {L"name"_k, L"ローマ字"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args238) mutable -> V {
            V v_env = args238[0];
            V v_bb0 = args238[1];
            V v_P = args238[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item239 = v_env;
            V v_W = item239[L"W"_k];
            V v_H = item239[L"H"_k];
            V v_sc = item239[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_raw = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k);
            if(V(!v_raw)){
                return V{};
            }
            V v_str = (v_env[L"cut"_k][L"note"_k] ? string(v_env[L"cut"_k][L"note"_k]) : V(nullptr));
            if(V(!v_str)){
                V v_rj = root[L"romaji"_k]({v_raw.invoke(L"replace"_k, {regex(L"[、。！？!?,.・「」]", L"g"), L" "_v})});
                (v_str = (v_rj ? v_rj.invoke(L"toUpperCase"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k) : flatten({v_raw}).invoke(L"filter"_k, {formula([&](Arguments args240) mutable -> V {
                    V v_c = args240[0];
                    return v_c.invoke(L"trim"_k);
                })}).invoke(L"slice"_k, {V(0), V(6)}).invoke(L"map"_k, {formula([&](Arguments args241) mutable -> V {
                    V v_c = args241[0];
                    return (L"U+"_v + v_c.invoke(L"codePointAt"_k, {V(0)}).invoke(L"toString"_k, {V(16)}).invoke(L"toUpperCase"_k));
                })}).invoke(L"join"_k, {L" "_v})));
            }
            V v_font = (((v_P[L"v"_k] | V(0)) % V(2)) ? v_bodyF({v_env}) : v_monoF({v_env}));
            V v_track = V(0.34);
            V v_fs = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.018)), (V(12) * v_u), (V(20) * v_u)});
            V v_maxW = minimum({(v_W - (v_m * V(2.4))), maximum({(v_bw({v_bb}) * V(1.15)), (v_W * V(0.4))})});
            V v_tw = v_textW({v_str, v_font, v_fs, v_track});
            if(V(v_tw > v_maxW)){
                (v_fs = maximum({(V(10) * v_u), ((v_fs * v_maxW) / v_tw)}));
                (v_tw = v_textW({v_str, v_font, v_fs, v_track}));
            }
            while(([&](V t)->V{return bool(t) ? V(v_str[L"length"_k] > V(4)) : t;})(V(v_tw > v_maxW))){
                verifyBudget();
                (v_str = v_str.invoke(L"slice"_k, {V(0), (-V(2))}));
                (v_tw = v_textW({(v_str + L"..."_v), v_font, v_fs, v_track}));
                if(V(v_tw <= v_maxW)){
                    (v_str += L"..."_v);
                    break;
                }
            }
            V v_gap = ((V(18) * v_u) + (v_bh({v_bb}) * V(0.1)));
            V v_below = V(!V(!v_P[L"low"_k]));
            V v_y = (v_below ? ((v_bb[L"y1"_k] + v_gap) + (v_fs * V(0.5))) : ((v_bb[L"y0"_k] - v_gap) - (v_fs * V(0.5))));
            if(([&](V t)->V{return bool(t) ? t : V(v_y > (v_H - (v_m * V(0.6))));})(V(v_y < (v_m * V(0.6))))){
                (v_below = V(!v_below));
                (v_y = (v_below ? ((v_bb[L"y1"_k] + v_gap) + (v_fs * V(0.5))) : ((v_bb[L"y0"_k] - v_gap) - (v_fs * V(0.5)))));
            }
            V v_cx = root[L"clamp"_k]({((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)), (v_m + (v_tw / V(2))), ((v_W - v_m) - (v_tw / V(2)))});
            V v_chars = flatten({v_str});
            V v_n = v_chars[L"length"_k];
            V v_out = v_chars.invoke(L"map"_k, {formula([&](Arguments args242) mutable -> V {
                V v_c = args242[0];
                V v_i = args242[1];
                if(V(v_c == L" "_v)){
                    return L" "_v;
                }
                V v_ti = (V(0.06) + ((v_i / maximum({V(1), v_n})) * V(0.5)));
                if(V(v_env[L"lt"_k] >= v_ti)){
                    return v_c;
                }
                if(V(v_env[L"lt"_k] < (v_ti - V(0.22)))){
                    return L" "_v;
                }
                return v_AZ[(root[L"h"_k]({v_P[L"seed"_k], v_i, v_env[L"step"_k]}) % V(26))];
            })}).invoke(L"join"_k, {L""_v});
            v_label({v_env, v_out, (v_cx - (v_tw / V(2))), v_y, record({{L"font"_k, v_font}, {L"size"_k, v_fs}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_o * v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.2))})}))}, {L"track"_k, v_track}})});
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.5))})});
            V v_hl = ((V(36) * v_u) * v_e);
            V v_g = (V(14) * v_u);
            v_segs({v_env, list({list({(((v_cx - (v_tw / V(2))) - v_g) - v_hl), v_y, ((v_cx - (v_tw / V(2))) - v_g), v_y}), list({((v_cx + (v_tw / V(2))) + v_g), v_y, (((v_cx + (v_tw / V(2))) + v_g) + v_hl), v_y})}), (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), maximum({V(1), v_u}), (V(0.8) * v_o)});
            return {};
        })}
    }));
    bindFormula(v_lentil, [=](Arguments args243) mutable -> V {
        V v_xo = args243[0];
        V v_yT = args243[1];
        V v_yB = args243[2];
        V v_aw = args243[3];
        V v_tb = args243[4];
        V v_side = args243[5];
        V v_pts = list({list({v_xo, v_yT}), list({(v_xo - (v_side * v_aw)), v_yT})});
        V v_M = V(16);
        V v_h = (v_yB - v_yT);
        for(V v_i = V(1); V(v_i < v_M); (v_i++)){
            verifyBudget();
            V v_t = (v_i / v_M);
            V v_b = V(std::pow((V(std::sin(((v_t * V(3.141592653589793))).number()))).number(), (V(0.7)).number()));
            v_pts.invoke(L"push"_k, {list({(v_xo - (v_side * (v_aw - ((v_aw - v_tb) * v_b)))), (v_yT + (v_h * v_t))})});
        }
        v_pts.invoke(L"push"_k, {list({(v_xo - (v_side * v_aw)), v_yB}), list({v_xo, v_yB})});
        return v_pts;
    });
    (v_DEF.at(L"bracketsJP"_k) = record({
        {L"name"_k, L"隅付き括弧"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args244) mutable -> V {
            V v_env = args244[0];
            V v_bb0 = args244[1];
            V v_P = args244[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item245 = v_env;
            V v_W = item245[L"W"_k];
            V v_H = item245[L"H"_k];
            V v_sc = item245[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})});
            V v_pOut = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_sl = ((((V(1) - v_e) + (v_pOut * V(0.6))) * V(60)) * v_u);
            V v_vert = V(v_bh({v_bb}) > (v_bw({v_bb}) * V(1.25)));
            V v_col = (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
            V v_a = (v_o * root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.12))}));
            if(V(!v_vert)){
                V v_h = (root[L"clamp"_k]({((v_bh({v_bb}) * V(1.08)) + (V(16) * v_u)), (V(40) * v_u), (v_H * V(0.6))}) * (V(0.5) + (V(0.5) * v_e)));
                V v_aw = minimum({(v_h * V(0.24)), ((V(26) * v_u) + (minimum({v_W, v_H}) * V(0.028)))});
                V v_tb = (v_aw * V(0.3));
                V v_gap = ((V(12) * v_u) + (v_bh({v_bb}) * V(0.05)));
                V v_yc = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
                V v_xl = maximum({(v_bb[L"x0"_k] - v_gap), (v_aw + (V(6) * v_u))});
                V v_xr = minimum({(v_bb[L"x1"_k] + v_gap), ((v_W - v_aw) - (V(6) * v_u))});
                v_polys({v_env, list({v_lentil({((v_xl - v_aw) - v_sl), (v_yc - (v_h / V(2))), (v_yc + (v_h / V(2))), v_aw, v_tb, (-V(1))}), v_lentil({((v_xr + v_aw) + v_sl), (v_yc - (v_h / V(2))), (v_yc + (v_h / V(2))), v_aw, v_tb, V(1)})}), v_col, v_a, V(true)});
            }else{
                V v_wv = (root[L"clamp"_k]({((v_bw({v_bb}) * V(1.05)) + (V(16) * v_u)), (V(40) * v_u), (v_W * V(0.6))}) * (V(0.5) + (V(0.5) * v_e)));
                V v_aw = minimum({(v_wv * V(0.24)), ((V(26) * v_u) + (minimum({v_W, v_H}) * V(0.028)))});
                V v_tb = (v_aw * V(0.3));
                V v_gap = ((V(12) * v_u) + (v_bw({v_bb}) * V(0.05)));
                V v_xc = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
                V v_xL = (v_xc - (v_wv / V(2)));
                V v_M = V(16);
                V v_yt = (maximum({(v_bb[L"y0"_k] - v_gap), (v_aw + (V(6) * v_u))}) - v_sl);
                V v_yb = (minimum({(v_bb[L"y1"_k] + v_gap), ((v_H - v_aw) - (V(6) * v_u))}) + v_sl);
                V v_mk = formula([=](Arguments args246) mutable -> V {
                    V v_yi = args246[0];
                    V v_dir = args246[1];
                    V v_p = list({list({v_xL, (v_yi + (v_dir * v_aw))}), list({v_xL, v_yi})});
                    for(V v_i = V(1); V(v_i < v_M); (v_i++)){
                        verifyBudget();
                        V v_t = (v_i / v_M);
                        V v_b = V(std::pow((V(std::sin(((v_t * V(3.141592653589793))).number()))).number(), (V(0.7)).number()));
                        v_p.invoke(L"push"_k, {list({(v_xL + (v_wv * v_t)), (v_yi + ((v_dir * (v_aw - v_tb)) * v_b))})});
                    }
                    v_p.invoke(L"push"_k, {list({(v_xL + v_wv), v_yi}), list({(v_xL + v_wv), (v_yi + (v_dir * v_aw))})});
                    return v_p;
                });
                v_polys({v_env, list({v_mk({v_yt, (-V(1))}), v_mk({v_yb, V(1)})}), v_col, v_a, V(true)});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"seal"_k) = record({
        {L"name"_k, L"落款"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args247) mutable -> V {
            V v_env = args247[0];
            V v_bb0 = args247[1];
            V v_P = args247[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item248 = v_env;
            V v_sc = item248[L"sc"_k];
            V v_ctx = item248[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0.08));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_ch = v_lyricChar({v_env, (V(3) + (v_P[L"v"_k] | V(0)))});
            if(V(!v_ch)){
                return V{};
            }
            V v_S = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.074)), (V(48) * v_u), (V(92) * v_u)});
            V v_sp = v_nearBB({v_env, v_bb, (v_S * V(1.3)), (v_S * V(1.3)), assign({record(), v_P, record({{L"right"_k, V((v_P[L"v"_k] % V(3)) != V(2))}, {L"low"_k, V(true)}})}), (V(14) * v_u)});
            V v_p = root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.08)) / V(0.3))});
            V v_q = v_E[L"outCubic"_k]({v_p});
            V v_a = ((root[L"clamp"_k]({(v_p * V(4))}) * v_o) * (v_sp[L"ok"_k] ? V(1) : V(0.4)));
            V v_s = root[L"lerp"_k]({V(1.5), V(1), v_q});
            V v_rot = (((root[L"rs"_k]({v_P[L"seed"_k], V(1)}) * V(5)) - ((V(1) - v_q) * V(12))) * v_DEG);
            V v_round = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_sp[L"cx"_k], v_sp[L"cy"_k]});
            v_ctx.invoke(L"rotate"_k, {v_rot});
            v_ctx.invoke(L"scale"_k, {v_s, v_s});
            V v_h = (v_S / V(2));
            V v_pts = list({});
            if(v_round){
                for(V v_i = V(0); V(v_i < V(28)); (v_i++)){
                    verifyBudget();
                    V v_an = ((v_i / V(28)) * v_TAU);
                    V v_r = (v_h * (V(1) + (root[L"rs"_k]({v_P[L"seed"_k], v_i, V(2)}) * V(0.025))));
                    v_pts.invoke(L"push"_k, {list({(V(std::cos((v_an).number())) * v_r), (V(std::sin((v_an).number())) * v_r)})});
                }
            }else{
                V v_c = list({list({(-v_h), (-v_h)}), list({v_h, (-v_h)}), list({v_h, v_h}), list({(-v_h), v_h})});
                for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                    verifyBudget();
                    V v_p0 = v_c[v_k];
                    V v_p1 = v_c[((v_k + V(1)) % V(4))];
                    for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                        verifyBudget();
                        V v_t = (v_i / V(4));
                        V v_j = ((root[L"rs"_k]({v_P[L"seed"_k], v_k, v_i, V(3)}) * V(1.3)) * v_u);
                        v_pts.invoke(L"push"_k, {list({(root[L"lerp"_k]({v_p0[V(0)], v_p1[V(0)], v_t}) + ((v_k % V(2)) ? v_j : V(0))), (root[L"lerp"_k]({v_p0[V(1)], v_p1[V(1)], v_t}) + ((v_k % V(2)) ? V(0) : v_j))})});
                    }
                }
            }
            v_polys({v_env, list({v_pts}), v_sc[L"accent"_k], (v_a * V(0.95)), V(false)});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_inner = V(((v_P[L"v"_k] | V(0)) % V(3)) == V(2));
                if(v_inner){
                    if(v_round){
                        v_env.invoke(L"circle"_k, {V(0), V(0), (v_h * V(0.84)), V(nullptr), v_sc[L"bg"_k], (V(1.6) * v_u), v_a, V(false)});
                    }else{
                        v_stroke({v_env, list({list({((-v_h) * V(0.84)), ((-v_h) * V(0.84))}), list({(v_h * V(0.84)), ((-v_h) * V(0.84))}), list({(v_h * V(0.84)), (v_h * V(0.84))}), list({((-v_h) * V(0.84)), (v_h * V(0.84))})}), v_sc[L"bg"_k], (V(1.6) * v_u), v_a, V(false), record({{L"close"_k, V(true)}})});
                    }
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, (V(v_serifF({v_env}) == L"mincho_light"_v) ? L"mincho_bold"_v : v_serifF({v_env}))}, {L"size"_k, (v_S * V(0.62))}, {L"x"_k, V(0)}, {L"y"_k, (v_S * V(0.02))}, {L"color"_k, v_sc[L"bg"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_sp2 = list({});
                for(V v_i = V(0); V(v_i < V(9)); (v_i++)){
                    verifyBudget();
                    v_sp2.invoke(L"push"_k, {list({((root[L"rs"_k]({v_P[L"seed"_k], v_i, V(5)}) * v_h) * V(0.9)), ((root[L"rs"_k]({v_P[L"seed"_k], v_i, V(6)}) * v_h) * V(0.9)), ((V(0.6) + (root[L"r"_k]({v_P[L"seed"_k], v_i, V(7)}) * V(1.6))) * v_u)})});
                }
                v_dots({v_env, v_sp2, v_sc[L"bg"_k], (v_a * V(0.7))});
            }
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    }));
    V sourceentry249 = keys(v_DEF);
    for(V entry249 : sourceentry249.each()){
        verifyBudget();
        V v_k = entry249;
        root[L"register"_k]({L"decor"_v, v_k, v_DEF[v_k], v_PK});
    }
}
}
