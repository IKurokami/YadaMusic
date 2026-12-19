// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_decorB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_decorB(V root){
    V v_nearBB=deferred();
    V v_cornerSpot=deferred();
    V v_freeRects=deferred();
    V v_stroke=deferred();
    V v_strokes=deferred();
    V v_segs=deferred();
    V v_arcs=deferred();
    V v_dots=deferred();
    V v_rings=deferred();
    V v_rects=deferred();
    V v_polys=deferred();
    V v_rrPath=deferred();
    V v_rrStroke=deferred();
    V v_rrFill=deferred();
    V v_dash=deferred();
    V v_part=deferred();
    V v_along=deferred();
    V v_lyricChar=deferred();
    V v_glyphLines=deferred();
    V v_withSettle=deferred();
    V v_kamonPaths=deferred();
    V v_kumo=deferred();
    V v_waveCrest=deferred();
    V v_sheetCorner=deferred();
    V v_cloudOutline=deferred();
    V v_bandSpot=deferred();
    V v_E = root[L"E"_k];
    V v_PK = L"decorB"_v;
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
    V v_dispF = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_black"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"display"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"display"_k]));
    });
    V v_dark = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        return V(root[L"lum"_k]({v_env[L"sc"_k][L"bg"_k]}) < V(0.5));
    });
    V v_inE = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        V v_d = fallback(args8[1], V(0.4));
        V v_delay = fallback(args8[2], V(0));
        V v_ease = fallback(args8[3], v_E[L"outExpo"_k]);
        return v_ease({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_outE = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_L2 = formula([=](Arguments args10) mutable -> V {
        V v_a = args10[0];
        V v_b = args10[1];
        V v_t = args10[2];
        return list({(v_a[V(0)] + ((v_b[V(0)] - v_a[V(0)]) * v_t)), (v_a[V(1)] + ((v_b[V(1)] - v_a[V(1)]) * v_t))});
    });
    V v_colOf = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_c = args11[1];
        V v_g = args11[2];
        return (V(v_env[L"pass"_k] == L"main"_v) ? v_c : (v_g ? v_env[L"passColor"_k] : V(nullptr)));
    });
    V v_FS = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        return maximum({V(12), (V(16) * v_U({v_env}))});
    });
    V v_vis = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        V v_c = args13[1];
        V v_min = fallback(args13[2], V(1.5));
        return (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_env[L"sc"_k][L"bg"_k]}) >= v_min) : t;})(v_c) ? v_c : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_ACC = formula([=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        return v_vis({v_env, v_env[L"sc"_k][L"accent"_k]});
    });
    V v_ACC2 = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        return v_vis({v_env, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"accent"_k];})(v_env[L"sc"_k][L"accent2"_k])});
    });
    V v_BBC = cache();
    V v_getBB = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_bb = args16[1];
        if(([&](V t)->V{return bool(t) ? v_BBC.invoke(L"has"_k, {v_env[L"cut"_k]}) : t;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k] : t;})(V(v_env[L"pOut"_k] > V(0))))){
            return v_BBC.invoke(L"get"_k, {v_env[L"cut"_k]});
        }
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
    V v_bw = formula([=](Arguments args17) mutable -> V {
        V v_bb = args17[0];
        return (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
    });
    V v_bh = formula([=](Arguments args18) mutable -> V {
        V v_bb = args18[0];
        return (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
    });
    V v_hitBB = formula([=](Arguments args19) mutable -> V {
        V v_x0 = args19[0];
        V v_y0 = args19[1];
        V v_x1 = args19[2];
        V v_y1 = args19[3];
        V v_bb = args19[4];
        V v_pad = fallback(args19[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    V v_isVert = formula([=](Arguments args20) mutable -> V {
        V v_bb = args20[0];
        return V(v_bh({v_bb}) > (v_bw({v_bb}) * V(1.25)));
    });
    bindFormula(v_nearBB, [=](Arguments args21) mutable -> V {
        V v_env = args21[0];
        V v_bb = args21[1];
        V v_w = args21[2];
        V v_h = args21[3];
        V v_P = args21[4];
        V v_gap = args21[5];
        V item22 = v_env;
        V v_W = item22[L"W"_k];
        V v_H = item22[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.8));
        V v_sx0 = (v_P[L"right"_k] ? V(1) : (-V(1)));
        V v_sy0 = (v_P[L"low"_k] ? V(1) : (-V(1)));
        V v_order = (v_P[L"corner"_k] ? list({list({v_sx0, v_sy0}), list({(-v_sx0), v_sy0}), list({v_sx0, (-v_sy0)}), list({(-v_sx0), (-v_sy0)})}) : list({list({v_sx0, v_sy0}), list({v_sx0, (-v_sy0)}), list({(-v_sx0), v_sy0}), list({(-v_sx0), (-v_sy0)})}));
        V v_tries = list({});
        V sourceentry23 = v_order;
        for(V entry23 : sourceentry23.each()){
            verifyBudget();
            V item24 = entry23;
            V v_sx = item24[0u];
            V v_sy = item24[1u];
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
        V sourceentry25 = v_tries;
        for(V entry25 : sourceentry25.each()){
            verifyBudget();
            V item26 = entry25;
            V v_x = item26[0u];
            V v_y = item26[1u];
            V v_sx = item26[2u];
            V v_sy = item26[3u];
            V v_X = root[L"clamp"_k]({v_x, v_m, maximum({v_m, ((v_W - v_m) - v_w)})});
            V v_Y = root[L"clamp"_k]({v_y, v_m, maximum({v_m, ((v_H - v_m) - v_h)})});
            if(V(!v_hitBB({v_X, v_Y, (v_X + v_w), (v_Y + v_h), v_bb, (v_gap * V(0.4))}))){
                return record({{L"x"_k, v_X}, {L"y"_k, v_Y}, {L"cx"_k, (v_X + (v_w / V(2)))}, {L"cy"_k, (v_Y + (v_h / V(2)))}, {L"ok"_k, V(true)}, {L"sx"_k, v_sx}, {L"sy"_k, v_sy}});
            }
        }
        return v_cornerSpot({v_env, v_bb, v_w, v_h, v_P});
    });
    bindFormula(v_cornerSpot, [=](Arguments args27) mutable -> V {
        V v_env = args27[0];
        V v_bb = args27[1];
        V v_w = args27[2];
        V v_h = args27[3];
        V v_P = args27[4];
        V v_mk = fallback(args27[5], V(1));
        V item28 = v_env;
        V v_W = item28[L"W"_k];
        V v_H = item28[L"H"_k];
        V v_m = (v_MG({v_env}) * v_mk);
        V v_sx0 = (v_P[L"right"_k] ? V(1) : (-V(1)));
        V v_sy0 = (v_P[L"low"_k] ? V(1) : (-V(1)));
        V v_order = list({list({v_sx0, v_sy0}), list({(-v_sx0), v_sy0}), list({v_sx0, (-v_sy0)}), list({(-v_sx0), (-v_sy0)})});
        V v_best = V(nullptr);
        V v_bestA = V(1000000000000000000);
        V sourceentry29 = v_order;
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V item30 = entry29;
            V v_sx = item30[0u];
            V v_sy = item30[1u];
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
    V v_spot = formula([=](Arguments args31) mutable -> V {
        V v_env = args31[0];
        V v_bb = args31[1];
        V v_w = args31[2];
        V v_h = args31[3];
        V v_P = args31[4];
        V v_gap = args31[5];
        return (v_P[L"corner"_k] ? v_cornerSpot({v_env, v_bb, v_w, v_h, v_P}) : v_nearBB({v_env, v_bb, v_w, v_h, v_P, v_gap}));
    });
    bindFormula(v_freeRects, [=](Arguments args32) mutable -> V {
        V v_env = args32[0];
        V v_bb = args32[1];
        V v_gap = args32[2];
        V item33 = v_env;
        V v_W = item33[L"W"_k];
        V v_H = item33[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.8));
        V v_out = list({record({{L"x"_k, v_m}, {L"y"_k, v_m}, {L"w"_k, (v_W - (V(2) * v_m))}, {L"h"_k, ((v_bb[L"y0"_k] - v_gap) - v_m)}, {L"side"_k, L"t"_v}}), record({{L"x"_k, v_m}, {L"y"_k, (v_bb[L"y1"_k] + v_gap)}, {L"w"_k, (v_W - (V(2) * v_m))}, {L"h"_k, (((v_H - v_m) - v_bb[L"y1"_k]) - v_gap)}, {L"side"_k, L"b"_v}}), record({{L"x"_k, v_m}, {L"y"_k, v_m}, {L"w"_k, ((v_bb[L"x0"_k] - v_gap) - v_m)}, {L"h"_k, (v_H - (V(2) * v_m))}, {L"side"_k, L"l"_v}}), record({{L"x"_k, (v_bb[L"x1"_k] + v_gap)}, {L"y"_k, v_m}, {L"w"_k, (((v_W - v_m) - v_bb[L"x1"_k]) - v_gap)}, {L"h"_k, (v_H - (V(2) * v_m))}, {L"side"_k, L"r"_v}})}).invoke(L"filter"_k, {formula([&](Arguments args34) mutable -> V {
            V v_r = args34[0];
            return ([&](V t)->V{return bool(t) ? V(v_r[L"h"_k] > V(30)) : t;})(V(v_r[L"w"_k] > V(30)));
        })});
        v_out.invoke(L"sort"_k, {formula([&](Arguments args35) mutable -> V {
            V v_a = args35[0];
            V v_b = args35[1];
            return (minimum({v_b[L"w"_k], (v_b[L"h"_k] * V(1.5))}) - minimum({v_a[L"w"_k], (v_a[L"h"_k] * V(1.5))}));
        })});
        return v_out;
    });
    bindFormula(v_stroke, [=](Arguments args36) mutable -> V {
        V v_env = args36[0];
        V v_pts = args36[1];
        V v_c = args36[2];
        V v_lw = args36[3];
        V v_a = fallback(args36[4], V(1));
        V v_g = fallback(args36[5], V(false));
        V v_o = args36[6];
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
    bindFormula(v_strokes, [=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_list = args37[1];
        V v_c = args37[2];
        V v_lw = args37[3];
        V v_a = fallback(args37[4], V(1));
        V v_g = fallback(args37[5], V(false));
        V v_o = args37[6];
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_k);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        (v_ctx.at(L"lineCap"_k) = ([&](V t)->V{return bool(t) ? t : L"butt"_v;})(([&](V t)->V{return bool(t) ? v_o[L"cap"_k] : t;})(v_o)));
        (v_ctx.at(L"lineJoin"_k) = ([&](V t)->V{return bool(t) ? t : L"miter"_v;})(([&](V t)->V{return bool(t) ? v_o[L"join"_k] : t;})(v_o)));
        v_ctx.invoke(L"beginPath"_k);
        V sourceentry38 = v_list;
        for(V entry38 : sourceentry38.each()){
            verifyBudget();
            V v_pts = entry38;
            if(([&](V t)->V{return bool(t) ? t : V(v_pts[L"length"_k] < V(2));})(V(!v_pts))){
                continue;
            }
            v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
            for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"lineTo"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)]});
            }
            if(([&](V t)->V{return bool(t) ? v_o[L"close"_k] : t;})(v_o)){
                v_ctx.invoke(L"closePath"_k);
            }
        }
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        (v_ctx.at(L"lineJoin"_k) = L"miter"_v);
        return {};
    });
    bindFormula(v_segs, [=](Arguments args39) mutable -> V {
        V v_env = args39[0];
        V v_list = args39[1];
        V v_c = args39[2];
        V v_lw = args39[3];
        V v_a = fallback(args39[4], V(1));
        V v_g = fallback(args39[5], V(false));
        V v_cap = args39[6];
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
        V sourceentry40 = v_list;
        for(V entry40 : sourceentry40.each()){
            verifyBudget();
            V v_s = entry40;
            v_ctx.invoke(L"moveTo"_k, {v_s[V(0)], v_s[V(1)]});
            v_ctx.invoke(L"lineTo"_k, {v_s[V(2)], v_s[V(3)]});
        }
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        return {};
    });
    bindFormula(v_arcs, [=](Arguments args41) mutable -> V {
        V v_env = args41[0];
        V v_list = args41[1];
        V v_c = args41[2];
        V v_lw = args41[3];
        V v_a = fallback(args41[4], V(1));
        V v_g = fallback(args41[5], V(false));
        V v_cap = args41[6];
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
        V sourceentry42 = v_list;
        for(V entry42 : sourceentry42.each()){
            verifyBudget();
            V v_s = entry42;
            if(V(v_s[V(2)] <= V(0))){
                continue;
            }
            v_ctx.invoke(L"moveTo"_k, {(v_s[V(0)] + (V(std::cos((v_s[V(3)]).number())) * v_s[V(2)])), (v_s[V(1)] + (V(std::sin((v_s[V(3)]).number())) * v_s[V(2)]))});
            v_ctx.invoke(L"arc"_k, {v_s[V(0)], v_s[V(1)], v_s[V(2)], v_s[V(3)], v_s[V(4)]});
        }
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        return {};
    });
    bindFormula(v_dots, [=](Arguments args43) mutable -> V {
        V v_env = args43[0];
        V v_list = args43[1];
        V v_c = args43[2];
        V v_a = fallback(args43[3], V(1));
        V v_g = fallback(args43[4], V(false));
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_k);
        v_ctx.invoke(L"beginPath"_k);
        V sourceentry44 = v_list;
        for(V entry44 : sourceentry44.each()){
            verifyBudget();
            V v_d = entry44;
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
    bindFormula(v_rings, [=](Arguments args45) mutable -> V {
        V v_env = args45[0];
        V v_list = args45[1];
        V v_c = args45[2];
        V v_lw = args45[3];
        V v_a = fallback(args45[4], V(1));
        V v_g = fallback(args45[5], V(false));
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_k);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        v_ctx.invoke(L"beginPath"_k);
        V sourceentry46 = v_list;
        for(V entry46 : sourceentry46.each()){
            verifyBudget();
            V v_d = entry46;
            if(V(v_d[V(2)] <= V(0.05))){
                continue;
            }
            v_ctx.invoke(L"moveTo"_k, {(v_d[V(0)] + v_d[V(2)]), v_d[V(1)]});
            v_ctx.invoke(L"arc"_k, {v_d[V(0)], v_d[V(1)], v_d[V(2)], V(0), v_TAU});
        }
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_rects, [=](Arguments args47) mutable -> V {
        V v_env = args47[0];
        V v_list = args47[1];
        V v_c = args47[2];
        V v_a = fallback(args47[3], V(1));
        V v_g = fallback(args47[4], V(false));
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_k);
        v_ctx.invoke(L"beginPath"_k);
        V sourceentry48 = v_list;
        for(V entry48 : sourceentry48.each()){
            verifyBudget();
            V v_r = entry48;
            if(([&](V t)->V{return bool(t) ? V(v_r[V(3)] > V(0)) : t;})(V(v_r[V(2)] > V(0)))){
                v_ctx.invoke(L"rect"_k, {v_r[V(0)], v_r[V(1)], v_r[V(2)], v_r[V(3)]});
            }
        }
        v_ctx.invoke(L"fill"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_polys, [=](Arguments args49) mutable -> V {
        V v_env = args49[0];
        V v_list = args49[1];
        V v_c = args49[2];
        V v_a = fallback(args49[3], V(1));
        V v_g = fallback(args49[4], V(false));
        V v_k = v_colOf({v_env, v_c, v_g});
        if(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(!v_k)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_k);
        v_ctx.invoke(L"beginPath"_k);
        V sourceentry50 = v_list;
        for(V entry50 : sourceentry50.each()){
            verifyBudget();
            V v_pts = entry50;
            if(([&](V t)->V{return bool(t) ? t : V(v_pts[L"length"_k] < V(3));})(V(!v_pts))){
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
    bindFormula(v_rrPath, [=](Arguments args51) mutable -> V {
        V v_ctx = args51[0];
        V v_x = args51[1];
        V v_y = args51[2];
        V v_w = args51[3];
        V v_h = args51[4];
        V v_r = args51[5];
        (v_r = maximum({V(0), minimum({v_r, (v_w / V(2)), (v_h / V(2))})}));
        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), v_y, (v_x + v_w), (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), (v_y + v_h), v_x, (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, (v_y + v_h), v_x, v_y, v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, v_y, (v_x + v_w), v_y, v_r});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    bindFormula(v_rrStroke, [=](Arguments args52) mutable -> V {
        V v_env = args52[0];
        V v_x = args52[1];
        V v_y = args52[2];
        V v_w = args52[3];
        V v_h = args52[4];
        V v_r = args52[5];
        V v_c = args52[6];
        V v_lw = args52[7];
        V v_a = args52[8];
        if(([&](V t)->V{return bool(t) ? t : V(v_h <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_w <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(v_env[L"pass"_k] != L"main"_v))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        v_ctx.invoke(L"beginPath"_k);
        v_rrPath({v_ctx, v_x, v_y, v_w, v_h, v_r});
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_rrFill, [=](Arguments args53) mutable -> V {
        V v_env = args53[0];
        V v_x = args53[1];
        V v_y = args53[2];
        V v_w = args53[3];
        V v_h = args53[4];
        V v_r = args53[5];
        V v_c = args53[6];
        V v_a = args53[7];
        if(([&](V t)->V{return bool(t) ? t : V(v_h <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_w <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(v_env[L"pass"_k] != L"main"_v))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_c);
        v_ctx.invoke(L"beginPath"_k);
        v_rrPath({v_ctx, v_x, v_y, v_w, v_h, v_r});
        v_ctx.invoke(L"fill"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_dash, [=](Arguments args54) mutable -> V {
        V v_env = args54[0];
        V v_x0 = args54[1];
        V v_y0 = args54[2];
        V v_x1 = args54[3];
        V v_y1 = args54[4];
        V v_on = args54[5];
        V v_off = args54[6];
        V v_c = args54[7];
        V v_lw = args54[8];
        V v_a = fallback(args54[9], V(1));
        V v_phase = fallback(args54[10], V(0));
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
    bindFormula(v_part, [=](Arguments args55) mutable -> V {
        V v_pts = args55[0];
        V v_e0 = args55[1];
        V v_e1 = args55[2];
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
        V v_at = formula([=](Arguments args56) mutable -> V {
            V v_s = args56[0];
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
    bindFormula(v_along, [=](Arguments args57) mutable -> V {
        V v_pts = args57[0];
        V v_t = args57[1];
        V v_p = v_part({v_pts, V(0), root[L"clamp"_k]({v_t, V(0.0005), V(1)})});
        V v_a = v_p[(v_p[L"length"_k] - V(1))];
        V v_b = (V(v_p[L"length"_k] > V(1)) ? v_p[(v_p[L"length"_k] - V(2))] : v_pts[V(0)]);
        return record({{L"x"_k, v_a[V(0)]}, {L"y"_k, v_a[V(1)]}, {L"ang"_k, V(std::atan2(((v_a[V(1)] - v_b[V(1)])).number(), ((v_a[V(0)] - v_b[V(0)])).number()))}});
    });
    V v_arcP = formula([=](Arguments args58) mutable -> V {
        V v_cx = args58[0];
        V v_cy = args58[1];
        V v_r = args58[2];
        V v_a0 = args58[3];
        V v_a1 = args58[4];
        V v_n = fallback(args58[5], V(48));
        V v_o = list({});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_a = ((v_a0 + (((v_a1 - v_a0) * v_i) / v_n)) * v_DEG);
            v_o.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))})});
        }
        return v_o;
    });
    V v_ellP = formula([=](Arguments args59) mutable -> V {
        V v_cx = args59[0];
        V v_cy = args59[1];
        V v_rx = args59[2];
        V v_ry = args59[3];
        V v_rot = args59[4];
        V v_a0 = args59[5];
        V v_a1 = args59[6];
        V v_n = fallback(args59[7], V(48));
        V v_o = list({});
        V v_c = V(std::cos((v_rot).number()));
        V v_s = V(std::sin((v_rot).number()));
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_a = ((v_a0 + (((v_a1 - v_a0) * v_i) / v_n)) * v_DEG);
            V v_x = (V(std::cos((v_a).number())) * v_rx);
            V v_y = (V(std::sin((v_a).number())) * v_ry);
            v_o.invoke(L"push"_k, {list({((v_cx + (v_x * v_c)) - (v_y * v_s)), ((v_cy + (v_x * v_s)) + (v_y * v_c))})});
        }
        return v_o;
    });
    V v_xf = formula([=](Arguments args60) mutable -> V {
        V v_pts = args60[0];
        V v_cx = args60[1];
        V v_cy = args60[2];
        V v_ang = fallback(args60[3], V(0));
        V v_s = fallback(args60[4], V(1));
        V v_c = V(std::cos((v_ang).number()));
        V v_sn = V(std::sin((v_ang).number()));
        return v_pts.invoke(L"map"_k, {formula([&](Arguments args61) mutable -> V {
            V item62 = args61[0];
            V v_x = item62[0u];
            V v_y = item62[1u];
            return list({(v_cx + (((v_x * v_c) - (v_y * v_sn)) * v_s)), (v_cy + (((v_x * v_sn) + (v_y * v_c)) * v_s))});
        })});
    });
    V v_bez = formula([=](Arguments args63) mutable -> V {
        V v_p0 = args63[0];
        V v_p1 = args63[1];
        V v_p2 = args63[2];
        V v_p3 = args63[3];
        V v_n = fallback(args63[4], V(20));
        V v_o = list({});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_t = (v_i / v_n);
            V v_mt = (V(1) - v_t);
            v_o.invoke(L"push"_k, {list({((((((v_mt * v_mt) * v_mt) * v_p0[V(0)]) + ((((V(3) * v_mt) * v_mt) * v_t) * v_p1[V(0)])) + ((((V(3) * v_mt) * v_t) * v_t) * v_p2[V(0)])) + (((v_t * v_t) * v_t) * v_p3[V(0)])), ((((((v_mt * v_mt) * v_mt) * v_p0[V(1)]) + ((((V(3) * v_mt) * v_mt) * v_t) * v_p1[V(1)])) + ((((V(3) * v_mt) * v_t) * v_t) * v_p2[V(1)])) + (((v_t * v_t) * v_t) * v_p3[V(1)]))})});
        }
        return v_o;
    });
    V v_label = formula([=](Arguments args64) mutable -> V {
        V v_env = args64[0];
        V v_text = args64[1];
        V v_x = args64[2];
        V v_y = args64[3];
        V v_o = args64[4];
        return v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, string(v_text)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_FS({v_env})}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_env[L"sc"_k][L"sub"_k]}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.08)}, {L"ghost"_k, V(false)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_o)})});
    });
    V v_textW = formula([=](Arguments args65) mutable -> V {
        V v_text = args65[0];
        V v_font = args65[1];
        V v_size = args65[2];
        V v_track = fallback(args65[3], V(0.08));
        return root[L"measure"_k]({record({{L"text"_k, string(v_text)}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"track"_k, v_track}})})[L"w"_k];
    });
    V v_pad2 = formula([=](Arguments args66) mutable -> V {
        V v_n = args66[0];
        V v_k = fallback(args66[1], V(2));
        return string(maximum({V(0), V(std::floor((v_n).number()))})).invoke(L"padStart"_k, {v_k, L"0"_v});
    });
    bindFormula(v_lyricChar, [=](Arguments args67) mutable -> V {
        V v_env = args67[0];
        V v_salt = args67[1];
        V v_arr = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"lineText"_k];})(v_env[L"cut"_k][L"text"_k])))}).invoke(L"filter"_k, {formula([&](Arguments args68) mutable -> V {
            V v_c = args68[0];
            return ([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(v_c.invoke(L"trim"_k));
        })});
        if(V(!v_arr[L"length"_k])){
            return L""_v;
        }
        V v_kan = v_arr.invoke(L"filter"_k, {formula([&](Arguments args69) mutable -> V {
            V v_c = args69[0];
            return root[L"isKanji"_k]({v_c});
        })});
        V v_pool = (v_kan[L"length"_k] ? v_kan : v_arr.invoke(L"filter"_k, {formula([&](Arguments args70) mutable -> V {
            V v_c = args70[0];
            return ([&](V t)->V{return bool(t) ? t : root[L"isLatin"_k]({v_c});})(([&](V t)->V{return bool(t) ? t : root[L"isHira"_k]({v_c});})(root[L"isKata"_k]({v_c})));
        })}));
        V v_p = (v_pool[L"length"_k] ? v_pool : v_arr);
        return v_p[(root[L"h"_k]({v_env[L"cut"_k][L"seed"_k], (v_salt | V(0)), V(5)}) % v_p[L"length"_k])];
    });
    V v_clearOf = formula([=](Arguments args71) mutable -> V {
        V v_bb = args71[0];
        V v_x = args71[1];
        V v_y = args71[2];
        V v_pad = args71[3];
        V v_soft = args71[4];
        V v_dx = maximum({((v_bb[L"x0"_k] - v_pad) - v_x), V(0), ((v_x - v_bb[L"x1"_k]) - v_pad)});
        V v_dy = maximum({((v_bb[L"y0"_k] - v_pad) - v_y), V(0), ((v_y - v_bb[L"y1"_k]) - v_pad)});
        return root[L"clamp"_k]({(V(std::hypot((v_dx).number(), (v_dy).number())) / v_soft)});
    });
    V v_wrap = formula([=](Arguments args72) mutable -> V {
        V v_v = args72[0];
        V v_lo = args72[1];
        V v_span = args72[2];
        return (v_lo + ((((v_v - v_lo) % v_span) + v_span) % v_span));
    });
    bindFormula(v_glyphLines, [=](Arguments args73) mutable -> V {
        V v_bb = args73[0];
        V v_vert = v_isVert({v_bb});
        V v_lines = list({});
        if(([&](V t)->V{return bool(t) ? V((v_bb[L"cx"_k]).present()) : t;})(([&](V t)->V{return bool(t) ? v_bb[L"boxes"_k][L"length"_k] : t;})(v_bb[L"boxes"_k]))){
            V sourceentry74 = v_bb[L"boxes"_k];
            for(V entry74 : sourceentry74.each()){
                verifyBudget();
                V v_b = entry74;
                V v_g = record({{L"x0"_k, ((v_bb[L"cx"_k] + v_b[L"x"_k]) - (v_b[L"w"_k] / V(2)))}, {L"x1"_k, ((v_bb[L"cx"_k] + v_b[L"x"_k]) + (v_b[L"w"_k] / V(2)))}, {L"y0"_k, ((v_bb[L"cy"_k] + v_b[L"y"_k]) - (v_b[L"h"_k] / V(2)))}, {L"y1"_k, ((v_bb[L"cy"_k] + v_b[L"y"_k]) + (v_b[L"h"_k] / V(2)))}});
                V v_key = (v_vert ? ((v_g[L"x0"_k] + v_g[L"x1"_k]) / V(2)) : ((v_g[L"y0"_k] + v_g[L"y1"_k]) / V(2)));
                V v_sz = (v_vert ? (v_g[L"x1"_k] - v_g[L"x0"_k]) : (v_g[L"y1"_k] - v_g[L"y0"_k]));
                V v_L = v_lines.invoke(L"find"_k, {formula([&](Arguments args75) mutable -> V {
                    V v_l = args75[0];
                    return V(V(std::abs(((v_l[L"k"_k] - v_key)).number())) < (v_sz * V(0.4)));
                })});
                if(V(!v_L)){
                    (v_L = record({{L"k"_k, v_key}, {L"g"_k, list({})}}));
                    v_lines.invoke(L"push"_k, {v_L});
                }
                v_L[L"g"_k].invoke(L"push"_k, {v_g});
            }
            v_lines.invoke(L"sort"_k, {formula([&](Arguments args76) mutable -> V {
                V v_a = args76[0];
                V v_b = args76[1];
                return (v_vert ? (v_b[L"k"_k] - v_a[L"k"_k]) : (v_a[L"k"_k] - v_b[L"k"_k]));
            })});
            V sourceentry77 = v_lines;
            for(V entry77 : sourceentry77.each()){
                verifyBudget();
                V v_L = entry77;
                v_L[L"g"_k].invoke(L"sort"_k, {formula([&](Arguments args78) mutable -> V {
                    V v_a = args78[0];
                    V v_b = args78[1];
                    return (v_vert ? (v_a[L"y0"_k] - v_b[L"y0"_k]) : (v_a[L"x0"_k] - v_b[L"x0"_k]));
                })});
            }
        }
        return record({{L"vert"_k, v_vert}, {L"lines"_k, v_lines}});
    });
    V v_DEF = record();
    V v_settleT = formula([=](Arguments args79) mutable -> V {
        V v_env = args79[0];
        return root[L"clamp"_k]({(([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"inDur"_k] : t;})(v_env[L"cut"_k])) * V(0.6)), V(0), V(0.35)});
    });
    bindFormula(v_withSettle, [=](Arguments args80) mutable -> V {
        V v_draw = args80[0];
        return formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V v_bb = args81[1];
            V v_P = args81[2];
            V v_s = v_settleT({v_env});
            if(V(v_s <= V(0.001))){
                return v_draw.invoke(L"call"_k, {V{}, v_env, v_bb, v_P});
            }
            if(V(v_env[L"lt"_k] < v_s)){
                return V{};
            }
            V v_ev = assign({record(),v_env});
            (v_ev.at(L"lt"_k) = (v_env[L"lt"_k] - v_s));
            (v_ev.at(L"ltb"_k) = (v_env[L"ltb"_k] - v_s));
            return v_draw.invoke(L"call"_k, {V{}, v_ev, v_bb, v_P});
        });
    });
    V v_KAMON = list({L"丸に三つ巴"_v, L"丸に七宝"_v, L"丸に梅鉢"_v, L"丸に輪違い"_v, L"丸に三つ輪"_v});
    bindFormula(v_kamonPaths, [=](Arguments args82) mutable -> V {
        V v_kind = args82[0];
        V v_out = list({});
        if(V(v_kind == V(0))){
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                V v_th0 = (((-V(90)) + (v_k * V(120))) * v_DEG);
                V v_sw = (V(150) * v_DEG);
                V v_h0 = V(0.27);
                V v_M = V(30);
                V v_outer = list({});
                V v_inner = list({});
                for(V v_i = V(0); V(v_i <= v_M); (v_i++)){
                    verifyBudget();
                    V v_t = (v_i / v_M);
                    V v_th = (v_th0 + (v_t * v_sw));
                    V v_rc = (V(0.38) + (V(0.46) * v_t));
                    V v_w = (v_h0 * V(std::pow(((V(1) - v_t)).number(), (V(0.85)).number())));
                    v_outer.invoke(L"push"_k, {list({(V(std::cos((v_th).number())) * (v_rc + v_w)), (V(std::sin((v_th).number())) * (v_rc + v_w))})});
                    v_inner.invoke(L"push"_k, {list({(V(std::cos((v_th).number())) * (v_rc - v_w)), (V(std::sin((v_th).number())) * (v_rc - v_w))})});
                }
                V v_hc = list({(V(std::cos((v_th0).number())) * V(0.38)), (V(std::sin((v_th0).number())) * V(0.38))});
                V v_rh = list({V(std::cos((v_th0).number())), V(std::sin((v_th0).number()))});
                V v_th = list({(-V(std::sin((v_th0).number()))), V(std::cos((v_th0).number()))});
                V v_cap = list({});
                for(V v_i = V(1); V(v_i < V(16)); (v_i++)){
                    verifyBudget();
                    V v_f = ((v_i / V(16)) * V(3.141592653589793));
                    v_cap.invoke(L"push"_k, {list({(v_hc[V(0)] + (v_h0 * (((-v_rh[V(0)]) * V(std::cos((v_f).number()))) - (v_th[V(0)] * V(std::sin((v_f).number())))))), (v_hc[V(1)] + (v_h0 * (((-v_rh[V(1)]) * V(std::cos((v_f).number()))) - (v_th[V(1)] * V(std::sin((v_f).number()))))))})});
                }
                v_out.invoke(L"push"_k, {v_outer.invoke(L"concat"_k, {v_inner.invoke(L"reverse"_k), v_cap, list({v_outer[V(0)]})})});
            }
        }else{
            if(V(v_kind == V(1))){
                for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                    verifyBudget();
                    V v_a = (v_k * V(90));
                    v_out.invoke(L"push"_k, {v_arcP({(V(std::cos(((v_a * v_DEG)).number())) * V(0.5)), (V(std::sin(((v_a * v_DEG)).number())) * V(0.5)), V(0.5), (v_a + V(180)), (v_a + V(540)), V(40)})});
                }
                v_out.invoke(L"push"_k, {v_arcP({V(0), V(0), V(0.13), (-V(90)), V(270), V(20)})});
            }else{
                if(V(v_kind == V(2))){
                    for(V v_k = V(0); V(v_k < V(5)); (v_k++)){
                        verifyBudget();
                        V v_a = ((-V(90)) + (v_k * V(72)));
                        v_out.invoke(L"push"_k, {v_arcP({(V(std::cos(((v_a * v_DEG)).number())) * V(0.6)), (V(std::sin(((v_a * v_DEG)).number())) * V(0.6)), V(0.3), (v_a + V(180)), (v_a + V(540)), V(32)})});
                    }
                    v_out.invoke(L"push"_k, {v_arcP({V(0), V(0), V(0.17), (-V(90)), V(270), V(20)})});
                }else{
                    if(V(v_kind == V(3))){
                        v_out.invoke(L"push"_k, {v_arcP({(-V(0.3)), V(0), V(0.55), V(0), V(360), V(48)}), v_arcP({V(0.3), V(0), V(0.55), V(180), V(540), V(48)})});
                    }else{
                        for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                            verifyBudget();
                            V v_a = ((-V(90)) + (v_k * V(120)));
                            v_out.invoke(L"push"_k, {v_arcP({(V(std::cos(((v_a * v_DEG)).number())) * V(0.4)), (V(std::sin(((v_a * v_DEG)).number())) * V(0.4)), V(0.46), (v_a + V(180)), (v_a + V(540)), V(40)})});
                        }
                    }
                }
            }
        }
        return v_out;
    });
    (v_DEF.at(L"kamon"_k) = record({
        {L"name"_k, L"家紋"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args83) mutable -> V {
            V v_env = args83[0];
            V v_bb0 = args83[1];
            V v_P = args83[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item84 = v_env;
            V v_sc = item84[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.075)), (V(48) * v_u), (V(96) * v_u)});
            V v_fs = (v_FS({v_env}) * V(0.85));
            V v_sp = v_spot({v_env, v_bb, (v_R * V(2.3)), ((v_R * V(2.3)) + (v_fs * V(2.2))), v_P, (V(24) * v_u)});
            V v_cx = v_sp[L"cx"_k];
            V v_cy = (v_sp[L"y"_k] + (v_R * V(1.15)));
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_kind = ((v_P[L"v"_k] | V(0)) % V(5));
            V v_lw = maximum({V(1), (V(1.5) * v_u)});
            V v_e0 = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})});
            v_stroke({v_env, v_arcP({v_cx, v_cy, v_R, (-V(90)), ((-V(90)) + (V(360) * v_e0)), V(90)}), v_sc[L"fg"_k], v_lw, v_a});
            v_stroke({v_env, v_arcP({v_cx, v_cy, (v_R * V(0.9)), V(90), (V(90) + (V(360) * v_e0)), V(90)}), v_sc[L"fg"_k], maximum({V(1), (V(0.8) * v_u)}), (v_a * V(0.55))});
            V v_spin = (([&](V t)->V{return bool(t) ? t : V(v_kind == V(4));})(V(v_kind == V(0))) ? ((v_env[L"ltb"_k] * V(8)) * (v_P[L"right"_k] ? V(1) : (-V(1)))) : V(0));
            V v_ang = (((((V(1) - v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.9))})})) * (-V(70))) + v_spin) + (V(v_kind == V(0)) ? (v_P[L"r"_k] * V(120)) : V(0))) * v_DEG);
            V v_paths = v_kamonPaths({v_kind});
            V v_col = (v_P[L"accent"_k] ? v_ACC({v_env}) : v_sc[L"fg"_k]);
            V v_s = (v_R * V(0.8));
            v_paths.invoke(L"forEach"_k, {formula([&](Arguments args85) mutable -> V {
                V v_p = args85[0];
                V v_i = args85[1];
                V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.12)) - (v_i * V(0.07))) / V(0.55))})});
                if(V(v_e <= V(0))){
                    return V{};
                }
                v_stroke({v_env, v_part({v_xf({v_p, v_cx, v_cy, v_ang, v_s}), V(0), v_e}), v_col, (v_lw * V(1.1)), v_a, V(false), record({{L"join"_k, L"round"_v}})});
                return {};
            })});
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (V(2.2) * v_u), v_ACC({v_env}), V(nullptr), V(0), (v_a * v_inE({v_env, V(0.3), V(0.5)})), V(false)});
            V v_le = v_inE({v_env, V(0.4), V(0.45), v_E[L"outCubic"_k]});
            v_label({v_env, v_KAMON[v_kind], v_cx, ((v_cy + v_R) + (v_fs * V(1.35))), record({{L"font"_k, v_serifF({v_env})}, {L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"track"_k, V(0.32)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * v_le)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"seigaiha"_k) = record({
        {L"name"_k, L"青海波"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"grid"_v},
        {L"draw"_k, formula([=](Arguments args86) mutable -> V {
            V v_env = args86[0];
            V v_bb = args86[1];
            V v_P = args86[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V item87 = v_env;
            V v_W = item87[L"W"_k];
            V v_H = item87[L"H"_k];
            V v_sc = item87[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_r = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.05)), (V(34) * v_u), (V(60) * v_u)});
            V v_sx = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_sy = (v_P[L"low"_k] ? V(1) : (-V(1)));
            V v_ox = (V(v_sx > V(0)) ? v_W : V(0));
            V v_oy = (V(v_sy > V(0)) ? v_H : V(0));
            V v_pw = (v_W * root[L"rr"_k]({V(0.42), V(0.62), v_P[L"seed"_k], V(1)}));
            V v_ph = (v_H * root[L"rr"_k]({V(0.45), V(0.65), v_P[L"seed"_k], V(2)}));
            V v_grow = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(1))})}) * V(1.3));
            V v_drift = ((((v_env[L"ltb"_k] * V(7)) * v_u) % (V(2) * v_r)) * (-v_sx));
            V v_NR = V(4);
            V v_gam = list({});
            for(V v_k = V(0); V(v_k < v_NR); (v_k++)){
                verifyBudget();
                V v_rho = (v_r * (V(1) - (v_k / v_NR)));
                V v_ca = ((((v_rho * v_rho) + ((V(1.25) * v_r) * v_r)) - (v_r * v_r)) / (((V(2) * v_rho) * V(1.118)) * v_r));
                v_gam.invoke(L"push"_k, {maximum({V(0), (V(std::acos((root[L"clamp"_k]({v_ca, (-V(1)), V(1)})).number())) - (V(26.565) * v_DEG))})});
            }
            V v_buckets = list({list({}), list({}), list({}), list({})});
            V v_rows = (V(std::ceil(((v_ph / (v_r / V(2)))).number())) + V(2));
            V v_cols = (V(std::ceil(((v_pw / (V(2) * v_r))).number())) + V(2));
            V v_y0 = (V(v_sy > V(0)) ? (v_H - v_ph) : (-v_r));
            V v_x0 = (V(v_sx > V(0)) ? ((v_W - v_pw) - (V(2) * v_r)) : ((-V(2)) * v_r));
            for(V v_j = V(0); ([&](V t)->V{return bool(t) ? V(v_j < V(80)) : t;})(V(v_j < v_rows)); (v_j++)){
                verifyBudget();
                V v_y = (v_y0 + ((v_j * v_r) / V(2)));
                for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(60)) : t;})(V(v_i < v_cols)); (v_i++)){
                    verifyBudget();
                    V v_x = (((v_x0 + ((v_i * V(2)) * v_r)) + ((v_j % V(2)) * v_r)) + v_drift);
                    V v_d = V(std::hypot((((v_x - v_ox) / v_pw)).number(), (((v_y - v_oy) / v_ph)).number()));
                    V v_f = (V(std::pow((root[L"clamp"_k]({(V(1) - v_d)})).number(), (V(0.6)).number())) * root[L"clamp"_k]({((v_grow - v_d) * V(3))}));
                    if(V(v_f <= V(0.04))){
                        continue;
                    }
                    V v_b = minimum({V(3), V(std::floor(((v_f * V(4))).number()))});
                    for(V v_k = V(0); V(v_k < v_NR); (v_k++)){
                        verifyBudget();
                        v_buckets[v_b].invoke(L"push"_k, {list({v_x, v_y, (v_r * (V(1) - (v_k / v_NR))), (V(3.141592653589793) + v_gam[v_k]), (v_TAU - v_gam[v_k])})});
                    }
                }
            }
            V v_col = (v_P[L"accent"_k] ? v_ACC({v_env}) : v_sc[L"sub"_k]);
            V v_base = (((v_P[L"accent"_k] ? V(0.5) : V(0.46)) * (v_dark({v_env}) ? V(1) : V(0.8))) * v_o);
            V v_lw = maximum({V(1), (V(1.3) * v_u)});
            v_buckets.invoke(L"forEach"_k, {formula([&](Arguments args88) mutable -> V {
                V v_l = args88[0];
                V v_b = args88[1];
                return v_arcs({v_env, v_l, v_col, v_lw, ((v_base * (v_b + V(1))) / V(4))});
            })});
            return {};
        })}
    }));
    (v_DEF.at(L"asanoha"_k) = record({
        {L"name"_k, L"麻の葉"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"grid"_v},
        {L"draw"_k, formula([=](Arguments args89) mutable -> V {
            V v_env = args89[0];
            V v_bb = args89[1];
            V v_P = args89[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V item90 = v_env;
            V v_W = item90[L"W"_k];
            V v_H = item90[L"H"_k];
            V v_sc = item90[L"sc"_k];
            V v_ctx = item90[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_M = minimum({v_W, v_H});
            V v_R0 = (v_M * root[L"rr"_k]({V(0.27), V(0.36), v_P[L"seed"_k], V(1)}));
            V v_portrait = V(v_H > (v_W * V(1.1)));
            V v_cx = (v_portrait ? (v_W * (V(0.5) + (v_P[L"right"_k] ? V(0.14) : (-V(0.14))))) : ((v_W * (V(0.5) + (v_P[L"right"_k] ? V(0.22) : (-V(0.22))))) + ((root[L"rs"_k]({v_P[L"seed"_k], V(2)}) * v_W) * V(0.04))));
            V v_cy = (v_portrait ? (v_H * (v_P[L"low"_k] ? V(0.66) : V(0.34))) : (v_H * (V(0.5) + (v_P[L"low"_k] ? V(0.07) : (-V(0.07))))));
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.8))})});
            V v_R = ((v_R0 * v_e) * (V(1) + (V(0.06) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            if(V(v_R < V(2))){
                return V{};
            }
            V v_sq = V(!V(!v_P[L"corner"_k]));
            V v_s = (v_R0 / V(3.2));
            V v_h3 = ((v_s * V(std::sqrt((V(3)).number()))) / V(2));
            V v_rot = (((v_P[L"r"_k] * V(60)) + (v_env[L"ltb"_k] * V(2.5))) * v_DEG);
            V v_c = V(std::cos((v_rot).number()));
            V v_sn = V(std::sin((v_rot).number()));
            V v_T = formula([=](Arguments args91) mutable -> V {
                V v_x = args91[0];
                V v_y = args91[1];
                return list({((v_cx + (v_x * v_c)) - (v_y * v_sn)), ((v_cy + (v_x * v_sn)) + (v_y * v_c))});
            });
            V v_col = (v_P[L"accent"_k] ? v_ACC({v_env}) : v_sc[L"sub"_k]);
            V v_al = ((v_dark({v_env}) ? V(0.3) : V(0.34)) * v_o);
            V v_lw = maximum({V(1), (V(1.1) * v_u)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            if(v_sq){
                v_rrPath({v_ctx, (v_cx - v_R), (v_cy - v_R), (v_R * V(2)), (v_R * V(2)), (V(6) * v_u)});
            }else{
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, V(0), v_TAU});
            }
            v_ctx.invoke(L"clip"_k);
            V v_n = (V(std::ceil((((v_R0 * V(1.5)) / v_s)).number())) + V(1));
            V v_grid = list({});
            V v_star = list({});
            V v_bloom = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.15)) / V(0.8))})});
            for(V v_j = (-v_n); V(v_j <= v_n); (v_j++)){
                verifyBudget();
                for(V v_i = (-v_n); V(v_i <= v_n); (v_i++)){
                    verifyBudget();
                    V v_px = ((v_i * v_s) + ((v_j * v_s) / V(2)));
                    V v_py = (v_j * v_h3);
                    if(V(V(std::hypot((v_px).number(), (v_py).number())) > (v_R0 * V(1.45)))){
                        continue;
                    }
                    V v_A = v_T({v_px, v_py});
                    V v_B = v_T({(v_px + v_s), v_py});
                    V v_C = v_T({(v_px + (v_s / V(2))), (v_py + v_h3)});
                    V v_D = v_T({(v_px + (v_s * V(1.5))), (v_py + v_h3)});
                    v_grid.invoke(L"push"_k, {list({v_A[V(0)], v_A[V(1)], v_B[V(0)], v_B[V(1)]}), list({v_A[V(0)], v_A[V(1)], v_C[V(0)], v_C[V(1)]}), list({v_B[V(0)], v_B[V(1)], v_C[V(0)], v_C[V(1)]})});
                    V sourceentry92 = list({list({v_A, v_B, v_C}), list({v_B, v_D, v_C})});
                    for(V entry92 : sourceentry92.each()){
                        verifyBudget();
                        V v_tri = entry92;
                        V v_g = list({(((v_tri[V(0)][V(0)] + v_tri[V(1)][V(0)]) + v_tri[V(2)][V(0)]) / V(3)), (((v_tri[V(0)][V(1)] + v_tri[V(1)][V(1)]) + v_tri[V(2)][V(1)]) / V(3))});
                        V sourceentry93 = v_tri;
                        for(V entry93 : sourceentry93.each()){
                            verifyBudget();
                            V v_v = entry93;
                            v_star.invoke(L"push"_k, {list({v_g[V(0)], v_g[V(1)], root[L"lerp"_k]({v_g[V(0)], v_v[V(0)], v_bloom}), root[L"lerp"_k]({v_g[V(1)], v_v[V(1)], v_bloom})})});
                        }
                    }
                }
            }
            v_segs({v_env, v_grid, v_col, v_lw, (v_al * V(0.8))});
            if(V(v_bloom > V(0))){
                v_segs({v_env, v_star, v_col, v_lw, v_al});
            }
            v_ctx.invoke(L"restore"_k);
            V v_e2 = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.9))})});
            if(v_sq){
                v_stroke({v_env, v_part({list({list({(v_cx - v_R), (v_cy - v_R)}), list({(v_cx + v_R), (v_cy - v_R)}), list({(v_cx + v_R), (v_cy + v_R)}), list({(v_cx - v_R), (v_cy + v_R)}), list({(v_cx - v_R), (v_cy - v_R)})}), V(0), v_e2}), v_col, (v_lw * V(1.3)), (v_al * V(1.6))});
            }else{
                v_stroke({v_env, v_arcP({v_cx, v_cy, v_R, (-V(90)), ((-V(90)) + (V(360) * v_e2)), V(96)}), v_col, (v_lw * V(1.3)), (v_al * V(1.6))});
            }
            V v_R2 = (v_R + (V(7) * v_u));
            if(V(!v_sq)){
                v_stroke({v_env, v_arcP({v_cx, v_cy, v_R2, V(90), (V(90) + (V(300) * v_e2)), V(90)}), v_col, maximum({V(1), (V(0.8) * v_u)}), (v_al * V(0.9))});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"hanabi"_k) = record({
        {L"name"_k, L"花火"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"sparks"_v},
        {L"draw"_k, formula([=](Arguments args94) mutable -> V {
            V v_env = args94[0];
            V v_bb0 = args94[1];
            V v_P = args94[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item95 = v_env;
            V v_sc = item95[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fr = v_freeRects({v_env, v_bb, (V(26) * v_u)});
            if(V(!v_fr[L"length"_k])){
                return V{};
            }
            V v_nB = (V(2) + ((v_P[L"n"_k] | V(0)) % V(2)));
            V v_T = V(2.2);
            V v_style = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_cols = list({v_ACC({v_env}), v_ACC2({v_env}), v_sc[L"fg"_k]});
            V v_pad = (V(8) * v_u);
            V v_soft = (V(30) * v_u);
            for(V v_k = V(0); V(v_k < v_nB); (v_k++)){
                verifyBudget();
                V v_all = ((v_env[L"ltb"_k] - V(0.02)) - (v_k * V(0.6)));
                if(V(v_all < V(0))){
                    continue;
                }
                V v_cyc = V(std::floor(((v_all / v_T)).number()));
                V v_tau = (v_all - (v_cyc * v_T));
                V v_rr = formula([=](Arguments args96) mutable -> V {
                    V v_i = args96[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_k, v_cyc, v_i});
                });
                V v_reg = v_fr[((v_k + v_cyc) % minimum({V(2), v_fr[L"length"_k]}))];
                V v_R = (root[L"clamp"_k]({(minimum({(v_reg[L"w"_k] * V(0.5)), v_reg[L"h"_k]}) * V(0.5)), (V(44) * v_u), (V(190) * v_u)}) * (V(0.75) + (V(0.3) * v_rr({V(3)}))));
                V v_x = ((v_reg[L"x"_k] + (v_R * V(0.9))) + (maximum({V(0), (v_reg[L"w"_k] - (v_R * V(1.8)))}) * v_rr({V(1)})));
                V v_y = ((v_reg[L"y"_k] + (v_R * V(0.8))) + (maximum({V(0), (v_reg[L"h"_k] - (v_R * V(1.7)))}) * v_rr({V(2)})));
                V v_c1 = v_cols[((v_k + v_cyc) % V(3))];
                V v_c2 = v_cols[(((v_k + v_cyc) + V(1)) % V(3))];
                V v_rise = V(0.3);
                if(V(v_tau < v_rise)){
                    V v_q = v_E[L"outCubic"_k]({(v_tau / v_rise)});
                    V v_yy = (v_y + ((v_R * V(1.1)) * (V(1) - v_q)));
                    V v_al = v_clearOf({v_bb, v_x, v_yy, v_pad, v_soft});
                    v_segs({v_env, list({list({v_x, v_yy, v_x, (v_yy + ((V(34) * v_u) * (V(1) - (v_q * V(0.7)))))})}), v_c1, (V(1.4) * v_u), ((V(0.7) * v_o) * v_al), V(false), L"round"_v});
                    v_dots({v_env, list({list({v_x, v_yy, (V(2.2) * v_u)})}), v_c1, (v_o * v_al)});
                    continue;
                }
                V v_tb = (v_tau - v_rise);
                V v_life = (V(v_style == V(2)) ? V(1.75) : V(1.4));
                if(V(v_tb > v_life)){
                    continue;
                }
                V v_fade = (V(1) - root[L"clamp"_k]({((v_tb - (v_life * V(0.4))) / (v_life * V(0.6)))}));
                V v_g = (v_R * (V(v_style == V(2)) ? V(0.75) : V(0.28)));
                if(V(v_tb < V(0.16))){
                    v_dots({v_env, list({list({v_x, v_y, (((v_R * V(0.16)) * (V(1) - (v_tb / V(0.16)))) + (V(2) * v_u))})}), v_sc[L"fg"_k], ((V(0.6) * v_o) * v_clearOf({v_bb, v_x, v_y, v_pad, v_soft}))});
                }
                V sourceentry97 = list({list({(V(v_style == V(1)) ? V(32) : V(28)), V(1), v_c1, (V(1.4) * v_u)}), list({(V(v_style == V(2)) ? V(0) : V(16)), V(0.52), v_c2, (V(1.2) * v_u)})});
                for(V entry97 : sourceentry97.each()){
                    verifyBudget();
                    V item98 = entry97;
                    V v_M = item98[0u];
                    V v_rk = item98[1u];
                    V v_col = item98[2u];
                    V v_lw = item98[3u];
                    if(V(!v_M)){
                        continue;
                    }
                    V v_segL = list({});
                    V v_segT = list({});
                    V v_hd = list({});
                    for(V v_i = V(0); V(v_i < v_M); (v_i++)){
                        verifyBudget();
                        V v_th = ((((v_i + (root[L"r"_k]({v_P[L"seed"_k], v_k, v_cyc, v_i, (v_rk * V(10))}) * V(0.35))) / v_M) * v_TAU) + v_rk);
                        V v_sp = (v_rk * (V(0.86) + (V(0.18) * root[L"r"_k]({v_P[L"seed"_k], v_k, v_cyc, v_i, V(3)}))));
                        V v_pos = (V(v_style == V(2)) ? formula([=](Arguments args99) mutable -> V {
                            V v_t = args99[0];
                            V v_rad = ((v_R * v_sp) * (V(1) - V(std::exp((((-v_t) * V(2.6))).number()))));
                            return list({(v_x + (V(std::cos((v_th).number())) * v_rad)), ((v_y + (V(std::sin((v_th).number())) * v_rad)) + (((v_g * V(0.55)) * v_t) * v_t))});
                        }) : formula([=](Arguments args100) mutable -> V {
                            V v_t = args100[0];
                            V v_rad = ((v_R * v_sp) * v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_t / V(0.85))})}));
                            return list({(v_x + (V(std::cos((v_th).number())) * v_rad)), ((v_y + (V(std::sin((v_th).number())) * v_rad)) + ((v_g * v_t) * v_t))});
                        }));
                        V v_p = v_pos({v_tb});
                        V v_al = v_clearOf({v_bb, v_p[V(0)], v_p[V(1)], v_pad, v_soft});
                        if(V(v_al <= V(0.3))){
                            continue;
                        }
                        V v_tw = (([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_P[L"seed"_k], v_k, v_i, v_env[L"step"_k]}) < V(0.4)) : t;})(V(v_tb > (v_life * V(0.5)))) ? V(0.2) : V(1));
                        if(V(v_style == V(1))){
                            v_hd.invoke(L"push"_k, {list({v_p[V(0)], v_p[V(1)], (((V(2.6) * v_u) * (V(0.5) + (V(0.5) * v_fade))) * v_tw)})});
                            V v_q = v_pos({maximum({V(0), (v_tb - V(0.05))})});
                            v_segL.invoke(L"push"_k, {list({v_q[V(0)], v_q[V(1)], v_p[V(0)], v_p[V(1)]})});
                        }else{
                            if(V(v_style == V(2))){
                                V v_q = list({});
                                for(V v_j = V(0); V(v_j <= V(7)); (v_j++)){
                                    verifyBudget();
                                    v_q.invoke(L"push"_k, {v_pos({maximum({V(0), ((v_tb - V(0.9)) + ((v_j * V(0.9)) / V(7)))})})});
                                }
                                for(V v_j = V(3); V(v_j <= V(7)); (v_j++)){
                                    verifyBudget();
                                    v_segL.invoke(L"push"_k, {list({v_q[(v_j - V(1))][V(0)], v_q[(v_j - V(1))][V(1)], v_q[v_j][V(0)], v_q[v_j][V(1)]})});
                                }
                                for(V v_j = V(1); V(v_j < V(3)); (v_j++)){
                                    verifyBudget();
                                    v_segT.invoke(L"push"_k, {list({v_q[(v_j - V(1))][V(0)], v_q[(v_j - V(1))][V(1)], v_q[v_j][V(0)], v_q[v_j][V(1)]})});
                                }
                                v_hd.invoke(L"push"_k, {list({v_p[V(0)], v_p[V(1)], ((V(1.6) * v_u) * v_tw)})});
                            }else{
                                V v_q = v_pos({maximum({V(0), (v_tb - V(0.2))})});
                                v_segL.invoke(L"push"_k, {list({v_q[V(0)], v_q[V(1)], v_p[V(0)], v_p[V(1)]})});
                                v_hd.invoke(L"push"_k, {list({v_p[V(0)], v_p[V(1)], ((V(2) * v_u) * v_tw)})});
                            }
                        }
                    }
                    v_segs({v_env, v_segT, v_col, v_lw, ((V(0.3) * v_o) * v_fade), V(false), L"round"_v});
                    v_segs({v_env, v_segL, v_col, v_lw, (((V(v_style == V(1)) ? V(0.35) : V(0.8)) * v_o) * v_fade), V(false), L"round"_v});
                    v_dots({v_env, v_hd, v_col, (v_o * v_fade)});
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"chochin"_k) = record({
        {L"name"_k, L"提灯"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args101) mutable -> V {
            V v_env = args101[0];
            V v_bb0 = args101[1];
            V v_P = args101[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item102 = v_env;
            V v_W = item102[L"W"_k];
            V v_H = item102[L"H"_k];
            V v_sc = item102[L"sc"_k];
            V v_ctx = item102[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_lw0 = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.066)), (V(42) * v_u), (V(86) * v_u)});
            V v_lh = (v_lw0 * V(1.32));
            V v_gap = (V(24) * v_u);
            V v_K = maximum({V(5), V(std::floor((((v_W - (V(2) * v_m)) / (v_lw0 * V(1.9)))).number()))});
            V v_cands = list({});
            for(V v_i = V(0); V(v_i < v_K); (v_i++)){
                verifyBudget();
                V v_x = ((v_m + (v_lw0 * V(0.7))) + ((((v_W - (V(2) * v_m)) - (v_lw0 * V(1.4))) * v_i) / maximum({V(1), (v_K - V(1))})));
                V v_over = ([&](V t)->V{return bool(t) ? V((v_x - (v_lw0 * V(0.75))) < (v_bb[L"x1"_k] + v_gap)) : t;})(V((v_x + (v_lw0 * V(0.75))) > (v_bb[L"x0"_k] - v_gap)));
                V v_floor = (v_over ? (v_bb[L"y0"_k] - v_gap) : (v_H * V(0.62)));
                V v_room = ((v_floor - (v_lh * V(1.3))) - (V(10) * v_u));
                if(V(v_room >= (V(16) * v_u))){
                    v_cands.invoke(L"push"_k, {record({{L"x"_k, v_x}, {L"room"_k, v_room}, {L"i"_k, v_i}})});
                }
            }
            V v_want = minimum({v_K, (V(3) + ((v_P[L"n"_k] | V(0)) % V(3)))});
            V v_pick = list({});
            for(V v_j = V(0); V(v_j < v_want); (v_j++)){
                verifyBudget();
                V v_ideal = round((((((v_j + V(0.5)) * v_K) / v_want) - V(0.5)) + (root[L"rs"_k]({v_P[L"seed"_k], v_j, V(4)}) * V(0.4))));
                V v_c = v_cands.invoke(L"filter"_k, {formula([&](Arguments args103) mutable -> V {
                    V v_c = args103[0];
                    return v_pick.invoke(L"every"_k, {formula([&](Arguments args104) mutable -> V {
                        V v_p = args104[0];
                        return V(V(std::abs(((v_p[L"x"_k] - v_c[L"x"_k])).number())) > (v_lw0 * V(1.6)));
                    })});
                })}).invoke(L"sort"_k, {formula([&](Arguments args105) mutable -> V {
                    V v_a = args105[0];
                    V v_b = args105[1];
                    return (V(std::abs(((v_a[L"i"_k] - v_ideal)).number())) - V(std::abs(((v_b[L"i"_k] - v_ideal)).number())));
                })})[V(0)];
                if(([&](V t)->V{return bool(t) ? V(V(std::abs(((v_c[L"i"_k] - v_ideal)).number())) <= maximum({V(1), ((v_K / v_want) / V(2))})) : t;})(v_c)){
                    v_pick.invoke(L"push"_k, {v_c});
                }
            }
            v_pick.invoke(L"sort"_k, {formula([&](Arguments args106) mutable -> V {
                V v_a = args106[0];
                V v_b = args106[1];
                return (v_a[L"x"_k] - v_b[L"x"_k]);
            })});
            V v_body = v_ACC({v_env});
            V v_rib = root[L"mix"_k]({v_body, v_sc[L"bg"_k], V(0.45)});
            V v_cap = (v_dark({v_env}) ? v_sc[L"fg"_k] : ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"ink"_k]));
            V v_txtC = (V(root[L"lum"_k]({v_body}) > V(0.55)) ? L"#000000"_v : v_sc[L"bg"_k]);
            v_pick.invoke(L"forEach"_k, {formula([&](Arguments args107) mutable -> V {
                V v_p = args107[0];
                V v_j = args107[1];
                V v_q = root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.03)) - (v_j * V(0.08))) / V(0.6))});
                if(V(v_q <= V(0))){
                    return V{};
                }
                V v_Lf = minimum({v_p[L"room"_k], ((v_p[L"room"_k] * (V(0.25) + (V(0.6) * root[L"r"_k]({v_P[L"seed"_k], v_p[L"i"_k], V(2)})))) + (V(20) * v_u))});
                V v_drop = v_E[L"outBack"_k]({v_q, V(1.4)});
                V v_L = root[L"lerp"_k]({((-v_lh) * V(1.6)), v_Lf, v_drop});
                V v_amp = ((V(2.5) + (V(8) * V(std::exp((((-v_env[L"lt"_k]) * V(1.5))).number())))) * (V(root[L"r"_k]({v_P[L"seed"_k], v_j, V(3)}) < V(0.5)) ? V(1) : (-V(1))));
                V v_ang = ((v_amp * V(std::sin((((v_env[L"ltb"_k] * (V(1.7) + (v_j * V(0.23)))) + (v_j * V(1.3)))).number()))) * v_DEG);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_p[L"x"_k], V(0)});
                v_ctx.invoke(L"rotate"_k, {v_ang});
                V v_top = v_L;
                V v_cy = (v_top + (v_lh / V(2)));
                if(V(v_top > V(0))){
                    v_segs({v_env, list({list({V(0), V(0), V(0), v_top})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.8) * v_o)});
                }
                if(v_dark({v_env})){
                    v_dots({v_env, list({list({V(0), v_cy, (v_lw0 * V(1.05))})}), v_body, (V(0.06) * v_o)});
                    v_dots({v_env, list({list({V(0), v_cy, (v_lw0 * V(0.78))})}), v_body, (V(0.08) * v_o)});
                }
                V v_shape = list({});
                for(V v_i = V(0); V(v_i <= V(32)); (v_i++)){
                    verifyBudget();
                    V v_t = ((v_i / V(32)) * v_TAU);
                    V v_cs = V(std::cos((v_t).number()));
                    V v_sn = V(std::sin((v_t).number()));
                    v_shape.invoke(L"push"_k, {list({(((sign(v_cs) * V(std::pow((V(std::abs((v_cs).number()))).number(), (V(0.8)).number()))) * v_lw0) / V(2)), ((((sign(v_sn) * V(std::pow((V(std::abs((v_sn).number()))).number(), (V(0.9)).number()))) * v_lh) * V(0.42)) + v_cy)})});
                }
                v_polys({v_env, list({v_shape}), v_body, (V(0.94) * v_o)});
                V v_rl = list({});
                for(V v_k = V(1); V(v_k < V(8)); (v_k++)){
                    verifyBudget();
                    V v_yy = (((-v_lh) * V(0.42)) + (((v_lh * V(0.84)) * v_k) / V(8)));
                    V v_sn = V(std::pow(((V(std::abs((v_yy).number())) / (v_lh * V(0.42)))).number(), ((V(1) / V(0.9))).number()));
                    V v_f = (((V(std::pow((V(std::sqrt((maximum({V(0), (V(1) - (v_sn * v_sn))})).number()))).number(), (V(0.8)).number())) * v_lw0) / V(2)) - (V(1.5) * v_u));
                    if(V(v_f > (V(2) * v_u))){
                        v_rl.invoke(L"push"_k, {list({(-v_f), (v_cy + v_yy), v_f, (v_cy + v_yy)})});
                    }
                }
                v_segs({v_env, v_rl, v_rib, maximum({V(1), (V(1.1) * v_u)}), (V(0.7) * v_o)});
                v_rects({v_env, list({list({((-v_lw0) * V(0.27)), (v_cy - (v_lh * V(0.5))), (v_lw0 * V(0.54)), (v_lh * V(0.1))}), list({((-v_lw0) * V(0.27)), (v_cy + (v_lh * V(0.4))), (v_lw0 * V(0.54)), (v_lh * V(0.1))})}), v_cap, v_o});
                V v_ch = v_lyricChar({v_env, ((v_p[L"i"_k] * V(7)) + V(1))});
                if(v_ch){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, (V(v_serifF({v_env}) == L"mincho_light"_v) ? L"mincho_bold"_v : v_serifF({v_env}))}, {L"size"_k, (v_lw0 * V(0.5))}, {L"x"_k, V(0)}, {L"y"_k, (v_cy + (v_lw0 * V(0.02)))}, {L"color"_k, v_txtC}, {L"alpha"_k, (v_o * root[L"clamp"_k]({((v_q - V(0.35)) / V(0.4))}))}, {L"ghost"_k, V(false)}})});
                }
                V v_ts = list({});
                for(V v_k = (-V(2)); V(v_k <= V(2)); (v_k++)){
                    verifyBudget();
                    v_ts.invoke(L"push"_k, {list({((v_k * V(2.4)) * v_u), (v_cy + (v_lh * V(0.5))), ((v_k * V(3.2)) * v_u), ((v_cy + (v_lh * V(0.5))) + (v_lh * V(0.24)))})});
                }
                v_segs({v_env, v_ts, v_body, maximum({V(1), v_u}), (V(0.85) * v_o)});
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    }));
    (v_DEF.at(L"shimenawa"_k) = record({
        {L"name"_k, L"注連縄"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.6)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"leaders"_v},
        {L"draw"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_bb0 = args108[1];
            V v_P = args108[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item109 = v_env;
            V v_W = item109[L"W"_k];
            V v_H = item109[L"H"_k];
            V v_sc = item109[L"sc"_k];
            V v_ctx = item109[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_gap = (V(30) * v_u);
            V v_need0 = (V(210) * v_u);
            V v_topRoom = ((v_bb[L"y0"_k] - v_gap) - (v_m * V(0.3)));
            V v_botRoom = (((v_H - (v_m * V(0.4))) - v_bb[L"y1"_k]) - v_gap);
            V v_top = (v_P[L"low"_k] ? V(!([&](V t)->V{return bool(t) ? t : V(v_botRoom > v_topRoom);})(V(v_botRoom >= (v_need0 * V(0.7))))) : ([&](V t)->V{return bool(t) ? t : V(v_topRoom >= v_botRoom);})(V(v_topRoom >= (v_need0 * V(0.7)))));
            V v_room = (v_top ? v_topRoom : v_botRoom);
            if(V(v_room < (V(60) * v_u))){
                return V{};
            }
            V v_k = root[L"clamp"_k]({(v_room / v_need0), V(0.4), V(1.15)});
            V v_T0 = ((V(17) * v_u) * v_k);
            V v_sag = ((V(46) * v_u) * v_k);
            V v_shL = ((V(112) * v_u) * v_k);
            V v_shW = (v_shL * V(0.17));
            V v_ya = (v_top ? ((v_m * V(0.3)) + (v_T0 * V(0.6))) : ((v_bb[L"y1"_k] + v_gap) + (v_T0 * V(0.6))));
            V v_Y = formula([=](Arguments args110) mutable -> V {
                V v_x = args110[0];
                return (v_ya + (((v_sag * V(4)) * (v_x / v_W)) * (V(1) - (v_x / v_W))));
            });
            V v_TK = formula([=](Arguments args111) mutable -> V {
                V v_x = args111[0];
                return (v_T0 * (V(0.45) + (V(0.55) * V(std::sin(((V(3.141592653589793) * root[L"clamp"_k]({(v_x / v_W)}))).number())))));
            });
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.8))})});
            V v_half = (((v_W / V(2)) + V(12)) * v_e);
            V v_xa = ((v_W / V(2)) - v_half);
            V v_xb = ((v_W / V(2)) + v_half);
            V v_col = (v_dark({v_env}) ? v_sc[L"fg"_k] : ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"ink"_k]));
            V v_lw = maximum({V(1), (V(1.1) * v_u)});
            V v_step = (v_T0 * V(1.05));
            V v_ph = (((v_env[L"ltb"_k] * V(5)) * v_u) % v_step);
            V v_twist = list({});
            for(V v_x = (((-V(2)) * v_step) + v_ph); V(v_x < (v_W + v_step)); (v_x += v_step)){
                verifyBudget();
                if(([&](V t)->V{return bool(t) ? t : V(v_x > v_xb);})(V(v_x < (v_xa - (v_step * V(0.5)))))){
                    continue;
                }
                V v_x0 = maximum({v_xa, v_x});
                V v_x1 = minimum({v_xb, (v_x + (v_step * V(0.82)))});
                V v_sl = (v_TK({v_x}) * V(0.7));
                if(V((v_x1 - v_x0) < V(1))){
                    continue;
                }
                v_twist.invoke(L"push"_k, {list({list({v_x0, (v_Y({v_x0}) - (v_TK({v_x0}) / V(2)))}), list({v_x1, (v_Y({v_x1}) - (v_TK({v_x1}) / V(2)))}), list({(v_x1 + v_sl), (v_Y({v_x1}) + (v_TK({v_x1}) / V(2)))}), list({(v_x0 + v_sl), (v_Y({v_x0}) + (v_TK({v_x0}) / V(2)))})})});
            }
            v_polys({v_env, v_twist, v_col, (V(0.82) * v_o)});
            V v_tp = list({});
            V v_bt = list({});
            for(V v_x = v_xa; V(v_x <= (v_xb + V(0.1))); (v_x += (V(8) * v_u))){
                verifyBudget();
                v_tp.invoke(L"push"_k, {list({v_x, ((v_Y({v_x}) - (v_TK({v_x}) / V(2))) - (V(1.5) * v_u))})});
                v_bt.invoke(L"push"_k, {list({v_x, ((v_Y({v_x}) + (v_TK({v_x}) / V(2))) + (V(1.5) * v_u))})});
            }
            v_strokes({v_env, list({v_tp, v_bt}), v_col, v_lw, (V(0.45) * v_o)});
            V v_ns = (V(3) + (((v_P[L"n"_k] | V(0)) % V(2)) ? V(1) : V(0)));
            V v_paperC = (v_dark({v_env}) ? v_sc[L"fg"_k] : v_sc[L"bg"_k]);
            for(V v_i = V(0); V(v_i < v_ns); (v_i++)){
                verifyBudget();
                V v_x = ((v_W * (v_i + V(1))) / (v_ns + V(1)));
                V v_ex = (V(std::abs(((v_x - (v_W / V(2)))).number())) / ((v_W / V(2)) + V(12)));
                if(V(v_e < v_ex)){
                    continue;
                }
                V v_qy = v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.2)) - (v_ex * V(0.5))) / V(0.45))}), V(1.6)});
                if(V(v_qy <= V(0))){
                    continue;
                }
                V v_y = (v_Y({v_x}) + (v_TK({v_x}) / V(2)));
                V v_sw = ((V(std::sin((((v_env[L"ltb"_k] * V(1.4)) + (v_i * V(1.7)))).number())) * V(3)) * v_DEG);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"rotate"_k, {v_sw});
                v_ctx.invoke(L"scale"_k, {V(1), v_qy});
                V v_h = (v_shL / V(4));
                V v_rs = list({});
                for(V v_s = V(0); V(v_s < V(4)); (v_s++)){
                    verifyBudget();
                    V v_dx = (((v_s % V(2)) ? (v_shW * V(0.62)) : V(0)) - (v_shW / V(2)));
                    V v_sk = ((((v_s % V(2)) ? (-V(1)) : V(1)) * v_shW) * V(0.18));
                    v_rs.invoke(L"push"_k, {list({list({v_dx, (v_s * v_h)}), list({(v_dx + v_shW), ((v_s * v_h) + (v_sk * V(0.3)))}), list({((v_dx + v_shW) + v_sk), (((v_s + V(1)) * v_h) + V(0.5))}), list({(v_dx + v_sk), ((((v_s + V(1)) * v_h) + V(0.5)) - (v_sk * V(0.3)))})})});
                }
                v_polys({v_env, v_rs, v_paperC, (V(0.94) * v_o)});
                if(V(!v_dark({v_env}))){
                    v_strokes({v_env, v_rs, v_sc[L"fg"_k], maximum({V(1), v_u}), (V(0.85) * v_o), V(false), record({{L"close"_k, V(true)}})});
                }
                v_ctx.invoke(L"restore"_k);
                if(V(v_i < (v_ns - V(1)))){
                    V v_tx = ((v_W * (v_i + V(1.5))) / (v_ns + V(1)));
                    V v_ty = (v_Y({v_tx}) + (v_TK({v_tx}) / V(2)));
                    V v_tl = ((v_shL * V(0.36)) * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.4)) / V(0.4))})}));
                    V v_t = list({});
                    for(V v_s = (-V(4)); V(v_s <= V(4)); (v_s++)){
                        verifyBudget();
                        v_t.invoke(L"push"_k, {list({(v_tx + ((v_s * V(1.4)) * v_u)), v_ty, ((v_tx + ((v_s * V(2)) * v_u)) + ((V(std::sin((((v_env[L"ltb"_k] * V(1.2)) + v_i)).number())) * V(2)) * v_u)), (v_ty + (v_tl * (V(1) - (V(std::abs((v_s).number())) * V(0.05)))))})});
                    }
                    if(V(v_tl > V(1))){
                        v_segs({v_env, v_t, v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.85) * v_o)});
                    }
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"sensu"_k) = record({
        {L"name"_k, L"扇"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args112) mutable -> V {
            V v_env = args112[0];
            V v_bb0 = args112[1];
            V v_P = args112[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item113 = v_env;
            V v_sc = item113[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.105)), (V(62) * v_u), (V(124) * v_u)});
            V v_r0 = (v_R * V(0.36));
            V v_sp = v_spot({v_env, v_bb, (v_R * V(2.05)), (v_R * V(1.2)), v_P, (V(22) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_tilt = ((v_P[L"right"_k] ? V(1) : (-V(1))) * (V(5) + (v_P[L"r"_k] * V(9))));
            V v_px = v_sp[L"cx"_k];
            V v_py = (v_sp[L"y"_k] + (v_R * V(1.12)));
            V v_open = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.05)) / V(0.65))}), V(1.1)}) * (V(1) - (V(0.9) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_spread = (V(12) + (V(140) * v_open));
            V v_N = V(14);
            V v_v = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_ang = formula([=](Arguments args114) mutable -> V {
                V v_i = args114[0];
                return (((((-V(90)) + v_tilt) - (v_spread / V(2))) + ((v_spread * v_i) / v_N)) * v_DEG);
            });
            V v_outer = list({});
            V v_inner = list({});
            V v_ribs = list({});
            V v_folds = list({});
            for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
                verifyBudget();
                V v_an = v_ang({v_i});
                V v_c = V(std::cos((v_an).number()));
                V v_s = V(std::sin((v_an).number()));
                V v_rr = (v_R * ((v_i % V(2)) ? V(0.965) : V(1)));
                v_outer.invoke(L"push"_k, {list({(v_px + (v_c * v_rr)), (v_py + (v_s * v_rr))})});
                v_inner.invoke(L"push"_k, {list({(v_px + (v_c * v_r0)), (v_py + (v_s * v_r0))})});
                v_ribs.invoke(L"push"_k, {list({(v_px + ((v_c * v_R) * V(0.06))), (v_py + ((v_s * v_R) * V(0.06))), (v_px + (v_c * v_r0)), (v_py + (v_s * v_r0))})});
                if(([&](V t)->V{return bool(t) ? V(v_i < v_N) : t;})(V(v_i > V(0)))){
                    v_folds.invoke(L"push"_k, {list({(v_px + (v_c * v_r0)), (v_py + (v_s * v_r0)), (v_px + (v_c * v_rr)), (v_py + (v_s * v_rr))})});
                }
            }
            V v_leaf = v_outer.invoke(L"concat"_k, {v_inner.invoke(L"slice"_k).invoke(L"reverse"_k)});
            V v_ac = v_ACC({v_env});
            v_polys({v_env, list({v_leaf}), v_ac, (V(0.13) * v_a)});
            if(([&](V t)->V{return bool(t) ? V(v_open > V(0.6)) : t;})(V(v_v == V(1)))){
                V v_an = (((-V(90)) + v_tilt) * v_DEG);
                V v_rc = ((v_r0 + v_R) / V(2));
                v_dots({v_env, list({list({(v_px + (V(std::cos((v_an).number())) * v_rc)), (v_py + (V(std::sin((v_an).number())) * v_rc)), (((v_R - v_r0) * V(0.28)) * root[L"clamp"_k]({((v_open - V(0.6)) / V(0.4))}))})}), v_ac, (V(0.9) * v_a)});
            }else{
                if(V(v_v == V(2))){
                    V sourceentry115 = list({V(0.55), V(0.72)});
                    for(V entry115 : sourceentry115.each()){
                        verifyBudget();
                        V v_f = entry115;
                        V v_pts = list({});
                        for(V v_i = V(0); V(v_i <= V(40)); (v_i++)){
                            verifyBudget();
                            V v_an = v_ang({((v_i * v_N) / V(40))});
                            V v_rr = (root[L"lerp"_k]({v_r0, v_R, v_f}) + ((V(std::sin((((((v_i / V(40)) * v_TAU) * V(2)) + v_env[L"ltb"_k])).number())) * V(3)) * v_u));
                            v_pts.invoke(L"push"_k, {list({(v_px + (V(std::cos((v_an).number())) * v_rr)), (v_py + (V(std::sin((v_an).number())) * v_rr))})});
                        }
                        v_stroke({v_env, v_pts, v_ac, (V(2) * v_u), (V(0.8) * v_a)});
                    }
                }
            }
            v_segs({v_env, v_folds, v_sc[L"fg"_k], maximum({V(1), (V(0.8) * v_u)}), (V(0.45) * v_a)});
            v_segs({v_env, v_ribs, v_sc[L"fg"_k], maximum({V(1), (V(1.1) * v_u)}), (V(0.8) * v_a)});
            v_stroke({v_env, v_outer, v_sc[L"fg"_k], maximum({V(1), (V(1.3) * v_u)}), (V(0.95) * v_a), V(false), record({{L"join"_k, L"round"_v}})});
            v_stroke({v_env, v_inner, v_sc[L"fg"_k], maximum({V(1), (V(1.1) * v_u)}), (V(0.8) * v_a)});
            v_segs({v_env, list({list({v_px, v_py, v_outer[V(0)][V(0)], v_outer[V(0)][V(1)]}), list({v_px, v_py, v_outer[v_N][V(0)], v_outer[v_N][V(1)]})}), v_sc[L"fg"_k], maximum({V(1), (V(1.6) * v_u)}), v_a});
            v_env.invoke(L"circle"_k, {v_px, v_py, (V(4) * v_u), V(nullptr), v_sc[L"fg"_k], maximum({V(1), v_u}), v_a, V(false)});
            v_env.invoke(L"circle"_k, {v_px, v_py, (V(1.6) * v_u), v_ac, V(nullptr), V(0), v_a, V(false)});
            return {};
        })}
    }));
    bindFormula(v_kumo, [=](Arguments args116) mutable -> V {
        V v_x0 = args116[0];
        V v_yb = args116[1];
        V v_L = args116[2];
        V v_hc = args116[3];
        V v_bumps = list({list({V(0.22), V(0.5)}), list({V(0.48), V(0.78)}), list({V(0.74), V(0.55)}), list({V(0.9), V(0.32)})});
        V v_top = list({});
        for(V v_i = V(0); V(v_i <= V(44)); (v_i++)){
            verifyBudget();
            V v_x = (v_x0 + ((v_L * v_i) / V(44)));
            V v_y = v_yb;
            V sourceentry117 = v_bumps;
            for(V entry117 : sourceentry117.each()){
                verifyBudget();
                V item118 = entry117;
                V v_bx = item118[0u];
                V v_br = item118[1u];
                V v_dx = (v_x - (v_x0 + (v_L * v_bx)));
                V v_R = (v_br * v_hc);
                if(V(V(std::abs((v_dx).number())) < v_R)){
                    (v_y = minimum({v_y, (v_yb - V(std::sqrt((((v_R * v_R) - (v_dx * v_dx))).number())))}));
                }
            }
            v_top.invoke(L"push"_k, {list({v_x, v_y})});
        }
        V v_curl = list({});
        V v_c = list({(v_x0 - (v_hc * V(0.05))), (v_yb - (v_hc * V(0.3)))});
        for(V v_i = V(0); V(v_i <= V(30)); (v_i++)){
            verifyBudget();
            V v_t = (v_i / V(30));
            V v_an = ((V(90) + (v_t * V(400))) * v_DEG);
            V v_r = ((v_hc * V(0.3)) * (V(1) - (v_t * V(0.78))));
            v_curl.invoke(L"push"_k, {list({(v_c[V(0)] - ((V(std::cos((v_an).number())) * v_r) * V(1.1))), (v_c[V(1)] + (V(std::sin((v_an).number())) * v_r))})});
        }
        return record({{L"outline"_k, v_top.invoke(L"concat"_k, {list({list({(v_x0 + v_L), v_yb}), list({v_x0, v_yb})})})}, {L"curl"_k, v_curl}});
    });
    (v_DEF.at(L"tsukiKumo"_k) = record({
        {L"name"_k, L"月に雲"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args119) mutable -> V {
            V v_env = args119[0];
            V v_bb0 = args119[1];
            V v_P = args119[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item120 = v_env;
            V v_sc = item120[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_Rm = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.064)), (V(40) * v_u), (V(84) * v_u)});
            V v_bw0 = (v_Rm * V(4.6));
            V v_bh0 = (v_Rm * V(2.9));
            V v_sp = v_spot({v_env, v_bb, v_bw0, v_bh0, v_P, (V(24) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_flip = (V(v_sp[L"cx"_k] < (v_env[L"W"_k] / V(2))) ? (-V(1)) : V(1));
            V v_mx = (v_sp[L"cx"_k] + ((v_flip * v_Rm) * V(0.9)));
            V v_my = (v_sp[L"y"_k] + (v_Rm * V(1.3)));
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})});
            V v_moonC = (v_dark({v_env}) ? v_sc[L"fg"_k] : v_ACC({v_env}));
            V v_cres = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_rr = (v_Rm * (V(0.85) + (V(0.15) * v_e)));
            if(v_cres){
                V v_pts = v_arcP({v_mx, v_my, v_rr, V(60), V(300), V(40)});
                V v_k = V(0.62);
                V v_inner = list({});
                for(V v_i = V(0); V(v_i <= V(40)); (v_i++)){
                    verifyBudget();
                    V v_an = ((V(300) - ((V(240) * v_i) / V(40))) * v_DEG);
                    v_inner.invoke(L"push"_k, {list({((v_mx + (v_rr * V(0.42))) + (((V(std::cos((v_an).number())) * v_rr) * v_k) * V(1.12))), (v_my + ((V(std::sin((v_an).number())) * v_rr) * V(0.93)))})});
                }
                v_polys({v_env, list({v_pts.invoke(L"concat"_k, {v_inner})}), v_moonC, ((V(0.95) * v_a) * v_e)});
            }else{
                v_dots({v_env, list({list({v_mx, v_my, v_rr})}), v_moonC, ((V(0.95) * v_a) * v_e)});
            }
            V v_e2 = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.7))})});
            v_stroke({v_env, v_arcP({v_mx, v_my, (v_Rm * V(1.28)), (-V(90)), ((-V(90)) + (V(360) * v_e2)), V(80)}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.5) * v_a)});
            v_stroke({v_env, v_arcP({v_mx, v_my, (v_Rm * V(1.5)), V(90), (V(90) + (V(200) * v_e2)), V(60)}), v_sc[L"sub"_k], maximum({V(1), (V(0.8) * v_u)}), (V(0.3) * v_a)});
            V v_L = (v_Rm * V(3.3));
            V v_hc = (v_Rm * V(0.7));
            V v_drift = (((V(std::sin((((v_env[L"ltb"_k] * V(0.5)) + (v_P[L"r"_k] * V(6)))).number())) * v_Rm) * V(0.35)) - (((v_flip * (V(1) - v_e)) * v_Rm) * V(1.4)));
            V v_x0 = ((v_mx - (v_L * V(0.55))) + v_drift);
            V v_yb = (v_my + (v_Rm * V(0.62)));
            V v_cl = v_kumo({v_x0, v_yb, v_L, v_hc});
            V v_ce = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.2)) / V(0.7))})});
            v_polys({v_env, list({v_cl[L"outline"_k]}), v_sc[L"bg"_k], (v_a * root[L"clamp"_k]({(v_ce * V(2))}))});
            v_stroke({v_env, v_part({v_cl[L"outline"_k].invoke(L"slice"_k, {V(0), (-V(1))}), V(0), v_ce}), v_sc[L"fg"_k], maximum({V(1), (V(1.4) * v_u)}), (V(0.9) * v_a), V(false), record({{L"join"_k, L"round"_v}})});
            v_stroke({v_env, v_part({v_cl[L"curl"_k], V(0), v_ce}), v_sc[L"fg"_k], maximum({V(1), (V(1.4) * v_u)}), (V(0.9) * v_a), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
            V v_inner = v_cl[L"outline"_k].invoke(L"slice"_k, {V(6), V(40)}).invoke(L"map"_k, {formula([&](Arguments args121) mutable -> V {
                V item122 = args121[0];
                V v_x = item122[0u];
                V v_y = item122[1u];
                return list({v_x, (v_y + (v_hc * V(0.28)))});
            })});
            v_stroke({v_env, v_part({v_inner, V(0), v_ce}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.5) * v_a)});
            V v_ce2 = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.35)) / V(0.7))})});
            V v_L2c = (v_L * V(0.55));
            V v_x2 = (((v_mx + ((v_flip * v_Rm) * V(0.2))) - (v_L2c / V(2))) - (v_drift * V(0.6)));
            V v_y2 = (v_my - (v_Rm * V(0.9)));
            V v_c2 = v_kumo({v_x2, v_y2, v_L2c, (v_hc * V(0.55))});
            v_stroke({v_env, v_part({v_c2[L"outline"_k].invoke(L"slice"_k, {V(0), (-V(1))}), V(0), v_ce2}), v_sc[L"sub"_k], maximum({V(1), (V(1.1) * v_u)}), (V(0.7) * v_a), V(false), record({{L"join"_k, L"round"_v}})});
            v_stroke({v_env, v_part({v_c2[L"curl"_k], V(0), v_ce2}), v_sc[L"sub"_k], maximum({V(1), (V(1.1) * v_u)}), (V(0.7) * v_a), V(false), record({{L"cap"_k, L"round"_v}})});
            return {};
        })}
    }));
    V v_MAPLE = formula([=](Arguments ) mutable -> V {
        V v_lobes = list({list({(-V(125)), V(0.36)}), list({(-V(82)), V(0.66)}), list({(-V(42)), V(0.9)}), list({V(0), V(1)}), list({V(42), V(0.9)}), list({V(82), V(0.66)}), list({V(125), V(0.36)})});
        V v_pts = list({});
        V v_P2 = formula([=](Arguments args124) mutable -> V {
            V v_a = args124[0];
            V v_r = args124[1];
            return list({(V(std::sin(((v_a * v_DEG)).number())) * v_r), ((-V(std::cos(((v_a * v_DEG)).number()))) * v_r)});
        });
        v_pts.invoke(L"push"_k, {v_P2({V(180), V(0.1)})});
        v_lobes.invoke(L"forEach"_k, {formula([&](Arguments args125) mutable -> V {
            V item126 = args125[0];
            V v_a = item126[0u];
            V v_l = item126[1u];
            V v_i = args125[1];
            v_pts.invoke(L"push"_k, {v_P2({(v_a - V(17)), (v_l * V(0.6))}), v_P2({(v_a - V(11)), (v_l * V(0.64))}), v_P2({(v_a - V(6)), (v_l * V(0.84))}), v_P2({v_a, v_l}), v_P2({(v_a + V(6)), (v_l * V(0.84))}), v_P2({(v_a + V(11)), (v_l * V(0.64))}), v_P2({(v_a + V(17)), (v_l * V(0.6))})});
            V v_nx = (V(v_i < (v_lobes[L"length"_k] - V(1))) ? v_lobes[(v_i + V(1))][V(0)] : V(180));
            v_pts.invoke(L"push"_k, {v_P2({((v_a + v_nx) / V(2)), (V(v_i < (v_lobes[L"length"_k] - V(1))) ? V(0.3) : V(0.1))})});
            return {};
        })});
        return v_pts;
    })({});
    (v_DEF.at(L"momiji"_k) = record({
        {L"name"_k, L"紅葉"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args127) mutable -> V {
            V v_env = args127[0];
            V v_bb0 = args127[1];
            V v_P = args127[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item128 = v_env;
            V v_W = item128[L"W"_k];
            V v_H = item128[L"H"_k];
            V v_sc = item128[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_N = ((V(4) + (v_P[L"n"_k] | V(0))) + (v_P[L"big"_k] ? V(1) : V(0)));
            V v_ac = v_ACC({v_env});
            V v_cols = list({v_ac, root[L"mix"_k]({v_ac, v_sc[L"fg"_k], V(0.3)}), root[L"mix"_k]({v_ac, v_sc[L"bg"_k], V(0.3)})});
            V v_vein = (v_dark({v_env}) ? v_sc[L"bg"_k] : v_sc[L"bg"_k]);
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args129) mutable -> V {
                    V v_k = args129[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_q = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r({V(1)}) * V(0.35))) / V(0.45))})});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_L = (((V(40) + (v_r({V(2)}) * V(26))) * v_u) * (V(v_i == V(0)) ? V(1.35) : V(1)));
                V v_v = ((V(38) + (v_r({V(3)}) * V(30))) * v_u);
                V v_om = (V(1.3) + (v_r({V(4)}) * V(0.9)));
                V v_ph = (v_r({V(5)}) * v_TAU);
                V v_span = (v_H + (v_L * V(4)));
                V v_y = v_wrap({((v_r({V(6)}) * v_span) + (v_v * v_env[L"ltb"_k])), ((-v_L) * V(2)), v_span});
                V v_x0 = (((v_W * (v_i + V(0.5))) / v_N) + (((root[L"rs"_k]({v_P[L"seed"_k], v_i, V(7)}) * v_W) * V(0.4)) / v_N));
                V v_A = ((V(26) + (v_r({V(8)}) * V(34))) * v_u);
                V v_s = V(std::sin((((v_env[L"ltb"_k] * v_om) + v_ph)).number()));
                V v_x = (v_x0 + (v_A * v_s));
                V v_yy = (v_y - ((V(std::abs((V(std::cos((((v_env[L"ltb"_k] * v_om) + v_ph)).number()))).number())) * v_A) * V(0.25)));
                V v_al = v_clearOf({v_bb, v_x, v_yy, ((V(12) * v_u) + (v_L * V(0.5))), (V(30) * v_u)});
                if(V(v_al <= V(0.02))){
                    continue;
                }
                V v_rot = (((root[L"rs"_k]({v_P[L"seed"_k], v_i, V(9)}) * V(40)) + (v_s * V(38))) * v_DEG);
                V v_fx = (V(0.55) + (V(0.45) * V(std::abs((V(std::cos(((((v_env[L"ltb"_k] * v_om) * V(0.5)) + v_ph)).number()))).number()))));
                V v_c = V(std::cos((v_rot).number()));
                V v_sn = V(std::sin((v_rot).number()));
                V v_T = formula([=](Arguments args130) mutable -> V {
                    V item131 = args130[0];
                    V v_px = item131[0u];
                    V v_py = item131[1u];
                    V v_X = (((v_px * v_L) * v_fx) * v_q);
                    V v_Y = ((v_py * v_L) * v_q);
                    return list({((v_x + (v_X * v_c)) - (v_Y * v_sn)), ((v_yy + (v_X * v_sn)) + (v_Y * v_c))});
                });
                V v_col = v_cols[(v_i % V(3))];
                V v_a = ((V(0.92) * v_o) * v_al);
                v_polys({v_env, list({v_MAPLE.invoke(L"map"_k, {v_T})}), v_col, v_a});
                V v_vs = list({});
                V sourceentry132 = list({list({V(0), V(0.82)}), list({(-V(42)), V(0.7)}), list({V(42), V(0.7)}), list({(-V(82)), V(0.5)}), list({V(82), V(0.5)})});
                for(V entry132 : sourceentry132.each()){
                    verifyBudget();
                    V item133 = entry132;
                    V v_ang = item133[0u];
                    V v_l = item133[1u];
                    V v_p0 = v_T({list({V(0), V(0)})});
                    V v_p1 = v_T({list({(V(std::sin(((v_ang * v_DEG)).number())) * v_l), ((-V(std::cos(((v_ang * v_DEG)).number()))) * v_l)})});
                    v_vs.invoke(L"push"_k, {list({v_p0[V(0)], v_p0[V(1)], v_p1[V(0)], v_p1[V(1)]})});
                }
                v_segs({v_env, v_vs, v_vein, maximum({V(1), (V(0.9) * v_u)}), (V(0.45) * v_a)});
                V v_s0 = v_T({list({V(0), V(0.05)})});
                V v_s1 = v_T({list({V(0.06), V(0.42)})});
                v_segs({v_env, list({list({v_s0[V(0)], v_s0[V(1)], v_s1[V(0)], v_s1[V(1)]})}), v_col, maximum({V(1), (V(1.4) * v_u)}), v_a, V(false), L"round"_v});
            }
            return {};
        })}
    }));
    bindFormula(v_waveCrest, [=](Arguments args134) mutable -> V {
        V v_x = args134[0];
        V v_yb = args134[1];
        V v_w = args134[2];
        V v_h = args134[3];
        V v_back = v_bez({list({(v_x - (v_w / V(2))), v_yb}), list({(v_x - (v_w * V(0.18))), v_yb}), list({(v_x - (v_w * V(0.28))), (v_yb - v_h)}), list({v_x, (v_yb - v_h)}), V(16)});
        V v_r0 = (v_h * V(0.4));
        V v_cx = v_x;
        V v_cy = ((v_yb - v_h) + v_r0);
        V v_curl = list({});
        for(V v_i = V(1); V(v_i <= V(30)); (v_i++)){
            verifyBudget();
            V v_deg = ((v_i / V(30)) * V(430));
            V v_an = (((-V(90)) + v_deg) * v_DEG);
            V v_rr = (v_r0 * (V(v_deg < V(90)) ? V(1) : (V(1) - ((V(0.8) * (v_deg - V(90))) / V(340)))));
            v_curl.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_an).number())) * v_rr)), (v_cy + (V(std::sin((v_an).number())) * v_rr))})});
        }
        V v_face = v_bez({list({(v_cx + v_r0), v_cy}), list({(v_cx + (v_r0 * V(1.05))), (v_cy + (v_h * V(0.35)))}), list({(v_x + (v_w * V(0.3))), v_yb}), list({(v_x + (v_w / V(2))), v_yb}), V(12)});
        V v_inner = list({V(0.7), V(0.44)}).invoke(L"map"_k, {formula([&](Arguments args135) mutable -> V {
            V v_k = args135[0];
            return v_bez({list({((v_x - (v_w / V(2))) + ((v_w * V(0.12)) * (V(1) - v_k))), v_yb}), list({(v_x - (v_w * V(0.2))), v_yb}), list({(v_x - (v_w * V(0.24))), (v_yb - (v_h * v_k))}), list({(v_x - (v_w * V(0.02))), ((v_yb - (v_h * v_k)) + (v_h * V(0.08)))}), V(12)});
        })});
        return record({{L"crest"_k, v_back.invoke(L"concat"_k, {v_curl})}, {L"face"_k, v_face}, {L"inner"_k, v_inner}, {L"top"_k, list({(v_x + (v_r0 * V(0.9))), (v_yb - v_h)})}});
    });
    (v_DEF.at(L"namiGashira"_k) = record({
        {L"name"_k, L"波頭"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"waveform"_v},
        {L"draw"_k, formula([=](Arguments args136) mutable -> V {
            V v_env = args136[0];
            V v_bb0 = args136[1];
            V v_P = args136[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item137 = v_env;
            V v_W = item137[L"W"_k];
            V v_H = item137[L"H"_k];
            V v_sc = item137[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_room = ((v_H - (v_m * V(0.6))) - (v_bb[L"y1"_k] + (V(26) * v_u)));
            if(V(v_room < (V(34) * v_u))){
                return V{};
            }
            V v_h = minimum({(minimum({v_W, v_H}) * V(0.085)), (v_room * V(0.72))});
            V v_w = (v_h * V(2.3));
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})});
            V v_sink = ((((V(1) - v_e) * v_h) * V(1.2)) + ((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * v_h) * V(0.8)));
            V v_yb = ((v_H - (v_m * V(0.6))) + v_sink);
            V v_dir = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_off = v_wrap({(((v_env[L"ltb"_k] * V(16)) * v_u) * v_dir), V(0), v_w});
            V v_n = (V(std::ceil(((v_W / v_w)).number())) + V(2));
            V v_col = v_sc[L"fg"_k];
            V v_lw = maximum({V(1), (V(1.5) * v_u)});
            V v_crest = list({});
            V v_faces = list({});
            V v_inner = list({});
            V v_spray = list({});
            V v_de = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.05)) / V(0.8))})});
            for(V v_i = (-V(1)); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x = (((v_i * v_w) + v_off) - (v_w * V(0.5)));
                V v_hh = (v_h * (V(0.82) + (V(0.18) * V(std::sin((((v_i * V(1.7)) + (v_P[L"r"_k] * V(6)))).number())))));
                V v_bob = ((V(std::sin((((v_env[L"ltb"_k] * V(1.6)) + (v_i * V(0.9)))).number())) * v_h) * V(0.04));
                V v_wc = v_waveCrest({v_x, (v_yb + v_bob), v_w, v_hh});
                v_crest.invoke(L"push"_k, {v_part({v_wc[L"crest"_k], V(0), v_de})});
                v_faces.invoke(L"push"_k, {v_part({v_wc[L"face"_k], V(0), v_de})});
                v_inner.call(L"push"_k, flatten({v_wc[L"inner"_k].invoke(L"map"_k, {formula([&](Arguments args138) mutable -> V {
                    V v_p = args138[0];
                    return v_part({v_p, V(0), v_de});
                })})}).items());
                if(V(v_de > V(0.8))){
                    for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                        verifyBudget();
                        V v_tw = (V(0.5) + (V(0.5) * V(std::sin(((((v_env[L"ltb"_k] * V(5)) + (v_i * V(3))) + (v_k * V(2)))).number()))));
                        v_spray.invoke(L"push"_k, {list({(v_wc[L"top"_k][V(0)] + ((((v_k * V(0.12)) + V(0.06)) * v_w) * V(0.45))), ((v_wc[L"top"_k][V(1)] - (((v_k % V(2)) ? V(0.1) : V(0.2)) * v_hh)) - ((v_k * V(1.5)) * v_u)), ((V(1.2) + (V(1.2) * v_tw)) * v_u)})});
                    }
                }
            }
            v_strokes({v_env, v_crest, v_col, v_lw, (V(0.9) * v_o), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
            v_strokes({v_env, v_faces, v_col, v_lw, (V(0.9) * v_o), V(false), record({{L"cap"_k, L"round"_v}})});
            v_strokes({v_env, v_inner, v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.6) * v_o), V(false), record({{L"cap"_k, L"round"_v}})});
            v_dots({v_env, v_spray, v_ACC({v_env}), ((V(0.9) * v_o) * root[L"clamp"_k]({((v_de - V(0.8)) / V(0.2))}))});
            v_segs({v_env, list({list({(v_m * V(0.5)), (v_yb + (V(3) * v_u)), (v_W - (v_m * V(0.5))), (v_yb + (V(3) * v_u))})}), v_sc[L"sub"_k], maximum({V(1), (V(0.8) * v_u)}), ((V(0.5) * v_o) * v_de)});
            return {};
        })}
    }));
    (v_DEF.at(L"kasumi"_k) = record({
        {L"name"_k, L"霞"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"bars"_v},
        {L"draw"_k, formula([=](Arguments args139) mutable -> V {
            V v_env = args139[0];
            V v_bb = args139[1];
            V v_P = args139[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V item140 = v_env;
            V v_W = item140[L"W"_k];
            V v_H = item140[L"H"_k];
            V v_sc = item140[L"sc"_k];
            V v_ctx = item140[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_n = (V(2) + ((v_P[L"n"_k] | V(0)) % V(2)));
            V v_hb = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.046)), (V(28) * v_u), (V(58) * v_u)});
            V v_fill = v_sc[L"dim"_k];
            V v_line = v_ACC({v_env});
            V v_dk = v_dark({v_env});
            V v_fa = ((v_dk ? V(0.9) : V(0.75)) * v_o);
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_r = formula([=](Arguments args141) mutable -> V {
                    V v_i = args141[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_k, v_i});
                });
                V v_dir = (((v_k + (v_P[L"right"_k] ? V(1) : V(0))) % V(2)) ? V(1) : (-V(1)));
                V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_k * V(0.12))) / V(0.8))})});
                V v_Lm = (v_W * (V(0.34) + (v_r({V(1)}) * V(0.22))));
                V v_yc = ((v_H * ((v_k + V(0.5)) / v_n)) + (((v_r({V(2)}) - V(0.5)) * v_H) * V(0.16)));
                V v_xc = (((v_W * (V(0.5) + (v_dir * (V(0.2) + (v_r({V(3)}) * V(0.18)))))) + (((v_dir * (V(1) - v_e)) * v_W) * V(0.25))) + (((v_dir * v_env[L"ltb"_k]) * V(7)) * v_u));
                V v_Lu = (v_Lm * (V(0.45) + (v_r({V(4)}) * V(0.2))));
                V v_xu = (v_xc + (((V(v_r({V(5)}) < V(0.5)) ? (-V(1)) : V(1)) * v_Lm) * V(0.22)));
                V v_hu = (v_hb * V(0.8));
                V v_Ld = (v_Lm * (V(0.3) + (v_r({V(6)}) * V(0.2))));
                V v_xd = (v_xc - ((v_xu - v_xc) * V(0.8)));
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = (v_fa * v_e));
                (v_ctx.at(L"fillStyle"_k) = v_fill);
                v_ctx.invoke(L"beginPath"_k);
                v_rrPath({v_ctx, (v_xc - (v_Lm / V(2))), (v_yc - (v_hb / V(2))), v_Lm, v_hb, (v_hb / V(2))});
                v_rrPath({v_ctx, (v_xu - (v_Lu / V(2))), (((v_yc - (v_hb / V(2))) - v_hu) + V(1)), v_Lu, (v_hu + V(2)), (v_hu / V(2))});
                if(V(v_r({V(7)}) < V(0.6))){
                    v_rrPath({v_ctx, (v_xd - (v_Ld / V(2))), ((v_yc + (v_hb / V(2))) - V(1)), v_Ld, ((v_hu * V(0.85)) + V(2)), (v_hu * V(0.42))});
                }
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
                V v_lw = maximum({V(1), (V(1.2) * v_u)});
                V v_la = ((V(0.75) * v_o) * v_e);
                V v_tl = list({list({((v_xu - (v_Lu / V(2))) + (v_hu / V(2))), (((v_yc - (v_hb / V(2))) - v_hu) + V(1))}), list({((v_xu + (v_Lu / V(2))) - (v_hu / V(2))), (((v_yc - (v_hb / V(2))) - v_hu) + V(1))})});
                v_stroke({v_env, v_part({v_tl, V(0), v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.3)) - (v_k * V(0.12))) / V(0.6))})})}), v_line, v_lw, v_la});
                v_stroke({v_env, v_part({list({list({((v_xc + (v_Lm / V(2))) - (v_hb / V(2))), (v_yc + (v_hb / V(2)))}), list({((v_xc - (v_Lm / V(2))) + (v_hb / V(2))), (v_yc + (v_hb / V(2)))})}), V(0), v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.4)) - (v_k * V(0.12))) / V(0.6))})})}), v_line, v_lw, (v_la * V(0.7))});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"hexGrid"_k) = record({
        {L"name"_k, L"六角格子"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"grid"_v},
        {L"draw"_k, formula([=](Arguments args142) mutable -> V {
            V v_env = args142[0];
            V v_bb0 = args142[1];
            V v_P = args142[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item143 = v_env;
            V v_sc = item143[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_rc = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.021)), (V(13) * v_u), (V(24) * v_u)});
            V v_cols = ((V(5) + (v_P[L"n"_k] | V(0))) + (v_P[L"big"_k] ? V(1) : V(0)));
            V v_rows = (V(3) + ((v_P[L"v"_k] | V(0)) % V(2)));
            V v_dx = (v_rc * V(1.5));
            V v_dy = (v_rc * V(std::sqrt((V(3)).number())));
            V v_fs = (v_FS({v_env}) * V(0.72));
            V v_w = (((v_cols - V(1)) * v_dx) + (v_rc * V(2)));
            V v_h = (((v_rows * v_dy) + (v_dy / V(2))) + (v_fs * V(1.8)));
            V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_P, (V(24) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_x0 = (v_sp[L"x"_k] + v_rc);
            V v_y0 = ((v_sp[L"y"_k] + (v_fs * V(1.8))) + (v_dy / V(2)));
            V v_seedC = list({V(std::floor(((v_P[L"r"_k] * v_cols)).number())), V(std::floor(((root[L"r"_k]({v_P[L"seed"_k], V(2)}) * v_rows)).number()))});
            V v_scan = (((((v_env[L"ltb"_k] * V(0.45)) + v_P[L"r"_k]) % V(1.4)) * (v_w + (V(40) * v_u))) - (V(20) * v_u));
            V v_outl = list({});
            V v_hot = list({});
            V v_lit = list({});
            V v_litA = list({});
            V v_nl = (V(3) + (v_P[L"n"_k] | V(0)));
            V v_tick = V(std::floor(((v_env[L"ltb"_k] * V(2.5))).number()));
            V v_litSet = collection(V{});
            for(V v_k = V(0); V(v_k < v_nl); (v_k++)){
                verifyBudget();
                v_litSet.invoke(L"add"_k, {(root[L"h"_k]({v_P[L"seed"_k], v_tick, v_k}) % (v_cols * v_rows))});
            }
            for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                verifyBudget();
                for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                    verifyBudget();
                    V v_cx = (v_x0 + (v_i * v_dx));
                    V v_cy = ((v_y0 + (v_j * v_dy)) + ((v_i % V(2)) ? (v_dy / V(2)) : V(0)));
                    V v_d = V(std::hypot(((v_i - v_seedC[V(0)])).number(), ((v_j - v_seedC[V(1)])).number()));
                    V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_d * V(0.045))) / V(0.3))}), V(1.6)});
                    if(V(v_q <= V(0))){
                        continue;
                    }
                    V v_rr = ((v_rc * V(0.88)) * v_q);
                    V v_hx = list({});
                    for(V v_k = V(0); V(v_k <= V(6)); (v_k++)){
                        verifyBudget();
                        V v_an = ((v_k * V(60)) * v_DEG);
                        v_hx.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_an).number())) * v_rr)), (v_cy + (V(std::sin((v_an).number())) * v_rr))})});
                    }
                    V v_near = V(V(std::abs((((v_cx - v_sp[L"x"_k]) - v_scan)).number())) < (v_rc * V(1.2)));
                    (v_near ? v_hot : v_outl).invoke(L"push"_k, {v_hx});
                    if(([&](V t)->V{return bool(t) ? V(v_env[L"lt"_k] > V(0.5)) : t;})(v_litSet.invoke(L"has"_k, {((v_i * v_rows) + v_j)}))){
                        (V(root[L"r"_k]({v_P[L"seed"_k], v_i, v_j, V(4)}) < V(0.5)) ? v_lit : v_litA).invoke(L"push"_k, {v_hx.invoke(L"map"_k, {formula([&](Arguments args144) mutable -> V {
                            V item145 = args144[0];
                            V v_px = item145[0u];
                            V v_py = item145[1u];
                            return list({(v_cx + ((v_px - v_cx) * V(0.62))), (v_cy + ((v_py - v_cy) * V(0.62)))});
                        })})});
                    }
                }
            }
            V v_lw = maximum({V(1), v_u});
            v_strokes({v_env, v_outl, v_sc[L"sub"_k], v_lw, (V(0.6) * v_a)});
            v_strokes({v_env, v_hot, v_sc[L"fg"_k], (v_lw * V(1.3)), (V(0.95) * v_a)});
            v_polys({v_env, v_lit, v_sc[L"fg"_k], (V(0.5) * v_a)});
            v_polys({v_env, v_litA, v_ACC({v_env}), (V(0.9) * v_a)});
            V v_le = v_inE({v_env, V(0.3), V(0.35)});
            v_label({v_env, (L"SECTOR "_v + string(v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))}))), v_sp[L"x"_k], (v_sp[L"y"_k] + (v_fs * V(0.5))), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_a * v_le)}, {L"track"_k, V(0.2)}})});
            v_label({v_env, (L""_v + string(v_pad2({v_litSet[L"size"_k]})) + L"/"_v + string((v_cols * v_rows))), (v_sp[L"x"_k] + v_w), (v_sp[L"y"_k] + (v_fs * V(0.5))), record({{L"size"_k, v_fs}, {L"align"_k, L"right"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * v_le)}})});
            v_segs({v_env, list({list({v_sp[L"x"_k], (v_sp[L"y"_k] + (v_fs * V(1.15))), (v_sp[L"x"_k] + (v_w * v_le)), (v_sp[L"y"_k] + (v_fs * V(1.15)))})}), v_sc[L"sub"_k], v_lw, (V(0.5) * v_a)});
            return {};
        })}
    }));
    (v_DEF.at(L"spectrumRing"_k) = record({
        {L"name"_k, L"円形スペクトラム"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"waveform"_v},
        {L"draw"_k, formula([=](Arguments args146) mutable -> V {
            V v_env = args146[0];
            V v_bb0 = args146[1];
            V v_P = args146[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item147 = v_env;
            V v_sc = item147[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R0 = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.052)), (V(34) * v_u), (V(66) * v_u)});
            V v_Lm = (v_R0 * V(0.95));
            V v_sp = v_spot({v_env, v_bb, ((v_R0 + v_Lm) * V(2.1)), ((v_R0 + v_Lm) * V(2.1)), v_P, (V(18) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_cx = v_sp[L"cx"_k];
            V v_cy = v_sp[L"cy"_k];
            V v_N = V(60);
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_en = (V((v_env[L"energy"_k]).present()) ? (V(0.35) + (v_env[L"energy"_k] * V(1.1))) : V(1));
            V v_beat = (v_env[L"beat"_k] ? V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(6))).number())) : (V(0.5) + (V(0.5) * V(std::sin(((v_env[L"ltb"_k] * V(7))).number())))));
            V v_rot = (((v_P[L"r"_k] * V(360)) + (v_env[L"ltb"_k] * V(6))) * v_DEG);
            V v_bars = list({});
            V v_hot = list({});
            V v_peaks = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                if(V((v_i / v_N) > v_e)){
                    break;
                }
                V v_k = (V(v_i < (v_N / V(2))) ? v_i : ((v_N - V(1)) - v_i));
                V v_f = (v_k / (v_N / V(2)));
                V v_v = root[L"clamp"_k]({((((V(0.55) + (V(0.45) * root[L"noise1"_k]({((v_k * V(0.5)) + (v_env[L"ltb"_k] * V(5.5))), v_P[L"seed"_k]}))) * (V(1) - (v_f * V(0.55)))) * v_en) * (V(0.75) + (V(0.35) * v_beat)))});
                V v_an = (v_rot + ((v_i / v_N) * v_TAU));
                V v_c = V(std::cos((v_an).number()));
                V v_s = V(std::sin((v_an).number()));
                V v_L = ((v_Lm * v_v) * v_e);
                V v_r1 = ((v_R0 + (V(3) * v_u)) + v_L);
                (V(v_v > V(0.78)) ? v_hot : v_bars).invoke(L"push"_k, {list({(v_cx + (v_c * (v_R0 + (V(3) * v_u)))), (v_cy + (v_s * (v_R0 + (V(3) * v_u)))), (v_cx + (v_c * v_r1)), (v_cy + (v_s * v_r1))})});
                V v_pk = (((v_R0 + (V(3) * v_u)) + ((v_Lm * root[L"clamp"_k]({(V(0.25) + (((V(0.7) * (V(0.55) + (V(0.45) * root[L"noise1"_k]({((v_k * V(0.5)) + ((v_env[L"ltb"_k] - V(0.25)) * V(5.5))), v_P[L"seed"_k]})))) * (V(1) - (v_f * V(0.55)))) * v_en))})) * v_e)) + (V(5) * v_u));
                if(V((v_i % V(2)) == V(0))){
                    v_peaks.invoke(L"push"_k, {list({(v_cx + (v_c * maximum({v_pk, (v_r1 + (V(4) * v_u))}))), (v_cy + (v_s * maximum({v_pk, (v_r1 + (V(4) * v_u))}))), (V(1.3) * v_u)})});
                }
            }
            V v_bl = maximum({V(1.4), minimum({(V(3.2) * v_u), (((v_TAU * v_R0) / v_N) * V(0.55))})});
            v_segs({v_env, v_bars, v_sc[L"fg"_k], v_bl, (V(0.85) * v_a)});
            v_segs({v_env, v_hot, v_ACC({v_env}), v_bl, v_a});
            v_dots({v_env, v_peaks, v_sc[L"sub"_k], (V(0.8) * v_a)});
            v_env.invoke(L"arc"_k, {v_cx, v_cy, v_R0, (-V(90)), ((-V(90)) + (V(360) * v_e)), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.7) * v_a), V(false)});
            v_env.invoke(L"arc"_k, {v_cx, v_cy, (v_R0 * V(0.72)), V(90), (V(90) + (V(360) * v_inE({v_env, V(0.5), V(0.15)}))), v_sc[L"sub"_k], maximum({V(1), (V(0.8) * v_u)}), (V(0.4) * v_a), V(false)});
            V v_fs = (v_R0 * V(0.42));
            v_label({v_env, v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))}), v_cx, (v_cy - (v_fs * V(0.1))), record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.3)}))}, {L"track"_k, V(0.04)}})});
            v_label({v_env, L"Hz"_v, v_cx, (v_cy + (v_fs * V(0.75))), record({{L"size"_k, (v_fs * V(0.42))}, {L"align"_k, L"center"_v}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.4)}))}, {L"track"_k, V(0.2)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"dataColumns"_k) = record({
        {L"name"_k, L"データ列"_v},
        {L"tags"_k, list({L"glitch"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"barcode"_v},
        {L"draw"_k, formula([=](Arguments args148) mutable -> V {
            V v_env = args148[0];
            V v_bb0 = args148[1];
            V v_P = args148[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item149 = v_env;
            V v_sc = item149[L"sc"_k];
            V v_ctx = item149[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fs = (v_FS({v_env}) * V(0.9));
            V v_rh = (v_fs * V(1.55));
            V v_nR = (V(6) + (v_P[L"n"_k] | V(0)));
            V v_font = v_monoF({v_env});
            V v_chars = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k]))}).invoke(L"filter"_k, {formula([&](Arguments args150) mutable -> V {
                V v_c = args150[0];
                return v_c.invoke(L"trim"_k);
            })});
            V v_sample = L"0x0000  00 00 00 00  U+0000"_v;
            V v_w = (v_textW({v_sample, v_font, v_fs, V(0.06)}) + (V(22) * v_u));
            V v_hwin = (v_nR * v_rh);
            V v_h = (v_hwin + (v_fs * V(2.2)));
            V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_P, (V(24) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_x0 = (v_sp[L"x"_k] + (V(14) * v_u));
            V v_yTop = (v_sp[L"y"_k] + (v_fs * V(2.2)));
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_vis = (v_hwin * v_e);
            V v_hex = formula([=](Arguments args151) mutable -> V {
                V v_n = args151[0];
                V v_k = args151[1];
                return shift(v_n, V(0)).invoke(L"toString"_k, {V(16)}).invoke(L"toUpperCase"_k).invoke(L"padStart"_k, {v_k, L"0"_v}).invoke(L"slice"_k, {(-v_k)});
            });
            v_label({v_env, L"MEM"_v, v_sp[L"x"_k], (v_sp[L"y"_k] + (v_fs * V(0.6))), record({{L"size"_k, v_fs}, {L"color"_k, v_ACC({v_env})}, {L"alpha"_k, (v_a * v_e)}, {L"track"_k, V(0.2)}})});
            v_label({v_env, (L"LYRIC_"_v + string(v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))}))), (v_sp[L"x"_k] + v_w), (v_sp[L"y"_k] + (v_fs * V(0.6))), record({{L"size"_k, v_fs}, {L"align"_k, L"right"_v}, {L"alpha"_k, (v_a * v_e)}, {L"track"_k, V(0.1)}})});
            v_segs({v_env, list({list({v_sp[L"x"_k], (v_sp[L"y"_k] + (v_fs * V(1.4))), (v_sp[L"x"_k] + (v_w * v_e)), (v_sp[L"y"_k] + (v_fs * V(1.4)))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.7) * v_a)});
            v_segs({v_env, list({list({v_sp[L"x"_k], v_yTop, v_sp[L"x"_k], (v_yTop + v_vis)})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.5) * v_a)});
            V v_speed = V(2.6);
            V v_off = (v_env[L"ltb"_k] * v_speed);
            V v_base = V(std::floor((v_off).number()));
            V v_frac = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_off - v_base) * V(2.5))})});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(v_sp[L"x"_k] - (V(2) * v_u)), v_yTop, (v_w + (V(4) * v_u)), v_vis});
            v_ctx.invoke(L"clip"_k);
            for(V v_k = (-V(1)); V(v_k <= v_nR); (v_k++)){
                verifyBudget();
                V v_n = (v_base + v_k);
                V v_y = ((v_yTop + (((v_k + V(1)) - v_frac) * v_rh)) - (v_rh * V(0.5)));
                if(([&](V t)->V{return bool(t) ? t : V(v_y > ((v_yTop + v_vis) + v_rh));})(V(v_y < (v_yTop - v_rh)))){
                    continue;
                }
                V v_bytes = list({V(0), V(1), V(2), V(3)}).invoke(L"map"_k, {formula([&](Arguments args152) mutable -> V {
                    V v_j = args152[0];
                    return v_hex({root[L"h"_k]({v_P[L"seed"_k], v_n, v_j}), V(2)});
                })}).invoke(L"join"_k, {L" "_v});
                V v_ch = (v_chars[L"length"_k] ? v_chars[(((v_n % v_chars[L"length"_k]) + v_chars[L"length"_k]) % v_chars[L"length"_k])] : L"A"_v);
                V v_txt = (L"0x"_v + string(v_hex({(((root[L"h"_k]({v_P[L"seed"_k], V(7)}) & V(255)) << V(8)) + (v_n * V(16))), V(4)})) + L"  "_v + string(v_bytes) + L"  U+"_v + string(v_hex({v_ch.invoke(L"codePointAt"_k, {V(0)}), V(4)})));
                V v_newest = V(v_k == (v_nR - V(1)));
                V v_age = (((v_nR - V(1)) - v_k) / v_nR);
                v_label({v_env, v_txt, v_x0, v_y, record({{L"size"_k, v_fs}, {L"font"_k, v_font}, {L"color"_k, (v_newest ? v_sc[L"fg"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, (v_a * (v_newest ? V(1) : (V(0.3) + (V(0.6) * (V(1) - v_age)))))}, {L"track"_k, V(0.06)}})});
                if(v_newest){
                    v_polys({v_env, list({list({list({(v_sp[L"x"_k] + (V(3) * v_u)), (v_y - (V(4) * v_u))}), list({(v_sp[L"x"_k] + (V(9) * v_u)), v_y}), list({(v_sp[L"x"_k] + (V(3) * v_u)), (v_y + (V(4) * v_u))})})}), v_ACC({v_env}), v_a});
                }
            }
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    }));
    (v_DEF.at(L"spinner"_k) = record({
        {L"name"_k, L"読み込み"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"rings"_v},
        {L"draw"_k, formula([=](Arguments args153) mutable -> V {
            V v_env = args153[0];
            V v_bb0 = args153[1];
            V v_P = args153[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item154 = v_env;
            V v_sc = item154[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.036)), (V(22) * v_u), (V(44) * v_u)});
            V v_fs = (v_FS({v_env}) * V(0.95));
            V v_font = v_monoF({v_env});
            V v_tw = v_textW({L"LOADING..."_v, v_font, v_fs, V(0.16)});
            V v_w = (((v_R * V(2)) + (V(14) * v_u)) + v_tw);
            V v_h = ((v_R * V(2)) + (V(4) * v_u));
            V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_P, (V(22) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_left = ([&](V t)->V{return bool(t) ? t : V(!v_sp[L"ok"_k]);})(V(v_sp[L"cx"_k] < (v_env[L"W"_k] / V(2))));
            V v_cx = (v_left ? (v_sp[L"x"_k] + v_R) : ((v_sp[L"x"_k] + v_w) - v_R));
            V v_cy = v_sp[L"cy"_k];
            V v_tDone = root[L"clamp"_k]({(v_env[L"cut"_k][L"dur"_k] * V(0.55)), V(0.9), V(2.4)});
            V v_done = root[L"clamp"_k]({((v_env[L"lt"_k] - v_tDone) / V(0.35))});
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.35))}), V(1.6)});
            V v_v = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_lw = maximum({V(1.4), (V(2.2) * v_u)});
            V v_ac = v_ACC({v_env});
            V v_sa = (v_a * (V(1) - v_done));
            if(V(v_sa > V(0.01))){
                if(V(v_v == V(0))){
                    V v_st = V(std::floor(((v_env[L"ltb"_k] * V(12))).number()));
                    V v_list = list({list({}), list({}), list({})});
                    for(V v_i = V(0); V(v_i < V(12)); (v_i++)){
                        verifyBudget();
                        V v_k = ((((v_st - v_i) % V(12)) + V(12)) % V(12));
                        V v_an = ((v_i * V(30)) * v_DEG);
                        v_list[(V(v_k < V(2)) ? V(0) : (V(v_k < V(6)) ? V(1) : V(2)))].invoke(L"push"_k, {list({(v_cx + (((V(std::cos((v_an).number())) * v_R) * V(0.5)) * v_e)), (v_cy + (((V(std::sin((v_an).number())) * v_R) * V(0.5)) * v_e)), (v_cx + ((V(std::cos((v_an).number())) * v_R) * v_e)), (v_cy + ((V(std::sin((v_an).number())) * v_R) * v_e))})});
                    }
                    v_segs({v_env, v_list[V(0)], v_sc[L"fg"_k], v_lw, v_sa, V(false), L"round"_v});
                    v_segs({v_env, v_list[V(1)], v_sc[L"fg"_k], v_lw, (V(0.5) * v_sa), V(false), L"round"_v});
                    v_segs({v_env, v_list[V(2)], v_sc[L"fg"_k], v_lw, (V(0.18) * v_sa), V(false), L"round"_v});
                }else{
                    if(V(v_v == V(1))){
                        V v_a1 = (v_env[L"ltb"_k] * V(300));
                        V v_a2 = ((-v_env[L"ltb"_k]) * V(200));
                        V v_sw = (V(90) + (V(60) * V(std::sin(((v_env[L"ltb"_k] * V(4))).number()))));
                        v_env.invoke(L"arc"_k, {v_cx, v_cy, (v_R * v_e), v_a1, (v_a1 + v_sw), v_sc[L"fg"_k], v_lw, v_sa, V(false)});
                        v_env.invoke(L"arc"_k, {v_cx, v_cy, ((v_R * V(0.62)) * v_e), v_a2, (v_a2 + (v_sw * V(0.8))), v_ac, v_lw, v_sa, V(false)});
                        v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R * v_e), V(nullptr), v_sc[L"sub"_k], maximum({V(1), (V(0.8) * v_u)}), (V(0.25) * v_sa), V(false)});
                    }else{
                        V v_d = list({});
                        for(V v_i = V(0); V(v_i < V(8)); (v_i++)){
                            verifyBudget();
                            V v_an = (((v_env[L"ltb"_k] * V(280)) - (v_i * V(26))) * v_DEG);
                            v_d.invoke(L"push"_k, {list({(v_cx + (((V(std::cos((v_an).number())) * v_R) * V(0.8)) * v_e)), (v_cy + (((V(std::sin((v_an).number())) * v_R) * V(0.8)) * v_e)), (((V(3.4) - (v_i * V(0.35))) * v_u) * v_e)})});
                        }
                        v_dots({v_env, v_d.invoke(L"slice"_k, {V(0), V(1)}), v_ac, v_sa});
                        v_dots({v_env, v_d.invoke(L"slice"_k, {V(1)}), v_sc[L"fg"_k], (V(0.7) * v_sa)});
                    }
                }
            }
            if(V(v_done > V(0))){
                V v_de = v_E[L"outCubic"_k]({v_done});
                v_env.invoke(L"arc"_k, {v_cx, v_cy, v_R, (-V(90)), ((-V(90)) + (V(360) * v_de)), v_ac, v_lw, v_a, V(false)});
                V v_ck = list({list({(v_cx - (v_R * V(0.42))), (v_cy + (v_R * V(0.02)))}), list({(v_cx - (v_R * V(0.1))), (v_cy + (v_R * V(0.32)))}), list({(v_cx + (v_R * V(0.45))), (v_cy - (v_R * V(0.3)))})});
                v_stroke({v_env, v_part({v_ck, V(0), v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - v_tDone) - V(0.15)) / V(0.3))})})}), v_ac, v_lw, v_a, V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
            }
            V v_dotsN = (V(std::floor(((v_env[L"ltb"_k] * V(3))).number())) % V(4));
            V v_txt = (V(v_done > V(0.5)) ? L"COMPLETE"_v : (L"LOADING"_v + L"."_v.invoke(L"repeat"_k, {v_dotsN})));
            V v_lx = (v_left ? ((v_cx + v_R) + (V(12) * v_u)) : (((v_cx - v_R) - (V(12) * v_u)) - v_tw));
            v_label({v_env, v_txt, v_lx, (v_cy - (v_fs * V(0.35))), record({{L"size"_k, v_fs}, {L"font"_k, v_font}, {L"color"_k, (V(v_done > V(0.5)) ? v_ac : v_sc[L"fg"_k])}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.1)}))}, {L"track"_k, V(0.16)}})});
            V v_pr = (V(v_done > V(0)) ? V(100) : minimum({V(99), V(std::floor(((V(100) * (V(1) - V(std::exp(((((-v_env[L"lt"_k]) / v_tDone) * V(2.2))).number()))))).number()))}));
            v_label({v_env, (L""_v + string(v_pad2({v_pr, V(3)})) + L"%  "_v + string(((v_env[L"lt"_k] * V(1000)) | V(0)).invoke(L"toString"_k).invoke(L"padStart"_k, {V(5), L"0"_v})) + L"ms"_v), v_lx, (v_cy + (v_fs * V(0.75))), record({{L"size"_k, (v_fs * V(0.72))}, {L"font"_k, v_font}, {L"alpha"_k, ((v_a * V(0.8)) * v_inE({v_env, V(0.3), V(0.2)}))}, {L"track"_k, V(0.1)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"headingTape"_k) = record({
        {L"name"_k, L"方位テープ"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"grid"_v},
        {L"draw"_k, formula([=](Arguments args155) mutable -> V {
            V v_env = args155[0];
            V v_bb0 = args155[1];
            V v_P = args155[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item156 = v_env;
            V v_W = item156[L"W"_k];
            V v_H = item156[L"H"_k];
            V v_sc = item156[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fs = (v_FS({v_env}) * V(0.85));
            V v_font = v_monoF({v_env});
            V v_gap = (V(22) * v_u);
            V v_ht = (((v_fs * V(1.4)) + (V(16) * v_u)) + (v_fs * V(2.2)));
            V v_aboveRoom = ((v_bb[L"y0"_k] - v_gap) - (v_m * V(0.6)));
            V v_belowRoom = (((v_H - (v_m * V(0.6))) - v_bb[L"y1"_k]) - v_gap);
            V v_above = V(!v_P[L"low"_k]);
            if(([&](V t)->V{return bool(t) ? V((v_above ? v_belowRoom : v_aboveRoom) > (v_above ? v_aboveRoom : v_belowRoom)) : t;})(V((v_above ? v_aboveRoom : v_belowRoom) < v_ht))){
                (v_above = V(!v_above));
            }
            V v_room = (v_above ? v_aboveRoom : v_belowRoom);
            V v_compact = V(v_room < v_ht);
            if(v_compact){
                (v_ht = ((v_fs * V(1.4)) + (V(18) * v_u)));
            }
            V v_yT = (v_above ? maximum({(v_m * V(0.6)), (((v_bb[L"y0"_k] - v_gap) - v_ht) - maximum({V(0), ((v_room - v_ht) * V(0.35))}))}) : ((v_bb[L"y1"_k] + v_gap) + maximum({V(0), ((v_room - v_ht) * V(0.35))})));
            V v_a = (v_o * (V(v_room >= (v_ht * V(0.8))) ? V(1) : V(0.35)));
            V v_Wt = minimum({(v_W * V(0.56)), (V(620) * v_u), (v_W - (V(2) * v_m))});
            V v_cx = root[L"clamp"_k]({((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)), (v_m + (v_Wt / V(2))), ((v_W - v_m) - (v_Wt / V(2)))});
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.55))})}) * (V(1) - (V(0.7) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_half = ((v_Wt / V(2)) * v_e);
            V v_hdg = ((((((v_P[L"r"_k] * V(360)) + ((v_env[L"ltb"_k] * V(7)) * (v_P[L"right"_k] ? V(1) : (-V(1))))) + (V(18) * V(std::sin((((v_env[L"ltb"_k] * V(0.6)) + (v_P[L"r"_k] * V(5)))).number())))) % V(360)) + V(360)) % V(360));
            V v_k = (v_Wt / V(100));
            V v_base = ((v_yT + (v_fs * V(1.4))) + (V(14) * v_u));
            V v_lw = maximum({V(1), v_u});
            V v_buckets = list({list({}), list({}), list({})});
            V v_d0 = (V(std::ceil((((v_hdg - V(50)) / V(5))).number())) * V(5));
            for(V v_d = v_d0; V(v_d <= (v_hdg + V(50))); (v_d += V(5))){
                verifyBudget();
                V v_x = (v_cx + ((v_d - v_hdg) * v_k));
                if(V(V(std::abs(((v_x - v_cx)).number())) > v_half)){
                    continue;
                }
                V v_f = (V(std::abs(((v_x - v_cx)).number())) / (v_Wt / V(2)));
                V v_b = (V(v_f < V(0.5)) ? V(0) : (V(v_f < V(0.8)) ? V(1) : V(2)));
                V v_L = ((V((v_d % V(15)) == V(0)) ? V(12) : V(6)) * v_u);
                v_buckets[v_b].invoke(L"push"_k, {list({v_x, v_base, v_x, (v_base - v_L)})});
                if(([&](V t)->V{return bool(t) ? V(v_f < V(0.92)) : t;})(V((v_d % V(15)) == V(0)))){
                    V v_dd = (((v_d % V(360)) + V(360)) % V(360));
                    V v_lab = ([&](V t)->V{return bool(t) ? t : v_pad2({v_dd, V(3)});})(record({{L"0"_k, L"N"_v}, {L"90"_k, L"E"_v}, {L"180"_k, L"S"_v}, {L"270"_k, L"W"_v}})[v_dd]);
                    v_label({v_env, v_lab, v_x, ((v_base - (V(12) * v_u)) - (v_fs * V(0.75))), record({{L"size"_k, v_fs}, {L"font"_k, v_font}, {L"align"_k, L"center"_v}, {L"color"_k, (V(v_lab[L"length"_k] == V(1)) ? v_ACC({v_env}) : v_sc[L"sub"_k])}, {L"alpha"_k, ((v_a * (V(1) - v_f)) * V(1.2))}, {L"track"_k, V(0.04)}})});
                }
            }
            v_buckets.invoke(L"forEach"_k, {formula([&](Arguments args157) mutable -> V {
                V v_l = args157[0];
                V v_b = args157[1];
                return v_segs({v_env, v_l, v_sc[L"fg"_k], v_lw, (v_a * list({V(0.9), V(0.55), V(0.22)})[v_b])});
            })});
            v_segs({v_env, list({list({(v_cx - v_half), v_base, (v_cx + v_half), v_base})}), v_sc[L"sub"_k], v_lw, (V(0.6) * v_a)});
            V v_pw = (V(6) * v_u);
            V v_py = (v_base + (V(3) * v_u));
            v_polys({v_env, list({list({list({v_cx, v_py}), list({(v_cx - v_pw), (v_py + (v_pw * V(1.3)))}), list({(v_cx + v_pw), (v_py + (v_pw * V(1.3)))})})}), v_ACC({v_env}), v_a});
            V v_txt = (L""_v + string(v_pad2({v_hdg, V(3)})) + L"°"_v);
            V v_tw = (v_textW({v_txt, v_font, (v_fs * V(1.1)), V(0.08)}) + (V(14) * v_u));
            V v_bh0 = (v_fs * V(1.6));
            V v_bx = (v_compact ? ((v_cx + v_half) + (V(12) * v_u)) : (v_cx - (v_tw / V(2))));
            V v_by = (v_compact ? ((v_base - (V(6) * v_u)) - (v_bh0 / V(2))) : ((v_py + (v_pw * V(1.3))) + (V(4) * v_u)));
            V v_be = v_inE({v_env, V(0.3), V(0.25)});
            v_rrStroke({v_env, v_bx, v_by, v_tw, (v_bh0 * v_be), (V(2) * v_u), v_sc[L"fg"_k], v_lw, v_a});
            if(V(v_be > V(0.6))){
                v_label({v_env, v_txt, (v_bx + (v_tw / V(2))), (v_by + (v_bh0 / V(2))), record({{L"size"_k, (v_fs * V(1.1))}, {L"font"_k, v_font}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * root[L"clamp"_k]({((v_be - V(0.6)) / V(0.4))}))}, {L"track"_k, V(0.08)}})});
            }
            v_label({v_env, L"HDG"_v, (v_compact ? ((v_cx - v_half) - (V(10) * v_u)) : (v_bx - (V(8) * v_u))), (v_by + (v_bh0 / V(2))), record({{L"size"_k, (v_fs * V(0.72))}, {L"font"_k, v_font}, {L"align"_k, L"right"_v}, {L"alpha"_k, (v_a * v_be)}, {L"track"_k, V(0.2)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"glyphLock"_k) = record({
        {L"name"_k, L"文字ロック"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"brackets"_v},
        {L"draw"_k, formula([=](Arguments args158) mutable -> V {
            V v_env = args158[0];
            V v_bb0 = args158[1];
            V v_P = args158[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item159 = v_env;
            V v_W = item159[L"W"_k];
            V v_H = item159[L"H"_k];
            V v_sc = item159[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_gl = v_glyphLines({v_bb});
            V v_vert = v_gl[L"vert"_k];
            V v_A;
            V v_B;
            if(v_gl[L"lines"_k][L"length"_k]){
                (v_A = v_gl[L"lines"_k][V(0)][L"g"_k]);
                (v_B = v_gl[L"lines"_k][(v_gl[L"lines"_k][L"length"_k] - V(1))][L"g"_k]);
            }else{
                V v_n = maximum({V(1), minimum({V(12), ([&](V t)->V{return bool(t) ? t : V(1);})(root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})}))})});
                V v_list = list({});
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    v_list.invoke(L"push"_k, {(v_vert ? record({{L"x0"_k, v_bb[L"x0"_k]}, {L"x1"_k, v_bb[L"x1"_k]}, {L"y0"_k, root[L"lerp"_k]({v_bb[L"y0"_k], v_bb[L"y1"_k], (v_i / v_n)})}, {L"y1"_k, root[L"lerp"_k]({v_bb[L"y0"_k], v_bb[L"y1"_k], ((v_i + V(1)) / v_n)})}}) : record({{L"x0"_k, root[L"lerp"_k]({v_bb[L"x0"_k], v_bb[L"x1"_k], (v_i / v_n)})}, {L"x1"_k, root[L"lerp"_k]({v_bb[L"x0"_k], v_bb[L"x1"_k], ((v_i + V(1)) / v_n)})}, {L"y0"_k, v_bb[L"y0"_k]}, {L"y1"_k, v_bb[L"y1"_k]}}))});
                }
                (v_A = (v_B = v_list));
            }
            V v_pad = ((V(12) * v_u) + ((v_vert ? v_bw({v_bb}) : v_bh({v_bb})) * V(0.07)));
            V v_lw = maximum({V(1.2), (V(1.9) * v_u)});
            V v_ac = v_ACC({v_env});
            V v_hop = V(0.34);
            V v_t = maximum({V(0), (v_env[L"lt"_k] - V(0.15))});
            V v_k = V(std::floor(((v_t / v_hop)).number()));
            V v_f = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_t - (v_k * v_hop)) / V(0.16))})});
            V v_idx = formula([=](Arguments args160) mutable -> V {
                V v_i = args160[0];
                V v_L = args160[1];
                return ((((v_i + (root[L"h"_k]({v_P[L"seed"_k], V(1)}) % V(3))) % v_L[L"length"_k]) + v_L[L"length"_k]) % v_L[L"length"_k]);
            });
            V v_lerpBox = formula([=](Arguments args161) mutable -> V {
                V v_L = args161[0];
                V v_i = args161[1];
                V v_a = v_L[v_idx({(v_i - V(1)), v_L})];
                V v_b = v_L[v_idx({v_i, v_L})];
                return (V(v_k == V(0)) ? v_b : record({{L"x0"_k, root[L"lerp"_k]({v_a[L"x0"_k], v_b[L"x0"_k], v_f})}, {L"x1"_k, root[L"lerp"_k]({v_a[L"x1"_k], v_b[L"x1"_k], v_f})}, {L"y0"_k, root[L"lerp"_k]({v_a[L"y0"_k], v_b[L"y0"_k], v_f})}, {L"y1"_k, root[L"lerp"_k]({v_a[L"y1"_k], v_b[L"y1"_k], v_f})}}));
            });
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.3))})});
            V v_tk = list({});
            V v_nVis = minimum({v_A[L"length"_k], (v_k + V(1))});
            for(V v_j = V(0); V(v_j < v_nVis); (v_j++)){
                verifyBudget();
                V v_g = v_A[v_idx({v_j, v_A})];
                if(v_vert){
                    v_tk.invoke(L"push"_k, {list({(v_bb[L"x1"_k] + (v_pad * V(0.45))), ((v_g[L"y0"_k] + v_g[L"y1"_k]) / V(2)), ((v_bb[L"x1"_k] + (v_pad * V(0.45))) + (V(5) * v_u)), ((v_g[L"y0"_k] + v_g[L"y1"_k]) / V(2))})});
                }else{
                    v_tk.invoke(L"push"_k, {list({((v_g[L"x0"_k] + v_g[L"x1"_k]) / V(2)), (v_bb[L"y0"_k] - (v_pad * V(0.45))), ((v_g[L"x0"_k] + v_g[L"x1"_k]) / V(2)), ((v_bb[L"y0"_k] - (v_pad * V(0.45))) - (V(5) * v_u))})});
                }
            }
            v_segs({v_env, v_tk, v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.6) * v_o)});
            V v_corners = formula([=](Arguments args162) mutable -> V {
                V v_g = args162[0];
                V v_side = args162[1];
                V v_s = (((V(1) - v_e) * V(10)) * v_u);
                V v_list = list({});
                if(V(!v_vert)){
                    V v_y = (V(v_side < V(0)) ? ((v_bb[L"y0"_k] - v_pad) - v_s) : ((v_bb[L"y1"_k] + v_pad) + v_s));
                    V v_dy = (V(v_side < V(0)) ? V(1) : (-V(1)));
                    V v_Lh = minimum({((v_g[L"x1"_k] - v_g[L"x0"_k]) * V(0.36)), (V(22) * v_u)});
                    V v_Lv = (v_pad * V(0.8));
                    V v_x0 = ((v_g[L"x0"_k] - (V(3) * v_u)) - v_s);
                    V v_x1 = ((v_g[L"x1"_k] + (V(3) * v_u)) + v_s);
                    v_list.invoke(L"push"_k, {list({list({v_x0, (v_y + (v_dy * v_Lv))}), list({v_x0, v_y}), list({(v_x0 + v_Lh), v_y})}), list({list({(v_x1 - v_Lh), v_y}), list({v_x1, v_y}), list({v_x1, (v_y + (v_dy * v_Lv))})})});
                }else{
                    V v_x = (V(v_side < V(0)) ? ((v_bb[L"x1"_k] + v_pad) + v_s) : ((v_bb[L"x0"_k] - v_pad) - v_s));
                    V v_dx = (V(v_side < V(0)) ? (-V(1)) : V(1));
                    V v_Lh = minimum({((v_g[L"y1"_k] - v_g[L"y0"_k]) * V(0.36)), (V(22) * v_u)});
                    V v_Lv = (v_pad * V(0.8));
                    V v_y0 = ((v_g[L"y0"_k] - (V(3) * v_u)) - v_s);
                    V v_y1 = ((v_g[L"y1"_k] + (V(3) * v_u)) + v_s);
                    v_list.invoke(L"push"_k, {list({list({(v_x + (v_dx * v_Lv)), v_y0}), list({v_x, v_y0}), list({v_x, (v_y0 + v_Lh)})}), list({list({v_x, (v_y1 - v_Lh)}), list({v_x, v_y1}), list({(v_x + (v_dx * v_Lv)), v_y1})})});
                }
                return v_list;
            });
            V v_ga = v_lerpBox({v_A, v_k});
            V v_gb = v_lerpBox({v_B, (v_k + V(2))});
            v_strokes({v_env, v_corners({v_ga, (-V(1))}), v_ac, v_lw, (v_o * v_e)});
            v_strokes({v_env, v_corners({v_gb, V(1)}), v_sc[L"fg"_k], v_lw, ((V(0.8) * v_o) * v_e)});
            V v_fs = (v_FS({v_env}) * V(0.9));
            V v_ch = ([&](V t)->V{return bool(t) ? t : L""_v;})(flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})})[v_idx({v_k, v_A})]);
            V v_txt = (L"TGT "_v + string(v_pad2({(v_idx({v_k, v_A}) + V(1))})) + L"/"_v + string(v_pad2({v_A[L"length"_k]})));
            V v_le = v_inE({v_env, V(0.25), V(0.2)});
            if(V(!v_vert)){
                V v_lx = root[L"clamp"_k]({((v_ga[L"x0"_k] + v_ga[L"x1"_k]) / V(2)), v_m, (v_W - v_m)});
                V v_up = V((((v_bb[L"y0"_k] - v_pad) - (V(14) * v_u)) - v_fs) > (v_m * V(0.4)));
                V v_ly = (v_up ? (((v_bb[L"y0"_k] - v_pad) - (V(10) * v_u)) - (v_fs * V(0.6))) : (((v_bb[L"y1"_k] + v_pad) + (V(14) * v_u)) + (v_fs * V(0.6))));
                v_segs({v_env, list({list({v_lx, (v_up ? ((v_bb[L"y0"_k] - v_pad) - (V(2) * v_u)) : ((v_bb[L"y1"_k] + v_pad) + (V(2) * v_u))), v_lx, (v_up ? (v_ly + (v_fs * V(0.6))) : (v_ly - (v_fs * V(0.6))))})}), v_ac, maximum({V(1), v_u}), (v_o * v_le)});
                v_label({v_env, v_txt, (v_lx + (V(6) * v_u)), v_ly, record({{L"size"_k, v_fs}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_o * v_le)}, {L"track"_k, V(0.12)}})});
                if(v_ch){
                    v_label({v_env, v_ch, (v_lx - (V(6) * v_u)), v_ly, record({{L"size"_k, (v_fs * V(1.1))}, {L"font"_k, v_bodyF({v_env})}, {L"align"_k, L"right"_v}, {L"color"_k, v_ac}, {L"alpha"_k, (v_o * v_le)}})});
                }
            }else{
                V v_ly = root[L"clamp"_k]({((v_ga[L"y0"_k] + v_ga[L"y1"_k]) / V(2)), v_m, (v_H - v_m)});
                V v_right = V((((v_bb[L"x1"_k] + v_pad) + (V(16) * v_u)) + v_textW({v_txt, v_monoF({v_env}), v_fs, V(0.12)})) < (v_W - (v_m * V(0.4))));
                V v_lx = (v_right ? ((v_bb[L"x1"_k] + v_pad) + (V(12) * v_u)) : ((v_bb[L"x0"_k] - v_pad) - (V(12) * v_u)));
                v_label({v_env, v_txt, v_lx, v_ly, record({{L"size"_k, v_fs}, {L"color"_k, v_sc[L"fg"_k]}, {L"align"_k, (v_right ? L"left"_v : L"right"_v)}, {L"alpha"_k, (v_o * v_le)}, {L"track"_k, V(0.12)}})});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"atomOrbit"_k) = record({
        {L"name"_k, L"原子軌道"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"rings"_v},
        {L"draw"_k, formula([=](Arguments args163) mutable -> V {
            V v_env = args163[0];
            V v_bb0 = args163[1];
            V v_P = args163[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item164 = v_env;
            V v_sc = item164[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.072)), (V(46) * v_u), (V(92) * v_u)});
            V v_fs = (v_FS({v_env}) * V(0.75));
            V v_sp = v_spot({v_env, v_bb, (v_R * V(2.3)), ((v_R * V(2.3)) + (v_fs * V(1.6))), v_P, (V(22) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_cx = v_sp[L"cx"_k];
            V v_cy = (v_sp[L"y"_k] + (v_R * V(1.15)));
            V v_ac = v_ACC({v_env});
            V v_lw = maximum({V(1), (V(1.1) * v_u)});
            V v_base = ((v_P[L"r"_k] * V(180)) + ((v_env[L"ltb"_k] * V(5)) * (v_P[L"right"_k] ? V(1) : (-V(1)))));
            V v_ry = (v_R * V(0.34));
            V v_n = V(3);
            V v_back = list({});
            V v_front = list({});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_rot = ((v_base + ((v_k * V(180)) / v_n)) * v_DEG);
                V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_k * V(0.07))) / V(0.45))})});
                v_stroke({v_env, v_ellP({v_cx, v_cy, v_R, v_ry, v_rot, V(0), (V(360) * v_e), V(80)}), v_sc[L"fg"_k], v_lw, (V(0.55) * v_a)});
                V v_w = ((V(1.4) + (v_k * V(0.35))) * ((v_k % V(2)) ? (-V(1)) : V(1)));
                V v_ph = (root[L"r"_k]({v_P[L"seed"_k], v_k}) * V(360));
                V v_pos = formula([=](Arguments args165) mutable -> V {
                    V v_t = args165[0];
                    V v_an = ((v_ph + ((v_t * v_w) * V(90))) * v_DEG);
                    V v_x = (V(std::cos((v_an).number())) * v_R);
                    V v_y = (V(std::sin((v_an).number())) * v_ry);
                    return list({((v_cx + (v_x * V(std::cos((v_rot).number())))) - (v_y * V(std::sin((v_rot).number())))), ((v_cy + (v_x * V(std::sin((v_rot).number())))) + (v_y * V(std::cos((v_rot).number())))), V(std::sin((v_an).number()))});
                });
                if(V(v_e < V(0.9))){
                    continue;
                }
                V v_p = v_pos({v_env[L"ltb"_k]});
                V v_tr = list({});
                for(V v_j = V(0); V(v_j < V(8)); (v_j++)){
                    verifyBudget();
                    V v_q0 = v_pos({(v_env[L"ltb"_k] - (v_j * V(0.035)))});
                    V v_q1 = v_pos({(v_env[L"ltb"_k] - ((v_j + V(1)) * V(0.035)))});
                    v_tr.invoke(L"push"_k, {list({v_q0[V(0)], v_q0[V(1)], v_q1[V(0)], v_q1[V(1)], (V(1) - (v_j / V(8)))})});
                }
                (V(v_p[V(2)] < V(0)) ? v_back : v_front).invoke(L"push"_k, {list({v_p, v_tr, v_k})});
            }
            V v_drawE = formula([=](Arguments args166) mutable -> V {
                V item167 = args166[0];
                V v_p = item167[0u];
                V v_tr = item167[1u];
                V v_k = item167[2u];
                V v_dim = (V(v_p[V(2)] < V(0)) ? V(0.45) : V(1));
                V sourceentry168 = v_tr;
                for(V entry168 : sourceentry168.each()){
                    verifyBudget();
                    V v_s = entry168;
                    v_segs({v_env, list({list({v_s[V(0)], v_s[V(1)], v_s[V(2)], v_s[V(3)]})}), (V(v_k == V(0)) ? v_ac : v_sc[L"fg"_k]), ((V(2.2) * v_u) * v_s[V(4)]), (((V(0.5) * v_s[V(4)]) * v_a) * v_dim), V(false), L"round"_v});
                }
                v_env.invoke(L"circle"_k, {v_p[V(0)], v_p[V(1)], ((V(v_p[V(2)] < V(0)) ? V(2.6) : V(3.8)) * v_u), (V(v_k == V(0)) ? v_ac : v_sc[L"fg"_k]), V(nullptr), V(0), (v_a * v_dim), V(false)});
                return {};
            });
            v_back.invoke(L"forEach"_k, {v_drawE});
            V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.35))}), V(2)});
            V v_pulse = (V(1) + (V(0.06) * V(std::sin(((v_env[L"ltb"_k] * V(6))).number()))));
            V v_nr = (((V(5) * v_u) * v_q) * v_pulse);
            v_dots({v_env, list({list({(v_cx - (v_nr * V(0.6))), (v_cy - (v_nr * V(0.3))), v_nr}), list({(v_cx + (v_nr * V(0.6))), (v_cy + (v_nr * V(0.35))), v_nr})}), v_ac, v_a});
            v_dots({v_env, list({list({(v_cx + (v_nr * V(0.5))), (v_cy - (v_nr * V(0.55))), v_nr}), list({(v_cx - (v_nr * V(0.5))), (v_cy + (v_nr * V(0.5))), v_nr})}), v_sc[L"fg"_k], v_a});
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_nr * V(2.6)), V(nullptr), v_sc[L"sub"_k], maximum({V(1), (V(0.8) * v_u)}), ((V(0.5) * v_a) * v_q), V(false)});
            v_front.invoke(L"forEach"_k, {v_drawE});
            v_label({v_env, (L"ORB-"_v + string(v_n) + L"  e⁻"_v + string(v_n)), v_cx, ((v_cy + (v_R * V(1.15))) + (v_fs * V(0.4))), record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.5)}))}, {L"track"_k, V(0.2)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"sonarArcs"_k) = record({
        {L"name"_k, L"音波"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"rings"_v},
        {L"draw"_k, formula([=](Arguments args169) mutable -> V {
            V v_env = args169[0];
            V v_bb0 = args169[1];
            V v_P = args169[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item170 = v_env;
            V v_W = item170[L"W"_k];
            V v_H = item170[L"H"_k];
            V v_sc = item170[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_roomH = (minimum({v_bb[L"x0"_k], (v_W - v_bb[L"x1"_k])}) - (v_m * V(0.5)));
            V v_roomV = (minimum({v_bb[L"y0"_k], (v_H - v_bb[L"y1"_k])}) - (v_m * V(0.5)));
            V v_vert = v_isVert({v_bb});
            if(([&](V t)->V{return bool(t) ? V((v_vert ? v_roomH : v_roomV) > (V(60) * v_u)) : t;})(V((v_vert ? (v_bh({v_bb}) / v_H) : (v_bw({v_bb}) / v_W)) > V(0.66)))){
                (v_vert = V(!v_vert));
            }
            V v_g0 = ((V(16) * v_u) + ((v_vert ? v_bw({v_bb}) : v_bh({v_bb})) * V(0.04)));
            V v_sides = (v_vert ? list({list({v_cx, (v_bb[L"y0"_k] - v_g0), (-V(90)), ((v_bb[L"y0"_k] - v_g0) - (v_m * V(0.5)))}), list({v_cx, (v_bb[L"y1"_k] + v_g0), V(90), (((v_H - (v_m * V(0.5))) - v_bb[L"y1"_k]) - v_g0)})}) : list({list({(v_bb[L"x0"_k] - v_g0), v_cy, V(180), ((v_bb[L"x0"_k] - v_g0) - (v_m * V(0.5)))}), list({(v_bb[L"x1"_k] + v_g0), v_cy, V(0), (((v_W - (v_m * V(0.5))) - v_bb[L"x1"_k]) - v_g0)})}));
            V v_len = (v_env[L"beat"_k] ? v_env[L"beat"_k][L"len"_k] : V(0.62));
            V v_since = (v_env[L"beat"_k] ? v_env[L"beat"_k][L"since"_k] : (((v_env[L"ltb"_k] % v_len) + v_len) % v_len));
            V v_span = (v_vert ? V(40) : V(34));
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.4))})});
            V v_ac = v_ACC({v_env});
            V sourceentry171 = v_sides;
            for(V entry171 : sourceentry171.each()){
                verifyBudget();
                V item172 = entry171;
                V v_ex = item172[0u];
                V v_ey = item172[1u];
                V v_dir = item172[2u];
                V v_room = item172[3u];
                if(V(v_room < (V(30) * v_u))){
                    continue;
                }
                V v_rMax = minimum({v_room, (V(190) * v_u)});
                V v_r0 = (V(8) * v_u);
                V v_lists = list({list({}), list({}), list({})});
                for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                    verifyBudget();
                    V v_p = ((v_since + (v_k * v_len)) / (v_len * V(4)));
                    if(V(v_p >= V(1))){
                        continue;
                    }
                    V v_r = (root[L"lerp"_k]({v_r0, v_rMax, v_E[L"outCubic"_k]({v_p})}) * v_e);
                    V v_al = V(std::pow(((V(1) - v_p)).number(), (V(1.3)).number()));
                    v_lists[(V(v_al > V(0.66)) ? V(0) : (V(v_al > V(0.33)) ? V(1) : V(2)))].invoke(L"push"_k, {list({v_ex, v_ey, v_r, ((v_dir - v_span) * v_DEG), ((v_dir + v_span) * v_DEG)})});
                }
                v_arcs({v_env, v_lists[V(0)], v_ac, (V(2.4) * v_u), (V(0.95) * v_o), V(false), L"round"_v});
                v_arcs({v_env, v_lists[V(1)], v_sc[L"fg"_k], (V(1.6) * v_u), (V(0.6) * v_o), V(false), L"round"_v});
                v_arcs({v_env, v_lists[V(2)], v_sc[L"fg"_k], (V(1.1) * v_u), (V(0.3) * v_o), V(false), L"round"_v});
                V v_st = list({});
                for(V v_j = V(1); V(v_j <= V(2)); (v_j++)){
                    verifyBudget();
                    v_st.invoke(L"push"_k, {list({v_ex, v_ey, (((v_j * V(7)) * v_u) * v_e), ((v_dir - (v_span * V(1.2))) * v_DEG), ((v_dir + (v_span * V(1.2))) * v_DEG)})});
                }
                v_arcs({v_env, v_st, v_sc[L"sub"_k], maximum({V(1), (V(1.2) * v_u)}), (V(0.8) * v_o), V(false), L"round"_v});
                v_env.invoke(L"circle"_k, {v_ex, v_ey, ((V(2.2) * v_u) * v_e), v_ac, V(nullptr), V(0), v_o, V(false)});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"circuit"_k) = record({
        {L"name"_k, L"回路"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"leaders"_v},
        {L"draw"_k, formula([=](Arguments args173) mutable -> V {
            V v_env = args173[0];
            V v_bb0 = args173[1];
            V v_P = args173[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item174 = v_env;
            V v_W = item174[L"W"_k];
            V v_H = item174[L"H"_k];
            V v_sc = item174[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_gap = ((V(18) * v_u) + (minimum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.05)));
            V v_rooms = record({{L"l"_k, (v_bb[L"x0"_k] - v_gap)}, {L"r"_k, ((v_W - v_bb[L"x1"_k]) - v_gap)}, {L"t"_k, (v_bb[L"y0"_k] - v_gap)}, {L"b"_k, ((v_H - v_bb[L"y1"_k]) - v_gap)}});
            V v_order = keys(v_rooms).invoke(L"sort"_k, {formula([&](Arguments args175) mutable -> V {
                V v_a = args175[0];
                V v_b = args175[1];
                return (v_rooms[v_b] - v_rooms[v_a]);
            })});
            V v_pref = (v_P[L"right"_k] ? L"r"_v : L"l"_v);
            if(V(v_rooms[v_pref] > (V(140) * v_u))){
                (v_order = list({v_pref}).invoke(L"concat"_k, {v_order.invoke(L"filter"_k, {formula([&](Arguments args176) mutable -> V {
                    V v_s = args176[0];
                    return V(v_s != v_pref);
                })})}));
            }
            V v_sides = list({v_order[V(0)]});
            if(([&](V t)->V{return bool(t) ? V(v_rooms[v_order[V(1)]] > (V(140) * v_u)) : t;})(v_P[L"big"_k])){
                v_sides.invoke(L"push"_k, {v_order[V(1)]});
            }
            V v_ac = v_ACC({v_env});
            V v_lw = maximum({V(1), (V(1.3) * v_u)});
            v_sides.invoke(L"forEach"_k, {formula([&](Arguments args177) mutable -> V {
                V v_side = args177[0];
                V v_si = args177[1];
                V v_sEnd = v_rooms[v_side];
                if(V(v_sEnd < (V(70) * v_u))){
                    return V{};
                }
                V v_horiz = ([&](V t)->V{return bool(t) ? t : V(v_side == L"r"_v);})(V(v_side == L"l"_v));
                V v_tc = (v_horiz ? root[L"clamp"_k]({((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2)), (V(60) * v_u), (v_H - (V(60) * v_u))}) : root[L"clamp"_k]({((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)), (V(60) * v_u), (v_W - (V(60) * v_u))}));
                V v_across = (v_horiz ? v_bh({v_bb}) : v_bw({v_bb}));
                V v_n = (V(4) + ((v_P[L"n"_k] | V(0)) % V(3)));
                V v_pe = root[L"clamp"_k]({(v_across / v_n), (V(10) * v_u), (V(22) * v_u)});
                V v_ps = (v_pe * (V(1.6) + (v_P[L"r"_k] * V(0.8))));
                V v_M = formula([=](Arguments args178) mutable -> V {
                    V v_s = args178[0];
                    V v_t = args178[1];
                    return (V(v_side == L"l"_v) ? list({v_s, v_t}) : (V(v_side == L"r"_v) ? list({(v_W - v_s), v_t}) : (V(v_side == L"t"_v) ? list({v_t, v_s}) : list({v_t, (v_H - v_s)}))));
                });
                V v_paths = list({});
                V v_pads = list({});
                V v_vias = list({});
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_c = (v_i - ((v_n - V(1)) / V(2)));
                    V v_t0 = ((v_tc + (v_c * v_ps)) + ((root[L"rs"_k]({v_P[L"seed"_k], v_i, V(1)}) * V(3)) * v_u));
                    V v_t1 = (v_tc + (v_c * v_pe));
                    V v_d = V(std::abs(((v_t1 - v_t0)).number()));
                    V v_sm = (v_sEnd * (V(0.45) + (V(0.15) * root[L"rs"_k]({v_P[L"seed"_k], v_si, V(2)}))));
                    V v_sa = maximum({(V(10) * v_u), (v_sm - (v_d / V(2)))});
                    V v_pts = list({v_M({((-V(6)) * v_u), v_t0}), v_M({v_sa, v_t0}), v_M({(v_sa + v_d), v_t1}), v_M({(v_sEnd - ((v_i % V(2)) ? (V(14) * v_u) : V(0))), v_t1})});
                    v_paths.invoke(L"push"_k, {v_pts});
                    v_pads.invoke(L"push"_k, {v_pts[V(3)]});
                    if(V(v_d > (V(3) * v_u))){
                        v_vias.invoke(L"push"_k, {v_pts[V(1)]});
                    }
                }
                V v_drawn = list({});
                v_paths.invoke(L"forEach"_k, {formula([&](Arguments args179) mutable -> V {
                    V v_p = args179[0];
                    V v_i = args179[1];
                    V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - (v_i * V(0.06))) - (v_si * V(0.1))) / V(0.6))})});
                    v_drawn.invoke(L"push"_k, {v_part({v_p, V(0), v_e})});
                    return {};
                })});
                v_strokes({v_env, v_drawn, v_sc[L"sub"_k], v_lw, (V(0.85) * v_o), V(false), record({{L"join"_k, L"miter"_v}})});
                V v_ea = v_inE({v_env, V(0.3), V(0.55)});
                v_rings({v_env, v_pads.invoke(L"map"_k, {formula([&](Arguments args180) mutable -> V {
                    V v_p = args180[0];
                    return list({v_p[V(0)], v_p[V(1)], ((V(4) * v_u) * v_ea)});
                })}), v_sc[L"fg"_k], maximum({V(1), (V(1.2) * v_u)}), v_o});
                v_dots({v_env, v_pads.invoke(L"map"_k, {formula([&](Arguments args181) mutable -> V {
                    V v_p = args181[0];
                    return list({v_p[V(0)], v_p[V(1)], ((V(1.6) * v_u) * v_ea)});
                })}), v_ac, v_o});
                v_rings({v_env, v_vias.invoke(L"map"_k, {formula([&](Arguments args182) mutable -> V {
                    V v_p = args182[0];
                    return list({v_p[V(0)], v_p[V(1)], ((V(2.6) * v_u) * v_ea)});
                })}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.8) * v_o)});
                V v_pl = list({});
                v_paths.invoke(L"forEach"_k, {formula([&](Arguments args183) mutable -> V {
                    V v_p = args183[0];
                    V v_i = args183[1];
                    V v_T = (V(1.3) + (root[L"r"_k]({v_P[L"seed"_k], v_i, V(5)}) * V(0.8)));
                    V v_ph = ((((v_env[L"ltb"_k] - V(0.7)) - (root[L"r"_k]({v_P[L"seed"_k], v_i, V(6)}) * v_T)) / v_T) % V(1));
                    if(([&](V t)->V{return bool(t) ? t : V(v_ph < V(0));})(V(v_env[L"lt"_k] < V(0.7)))){
                        return V{};
                    }
                    v_pl.invoke(L"push"_k, {v_part({v_p, maximum({V(0), (v_ph - V(0.1))}), v_ph})});
                    return {};
                })});
                v_strokes({v_env, v_pl, v_ac, (V(2.4) * v_u), v_o, V(false), record({{L"cap"_k, L"round"_v}})});
                return {};
            })});
            return {};
        })}
    }));
    (v_DEF.at(L"swatches"_k) = record({
        {L"name"_k, L"色見本"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"bars"_v},
        {L"draw"_k, formula([=](Arguments args184) mutable -> V {
            V v_env = args184[0];
            V v_bb0 = args184[1];
            V v_P = args184[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item185 = v_env;
            V v_sc = item185[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_seen = collection(V{});
            V v_cols = list({});
            V sourceentry186 = list({list({v_sc[L"accent"_k], L"ACC"_v}), list({v_sc[L"accent2"_k], L"AC2"_v}), list({v_sc[L"fg"_k], L"FG"_v}), list({v_sc[L"sub"_k], L"SUB"_v}), list({v_sc[L"ink"_k], L"INK"_v}), list({v_sc[L"dim"_k], L"DIM"_v})});
            for(V entry186 : sourceentry186.each()){
                verifyBudget();
                V item187 = entry186;
                V v_c = item187[0u];
                V v_k = item187[1u];
                if(V(!v_c)){
                    continue;
                }
                V v_h = string(v_c).invoke(L"toUpperCase"_k);
                if(v_seen.invoke(L"has"_k, {v_h})){
                    continue;
                }
                v_seen.invoke(L"add"_k, {v_h});
                v_cols.invoke(L"push"_k, {list({v_c, v_k})});
            }
            V v_sq = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.037)), (V(24) * v_u), (V(44) * v_u)});
            V v_g = (V(2) * v_u);
            V v_fs = (v_FS({v_env}) * V(0.7));
            V v_n = minimum({V(6), v_cols[L"length"_k]});
            V v_w = ((v_n * (v_sq + v_g)) + (v_sq * V(1.4)));
            V v_h = ((v_sq * V(1.7)) + (v_fs * V(3.4)));
            V v_sp = v_spot({v_env, v_bb, v_w, v_h, assign({record(), v_P, record({{L"low"_k, ([&](V t)->V{return bool(t) ? t : v_P[L"corner"_k];})(v_P[L"low"_k])}})}), (V(24) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_x0 = v_sp[L"x"_k];
            V v_y0 = (v_sp[L"y"_k] + (v_fs * V(1.6)));
            V v_lw = maximum({V(1), v_u});
            v_label({v_env, (L"COLOR BAR  "_v + string(v_pad2({v_n}))), v_x0, (v_sp[L"y"_k] + (v_fs * V(0.6))), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3)}))}, {L"track"_k, V(0.2)}})});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V item188 = v_cols[v_i];
                V v_c = item188[0u];
                V v_k = item188[1u];
                V v_q = v_E[L"outExpo"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.05)) - (v_i * V(0.06))) / V(0.35))})});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_x = (v_x0 + (v_i * (v_sq + v_g)));
                v_rects({v_env, list({list({v_x, v_y0, v_sq, (v_sq * v_q)})}), v_c, v_a});
                V v_q2 = v_E[L"outExpo"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.25)) - (v_i * V(0.06))) / V(0.35))})});
                v_rects({v_env, list({list({v_x, ((v_y0 + v_sq) + v_g), v_sq, ((v_sq * V(0.7)) * v_q2)})}), root[L"mix"_k]({v_sc[L"bg"_k], v_c, V(0.5)}), v_a});
                if(V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) < V(1.3))){
                    v_rrStroke({v_env, v_x, v_y0, v_sq, (v_sq * v_q), V(0), v_sc[L"sub"_k], v_lw, (V(0.6) * v_a)});
                }
                v_label({v_env, v_k, (v_x + (v_sq / V(2))), (((v_y0 + (v_sq * V(1.7))) + v_g) + (v_fs * V(0.9))), record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"alpha"_k, (v_a * v_q2)}, {L"track"_k, V(0.05)}})});
                v_label({v_env, string(v_c).invoke(L"replace"_k, {L"#"_v, L""_v}).invoke(L"toUpperCase"_k).invoke(L"slice"_k, {V(0), V(6)}), (v_x + (v_sq / V(2))), (((v_y0 + (v_sq * V(1.7))) + v_g) + (v_fs * V(2.1))), record({{L"size"_k, (v_fs * V(0.8))}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, ((V(0.8) * v_a) * v_q2)}, {L"track"_k, V(0)}})});
            }
            V v_e = v_inE({v_env, V(0.4), V(0.3)});
            V v_rx = ((v_x0 + (v_n * (v_sq + v_g))) + (v_sq * V(0.7)));
            V v_ry = (v_y0 + (v_sq * V(0.85)));
            V v_rr = (v_sq * V(0.42));
            v_env.invoke(L"arc"_k, {v_rx, v_ry, v_rr, (-V(90)), ((-V(90)) + (V(360) * v_e)), v_sc[L"fg"_k], v_lw, v_a, V(false)});
            v_segs({v_env, list({list({(v_rx - ((v_rr * V(1.5)) * v_e)), v_ry, (v_rx + ((v_rr * V(1.5)) * v_e)), v_ry}), list({v_rx, (v_ry - ((v_rr * V(1.5)) * v_e)), v_rx, (v_ry + ((v_rr * V(1.5)) * v_e))})}), v_sc[L"fg"_k], v_lw, v_a});
            return {};
        })}
    }));
    (v_DEF.at(L"ruledLines"_k) = record({
        {L"name"_k, L"罫線ノート"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"grid"_v},
        {L"draw"_k, formula([=](Arguments args189) mutable -> V {
            V v_env = args189[0];
            V v_bb = args189[1];
            V v_P = args189[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V item190 = v_env;
            V v_W = item190[L"W"_k];
            V v_H = item190[L"H"_k];
            V v_sc = item190[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_s = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.078)), (V(44) * v_u), (V(96) * v_u)});
            V v_dk = v_dark({v_env});
            V v_lw = maximum({V(1), (V(1.2) * v_u)});
            V v_col = v_sc[L"sub"_k];
            V v_al = ((v_dk ? V(0.36) : V(0.42)) * v_o);
            V v_dotted = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_y0 = ((v_s * V(1.6)) + (((root[L"r"_k]({v_P[L"seed"_k], V(1)}) - V(0.5)) * v_s) * V(0.4)));
            V v_rows = V(std::floor((((v_H - v_y0) / v_s)).number()));
            V v_list = list({});
            for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(40)) : t;})(V(v_i <= v_rows)); (v_i++)){
                verifyBudget();
                V v_y = (v_y0 + (v_i * v_s));
                V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.025))) / V(0.6))})});
                if(V(v_e <= V(0))){
                    continue;
                }
                if(v_dotted){
                    v_dash({v_env, V(0), v_y, (v_W * v_e), v_y, (V(2) * v_u), (V(7) * v_u), v_col, (v_lw * V(1.4)), v_al});
                }else{
                    v_list.invoke(L"push"_k, {list({V(0), v_y, (v_W * v_e), v_y})});
                }
            }
            v_segs({v_env, v_list, v_col, v_lw, v_al});
            V v_mx = (v_P[L"right"_k] ? (v_W - (v_W * V(0.09))) : (v_W * V(0.09)));
            V v_me = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.7))})});
            V v_mc = v_ACC({v_env});
            V v_ma = ((v_dk ? V(0.55) : V(0.6)) * v_o);
            v_segs({v_env, list({list({v_mx, V(0), v_mx, (v_H * v_me)})}), v_mc, v_lw, v_ma});
            if(V(((v_P[L"v"_k] | V(0)) % V(3)) == V(2))){
                v_segs({v_env, list({list({(v_mx + ((v_P[L"right"_k] ? (-V(5)) : V(5)) * v_u)), V(0), (v_mx + ((v_P[L"right"_k] ? (-V(5)) : V(5)) * v_u)), (v_H * v_me)})}), v_mc, v_lw, (v_ma * V(0.7))});
            }
            V v_fs = (v_FS({v_env}) * V(0.95));
            V v_he = v_inE({v_env, V(0.4), V(0.4)});
            V v_hy = (v_y0 - (v_s * V(0.35)));
            V v_hx = (v_P[L"right"_k] ? (v_W * V(0.06)) : (v_W - (v_W * V(0.06))));
            V v_al2 = (v_P[L"right"_k] ? L"left"_v : L"right"_v);
            V v_dd = (V(1) + (root[L"h"_k]({v_P[L"seed"_k], V(3)}) % V(28)));
            V v_mm = (V(1) + (root[L"h"_k]({v_P[L"seed"_k], V(4)}) % V(12)));
            v_label({v_env, (L"No.  "_v + string(v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))})) + L"      Date   "_v + string(v_pad2({v_mm})) + L" . "_v + string(v_pad2({v_dd}))), v_hx, v_hy, record({{L"size"_k, v_fs}, {L"align"_k, v_al2}, {L"alpha"_k, ((V(0.6) * v_o) * v_he)}, {L"track"_k, V(0.1)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"registration"_k) = record({
        {L"name"_k, L"見当合わせ"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"brackets"_v},
        {L"draw"_k, formula([=](Arguments args191) mutable -> V {
            V v_env = args191[0];
            V v_bb0 = args191[1];
            V v_P = args191[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item192 = v_env;
            V v_sc = item192[L"sc"_k];
            V v_ctx = item192[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.045)), (V(28) * v_u), (V(56) * v_u)});
            V v_fs = (v_FS({v_env}) * V(0.72));
            V v_sp = v_spot({v_env, v_bb, (v_R * V(3.2)), ((v_R * V(3.2)) + (v_fs * V(2))), v_P, (V(22) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_cx = v_sp[L"cx"_k];
            V v_cy = (v_sp[L"y"_k] + (v_R * V(1.6)));
            V v_lock = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.05)) / V(0.9))})});
            V v_jit = (([&](V t)->V{return bool(t) ? V(V(std::floor(((v_env[L"ltb"_k] / V(1.7))).number())) != V(std::floor((((v_env[L"ltb"_k] - V(0.08)) / V(1.7))).number()))) : t;})(V(v_env[L"lt"_k] > V(1.2))) ? (V(2.5) * v_u) : V(0));
            V v_D = (((V(18) * v_u) * (V(1) - v_lock)) + v_jit);
            V v_cols = list({v_ACC({v_env}), v_ACC2({v_env}), v_sc[L"fg"_k]});
            V v_dirs = list({list({(-V(1)), (-V(0.6))}), list({V(0.9), (-V(0.5))}), list({V(0.1), V(1)})});
            V v_lw = maximum({V(1), (V(1.3) * v_u)});
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.35))}), V(1.4)});
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dark({v_env}) ? L"screen"_v : L"multiply"_v));
            v_cols.invoke(L"forEach"_k, {formula([&](Arguments args193) mutable -> V {
                V v_c = args193[0];
                V v_k = args193[1];
                V v_x = (v_cx + (v_dirs[v_k][V(0)] * v_D));
                V v_y = (v_cy + (v_dirs[v_k][V(1)] * v_D));
                V v_r = (v_R * v_e);
                v_env.invoke(L"circle"_k, {v_x, v_y, (v_r * V(0.98)), V(nullptr), v_c, v_lw, (V(0.9) * v_a), V(false)});
                v_env.invoke(L"circle"_k, {v_x, v_y, (v_r * V(0.62)), V(nullptr), v_c, v_lw, (V(0.9) * v_a), V(false)});
                v_segs({v_env, list({list({(v_x - (v_r * V(1.45))), v_y, (v_x + (v_r * V(1.45))), v_y}), list({v_x, (v_y - (v_r * V(1.45))), v_x, (v_y + (v_r * V(1.45)))})}), v_c, v_lw, (V(0.9) * v_a)});
                V v_pie = formula([=](Arguments args194) mutable -> V {
                    V v_a0 = args194[0];
                    V v_p = list({list({v_x, v_y})});
                    for(V v_i = V(0); V(v_i <= V(8)); (v_i++)){
                        verifyBudget();
                        V v_an = ((v_a0 + ((v_i * V(90)) / V(8))) * v_DEG);
                        v_p.invoke(L"push"_k, {list({(v_x + ((V(std::cos((v_an).number())) * v_r) * V(0.32))), (v_y + ((V(std::sin((v_an).number())) * v_r) * V(0.32)))})});
                    }
                    return v_p;
                });
                v_polys({v_env, list({v_pie({(-V(90))}), v_pie({V(90)})}), v_c, (V(0.9) * v_a)});
                return {};
            })});
            v_ctx.invoke(L"restore"_k);
            V v_ok = ([&](V t)->V{return bool(t) ? V(!v_jit) : t;})(V(v_lock > V(0.985)));
            V v_dx = (v_D * V(0.1));
            V v_t = (L"ΔX "_v + string((v_dirs[V(0)][V(0)] * v_dx).invoke(L"toFixed"_k, {V(2)})) + L"  ΔY "_v + string((v_dirs[V(0)][V(1)] * v_dx).invoke(L"toFixed"_k, {V(2)})));
            V v_ly = ((v_cy + (v_R * V(1.6))) + (v_fs * V(0.5)));
            v_label({v_env, (v_ok ? L"REG  OK"_v : L"REG"_v), (v_cx - (v_R * V(1.5))), v_ly, record({{L"size"_k, v_fs}, {L"color"_k, (v_ok ? v_ACC({v_env}) : v_sc[L"sub"_k])}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.1)}))}, {L"track"_k, V(0.2)}})});
            v_label({v_env, (v_ok ? L"±0.00mm"_v : v_t), (v_cx + (v_R * V(1.5))), v_ly, record({{L"size"_k, v_fs}, {L"align"_k, L"right"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.1)}))}, {L"track"_k, V(0.06)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"punchHoles"_k) = record({
        {L"name"_k, L"パンチ穴"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"dots"_v},
        {L"draw"_k, formula([=](Arguments args195) mutable -> V {
            V v_env = args195[0];
            V v_bb0 = args195[1];
            V v_P = args195[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item196 = v_env;
            V v_W = item196[L"W"_k];
            V v_H = item196[L"H"_k];
            V v_sc = item196[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_r = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.016)), (V(10) * v_u), (V(19) * v_u)});
            V v_n = (V(((v_P[L"v"_k] | V(0)) % V(3)) == V(2)) ? V(3) : V(2));
            V v_edges = (v_P[L"right"_k] ? list({L"r"_v, L"l"_v}) : list({L"l"_v, L"r"_v})).invoke(L"concat"_k, {(v_P[L"low"_k] ? list({L"b"_v, L"t"_v}) : list({L"t"_v, L"b"_v}))});
            V v_pick = V(nullptr);
            V sourceentry197 = v_edges;
            for(V entry197 : sourceentry197.each()){
                verifyBudget();
                V v_ed = entry197;
                V v_vertE = ([&](V t)->V{return bool(t) ? t : V(v_ed == L"r"_v);})(V(v_ed == L"l"_v));
                V v_L = (v_vertE ? v_H : v_W);
                V v_spc = (minimum({(v_L * V(0.3)), (V(260) * v_u)}) * (V(v_n == V(3)) ? V(0.8) : V(1)));
                V v_c = (V(v_ed == L"l"_v) ? ((v_m * V(0.9)) + v_r) : (V(v_ed == L"r"_v) ? ((v_W - (v_m * V(0.9))) - v_r) : (V(v_ed == L"t"_v) ? ((v_m * V(0.9)) + v_r) : ((v_H - (v_m * V(0.9))) - v_r))));
                V v_span = (((v_spc * (v_n - V(1))) / V(2)) + (v_r * V(3)));
                V v_mid = (v_vertE ? (v_H / V(2)) : (v_W / V(2)));
                V v_box = (v_vertE ? list({(v_c - (v_r * V(5))), (v_mid - v_span), (v_c + (v_r * V(5))), (v_mid + v_span)}) : list({(v_mid - v_span), (v_c - (v_r * V(5))), (v_mid + v_span), (v_c + (v_r * V(5)))}));
                if(V(!v_hitBB({v_box[V(0)], v_box[V(1)], v_box[V(2)], v_box[V(3)], v_bb, (V(6) * v_u)}))){
                    (v_pick = record({{L"ed"_k, v_ed}, {L"vertE"_k, v_vertE}, {L"spc"_k, v_spc}, {L"c"_k, v_c}, {L"mid"_k, v_mid}}));
                    break;
                }
            }
            if(V(!v_pick)){
                return V{};
            }
            V item198 = v_pick;
            V v_ed = item198[L"ed"_k];
            V v_vertE = item198[L"vertE"_k];
            V v_spc = item198[L"spc"_k];
            V v_c = item198[L"c"_k];
            V v_mid = item198[L"mid"_k];
            V v_lw = maximum({V(1), (V(1.2) * v_u)});
            V v_inward = (([&](V t)->V{return bool(t) ? t : V(v_ed == L"b"_v);})(V(v_ed == L"r"_v)) ? (-V(1)) : V(1));
            V v_Pt = formula([=](Arguments args199) mutable -> V {
                V v_along = args199[0];
                V v_off = args199[1];
                return (v_vertE ? list({(v_c + (v_inward * v_off)), v_along}) : list({v_along, (v_c + (v_inward * v_off))}));
            });
            V v_pos = list({});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_pos.invoke(L"push"_k, {(v_mid + ((v_i - ((v_n - V(1)) / V(2))) * v_spc))});
            }
            V v_t0 = (minimum({([&](V t)->V{return bool(t) ? t : V(0);})(v_env[L"cut"_k][L"inDur"_k]), V(0.6)}) * V(0.9));
            V v_lt = (v_env[L"lt"_k] - v_t0);
            if(V(v_lt <= V(0))){
                return V{};
            }
            V v_ge = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.7))})});
            V v_Lh = (((v_vertE ? v_H : v_W) * V(0.5)) * v_ge);
            V v_g0 = v_Pt({(v_mid - v_Lh), (v_r * V(3.4))});
            V v_g1 = v_Pt({(v_mid + v_Lh), (v_r * V(3.4))});
            v_dash({v_env, v_g0[V(0)], v_g0[V(1)], v_g1[V(0)], v_g1[V(1)], (V(6) * v_u), (V(6) * v_u), v_sc[L"sub"_k], v_lw, (V(0.5) * v_o)});
            v_pos.invoke(L"forEach"_k, {formula([&](Arguments args200) mutable -> V {
                V v_al = args200[0];
                V v_i = args200[1];
                V v_q = root[L"clamp"_k]({(((v_lt - V(0.08)) - (v_i * V(0.14))) / V(0.22))});
                if(V(v_q <= V(0))){
                    return V{};
                }
                V item201 = v_Pt({v_al, V(0)});
                V v_x = item201[0u];
                V v_y = item201[1u];
                V v_s = (V(1) + (V(0.35) * (V(1) - v_E[L"outCubic"_k]({v_q}))));
                if(V(((v_P[L"v"_k] | V(0)) % V(2)) == V(0))){
                    v_env.invoke(L"circle"_k, {v_x, v_y, ((v_r * V(1.85)) * v_s), V(nullptr), v_sc[L"sub"_k], (v_r * V(0.75)), ((V(0.18) * v_o) * v_q), V(false)});
                }
                v_env.invoke(L"circle"_k, {v_x, v_y, (v_r * v_s), v_sc[L"dim"_k], V(nullptr), V(0), ((V(0.95) * v_o) * v_q), V(false)});
                v_env.invoke(L"circle"_k, {v_x, v_y, (v_r * v_s), V(nullptr), v_sc[L"fg"_k], v_lw, ((V(0.9) * v_o) * v_q), V(false)});
                v_env.invoke(L"arc"_k, {v_x, v_y, ((v_r * v_s) * V(0.76)), V(200), V(290), v_sc[L"sub"_k], (V(2) * v_u), ((V(0.6) * v_o) * v_q), V(false)});
                if(V(v_q < V(1))){
                    V v_b = list({});
                    for(V v_k = V(0); V(v_k < V(6)); (v_k++)){
                        verifyBudget();
                        V v_an = (((v_k * V(60)) * v_DEG) + V(0.3));
                        V v_d0 = ((v_r * V(1.3)) + ((v_q * V(8)) * v_u));
                        v_b.invoke(L"push"_k, {list({(v_x + (V(std::cos((v_an).number())) * v_d0)), (v_y + (V(std::sin((v_an).number())) * v_d0)), (v_x + (V(std::cos((v_an).number())) * (v_d0 + (V(5) * v_u)))), (v_y + (V(std::sin((v_an).number())) * (v_d0 + (V(5) * v_u))))})});
                    }
                    v_segs({v_env, v_b, v_ACC({v_env}), v_lw, (v_o * (V(1) - v_q))});
                }
                return {};
            })});
            V v_de = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.4)) / V(0.4))})});
            V v_fs = (v_FS({v_env}) * V(0.72));
            if(V(v_de > V(0))){
                V v_a0 = v_pos[V(0)];
                V v_a1 = v_pos[(v_n - V(1))];
                V v_am = ((v_a0 + v_a1) / V(2));
                V v_hl = (((v_a1 - v_a0) / V(2)) * v_de);
                V v_gp = (v_fs * V(2.4));
                V v_off = (v_r * V(2.3));
                V v_S = formula([=](Arguments args202) mutable -> V {
                    V v_al = args202[0];
                    V v_d = args202[1];
                    return v_Pt({v_al, (v_off + v_d)});
                });
                V v_l1 = list({v_S({(v_am - v_hl), V(0)}), v_S({(v_am - v_gp), V(0)})});
                V v_l2 = list({v_S({(v_am + v_gp), V(0)}), v_S({(v_am + v_hl), V(0)})});
                v_segs({v_env, list({flatten({v_l1[V(0)], v_l1[V(1)]}), flatten({v_l2[V(0)], v_l2[V(1)]}), flatten({v_S({v_a0, ((-V(3)) * v_u)}), v_S({v_a0, (V(3) * v_u)})}), flatten({v_S({v_a1, ((-V(3)) * v_u)}), v_S({v_a1, (V(3) * v_u)})})}), v_sc[L"sub"_k], v_lw, (V(0.85) * v_o)});
                V v_lp = v_S({v_am, V(0)});
                v_label({v_env, (L""_v + string((V(v_n == V(2)) ? V(80) : V(108))) + L"mm"_v), v_lp[V(0)], v_lp[V(1)], record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"rot"_k, (v_vertE ? (-V(90)) : V(0))}, {L"alpha"_k, (v_o * v_de)}, {L"track"_k, V(0.1)}})});
            }
            return {};
        })}
    }));
    bindFormula(v_sheetCorner, [=](Arguments args203) mutable -> V {
        V v_env = args203[0];
        V v_X = args203[1];
        V v_Y = args203[2];
        V v_sx = args203[3];
        V v_sy = args203[4];
        V v_L = args203[5];
        V v_e = args203[6];
        V v_a = args203[7];
        V v_u = v_U({v_env});
        V v_lw = maximum({V(1), v_u});
        V v_c1 = v_part({list({list({(v_X + (v_sx * v_L)), v_Y}), list({v_X, v_Y}), list({v_X, (v_Y + (v_sy * v_L))})}), (V(0.5) - (V(0.5) * v_e)), (V(0.5) + (V(0.5) * v_e))});
        V v_o = (V(5) * v_u);
        V v_c2 = v_part({list({list({((v_X + ((v_sx * v_L) * V(0.8))) + (v_sx * v_o)), (v_Y + (v_sy * v_o))}), list({(v_X + (v_sx * v_o)), (v_Y + (v_sy * v_o))}), list({(v_X + (v_sx * v_o)), ((v_Y + ((v_sy * v_L) * V(0.8))) + (v_sy * v_o))})}), (V(0.5) - (V(0.5) * v_e)), (V(0.5) + (V(0.5) * v_e))});
        v_stroke({v_env, v_c2, v_env[L"sc"_k][L"sub"_k], v_lw, (V(0.35) * v_a)});
        v_stroke({v_env, v_c1, v_env[L"sc"_k][L"sub"_k], v_lw, (V(0.8) * v_a)});
        return {};
    });
    (v_DEF.at(L"staple"_k) = record({
        {L"name"_k, L"ホチキス"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args204) mutable -> V {
            V v_env = args204[0];
            V v_bb0 = args204[1];
            V v_P = args204[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item205 = v_env;
            V v_W = item205[L"W"_k];
            V v_H = item205[L"H"_k];
            V v_sc = item205[L"sc"_k];
            V v_ctx = item205[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_Ls = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.058)), (V(38) * v_u), (V(70) * v_u)});
            V v_padP = (((v_Ls * V(0.7)) + (V(14) * v_u)) + (v_bh({v_bb}) * V(0.04)));
            V v_sx = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_sy = (v_P[L"low"_k] ? V(1) : (-V(1)));
            V v_X = root[L"clamp"_k]({(V(v_sx < V(0)) ? (v_bb[L"x0"_k] - v_padP) : (v_bb[L"x1"_k] + v_padP)), (v_m * V(0.5)), (v_W - (v_m * V(0.5)))});
            V v_Y = root[L"clamp"_k]({(V(v_sy < V(0)) ? (v_bb[L"y0"_k] - v_padP) : (v_bb[L"y1"_k] + v_padP)), (v_m * V(0.5)), (v_H - (v_m * V(0.5)))});
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_L = minimum({(v_Ls * V(3.4)), (maximum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.45))});
            v_sheetCorner({v_env, v_X, v_Y, (-v_sx), (-v_sy), v_L, v_e, v_o});
            if(V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1))){
                V v_X2 = (V(v_sx < V(0)) ? (v_bb[L"x1"_k] + (v_padP * V(0.6))) : (v_bb[L"x0"_k] - (v_padP * V(0.6))));
                V v_Y2 = (V(v_sy < V(0)) ? (v_bb[L"y1"_k] + (v_padP * V(0.6))) : (v_bb[L"y0"_k] - (v_padP * V(0.6))));
                V v_f = ((v_Ls * V(0.7)) * v_inE({v_env, V(0.4), V(0.3)}));
                if(([&](V t)->V{return bool(t) ? V(v_f > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(v_Y2 < (v_H - (v_m * V(0.5)))) : t;})(([&](V t)->V{return bool(t) ? V(v_Y2 > (v_m * V(0.5))) : t;})(([&](V t)->V{return bool(t) ? V(v_X2 < (v_W - (v_m * V(0.5)))) : t;})(V(v_X2 > (v_m * V(0.5)))))))){
                    v_stroke({v_env, list({list({(v_X2 + (((v_sx * v_L) * V(0.7)) * v_e)), v_Y2}), list({(v_X2 + (v_sx * v_f)), v_Y2}), list({v_X2, (v_Y2 + (v_sy * v_f))}), list({v_X2, (v_Y2 + (((v_sy * v_L) * V(0.7)) * v_e))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.8) * v_o)});
                    v_stroke({v_env, list({list({(v_X2 + (v_sx * v_f)), v_Y2}), list({(v_X2 + (v_sx * v_f)), (v_Y2 + (v_sy * v_f))}), list({v_X2, (v_Y2 + (v_sy * v_f))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.55) * v_o)});
                }
            }
            V v_d = (v_Ls * V(0.3));
            V v_cx = (v_X - (v_sx * v_d));
            V v_cy = (v_Y - (v_sy * v_d));
            V v_ang = (V((v_sx * v_sy) > V(0)) ? (-V(45)) : V(45));
            V v_q = root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.3)) / V(0.18))});
            if(V(v_q <= V(0))){
                return V{};
            }
            V v_s = (V(1) + (V(0.6) * (V(1) - v_E[L"outCubic"_k]({v_q}))));
            V v_al = (v_o * root[L"clamp"_k]({(v_q * V(3))}));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {((v_ang + ((V(1) - v_q) * V(14))) * v_DEG)});
            v_ctx.invoke(L"scale"_k, {v_s, v_s});
            V v_hl = (v_Ls / V(2));
            V v_t = (V(2.6) * v_u);
            v_rrFill({v_env, ((-v_hl) + (V(2) * v_u)), ((-v_t) + (V(2.5) * v_u)), v_Ls, (v_t * V(2)), v_t, v_sc[L"sub"_k], (V(0.3) * v_al)});
            v_rrFill({v_env, (-v_hl), (-v_t), v_Ls, (v_t * V(2)), v_t, v_sc[L"fg"_k], (V(0.95) * v_al)});
            v_segs({v_env, list({list({((-v_hl) + (v_t * V(1.5))), ((-v_t) * V(0.3)), (v_hl - (v_t * V(1.5))), ((-v_t) * V(0.3))})}), v_sc[L"bg"_k], maximum({V(1), (V(0.8) * v_u)}), (V(0.45) * v_al)});
            v_rects({v_env, list({list({((-v_hl) - (V(1.5) * v_u)), ((-v_t) * V(1.6)), (V(3) * v_u), (v_t * V(3.2))}), list({(v_hl - (V(1.5) * v_u)), ((-v_t) * V(1.6)), (V(3) * v_u), (v_t * V(3.2))})}), v_sc[L"fg"_k], (V(0.8) * v_al)});
            v_ctx.invoke(L"restore"_k);
            if(V(v_q < V(1))){
                V v_b = list({});
                for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                    verifyBudget();
                    V v_an = ((((v_ang + V(90)) + (V(v_i < V(2)) ? V(0) : V(180))) + ((v_i % V(2)) ? V(28) : (-V(28)))) * v_DEG);
                    V v_d0 = ((V(9) * v_u) + ((v_q * V(12)) * v_u));
                    v_b.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_an).number())) * v_d0)), (v_cy + (V(std::sin((v_an).number())) * v_d0)), (v_cx + (V(std::cos((v_an).number())) * (v_d0 + (V(7) * v_u)))), (v_cy + (V(std::sin((v_an).number())) * (v_d0 + (V(7) * v_u))))})});
                }
                v_segs({v_env, v_b, v_ACC({v_env}), maximum({V(1), (V(1.4) * v_u)}), (v_o * (V(1) - v_q)), V(false), L"round"_v});
            }
            return {};
        })}
    }));
    V v_CLIP = formula([=](Arguments ) mutable -> V {
        V v_p = list({});
        V v_seg = formula([=](Arguments args207) mutable -> V {
            V v_a = args207[0];
            V v_b = args207[1];
            for(V v_i = V(0); V(v_i <= V(6)); (v_i++)){
                verifyBudget();
                v_p.invoke(L"push"_k, {v_L2({v_a, v_b, (v_i / V(6))})});
            }
            return {};
        });
        V v_arc = formula([=](Arguments args208) mutable -> V {
            V v_cx = args208[0];
            V v_cy = args208[1];
            V v_r = args208[2];
            V v_a0 = args208[3];
            V v_a1 = args208[4];
            for(V v_i = V(0); V(v_i <= V(14)); (v_i++)){
                verifyBudget();
                V v_an = ((v_a0 + (((v_a1 - v_a0) * v_i) / V(14))) * v_DEG);
                v_p.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_an).number())) * v_r)), (v_cy + (V(std::sin((v_an).number())) * v_r))})});
            }
            return {};
        });
        v_seg({list({(-V(0.2)), V(0.95)}), list({(-V(0.2)), V(2.45)})});
        v_arc({V(0.05), V(2.45), V(0.25), V(180), V(0)});
        v_seg({list({V(0.3), V(2.45)}), list({V(0.3), V(0.42)})});
        v_arc({(-V(0.02)), V(0.42), V(0.32), V(0), (-V(180))});
        v_seg({list({(-V(0.34)), V(0.42)}), list({(-V(0.34)), V(2.62)})});
        v_arc({V(0.06), V(2.62), V(0.4), V(180), V(0)});
        v_seg({list({V(0.46), V(2.62)}), list({V(0.46), V(0.85)})});
        return v_p.invoke(L"map"_k, {formula([&](Arguments args209) mutable -> V {
            V item210 = args209[0];
            V v_x = item210[0u];
            V v_y = item210[1u];
            return list({v_x, (v_y - V(1.5))});
        })});
    })({});
    (v_DEF.at(L"paperClip"_k) = record({
        {L"name"_k, L"クリップ"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args211) mutable -> V {
            V v_env = args211[0];
            V v_bb0 = args211[1];
            V v_P = args211[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item212 = v_env;
            V v_W = item212[L"W"_k];
            V v_H = item212[L"H"_k];
            V v_sc = item212[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_S = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.035)), (V(22) * v_u), (V(40) * v_u)});
            V v_hc = (v_S * V(3.3));
            V v_low = ([&](V t)->V{return bool(t) ? V((v_H - v_bb[L"y1"_k]) > ((v_hc * V(1.2)) + v_m)) : t;})(V(!V(!v_P[L"low"_k])));
            V v_padP = (((v_hc * V(0.42)) + (V(10) * v_u)) + (v_bh({v_bb}) * V(0.03)));
            V v_Y = (v_low ? (v_bb[L"y1"_k] + v_padP) : maximum({((v_m * V(0.5)) + (v_hc * V(0.55))), (v_bb[L"y0"_k] - v_padP)}));
            V v_sy = (v_low ? V(1) : (-V(1)));
            V v_sx = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_Xc = root[L"clamp"_k]({(V(v_sx < V(0)) ? ((v_bb[L"x0"_k] - (V(26) * v_u)) - (v_bw({v_bb}) * V(0.02))) : ((v_bb[L"x1"_k] + (V(26) * v_u)) + (v_bw({v_bb}) * V(0.02)))), (v_m * V(0.5)), (v_W - (v_m * V(0.5)))});
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})});
            V v_L = minimum({(v_S * V(7)), maximum({(v_bw({v_bb}) * V(0.45)), (v_S * V(4))})});
            v_sheetCorner({v_env, v_Xc, v_Y, (-v_sx), (-v_sy), v_L, v_e, v_o});
            V v_cx = root[L"clamp"_k]({(v_Xc - ((v_sx * v_L) * V(0.42))), v_m, (v_W - v_m)});
            V v_tilt = (((v_sx * V(7)) + (root[L"rs"_k]({v_P[L"seed"_k], V(1)}) * V(5))) * v_DEG);
            V v_slide = (((V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.45))})})) * V(24)) * v_u);
            V v_cy = ((v_Y + (v_sy * (v_hc * V(0.12)))) - (v_sy * v_slide));
            V v_pts = v_xf({(v_low ? v_CLIP.invoke(L"map"_k, {formula([&](Arguments args213) mutable -> V {
                V item214 = args213[0];
                V v_x = item214[0u];
                V v_y = item214[1u];
                return list({v_x, (-v_y)});
            })}) : v_CLIP), v_cx, v_cy, v_tilt, v_S});
            V v_de = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.6))})});
            V v_wire = v_part({v_pts, V(0), v_de});
            v_stroke({v_env, v_wire, v_sc[L"fg"_k], maximum({V(1.4), (V(2.1) * v_u)}), (V(0.95) * v_o), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
            v_stroke({v_env, v_wire.invoke(L"map"_k, {formula([&](Arguments args215) mutable -> V {
                V item216 = args215[0];
                V v_x = item216[0u];
                V v_y = item216[1u];
                return list({(v_x - (V(0.8) * v_u)), (v_y - (V(0.8) * v_u))});
            })}), v_sc[L"bg"_k], maximum({V(1), (V(0.7) * v_u)}), (V(0.35) * v_o), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
            return {};
        })}
    }));
    (v_DEF.at(L"indexTabs"_k) = record({
        {L"name"_k, L"見出しタブ"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"bars"_v},
        {L"draw"_k, formula([=](Arguments args217) mutable -> V {
            V v_env = args217[0];
            V v_bb0 = args217[1];
            V v_P = args217[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item218 = v_env;
            V v_W = item218[L"W"_k];
            V v_H = item218[L"H"_k];
            V v_sc = item218[L"sc"_k];
            V v_ctx = item218[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_t0 = (minimum({([&](V t)->V{return bool(t) ? t : V(0);})(v_env[L"cut"_k][L"inDur"_k]), V(0.6)}) * V(0.9));
            V v_lt = (v_env[L"lt"_k] - v_t0);
            if(V(v_lt <= V(0))){
                return V{};
            }
            V v_n = V(5);
            V v_th = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.066)), (V(42) * v_u), (V(76) * v_u)});
            V v_tw = (v_th * V(0.8));
            V v_g = (V(6) * v_u);
            V v_fs = (v_FS({v_env}) * V(1.05));
            V v_edges = (v_P[L"right"_k] ? list({L"r"_v, L"l"_v}) : list({L"l"_v, L"r"_v})).invoke(L"concat"_k, {list({L"t"_v, L"b"_v})});
            V v_span = ((v_n * v_th) + ((v_n - V(1)) * v_g));
            V v_pick = V(nullptr);
            V sourceentry219 = v_edges;
            for(V entry219 : sourceentry219.each()){
                verifyBudget();
                V v_ed = entry219;
                V v_vertE = ([&](V t)->V{return bool(t) ? t : V(v_ed == L"r"_v);})(V(v_ed == L"l"_v));
                V v_mid = (v_vertE ? (v_H * (v_P[L"low"_k] ? V(0.58) : V(0.42))) : (v_W / V(2)));
                V v_depth = (v_tw + (V(22) * v_u));
                V v_box = (V(v_ed == L"l"_v) ? list({V(0), (v_mid - (v_span / V(2))), v_depth, (v_mid + (v_span / V(2)))}) : (V(v_ed == L"r"_v) ? list({(v_W - v_depth), (v_mid - (v_span / V(2))), v_W, (v_mid + (v_span / V(2)))}) : (V(v_ed == L"t"_v) ? list({(v_mid - (v_span / V(2))), V(0), (v_mid + (v_span / V(2))), v_depth}) : list({(v_mid - (v_span / V(2))), (v_H - v_depth), (v_mid + (v_span / V(2))), v_H}))));
                if(([&](V t)->V{return bool(t) ? V(!v_hitBB({v_box[V(0)], v_box[V(1)], v_box[V(2)], v_box[V(3)], v_bb, (V(26) * v_u)})) : t;})(V((v_vertE ? v_H : v_W) > (v_span + (V(40) * v_u))))){
                    (v_pick = record({{L"ed"_k, v_ed}, {L"vertE"_k, v_vertE}, {L"mid"_k, v_mid}}));
                    break;
                }
            }
            if(V(!v_pick)){
                return V{};
            }
            V item220 = v_pick;
            V v_ed = item220[L"ed"_k];
            V v_vertE = item220[L"vertE"_k];
            V v_mid = item220[L"mid"_k];
            V v_cur = ((((v_env[L"cut"_k][L"line"_k] | V(0)) % v_n) + v_n) % v_n);
            V v_labs = list({list({L"01"_v, L"02"_v, L"03"_v, L"04"_v, L"05"_v}), list({L"あ"_v, L"か"_v, L"さ"_v, L"た"_v, L"な"_v}), list({L"A"_v, L"B"_v, L"C"_v, L"D"_v, L"E"_v})})[((v_P[L"v"_k] | V(0)) % V(3))];
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - (v_i * V(0.06))) / V(0.35))}), V(1.3)});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_isC = V(v_i == v_cur);
                V v_d = ((v_tw + (v_isC ? (V(16) * v_u) : V(0))) * v_q);
                V v_along = ((v_mid - (v_span / V(2))) + (v_i * (v_th + v_g)));
                V v_x;
                V v_y;
                V v_w;
                V v_h;
                if(V(v_ed == L"l"_v)){
                    (v_x = ((-V(12)) * v_u));
                    (v_y = v_along);
                    (v_w = (v_d + (V(12) * v_u)));
                    (v_h = v_th);
                }else{
                    if(V(v_ed == L"r"_v)){
                        (v_x = (v_W - v_d));
                        (v_y = v_along);
                        (v_w = (v_d + (V(12) * v_u)));
                        (v_h = v_th);
                    }else{
                        if(V(v_ed == L"t"_v)){
                            (v_x = v_along);
                            (v_y = ((-V(12)) * v_u));
                            (v_w = v_th);
                            (v_h = (v_d + (V(12) * v_u)));
                        }else{
                            (v_x = v_along);
                            (v_y = (v_H - v_d));
                            (v_w = v_th);
                            (v_h = (v_d + (V(12) * v_u)));
                        }
                    }
                }
                V v_col = (v_isC ? v_ACC({v_env}) : v_sc[L"dim"_k]);
                v_rrFill({v_env, v_x, v_y, v_w, v_h, (V(6) * v_u), v_col, ((v_isC ? V(0.95) : V(0.9)) * v_o)});
                if(V(!v_isC)){
                    v_rrStroke({v_env, v_x, v_y, v_w, v_h, (V(6) * v_u), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.7) * v_o)});
                }
                V v_tx = (V(v_ed == L"l"_v) ? (v_d - (v_tw * V(0.5))) : (V(v_ed == L"r"_v) ? ((v_W - v_d) + (v_tw * V(0.5))) : (v_x + (v_th / V(2)))));
                V v_ty = (V(v_ed == L"t"_v) ? (v_d - (v_tw * V(0.5))) : (V(v_ed == L"b"_v) ? ((v_H - v_d) + (v_tw * V(0.5))) : (v_y + (v_th / V(2)))));
                V v_tc = (v_isC ? (V(root[L"lum"_k]({v_col}) > V(0.55)) ? L"#000000"_v : v_sc[L"bg"_k]) : v_sc[L"fg"_k]);
                v_label({v_env, v_labs[v_i], v_tx, v_ty, record({{L"size"_k, (v_fs * (V(v_labs[v_i][L"length"_k] > V(1)) ? V(1) : V(1.15)))}, {L"font"_k, (V(v_labs[v_i][L"length"_k] > V(1)) ? v_monoF({v_env}) : v_bodyF({v_env}))}, {L"align"_k, L"center"_v}, {L"color"_k, v_tc}, {L"alpha"_k, (v_o * root[L"clamp"_k]({((v_q - V(0.5)) * V(2))}))}, {L"track"_k, V(0.04)}})});
            }
            V v_ge = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.5))})});
            V v_L = (((v_vertE ? v_H : v_W) * V(0.5)) * v_ge);
            V v_pe = (V(v_ed == L"l"_v) ? list({list({(V(1.5) * v_u), (v_mid - v_L)}), list({(V(1.5) * v_u), (v_mid + v_L)})}) : (V(v_ed == L"r"_v) ? list({list({(v_W - (V(1.5) * v_u)), (v_mid - v_L)}), list({(v_W - (V(1.5) * v_u)), (v_mid + v_L)})}) : (V(v_ed == L"t"_v) ? list({list({(v_mid - v_L), (V(1.5) * v_u)}), list({(v_mid + v_L), (V(1.5) * v_u)})}) : list({list({(v_mid - v_L), (v_H - (V(1.5) * v_u))}), list({(v_mid + v_L), (v_H - (V(1.5) * v_u))})}))));
            v_stroke({v_env, v_pe, v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.5) * v_o)});
            return {};
        })}
    }));
    (v_DEF.at(L"vines"_k) = record({
        {L"name"_k, L"蔓"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"leaders"_v},
        {L"draw"_k, formula([=](Arguments args221) mutable -> V {
            V v_env = args221[0];
            V v_bb0 = args221[1];
            V v_P = args221[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item222 = v_env;
            V v_W = item222[L"W"_k];
            V v_H = item222[L"H"_k];
            V v_sc = item222[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_nV = (v_P[L"big"_k] ? V(2) : V(1));
            V v_ac = v_ACC({v_env});
            V v_leafC = root[L"mix"_k]({v_ac, v_sc[L"fg"_k], V(0.15)});
            for(V v_v = V(0); V(v_v < v_nV); (v_v++)){
                verifyBudget();
                V v_sx = ((v_P[L"right"_k] ? V(1) : (-V(1))) * (v_v ? (-V(1)) : V(1)));
                V v_sy = ((v_P[L"low"_k] ? V(1) : (-V(1))) * (v_v ? (-V(1)) : V(1)));
                V v_x0 = (V(v_sx > V(0)) ? (v_W - (v_W * V(0.08))) : (v_W * V(0.08)));
                V v_y0 = (V(v_sy > V(0)) ? (v_H + (V(4) * v_u)) : ((-V(4)) * v_u));
                V v_th = V(std::atan2(((-v_sy)).number(), (((-v_sx) * V(0.55))).number()));
                V v_x = v_x0;
                V v_y = v_y0;
                V v_step = (V(7) * v_u);
                V v_Lmax = (minimum({v_W, v_H}) * V(0.62));
                V v_pts = list({list({v_x, v_y})});
                V v_seed = (v_P[L"seed"_k] + (v_v * V(17)));
                for(V v_s = V(0); ([&](V t)->V{return bool(t) ? V(v_pts[L"length"_k] < V(200)) : t;})(V(v_s < v_Lmax)); (v_s += v_step)){
                    verifyBudget();
                    (v_th += ((V(std::sin((((v_s / (V(90) * v_u)) + (v_seed % V(7)))).number())) * V(0.05)) + (root[L"noise1"_k]({(v_s / (V(60) * v_u)), v_seed}) * V(0.03))));
                    (v_x += (V(std::cos((v_th).number())) * v_step));
                    (v_y += (V(std::sin((v_th).number())) * v_step));
                    if(([&](V t)->V{return bool(t) ? t : V(v_y > (v_H + V(8)));})(([&](V t)->V{return bool(t) ? t : V(v_y < (-V(8)));})(([&](V t)->V{return bool(t) ? t : V(v_x > (v_W - V(4)));})(([&](V t)->V{return bool(t) ? t : V(v_x < V(4));})(V(v_clearOf({v_bb, v_x, v_y, (V(22) * v_u), V(1)}) < V(1))))))){
                        break;
                    }
                    v_pts.invoke(L"push"_k, {list({v_x, v_y})});
                }
                if(V(v_pts[L"length"_k] < V(6))){
                    continue;
                }
                V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_v * V(0.12))) / V(1))})});
                V v_sway = ((V(std::sin((((v_env[L"ltb"_k] * V(0.9)) + v_v)).number())) * V(1.2)) * v_DEG);
                V v_T = v_xf({v_pts.invoke(L"map"_k, {formula([&](Arguments args223) mutable -> V {
                    V item224 = args223[0];
                    V v_px = item224[0u];
                    V v_py = item224[1u];
                    return list({(v_px - v_x0), (v_py - v_y0)});
                })}), v_x0, v_y0, v_sway});
                V v_stem = v_part({v_T, V(0), v_e});
                v_stroke({v_env, v_stem, v_sc[L"fg"_k], maximum({V(1.2), (V(1.7) * v_u)}), (V(0.9) * v_o), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
                V v_Ltot = v_T[L"length"_k];
                V v_leaves = list({});
                V v_curls = list({});
                for(V v_k = V(1); V(v_k < V(12)); (v_k++)){
                    verifyBudget();
                    V v_f = ((v_k / V(12)) + (root[L"rs"_k]({v_seed, v_k, V(1)}) * V(0.02)));
                    if(V(v_f > v_e)){
                        break;
                    }
                    V v_p = v_along({v_T, v_f});
                    V v_side = ((v_k % V(2)) ? V(1) : (-V(1)));
                    V v_grow = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_e - v_f) / V(0.12))}), V(1.8)});
                    if(V((v_k % V(4)) == V(3))){
                        V v_cp = list({});
                        V v_an0 = (v_p[L"ang"_k] + (v_side * V(1.2)));
                        V v_R0 = (V(12) * v_u);
                        V v_cx = (v_p[L"x"_k] + (V(std::cos((v_an0).number())) * v_R0));
                        V v_cy = (v_p[L"y"_k] + (V(std::sin((v_an0).number())) * v_R0));
                        for(V v_i = V(0); V(v_i <= V(20)); (v_i++)){
                            verifyBudget();
                            V v_t = (v_i / V(20));
                            V v_an = ((v_an0 + V(3.141592653589793)) + ((v_side * v_t) * V(8)));
                            V v_r = (v_R0 * (V(1) - (v_t * V(0.85))));
                            v_cp.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_an).number())) * v_r)), (v_cy + (V(std::sin((v_an).number())) * v_r))})});
                        }
                        v_curls.invoke(L"push"_k, {v_part({v_cp, V(0), v_grow})});
                        continue;
                    }
                    V v_Ll = (((V(17) + (root[L"r"_k]({v_seed, v_k, V(2)}) * V(12))) * v_u) * v_grow);
                    V v_an = (v_p[L"ang"_k] + (v_side * V(0.95)));
                    V v_c = V(std::cos((v_an).number()));
                    V v_s = V(std::sin((v_an).number()));
                    V v_leaf = list({});
                    for(V v_i = V(0); V(v_i <= V(10)); (v_i++)){
                        verifyBudget();
                        V v_t = (v_i / V(10));
                        v_leaf.invoke(L"push"_k, {list({(v_t * v_Ll), ((V(std::sin(((v_t * V(3.141592653589793))).number())) * v_Ll) * V(0.3))})});
                    }
                    for(V v_i = V(10); V(v_i >= V(0)); (v_i--)){
                        verifyBudget();
                        V v_t = (v_i / V(10));
                        v_leaf.invoke(L"push"_k, {list({(v_t * v_Ll), (((-V(std::sin(((v_t * V(3.141592653589793))).number()))) * v_Ll) * V(0.3))})});
                    }
                    v_leaves.invoke(L"push"_k, {v_leaf.invoke(L"map"_k, {formula([&](Arguments args225) mutable -> V {
                        V item226 = args225[0];
                        V v_lx = item226[0u];
                        V v_ly = item226[1u];
                        return list({((v_p[L"x"_k] + (v_lx * v_c)) - (v_ly * v_s)), ((v_p[L"y"_k] + (v_lx * v_s)) + (v_ly * v_c))});
                    })})});
                }
                v_polys({v_env, v_leaves, v_leafC, (V(0.9) * v_o)});
                v_strokes({v_env, v_curls, v_sc[L"fg"_k], maximum({V(1), (V(1.2) * v_u)}), (V(0.85) * v_o), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
                if(([&](V t)->V{return bool(t) ? V(v_e < V(1)) : t;})(v_stem[L"length"_k])){
                    V v_q = v_stem[(v_stem[L"length"_k] - V(1))];
                    v_env.invoke(L"circle"_k, {v_q[V(0)], v_q[V(1)], (V(2.4) * v_u), v_ac, V(nullptr), V(0), v_o, V(false)});
                }
            }
            return {};
        })}
    }));
    bindFormula(v_cloudOutline, [=](Arguments args227) mutable -> V {
        V v_cx = args227[0];
        V v_by = args227[1];
        V v_Wc = args227[2];
        V v_seed = args227[3];
        V v_cs = list({list({(-V(0.38)), V(0.15), V(0.3)}), list({(-V(0.21)), V(0.22), V(0.5)}), list({V(0.02), V(0.26), V(0.75)}), list({V(0.23), V(0.2), V(0.5)}), list({V(0.39), V(0.13), V(0.3)}), list({(-V(0.07)), V(0.19), V(1.35)})}).invoke(L"map"_k, {formula([&](Arguments args228) mutable -> V {
            V item229 = args228[0];
            V v_fx = item229[0u];
            V v_fr = item229[1u];
            V v_fy = item229[2u];
            V v_i = args228[1];
            V v_r = ((v_fr * v_Wc) * (V(0.9) + (V(0.2) * root[L"r"_k]({v_seed, v_i, V(1)}))));
            return list({(v_cx + (v_fx * v_Wc)), (v_by - (v_r * v_fy)), v_r});
        })});
        V v_runs = list({});
        V sourceentry230 = v_cs;
        for(V entry230 : sourceentry230.each()){
            verifyBudget();
            V item231 = entry230;
            V v_x = item231[0u];
            V v_y = item231[1u];
            V v_r = item231[2u];
            V v_cur = V(nullptr);
            for(V v_i = V(0); V(v_i <= V(40)); (v_i++)){
                verifyBudget();
                V v_an = (V(3.141592653589793) + ((v_i / V(40)) * V(3.141592653589793)));
                V v_px = (v_x + (V(std::cos((v_an).number())) * v_r));
                V v_py = (v_y + (V(std::sin((v_an).number())) * v_r));
                V v_hidden = ([&](V t)->V{return bool(t) ? t : v_cs.invoke(L"some"_k, {formula([&](Arguments args232) mutable -> V {
                    V v_c = args232[0];
                    return ([&](V t)->V{return bool(t) ? V(V(std::hypot(((v_px - v_c[V(0)])).number(), ((v_py - v_c[V(1)])).number())) < (v_c[V(2)] - V(0.5))) : t;})(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c[V(1)] != v_y);})(V(v_c[V(0)] != v_x)) : t;})(V(v_c != V{})));
                })});})(V(v_py > v_by));
                if(v_hidden){
                    (v_cur = V(nullptr));
                    continue;
                }
                if(V(!v_cur)){
                    (v_cur = list({}));
                    v_runs.invoke(L"push"_k, {v_cur});
                }
                v_cur.invoke(L"push"_k, {list({v_px, v_py})});
            }
            (v_cur = V(nullptr));
            for(V v_i = V(0); V(v_i <= V(20)); (v_i++)){
                verifyBudget();
                V v_an = ((v_i / V(20)) * V(3.141592653589793));
                V v_px = (v_x + (V(std::cos((v_an).number())) * v_r));
                V v_py = (v_y + (V(std::sin((v_an).number())) * v_r));
                V v_hidden = ([&](V t)->V{return bool(t) ? t : v_cs.invoke(L"some"_k, {formula([&](Arguments args233) mutable -> V {
                    V v_c = args233[0];
                    return ([&](V t)->V{return bool(t) ? V(V(std::hypot(((v_px - v_c[V(0)])).number(), ((v_py - v_c[V(1)])).number())) < (v_c[V(2)] - V(0.5))) : t;})(([&](V t)->V{return bool(t) ? t : V(v_c[V(1)] != v_y);})(V(v_c[V(0)] != v_x)));
                })});})(V(v_py > v_by));
                if(v_hidden){
                    (v_cur = V(nullptr));
                    continue;
                }
                if(V(!v_cur)){
                    (v_cur = list({}));
                    v_runs.invoke(L"push"_k, {v_cur});
                }
                v_cur.invoke(L"push"_k, {list({v_px, v_py})});
            }
        }
        V v_xl = V(1000000000);
        V v_xr = (-V(1000000000));
        V sourceentry234 = v_cs;
        for(V entry234 : sourceentry234.each()){
            verifyBudget();
            V item235 = entry234;
            V v_x = item235[0u];
            V v_y = item235[1u];
            V v_r = item235[2u];
            if(V((v_by - v_y) < v_r)){
                V v_d = V(std::sqrt((((v_r * v_r) - ((v_by - v_y) * (v_by - v_y)))).number()));
                (v_xl = minimum({v_xl, (v_x - v_d)}));
                (v_xr = maximum({v_xr, (v_x + v_d)}));
            }
        }
        return record({{L"runs"_k, v_runs}, {L"base"_k, list({list({v_xl, v_by}), list({v_xr, v_by})})}, {L"circles"_k, v_cs}});
    });
    (v_DEF.at(L"cloudPuffs"_k) = record({
        {L"name"_k, L"雲"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"blobs"_v},
        {L"draw"_k, formula([=](Arguments args236) mutable -> V {
            V v_env = args236[0];
            V v_bb0 = args236[1];
            V v_P = args236[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item237 = v_env;
            V v_W = item237[L"W"_k];
            V v_sc = item237[L"sc"_k];
            V v_ctx = item237[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fr = v_freeRects({v_env, v_bb, (V(20) * v_u)}).invoke(L"filter"_k, {formula([&](Arguments args238) mutable -> V {
                V v_r = args238[0];
                return ([&](V t)->V{return bool(t) ? t : V(v_r[L"h"_k] > v_r[L"w"_k]);})(([&](V t)->V{return bool(t) ? t : V(v_r[L"side"_k] == L"b"_v);})(V(v_r[L"side"_k] == L"t"_v)));
            })});
            if(V(!v_fr[L"length"_k])){
                return V{};
            }
            V v_reg = v_fr[V(0)];
            V v_n = (V(2) + ((v_P[L"n"_k] | V(0)) % V(2)));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args239) mutable -> V {
                    V v_k = args239[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_Wc = minimum({root[L"clamp"_k]({((v_reg[L"w"_k] * V(0.42)) * (V(0.6) + (V(0.4) * v_r({V(1)})))), (V(90) * v_u), (V(260) * v_u)}), (v_reg[L"h"_k] / V(0.56))});
                if(V(v_Wc < (V(50) * v_u))){
                    continue;
                }
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.12))) / V(0.45))}), V(1.5)});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_Wq = (v_Wc * (V(0.6) + (V(0.4) * v_q)));
                V v_lane = ((v_i + V(0.5)) / v_n);
                V v_dir = ((v_P[L"right"_k] ? V(1) : (-V(1))) * ((v_i % V(2)) ? (-V(1)) : V(1)));
                V v_cx = v_wrap({((v_reg[L"x"_k] + (v_reg[L"w"_k] * (v_lane + ((v_r({V(2)}) - V(0.5)) * V(0.25))))) + (((v_dir * v_env[L"ltb"_k]) * (V(6) + (v_r({V(3)}) * V(8)))) * v_u)), (v_reg[L"x"_k] - (v_Wc * V(0.2))), (v_reg[L"w"_k] + (v_Wc * V(0.4)))});
                V v_by = (((v_reg[L"y"_k] + (v_Wc * V(0.52))) + (maximum({V(0), (v_reg[L"h"_k] - (v_Wc * V(0.56)))}) * v_r({V(4)}))) + ((V(std::sin((((v_env[L"ltb"_k] * V(0.8)) + v_i)).number())) * V(2)) * v_u));
                if(([&](V t)->V{return bool(t) ? t : V((v_cx + (v_Wc * V(0.6))) > ((v_reg[L"x"_k] + v_reg[L"w"_k]) + (v_Wc * V(0.1))));})(V((v_cx - (v_Wc * V(0.6))) < (v_reg[L"x"_k] - (v_Wc * V(0.1)))))){
                    continue;
                }
                V v_cl = v_cloudOutline({v_cx, v_by, v_Wq, (v_P[L"seed"_k] + v_i)});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(v_cx - (v_Wq * V(2))), (v_by - (v_Wq * V(2))), (v_Wq * V(4)), (v_Wq * V(2))});
                v_ctx.invoke(L"clip"_k);
                (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_o));
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"dim"_k]);
                v_ctx.invoke(L"beginPath"_k);
                V sourceentry240 = v_cl[L"circles"_k];
                for(V entry240 : sourceentry240.each()){
                    verifyBudget();
                    V item241 = entry240;
                    V v_x = item241[0u];
                    V v_y = item241[1u];
                    V v_rr = item241[2u];
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_rr), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_rr, V(0), v_TAU});
                }
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
                v_strokes({v_env, v_cl[L"runs"_k], v_sc[L"fg"_k], maximum({V(1.2), (V(1.6) * v_u)}), (V(0.9) * v_o), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
                if(V(v_cl[L"base"_k][V(0)][V(0)] < V(100000000))){
                    v_stroke({v_env, v_cl[L"base"_k], v_sc[L"fg"_k], maximum({V(1.2), (V(1.6) * v_u)}), (V(0.9) * v_o), V(false), record({{L"cap"_k, L"round"_v}})});
                }
                V v_c0 = v_cl[L"circles"_k][V(2)];
                v_stroke({v_env, v_arcP({(v_c0[V(0)] - (v_c0[V(2)] * V(0.1))), (v_c0[V(1)] + (v_c0[V(2)] * V(0.12))), (v_c0[V(2)] * V(0.55)), V(200), V(290), V(16)}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.6) * v_o), V(false), record({{L"cap"_k, L"round"_v}})});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"starField"_k) = record({
        {L"name"_k, L"星空"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"dots"_v},
        {L"draw"_k, formula([=](Arguments args242) mutable -> V {
            V v_env = args242[0];
            V v_bb = args242[1];
            V v_P = args242[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V item243 = v_env;
            V v_W = item243[L"W"_k];
            V v_H = item243[L"H"_k];
            V v_sc = item243[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_dk = v_dark({v_env});
            V v_col = (v_dk ? v_sc[L"fg"_k] : v_sc[L"sub"_k]);
            V v_k = (v_dk ? V(1) : V(0.7));
            V v_N = minimum({V(160), (V(90) + ((v_P[L"n"_k] | V(0)) * V(25)))});
            V v_b = list({list({}), list({}), list({})});
            V v_bright = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args244) mutable -> V {
                    V v_j = args244[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_j});
                });
                V v_f = root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r({V(1)}) * V(0.5))) / V(0.3))});
                if(V(v_f <= V(0))){
                    continue;
                }
                V v_x = (v_r({V(2)}) * v_W);
                V v_y = (v_r({V(3)}) * v_H);
                V v_tw = (V(0.5) + (V(0.5) * V(std::sin((((v_env[L"ltb"_k] * (V(1.5) + (v_r({V(4)}) * V(3)))) + (v_r({V(5)}) * V(6)))).number()))));
                V v_lvl = (V(v_r({V(6)}) < V(0.6)) ? V(0) : (V(v_r({V(6)}) < V(0.9)) ? V(1) : V(2)));
                v_b[v_lvl].invoke(L"push"_k, {list({v_x, v_y, (((list({V(1.2), V(1.9), V(2.8)})[v_lvl] * v_u) * (V(0.6) + (V(0.4) * v_tw))) * v_f)})});
                if(([&](V t)->V{return bool(t) ? V(v_r({V(7)}) < V(0.5)) : t;})(V(v_lvl == V(2)))){
                    v_bright.invoke(L"push"_k, {list({v_x, v_y, (v_tw * v_f)})});
                }
            }
            v_dots({v_env, v_b[V(0)], v_col, ((V(0.45) * v_o) * v_k)});
            v_dots({v_env, v_b[V(1)], v_col, ((V(0.65) * v_o) * v_k)});
            v_dots({v_env, v_b[V(2)], v_col, ((V(0.9) * v_o) * v_k)});
            V sourceentry245 = v_bright;
            for(V entry245 : sourceentry245.each()){
                verifyBudget();
                V item246 = entry245;
                V v_x = item246[0u];
                V v_y = item246[1u];
                V v_tw = item246[2u];
                V v_L = ((V(7) + (V(7) * v_tw)) * v_u);
                v_segs({v_env, list({list({(v_x - v_L), v_y, (v_x + v_L), v_y}), list({v_x, (v_y - v_L), v_x, (v_y + v_L)})}), v_col, maximum({V(1), (V(0.8) * v_u)}), (((V(0.5) * v_tw) * v_o) * v_k)});
            }
            V v_T = V(2.4);
            V v_ph = ((v_env[L"ltb"_k] - V(0.6)) - (v_P[L"r"_k] * V(0.8)));
            if(V(v_ph < V(0))){
                return V{};
            }
            V v_cyc = V(std::floor(((v_ph / v_T)).number()));
            V v_t = ((v_ph - (v_cyc * v_T)) / V(0.55));
            if(V(v_t > V(1))){
                return V{};
            }
            V v_sx0 = (v_W * root[L"rr"_k]({V(0.15), V(0.85), v_P[L"seed"_k], v_cyc, V(1)}));
            V v_sy0 = (v_H * root[L"rr"_k]({V(0.05), V(0.4), v_P[L"seed"_k], v_cyc, V(2)}));
            V v_ang = ((V(root[L"r"_k]({v_P[L"seed"_k], v_cyc, V(3)}) < V(0.5)) ? V(25) : V(155)) * v_DEG);
            V v_Ls = (minimum({v_W, v_H}) * V(0.35));
            V v_hx = (v_sx0 + ((V(std::cos((v_ang).number())) * v_Ls) * v_E[L"outCubic"_k]({v_t})));
            V v_hy = (v_sy0 + ((V(std::sin((v_ang).number())) * v_Ls) * v_E[L"outCubic"_k]({v_t})));
            V v_tail = ((v_Ls * V(0.35)) * V(std::sin(((V(3.141592653589793) * v_t)).number())));
            for(V v_s = V(0); V(v_s < V(6)); (v_s++)){
                verifyBudget();
                V v_a0 = (v_s / V(6));
                V v_a1 = ((v_s + V(1)) / V(6));
                v_segs({v_env, list({list({(v_hx - ((V(std::cos((v_ang).number())) * v_tail) * v_a0)), (v_hy - ((V(std::sin((v_ang).number())) * v_tail) * v_a0)), (v_hx - ((V(std::cos((v_ang).number())) * v_tail) * v_a1)), (v_hy - ((V(std::sin((v_ang).number())) * v_tail) * v_a1))})}), v_col, ((V(1.4) * v_u) * (V(1) - v_a0)), (((V(0.8) * (V(1) - v_a0)) * v_o) * v_k), V(false), L"round"_v});
            }
            return {};
        })}
    }));
    V v_MOON_NAMES = list({L"新月"_v, L"三日月"_v, L"上弦"_v, L"十三夜"_v, L"満月"_v, L"居待月"_v, L"下弦"_v, L"有明"_v});
    (v_DEF.at(L"moonPhases"_k) = record({
        {L"name"_k, L"月齢"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"dots"_v},
        {L"draw"_k, formula([=](Arguments args247) mutable -> V {
            V v_env = args247[0];
            V v_bb0 = args247[1];
            V v_P = args247[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item248 = v_env;
            V v_W = item248[L"W"_k];
            V v_H = item248[L"H"_k];
            V v_sc = item248[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_n = V(8);
            V v_fs = (v_FS({v_env}) * V(0.95));
            V v_r = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.025)), (V(14) * v_u), (V(27) * v_u)});
            V v_dx = (v_r * V(2.8));
            if(V(((v_dx * (v_n - V(1))) + (v_r * V(2))) > (v_W - (V(2) * v_m)))){
                (v_dx = (((v_W - (V(2) * v_m)) - (v_r * V(2))) / (v_n - V(1))));
                (v_r = minimum({v_r, (v_dx / V(2.6))}));
            }
            V v_w = ((v_dx * (v_n - V(1))) + (v_r * V(2)));
            V v_h = ((v_r * V(2)) + (v_fs * V(2.6)));
            V v_gap = (V(26) * v_u);
            V v_above = (v_P[L"low"_k] ? V(false) : V(true));
            V v_y0 = (v_above ? ((v_bb[L"y0"_k] - v_gap) - v_h) : (v_bb[L"y1"_k] + v_gap));
            if(([&](V t)->V{return bool(t) ? t : V((v_y0 + v_h) > (v_H - (v_m * V(0.6))));})(V(v_y0 < (v_m * V(0.6))))){
                (v_y0 = (v_above ? (v_bb[L"y1"_k] + v_gap) : ((v_bb[L"y0"_k] - v_gap) - v_h)));
            }
            V v_sp = record({{L"x"_k, root[L"clamp"_k]({(((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)) - (v_w / V(2))), v_m, ((v_W - v_m) - v_w)})}, {L"y"_k, v_y0}, {L"ok"_k, V(true)}});
            if(([&](V t)->V{return bool(t) ? t : V((v_y0 + v_h) > (v_H - (v_m * V(0.4))));})(V(v_y0 < (v_m * V(0.4))))){
                (v_sp = v_spot({v_env, v_bb, v_w, v_h, v_P, v_gap}));
            }
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_cy = (v_sp[L"y"_k] + v_r);
            V v_ac = v_ACC({v_env});
            V v_target = (root[L"h"_k]({v_env[L"cut"_k][L"seed"_k], V(3)}) % v_n);
            V v_sel = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.25)) / V(0.7))})}) * v_target);
            V v_outl = list({});
            V v_lit = list({});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_k * V(0.05))) / V(0.3))}), V(1.8)});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_cx = ((v_sp[L"x"_k] + v_r) + (v_k * v_dx));
                V v_rr = (v_r * v_q);
                V v_p = (v_k / v_n);
                V v_f = ((V(1) - V(std::cos(((v_p * v_TAU)).number()))) / V(2));
                V v_wax = V(v_p <= V(0.5));
                v_outl.invoke(L"push"_k, {list({v_cx, v_cy, v_rr})});
                if(V(v_f > V(0.02))){
                    V v_kx = (V(1) - (V(2) * v_f));
                    V v_pts = list({});
                    for(V v_i = V(0); V(v_i <= V(16)); (v_i++)){
                        verifyBudget();
                        V v_t = (((-V(90)) + ((V(180) * v_i) / V(16))) * v_DEG);
                        v_pts.invoke(L"push"_k, {list({(v_cx + (((v_wax ? V(1) : (-V(1))) * V(std::cos((v_t).number()))) * v_rr)), (v_cy + (V(std::sin((v_t).number())) * v_rr))})});
                    }
                    for(V v_i = V(16); V(v_i >= V(0)); (v_i--)){
                        verifyBudget();
                        V v_t = (((-V(90)) + ((V(180) * v_i) / V(16))) * v_DEG);
                        v_pts.invoke(L"push"_k, {list({(v_cx + ((((v_wax ? V(1) : (-V(1))) * v_kx) * V(std::cos((v_t).number()))) * v_rr)), (v_cy + (V(std::sin((v_t).number())) * v_rr))})});
                    }
                    v_lit.invoke(L"push"_k, {v_pts});
                }
            }
            v_rings({v_env, v_outl, v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.8) * v_a)});
            v_polys({v_env, v_lit, v_sc[L"fg"_k], (V(0.92) * v_a)});
            V v_hx = ((v_sp[L"x"_k] + v_r) + (v_sel * v_dx));
            v_env.invoke(L"circle"_k, {v_hx, v_cy, (v_r * V(1.45)), V(nullptr), v_ac, maximum({V(1.2), (V(1.6) * v_u)}), (v_a * v_inE({v_env, V(0.3), V(0.2)})), V(false)});
            v_segs({v_env, list({list({v_sp[L"x"_k], (v_cy + (v_r * V(1.8))), (v_sp[L"x"_k] + (v_w * v_inE({v_env, V(0.5), V(0.1)}))), (v_cy + (v_r * V(1.8)))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.5) * v_a)});
            v_segs({v_env, list({list({v_hx, ((v_cy + (v_r * V(1.8))) - (V(3) * v_u)), v_hx, ((v_cy + (v_r * V(1.8))) + (V(3) * v_u))})}), v_ac, maximum({V(1), (V(1.4) * v_u)}), v_a});
            V v_done = root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.9)) / V(0.3))});
            v_label({v_env, v_MOON_NAMES[round(v_sel)], v_hx, ((v_cy + (v_r * V(1.8))) + (v_fs * V(1.1))), record({{L"font"_k, v_serifF({v_env})}, {L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * (V(0.5) + (V(0.5) * v_done)))}, {L"track"_k, V(0.2)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"sunRays"_k) = record({
        {L"name"_k, L"陽射し"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"stripes"_v},
        {L"draw"_k, formula([=](Arguments args249) mutable -> V {
            V v_env = args249[0];
            V v_bb = args249[1];
            V v_P = args249[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V item250 = v_env;
            V v_W = item250[L"W"_k];
            V v_H = item250[L"H"_k];
            V v_sc = item250[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_bottom = V(((v_P[L"v"_k] | V(0)) % V(3)) == V(2));
            V v_cx = (v_bottom ? (v_W / V(2)) : (v_P[L"right"_k] ? (v_W + (v_W * V(0.02))) : ((-v_W) * V(0.02))));
            V v_cy = (v_bottom ? (v_H + (v_H * V(0.08))) : (v_P[L"low"_k] ? (v_H + (v_H * V(0.03))) : ((-v_H) * V(0.03))));
            V v_N = (V(16) + ((v_P[L"n"_k] | V(0)) * V(4)));
            V v_R = (V(std::hypot((v_W).number(), (v_H).number())) * V(1.05));
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.8))})});
            V v_rot = (((v_P[L"r"_k] * V(30)) + ((v_env[L"ltb"_k] * V(2.2)) * (v_P[L"right"_k] ? (-V(1)) : V(1)))) * v_DEG);
            V v_list = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_a0 = (v_rot + ((v_i / v_N) * v_TAU));
                V v_a1 = (v_a0 + ((v_TAU / v_N) * V(0.5)));
                v_list.invoke(L"push"_k, {list({list({v_cx, v_cy}), list({(v_cx + ((V(std::cos((v_a0).number())) * v_R) * v_e)), (v_cy + ((V(std::sin((v_a0).number())) * v_R) * v_e))}), list({(v_cx + ((V(std::cos((v_a1).number())) * v_R) * v_e)), (v_cy + ((V(std::sin((v_a1).number())) * v_R) * v_e))})})});
            }
            V v_dk = v_dark({v_env});
            v_polys({v_env, v_list, (v_P[L"accent"_k] ? v_ACC({v_env}) : v_sc[L"dim"_k]), ((v_P[L"accent"_k] ? (v_dk ? V(0.07) : V(0.09)) : (v_dk ? V(0.45) : V(0.6))) * v_o)});
            V v_R0 = ((minimum({v_W, v_H}) * V(0.13)) * v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))}), V(1.4)}));
            V v_ac = v_ACC({v_env});
            v_env.invoke(L"circle"_k, {v_cx, v_cy, v_R0, V(nullptr), v_ac, maximum({V(1), (V(1.4) * v_u)}), (V(0.5) * v_o), V(false)});
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R0 * V(1.18)), V(nullptr), v_ac, maximum({V(1), v_u}), (V(0.25) * v_o), V(false)});
            v_dots({v_env, list({list({v_cx, v_cy, (v_R0 * V(0.8))})}), v_ac, (V(0.12) * v_o)});
            return {};
        })}
    }));
    (v_DEF.at(L"rainRipples"_k) = record({
        {L"name"_k, L"雨の波紋"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"rings"_v},
        {L"draw"_k, formula([=](Arguments args251) mutable -> V {
            V v_env = args251[0];
            V v_bb = args251[1];
            V v_P = args251[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V item252 = v_env;
            V v_W = item252[L"W"_k];
            V v_H = item252[L"H"_k];
            V v_sc = item252[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = (v_outE({v_env}) * v_inE({v_env, V(0.4), V(0), v_E[L"outCubic"_k]}));
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_dk = v_dark({v_env});
            V v_col = (v_dk ? v_sc[L"fg"_k] : v_sc[L"sub"_k]);
            V v_k = (v_dk ? V(0.55) : V(0.6));
            V v_N = (V(9) + ((v_P[L"n"_k] | V(0)) * V(3)));
            V v_y0 = (v_H * V(0.6));
            V v_y1 = (v_H * V(0.97));
            V v_b = list({list({}), list({}), list({})});
            V v_drops = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_T = (V(1.5) + (root[L"r"_k]({v_P[L"seed"_k], v_i, V(1)}) * V(0.9)));
                V v_t = (v_env[L"ltb"_k] + (root[L"r"_k]({v_P[L"seed"_k], v_i, V(2)}) * v_T));
                V v_cyc = V(std::floor(((v_t / v_T)).number()));
                V v_tau = ((v_t - (v_cyc * v_T)) - V(0.22));
                V v_x = (v_W * root[L"rr"_k]({V(0.03), V(0.97), v_P[L"seed"_k], v_i, v_cyc, V(3)}));
                V v_f = root[L"r"_k]({v_P[L"seed"_k], v_i, v_cyc, V(4)});
                V v_y = root[L"lerp"_k]({v_y0, v_y1, (((v_f * v_f) * V(0.3)) + (v_f * V(0.7)))});
                V v_depth = (V(0.45) + ((V(0.55) * (v_y - v_y0)) / (v_y1 - v_y0)));
                V v_Rm = (((V(70) + (root[L"r"_k]({v_P[L"seed"_k], v_i, v_cyc, V(5)}) * V(90))) * v_u) * v_depth);
                if(V(v_tau < V(0))){
                    V v_q = (V(1) + (v_tau / V(0.22)));
                    V v_L = ((V(26) * v_u) * v_depth);
                    v_drops.invoke(L"push"_k, {list({v_x, ((v_y - (((V(1) - v_q) * v_H) * V(0.18))) - v_L), v_x, (v_y - (((V(1) - v_q) * v_H) * V(0.18)))})});
                    continue;
                }
                for(V v_j = V(0); V(v_j < V(3)); (v_j++)){
                    verifyBudget();
                    V v_tj = ((v_tau - (v_j * V(0.14))) / V(1.1));
                    if(([&](V t)->V{return bool(t) ? t : V(v_tj >= V(1));})(V(v_tj <= V(0)))){
                        continue;
                    }
                    V v_r = ((v_Rm * v_E[L"outCubic"_k]({v_tj})) * (V(1) - (v_j * V(0.18))));
                    V v_al = V(std::pow(((V(1) - v_tj)).number(), (V(1.4)).number()));
                    v_b[(V(v_al > V(0.6)) ? V(0) : (V(v_al > V(0.3)) ? V(1) : V(2)))].invoke(L"push"_k, {v_ellP({v_x, v_y, v_r, ((v_r * V(0.26)) * (V(0.8) + (V(0.4) * v_depth))), V(0), V(0), V(360), V(36)})});
                }
            }
            V v_lw = maximum({V(1), (V(1.1) * v_u)});
            v_strokes({v_env, v_b[V(0)], v_col, v_lw, ((V(0.8) * v_o) * v_k)});
            v_strokes({v_env, v_b[V(1)], v_col, v_lw, ((V(0.5) * v_o) * v_k)});
            v_strokes({v_env, v_b[V(2)], v_col, v_lw, ((V(0.22) * v_o) * v_k)});
            v_segs({v_env, v_drops, v_col, v_lw, ((V(0.6) * v_o) * v_k), V(false), L"round"_v});
            return {};
        })}
    }));
    (v_DEF.at(L"bubbles"_k) = record({
        {L"name"_k, L"シャボン玉"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"dots"_v},
        {L"draw"_k, formula([=](Arguments args253) mutable -> V {
            V v_env = args253[0];
            V v_bb0 = args253[1];
            V v_P = args253[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item254 = v_env;
            V v_W = item254[L"W"_k];
            V v_H = item254[L"H"_k];
            V v_sc = item254[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_N = minimum({V(14), (V(7) + ((v_P[L"n"_k] | V(0)) * V(2)))});
            V v_iri = v_ACC2({v_env});
            V v_pad = (V(10) * v_u);
            V v_outl = list({});
            V v_hi = list({});
            V v_irid = list({});
            V v_glints = list({});
            V v_pops = list({});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args255) mutable -> V {
                    V v_k = args255[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_born = ([&](V t)->V{return bool(t) ? V(((v_bb[L"y0"_k] - v_pad) - (V(30) * v_u)) > v_m) : t;})(V(v_r({V(9)}) < V(0.4)));
                V v_Tc = (v_born ? (V(2.2) + (v_r({V(1)}) * V(1.2))) : (V(3.4) + (v_r({V(1)}) * V(1.6))));
                V v_t = (v_born ? ((v_env[L"ltb"_k] - V(0.1)) - (v_r({V(2)}) * V(1.4))) : (v_env[L"ltb"_k] + (v_r({V(2)}) * v_Tc)));
                if(V(v_t < V(0))){
                    continue;
                }
                V v_cyc = V(std::floor(((v_t / v_Tc)).number()));
                V v_tau = (v_t - (v_cyc * v_Tc));
                V v_rc = formula([=](Arguments args256) mutable -> V {
                    V v_k = args256[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_cyc, v_k});
                });
                V v_R = (((V(14) + ((v_rc({V(3)}) * v_rc({V(3)})) * V(30))) * v_u) * (v_born ? V(0.8) : V(1)));
                V v_v = ((v_born ? (V(45) + (v_rc({V(4)}) * V(40))) : (V(60) + (v_rc({V(4)}) * V(60)))) * v_u);
                V v_x0 = (v_born ? root[L"lerp"_k]({(v_bb[L"x0"_k] + v_R), (v_bb[L"x1"_k] - v_R), v_rc({V(5)})}) : (v_m + ((v_W - (V(2) * v_m)) * v_rc({V(5)}))));
                V v_y0 = (v_born ? ((v_bb[L"y0"_k] - v_pad) - v_R) : ((v_H + v_R) + (V(10) * v_u)));
                V v_life = (v_born ? minimum({(v_Tc - V(0.3)), ((v_y0 + v_R) / v_v)}) : (V(2.2) + (v_rc({V(6)}) * (v_Tc - V(2.6)))));
                V v_x = (v_x0 + (((V(std::sin((((v_tau * V(1.4)) + (v_rc({V(7)}) * V(6)))).number())) * V(16)) * v_u) * (v_born ? minimum({V(1), v_tau}) : V(1))));
                V v_over = ([&](V t)->V{return bool(t) ? V(((v_x0 - v_R) - (V(16) * v_u)) < (v_bb[L"x1"_k] + v_pad)) : t;})(V(((v_x0 + v_R) + (V(16) * v_u)) > (v_bb[L"x0"_k] - v_pad)));
                if(([&](V t)->V{return bool(t) ? V(v_y0 > v_bb[L"y1"_k]) : t;})(([&](V t)->V{return bool(t) ? v_over : t;})(V(!v_born)))){
                    (v_life = minimum({v_life, ((v_y0 - ((v_bb[L"y1"_k] + v_pad) + v_R)) / v_v)}));
                }
                V v_y = (v_y0 - (v_v * minimum({v_tau, v_life})));
                V v_inflate = (v_born ? v_E[L"outBack"_k]({root[L"clamp"_k]({(v_tau / V(0.45))}), V(1.6)}) : v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] / V(0.35)) + (([&](V t)->V{return bool(t) ? t : V((v_r({V(2)}) * v_Tc) > V(0.4));})(V(v_cyc > V(0))) ? V(1) : V(0)))}), V(1.6)}));
                if(V(v_tau < v_life)){
                    if(V(v_clearOf({v_bb, v_x, v_y, ((v_pad * V(0.5)) + v_R), V(1)}) < V(1))){
                        continue;
                    }
                    V v_wob = (V(std::sin((((v_tau * V(5)) + v_i)).number())) * V(0.05));
                    V v_rx = ((v_R * (V(1) + v_wob)) * v_inflate);
                    V v_ry = ((v_R * (V(1) - v_wob)) * v_inflate);
                    v_outl.invoke(L"push"_k, {v_ellP({v_x, v_y, v_rx, v_ry, V(0), V(0), V(360), V(32)})});
                    v_irid.invoke(L"push"_k, {v_ellP({v_x, v_y, (v_rx * V(0.8)), (v_ry * V(0.8)), V(0), V(200), V(262), V(10)})});
                    v_hi.invoke(L"push"_k, {v_ellP({v_x, v_y, (v_rx * V(0.8)), (v_ry * V(0.8)), V(0), V(292), V(330), V(8)})});
                    v_glints.invoke(L"push"_k, {list({(v_x - (v_rx * V(0.36))), (v_y - (v_ry * V(0.44))), ((V(1.6) * v_u) * v_inflate)})});
                }else{
                    if(V(v_tau < (v_life + V(0.24)))){
                        V v_q = ((v_tau - v_life) / V(0.24));
                        V v_d0 = (v_R * (V(1) + (v_q * V(0.6))));
                        for(V v_k = V(0); V(v_k < V(8)); (v_k++)){
                            verifyBudget();
                            V v_an = (((v_k * V(45)) * v_DEG) + v_i);
                            v_pops.invoke(L"push"_k, {list({(v_x + (V(std::cos((v_an).number())) * v_d0)), (v_y + (V(std::sin((v_an).number())) * v_d0)), (v_x + (V(std::cos((v_an).number())) * (v_d0 + ((V(5) * v_u) * (V(1) - v_q))))), (v_y + (V(std::sin((v_an).number())) * (v_d0 + ((V(5) * v_u) * (V(1) - v_q))))), (V(1) - v_q)})});
                        }
                    }
                }
            }
            V v_lw = maximum({V(1), (V(1.2) * v_u)});
            v_strokes({v_env, v_outl, v_sc[L"fg"_k], v_lw, (V(0.7) * v_o)});
            v_strokes({v_env, v_irid, v_iri, (V(1.8) * v_u), (V(0.8) * v_o), V(false), record({{L"cap"_k, L"round"_v}})});
            v_strokes({v_env, v_hi, v_sc[L"fg"_k], (V(1.6) * v_u), (V(0.7) * v_o), V(false), record({{L"cap"_k, L"round"_v}})});
            v_dots({v_env, v_glints, v_sc[L"fg"_k], (V(0.9) * v_o)});
            V sourceentry257 = v_pops;
            for(V entry257 : sourceentry257.each()){
                verifyBudget();
                V v_p = entry257;
                v_segs({v_env, list({v_p.invoke(L"slice"_k, {V(0), V(4)})}), v_sc[L"fg"_k], v_lw, ((v_p[V(4)] * V(0.9)) * v_o), V(false), L"round"_v});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"smoke"_k) = record({
        {L"name"_k, L"煙"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"blobs"_v},
        {L"draw"_k, formula([=](Arguments args258) mutable -> V {
            V v_env = args258[0];
            V v_bb = args258[1];
            V v_P = args258[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_env[L"pass"_k] != L"main"_v))){
                return V{};
            }
            V item259 = v_env;
            V v_W = item259[L"W"_k];
            V v_H = item259[L"H"_k];
            V v_sc = item259[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(V(v_o <= V(0.003))){
                return V{};
            }
            V v_incense = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_dk = v_dark({v_env});
            V v_col = (v_dk ? v_sc[L"fg"_k] : v_sc[L"sub"_k]);
            V v_k = (v_dk ? V(0.5) : V(0.6));
            V v_nW = (v_incense ? V(1) : (V(2) + ((v_P[L"n"_k] | V(0)) % V(2))));
            V v_Hs = ((v_H * V(0.72)) * v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(1))})}));
            for(V v_w = V(0); V(v_w < v_nW); (v_w++)){
                verifyBudget();
                V v_xb = (v_incense ? (v_P[L"right"_k] ? (v_W - (v_W * V(0.12))) : (v_W * V(0.12))) : (v_W * root[L"rr"_k]({V(0.15), V(0.85), v_P[L"seed"_k], v_w, V(1)})));
                V v_yb = (v_incense ? ((v_H - v_m) - (V(90) * v_u)) : (v_H + (V(10) * v_u)));
                V v_seed = (v_P[L"seed"_k] + (v_w * V(31)));
                if(([&](V t)->V{return bool(t) ? V(v_w == V(0)) : t;})(v_incense)){
                    v_segs({v_env, list({list({v_xb, v_yb, (v_xb + (V(1.5) * v_u)), (v_H - (v_m * V(0.4)))})}), v_sc[L"sub"_k], (V(2) * v_u), (V(0.8) * v_o)});
                    V v_gl = (V(0.7) + (V(0.3) * V(std::sin(((v_env[L"ltb"_k] * V(7))).number()))));
                    v_dots({v_env, list({list({v_xb, v_yb, (V(6) * v_u)})}), v_ACC({v_env}), ((V(0.15) * v_o) * v_gl)});
                    v_dots({v_env, list({list({v_xb, v_yb, (V(2.4) * v_u)})}), v_ACC({v_env}), v_o});
                }
                for(V v_s = V(0); V(v_s < V(4)); (v_s++)){
                    verifyBudget();
                    V v_pts = list({});
                    V v_sp = (v_s - V(1.5));
                    for(V v_d = V(0); V(v_d <= v_Hs); (v_d += (V(8) * v_u))){
                        verifyBudget();
                        V v_A = ((V(6) * v_u) + (v_d * V(0.17)));
                        V v_x = (((v_xb + ((v_sp * v_d) * V(0.035))) + (root[L"noise1"_k]({(((v_d / (V(130) * v_u)) - (v_env[L"ltb"_k] * V(0.8))) + (v_s * V(0.45))), v_seed}) * v_A)) + ((V(std::sin(((((v_d / (V(75) * v_u)) - (v_env[L"ltb"_k] * V(1.5))) + (v_s * V(0.8)))).number())) * v_A) * V(0.4)));
                        v_pts.invoke(L"push"_k, {list({v_x, (v_yb - v_d)})});
                    }
                    V v_n = v_pts[L"length"_k];
                    if(V(v_n < V(3))){
                        continue;
                    }
                    for(V v_q = V(0); V(v_q < V(4)); (v_q++)){
                        verifyBudget();
                        V v_seg = v_pts.invoke(L"slice"_k, {V(std::floor((((v_n * v_q) / V(4))).number())), (V(std::floor((((v_n * (v_q + V(1))) / V(4))).number())) + V(1))});
                        v_stroke({v_env, v_seg, v_col, ((V(1.7) - (v_s * V(0.25))) * v_u), ((((V(0.6) - (v_q * V(0.13))) * (V(1) - (v_s * V(0.18)))) * v_o) * v_k), V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
                    }
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"dandelion"_k) = record({
        {L"name"_k, L"綿毛"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"sparks"_v},
        {L"draw"_k, formula([=](Arguments args260) mutable -> V {
            V v_env = args260[0];
            V v_bb0 = args260[1];
            V v_P = args260[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item261 = v_env;
            V v_W = item261[L"W"_k];
            V v_H = item261[L"H"_k];
            V v_sc = item261[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_dir = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_N = ((V(6) + ((v_P[L"n"_k] | V(0)) * V(2))) + (v_P[L"big"_k] ? V(3) : V(0)));
            V v_lw = maximum({V(1), (V(0.9) * v_u)});
            V v_lines = list({});
            V v_tips = list({});
            V v_bodies = list({});
            V v_seedShape = formula([=](Arguments args262) mutable -> V {
                V v_x = args262[0];
                V v_y = args262[1];
                V v_s = args262[2];
                V v_rot = args262[3];
                V v_c = V(std::cos((v_rot).number()));
                V v_sn = V(std::sin((v_rot).number()));
                V v_T = formula([=](Arguments args263) mutable -> V {
                    V v_px = args263[0];
                    V v_py = args263[1];
                    return list({(v_x + (((v_px * v_c) - (v_py * v_sn)) * v_s)), (v_y + (((v_px * v_sn) + (v_py * v_c)) * v_s))});
                });
                V v_top = v_T({V(0), ((-V(24)) * v_u)});
                V v_bot = v_T({V(0), (V(2) * v_u)});
                v_lines.invoke(L"push"_k, {list({v_bot[V(0)], v_bot[V(1)], v_top[V(0)], v_top[V(1)]})});
                for(V v_k = V(0); V(v_k < V(13)); (v_k++)){
                    verifyBudget();
                    V v_an = (((-V(90)) + ((v_k - V(6)) * V(14))) * v_DEG);
                    V v_L = (V(17) * v_u);
                    V v_p = v_T({(V(std::cos((v_an).number())) * v_L), (((-V(24)) * v_u) + ((V(std::sin((v_an).number())) * v_L) * V(0.75)))});
                    v_lines.invoke(L"push"_k, {list({v_top[V(0)], v_top[V(1)], v_p[V(0)], v_p[V(1)]})});
                    v_tips.invoke(L"push"_k, {list({v_p[V(0)], v_p[V(1)], ((V(1.1) * v_u) * v_s)})});
                }
                V v_b0 = v_T({V(0), (V(2) * v_u)});
                V v_b1 = v_T({V(0), (V(10) * v_u)});
                v_bodies.invoke(L"push"_k, {list({v_b0[V(0)], v_b0[V(1)], v_b1[V(0)], v_b1[V(1)]})});
                return {};
            });
            V v_puff = V(!V(!v_P[L"big"_k]));
            V v_px = (v_P[L"right"_k] ? (v_W * V(0.1)) : (v_W * V(0.9)));
            V v_py = ((v_H - v_m) - (v_H * V(0.16)));
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args264) mutable -> V {
                    V v_k = args264[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_q = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r({V(1)}) * V(0.35))) / V(0.4))})});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_v = ((V(40) + (v_r({V(2)}) * V(50))) * v_u);
                V v_span = (v_W + (V(120) * v_u));
                V v_t = v_env[L"ltb"_k];
                V v_x;
                V v_y;
                if(v_puff){
                    V v_T = ((v_W * V(0.9)) / v_v);
                    V v_age = v_wrap({(v_t + (v_r({V(4)}) * v_T)), V(0), v_T});
                    (v_x = (v_px + ((v_dir * v_v) * v_age)));
                    (v_y = ((v_py - ((v_v * V(0.38)) * v_age)) + (((V(std::sin((((v_t * (V(1) + v_r({V(7)}))) + (v_r({V(8)}) * V(6)))).number())) * V(14)) * v_u) * minimum({V(1), v_age}))));
                    if(V(v_age < V(0.15))){
                        continue;
                    }
                }else{
                    (v_x = v_wrap({((v_r({V(3)}) * v_W) + ((v_dir * v_v) * (v_t + (v_r({V(4)}) * V(8))))), ((-V(60)) * v_u), v_span}));
                    (v_y = v_wrap({(((v_H * (V(0.12) + (V(0.76) * v_r({V(5)})))) - (((V(18) + (v_r({V(6)}) * V(20))) * v_u) * v_t)) + ((V(std::sin((((v_t * (V(1) + v_r({V(7)}))) + (v_r({V(8)}) * V(6)))).number())) * V(18)) * v_u)), ((-V(40)) * v_u), (v_H + (V(80) * v_u))}));
                }
                V v_al = v_clearOf({v_bb, v_x, v_y, (V(14) * v_u), (V(26) * v_u)});
                if(V(v_al < V(0.6))){
                    continue;
                }
                v_seedShape({v_x, v_y, ((V(0.8) + (v_r({V(9)}) * V(0.5))) * v_q), (((v_dir * V(12)) + (V(std::sin((((v_t * V(1.2)) + v_i)).number())) * V(18))) * v_DEG)});
            }
            if(v_puff){
                V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
                V v_R = ((V(30) * v_u) * v_e);
                V v_st = list({});
                for(V v_k = V(0); V(v_k <= V(12)); (v_k++)){
                    verifyBudget();
                    V v_f = (v_k / V(12));
                    v_st.invoke(L"push"_k, {list({(v_px + (((V(std::sin(((v_f * V(2))).number())) * V(8)) * v_u) * (v_P[L"right"_k] ? (-V(1)) : V(1)))), ((v_H + (V(4) * v_u)) - ((((v_H + (V(4) * v_u)) - v_py) * v_f) * v_e))})});
                }
                v_stroke({v_env, v_st, v_sc[L"sub"_k], (V(1.6) * v_u), (V(0.9) * v_o), V(false), record({{L"cap"_k, L"round"_v}})});
                for(V v_k = V(0); V(v_k < V(30)); (v_k++)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_P[L"seed"_k], v_k, V(44)}) < V(0.25))){
                        continue;
                    }
                    V v_an = ((v_k / V(30)) * v_TAU);
                    V v_x1 = (v_px + (V(std::cos((v_an).number())) * v_R));
                    V v_y1 = (v_py + (V(std::sin((v_an).number())) * v_R));
                    v_lines.invoke(L"push"_k, {list({v_px, v_py, v_x1, v_y1})});
                    v_tips.invoke(L"push"_k, {list({v_x1, v_y1, (V(1.3) * v_u)})});
                }
                v_dots({v_env, list({list({v_px, v_py, ((V(4) * v_u) * v_e)})}), v_sc[L"sub"_k], v_o});
            }
            v_segs({v_env, v_lines, v_sc[L"fg"_k], v_lw, (V(0.7) * v_o)});
            v_dots({v_env, v_tips, v_sc[L"fg"_k], (V(0.8) * v_o)});
            v_segs({v_env, v_bodies, v_ACC({v_env}), (V(2.2) * v_u), (V(0.9) * v_o), V(false), L"round"_v});
            return {};
        })}
    }));
    (v_DEF.at(L"fireflies"_k) = record({
        {L"name"_k, L"蛍"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"dots"_v},
        {L"draw"_k, formula([=](Arguments args265) mutable -> V {
            V v_env = args265[0];
            V v_bb0 = args265[1];
            V v_P = args265[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item266 = v_env;
            V v_W = item266[L"W"_k];
            V v_H = item266[L"H"_k];
            V v_sc = item266[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_col = (v_dark({v_env}) ? list({v_ACC2({v_env}), v_ACC({v_env})}).invoke(L"sort"_k, {formula([&](Arguments args267) mutable -> V {
                V v_a = args267[0];
                V v_b = args267[1];
                return (root[L"lum"_k]({v_b}) - root[L"lum"_k]({v_a}));
            })})[V(0)] : v_ACC({v_env}));
            V v_N = minimum({V(16), (V(9) + ((v_P[L"n"_k] | V(0)) * V(2)))});
            V v_halo = list({list({}), list({})});
            V v_core = list({});
            V v_trails = list({});
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args268) mutable -> V {
                    V v_k = args268[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_f = root[L"clamp"_k]({((v_env[L"lt"_k] - (v_r({V(1)}) * V(0.4))) / V(0.4))});
                if(V(v_f <= V(0))){
                    continue;
                }
                V v_pos = formula([=](Arguments args269) mutable -> V {
                    V v_t = args269[0];
                    V v_th = ((v_r({V(2)}) * v_TAU) + (root[L"noise1"_k]({((v_t * V(0.18)) + (v_i * V(3.1))), v_P[L"seed"_k]}) * V(1.6)));
                    V v_rad = ((V(0.55) + (V(0.45) * v_r({V(3)}))) + (V(0.12) * root[L"noise1"_k]({((v_t * V(0.3)) + (v_i * V(5.3))), (v_P[L"seed"_k] + V(1))})));
                    return list({root[L"clamp"_k]({(v_cx + ((V(std::cos((v_th).number())) * ((v_W * V(0.5)) - v_m)) * v_rad)), (v_m * V(0.5)), (v_W - (v_m * V(0.5)))}), root[L"clamp"_k]({(v_cy + ((V(std::sin((v_th).number())) * ((v_H * V(0.5)) - v_m)) * v_rad)), (v_m * V(0.5)), (v_H - (v_m * V(0.5)))})});
                });
                V v_p = v_pos({v_env[L"ltb"_k]});
                V v_al = v_clearOf({v_bb, v_p[V(0)], v_p[V(1)], (V(10) * v_u), (V(34) * v_u)});
                if(V(v_al <= V(0.02))){
                    continue;
                }
                V v_b = ((V(std::pow((maximum({V(0), V(std::sin((((v_env[L"ltb"_k] * (V(1.6) + (v_r({V(4)}) * V(1.4)))) + (v_r({V(5)}) * V(6)))).number()))})).number(), (V(2)).number())) * V(0.85)) + V(0.15));
                V v_a = ((v_f * v_al) * v_b);
                v_halo[V(0)].invoke(L"push"_k, {list({v_p[V(0)], v_p[V(1)], (V(20) * v_u), v_a})});
                v_halo[V(1)].invoke(L"push"_k, {list({v_p[V(0)], v_p[V(1)], (V(8.5) * v_u), v_a})});
                v_core.invoke(L"push"_k, {list({v_p[V(0)], v_p[V(1)], (V(3) * v_u), v_a})});
                V v_q = v_pos({(v_env[L"ltb"_k] - V(0.25))});
                v_trails.invoke(L"push"_k, {list({v_q[V(0)], v_q[V(1)], v_p[V(0)], v_p[V(1)], v_a})});
            }
            V sourceentry270 = v_halo[V(0)];
            for(V entry270 : sourceentry270.each()){
                verifyBudget();
                V v_h = entry270;
                v_dots({v_env, list({v_h}), v_col, ((V(0.1) * v_h[V(3)]) * v_o)});
            }
            V sourceentry271 = v_halo[V(1)];
            for(V entry271 : sourceentry271.each()){
                verifyBudget();
                V v_h = entry271;
                v_dots({v_env, list({v_h}), v_col, ((V(0.26) * v_h[V(3)]) * v_o)});
            }
            V sourceentry272 = v_trails;
            for(V entry272 : sourceentry272.each()){
                verifyBudget();
                V v_t = entry272;
                v_segs({v_env, list({v_t.invoke(L"slice"_k, {V(0), V(4)})}), v_col, (V(1.2) * v_u), ((V(0.2) * v_t[V(4)]) * v_o), V(false), L"round"_v});
            }
            V sourceentry273 = v_core;
            for(V entry273 : sourceentry273.each()){
                verifyBudget();
                V v_c = entry273;
                v_dots({v_env, list({v_c}), v_col, (((V(0.35) + (V(0.65) * v_c[V(3)])) * v_o) * minimum({V(1), (v_c[V(3)] * V(3))}))});
            }
            return {};
        })}
    }));
    (v_DEF.at(L"memphis"_k) = record({
        {L"name"_k, L"メンフィス"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args274) mutable -> V {
            V v_env = args274[0];
            V v_bb0 = args274[1];
            V v_P = args274[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item275 = v_env;
            V v_W = item275[L"W"_k];
            V v_H = item275[L"H"_k];
            V v_sc = item275[L"sc"_k];
            V v_ctx = item275[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_K = minimum({V(8), (V(5) + (v_P[L"n"_k] | V(0)))});
            V v_pad = ((V(34) * v_u) + (v_bh({v_bb}) * V(0.22)));
            V v_X0 = (v_bb[L"x0"_k] - v_pad);
            V v_X1 = (v_bb[L"x1"_k] + v_pad);
            V v_Y0 = (v_bb[L"y0"_k] - v_pad);
            V v_Y1 = (v_bb[L"y1"_k] + v_pad);
            V v_per = (V(2) * (((v_X1 - v_X0) + v_Y1) - v_Y0));
            V v_cols = list({v_ACC({v_env}), v_ACC2({v_env}), v_sc[L"fg"_k]});
            V v_S = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.036)), (V(24) * v_u), (V(44) * v_u)});
            V v_lw = (V(3.4) * v_u);
            V v_types = list({L"squig"_v, L"zig"_v, L"tri"_v, L"dots"_v, L"half"_v, L"hatch"_v});
            for(V v_i = V(0); V(v_i < v_K); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args276) mutable -> V {
                    V v_k = args276[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_t = ((((v_i + V(0.2)) + (v_r({V(1)}) * V(0.6))) / v_K) * v_per);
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
                (v_x = root[L"clamp"_k]({v_x, (v_S * V(1.6)), (v_W - (v_S * V(1.6)))}));
                (v_y = root[L"clamp"_k]({v_y, (v_S * V(1.6)), (v_H - (v_S * V(1.6)))}));
                if(V(v_clearOf({v_bb, v_x, v_y, (v_S * V(1.3)), V(1)}) < V(1))){
                    continue;
                }
                V v_q = root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.04)) - (v_i * V(0.06))) / V(0.4))});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_sc2 = v_E[L"outBack"_k]({v_q, V(2)});
                V v_de = v_E[L"inOutCubic"_k]({v_q});
                V v_type = v_types[((v_i + (v_P[L"v"_k] | V(0))) % v_types[L"length"_k])];
                V v_col = v_cols[(v_i % V(3))];
                V v_rot = (((v_r({V(3)}) * V(360)) + (V(std::sin((((v_env[L"ltb"_k] * V(1.3)) + v_i)).number())) * V(6))) * v_DEG);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"rotate"_k, {v_rot});
                if(V(v_type == L"squig"_v)){
                    V v_p = list({});
                    for(V v_k = V(0); V(v_k <= V(24)); (v_k++)){
                        verifyBudget();
                        V v_f = (v_k / V(24));
                        v_p.invoke(L"push"_k, {list({(((v_f - V(0.5)) * v_S) * V(2.6)), ((V(std::sin((((v_f * v_TAU) * V(1.5))).number())) * v_S) * V(0.28))})});
                    }
                    v_stroke({v_env, v_part({v_p, V(0), v_de}), v_col, v_lw, v_o, V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
                }else{
                    if(V(v_type == L"zig"_v)){
                        V v_p = list({});
                        for(V v_k = V(0); V(v_k <= V(6)); (v_k++)){
                            verifyBudget();
                            v_p.invoke(L"push"_k, {list({((((v_k / V(6)) - V(0.5)) * v_S) * V(2.4)), ((((v_k % V(2)) ? (-V(1)) : V(1)) * v_S) * V(0.3))})});
                        }
                        v_stroke({v_env, v_part({v_p, V(0), v_de}), v_col, v_lw, v_o, V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
                    }else{
                        if(V(v_type == L"tri"_v)){
                            V v_p = list({});
                            for(V v_k = V(0); V(v_k <= V(3)); (v_k++)){
                                verifyBudget();
                                V v_an = (((-V(90)) + (v_k * V(120))) * v_DEG);
                                v_p.invoke(L"push"_k, {list({(((V(std::cos((v_an).number())) * v_S) * V(0.8)) * v_sc2), (((V(std::sin((v_an).number())) * v_S) * V(0.8)) * v_sc2)})});
                            }
                            v_stroke({v_env, v_p, v_col, (v_lw * V(0.8)), v_o, V(false), record({{L"join"_k, L"round"_v}})});
                        }else{
                            if(V(v_type == L"dots"_v)){
                                V v_d = list({});
                                for(V v_a = (-V(1)); V(v_a <= V(1)); (v_a++)){
                                    verifyBudget();
                                    for(V v_b = (-V(1)); V(v_b <= V(1)); (v_b++)){
                                        verifyBudget();
                                        v_d.invoke(L"push"_k, {list({((v_a * v_S) * V(0.5)), ((v_b * v_S) * V(0.5)), ((V(2.6) * v_u) * v_sc2)})});
                                    }
                                }
                                v_dots({v_env, v_d, v_col, v_o});
                            }else{
                                if(V(v_type == L"half"_v)){
                                    V v_p = v_arcP({V(0), V(0), ((v_S * V(0.7)) * v_sc2), V(180), V(360), V(20)});
                                    v_polys({v_env, list({v_p}), v_col, v_o});
                                }else{
                                    V v_l = list({});
                                    for(V v_k = (-V(1)); V(v_k <= V(1)); (v_k++)){
                                        verifyBudget();
                                        v_l.invoke(L"push"_k, {list({(((v_k * v_S) * V(0.45)) - ((v_S * V(0.3)) * v_de)), ((v_S * V(0.5)) * v_de), (((v_k * v_S) * V(0.45)) + ((v_S * V(0.3)) * v_de)), (((-v_S) * V(0.5)) * v_de)})});
                                    }
                                    v_segs({v_env, v_l, v_col, (v_lw * V(0.9)), v_o, V(false), L"round"_v});
                                }
                            }
                        }
                    }
                }
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    }));
    (v_DEF.at(L"zigzagRibbon"_k) = record({
        {L"name"_k, L"ジグザグリボン"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"bars"_v},
        {L"draw"_k, formula([=](Arguments args277) mutable -> V {
            V v_env = args277[0];
            V v_bb0 = args277[1];
            V v_P = args277[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item278 = v_env;
            V v_W = item278[L"W"_k];
            V v_H = item278[L"H"_k];
            V v_sc = item278[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_rw = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.3)), (V(200) * v_u), (V(420) * v_u)});
            V v_rh = (v_rw * V(0.42));
            V v_sp = v_cornerSpot({v_env, v_bb, v_rw, v_rh, v_P, V(0.6)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
            V v_sx = v_sp[L"sx"_k];
            V v_sy = v_sp[L"sy"_k];
            V v_ox = (V(v_sx > V(0)) ? (v_W + (V(20) * v_u)) : ((-V(20)) * v_u));
            V v_oy = (V(v_sy > V(0)) ? (v_sp[L"y"_k] + (v_rh * V(0.75))) : (v_sp[L"y"_k] + (v_rh * V(0.25))));
            V v_ix = (V(v_sx > V(0)) ? v_sp[L"x"_k] : (v_sp[L"x"_k] + v_rw));
            V v_iy = (V(v_sy > V(0)) ? (v_sp[L"y"_k] + (v_rh * V(0.2))) : (v_sp[L"y"_k] + (v_rh * V(0.8))));
            V v_L = V(std::hypot(((v_ix - v_ox)).number(), ((v_iy - v_oy)).number()));
            V v_dx = ((v_ix - v_ox) / v_L);
            V v_dy = ((v_iy - v_oy) / v_L);
            V v_nx = (-v_dy);
            V v_ny = v_dx;
            V v_seg = V(7);
            V v_Z = (v_rh * V(0.22));
            V v_wv = (v_rh * V(0.3));
            V v_vx = (((v_nx * V(0.35)) + (v_dx * V(0))) + V(0));
            V v_vy = V(1);
            V v_vl = V(std::hypot((v_vx).number(), (v_vy).number()));
            V v_VX = ((v_vx / v_vl) * v_wv);
            V v_VY = ((v_vy / v_vl) * v_wv);
            V v_e = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))})}) * v_seg);
            V v_C = formula([=](Arguments args279) mutable -> V {
                V v_k = args279[0];
                V v_s = ((v_L * v_k) / v_seg);
                return list({((v_ox + (v_dx * v_s)) + (v_nx * ((v_k % V(2)) ? v_Z : (-v_Z)))), ((v_oy + (v_dy * v_s)) + (v_ny * ((v_k % V(2)) ? v_Z : (-v_Z))))});
            });
            V v_front = list({});
            V v_back = list({});
            V v_edges = list({});
            for(V v_k = V(0); V(v_k < v_seg); (v_k++)){
                verifyBudget();
                if(V(v_k >= v_e)){
                    break;
                }
                V v_f = minimum({V(1), (v_e - v_k)});
                V v_p0 = v_C({v_k});
                V v_p1f = v_C({(v_k + V(1))});
                V v_p1 = v_L2({v_p0, v_p1f, v_f});
                V v_quad = list({v_p0, v_p1, list({(v_p1[V(0)] + v_VX), (v_p1[V(1)] + v_VY)}), list({(v_p0[V(0)] + v_VX), (v_p0[V(1)] + v_VY)})});
                ((v_k % V(2)) ? v_back : v_front).invoke(L"push"_k, {v_quad});
                v_edges.invoke(L"push"_k, {list({v_p0, v_p1}), list({list({(v_p0[V(0)] + v_VX), (v_p0[V(1)] + v_VY)}), list({(v_p1[V(0)] + v_VX), (v_p1[V(1)] + v_VY)})})});
            }
            V v_c1 = v_ACC({v_env});
            V v_c2 = (([&](V t)->V{return bool(t) ? V(v_ACC2({v_env}) != v_c1) : t;})(V(root[L"contrast"_k]({v_ACC2({v_env}), v_sc[L"bg"_k]}) > V(1.6))) ? v_ACC2({v_env}) : root[L"mix"_k]({v_c1, v_sc[L"bg"_k], V(0.4)}));
            v_polys({v_env, v_back, v_c2, (V(0.95) * v_a), V(true)});
            v_polys({v_env, v_front, v_c1, (V(0.95) * v_a), V(true)});
            v_strokes({v_env, v_edges, v_sc[L"bg"_k], maximum({V(1), (V(0.8) * v_u)}), (V(0.25) * v_a)});
            return {};
        })}
    }));
    (v_DEF.at(L"polkaPatch"_k) = record({
        {L"name"_k, L"水玉"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"dots"_v},
        {L"draw"_k, formula([=](Arguments args280) mutable -> V {
            V v_env = args280[0];
            V v_bb0 = args280[1];
            V v_P = args280[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item281 = v_env;
            V v_sc = item281[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_cols = (V(6) + (v_P[L"n"_k] | V(0)));
            V v_rows = (V(3) + ((v_P[L"v"_k] | V(0)) % V(2)));
            V v_s = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.03)), (V(20) * v_u), (V(36) * v_u)});
            V v_w = ((v_cols - V(0.5)) * v_s);
            V v_h = ((((v_rows - V(1)) * v_s) * V(0.87)) + v_s);
            V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_P, (V(24) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_round = V(((v_P[L"v"_k] | V(0)) % V(3)) == V(2));
            V v_ac = v_ACC({v_env});
            V v_main = list({});
            V v_hot = list({});
            V v_dir = (v_P[L"right"_k] ? V(1) : (-V(1)));
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_x = (((v_sp[L"x"_k] + (v_s * V(0.5))) + (v_i * v_s)) + ((v_j % V(2)) ? (v_s * V(0.5)) : V(0)));
                    V v_y = ((v_sp[L"y"_k] + (v_s * V(0.5))) + ((v_j * v_s) * V(0.87)));
                    if(V(v_x > (v_sp[L"x"_k] + v_w))){
                        continue;
                    }
                    if(v_round){
                        V v_fx = (((v_x - v_sp[L"x"_k]) - (v_w / V(2))) / (v_w / V(2)));
                        V v_fy = (((v_y - v_sp[L"y"_k]) - (v_h / V(2))) / (v_h / V(2)));
                        if(V(((v_fx * v_fx) + (v_fy * v_fy)) > V(1.05))){
                            continue;
                        }
                    }
                    V v_d = ((V(v_dir > V(0)) ? v_i : (v_cols - v_i)) + v_j);
                    V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_d * V(0.03))) / V(0.3))}), V(2)});
                    if(V(v_q <= V(0))){
                        continue;
                    }
                    V v_wv = (V(0.5) + (V(0.5) * V(std::sin((((v_env[L"ltb"_k] * V(3.2)) - (v_d * V(0.7)))).number()))));
                    V v_rr = (((v_s * V(0.42)) * (V(0.35) + (V(0.65) * v_wv))) * v_q);
                    (([&](V t)->V{return bool(t) ? V(((v_i + v_j) % V(3)) == V(0)) : t;})(V(v_wv > V(0.93))) ? v_hot : v_main).invoke(L"push"_k, {list({v_x, v_y, v_rr})});
                }
            }
            v_dots({v_env, v_main, (v_P[L"accent"_k] ? v_ac : v_sc[L"fg"_k]), (V(0.9) * v_a)});
            v_dots({v_env, v_hot, (v_P[L"accent"_k] ? v_sc[L"fg"_k] : v_ac), v_a});
            return {};
        })}
    }));
    (v_DEF.at(L"stripeCircle"_k) = record({
        {L"name"_k, L"縞の円"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"stripes"_v},
        {L"draw"_k, formula([=](Arguments args282) mutable -> V {
            V v_env = args282[0];
            V v_bb0 = args282[1];
            V v_P = args282[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item283 = v_env;
            V v_sc = item283[L"sc"_k];
            V v_ctx = item283[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.062)), (V(40) * v_u), (V(80) * v_u)});
            V v_sp = v_spot({v_env, v_bb, (v_R * V(2.4)), (v_R * V(2.4)), v_P, (V(22) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_cx = (v_sp[L"cx"_k] - (V(3) * v_u));
            V v_cy = (v_sp[L"cy"_k] - (V(3) * v_u));
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))}), V(1.5)});
            V v_r = (v_R * v_e);
            V v_v = ((v_P[L"v"_k] | V(0)) % V(2));
            if(V(v_r <= V(1))){
                return V{};
            }
            V v_ac = v_ACC({v_env});
            V v_half = V(v_v == V(1));
            v_env.invoke(L"circle"_k, {(v_cx + (V(7) * v_u)), (v_cy + (V(7) * v_u)), v_r, V(nullptr), v_sc[L"sub"_k], maximum({V(1), v_u}), ((V(0.7) * v_a) * root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.2)) / V(0.3))})), V(false)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            if(v_half){
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), V(3.141592653589793)});
            }else{
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
            }
            v_ctx.invoke(L"clip"_k);
            V v_th = ((V(45) + ((v_env[L"ltb"_k] * (v_half ? V(0) : V(18))) * (v_P[L"right"_k] ? V(1) : (-V(1))))) * v_DEG);
            V v_sp2 = (V(8) * v_u);
            V v_shift = (v_half ? (((v_env[L"ltb"_k] * V(14)) * v_u) % v_sp2) : V(0));
            V v_c = V(std::cos((v_th).number()));
            V v_s = V(std::sin((v_th).number()));
            V v_list = list({});
            for(V v_k = ((-V(std::ceil(((v_R / v_sp2)).number()))) - V(1)); V(v_k <= (V(std::ceil(((v_R / v_sp2)).number())) + V(1))); (v_k++)){
                verifyBudget();
                V v_d = ((v_k * v_sp2) + v_shift);
                v_list.invoke(L"push"_k, {list({((v_cx + (v_c * v_d)) - ((v_s * v_R) * V(1.2))), ((v_cy + (v_s * v_d)) + ((v_c * v_R) * V(1.2))), ((v_cx + (v_c * v_d)) + ((v_s * v_R) * V(1.2))), ((v_cy + (v_s * v_d)) - ((v_c * v_R) * V(1.2)))})});
            }
            v_segs({v_env, v_list, v_ac, (V(3.2) * v_u), v_a});
            v_ctx.invoke(L"restore"_k);
            if(v_half){
                V v_he = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.2)) / V(0.5))})});
                V v_ar = list({});
                for(V v_k = V(1); V(v_k <= V(3)); (v_k++)){
                    verifyBudget();
                    v_ar.invoke(L"push"_k, {list({v_cx, v_cy, ((v_r * v_k) / V(4)), V(3.141592653589793), (V(3.141592653589793) + (V(3.141592653589793) * v_he))})});
                }
                v_arcs({v_env, v_ar, v_sc[L"fg"_k], maximum({V(1), (V(1.1) * v_u)}), (V(0.8) * v_a)});
                v_segs({v_env, list({list({(v_cx - v_r), v_cy, (v_cx + v_r), v_cy})}), v_sc[L"fg"_k], maximum({V(1), (V(1.2) * v_u)}), v_a});
            }
            v_env.invoke(L"circle"_k, {v_cx, v_cy, v_r, V(nullptr), v_sc[L"fg"_k], maximum({V(1), (V(1.5) * v_u)}), v_a, V(false)});
            return {};
        })}
    }));
    (v_DEF.at(L"decoCorners"_k) = record({
        {L"name"_k, L"装飾コーナー"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"brackets"_v},
        {L"draw"_k, formula([=](Arguments args284) mutable -> V {
            V v_env = args284[0];
            V v_bb0 = args284[1];
            V v_P = args284[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item285 = v_env;
            V v_W = item285[L"W"_k];
            V v_H = item285[L"H"_k];
            V v_sc = item285[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_Lc = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.15)), (V(90) * v_u), (V(190) * v_u)});
            V v_g = (V(9) * v_u);
            V v_lw = maximum({V(1), (V(1.3) * v_u)});
            V v_ac = v_ACC({v_env});
            V v_cs = (v_P[L"big"_k] ? list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})}) : (v_P[L"corner"_k] ? list({list({(-V(1)), (-V(1))}), list({V(1), V(1)})}) : list({list({V(1), (-V(1))}), list({(-V(1)), V(1)})})));
            v_cs.invoke(L"forEach"_k, {formula([&](Arguments args286) mutable -> V {
                V item287 = args286[0];
                V v_sx = item287[0u];
                V v_sy = item287[1u];
                V v_k = args286[1];
                V v_X = (V(v_sx < V(0)) ? (v_m * V(0.7)) : (v_W - (v_m * V(0.7))));
                V v_Y = (V(v_sy < V(0)) ? (v_m * V(0.7)) : (v_H - (v_m * V(0.7))));
                if(v_hitBB({minimum({v_X, (v_X - (v_sx * v_Lc))}), minimum({v_Y, (v_Y - (v_sy * v_Lc))}), maximum({v_X, (v_X - (v_sx * v_Lc))}), maximum({v_Y, (v_Y - (v_sy * v_Lc))}), v_bb, (V(6) * v_u)})){
                    return V{};
                }
                V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_k * V(0.06))) / V(0.55))})});
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_ix = (-v_sx);
                V v_iy = (-v_sy);
                V v_P2 = formula([=](Arguments args288) mutable -> V {
                    V v_dx = args288[0];
                    V v_dy = args288[1];
                    return list({(v_X + (v_ix * v_dx)), (v_Y + (v_iy * v_dy))});
                });
                V v_outer = list({v_P2({v_Lc, V(0)}), v_P2({V(0), V(0)}), v_P2({V(0), v_Lc})});
                V v_inner = list({v_P2({(v_Lc * V(0.62)), v_g}), v_P2({(v_g * V(2)), v_g}), v_P2({(v_g * V(2)), (v_g * V(2))}), v_P2({v_g, (v_g * V(2))}), v_P2({v_g, (v_Lc * V(0.62))})});
                v_stroke({v_env, v_part({v_outer, (V(0.5) - (V(0.5) * v_e)), (V(0.5) + (V(0.5) * v_e))}), v_sc[L"fg"_k], v_lw, (V(0.85) * v_o)});
                v_stroke({v_env, v_part({v_inner, (V(0.5) - (V(0.5) * v_e)), (V(0.5) + (V(0.5) * v_e))}), v_sc[L"fg"_k], v_lw, (V(0.6) * v_o)});
                V v_e2 = v_E[L"outCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.15)) - (v_k * V(0.06))) / V(0.5))})});
                V v_a0 = (V(std::atan2((v_iy).number(), (V(0)).number())) / v_DEG);
                V v_a1 = (V(std::atan2((V(0)).number(), (v_ix).number())) / v_DEG);
                V v_s0 = v_a0;
                V v_s1 = v_a1;
                if(V(V(std::abs(((v_s1 - v_s0)).number())) > V(180))){
                    if(V(v_s1 < v_s0)){
                        (v_s1 += V(360));
                    }else{
                        (v_s0 += V(360));
                    }
                }
                V v_mid = ((v_s0 + v_s1) / V(2));
                V v_hs = (((v_s1 - v_s0) / V(2)) * v_e2);
                v_stroke({v_env, v_arcP({v_X, v_Y, (v_Lc * V(0.42)), (v_mid - v_hs), (v_mid + v_hs), V(30)}), v_sc[L"fg"_k], v_lw, (V(0.5) * v_o)});
                v_stroke({v_env, v_arcP({v_X, v_Y, ((v_Lc * V(0.42)) + (V(5) * v_u)), (v_mid - (v_hs * V(0.6))), (v_mid + (v_hs * V(0.6))), V(20)}), v_sc[L"sub"_k], maximum({V(1), (V(0.8) * v_u)}), (V(0.5) * v_o)});
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.35)) - (v_k * V(0.06))) / V(0.3))}), V(2)});
                if(V(v_q <= V(0))){
                    return V{};
                }
                V v_dia = formula([=](Arguments args289) mutable -> V {
                    V v_x = args289[0];
                    V v_y = args289[1];
                    V v_r = args289[2];
                    return list({list({v_x, (v_y - v_r)}), list({(v_x + v_r), v_y}), list({v_x, (v_y + v_r)}), list({(v_x - v_r), v_y})});
                });
                V v_d1 = v_P2({v_Lc, V(0)});
                V v_d2 = v_P2({V(0), v_Lc});
                V v_dm = v_P2({((v_Lc * V(0.42)) * V(0.7071)), ((v_Lc * V(0.42)) * V(0.7071))});
                v_polys({v_env, list({v_dia({v_d1[V(0)], v_d1[V(1)], ((V(4) * v_u) * v_q)}), v_dia({v_d2[V(0)], v_d2[V(1)], ((V(4) * v_u) * v_q)})}), v_ac, v_o});
                v_polys({v_env, list({v_dia({v_dm[V(0)], v_dm[V(1)], ((V(5.5) * v_u) * v_q)})}), v_sc[L"fg"_k], (V(0.9) * v_o)});
                v_dots({v_env, list({flatten({v_P2({(v_g * V(3.4)), (v_g * V(3.4))}), list({((V(1.8) * v_u) * v_q)})})}), v_ac, v_o});
                return {};
            })});
            return {};
        })}
    }));
    (v_DEF.at(L"halfCircles"_k) = record({
        {L"name"_k, L"半円の積層"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args290) mutable -> V {
            V v_env = args290[0];
            V v_bb0 = args290[1];
            V v_P = args290[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item291 = v_env;
            V v_sc = item291[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_v = ((v_P[L"v"_k] | V(0)) % V(3));
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.058)), (V(38) * v_u), (V(74) * v_u)});
            V v_lw = maximum({V(1.2), (V(1.6) * v_u)});
            V v_bw0 = (V(v_v == V(1)) ? (v_R * V(7.4)) : (v_R * V(2.2)));
            V v_bh0 = (V(v_v == V(0)) ? (v_R * V(2.5)) : (V(v_v == V(1)) ? (v_R * V(1.3)) : (v_R * V(1.2))));
            V v_sp = v_spot({v_env, v_bb, v_bw0, v_bh0, v_P, (V(24) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_ac = v_ACC({v_env});
            V v_a2 = v_ACC2({v_env});
            V v_grow = formula([=](Arguments args292) mutable -> V {
                V v_k = args292[0];
                return v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_k * V(0.08))) / V(0.35))}), V(1.6)});
            });
            if(V(v_v == V(0))){
                V v_yb = (v_sp[L"y"_k] + v_bh0);
                for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                    verifyBudget();
                    V v_r = (v_R * (V(1) - (v_k * V(0.2))));
                    V v_q = v_grow({v_k});
                    if(V(v_q <= V(0))){
                        break;
                    }
                    V v_cx = (v_sp[L"cx"_k] + (((V(std::sin((((v_env[L"ltb"_k] * V(1.2)) + v_k)).number())) * V(2)) * v_u) * v_k));
                    V v_pts = v_arcP({v_cx, v_yb, (v_r * v_q), V(180), V(360), V(28)});
                    if(V((v_k % V(2)) == V(0))){
                        v_polys({v_env, list({v_pts}), (V(v_k == V(0)) ? v_ac : v_sc[L"fg"_k]), (V(0.95) * v_a)});
                    }else{
                        v_stroke({v_env, v_pts.invoke(L"concat"_k, {list({v_pts[V(0)]})}), v_sc[L"fg"_k], v_lw, v_a, V(false), record({{L"join"_k, L"round"_v}})});
                    }
                    (v_yb -= ((v_r * v_q) * V(0.62)));
                }
            }else{
                if(V(v_v == V(1))){
                    V v_r = (v_R * V(0.6));
                    V v_y = v_sp[L"cy"_k];
                    for(V v_k = V(0); V(v_k < V(6)); (v_k++)){
                        verifyBudget();
                        V v_q = v_grow({v_k});
                        if(V(v_q <= V(0))){
                            break;
                        }
                        V v_cx = ((v_sp[L"x"_k] + v_r) + ((v_k * v_r) * V(2)));
                        V v_up = V((v_k % V(2)) == V(0));
                        V v_bob = ((V(std::sin((((v_env[L"ltb"_k] * V(2)) + v_k)).number())) * V(2)) * v_u);
                        V v_pts = v_arcP({v_cx, (v_y + v_bob), (v_r * v_q), (v_up ? V(180) : V(0)), (v_up ? V(360) : V(180)), V(20)});
                        if(V((v_k % V(3)) == V(0))){
                            v_polys({v_env, list({v_pts}), v_ac, (V(0.95) * v_a)});
                        }else{
                            if(V((v_k % V(3)) == V(1))){
                                v_polys({v_env, list({v_pts}), v_a2, (V(0.9) * v_a)});
                            }else{
                                v_stroke({v_env, v_pts.invoke(L"concat"_k, {list({v_pts[V(0)]})}), v_sc[L"fg"_k], v_lw, v_a});
                            }
                        }
                    }
                    v_segs({v_env, list({list({v_sp[L"x"_k], v_y, (v_sp[L"x"_k] + (v_bw0 * v_inE({v_env, V(0.5)}))), v_y})}), v_sc[L"fg"_k], maximum({V(1), v_u}), (V(0.6) * v_a)});
                }else{
                    V v_yb = (v_sp[L"y"_k] + v_bh0);
                    V v_rot = (V(std::sin(((v_env[L"ltb"_k] * V(0.8))).number())) * V(3));
                    for(V v_k = V(0); V(v_k < V(5)); (v_k++)){
                        verifyBudget();
                        V v_r = (v_R * (V(1) - (v_k * V(0.18))));
                        V v_q = v_grow({(V(4) - v_k)});
                        if(V(v_q <= V(0))){
                            continue;
                        }
                        V v_pts = v_arcP({v_sp[L"cx"_k], v_yb, v_r, (V(180) + v_rot), ((V(180) + v_rot) + (V(180) * v_E[L"outCubic"_k]({root[L"clamp"_k]({v_q})}))), V(36)});
                        if(V(v_k == V(4))){
                            v_polys({v_env, list({v_arcP({v_sp[L"cx"_k], v_yb, (v_r * v_q), V(180), V(360), V(20)})}), v_ac, v_a});
                        }else{
                            v_stroke({v_env, v_pts, ((v_k % V(2)) ? v_ac : v_sc[L"fg"_k]), (V(3) * v_u), v_a, V(false), record({{L"cap"_k, L"butt"_v}})});
                        }
                    }
                    v_segs({v_env, list({list({(v_sp[L"cx"_k] - (v_R * V(1.1))), v_yb, (v_sp[L"cx"_k] + (v_R * V(1.1))), v_yb})}), v_sc[L"fg"_k], maximum({V(1), v_u}), ((V(0.7) * v_a) * v_inE({v_env, V(0.4)}))});
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"loopArrows"_k) = record({
        {L"name"_k, L"循環矢印"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"arrows"_v},
        {L"draw"_k, formula([=](Arguments args293) mutable -> V {
            V v_env = args293[0];
            V v_bb0 = args293[1];
            V v_P = args293[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item294 = v_env;
            V v_sc = item294[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.055)), (V(36) * v_u), (V(70) * v_u)});
            V v_sp = v_spot({v_env, v_bb, (v_R * V(2.8)), (v_R * V(2.8)), v_P, (V(22) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_cx = v_sp[L"cx"_k];
            V v_cy = v_sp[L"cy"_k];
            V v_n = (V(2) + ((v_P[L"n"_k] | V(0)) % V(2)));
            V v_dir = (v_P[L"right"_k] ? V(1) : (-V(1)));
            V v_ac = v_ACC({v_env});
            V v_lw = maximum({V(1.4), (V(2.4) * v_u)});
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_rot = ((v_dir * ((v_env[L"ltb"_k] * V(70)) + ((V(1) - v_e) * (-V(120))))) + (v_P[L"r"_k] * V(360)));
            V v_seg = (V(360) / v_n);
            V v_sw = ((v_seg - V(38)) * v_e);
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_a0 = (v_rot + (v_k * v_seg));
                V v_a1 = (v_a0 + (v_dir * v_sw));
                v_stroke({v_env, v_arcP({v_cx, v_cy, v_R, v_a0, v_a1, V(30)}), v_sc[L"fg"_k], v_lw, v_a, V(false), record({{L"cap"_k, L"round"_v}})});
                V v_an = (v_a1 * v_DEG);
                V v_tx = ((-V(std::sin((v_an).number()))) * v_dir);
                V v_ty = (V(std::cos((v_an).number())) * v_dir);
                V v_px = (v_cx + (V(std::cos((v_an).number())) * v_R));
                V v_py = (v_cy + (V(std::sin((v_an).number())) * v_R));
                V v_hs = ((V(7) * v_u) * v_e);
                v_polys({v_env, list({list({list({(v_px + ((v_tx * v_hs) * V(1.3))), (v_py + ((v_ty * v_hs) * V(1.3)))}), list({((v_px - ((v_tx * v_hs) * V(0.4))) + (V(std::cos((v_an).number())) * v_hs)), ((v_py - ((v_ty * v_hs) * V(0.4))) + (V(std::sin((v_an).number())) * v_hs))}), list({((v_px - ((v_tx * v_hs) * V(0.4))) - (V(std::cos((v_an).number())) * v_hs)), ((v_py - ((v_ty * v_hs) * V(0.4))) - (V(std::sin((v_an).number())) * v_hs))})})}), v_ac, v_a});
            }
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R * V(1.32)), V(nullptr), v_sc[L"sub"_k], maximum({V(1), (V(0.8) * v_u)}), ((V(0.35) * v_a) * v_e), V(false)});
            V v_fs = (v_R * V(0.5));
            V v_loops = (V(1) + V(std::floor(((v_env[L"lt"_k] / V(1.1))).number())));
            v_label({v_env, (L"×"_v + string(v_loops)), v_cx, v_cy, record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.2)}))}, {L"track"_k, V(0.02)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"starburst"_k) = record({
        {L"name"_k, L"スターバースト"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args295) mutable -> V {
            V v_env = args295[0];
            V v_bb0 = args295[1];
            V v_P = args295[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item296 = v_env;
            V v_sc = item296[L"sc"_k];
            V v_ctx = item296[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.068)), (V(44) * v_u), (V(88) * v_u)});
            V v_sp = v_nearBB({v_env, v_bb, (v_R * V(2.2)), (v_R * V(2.2)), v_P, (V(14) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.05)) / V(0.4))}), V(2.2)});
            if(V(v_q <= V(0))){
                return V{};
            }
            V v_rot = ((((v_env[L"ltb"_k] * V(9)) + ((V(1) - v_q) * (-V(120)))) + (v_P[L"r"_k] * V(30))) * v_DEG);
            V v_N = V(22);
            V v_ac = v_ACC({v_env});
            V v_pts = list({});
            for(V v_i = V(0); V(v_i < (v_N * V(2))); (v_i++)){
                verifyBudget();
                V v_an = ((v_i / (v_N * V(2))) * v_TAU);
                V v_r = ((v_i % V(2)) ? (v_R * V(0.83)) : v_R);
                v_pts.invoke(L"push"_k, {list({(V(std::cos((v_an).number())) * v_r), (V(std::sin((v_an).number())) * v_r)})});
            }
            V v_txtC = (V(root[L"lum"_k]({v_ac}) > V(0.55)) ? L"#000000"_v : v_sc[L"bg"_k]);
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_sp[L"cx"_k], v_sp[L"cy"_k]});
            v_ctx.invoke(L"rotate"_k, {v_rot});
            v_ctx.invoke(L"scale"_k, {v_q, v_q});
            v_polys({v_env, list({v_pts}), v_ac, (V(0.97) * v_a)});
            v_env.invoke(L"circle"_k, {V(0), V(0), (v_R * V(0.7)), V(nullptr), v_txtC, maximum({V(1), (V(1.2) * v_u)}), (V(0.55) * v_a), V(false)});
            V v_v = ((v_P[L"v"_k] | V(0)) % V(5));
            V v_ch = v_lyricChar({v_env, V(9)});
            V v_txt = list({(L"No."_v + string(v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))}))), L"NEW"_v, L"HIT!"_v, ([&](V t)->V{return bool(t) ? t : L"♪"_v;})(v_ch), L"LOVE"_v})[v_v];
            V v_font = (V(v_v == V(3)) ? v_serifF({v_env}) : v_dispF({v_env}));
            V v_fs = (v_R * (V(v_v == V(3)) ? V(0.7) : V(0.42)));
            V v_tw = v_textW({v_txt, v_font, v_fs, V(0.02)});
            if(V(v_tw > (v_R * V(1.15)))){
                (v_fs *= ((v_R * V(1.15)) / v_tw));
            }
            v_ctx.invoke(L"rotate"_k, {((-v_rot) * V(0.85))});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_txt}, {L"font"_k, v_font}, {L"size"_k, v_fs}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_txtC}, {L"alpha"_k, v_a}, {L"track"_k, V(0.02)}, {L"ghost"_k, V(false)}})});
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    }));
    V v_SEI = list({list({list({V(0.1), V(0.12)}), list({V(0.9), V(0.12)})}), list({list({V(0.5), V(0.12)}), list({V(0.5), V(0.9)})}), list({list({V(0.5), V(0.5)}), list({V(0.84), V(0.5)})}), list({list({V(0.22), V(0.46)}), list({V(0.22), V(0.9)})}), list({list({V(0.02), V(0.9)}), list({V(0.98), V(0.9)})})});
    (v_DEF.at(L"tally"_k) = record({
        {L"name"_k, L"正の字"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"counter"_v},
        {L"draw"_k, formula([=](Arguments args297) mutable -> V {
            V v_env = args297[0];
            V v_bb0 = args297[1];
            V v_P = args297[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item298 = v_env;
            V v_sc = item298[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_nC = (V(2) + ((v_P[L"n"_k] | V(0)) % V(2)));
            V v_S = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.064)), (V(40) * v_u), (V(76) * v_u)});
            V v_gp = (v_S * V(0.3));
            V v_fs = (v_FS({v_env}) * V(1.05));
            V v_w = (((v_nC * v_S) + ((v_nC - V(1)) * v_gp)) + (v_fs * V(3.2)));
            V v_h = (v_S * V(1.1));
            V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_P, (V(24) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_total = (v_nC * V(5));
            V v_dt = root[L"clamp"_k]({(((v_env[L"cut"_k][L"dur"_k] * V(0.75)) - V(0.2)) / v_total), V(0.09), V(0.26)});
            V v_col = (v_P[L"accent"_k] ? v_ACC({v_env}) : v_sc[L"fg"_k]);
            V v_lw = maximum({V(1.6), (V(3) * v_u)});
            V v_count = V(0);
            for(V v_c = V(0); V(v_c < v_nC); (v_c++)){
                verifyBudget();
                V v_x0 = (v_sp[L"x"_k] + (v_c * (v_S + v_gp)));
                V v_y0 = (v_sp[L"y"_k] + ((v_h - v_S) / V(2)));
                V v_tilt = ((root[L"rs"_k]({v_P[L"seed"_k], v_c, V(1)}) * V(4)) * v_DEG);
                for(V v_k = V(0); V(v_k < V(5)); (v_k++)){
                    verifyBudget();
                    V v_idx = ((v_c * V(5)) + v_k);
                    V v_t0 = (V(0.1) + (v_idx * v_dt));
                    V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t0) / minimum({V(0.14), (v_dt * V(0.9))}))})});
                    if(V(v_e <= V(0))){
                        continue;
                    }
                    if(V(v_e >= V(1))){
                        (v_count++);
                    }
                    V v_j = formula([=](Arguments args299) mutable -> V {
                        V v_i = args299[0];
                        return (root[L"rs"_k]({v_P[L"seed"_k], v_idx, v_i}) * V(0.035));
                    });
                    V v_p = v_SEI[v_k].invoke(L"map"_k, {formula([&](Arguments args300) mutable -> V {
                        V item301 = args300[0];
                        V v_x = item301[0u];
                        V v_y = item301[1u];
                        V v_i = args300[1];
                        return list({(v_x + v_j({(v_i * V(2))})), (v_y + v_j({((v_i * V(2)) + V(1))}))});
                    })}).invoke(L"map"_k, {formula([&](Arguments args302) mutable -> V {
                        V item303 = args302[0];
                        V v_x = item303[0u];
                        V v_y = item303[1u];
                        V v_X = ((v_x - V(0.5)) * v_S);
                        V v_Y = ((v_y - V(0.5)) * v_S);
                        return list({(((v_x0 + (v_S / V(2))) + (v_X * V(std::cos((v_tilt).number())))) - (v_Y * V(std::sin((v_tilt).number())))), (((v_y0 + (v_S / V(2))) + (v_X * V(std::sin((v_tilt).number())))) + (v_Y * V(std::cos((v_tilt).number()))))});
                    })});
                    v_stroke({v_env, v_part({v_p, V(0), v_e}), v_col, v_lw, (V(0.95) * v_a), V(false), record({{L"cap"_k, L"round"_v}})});
                }
            }
            V v_lx = (((v_sp[L"x"_k] + (v_nC * (v_S + v_gp))) - v_gp) + (v_fs * V(0.8)));
            v_label({v_env, L"×"_v, v_lx, (v_sp[L"y"_k] + (v_h / V(2))), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.1)}))}})});
            v_label({v_env, v_pad2({v_count}), (v_lx + (v_fs * V(0.9))), (v_sp[L"y"_k] + (v_h / V(2))), record({{L"size"_k, (v_fs * V(1.3))}, {L"color"_k, (V(v_count >= v_total) ? v_ACC({v_env}) : v_sc[L"fg"_k])}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.1)}))}, {L"track"_k, V(0.04)}})});
            return {};
        })}
    }));
    V v_CURSOR = list({list({V(0), V(0)}), list({V(0), V(1)}), list({V(0.27), V(0.76)}), list({V(0.45), V(1.13)}), list({V(0.6), V(1.06)}), list({V(0.42), V(0.7)}), list({V(0.74), V(0.7)})});
    (v_DEF.at(L"cursorClick"_k) = record({
        {L"name"_k, L"カーソル"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"arrows"_v},
        {L"draw"_k, formula([=](Arguments args304) mutable -> V {
            V v_env = args304[0];
            V v_bb0 = args304[1];
            V v_P = args304[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item305 = v_env;
            V v_W = item305[L"W"_k];
            V v_H = item305[L"H"_k];
            V v_sc = item305[L"sc"_k];
            V v_ctx = item305[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_Sc = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.034)), (V(24) * v_u), (V(42) * v_u)});
            V v_ac = v_ACC({v_env});
            V v_marquee = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(1));
            V v_pad = ((V(14) * v_u) + (v_bh({v_bb}) * V(0.06)));
            V v_lw = maximum({V(1), (V(1.2) * v_u)});
            V v_tip;
            if(v_marquee){
                V v_A = list({root[L"clamp"_k]({(v_bb[L"x0"_k] - v_pad), (v_m * V(0.4)), v_W}), root[L"clamp"_k]({(v_bb[L"y0"_k] - v_pad), (v_m * V(0.4)), v_H})});
                V v_B = list({root[L"clamp"_k]({(v_bb[L"x1"_k] + v_pad), V(0), (v_W - (v_m * V(0.4)))}), root[L"clamp"_k]({(v_bb[L"y1"_k] + v_pad), V(0), (v_H - (v_m * V(0.4)))})});
                V v_enter = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.3))})});
                V v_drag = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.3)) / V(0.6))})});
                V v_start = list({(v_A[V(0)] - (V(60) * v_u)), (v_A[V(1)] - (V(90) * v_u))});
                (v_tip = (V(v_drag <= V(0)) ? v_L2({v_start, v_A, v_enter}) : v_L2({v_A, v_B, v_drag})));
                if(V(v_env[L"lt"_k] > V(0.95))){
                    (v_tip = list({(v_B[V(0)] + ((V(18) * v_u) * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.95)) / V(0.4))})}))), (v_B[V(1)] + ((V(12) * v_u) * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.95)) / V(0.4))})})))}));
                }
                if(V(v_drag > V(0))){
                    V v_C = (V(v_drag < V(1)) ? v_tip : v_B);
                    V v_x0 = minimum({v_A[V(0)], v_C[V(0)]});
                    V v_y0 = minimum({v_A[V(1)], v_C[V(1)]});
                    V v_x1 = maximum({v_A[V(0)], v_C[V(0)]});
                    V v_y1 = maximum({v_A[V(1)], v_C[V(1)]});
                    V v_ph = ((v_env[L"ltb"_k] * V(30)) * v_u);
                    v_dash({v_env, v_x0, v_y0, v_x1, v_y0, (V(6) * v_u), (V(4) * v_u), v_sc[L"fg"_k], v_lw, (V(0.9) * v_o), v_ph});
                    v_dash({v_env, v_x1, v_y0, v_x1, v_y1, (V(6) * v_u), (V(4) * v_u), v_sc[L"fg"_k], v_lw, (V(0.9) * v_o), v_ph});
                    v_dash({v_env, v_x1, v_y1, v_x0, v_y1, (V(6) * v_u), (V(4) * v_u), v_sc[L"fg"_k], v_lw, (V(0.9) * v_o), v_ph});
                    v_dash({v_env, v_x0, v_y1, v_x0, v_y0, (V(6) * v_u), (V(4) * v_u), v_sc[L"fg"_k], v_lw, (V(0.9) * v_o), v_ph});
                    if(V(v_drag >= V(1))){
                        V v_hs = (V(3.5) * v_u);
                        V v_hq = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.9)) / V(0.25))}), V(2)}) * v_hs);
                        V v_hl = list({});
                        V sourceentry306 = list({list({v_x0, v_y0}), list({v_x1, v_y0}), list({v_x1, v_y1}), list({v_x0, v_y1}), list({((v_x0 + v_x1) / V(2)), v_y0}), list({((v_x0 + v_x1) / V(2)), v_y1}), list({v_x0, ((v_y0 + v_y1) / V(2))}), list({v_x1, ((v_y0 + v_y1) / V(2))})});
                        for(V entry306 : sourceentry306.each()){
                            verifyBudget();
                            V item307 = entry306;
                            V v_x = item307[0u];
                            V v_y = item307[1u];
                            v_hl.invoke(L"push"_k, {list({(v_x - v_hq), (v_y - v_hq), (v_hq * V(2)), (v_hq * V(2))})});
                        }
                        v_rects({v_env, v_hl, v_ac, v_o});
                        v_label({v_env, (L""_v + string(round((v_x1 - v_x0))) + L" × "_v + string(round((v_y1 - v_y0)))), v_x1, (v_y1 + (v_FS({v_env}) * V(1.1))), record({{L"size"_k, (v_FS({v_env}) * V(0.8))}, {L"align"_k, L"right"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_o * root[L"clamp"_k]({((v_env[L"lt"_k] - V(1)) / V(0.3))}))}})});
                    }
                }
            }else{
                V v_sx = (v_P[L"right"_k] ? V(1) : (-V(1)));
                V v_target = list({(V(v_sx > V(0)) ? (v_bb[L"x1"_k] + (V(10) * v_u)) : ((v_bb[L"x0"_k] - (V(10) * v_u)) - (v_Sc * V(0.7)))), ((v_P[L"low"_k] ? v_bb[L"y1"_k] : v_bb[L"y0"_k]) + (v_P[L"low"_k] ? (V(8) * v_u) : ((-v_Sc) * V(1.2))))});
                (v_target.at(V(0)) = root[L"clamp"_k]({v_target[V(0)], (v_m * V(0.5)), ((v_W - (v_m * V(0.5))) - v_Sc)}));
                (v_target.at(V(1)) = root[L"clamp"_k]({v_target[V(1)], (v_m * V(0.5)), ((v_H - (v_m * V(0.5))) - (v_Sc * V(1.2)))}));
                V v_from = list({(v_target[V(0)] + ((v_sx * v_W) * V(0.22))), (v_target[V(1)] + (v_H * V(0.18)))});
                V v_mv = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.55))})});
                (v_tip = list({(root[L"lerp"_k]({v_from[V(0)], v_target[V(0)], v_mv}) + ((V(std::sin(((v_mv * V(3.141592653589793))).number())) * V(30)) * v_u)), root[L"lerp"_k]({v_from[V(1)], v_target[V(1)], v_mv})}));
                V v_away = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
                (v_tip = list({(v_tip[V(0)] + (((v_sx * v_away) * V(60)) * v_u)), (v_tip[V(1)] + ((v_away * V(40)) * v_u))}));
                V sourceentry308 = list({V(0.62), V(0.84), V(1.9)});
                for(V entry308 : sourceentry308.each()){
                    verifyBudget();
                    V v_tc = entry308;
                    V v_q = ((v_env[L"lt"_k] - v_tc) / V(0.5));
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                        continue;
                    }
                    v_env.invoke(L"circle"_k, {v_target[V(0)], v_target[V(1)], ((V(6) + (V(26) * v_E[L"outCubic"_k]({v_q}))) * v_u), V(nullptr), v_ac, ((V(2) * v_u) * (V(1) - v_q)), (v_o * (V(1) - v_q)), V(false)});
                }
                V v_tq = root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.9)) / V(0.25))});
                if(V(v_tq > V(0))){
                    V v_txt = (L"LYRIC "_v + string(v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))})));
                    V v_fs = (v_FS({v_env}) * V(0.85));
                    V v_tw = (v_textW({v_txt, v_monoF({v_env}), v_fs, V(0.1)}) + (V(16) * v_u));
                    V v_th = (v_fs * V(1.9));
                    V v_bx = root[L"clamp"_k]({(v_target[V(0)] + (v_Sc * V(0.9))), (v_m * V(0.4)), ((v_W - (v_m * V(0.4))) - v_tw)});
                    V v_by = root[L"clamp"_k]({(v_target[V(1)] + (v_Sc * V(1.25))), (v_m * V(0.4)), ((v_H - (v_m * V(0.4))) - v_th)});
                    if(V(!v_hitBB({v_bx, v_by, (v_bx + v_tw), (v_by + v_th), v_bb, V(2)}))){
                        v_rrFill({v_env, v_bx, v_by, v_tw, (v_th * v_E[L"outBack"_k]({v_tq, V(1.5)})), (V(4) * v_u), v_sc[L"fg"_k], (V(0.92) * v_o)});
                        v_label({v_env, v_txt, (v_bx + (v_tw / V(2))), (v_by + (v_th / V(2))), record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"bg"_k]}, {L"alpha"_k, (v_o * v_tq)}, {L"track"_k, V(0.1)}})});
                    }
                }
            }
            V v_click = ([&](V t)->V{return bool(t) ? list({V(0.62), V(0.84), V(1.9)}).invoke(L"some"_k, {formula([&](Arguments args309) mutable -> V {
                V v_tc = args309[0];
                return ([&](V t)->V{return bool(t) ? V(v_env[L"lt"_k] < (v_tc + V(0.1))) : t;})(V(v_env[L"lt"_k] > v_tc));
            })}) : t;})(V(!v_marquee));
            V v_s = (v_Sc * (v_click ? V(0.86) : V(1)));
            V v_pts = v_CURSOR.invoke(L"map"_k, {formula([&](Arguments args310) mutable -> V {
                V item311 = args310[0];
                V v_x = item311[0u];
                V v_y = item311[1u];
                return list({(v_tip[V(0)] + (v_x * v_s)), (v_tip[V(1)] + (v_y * v_s))});
            })});
            v_polys({v_env, list({v_pts.invoke(L"map"_k, {formula([&](Arguments args312) mutable -> V {
                V item313 = args312[0];
                V v_x = item313[0u];
                V v_y = item313[1u];
                return list({(v_x + (V(3) * v_u)), (v_y + (V(4) * v_u))});
            })})}), v_sc[L"sub"_k], (V(0.3) * v_o)});
            v_polys({v_env, list({v_pts}), v_sc[L"fg"_k], v_o});
            v_strokes({v_env, list({v_pts}), v_sc[L"bg"_k], maximum({V(1), (V(1.4) * v_u)}), v_o, V(false), record({{L"close"_k, V(true)}, {L"join"_k, L"round"_v}})});
            return {};
        })}
    }));
    (v_DEF.at(L"windowChrome"_k) = record({
        {L"name"_k, L"ウィンドウ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"brackets"_v},
        {L"draw"_k, formula([=](Arguments args314) mutable -> V {
            V v_env = args314[0];
            V v_bb0 = args314[1];
            V v_P = args314[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item315 = v_env;
            V v_W = item315[L"W"_k];
            V v_H = item315[L"H"_k];
            V v_sc = item315[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_bar = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.036)), (V(26) * v_u), (V(44) * v_u)});
            V v_px = ((V(30) * v_u) + (v_bw({v_bb}) * V(0.03)));
            V v_py = ((V(20) * v_u) + (v_bh({v_bb}) * V(0.08)));
            V v_X0 = (v_bb[L"x0"_k] - v_px);
            V v_X1 = (v_bb[L"x1"_k] + v_px);
            V v_Y0 = ((v_bb[L"y0"_k] - v_py) - v_bar);
            V v_Y1 = ((v_bb[L"y1"_k] + v_py) + (v_bar * V(0.6)));
            (v_X0 = maximum({v_X0, (v_m * V(0.35))}));
            (v_X1 = minimum({v_X1, (v_W - (v_m * V(0.35)))}));
            (v_Y0 = maximum({v_Y0, (v_m * V(0.35))}));
            (v_Y1 = minimum({v_Y1, (v_H - (v_m * V(0.35)))}));
            if(V((v_Y0 + v_bar) > (v_bb[L"y0"_k] - (V(4) * v_u)))){
                (v_Y0 = ((v_bb[L"y0"_k] - (V(4) * v_u)) - v_bar));
            }
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})}) * (V(1) - (V(0.06) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_s = (V(0.94) + (V(0.06) * v_e));
            V v_cx = ((v_X0 + v_X1) / V(2));
            V v_cy = ((v_Y0 + v_Y1) / V(2));
            V v_T = formula([=](Arguments args316) mutable -> V {
                V v_x = args316[0];
                V v_y = args316[1];
                return list({(v_cx + ((v_x - v_cx) * v_s)), (v_cy + ((v_y - v_cy) * v_s))});
            });
            V item317 = v_T({v_X0, v_Y0});
            V v_x0 = item317[0u];
            V v_y0 = item317[1u];
            V item318 = v_T({v_X1, v_Y1});
            V v_x1 = item318[0u];
            V v_y1 = item318[1u];
            V v_lw = maximum({V(1), (V(1.4) * v_u)});
            V v_a = (v_o * root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.15))}));
            V v_r = (V(8) * v_u);
            V v_ac = v_ACC({v_env});
            V v_mac = V(((v_P[L"v"_k] | V(0)) % V(2)) == V(0));
            v_rrStroke({v_env, v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), v_r, v_sc[L"fg"_k], v_lw, (V(0.9) * v_a)});
            v_rrFill({v_env, v_x0, v_y0, (v_x1 - v_x0), (v_bar * v_s), v_r, v_sc[L"fg"_k], (V(0.1) * v_a)});
            v_segs({v_env, list({list({v_x0, (v_y0 + (v_bar * v_s)), v_x1, (v_y0 + (v_bar * v_s))})}), v_sc[L"fg"_k], v_lw, (V(0.8) * v_a)});
            V v_be = v_inE({v_env, V(0.3), V(0.2)});
            V v_by = (v_y0 + ((v_bar * v_s) / V(2)));
            V v_br = (v_bar * V(0.17));
            if(v_mac){
                V v_cs2 = list({v_ac, v_ACC2({v_env}), v_sc[L"sub"_k]});
                v_cs2.invoke(L"forEach"_k, {formula([&](Arguments args319) mutable -> V {
                    V v_c = args319[0];
                    V v_k = args319[1];
                    return v_env.invoke(L"circle"_k, {((v_x0 + (v_bar * V(0.55))) + ((v_k * v_br) * V(3))), v_by, (v_br * v_be), v_c, V(nullptr), V(0), v_a, V(false)});
                })});
            }else{
                V v_bx = (v_x1 - (v_bar * V(0.6)));
                V v_k = (v_br * v_be);
                v_segs({v_env, list({list({(v_bx - v_k), (v_by - v_k), (v_bx + v_k), (v_by + v_k)}), list({(v_bx - v_k), (v_by + v_k), (v_bx + v_k), (v_by - v_k)})}), v_sc[L"fg"_k], v_lw, v_a});
                v_rrStroke({v_env, ((v_bx - (v_bar * V(0.95))) - v_k), (v_by - v_k), (v_k * V(2)), (v_k * V(2)), V(0), v_sc[L"fg"_k], v_lw, v_a});
                v_segs({v_env, list({list({((v_bx - (v_bar * V(1.9))) - v_k), v_by, ((v_bx - (v_bar * V(1.9))) + v_k), v_by})}), v_sc[L"fg"_k], v_lw, v_a});
            }
            V v_fs = (v_FS({v_env}) * V(0.92));
            V v_title = (L"lyric_"_v + string(v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))})) + L".txt"_v);
            v_label({v_env, v_title, ((v_x0 + v_x1) / V(2)), v_by, record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * v_be)}, {L"track"_k, V(0.08)}})});
            V v_sbx = (v_x1 - (V(9) * v_u));
            V v_st = ((v_y0 + (v_bar * v_s)) + (V(8) * v_u));
            V v_sbH = ((v_y1 - (V(8) * v_u)) - v_st);
            if(([&](V t)->V{return bool(t) ? V(v_sbx > (v_bb[L"x1"_k] + (V(12) * v_u))) : t;})(V(v_sbH > (V(30) * v_u)))){
                v_segs({v_env, list({list({v_sbx, v_st, v_sbx, (v_st + (v_sbH * v_be))})}), v_sc[L"sub"_k], maximum({V(1), v_u}), (V(0.4) * v_a)});
                V v_th = (v_sbH * V(0.35));
                V v_ty = (v_st + ((v_sbH - v_th) * root[L"clamp"_k]({(v_env[L"lt"_k] / maximum({V(1), v_env[L"cut"_k][L"dur"_k]}))})));
                v_rrFill({v_env, (v_sbx - (V(2) * v_u)), v_ty, (V(4) * v_u), (v_th * v_be), (V(2) * v_u), v_sc[L"sub"_k], (V(0.8) * v_a)});
            }
            if(V((v_y1 - v_bb[L"y1"_k]) > (v_fs * V(1.4)))){
                v_label({v_env, (L"Ln "_v + string(v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))})) + L", Col "_v + string(flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k]))})[L"length"_k]) + L"   UTF-8"_v), (v_x1 - (V(14) * v_u)), (v_y1 - (v_fs * V(0.8))), record({{L"size"_k, (v_fs * V(0.8))}, {L"align"_k, L"right"_v}, {L"alpha"_k, ((v_a * v_be) * V(0.8))}, {L"track"_k, V(0.08)}})});
            }
            return {};
        })}
    }));
    bindFormula(v_bandSpot, [=](Arguments args320) mutable -> V {
        V v_env = args320[0];
        V v_bb = args320[1];
        V v_w = args320[2];
        V v_h = args320[3];
        V v_P = args320[4];
        V v_gap = args320[5];
        V item321 = v_env;
        V v_W = item321[L"W"_k];
        V v_H = item321[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.8));
        V sourceentry322 = (v_P[L"low"_k] ? list({V(false), V(true)}) : list({V(true), V(false)}));
        for(V entry322 : sourceentry322.each()){
            verifyBudget();
            V v_below = entry322;
            V v_y = (v_below ? (v_bb[L"y1"_k] + v_gap) : ((v_bb[L"y0"_k] - v_gap) - v_h));
            if(([&](V t)->V{return bool(t) ? t : V((v_y + v_h) > (v_H - v_m));})(V(v_y < v_m))){
                continue;
            }
            V v_x = root[L"clamp"_k]({(((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)) - (v_w / V(2))), v_m, ((v_W - v_m) - v_w)});
            return record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"cx"_k, (v_x + (v_w / V(2)))}, {L"cy"_k, (v_y + (v_h / V(2)))}, {L"ok"_k, V(true)}});
        }
        return v_spot({v_env, v_bb, v_w, v_h, v_P, v_gap});
    });
    (v_DEF.at(L"progressBar"_k) = record({
        {L"name"_k, L"読み込みバー"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"bars"_v},
        {L"draw"_k, formula([=](Arguments args323) mutable -> V {
            V v_env = args323[0];
            V v_bb0 = args323[1];
            V v_P = args323[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item324 = v_env;
            V v_W = item324[L"W"_k];
            V v_sc = item324[L"sc"_k];
            V v_ctx = item324[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fs = (v_FS({v_env}) * V(0.9));
            V v_th = root[L"clamp"_k]({(minimum({v_W, v_env[L"H"_k]}) * V(0.014)), (V(10) * v_u), (V(18) * v_u)});
            V v_w = minimum({(v_W * V(0.4)), (V(460) * v_u), maximum({(v_bw({v_bb}) * V(0.65)), (V(260) * v_u)})});
            V v_h = (v_th + (v_fs * V(3.2)));
            V v_sp = v_bandSpot({v_env, v_bb, v_w, v_h, v_P, (V(26) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_ac = v_ACC({v_env});
            V v_x0 = v_sp[L"x"_k];
            V v_ty = (v_sp[L"y"_k] + (v_fs * V(1.5)));
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})});
            V v_tw = (v_w * v_e);
            V v_tx = (v_x0 + ((v_w - v_tw) / V(2)));
            V v_T = maximum({V(0.8), ((v_env[L"cut"_k][L"dur"_k] * V(0.85)) - V(0.3))});
            V v_p = V(0);
            for(V v_k = V(0); V(v_k < V(5)); (v_k++)){
                verifyBudget();
                V v_t0 = ((V(0.25) + ((v_T * v_k) / V(5))) + ((root[L"r"_k]({v_P[L"seed"_k], v_k, V(1)}) * v_T) * V(0.08)));
                V v_d = ((v_T / V(5)) * (V(0.35) + (root[L"r"_k]({v_P[L"seed"_k], v_k, V(2)}) * V(0.4))));
                (v_p += (V(0.2) * v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t0) / v_d)})})));
            }
            (v_p = root[L"clamp"_k]({v_p}));
            v_rrStroke({v_env, v_tx, v_ty, v_tw, v_th, (v_th / V(2)), v_sc[L"fg"_k], maximum({V(1), (V(1.2) * v_u)}), (V(0.8) * v_a)});
            V v_fw = maximum({V(0), ((v_tw - (V(4) * v_u)) * v_p)});
            if(V(v_fw > V(1))){
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_rrPath({v_ctx, (v_tx + (V(2) * v_u)), (v_ty + (V(2) * v_u)), v_fw, (v_th - (V(4) * v_u)), ((v_th - (V(4) * v_u)) / V(2))});
                v_ctx.invoke(L"clip"_k);
                v_rects({v_env, list({list({v_tx, v_ty, v_tw, v_th})}), v_ac, v_a});
                V v_st = list({});
                V v_gap = (V(12) * v_u);
                V v_off = (((v_env[L"ltb"_k] * V(26)) * v_u) % v_gap);
                for(V v_x = ((v_tx - v_th) + v_off); V(v_x < ((v_tx + v_fw) + v_th)); (v_x += v_gap)){
                    verifyBudget();
                    v_st.invoke(L"push"_k, {list({v_x, (v_ty + v_th), (v_x + v_th), v_ty})});
                }
                v_segs({v_env, v_st, (V(root[L"lum"_k]({v_ac}) > V(0.5)) ? L"#000000"_v : L"#ffffff"_v), (V(4) * v_u), (V(0.16) * v_a)});
                v_ctx.invoke(L"restore"_k);
            }
            V v_done = V(v_p >= V(0.999));
            V v_le = v_inE({v_env, V(0.3), V(0.15)});
            V v_dots3 = L"."_v.invoke(L"repeat"_k, {(V(std::floor(((v_env[L"ltb"_k] * V(3))).number())) % V(4))});
            v_label({v_env, (v_done ? L"Complete"_v : (L"Loading"_v + v_dots3)), v_tx, (v_sp[L"y"_k] + (v_fs * V(0.6))), record({{L"size"_k, v_fs}, {L"font"_k, v_bodyF({v_env})}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * v_le)}, {L"track"_k, V(0.04)}})});
            v_label({v_env, (L""_v + string(V(std::floor(((v_p * V(100))).number()))) + L"%"_v), (v_tx + v_tw), (v_sp[L"y"_k] + (v_fs * V(0.6))), record({{L"size"_k, v_fs}, {L"align"_k, L"right"_v}, {L"color"_k, (v_done ? v_ac : v_sc[L"fg"_k])}, {L"alpha"_k, (v_a * v_le)}})});
            V v_tot = (V(8) + ((root[L"h"_k]({v_P[L"seed"_k], V(3)}) % V(400)) / V(10)));
            v_label({v_env, (L""_v + string((v_tot * v_p).invoke(L"toFixed"_k, {V(1)})) + L" MB / "_v + string(v_tot.invoke(L"toFixed"_k, {V(1)})) + L" MB"_v), (v_tx + v_tw), ((v_ty + v_th) + (v_fs * V(1.1))), record({{L"size"_k, (v_fs * V(0.78))}, {L"align"_k, L"right"_v}, {L"alpha"_k, ((v_a * v_le) * V(0.85))}})});
            if(v_done){
                V v_ck = list({list({(v_tx + (V(2) * v_u)), ((v_ty + v_th) + (v_fs * V(1.1)))}), list({(v_tx + (V(6) * v_u)), (((v_ty + v_th) + (v_fs * V(1.1))) + (V(4) * v_u))}), list({(v_tx + (V(13) * v_u)), (((v_ty + v_th) + (v_fs * V(1.1))) - (V(5) * v_u))})});
                v_stroke({v_env, v_part({v_ck, V(0), root[L"clamp"_k]({(((v_env[L"lt"_k] - v_T) - V(0.3)) * V(4))})}), v_ac, (V(2) * v_u), v_a, V(false), record({{L"cap"_k, L"round"_v}, {L"join"_k, L"round"_v}})});
            }
            return {};
        })}
    }));
    V v_TOGGLE_LABELS = list({list({L"SHUFFLE"_v, L"REPEAT"_v, L"LYRICS"_v}), list({L"想い"_v, L"記憶"_v, L"未練"_v}), list({L"LOVE"_v, L"MEMORY"_v, L"REPLAY"_v}), list({L"声"_v, L"光"_v, L"夜"_v})});
    (v_DEF.at(L"toggleSwitch"_k) = record({
        {L"name"_k, L"トグル"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args325) mutable -> V {
            V v_env = args325[0];
            V v_bb0 = args325[1];
            V v_P = args325[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item326 = v_env;
            V v_sc = item326[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_n = (V(2) + ((v_P[L"n"_k] | V(0)) % V(2)));
            V v_th = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.034)), (V(24) * v_u), (V(44) * v_u)});
            V v_tw = (v_th * V(1.8));
            V v_rowH = (v_th * V(1.7));
            V v_fs = (v_th * V(0.58));
            V v_labs = v_TOGGLE_LABELS[((v_P[L"v"_k] | V(0)) % v_TOGGLE_LABELS[L"length"_k])];
            V v_lw0 = maximum(flatten({v_labs.invoke(L"slice"_k, {V(0), v_n}).invoke(L"map"_k, {formula([&](Arguments args327) mutable -> V {
                V v_l = args327[0];
                return v_textW({v_l, v_bodyF({v_env}), v_fs, V(0.12)});
            })})}).items());
            V v_w = ((v_lw0 + (V(16) * v_u)) + v_tw);
            V v_h = (v_n * v_rowH);
            V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_P, (V(24) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_ac = v_ACC({v_env});
            V v_knobC = (V(root[L"lum"_k]({v_ac}) > V(0.6)) ? L"#000000"_v : v_sc[L"bg"_k]);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_q = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.08))) / V(0.3))})});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_y = ((v_sp[L"y"_k] + (v_i * v_rowH)) + ((v_rowH - v_th) / V(2)));
                V v_x = ((v_sp[L"x"_k] + v_w) - v_tw);
                V v_on = v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.45)) - (v_i * V(0.32))) / V(0.25))}), V(1.6)});
                v_label({v_env, v_labs[v_i], v_sp[L"x"_k], (v_y + (v_th / V(2))), record({{L"size"_k, v_fs}, {L"font"_k, v_bodyF({v_env})}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * v_q)}, {L"track"_k, V(0.12)}})});
                v_rrFill({v_env, v_x, v_y, v_tw, v_th, (v_th / V(2)), v_ac, ((v_a * root[L"clamp"_k]({v_on})) * v_q)});
                v_rrStroke({v_env, v_x, v_y, v_tw, v_th, (v_th / V(2)), (V(root[L"clamp"_k]({v_on}) > V(0.5)) ? v_ac : v_sc[L"sub"_k]), maximum({V(1), (V(1.2) * v_u)}), (v_a * v_q)});
                V v_kx = ((v_x + (v_th / V(2))) + ((v_tw - v_th) * v_on));
                v_env.invoke(L"circle"_k, {v_kx, (v_y + (v_th / V(2))), ((v_th * V(0.38)) * v_q), (V(root[L"clamp"_k]({v_on}) > V(0.5)) ? v_knobC : v_sc[L"fg"_k]), V(nullptr), V(0), v_a, V(false)});
                if(V(v_i < (v_n - V(1)))){
                    v_segs({v_env, list({list({v_sp[L"x"_k], (v_sp[L"y"_k] + ((v_i + V(1)) * v_rowH)), (v_sp[L"x"_k] + (v_w * v_q)), (v_sp[L"y"_k] + ((v_i + V(1)) * v_rowH))})}), v_sc[L"sub"_k], maximum({V(1), (V(0.8) * v_u)}), (V(0.3) * v_a)});
                }
            }
            return {};
        })}
    }));
    (v_DEF.at(L"notifBell"_k) = record({
        {L"name"_k, L"通知"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"counter"_v},
        {L"draw"_k, formula([=](Arguments args328) mutable -> V {
            V v_env = args328[0];
            V v_bb0 = args328[1];
            V v_P = args328[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item329 = v_env;
            V v_sc = item329[L"sc"_k];
            V v_ctx = item329[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_S = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.075)), (V(48) * v_u), (V(92) * v_u)});
            V v_fs = (v_FS({v_env}) * V(0.95));
            V v_sp = v_spot({v_env, v_bb, (v_S * V(1.9)), ((v_S * V(1.7)) + (v_fs * V(1.8))), v_P, (V(22) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_ac = v_ACC({v_env});
            V v_cx = (v_sp[L"cx"_k] - (v_S * V(0.15)));
            V v_cy = (v_sp[L"y"_k] + (v_S * V(0.95)));
            V v_step = V(0.5);
            V v_k = maximum({V(0), (V(std::floor((((v_env[L"lt"_k] - V(0.35)) / v_step)).number())) + V(1))});
            V v_maxN = (V(3) + (root[L"h"_k]({v_P[L"seed"_k], V(2)}) % V(7)));
            V v_cnt = minimum({v_maxN, v_k});
            V v_since = (v_env[L"lt"_k] - (V(0.35) + ((minimum({v_k, v_maxN}) - V(1)) * v_step)));
            V v_ring = (V(v_cnt > V(0)) ? ((V(std::exp((((-v_since) * V(5))).number())) * V(std::sin(((v_since * V(30))).number()))) * V(16)) : V(0));
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.4))}), V(1.6)});
            V v_body = list({list({(-V(0.44)), V(0.36)})}).invoke(L"concat"_k, {v_bez({list({(-V(0.34)), V(0.26)}), list({(-V(0.38)), (-V(0.12))}), list({(-V(0.3)), (-V(0.45))}), list({V(0), (-V(0.47))}), V(12)}), v_bez({list({V(0), (-V(0.47))}), list({V(0.3), (-V(0.45))}), list({V(0.38), (-V(0.12))}), list({V(0.34), V(0.26)}), V(12)}), list({list({V(0.44), V(0.36)})})});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, (v_cy - (v_S * V(0.5)))});
            v_ctx.invoke(L"rotate"_k, {(v_ring * v_DEG)});
            v_ctx.invoke(L"translate"_k, {V(0), (v_S * V(0.5))});
            v_ctx.invoke(L"scale"_k, {v_e, v_e});
            V v_pts = v_body.invoke(L"map"_k, {formula([&](Arguments args330) mutable -> V {
                V item331 = args330[0];
                V v_x = item331[0u];
                V v_y = item331[1u];
                return list({(v_x * v_S), (v_y * v_S)});
            })});
            v_stroke({v_env, v_pts.invoke(L"concat"_k, {list({v_pts[V(0)]})}), v_sc[L"fg"_k], maximum({V(1.4), (V(2) * v_u)}), v_a, V(false), record({{L"join"_k, L"round"_v}, {L"cap"_k, L"round"_v}})});
            v_env.invoke(L"circle"_k, {V(0), ((-V(0.52)) * v_S), (V(0.06) * v_S), V(nullptr), v_sc[L"fg"_k], maximum({V(1.2), (V(1.6) * v_u)}), v_a, V(false)});
            v_env.invoke(L"arc"_k, {((V(std::sin((((v_ring * v_DEG) * V(2))).number())) * v_S) * V(0.08)), (V(0.44) * v_S), (V(0.1) * v_S), V(0), V(180), v_sc[L"fg"_k], maximum({V(1.4), (V(2) * v_u)}), v_a, V(false)});
            v_ctx.invoke(L"restore"_k);
            if(V(v_cnt > V(0))){
                V v_bump = (V(1) + (V(0.35) * V(std::exp((((-v_since) * V(9))).number()))));
                V v_br = ((v_S * V(0.26)) * v_bump);
                V v_bx = (v_cx + (v_S * V(0.36)));
                V v_by = (v_cy - (v_S * V(0.42)));
                v_env.invoke(L"circle"_k, {v_bx, v_by, v_br, v_ac, V(nullptr), V(0), v_a, V(false)});
                v_env.invoke(L"circle"_k, {v_bx, v_by, (v_br + (V(2) * v_u)), V(nullptr), v_sc[L"bg"_k], (V(2) * v_u), v_a, V(false)});
                v_label({v_env, (V(v_cnt >= V(9)) ? L"9+"_v : string(v_cnt)), v_bx, v_by, record({{L"size"_k, (v_br * V(1.15))}, {L"font"_k, v_dispF({v_env})}, {L"align"_k, L"center"_v}, {L"color"_k, (V(root[L"lum"_k]({v_ac}) > V(0.6)) ? L"#000000"_v : v_sc[L"bg"_k])}, {L"alpha"_k, v_a}, {L"track"_k, V(0)}})});
            }
            v_label({v_env, (L"通知 "_v + string(v_pad2({v_cnt})) + L"件"_v), v_cx, ((v_cy + (v_S * V(0.72))) + (v_fs * V(0.8))), record({{L"size"_k, v_fs}, {L"font"_k, v_bodyF({v_env})}, {L"align"_k, L"center"_v}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.3)}))}, {L"track"_k, V(0.1)}})});
            return {};
        })}
    }));
    V v_heartPts = formula([=](Arguments args332) mutable -> V {
        V v_cx = args332[0];
        V v_cy = args332[1];
        V v_s = args332[2];
        V v_o = list({});
        for(V v_i = V(0); V(v_i < V(36)); (v_i++)){
            verifyBudget();
            V v_t = ((v_i / V(36)) * v_TAU);
            V v_x = (V(16) * V(std::pow((V(std::sin((v_t).number()))).number(), (V(3)).number())));
            V v_y = ((((V(13) * V(std::cos((v_t).number()))) - (V(5) * V(std::cos(((V(2) * v_t)).number())))) - (V(2) * V(std::cos(((V(3) * v_t)).number())))) - V(std::cos(((V(4) * v_t)).number())));
            v_o.invoke(L"push"_k, {list({(v_cx + ((v_x * v_s) / V(17))), (v_cy - ((v_y * v_s) / V(17)))})});
        }
        return v_o;
    });
    (v_DEF.at(L"likeCounter"_k) = record({
        {L"name"_k, L"いいね"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"counter"_v},
        {L"draw"_k, formula([=](Arguments args333) mutable -> V {
            V v_env = args333[0];
            V v_bb0 = args333[1];
            V v_P = args333[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item334 = v_env;
            V v_sc = item334[L"sc"_k];
            V v_ctx = item334[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_S = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.042)), (V(28) * v_u), (V(52) * v_u)});
            V v_fs = (v_S * V(0.85));
            V v_font = v_monoF({v_env});
            V v_base = (V(1000) + (root[L"h"_k]({v_P[L"seed"_k], V(5)}) % V(90000)));
            V v_tLike = V(0.45);
            V v_inc = formula([=](Arguments args335) mutable -> V {
                V v_t = args335[0];
                return (V(v_t < v_tLike) ? V(0) : (V(1) + (V(std::floor(((maximum({V(0), ((v_t - v_tLike) - V(0.4))}) / V(0.38))).number())) * (V(1) + (root[L"h"_k]({v_P[L"seed"_k], V(6)}) % V(3))))));
            });
            V v_fmt = formula([=](Arguments args336) mutable -> V {
                V v_n = args336[0];
                return v_n.invoke(L"toLocaleString"_k, {L"en-US"_v});
            });
            V v_txtMax = v_fmt({(v_base + v_inc({v_env[L"cut"_k][L"dur"_k]}))});
            V v_w = (((v_S * V(2.4)) + v_textW({v_txtMax, v_font, v_fs, V(0.04)})) + (V(10) * v_u));
            V v_h = (v_S * V(2.4));
            V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_P, (V(20) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_ac = v_ACC({v_env});
            V v_hx = (v_sp[L"x"_k] + (v_S * V(1.2)));
            V v_hy = v_sp[L"cy"_k];
            V v_liked = root[L"clamp"_k]({((v_env[L"lt"_k] - v_tLike) / V(0.3))});
            V v_pop = (V(v_liked > V(0)) ? (V(1) + (V(0.35) * V(std::sin(((V(3.141592653589793) * root[L"clamp"_k]({(v_liked * V(1.4))}))).number())))) : v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.3))}), V(1.6)}));
            V v_hp = v_heartPts({v_hx, (v_hy + (v_S * V(0.05))), (v_S * v_pop)});
            if(V(v_liked > V(0))){
                v_polys({v_env, list({v_hp}), v_ac, v_a});
            }
            v_stroke({v_env, v_hp.invoke(L"concat"_k, {list({v_hp[V(0)]})}), (V(v_liked > V(0)) ? v_ac : v_sc[L"fg"_k]), maximum({V(1.4), (V(2) * v_u)}), v_a, V(false), record({{L"join"_k, L"round"_v}})});
            if(([&](V t)->V{return bool(t) ? V(v_liked < V(1)) : t;})(V(v_liked > V(0)))){
                v_env.invoke(L"circle"_k, {v_hx, v_hy, (v_S * (V(0.6) + (V(0.8) * v_liked))), V(nullptr), v_ac, ((V(2) * v_u) * (V(1) - v_liked)), (v_a * (V(1) - v_liked)), V(false)});
                V v_b = list({});
                for(V v_k = V(0); V(v_k < V(7)); (v_k++)){
                    verifyBudget();
                    V v_an = (((-V(90)) + ((v_k * V(360)) / V(7))) * v_DEG);
                    V v_d0 = (v_S * (V(0.9) + (V(0.7) * v_E[L"outCubic"_k]({v_liked}))));
                    v_b.invoke(L"push"_k, {list({(v_hx + (V(std::cos((v_an).number())) * v_d0)), (v_hy + (V(std::sin((v_an).number())) * v_d0)), ((V(2.4) * v_u) * (V(1) - v_liked))})});
                }
                v_dots({v_env, v_b, v_ac, v_a});
            }
            V v_t = v_env[L"lt"_k];
            V v_cur = (v_base + v_inc({v_t}));
            V v_prev = (v_base + v_inc({maximum({V(0), (v_t - V(0.16))})}));
            V v_lx = (v_hx + (v_S * V(1.25)));
            V v_ly = v_hy;
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(v_lx - (V(2) * v_u)), (v_ly - (v_fs * V(0.75))), v_w, (v_fs * V(1.5))});
            v_ctx.invoke(L"clip"_k);
            if(V(v_cur != v_prev)){
                V v_f = v_E[L"outCubic"_k]({root[L"clamp"_k]({((((((v_t - v_tLike) - V(0.4)) % V(0.38)) + V(0.38)) % V(0.38)) / V(0.16))})});
                v_label({v_env, v_fmt({v_prev}), v_lx, (v_ly - ((v_fs * V(1.2)) * v_f)), record({{L"size"_k, v_fs}, {L"font"_k, v_font}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * (V(1) - v_f))}, {L"track"_k, V(0.04)}})});
                v_label({v_env, v_fmt({v_cur}), v_lx, (v_ly + ((v_fs * V(1.2)) * (V(1) - v_f))), record({{L"size"_k, v_fs}, {L"font"_k, v_font}, {L"color"_k, (V(v_liked > V(0)) ? v_ac : v_sc[L"fg"_k])}, {L"alpha"_k, (v_a * v_f)}, {L"track"_k, V(0.04)}})});
            }else{
                v_label({v_env, v_fmt({v_cur}), v_lx, v_ly, record({{L"size"_k, v_fs}, {L"font"_k, v_font}, {L"color"_k, (V(v_liked > V(0)) ? v_ac : v_sc[L"fg"_k])}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.1)}))}, {L"track"_k, V(0.04)}})});
            }
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    }));
    (v_DEF.at(L"mediaControls"_k) = record({
        {L"name"_k, L"再生ボタン"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"shapes"_v},
        {L"draw"_k, formula([=](Arguments args337) mutable -> V {
            V v_env = args337[0];
            V v_bb0 = args337[1];
            V v_P = args337[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item338 = v_env;
            V v_sc = item338[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_R = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.04)), (V(28) * v_u), (V(52) * v_u)});
            V v_fs = (v_FS({v_env}) * V(0.9));
            V v_w = (v_R * V(6.4));
            V v_h = ((v_R * V(2.2)) + (v_fs * V(1.8)));
            V v_sp = v_bandSpot({v_env, v_bb, v_w, v_h, v_P, (V(34) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_ac = v_ACC({v_env});
            V v_cx = v_sp[L"cx"_k];
            V v_cy = (v_sp[L"y"_k] + (v_R * V(1.1)));
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.35))}), V(1.6)});
            V v_lw = maximum({V(1.2), (V(1.6) * v_u)});
            V v_tc = V(0.55);
            V v_m = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_tc) / V(0.22))})});
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R * v_e), V(nullptr), v_sc[L"fg"_k], v_lw, v_a, V(false)});
            if(V(v_env[L"lt"_k] > v_tc)){
                V v_q = root[L"clamp"_k]({((v_env[L"lt"_k] - v_tc) / V(0.45))});
                v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R * (V(1) + (V(0.5) * v_E[L"outCubic"_k]({v_q})))), V(nullptr), v_ac, ((V(2) * v_u) * (V(1) - v_q)), (v_a * (V(1) - v_q)), V(false)});
            }
            V v_s = ((v_R * V(0.42)) * v_e);
            V v_A0 = list({list({(-V(0.35)), (-V(0.5))}), list({V(0.075), (-V(0.25))}), list({V(0.075), V(0.25)}), list({(-V(0.35)), V(0.5)})});
            V v_B0 = list({list({V(0.075), (-V(0.25))}), list({V(0.5), V(0)}), list({V(0.5), V(0)}), list({V(0.075), V(0.25)})});
            V v_A1 = list({list({(-V(0.4)), (-V(0.5))}), list({(-V(0.12)), (-V(0.5))}), list({(-V(0.12)), V(0.5)}), list({(-V(0.4)), V(0.5)})});
            V v_B1 = list({list({V(0.12), (-V(0.5))}), list({V(0.4), (-V(0.5))}), list({V(0.4), V(0.5)}), list({V(0.12), V(0.5)})});
            V v_mix = formula([=](Arguments args339) mutable -> V {
                V v_P0 = args339[0];
                V v_P1 = args339[1];
                return v_P0.invoke(L"map"_k, {formula([&](Arguments args340) mutable -> V {
                    V v_p = args340[0];
                    V v_i = args340[1];
                    return list({((v_cx + ((root[L"lerp"_k]({v_p[V(0)], v_P1[v_i][V(0)], v_m}) * v_s) * V(2))) + (((V(1) - v_m) * v_s) * V(0.12))), (v_cy + ((root[L"lerp"_k]({v_p[V(1)], v_P1[v_i][V(1)], v_m}) * v_s) * V(2)))});
                })});
            });
            v_polys({v_env, list({v_mix({v_A0, v_A1}), v_mix({v_B0, v_B1})}), v_sc[L"fg"_k], v_a});
            V v_side = formula([=](Arguments args341) mutable -> V {
                V v_dir = args341[0];
                V v_k = args341[1];
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.1)) - (v_k * V(0.06))) / V(0.3))}), V(1.6)});
                if(V(v_q <= V(0))){
                    return V{};
                }
                V v_x = (v_cx + ((v_dir * v_R) * V(2.3)));
                V v_ss = ((v_R * V(0.36)) * v_q);
                v_polys({v_env, list({list({list({(v_x - ((v_dir * v_ss) * V(0.6))), (v_cy - v_ss)}), list({(v_x + ((v_dir * v_ss) * V(0.9))), v_cy}), list({(v_x - ((v_dir * v_ss) * V(0.6))), (v_cy + v_ss)})})}), v_sc[L"fg"_k], v_a});
                v_rects({v_env, list({list({((v_x + ((v_dir * v_ss) * V(0.9))) - (V(v_dir > V(0)) ? V(0) : (V(2.4) * v_u))), (v_cy - v_ss), (V(2.4) * v_u), (v_ss * V(2))})}), v_sc[L"fg"_k], v_a});
                return {};
            });
            v_side({(-V(1)), V(0)});
            v_side({V(1), V(1)});
            V v_tot = (([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"duration"_k] : t;})(v_env[L"plan"_k]) ? v_env[L"plan"_k][L"duration"_k] : V(200));
            V v_t = maximum({V(0), ([&](V t)->V{return bool(t) ? t : V(0);})(v_env[L"t"_k])});
            V v_mmss = formula([=](Arguments args342) mutable -> V {
                V v_x = args342[0];
                return (L""_v + string(V(std::floor(((v_x / V(60))).number()))) + L":"_v + string(v_pad2({(v_x % V(60))})));
            });
            v_label({v_env, (L""_v + string(v_mmss({v_t})) + L" / "_v + string(v_mmss({v_tot}))), v_cx, ((v_cy + (v_R * V(1.1))) + (v_fs * V(1.1))), record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.2)}))}, {L"track"_k, V(0.1)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"volumeBars"_k) = record({
        {L"name"_k, L"音量"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"waveform"_v},
        {L"draw"_k, formula([=](Arguments args343) mutable -> V {
            V v_env = args343[0];
            V v_bb0 = args343[1];
            V v_P = args343[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item344 = v_env;
            V v_sc = item344[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_S = root[L"clamp"_k]({(minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.042)), (V(28) * v_u), (V(52) * v_u)});
            V v_nB = V(8);
            V v_bwid = (v_S * V(0.3));
            V v_gap = (v_S * V(0.18));
            V v_fs = (v_FS({v_env}) * V(0.9));
            V v_w = ((v_S * V(1.9)) + (v_nB * (v_bwid + v_gap)));
            V v_h = ((v_S * V(1.8)) + (v_fs * V(1.6)));
            V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_P, (V(22) * v_u)});
            V v_a = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.35)));
            V v_ac = v_ACC({v_env});
            V v_x0 = v_sp[L"x"_k];
            V v_yb = (v_sp[L"y"_k] + (v_S * V(1.6)));
            V v_lw = maximum({V(1.2), (V(1.6) * v_u)});
            V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.3))}), V(1.6)});
            V v_cy = (v_yb - (v_S * V(0.55)));
            v_polys({v_env, list({list({list({v_x0, (v_cy - ((v_S * V(0.2)) * v_e))}), list({(v_x0 + (v_S * V(0.25))), (v_cy - ((v_S * V(0.2)) * v_e))}), list({(v_x0 + (v_S * V(0.6))), (v_cy - ((v_S * V(0.48)) * v_e))}), list({(v_x0 + (v_S * V(0.6))), (v_cy + ((v_S * V(0.48)) * v_e))}), list({(v_x0 + (v_S * V(0.25))), (v_cy + ((v_S * V(0.2)) * v_e))}), list({v_x0, (v_cy + ((v_S * V(0.2)) * v_e))})})}), v_sc[L"fg"_k], v_a});
            V v_en = (V((v_env[L"energy"_k]).present()) ? root[L"clamp"_k]({(v_env[L"energy"_k] * V(1.4))}) : (V(0.55) + (V(0.4) * root[L"noise1"_k]({(v_env[L"ltb"_k] * V(3)), v_P[L"seed"_k]}))));
            V v_lvl = round(((root[L"clamp"_k]({v_en}) * v_nB) * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.15)) / V(0.5))})})));
            v_arcs({v_env, list({list({(v_x0 + (v_S * V(0.62))), v_cy, (v_S * V(0.35)), ((-V(45)) * v_DEG), (V(45) * v_DEG)}), list({(v_x0 + (v_S * V(0.62))), v_cy, (v_S * V(0.62)), ((-V(45)) * v_DEG), (V(45) * v_DEG)})}).invoke(L"slice"_k, {V(0), (V(v_lvl > (v_nB / V(2))) ? V(2) : (V(v_lvl > V(0)) ? V(1) : V(0)))}), v_sc[L"fg"_k], v_lw, v_a, V(false), L"round"_v});
            V v_lit = list({});
            V v_hot = list({});
            V v_off = list({});
            for(V v_i = V(0); V(v_i < v_nB); (v_i++)){
                verifyBudget();
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.05)) - (v_i * V(0.03))) / V(0.25))}), V(1.6)});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_bh0 = ((v_S * (V(0.3) + ((V(1.3) * (v_i + V(1))) / v_nB))) * v_q);
                V v_x = ((v_x0 + (v_S * V(1.5))) + (v_i * (v_bwid + v_gap)));
                (V(v_i < v_lvl) ? (V(v_i == (v_lvl - V(1))) ? v_hot : v_lit) : v_off).invoke(L"push"_k, {list({v_x, (v_yb - v_bh0), v_bwid, v_bh0})});
            }
            v_rects({v_env, v_off, v_sc[L"sub"_k], (V(0.3) * v_a)});
            v_rects({v_env, v_lit, v_sc[L"fg"_k], (V(0.9) * v_a)});
            v_rects({v_env, v_hot, v_ac, v_a});
            v_label({v_env, (L"VOL "_v + string(v_pad2({v_lvl}))), v_x0, (v_yb + (v_fs * V(1))), record({{L"size"_k, v_fs}, {L"alpha"_k, (v_a * v_inE({v_env, V(0.3), V(0.2)}))}, {L"track"_k, V(0.16)}})});
            return {};
        })}
    }));
    (v_DEF.at(L"musicNotes"_k) = record({
        {L"name"_k, L"音符"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"sparks"_v},
        {L"draw"_k, formula([=](Arguments args345) mutable -> V {
            V v_env = args345[0];
            V v_bb0 = args345[1];
            V v_P = args345[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item346 = v_env;
            V v_W = item346[L"W"_k];
            V v_H = item346[L"H"_k];
            V v_sc = item346[L"sc"_k];
            V v_ctx = item346[L"ctx"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_N = minimum({V(10), (V(5) + ((v_P[L"n"_k] | V(0)) * V(2)))});
            V v_S = root[L"clamp"_k]({(minimum({v_W, v_H}) * V(0.036)), (V(24) * v_u), (V(44) * v_u)});
            V v_pad = ((V(26) * v_u) + (v_bh({v_bb}) * V(0.15)));
            V v_X0 = (v_bb[L"x0"_k] - v_pad);
            V v_X1 = (v_bb[L"x1"_k] + v_pad);
            V v_Y0 = (v_bb[L"y0"_k] - v_pad);
            V v_Y1 = (v_bb[L"y1"_k] + v_pad);
            V v_per = (V(2) * (((v_X1 - v_X0) + v_Y1) - v_Y0));
            V v_cols = list({v_sc[L"fg"_k], v_ACC({v_env}), v_ACC2({v_env})});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args347) mutable -> V {
                    V v_k = args347[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_T = (V(2.2) + (v_r({V(1)}) * V(1.2)));
                V v_t = (v_env[L"ltb"_k] - (v_r({V(2)}) * V(0.8)));
                if(V(v_t < V(0))){
                    continue;
                }
                V v_cyc = V(std::floor(((v_t / v_T)).number()));
                V v_tau = ((v_t - (v_cyc * v_T)) / v_T);
                V v_pt = (((v_i + root[L"r"_k]({v_P[L"seed"_k], v_i, v_cyc, V(3)})) / v_N) * v_per);
                V v_x;
                V v_y;
                if(V(v_pt < (v_X1 - v_X0))){
                    (v_x = (v_X0 + v_pt));
                    (v_y = v_Y0);
                }else{
                    if(V((v_pt -= (v_X1 - v_X0)) < (v_Y1 - v_Y0))){
                        (v_x = v_X1);
                        (v_y = (v_Y0 + v_pt));
                    }else{
                        if(V((v_pt -= (v_Y1 - v_Y0)) < (v_X1 - v_X0))){
                            (v_x = (v_X1 - v_pt));
                            (v_y = v_Y1);
                        }else{
                            (v_pt -= (v_X1 - v_X0));
                            (v_x = v_X0);
                            (v_y = (v_Y1 - v_pt));
                        }
                    }
                }
                V v_out = list({([&](V t)->V{return bool(t) ? t : V(1);})(sign((v_x - ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2))))), (-V(1))});
                (v_x += ((((v_out[V(0)] * v_tau) * V(40)) * v_u) + ((V(std::sin((((v_tau * v_TAU) + v_i)).number())) * V(12)) * v_u)));
                (v_y += (((-v_tau) * V(90)) * v_u));
                (v_x = root[L"clamp"_k]({v_x, v_S, (v_W - v_S)}));
                (v_y = root[L"clamp"_k]({v_y, (v_S * V(1.5)), (v_H - v_S)}));
                V v_al = ((v_clearOf({v_bb, v_x, v_y, (v_S * V(1.1)), (V(20) * v_u)}) * V(std::sin(((V(3.141592653589793) * v_tau)).number()))) * V(1.4));
                if(V(v_al <= V(0.02))){
                    continue;
                }
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_tau * V(5))}), V(1.8)});
                V v_s = ((v_S * (V(0.75) + (V(0.4) * root[L"r"_k]({v_P[L"seed"_k], v_i, v_cyc, V(4)})))) * v_q);
                V v_col = v_cols[(v_i % V(3))];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"rotate"_k, {(((V(std::sin((((v_tau * V(5)) + v_i)).number())) * V(14)) - V(6)) * v_DEG)});
                V v_type = ((v_i + root[L"h"_k]({v_P[L"seed"_k], v_cyc})) % V(3));
                V v_a = (v_o * minimum({V(1), v_al}));
                V v_lw = maximum({V(1.2), (v_s * V(0.07))});
                V v_head = formula([=](Arguments args348) mutable -> V {
                    V v_hx = args348[0];
                    return v_ellP({v_hx, V(0), (v_s * V(0.3)), (v_s * V(0.21)), ((-V(22)) * v_DEG), V(0), V(360), V(16)});
                });
                if(V(v_type == V(2))){
                    v_polys({v_env, list({v_head({((-v_s) * V(0.35))}), v_head({(v_s * V(0.45))})}), v_col, v_a});
                    v_segs({v_env, list({list({(((-v_s) * V(0.35)) + (v_s * V(0.26))), ((-v_s) * V(0.05)), (((-v_s) * V(0.35)) + (v_s * V(0.26))), ((-v_s) * V(1.05))}), list({((v_s * V(0.45)) + (v_s * V(0.26))), ((-v_s) * V(0.05)), ((v_s * V(0.45)) + (v_s * V(0.26))), ((-v_s) * V(1.15))})}), v_col, v_lw, v_a});
                    v_polys({v_env, list({list({list({(((-v_s) * V(0.09)) - (v_lw / V(2))), ((-v_s) * V(1.05))}), list({((v_s * V(0.71)) + (v_lw / V(2))), ((-v_s) * V(1.15))}), list({((v_s * V(0.71)) + (v_lw / V(2))), ((-v_s) * V(0.97))}), list({(((-v_s) * V(0.09)) - (v_lw / V(2))), ((-v_s) * V(0.87))})})}), v_col, v_a});
                }else{
                    v_polys({v_env, list({v_head({V(0)})}), v_col, v_a});
                    v_segs({v_env, list({list({(v_s * V(0.26)), ((-v_s) * V(0.05)), (v_s * V(0.26)), ((-v_s) * V(1.05))})}), v_col, v_lw, v_a});
                    if(V(v_type == V(0))){
                        v_stroke({v_env, v_bez({list({(v_s * V(0.26)), ((-v_s) * V(1.05))}), list({(v_s * V(0.3)), ((-v_s) * V(0.8))}), list({(v_s * V(0.72)), ((-v_s) * V(0.72))}), list({(v_s * V(0.55)), ((-v_s) * V(0.35))}), V(10)}), v_col, (v_lw * V(1.3)), v_a, V(false), record({{L"cap"_k, L"round"_v}})});
                    }
                }
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    }));
    V v_SETTLE = list({L"kamon"_v, L"hanabi"_v, L"chochin"_v, L"shimenawa"_v, L"sensu"_v, L"tsukiKumo"_v, L"namiGashira"_v, L"hexGrid"_v, L"spectrumRing"_v, L"dataColumns"_v, L"spinner"_v, L"headingTape"_v, L"atomOrbit"_v, L"circuit"_v, L"swatches"_v, L"registration"_v, L"staple"_v, L"paperClip"_v, L"vines"_v, L"cloudPuffs"_v, L"moonPhases"_v, L"zigzagRibbon"_v, L"polkaPatch"_v, L"stripeCircle"_v, L"halfCircles"_v, L"loopArrows"_v, L"starburst"_v, L"tally"_v, L"progressBar"_v, L"toggleSwitch"_v, L"notifBell"_v, L"likeCounter"_v, L"mediaControls"_v, L"volumeBars"_v, L"musicNotes"_v, L"glyphLock"_v, L"sonarArcs"_v, L"memphis"_v, L"windowChrome"_v});
    V sourceentry349 = v_SETTLE;
    for(V entry349 : sourceentry349.each()){
        verifyBudget();
        V v_k = entry349;
        if(v_DEF[v_k]){
            (v_DEF[v_k].at(L"draw"_k) = v_withSettle({v_DEF[v_k][L"draw"_k]}));
        }
    }
    V sourceentry350 = keys(v_DEF);
    for(V entry350 : sourceentry350.each()){
        verifyBudget();
        V v_k = entry350;
        root[L"register"_k]({L"decor"_v, v_k, v_DEF[v_k], v_PK});
    }
}
}
