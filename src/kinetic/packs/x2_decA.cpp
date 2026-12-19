// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_decA
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_decA(V root){
    V v_getBB=deferred();
    V v_frame=deferred();
    V v_axes=deferred();
    V v_sideBand=deferred();
    V v_spot=deferred();
    V v_stroke=deferred();
    V v_segs=deferred();
    V v_fillPoly=deferred();
    V v_dot=deferred();
    V v_ring=deferred();
    V v_label=deferred();
    V v_mk=deferred();
    V v_at=deferred();
    V v_span=deferred();
    V v_rrectPts=deferred();
    V v_D=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2decA"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_cl = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_U = formula([=](Arguments args1) mutable -> V {
        V v_env = args1[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) / V(1080));
    });
    V v_MG = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.05));
    });
    V v_monoF = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_serifF = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return ([&](V t)->V{return bool(t) ? t : L"mincho"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"serif"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"serif"_k]));
    });
    V v_vis = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        V v_c = args5[1];
        return (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_env[L"sc"_k][L"bg"_k]}) >= V(1.6)) : t;})(v_c) ? v_c : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_ACC = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        return v_vis({v_env, v_env[L"sc"_k][L"accent"_k]});
    });
    V v_COL = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        V v_p = args7[1];
        return (v_p[L"accent"_k] ? v_ACC({v_env}) : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_ein = formula([=](Arguments args8) mutable -> V {
        V v_t = args8[0];
        V v_d = fallback(args8[1], V(0.4));
        V v_delay = fallback(args8[2], V(0));
        V v_ease = fallback(args8[3], v_E[L"outExpo"_k]);
        return v_ease({v_cl({((v_t - v_delay) / v_d)})});
    });
    V v_mod = formula([=](Arguments args9) mutable -> V {
        V v_a = args9[0];
        V v_n = args9[1];
        return (((v_a % v_n) + v_n) % v_n);
    });
    V v_bw = formula([=](Arguments args10) mutable -> V {
        V v_bb = args10[0];
        return (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
    });
    V v_bh = formula([=](Arguments args11) mutable -> V {
        V v_bb = args11[0];
        return (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
    });
    V v_hit = formula([=](Arguments args12) mutable -> V {
        V v_x0 = args12[0];
        V v_y0 = args12[1];
        V v_x1 = args12[2];
        V v_y1 = args12[3];
        V v_bb = args12[4];
        V v_pad = fallback(args12[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    V v_BBC = cache();
    bindFormula(v_getBB, [=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        V v_bb = args13[1];
        if(([&](V t)->V{return bool(t) ? v_BBC.invoke(L"has"_k, {v_env[L"cut"_k]}) : t;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k] : t;})(V(v_env[L"pOut"_k] > V(0))))){
            return v_BBC.invoke(L"get"_k, {v_env[L"cut"_k]});
        }
        if(([&](V t)->V{return bool(t) ? V(v_bb[L"y1"_k] > v_bb[L"y0"_k]) : t;})(([&](V t)->V{return bool(t) ? V(v_bb[L"x1"_k] > v_bb[L"x0"_k]) : t;})(([&](V t)->V{return bool(t) ? V(std::isfinite(((((v_bb[L"x0"_k] + v_bb[L"x1"_k]) + v_bb[L"y0"_k]) + v_bb[L"y1"_k])).number())) : t;})(v_bb)))){
            V v_b = record({{L"x0"_k, maximum({v_bb[L"x0"_k], V(0)})}, {L"x1"_k, minimum({v_bb[L"x1"_k], v_env[L"W"_k]})}, {L"y0"_k, maximum({v_bb[L"y0"_k], V(0)})}, {L"y1"_k, minimum({v_bb[L"y1"_k], v_env[L"H"_k]})}});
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
        if(v_c){
            return v_c;
        }
        V v_d = root[L"centerBB"_k]({v_env, V(nullptr)});
        return record({{L"x0"_k, v_d[L"x0"_k]}, {L"x1"_k, v_d[L"x1"_k]}, {L"y0"_k, v_d[L"y0"_k]}, {L"y1"_k, v_d[L"y1"_k]}});
    });
    bindFormula(v_frame, [=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        V v_bb = args14[1];
        V v_pad = args14[2];
        V v_m = (v_MG({v_env}) * V(0.35));
        V v_x0 = maximum({v_m, (v_bb[L"x0"_k] - v_pad)});
        V v_y0 = maximum({v_m, (v_bb[L"y0"_k] - v_pad)});
        V v_x1 = minimum({(v_env[L"W"_k] - v_m), (v_bb[L"x1"_k] + v_pad)});
        V v_y1 = minimum({(v_env[L"H"_k] - v_m), (v_bb[L"y1"_k] + v_pad)});
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"w"_k, (v_x1 - v_x0)}, {L"h"_k, (v_y1 - v_y0)}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}});
    });
    V v_PAD = formula([=](Arguments args15) mutable -> V {
        V v_bb = args15[0];
        V v_u = args15[1];
        V v_k = fallback(args15[2], V(1));
        return (((V(24) * v_u) + (minimum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.14))) * v_k);
    });
    bindFormula(v_axes, [=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_bb = args16[1];
        V v_forceH = args16[2];
        V v_vert = ([&](V t)->V{return bool(t) ? V(v_bh({v_bb}) > (v_bw({v_bb}) * V(1.25))) : t;})(V(!v_forceH));
        return (v_vert ? record({
            {L"vert"_k, v_vert},
            {L"L0"_k, v_bb[L"y0"_k]},
            {L"L1"_k, v_bb[L"y1"_k]},
            {L"C0"_k, v_bb[L"x0"_k]},
            {L"C1"_k, v_bb[L"x1"_k]},
            {L"AM"_k, v_env[L"H"_k]},
            {L"CM"_k, v_env[L"W"_k]},
            {L"M"_k, formula([=](Arguments args17) mutable -> V {
                V v_a = args17[0];
                V v_c = args17[1];
                return list({v_c, v_a});
            })}
        }) : record({
            {L"vert"_k, v_vert},
            {L"L0"_k, v_bb[L"x0"_k]},
            {L"L1"_k, v_bb[L"x1"_k]},
            {L"C0"_k, v_bb[L"y0"_k]},
            {L"C1"_k, v_bb[L"y1"_k]},
            {L"AM"_k, v_env[L"W"_k]},
            {L"CM"_k, v_env[L"H"_k]},
            {L"M"_k, formula([=](Arguments args18) mutable -> V {
                V v_a = args18[0];
                V v_c = args18[1];
                return list({v_a, v_c});
            })}
        }));
    });
    bindFormula(v_sideBand, [=](Arguments args19) mutable -> V {
        V v_env = args19[0];
        V v_ax = args19[1];
        V v_h = args19[2];
        V v_plus = args19[3];
        V v_gap = args19[4];
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_rp = ((v_ax[L"CM"_k] - v_m) - (v_ax[L"C1"_k] + v_gap));
        V v_rm = ((v_ax[L"C0"_k] - v_gap) - v_m);
        V v_s = (v_plus ? V(1) : (-V(1)));
        if(V((V(v_s > V(0)) ? v_rp : v_rm) < v_h)){
            if(V((V(v_s > V(0)) ? v_rm : v_rp) >= v_h)){
                (v_s = (-v_s));
            }else{
                (v_s = (V(v_rp >= v_rm) ? V(1) : (-V(1))));
            }
        }
        V v_room = maximum({(V(v_s > V(0)) ? v_rp : v_rm), V(4)});
        V v_hh = minimum({v_h, v_room});
        V v_edge = (V(v_s > V(0)) ? (v_ax[L"C1"_k] + v_gap) : (v_ax[L"C0"_k] - v_gap));
        return record({{L"s"_k, v_s}, {L"room"_k, v_room}, {L"edge"_k, v_edge}, {L"c"_k, (v_edge + ((v_s * v_hh) / V(2)))}, {L"h"_k, v_hh}});
    });
    bindFormula(v_spot, [=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        V v_bb = args20[1];
        V v_w = args20[2];
        V v_h = args20[3];
        V v_p = args20[4];
        V v_gap = args20[5];
        V item21 = v_env;
        V v_W = item21[L"W"_k];
        V v_H = item21[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.7));
        V v_sx = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_sy = (v_p[L"low"_k] ? V(1) : (-V(1)));
        V v_ord = list({list({v_sx, v_sy}), list({(-v_sx), v_sy}), list({v_sx, (-v_sy)}), list({(-v_sx), (-v_sy)})});
        V v_near = list({});
        V v_cor = list({});
        V sourceentry22 = v_ord;
        for(V entry22 : sourceentry22.each()){
            verifyBudget();
            V item23 = entry22;
            V v_a = item23[0u];
            V v_b = item23[1u];
            v_near.invoke(L"push"_k, {list({(V(v_a > V(0)) ? (v_bb[L"x1"_k] + v_gap) : ((v_bb[L"x0"_k] - v_gap) - v_w)), (((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2)) - (v_h / V(2)))})});
            v_near.invoke(L"push"_k, {list({(V(v_a > V(0)) ? (v_bb[L"x1"_k] - v_w) : v_bb[L"x0"_k]), (V(v_b > V(0)) ? (v_bb[L"y1"_k] + v_gap) : ((v_bb[L"y0"_k] - v_gap) - v_h))})});
            v_cor.invoke(L"push"_k, {list({(V(v_a > V(0)) ? ((v_W - v_m) - v_w) : v_m), (V(v_b > V(0)) ? ((v_H - v_m) - v_h) : v_m)})});
        }
        V v_all = (v_p[L"corner"_k] ? v_cor.invoke(L"concat"_k, {v_near}) : v_near.invoke(L"concat"_k, {v_cor}));
        V sourceentry24 = v_all;
        for(V entry24 : sourceentry24.each()){
            verifyBudget();
            V item25 = entry24;
            V v_x = item25[0u];
            V v_y = item25[1u];
            if(([&](V t)->V{return bool(t) ? t : V((v_y + v_h) > ((v_H - v_m) + V(1)));})(([&](V t)->V{return bool(t) ? t : V((v_x + v_w) > ((v_W - v_m) + V(1)));})(([&](V t)->V{return bool(t) ? t : V(v_y < (v_m - V(1)));})(V(v_x < (v_m - V(1))))))){
                continue;
            }
            if(V(!v_hit({v_x, v_y, (v_x + v_w), (v_y + v_h), v_bb, (v_gap * V(0.4))}))){
                return record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"ok"_k, V(true)}});
            }
        }
        return record({{L"x"_k, v_cl({v_cor[V(0)][V(0)], V(0), maximum({V(0), (v_W - v_w)})})}, {L"y"_k, v_cl({v_cor[V(0)][V(1)], V(0), maximum({V(0), (v_H - v_h)})})}, {L"ok"_k, V(false)}});
    });
    bindFormula(v_stroke, [=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        V v_pts = args26[1];
        V v_c = args26[2];
        V v_lw = args26[3];
        V v_a = fallback(args26[4], V(1));
        V v_o = args26[5];
        if(([&](V t)->V{return bool(t) ? t : V(!V(v_lw > V(0)));})(([&](V t)->V{return bool(t) ? t : V(v_pts[L"length"_k] < V(2));})(([&](V t)->V{return bool(t) ? t : V(!v_pts);})(V(v_a <= V(0.003)))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        (v_ctx.at(L"lineCap"_k) = ([&](V t)->V{return bool(t) ? t : L"round"_v;})(([&](V t)->V{return bool(t) ? v_o[L"cap"_k] : t;})(v_o)));
        (v_ctx.at(L"lineJoin"_k) = ([&](V t)->V{return bool(t) ? t : L"round"_v;})(([&](V t)->V{return bool(t) ? v_o[L"join"_k] : t;})(v_o)));
        if(([&](V t)->V{return bool(t) ? v_o[L"dash"_k] : t;})(v_o)){
            v_ctx.invoke(L"setLineDash"_k, {v_o[L"dash"_k]});
            (v_ctx.at(L"lineDashOffset"_k) = ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"off"_k]));
        }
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
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_segs, [=](Arguments args27) mutable -> V {
        V v_env = args27[0];
        V v_list = args27[1];
        V v_c = args27[2];
        V v_lw = args27[3];
        V v_a = fallback(args27[4], V(1));
        V v_cap = args27[5];
        if(([&](V t)->V{return bool(t) ? t : V(!V(v_lw > V(0)));})(([&](V t)->V{return bool(t) ? t : V(!v_list[L"length"_k]);})(V(v_a <= V(0.003))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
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
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_fillPoly, [=](Arguments args29) mutable -> V {
        V v_env = args29[0];
        V v_pts = args29[1];
        V v_c = args29[2];
        V v_a = fallback(args29[3], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_pts[L"length"_k] < V(3));})(V(v_a <= V(0.003)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_c);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
        for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            v_ctx.invoke(L"lineTo"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)]});
        }
        v_ctx.invoke(L"closePath"_k);
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_dot, [=](Arguments args30) mutable -> V {
        V v_env = args30[0];
        V v_x = args30[1];
        V v_y = args30[2];
        V v_r = args30[3];
        V v_c = args30[4];
        V v_a = fallback(args30[5], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_r <= V(0.05));})(V(v_a <= V(0.003)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_c);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_ring, [=](Arguments args31) mutable -> V {
        V v_env = args31[0];
        V v_x = args31[1];
        V v_y = args31[2];
        V v_r = args31[3];
        V v_c = args31[4];
        V v_lw = args31[5];
        V v_a = fallback(args31[6], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_r <= V(0.05));})(V(v_a <= V(0.003)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
        v_ctx.invoke(L"stroke"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_label, [=](Arguments args32) mutable -> V {
        V v_env = args32[0];
        V v_text = args32[1];
        V v_x = args32[2];
        V v_y = args32[3];
        V v_o = args32[4];
        (v_o = ([&](V t)->V{return bool(t) ? t : record();})(v_o));
        if(V((V(!(v_o[L"alpha"_k]).present()) ? V(1) : v_o[L"alpha"_k]) <= V(0.003))){
            return V{};
        }
        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_o[L"font"_k])}, {L"size"_k, ([&](V t)->V{return bool(t) ? t : maximum({V(11), (V(15) * v_U({v_env}))});})(v_o[L"size"_k])}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"center"_v;})(v_o[L"align"_k])}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"track"_k, (V(!(v_o[L"track"_k]).present()) ? V(0.06) : v_o[L"track"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"fg"_k];})(v_o[L"color"_k])}, {L"alpha"_k, (V(!(v_o[L"alpha"_k]).present()) ? V(1) : v_o[L"alpha"_k])}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}})});
        return {};
    });
    bindFormula(v_mk, [=](Arguments args33) mutable -> V {
        V v_pts = args33[0];
        V v_closed = args33[1];
        V v_q = (v_closed ? v_pts.invoke(L"concat"_k, {list({v_pts[V(0)]})}) : v_pts);
        V v_cum = list({V(0)});
        for(V v_i = V(1); V(v_i < v_q[L"length"_k]); (v_i++)){
            verifyBudget();
            v_cum.invoke(L"push"_k, {(v_cum[(v_i - V(1))] + V(std::hypot(((v_q[v_i][V(0)] - v_q[(v_i - V(1))][V(0)])).number(), ((v_q[v_i][V(1)] - v_q[(v_i - V(1))][V(1)])).number())))});
        }
        return record({{L"pts"_k, v_q}, {L"cum"_k, v_cum}, {L"L"_k, ([&](V t)->V{return bool(t) ? t : V(0.000001);})(v_cum[(v_cum[L"length"_k] - V(1))])}});
    });
    bindFormula(v_at, [=](Arguments args34) mutable -> V {
        V v_pa = args34[0];
        V v_s = args34[1];
        V item35 = v_pa;
        V v_pts = item35[L"pts"_k];
        V v_cum = item35[L"cum"_k];
        (v_s = v_cl({v_s, V(0), v_pa[L"L"_k]}));
        V v_i = V(1);
        while(([&](V t)->V{return bool(t) ? V(v_cum[v_i] < v_s) : t;})(V(v_i < (v_cum[L"length"_k] - V(1))))){
            verifyBudget();
            (v_i++);
        }
        V v_d = ([&](V t)->V{return bool(t) ? t : V(0.000001);})((v_cum[v_i] - v_cum[(v_i - V(1))]));
        V v_k = ((v_s - v_cum[(v_i - V(1))]) / v_d);
        return list({v_lerp({v_pts[(v_i - V(1))][V(0)], v_pts[v_i][V(0)], v_k}), v_lerp({v_pts[(v_i - V(1))][V(1)], v_pts[v_i][V(1)], v_k}), V(std::atan2(((v_pts[v_i][V(1)] - v_pts[(v_i - V(1))][V(1)])).number(), ((v_pts[v_i][V(0)] - v_pts[(v_i - V(1))][V(0)])).number()))});
    });
    bindFormula(v_span, [=](Arguments args36) mutable -> V {
        V v_pa = args36[0];
        V v_s0 = args36[1];
        V v_s1 = args36[2];
        V v_wrap = args36[3];
        V v_out = list({});
        if(V(!V(v_s1 > v_s0))){
            return v_out;
        }
        V item37 = v_pa;
        V v_pts = item37[L"pts"_k];
        V v_cum = item37[L"cum"_k];
        V v_L = item37[L"L"_k];
        if(V(!v_wrap)){
            (v_s0 = maximum({V(0), v_s0}));
            (v_s1 = minimum({v_L, v_s1}));
            if(V(!V(v_s1 > v_s0))){
                return v_out;
            }
            v_out.invoke(L"push"_k, {v_at({v_pa, v_s0})});
            for(V v_i = V(0); V(v_i < v_pts[L"length"_k]); (v_i++)){
                verifyBudget();
                if(([&](V t)->V{return bool(t) ? V(v_cum[v_i] < v_s1) : t;})(V(v_cum[v_i] > v_s0))){
                    v_out.invoke(L"push"_k, {v_pts[v_i]});
                }
            }
            v_out.invoke(L"push"_k, {v_at({v_pa, v_s1})});
            return v_out;
        }
        if(V((v_s1 - v_s0) >= v_L)){
            return v_pts;
        }
        v_out.invoke(L"push"_k, {v_at({v_pa, v_mod({v_s0, v_L})})});
        for(V v_k = (V(std::floor(((v_s0 / v_L)).number())) * v_L), v_g = V(0); ([&](V t)->V{return bool(t) ? V(v_g < V(4)) : t;})(V(v_k < v_s1)); ((v_k += v_L), (v_g++))){
            verifyBudget();
            for(V v_i = V(0); V(v_i < (v_pts[L"length"_k] - V(1))); (v_i++)){
                verifyBudget();
                V v_v = (v_cum[v_i] + v_k);
                if(([&](V t)->V{return bool(t) ? V(v_v < v_s1) : t;})(V(v_v > v_s0))){
                    v_out.invoke(L"push"_k, {v_pts[v_i]});
                }
            }
        }
        v_out.invoke(L"push"_k, {v_at({v_pa, ([&](V t)->V{return bool(t) ? t : (V(v_s1 > V(0)) ? v_L : V(0));})(v_mod({v_s1, v_L}))})});
        return v_out;
    });
    bindFormula(v_rrectPts, [=](Arguments args38) mutable -> V {
        V v_x0 = args38[0];
        V v_y0 = args38[1];
        V v_x1 = args38[2];
        V v_y1 = args38[3];
        V v_r = args38[4];
        V v_n = fallback(args38[5], V(8));
        (v_r = maximum({V(0), minimum({v_r, ((v_x1 - v_x0) / V(2)), ((v_y1 - v_y0) / V(2))})}));
        if(V(v_r < V(0.6))){
            return list({list({v_x0, v_y0}), list({v_x1, v_y0}), list({v_x1, v_y1}), list({v_x0, v_y1})});
        }
        V v_out = list({});
        V v_cs = list({list({(v_x0 + v_r), (v_y0 + v_r), V(180)}), list({(v_x1 - v_r), (v_y0 + v_r), V(270)}), list({(v_x1 - v_r), (v_y1 - v_r), V(0)}), list({(v_x0 + v_r), (v_y1 - v_r), V(90)})});
        V sourceentry39 = v_cs;
        for(V entry39 : sourceentry39.each()){
            verifyBudget();
            V item40 = entry39;
            V v_cx = item40[0u];
            V v_cy = item40[1u];
            V v_a0 = item40[2u];
            for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                V v_a = ((v_a0 + ((V(90) * v_i) / v_n)) * v_DEG);
                v_out.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))})});
            }
        }
        return v_out;
    });
    V v_arcPts = formula([=](Arguments args41) mutable -> V {
        V v_cx = args41[0];
        V v_cy = args41[1];
        V v_r = args41[2];
        V v_a0 = args41[3];
        V v_a1 = args41[4];
        V v_n = fallback(args41[5], V(24));
        V v_out = list({});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_a = v_lerp({v_a0, v_a1, (v_i / v_n)});
            v_out.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))})});
        }
        return v_out;
    });
    V v_quad = formula([=](Arguments args42) mutable -> V {
        V v_a = args42[0];
        V v_b = args42[1];
        V v_c = args42[2];
        V v_n = fallback(args42[3], V(10));
        V v_out = list({});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_t = (v_i / v_n);
            V v_k = (V(1) - v_t);
            v_out.invoke(L"push"_k, {list({((((v_k * v_k) * v_a[V(0)]) + (((V(2) * v_k) * v_t) * v_b[V(0)])) + ((v_t * v_t) * v_c[V(0)])), ((((v_k * v_k) * v_a[V(1)]) + (((V(2) * v_k) * v_t) * v_b[V(1)])) + ((v_t * v_t) * v_c[V(1)]))})});
        }
        return v_out;
    });
    bindFormula(v_D, [=](Arguments args43) mutable -> V {
        V v_key = args43[0];
        V v_name = args43[1];
        V v_en = args43[2];
        V v_tags = args43[3];
        V v_w = args43[4];
        V v_ae = args43[5];
        V v_fn = args43[6];
        root[L"register"_k]({L"decor"_v, v_key, record({
            {L"name"_k, v_name},
            {L"en"_k, v_en},
            {L"tags"_k, v_tags},
            {L"w"_k, v_w},
            {L"ae"_k, v_ae},
            {L"layer"_k, L"front"_v},
            {L"draw"_k, formula([=](Arguments args44) mutable -> V {
                V v_env = args44[0];
                V v_bb0 = args44[1];
                V v_p = args44[2];
                if(V(v_env[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_s = v_cl({(([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"inDur"_k] : t;})(v_env[L"cut"_k])) * V(0.6)), V(0), V(0.35)});
                V v_t = (v_env[L"lt"_k] - v_s);
                if(V(!V(v_t > V(0)))){
                    return V{};
                }
                V v_o = (V(1) - v_E[L"inCubic"_k]({([&](V t)->V{return bool(t) ? t : V(0);})(v_env[L"pOut"_k])}));
                if(V(v_o <= V(0.003))){
                    return V{};
                }
                V v_q = assign({record({{L"n"_k, V(1)}, {L"v"_k, V(0)}, {L"r"_k, V(0.5)}, {L"seed"_k, V(1)}}), v_p});
                (v_q.at(L"n"_k) = v_cl({(v_q[L"n"_k] | V(0)), V(1), V(3)}));
                (v_q.at(L"v"_k) = (v_q[L"v"_k] | V(0)));
                v_fn({v_env, v_getBB({v_env, v_bb0}), v_q, v_t, v_o, v_U({v_env})});
                return {};
            })}
        }), v_P});
        return {};
    });
    v_D({L"xlGapFrame"_v, L"途切れ枠"_v, L"Gapped Frame"_v, list({L"graphic"_v, L"editorial"_v, L"calm"_v}), V(1.3), L"brackets"_v, formula([=](Arguments args45) mutable -> V {
        V v_env = args45[0];
        V v_bb = args45[1];
        V v_p = args45[2];
        V v_t = args45[3];
        V v_o = args45[4];
        V v_u = args45[5];
        V v_f = v_frame({v_env, v_bb, v_PAD({v_bb, v_u, V(1.15)})});
        V v_c = v_COL({v_env, v_p});
        V v_pts = list({list({v_f[L"x0"_k], v_f[L"y0"_k]}), list({v_f[L"x1"_k], v_f[L"y0"_k]}), list({v_f[L"x1"_k], v_f[L"y1"_k]}), list({v_f[L"x0"_k], v_f[L"y1"_k]})});
        (v_pts = v_pts.invoke(L"slice"_k, {(v_p[L"v"_k] % V(4))}).invoke(L"concat"_k, {v_pts.invoke(L"slice"_k, {V(0), (v_p[L"v"_k] % V(4))})}));
        if(V(!v_p[L"right"_k])){
            (v_pts = list({v_pts[V(0)]}).invoke(L"concat"_k, {v_pts.invoke(L"slice"_k, {V(1)}).invoke(L"reverse"_k)}));
        }
        V v_pa = v_mk({v_pts, V(true)});
        V v_k = (v_p[L"n"_k] + V(1));
        V v_e = v_ein({v_t, V(0.55), V(0), v_E[L"inOutCubic"_k]});
        V v_cell = (v_pa[L"L"_k] / v_k);
        V v_gap = v_lerp({v_cell, v_cl({(v_pa[L"L"_k] * V(0.045)), (V(18) * v_u), (V(64) * v_u)}), v_o});
        V v_mv = (((v_env[L"ltb"_k] * V(26)) * v_u) * (V(0.5) + v_env[L"fx"_k][L"motion"_k]));
        v_stroke({v_env, (V(v_e >= V(1)) ? v_pa[L"pts"_k] : v_span({v_pa, V(0), (v_pa[L"L"_k] * v_e)})), v_c, (V(3) * v_u), minimum({V(1), (v_o * V(1.6))}), record({{L"dash"_k, list({maximum({V(0.01), (v_cell - v_gap)}), v_gap})}, {L"off"_k, (-v_mv)}, {L"cap"_k, L"butt"_v}, {L"join"_k, L"miter"_v}})});
        if(v_p[L"big"_k]){
            V v_d = (V(9) * v_u);
            V v_pb = v_mk({v_pts.invoke(L"map"_k, {formula([&](Arguments args46) mutable -> V {
                V v_q = args46[0];
                return list({(v_q[V(0)] + (V(v_q[V(0)] < v_f[L"cx"_k]) ? (-v_d) : v_d)), (v_q[V(1)] + (V(v_q[V(1)] < v_f[L"cy"_k]) ? (-v_d) : v_d))});
            })}), V(true)});
            V v_e2 = v_ein({v_t, V(0.55), V(0.15), v_E[L"inOutCubic"_k]});
            v_stroke({v_env, (V(v_e2 >= V(1)) ? v_pb[L"pts"_k] : v_span({v_pb, V(0), (v_pb[L"L"_k] * v_e2)})), v_env[L"sc"_k][L"sub"_k], (V(1.1) * v_u), (V(0.7) * v_o), record({{L"dash"_k, list({maximum({V(0.01), ((v_pb[L"L"_k] / v_k) - v_gap)}), v_gap})}, {L"off"_k, (v_mv + ((v_pb[L"L"_k] / v_k) / V(2)))}, {L"cap"_k, L"butt"_v}, {L"join"_k, L"miter"_v}})});
        }
        return {};
    })});
    v_D({L"xlHopCorners"_v, L"巡る角"_v, L"Hopping Corners"_v, list({L"graphic"_v, L"pop"_v, L"glitch"_v}), V(1), L"brackets"_v, formula([=](Arguments args47) mutable -> V {
        V v_env = args47[0];
        V v_bb = args47[1];
        V v_p = args47[2];
        V v_t = args47[3];
        V v_o = args47[4];
        V v_u = args47[5];
        V v_f = v_frame({v_env, v_bb, v_PAD({v_bb, v_u})});
        V v_c = v_COL({v_env, v_p});
        V v_pa = v_mk({list({list({v_f[L"x0"_k], v_f[L"y0"_k]}), list({v_f[L"x1"_k], v_f[L"y0"_k]}), list({v_f[L"x1"_k], v_f[L"y1"_k]}), list({v_f[L"x0"_k], v_f[L"y1"_k]})}), V(true)});
        V v_S = v_pa[L"cum"_k];
        V v_T = V(0.85);
        V v_k = V(std::floor(((v_t / v_T)).number()));
        V v_fr = (v_E[L"inOutCubic"_k]({v_cl({((v_t - (v_k * v_T)) / V(0.4))})}) * (V(v_env[L"fx"_k][L"motion"_k] > V(0.05)) ? V(1) : V(0)));
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_arm = (((((minimum({v_f[L"w"_k], v_f[L"h"_k]}) * V(0.2)) + (V(10) * v_u)) * v_ein({v_t, V(0.35)})) * (V(1) + (V(0.7) * V(std::sin(((V(3.141592653589793) * v_fr)).number()))))) * v_o);
        for(V v_j = V(0); V(v_j < (V(v_p[L"n"_k] >= V(2)) ? V(2) : V(1))); (v_j++)){
            verifyBudget();
            V v_a = v_mod({((((V(v_env[L"fx"_k][L"motion"_k] > V(0.05)) ? v_k : V(0)) * v_dir) + (v_j * V(2))) + v_p[L"v"_k]), V(4)});
            V v_sA = v_S[v_a];
            V v_len = (V(v_dir > V(0)) ? (v_S[(v_a + V(1))] - v_S[v_a]) : (v_S[(v_mod({(v_a - V(1)), V(4)}) + V(1))] - v_S[v_mod({(v_a - V(1)), V(4)})]));
            V v_s = (v_sA + ((v_dir * v_len) * v_fr));
            v_stroke({v_env, v_span({v_pa, (v_s - v_arm), (v_s + v_arm), V(true)}), v_c, (V(3.6) * v_u), V(1), record({{L"cap"_k, L"butt"_v}, {L"join"_k, L"miter"_v}})});
        }
        for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
            verifyBudget();
            v_dot({v_env, v_pa[L"pts"_k][v_i][V(0)], v_pa[L"pts"_k][v_i][V(1)], (V(2.4) * v_u), v_env[L"sc"_k][L"sub"_k], ((V(0.7) * v_o) * v_ein({v_t, V(0.3), (v_i * V(0.05))}))});
        }
        return {};
    })});
    v_D({L"xlSketchBox"_v, L"下描き枠"_v, L"Sketch Box"_v, list({L"pop"_v, L"emotional"_v, L"editorial"_v}), V(1), L"brackets"_v, formula([=](Arguments args48) mutable -> V {
        V v_env = args48[0];
        V v_bb = args48[1];
        V v_p = args48[2];
        V v_t = args48[3];
        V v_o = args48[4];
        V v_u = args48[5];
        V v_f = v_frame({v_env, v_bb, v_PAD({v_bb, v_u, V(1.1)})});
        V v_c = v_COL({v_env, v_p});
        V v_boil = V(std::floor(((v_t * V(4))).number()));
        V v_sd = v_p[L"seed"_k];
        V v_ed = list({list({v_f[L"x0"_k], v_f[L"y0"_k], v_f[L"x1"_k], v_f[L"y0"_k]}), list({v_f[L"x1"_k], v_f[L"y0"_k], v_f[L"x1"_k], v_f[L"y1"_k]}), list({v_f[L"x1"_k], v_f[L"y1"_k], v_f[L"x0"_k], v_f[L"y1"_k]}), list({v_f[L"x0"_k], v_f[L"y1"_k], v_f[L"x0"_k], v_f[L"y0"_k]})});
        for(V v_ps = V(0); V(v_ps < V(2)); (v_ps++)){
            verifyBudget();
            for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                verifyBudget();
                V v_e = v_ein({v_t, V(0.24), ((v_k * V(0.12)) + (v_ps * V(0.5))), v_E[L"inOutCubic"_k]});
                if(V(v_e <= V(0))){
                    continue;
                }
                V item49 = v_ed[v_k];
                V v_ax = item49[0u];
                V v_ay = item49[1u];
                V v_bx = item49[2u];
                V v_by = item49[3u];
                V v_L = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot(((v_bx - v_ax)).number(), ((v_by - v_ay)).number())));
                V v_dx = ((v_bx - v_ax) / v_L);
                V v_dy = ((v_by - v_ay) / v_L);
                V v_nx = (-v_dy);
                V v_ny = v_dx;
                V v_o0 = ((V(6) + (V(14) * root[L"r"_k]({v_sd, v_k, v_ps, V(1)}))) * v_u);
                V v_o1 = ((V(6) + (V(14) * root[L"r"_k]({v_sd, v_k, v_ps, V(2)}))) * v_u);
                V v_pts = list({});
                for(V v_i = V(0); V(v_i <= V(6)); (v_i++)){
                    verifyBudget();
                    V v_s = (v_i / V(6));
                    V v_a = ((-v_o0) + (((v_L + v_o0) + v_o1) * v_s));
                    V v_j = (((((root[L"rs"_k]({v_sd, v_k, v_ps, v_i, V(3)}) * V(2.6)) + ((root[L"rs"_k]({v_sd, v_k, v_ps, v_i, v_boil, V(4)}) * V(1.1)) * v_env[L"fx"_k][L"motion"_k])) + ((v_ps ? V(3) : (-V(1))) * V(std::sin(((v_s * V(3.141592653589793))).number())))) + ((root[L"rs"_k]({v_sd, v_k, v_ps, V(5)}) * V(4)) * (v_s - V(0.5)))) * v_u);
                    v_pts.invoke(L"push"_k, {list({((v_ax + (v_dx * v_a)) + (v_nx * v_j)), ((v_ay + (v_dy * v_a)) + (v_ny * v_j))})});
                }
                V v_pa = v_mk({v_pts});
                v_stroke({v_env, v_span({v_pa, (v_pa[L"L"_k] * (V(1) - v_o)), (v_pa[L"L"_k] * v_e)}), v_c, ((v_ps ? V(1.8) : V(2.8)) * v_u), ((v_ps ? V(0.6) : V(0.95)) * minimum({V(1), (v_o * V(2))}))});
            }
        }
        return {};
    })});
    v_D({L"xlDashTrack"_v, L"破線トラック"_v, L"Dashed Track"_v, list({L"pop"_v, L"graphic"_v}), V(0.9), L"dots"_v, formula([=](Arguments args50) mutable -> V {
        V v_env = args50[0];
        V v_bb = args50[1];
        V v_p = args50[2];
        V v_t = args50[3];
        V v_o = args50[4];
        V v_u = args50[5];
        V v_f = v_frame({v_env, v_bb, v_PAD({v_bb, v_u, V(1.7)})});
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_pa = v_mk({v_rrectPts({v_f[L"x0"_k], v_f[L"y0"_k], v_f[L"x1"_k], v_f[L"y1"_k], (minimum({v_f[L"w"_k], v_f[L"h"_k]}) / V(2)), V(10)}), V(true)});
        V v_e = v_ein({v_t, V(0.6), V(0), v_E[L"inOutCubic"_k]});
        v_stroke({v_env, (V(v_e >= V(1)) ? v_pa[L"pts"_k] : v_span({v_pa, V(0), (v_pa[L"L"_k] * v_e)})), v_env[L"sc"_k][L"fg"_k], (V(2.2) * v_u), (V(0.9) * v_o), record({{L"dash"_k, list({(V(11) * v_u), (V(8) * v_u)})}, {L"cap"_k, L"butt"_v}})});
        V v_s0 = (v_pa[L"L"_k] * V(0.07));
        V v_st = v_at({v_pa, v_s0});
        V v_nx = (-V(std::sin((v_st[V(2)]).number())));
        V v_ny = V(std::cos((v_st[V(2)]).number()));
        V v_g = ((v_ein({v_t, V(0.25), V(0.1)}) * V(11)) * v_u);
        v_segs({v_env, list({list({(v_st[V(0)] - (v_nx * v_g)), (v_st[V(1)] - (v_ny * v_g)), (v_st[V(0)] + (v_nx * v_g)), (v_st[V(1)] + (v_ny * v_g))}), list({((v_st[V(0)] - (v_nx * v_g)) + ((V(std::cos((v_st[V(2)]).number())) * V(4)) * v_u)), ((v_st[V(1)] - (v_ny * v_g)) + ((V(std::sin((v_st[V(2)]).number())) * V(4)) * v_u)), ((v_st[V(0)] + (v_nx * v_g)) + ((V(std::cos((v_st[V(2)]).number())) * V(4)) * v_u)), ((v_st[V(1)] + (v_ny * v_g)) + ((V(std::sin((v_st[V(2)]).number())) * V(4)) * v_u))})}), v_env[L"sc"_k][L"fg"_k], (V(1.6) * v_u), v_o});
        V v_ra = (v_ein({v_t, V(0.25), V(0.45)}) * v_o);
        if(V(v_ra <= V(0))){
            return V{};
        }
        V v_s = (v_s0 + (((v_dir * maximum({V(0), (v_t - V(0.45))})) * (V(90) + (V(160) * v_env[L"fx"_k][L"motion"_k]))) * v_u));
        V v_q = v_at({v_pa, v_mod({v_s, v_pa[L"L"_k]})});
        V v_c = v_ACC({v_env});
        v_stroke({v_env, v_span({v_pa, minimum({v_s, (v_s - ((v_dir * V(80)) * v_u))}), maximum({v_s, (v_s - ((v_dir * V(80)) * v_u))}), V(true)}), v_c, (V(4) * v_u), v_ra, record({{L"cap"_k, L"butt"_v}})});
        V v_an = (v_q[V(2)] + (V(v_dir < V(0)) ? V(3.141592653589793) : V(0)));
        V v_r = (V(13) * v_u);
        v_fillPoly({v_env, list({V(0), V(2.5), (-V(2.5))}).invoke(L"map"_k, {formula([&](Arguments args51) mutable -> V {
            V v_k = args51[0];
            return list({(v_q[V(0)] + ((V(std::cos(((v_an + v_k)).number())) * v_r) * (v_k ? V(0.9) : V(1.3)))), (v_q[V(1)] + ((V(std::sin(((v_an + v_k)).number())) * v_r) * (v_k ? V(0.9) : V(1.3))))});
        })}), v_c, v_ra});
        return {};
    })});
    v_D({L"xlBubbleLine"_v, L"吹き出し線"_v, L"Speech Outline"_v, list({L"pop"_v, L"emotional"_v}), V(0.8), L"brackets"_v, formula([=](Arguments args52) mutable -> V {
        V v_env = args52[0];
        V v_bb = args52[1];
        V v_p = args52[2];
        V v_t = args52[3];
        V v_o = args52[4];
        V v_u = args52[5];
        V v_pop = v_lerp({V(0.9), V(1), v_E[L"outBack"_k]({v_cl({(v_t / V(0.4))}), V(2)})});
        V v_f0 = v_frame({v_env, v_bb, v_PAD({v_bb, v_u, V(1.5)})});
        V v_c = v_COL({v_env, v_p});
        V v_m = (v_MG({v_env}) * V(0.35));
        V v_f = record({{L"x0"_k, (v_f0[L"cx"_k] - ((v_f0[L"w"_k] / V(2)) * v_pop))}, {L"x1"_k, (v_f0[L"cx"_k] + ((v_f0[L"w"_k] / V(2)) * v_pop))}, {L"y0"_k, (v_f0[L"cy"_k] - ((v_f0[L"h"_k] / V(2)) * v_pop))}, {L"y1"_k, (v_f0[L"cy"_k] + ((v_f0[L"h"_k] / V(2)) * v_pop))}});
        V v_r = minimum({(v_f0[L"h"_k] * V(0.38)), (V(44) * v_u), (v_f0[L"w"_k] / V(2))});
        V v_rb = ((v_env[L"H"_k] - v_m) - v_f0[L"y1"_k]);
        V v_rt = (v_f0[L"y0"_k] - v_m);
        V v_side = (v_p[L"low"_k] ? (V(v_rb >= (V(22) * v_u)) ? V(1) : (V(v_rt >= (V(22) * v_u)) ? (-V(1)) : V(0))) : (V(v_rt >= (V(22) * v_u)) ? (-V(1)) : (V(v_rb >= (V(22) * v_u)) ? V(1) : V(0))));
        V v_tw = minimum({(V(46) * v_u), ((v_f0[L"w"_k] - (V(2) * v_r)) * V(0.6))});
        if(V(v_tw < (V(10) * v_u))){
            (v_side = V(0));
        }
        V v_tl = minimum({((V(v_side > V(0)) ? v_rb : v_rt) * V(0.8)), (V(64) * v_u)});
        V v_tx = v_cl({(v_f0[L"cx"_k] + ((v_p[L"right"_k] ? V(0.2) : (-V(0.2))) * v_f0[L"w"_k])), ((v_f[L"x0"_k] + v_r) + (v_tw / V(2))), ((v_f[L"x1"_k] - v_r) - (v_tw / V(2)))});
        V v_sk = (((v_p[L"right"_k] ? V(1) : (-V(1))) * V(26)) * v_u);
        V v_thought = V((v_p[L"v"_k] % V(2)) == V(1));
        V v_C = formula([=](Arguments args53) mutable -> V {
            V v_cx = args53[0];
            V v_cy = args53[1];
            V v_a0 = args53[2];
            return v_arcPts({v_cx, v_cy, v_r, (v_a0 * v_DEG), ((v_a0 + V(90)) * v_DEG), V(8)});
        });
        V v_pts = v_C({(v_f[L"x0"_k] + v_r), (v_f[L"y0"_k] + v_r), V(180)});
        if(([&](V t)->V{return bool(t) ? V(!v_thought) : t;})(V(v_side < V(0)))){
            v_pts.invoke(L"push"_k, {list({(v_tx - (v_tw / V(2))), v_f[L"y0"_k]}), list({(v_tx + v_sk), (v_f[L"y0"_k] - v_tl)}), list({(v_tx + (v_tw / V(2))), v_f[L"y0"_k]})});
        }
        (v_pts = v_pts.invoke(L"concat"_k, {v_C({(v_f[L"x1"_k] - v_r), (v_f[L"y0"_k] + v_r), V(270)}), v_C({(v_f[L"x1"_k] - v_r), (v_f[L"y1"_k] - v_r), V(0)})}));
        if(([&](V t)->V{return bool(t) ? V(!v_thought) : t;})(V(v_side > V(0)))){
            v_pts.invoke(L"push"_k, {list({(v_tx + (v_tw / V(2))), v_f[L"y1"_k]}), list({(v_tx + v_sk), (v_f[L"y1"_k] + v_tl)}), list({(v_tx - (v_tw / V(2))), v_f[L"y1"_k]})});
        }
        (v_pts = v_pts.invoke(L"concat"_k, {v_C({(v_f[L"x0"_k] + v_r), (v_f[L"y1"_k] - v_r), V(90)})}));
        V v_pa = v_mk({v_pts, V(true)});
        V v_e = v_ein({v_t, V(0.55), V(0), v_E[L"inOutCubic"_k]});
        v_stroke({v_env, (V(v_e >= V(1)) ? v_pa[L"pts"_k] : v_span({v_pa, V(0), (v_pa[L"L"_k] * v_e)})), v_c, (V(3.2) * v_u), minimum({V(1), (v_o * V(1.5))}), record({{L"join"_k, L"round"_v}})});
        if(([&](V t)->V{return bool(t) ? v_side : t;})(v_thought)){
            V v_y = (V(v_side > V(0)) ? v_f[L"y1"_k] : v_f[L"y0"_k]);
            list({list({V(0.28), V(13)}), list({V(0.66), V(8.5)}), list({V(1), V(5)})}).invoke(L"forEach"_k, {formula([&](Arguments args54) mutable -> V {
                V item55 = args54[0];
                V v_k = item55[0u];
                V v_rr = item55[1u];
                V v_i = args54[1];
                return v_ring({v_env, (v_tx + ((v_sk * v_k) * V(1.4))), (v_y + ((v_side * v_tl) * v_k)), ((v_rr * v_u) * v_E[L"outBack"_k]({v_cl({(((v_t - V(0.35)) - (v_i * V(0.1))) / V(0.25))}), V(2)})), v_c, (V(2.2) * v_u), v_o});
            })});
        }
        return {};
    })});
    v_D({L"xlTransformBox"_v, L"変形ハンドル"_v, L"Transform Box"_v, list({L"graphic"_v, L"editorial"_v, L"glitch"_v}), V(0.9), L"brackets"_v, formula([=](Arguments args56) mutable -> V {
        V v_env = args56[0];
        V v_bb = args56[1];
        V v_p = args56[2];
        V v_t = args56[3];
        V v_o = args56[4];
        V v_u = args56[5];
        V v_f = v_frame({v_env, v_bb, v_PAD({v_bb, v_u})});
        V v_e = v_ein({v_t, V(0.5)});
        V v_sc = v_env[L"sc"_k];
        V v_m = (v_MG({v_env}) * V(0.35));
        V v_x0 = v_f[L"x0"_k];
        V v_y0 = v_f[L"y0"_k];
        V v_x1 = v_lerp({(v_f[L"x0"_k] + (V(24) * v_u)), v_f[L"x1"_k], v_e});
        V v_y1 = v_lerp({(v_f[L"y0"_k] + (V(24) * v_u)), v_f[L"y1"_k], v_e});
        V v_cx = ((v_x0 + v_x1) / V(2));
        V v_cy = ((v_y0 + v_y1) / V(2));
        v_stroke({v_env, list({list({v_x0, v_y0}), list({v_x1, v_y0}), list({v_x1, v_y1}), list({v_x0, v_y1})}), v_sc[L"fg"_k], (V(1.6) * v_u), (V(0.9) * v_o), record({{L"dash"_k, list({(V(7) * v_u), (V(5) * v_u)})}, {L"off"_k, (((-v_env[L"ltb"_k]) * V(18)) * v_u)}, {L"close"_k, V(true)}, {L"cap"_k, L"butt"_v}, {L"join"_k, L"miter"_v}})});
        V v_hs = (V(6) * v_u);
        V v_ha = (v_ein({v_t, V(0.2), V(0.1)}) * v_o);
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_ha);
        (v_ctx.at(L"lineWidth"_k) = (V(1.5) * v_u));
        V sourceentry57 = list({list({v_x0, v_y0}), list({v_cx, v_y0}), list({v_x1, v_y0}), list({v_x1, v_cy}), list({v_x1, v_y1}), list({v_cx, v_y1}), list({v_x0, v_y1}), list({v_x0, v_cy})});
        for(V entry57 : sourceentry57.each()){
            verifyBudget();
            V item58 = entry57;
            V v_hx = item58[0u];
            V v_hy = item58[1u];
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {(v_hx - v_hs), (v_hy - v_hs), (v_hs * V(2)), (v_hs * V(2))});
            (v_ctx.at(L"strokeStyle"_k) = v_sc[L"fg"_k]);
            v_ctx.invoke(L"strokeRect"_k, {(v_hx - v_hs), (v_hy - v_hs), (v_hs * V(2)), (v_hs * V(2))});
        }
        v_ctx.invoke(L"restore"_k);
        V v_up = V((v_y0 - (V(34) * v_u)) > v_m);
        V v_ry = (v_up ? (v_y0 - ((V(28) * v_u) * v_e)) : (v_y1 + ((V(28) * v_u) * v_e)));
        v_segs({v_env, list({list({v_cx, (v_up ? (v_y0 - v_hs) : (v_y1 + v_hs)), v_cx, v_ry})}), v_sc[L"fg"_k], (V(1.2) * v_u), v_ha});
        v_ring({v_env, v_cx, v_ry, (V(5) * v_u), v_ACC({v_env}), (V(1.8) * v_u), v_ha});
        V v_below = V((v_y1 + (V(30) * v_u)) < (v_env[L"H"_k] - v_m));
        v_label({v_env, (L""_v + string(round((v_x1 - v_x0))) + L" × "_v + string(round((v_y1 - v_y0)))), v_x1, (v_below ? (v_y1 + (V(18) * v_u)) : (v_y0 - (V(18) * v_u))), record({{L"align"_k, L"right"_v}, {L"size"_k, maximum({V(11), (V(16) * v_u)})}, {L"color"_k, (v_p[L"accent"_k] ? v_ACC({v_env}) : v_sc[L"sub"_k])}, {L"alpha"_k, (v_ein({v_t, V(0.3), V(0.15)}) * v_o)}})});
        V v_ca = ((V(1) - v_ein({v_t, V(0.3), V(0.55), v_E[L"inCubic"_k]})) * v_o);
        if(V(v_ca > V(0.01))){
            v_fillPoly({v_env, list({list({(v_x1 + (V(4) * v_u)), (v_y1 + (V(4) * v_u))}), list({(v_x1 + (V(4) * v_u)), (v_y1 + (V(24) * v_u))}), list({(v_x1 + (V(9.5) * v_u)), (v_y1 + (V(18.5) * v_u))}), list({(v_x1 + (V(18) * v_u)), (v_y1 + (V(18) * v_u))})}), v_sc[L"fg"_k], v_ca});
        }
        return {};
    })});
    v_D({L"xlFocusHunt"_v, L"ピント枠"_v, L"Focus Hunt"_v, list({L"graphic"_v, L"calm"_v, L"emotional"_v}), V(1), L"brackets"_v, formula([=](Arguments args59) mutable -> V {
        V v_env = args59[0];
        V v_bb = args59[1];
        V v_p = args59[2];
        V v_t = args59[3];
        V v_o = args59[4];
        V v_u = args59[5];
        V v_f = v_frame({v_env, v_bb, v_PAD({v_bb, v_u, V(1.35)})});
        V v_a = (v_ein({v_t, V(0.25), V(0), v_E[L"outCubic"_k]}) * v_o);
        V v_hunt = (V(1) + ((((V(0.2) * V(std::exp((((-v_t) * V(4.5))).number()))) * V(std::cos(((v_t * V(15))).number()))) + (V(0.3) * (V(1) - v_ein({v_t, V(0.3)})))) * (V(0.35) + (V(0.65) * v_env[L"fx"_k][L"motion"_k]))));
        V v_hw = ((v_f[L"w"_k] / V(2)) * v_hunt);
        V v_hh = ((v_f[L"h"_k] / V(2)) * v_hunt);
        V v_rr = v_cl({(minimum({v_f[L"w"_k], v_f[L"h"_k]}) * V(0.24)), (V(12) * v_u), (V(48) * v_u)});
        V v_lock = V(v_t > V(0.78));
        V v_c = (v_lock ? v_ACC({v_env}) : v_env[L"sc"_k][L"fg"_k]);
        V v_lw = (V(2.8) * v_u);
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        v_ctx.invoke(L"beginPath"_k);
        list({list({(-V(1)), (-V(1)), V(180)}), list({V(1), (-V(1)), V(270)}), list({V(1), V(1), V(0)}), list({(-V(1)), V(1), V(90)})}).invoke(L"forEach"_k, {formula([&](Arguments args60) mutable -> V {
            V item61 = args60[0];
            V v_sx = item61[0u];
            V v_sy = item61[1u];
            V v_a0 = item61[2u];
            V v_cx = (v_f[L"cx"_k] + (v_sx * (v_hw - v_rr)));
            V v_cy = (v_f[L"cy"_k] + (v_sy * (v_hh - v_rr)));
            v_ctx.invoke(L"moveTo"_k, {(v_cx + (V(std::cos(((v_a0 * v_DEG)).number())) * v_rr)), (v_cy + (V(std::sin(((v_a0 * v_DEG)).number())) * v_rr))});
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_rr, (v_a0 * v_DEG), ((v_a0 + V(90)) * v_DEG)});
            return {};
        })});
        v_ctx.invoke(L"stroke"_k);
        v_ctx.invoke(L"restore"_k);
        V v_tk = (V(9) * v_u);
        v_segs({v_env, list({list({v_f[L"cx"_k], (v_f[L"cy"_k] - v_hh), v_f[L"cx"_k], ((v_f[L"cy"_k] - v_hh) - v_tk)}), list({v_f[L"cx"_k], (v_f[L"cy"_k] + v_hh), v_f[L"cx"_k], ((v_f[L"cy"_k] + v_hh) + v_tk)}), list({(v_f[L"cx"_k] - v_hw), v_f[L"cy"_k], ((v_f[L"cx"_k] - v_hw) - v_tk), v_f[L"cy"_k]}), list({(v_f[L"cx"_k] + v_hw), v_f[L"cy"_k], ((v_f[L"cx"_k] + v_hw) + v_tk), v_f[L"cy"_k]})}), v_c, (V(1.4) * v_u), v_a});
        if(v_lock){
            V v_bl = (V(v_t < V(1.25)) ? (V((V(std::floor((((v_t - V(0.78)) * V(10))).number())) % V(2)) == V(0)) ? V(1) : V(0.2)) : V(1));
            V v_dx = v_cl({(v_p[L"right"_k] ? ((v_f[L"cx"_k] + v_hw) + (V(14) * v_u)) : ((v_f[L"cx"_k] - v_hw) - (V(14) * v_u))), (V(8) * v_u), (v_env[L"W"_k] - (V(8) * v_u))});
            v_dot({v_env, v_dx, (v_f[L"cy"_k] + ((v_p[L"low"_k] ? V(1) : (-V(1))) * (v_hh - (v_rr * V(0.4))))), (V(5.5) * v_u), v_c, (v_bl * v_o)});
        }
        return {};
    })});
    v_D({L"xlCurlyBrace"_v, L"波括弧"_v, L"Curly Braces"_v, list({L"editorial"_v, L"pop"_v, L"graphic"_v}), V(1.1), L"brackets"_v, formula([=](Arguments args62) mutable -> V {
        V v_env = args62[0];
        V v_bb = args62[1];
        V v_p = args62[2];
        V v_t = args62[3];
        V v_o = args62[4];
        V v_u = args62[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_c = v_COL({v_env, v_p});
        V v_m = (v_MG({v_env}) * V(0.3));
        V v_c0 = (v_ax[L"C0"_k] - (V(8) * v_u));
        V v_c1 = (v_ax[L"C1"_k] + (V(8) * v_u));
        V v_sp = (v_c1 - v_c0);
        V v_mid = ((v_c0 + v_c1) / V(2));
        V v_g = (V(22) * v_u);
        V v_e = v_ein({v_t, V(0.55)});
        V v_ea = minimum({v_e, v_o});
        V sourceentry63 = list({(-V(1)), V(1)});
        for(V entry63 : sourceentry63.each()){
            verifyBudget();
            V v_sd = entry63;
            V v_base = (V(v_sd < V(0)) ? (v_ax[L"L0"_k] - v_g) : (v_ax[L"L1"_k] + v_g));
            V v_room = (V(v_sd < V(0)) ? (v_base - v_m) : ((v_ax[L"AM"_k] - v_m) - v_base));
            V v_d = minimum({v_cl({(v_sp * V(0.13)), (V(10) * v_u), (V(38) * v_u)}), maximum({(V(5) * v_u), (v_room / V(2))})});
            V v_q = minimum({(v_d * V(1.4)), (v_sp / V(4))});
            V v_sl = (((V(1) - v_e) * V(36)) * v_u);
            V v_X = formula([=](Arguments args64) mutable -> V {
                V v_x = args64[0];
                return (v_base + (v_sd * (v_x + v_sl)));
            });
            V v_raw = v_quad({list({v_X({V(0)}), v_c0}), list({v_X({v_d}), v_c0}), list({v_X({v_d}), (v_c0 + v_q)}), V(6)}).invoke(L"concat"_k, {v_quad({list({v_X({v_d}), (v_mid - v_q)}), list({v_X({v_d}), v_mid}), list({v_X({(V(2) * v_d)}), v_mid}), V(6)}), v_quad({list({v_X({(V(2) * v_d)}), v_mid}), list({v_X({v_d}), v_mid}), list({v_X({v_d}), (v_mid + v_q)}), V(6)}), v_quad({list({v_X({v_d}), (v_c1 - v_q)}), list({v_X({v_d}), v_c1}), list({v_X({V(0)}), v_c1}), V(6)})});
            V v_pa = v_mk({v_raw.invoke(L"map"_k, {formula([&](Arguments args65) mutable -> V {
                V v_v = args65[0];
                return v_ax.invoke(L"M"_k, {v_v[V(0)], v_v[V(1)]});
            })})});
            v_stroke({v_env, v_span({v_pa, (v_pa[L"L"_k] * (V(0.5) - (v_ea / V(2)))), (v_pa[L"L"_k] * (V(0.5) + (v_ea / V(2))))}), v_c, ((v_p[L"big"_k] ? V(4) : V(3)) * v_u), minimum({V(1), (v_o * V(2))})});
        }
        return {};
    })});
    v_D({L"xlNestBracket"_v, L"重ね括弧"_v, L"Nested Brackets"_v, list({L"graphic"_v, L"glitch"_v, L"pop"_v}), V(1), L"brackets"_v, formula([=](Arguments args66) mutable -> V {
        V v_env = args66[0];
        V v_bb = args66[1];
        V v_p = args66[2];
        V v_t = args66[3];
        V v_o = args66[4];
        V v_u = args66[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_c = v_COL({v_env, v_p});
        V v_mid = ((v_ax[L"C0"_k] + v_ax[L"C1"_k]) / V(2));
        V v_sp = (v_ax[L"C1"_k] - v_ax[L"C0"_k]);
        V v_m = (v_MG({v_env}) * V(0.3));
        V sourceentry67 = list({(-V(1)), V(1)});
        for(V entry67 : sourceentry67.each()){
            verifyBudget();
            V v_sd = entry67;
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                V v_e = v_ein({v_t, V(0.4), (v_k * V(0.07))});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_a = v_cl({((V(v_sd < V(0)) ? v_ax[L"L0"_k] : v_ax[L"L1"_k]) + (v_sd * ((((V(28) * v_u) + ((v_k * V(18)) * v_u)) + (((V(1) - v_e) * V(60)) * v_u)) + (((V(1) - v_o) * V(30)) * v_u)))), v_m, (v_ax[L"AM"_k] - v_m)});
                V v_hk = (((v_sp * (V(1) - (v_k * V(0.2)))) / V(2)) + (V(8) * v_u));
                V v_arm = (V(14) * v_u);
                V v_pulse = V(std::pow((maximum({V(0), V(std::sin((((v_t * V(3.4)) - (v_k * V(0.9)))).number()))})).number(), (V(2)).number()));
                v_stroke({v_env, list({list({(v_a - (v_sd * v_arm)), (v_mid - v_hk)}), list({v_a, (v_mid - v_hk)}), list({v_a, (v_mid + v_hk)}), list({(v_a - (v_sd * v_arm)), (v_mid + v_hk)})}).invoke(L"map"_k, {formula([&](Arguments args68) mutable -> V {
                    V v_v = args68[0];
                    return v_ax.invoke(L"M"_k, {v_v[V(0)], v_v[V(1)]});
                })}), v_c, ((V(4.6) - (v_k * V(1.2))) * v_u), ((v_e * v_o) * (V(0.5) + (V(0.5) * v_pulse))), record({{L"cap"_k, L"butt"_v}, {L"join"_k, L"miter"_v}})});
            }
        }
        return {};
    })});
    v_D({L"xlRepeatBars"_v, L"反復記号"_v, L"Repeat Bars"_v, list({L"pop"_v, L"editorial"_v, L"emotional"_v}), V(1), L"brackets"_v, formula([=](Arguments args69) mutable -> V {
        V v_env = args69[0];
        V v_bb = args69[1];
        V v_p = args69[2];
        V v_t = args69[3];
        V v_o = args69[4];
        V v_u = args69[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_c = v_COL({v_env, v_p});
        V v_mid = ((v_ax[L"C0"_k] + v_ax[L"C1"_k]) / V(2));
        V v_sp = (v_ax[L"C1"_k] - v_ax[L"C0"_k]);
        V v_hh = ((v_sp / V(2)) + (V(8) * v_u));
        V v_m = (v_MG({v_env}) * V(0.3));
        V v_bt = (v_env[L"beat"_k] ? V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(8))).number())) : (V(std::pow((maximum({V(0), V(std::sin(((v_t * V(5))).number()))})).number(), (V(6)).number())) * V(0.6)));
        V sourceentry70 = list({(-V(1)), V(1)});
        for(V entry70 : sourceentry70.each()){
            verifyBudget();
            V v_sd = entry70;
            V v_base = (V(v_sd < V(0)) ? v_ax[L"L0"_k] : v_ax[L"L1"_k]);
            V v_X = formula([=](Arguments args71) mutable -> V {
                V v_d = args71[0];
                return v_cl({(v_base + ((v_sd * v_d) * v_u)), v_m, (v_ax[L"AM"_k] - v_m)});
            });
            V v_e1 = (v_ein({v_t, V(0.35), V(0.05)}) * v_o);
            V v_e2 = (v_ein({v_t, V(0.35), V(0.15)}) * v_o);
            V v_ed = (v_E[L"outBack"_k]({v_cl({((v_t - V(0.3)) / V(0.25))}), V(2.5)}) * v_o);
            v_segs({v_env, list({flatten({v_ax.invoke(L"M"_k, {v_X({V(38)}), (v_mid - (v_hh * v_e1))}), v_ax.invoke(L"M"_k, {v_X({V(38)}), (v_mid + (v_hh * v_e1))})})}), v_c, (V(2.2) * v_u), V(1)});
            v_segs({v_env, list({flatten({v_ax.invoke(L"M"_k, {v_X({V(52)}), (v_mid - (v_hh * v_e2))}), v_ax.invoke(L"M"_k, {v_X({V(52)}), (v_mid + (v_hh * v_e2))})})}), v_c, (V(9) * v_u), V(1)});
            V sourceentry72 = list({(-V(1)), V(1)});
            for(V entry72 : sourceentry72.each()){
                verifyBudget();
                V v_dy = entry72;
                V v_q = v_ax.invoke(L"M"_k, {v_X({V(20)}), (v_mid + (v_dy * maximum({(V(10) * v_u), (v_sp * V(0.14))})))});
                v_dot({v_env, v_q[V(0)], v_q[V(1)], (((V(6) * v_u) * v_ed) * (V(1) + ((V(0.4) * v_bt) * v_env[L"fx"_k][L"motion"_k]))), v_ACC({v_env}), V(1)});
            }
        }
        return {};
    })});
    v_D({L"xlDoubleRule"_v, L"太細罫"_v, L"Oxford Rules"_v, list({L"editorial"_v, L"calm"_v, L"emotional"_v}), V(1.3), L"bars"_v, formula([=](Arguments args73) mutable -> V {
        V v_env = args73[0];
        V v_bb = args73[1];
        V v_p = args73[2];
        V v_t = args73[3];
        V v_o = args73[4];
        V v_u = args73[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_c = v_COL({v_env, v_p});
        V v_m = (v_MG({v_env}) * V(0.4));
        V v_ext = ((V(26) * v_u) + (v_p[L"big"_k] ? ((v_ax[L"L1"_k] - v_ax[L"L0"_k]) * V(0.1)) : V(0)));
        V v_a0 = maximum({v_m, (v_ax[L"L0"_k] - v_ext)});
        V v_a1 = minimum({(v_ax[L"AM"_k] - v_m), (v_ax[L"L1"_k] + v_ext)});
        V v_am = ((v_a0 + v_a1) / V(2));
        V v_g = ((V(16) * v_u) + ((v_ax[L"C1"_k] - v_ax[L"C0"_k]) * V(0.1)));
        V v_sep = (V(10) * v_u);
        V v_v = (v_p[L"v"_k] % V(3));
        V v_cT = maximum({(v_m + v_sep), (v_ax[L"C0"_k] - v_g)});
        V v_cB = minimum({((v_ax[L"CM"_k] - v_m) - v_sep), (v_ax[L"C1"_k] + v_g)});
        V v_e1 = (v_ein({v_t, V(0.5)}) * v_o);
        V v_e2 = v_ein({v_t, V(0.5), V(0.12), v_E[L"inOutCubic"_k]});
        V v_k = (V(v_v == V(1)) ? V(0.5) : V(1));
        V v_S = formula([=](Arguments args74) mutable -> V {
            V v_x0 = args74[0];
            V v_c0 = args74[1];
            V v_x1 = args74[2];
            return flatten({v_ax.invoke(L"M"_k, {v_x0, v_c0}), v_ax.invoke(L"M"_k, {v_x1, v_c0})});
        });
        v_segs({v_env, list({v_S({(v_am - (((v_am - v_a0) * v_e1) * v_k)), (v_cT - v_sep), (v_am + (((v_a1 - v_am) * v_e1) * v_k))}), v_S({(v_am - (((v_am - v_a0) * v_e1) * v_k)), (v_cB + v_sep), (v_am + (((v_a1 - v_am) * v_e1) * v_k))})}), v_c, (V(7) * v_u), V(1)});
        v_segs({v_env, list({v_S({v_lerp({v_a0, v_a1, (V(1) - v_o)}), v_cT, v_lerp({v_a0, v_a1, v_e2})}), v_S({v_lerp({v_a1, v_a0, (V(1) - v_o)}), v_cB, v_lerp({v_a1, v_a0, v_e2})})}), v_c, (V(1.8) * v_u), v_o});
        if(V(v_v == V(2))){
            V sourceentry75 = list({list({v_a0, v_cT}), list({v_a1, v_cT}), list({v_a0, v_cB}), list({v_a1, v_cB})});
            for(V entry75 : sourceentry75.each()){
                verifyBudget();
                V item76 = entry75;
                V v_a = item76[0u];
                V v_cc = item76[1u];
                V v_q = v_ax.invoke(L"M"_k, {v_a, v_cc});
                V v_r = (((V(5) * v_u) * v_E[L"outBack"_k]({v_cl({((v_t - V(0.45)) / V(0.25))}), V(2)})) * v_o);
                v_fillPoly({v_env, list({list({(v_q[V(0)] - v_r), v_q[V(1)]}), list({v_q[V(0)], (v_q[V(1)] - v_r)}), list({(v_q[V(0)] + v_r), v_q[V(1)]}), list({v_q[V(0)], (v_q[V(1)] + v_r)})}), v_ACC({v_env}), V(1)});
            }
        }
        return {};
    })});
    v_D({L"xlArrowRules"_v, L"往復矢印"_v, L"Return Arrows"_v, list({L"graphic"_v, L"pop"_v, L"editorial"_v}), V(1), L"arrows"_v, formula([=](Arguments args77) mutable -> V {
        V v_env = args77[0];
        V v_bb = args77[1];
        V v_p = args77[2];
        V v_t = args77[3];
        V v_o = args77[4];
        V v_u = args77[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_c = v_COL({v_env, v_p});
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_g = ((V(22) * v_u) + ((v_ax[L"C1"_k] - v_ax[L"C0"_k]) * V(0.08)));
        V v_a0 = maximum({v_m, (v_ax[L"L0"_k] - (V(30) * v_u))});
        V v_a1 = minimum({(v_ax[L"AM"_k] - v_m), (v_ax[L"L1"_k] + (V(30) * v_u))});
        V v_fl = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_one = V((v_p[L"v"_k] % V(3)) == V(2));
        V v_rows = list({list({minimum({(v_ax[L"CM"_k] - v_m), (v_ax[L"C1"_k] + v_g)}), v_fl, V(0)}), list({maximum({v_m, (v_ax[L"C0"_k] - v_g)}), (-v_fl), V(0.2)})});
        V sourceentry78 = (v_one ? list({v_rows[(v_p[L"low"_k] ? V(0) : V(1))]}) : v_rows);
        for(V entry78 : sourceentry78.each()){
            verifyBudget();
            V item79 = entry78;
            V v_cc = item79[0u];
            V v_dir = item79[1u];
            V v_dl = item79[2u];
            V v_e = v_ein({v_t, V(0.5), v_dl});
            if(V(v_e <= V(0))){
                continue;
            }
            V v_from = (V(v_dir > V(0)) ? v_a0 : v_a1);
            V v_to = (V(v_dir > V(0)) ? v_a1 : v_a0);
            V v_hd = v_lerp({v_from, v_to, v_e});
            V v_tl = v_lerp({v_hd, v_from, v_o});
            V v_hs = ((V(20) * v_u) * minimum({V(1), (v_e * V(3))}));
            V v_H = v_ax.invoke(L"M"_k, {v_hd, v_cc});
            V v_T = v_ax.invoke(L"M"_k, {v_tl, v_cc});
            V v_w1 = v_ax.invoke(L"M"_k, {(v_hd - (v_dir * v_hs)), (v_cc - (v_hs * V(0.62)))});
            V v_w2 = v_ax.invoke(L"M"_k, {(v_hd - (v_dir * v_hs)), (v_cc + (v_hs * V(0.62)))});
            v_segs({v_env, list({list({v_T[V(0)], v_T[V(1)], v_H[V(0)], v_H[V(1)]})}), v_c, (V(3) * v_u), v_o});
            v_stroke({v_env, list({v_w1, v_H, v_w2}), v_c, (V(3) * v_u), v_o, record({{L"join"_k, L"miter"_v}, {L"cap"_k, L"butt"_v}})});
            V v_b1 = v_ax.invoke(L"M"_k, {v_tl, (v_cc - (V(10) * v_u))});
            V v_b2 = v_ax.invoke(L"M"_k, {v_tl, (v_cc + (V(10) * v_u))});
            v_segs({v_env, list({list({v_b1[V(0)], v_b1[V(1)], v_b2[V(0)], v_b2[V(1)]})}), v_c, (V(3) * v_u), v_o});
            if(v_one){
                V v_d1 = v_ax.invoke(L"M"_k, {v_tl, (v_cc + ((V(7) * v_u) * (v_p[L"low"_k] ? V(1) : (-V(1)))))});
                V v_d2 = v_ax.invoke(L"M"_k, {(v_hd - (v_dir * v_hs)), (v_cc + ((V(7) * v_u) * (v_p[L"low"_k] ? V(1) : (-V(1)))))});
                v_segs({v_env, list({list({v_d1[V(0)], v_d1[V(1)], v_d2[V(0)], v_d2[V(1)]})}), v_c, (V(1.2) * v_u), (v_o * V(0.8))});
            }
        }
        return {};
    })});
    v_D({L"xlHairpin"_v, L"クレッシェンド"_v, L"Hairpin"_v, list({L"emotional"_v, L"calm"_v, L"editorial"_v}), V(0.9), L"arrows"_v, formula([=](Arguments args80) mutable -> V {
        V v_env = args80[0];
        V v_bb = args80[1];
        V v_p = args80[2];
        V v_t = args80[3];
        V v_o = args80[4];
        V v_u = args80[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_c = v_COL({v_env, v_p});
        V v_len = (v_ax[L"L1"_k] - v_ax[L"L0"_k]);
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_hp = v_cl({(v_len * V(0.07)), (V(30) * v_u), (V(84) * v_u)});
        V v_b = v_sideBand({v_env, v_ax, (v_hp + (V(8) * v_u)), ([&](V t)->V{return bool(t) ? t : V(!V(!v_p[L"low"_k]));})(V(!v_ax[L"vert"_k])), ((V(18) * v_u) + ((v_ax[L"C1"_k] - v_ax[L"C0"_k]) * V(0.06)))});
        V v_dec = V((v_p[L"v"_k] % V(2)) == V(1));
        V v_e = v_ein({v_t, V(0.65), V(0), v_E[L"outCubic"_k]});
        V v_open = ((maximum({(V(4) * v_u), minimum({v_hp, (v_b[L"h"_k] - (V(6) * v_u))})}) / V(2)) * (V(0.88) + ((V(0.12) * V(std::sin(((v_t * V(2.2))).number()))) * v_env[L"fx"_k][L"motion"_k])));
        V v_A = (v_dec ? v_ax[L"L1"_k] : v_ax[L"L0"_k]);
        V v_B = (v_dec ? v_ax[L"L0"_k] : v_ax[L"L1"_k]);
        V v_x = v_lerp({v_A, v_B, v_e});
        V v_xs = v_lerp({v_A, v_B, (V(1) - v_o)});
        V v_S = formula([=](Arguments args81) mutable -> V {
            V v_x0 = args81[0];
            V v_c0 = args81[1];
            V v_x1 = args81[2];
            V v_c1 = args81[3];
            return flatten({v_ax.invoke(L"M"_k, {v_x0, v_c0}), v_ax.invoke(L"M"_k, {v_x1, v_c1})});
        });
        v_segs({v_env, list({v_S({v_xs, (v_b[L"c"_k] - (v_open * (V(1) - v_o))), v_x, (v_b[L"c"_k] - (v_open * v_e))}), v_S({v_xs, (v_b[L"c"_k] + (v_open * (V(1) - v_o))), v_x, (v_b[L"c"_k] + (v_open * v_e))})}), v_c, (V(2.6) * v_u), minimum({V(1), (v_o * V(2))}), L"round"_v});
        V v_fs = maximum({V(16), (V(30) * v_u)});
        V v_la = (v_ein({v_t, V(0.3), V(0.35)}) * v_o);
        if(V((v_ax[L"L0"_k] - (v_fs * V(1.4))) > v_m)){
            V v_q = v_ax.invoke(L"M"_k, {(v_ax[L"L0"_k] - (v_fs * V(0.8))), v_b[L"c"_k]});
            v_label({v_env, (v_dec ? L"f"_v : L"p"_v), v_q[V(0)], v_q[V(1)], record({{L"font"_k, v_serifF({v_env})}, {L"size"_k, v_fs}, {L"color"_k, v_c}, {L"alpha"_k, v_la}, {L"track"_k, V(0)}})});
        }
        if(V((v_ax[L"L1"_k] + (v_fs * V(1.4))) < (v_ax[L"AM"_k] - v_m))){
            V v_q = v_ax.invoke(L"M"_k, {(v_ax[L"L1"_k] + (v_fs * V(0.8))), v_b[L"c"_k]});
            v_label({v_env, (v_dec ? L"p"_v : L"f"_v), v_q[V(0)], v_q[V(1)], record({{L"font"_k, v_serifF({v_env})}, {L"size"_k, v_fs}, {L"color"_k, v_c}, {L"alpha"_k, v_la}, {L"track"_k, V(0)}})});
        }
        return {};
    })});
    v_D({L"xlSlur"_v, L"スラー"_v, L"Slur Arc"_v, list({L"emotional"_v, L"calm"_v, L"pop"_v}), V(1), L"waveform"_v, formula([=](Arguments args82) mutable -> V {
        V v_env = args82[0];
        V v_bb = args82[1];
        V v_p = args82[2];
        V v_t = args82[3];
        V v_o = args82[4];
        V v_u = args82[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_c = v_COL({v_env, v_p});
        V v_len = (v_ax[L"L1"_k] - v_ax[L"L0"_k]);
        V v_hs = v_cl({(v_len * V(0.07)), (V(16) * v_u), (V(56) * v_u)});
        V v_dash = V((v_p[L"v"_k] % V(2)) == V(1));
        V v_sides = (v_p[L"big"_k] ? list({V(false), V(true)}) : list({V(!V(!v_p[L"low"_k]))}));
        v_sides.invoke(L"forEach"_k, {formula([&](Arguments args83) mutable -> V {
            V v_plus = args83[0];
            V v_si = args83[1];
            V v_b = v_sideBand({v_env, v_ax, (v_hs + (V(6) * v_u)), v_plus, ((V(10) * v_u) + ((v_ax[L"C1"_k] - v_ax[L"C0"_k]) * V(0.05)))});
            if(([&](V t)->V{return bool(t) ? V(v_b[L"s"_k] != (v_plus ? V(1) : (-V(1)))) : t;})(v_si)){
                return V{};
            }
            V v_h = minimum({v_hs, v_b[L"h"_k]});
            V v_a0 = (v_ax[L"L0"_k] + (v_len * V(0.03)));
            V v_a1 = (v_ax[L"L1"_k] - (v_len * V(0.03)));
            V v_e = v_ein({v_t, V(0.6), (v_si * V(0.15)), v_E[L"inOutCubic"_k]});
            V v_n = V(28);
            V v_th = (V(7) * v_u);
            V v_s0 = (v_si ? (V(1) - v_e) : (V(1) - v_o));
            V v_s1 = (v_si ? (V(1) - (V(1) - v_o)) : v_e);
            if(V(v_s1 <= v_s0)){
                return V{};
            }
            V v_out = list({});
            V v_inn = list({});
            for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                V v_s = v_lerp({v_s0, v_s1, (v_i / v_n)});
                V v_y = ((V(4) * v_s) * (V(1) - v_s));
                v_out.invoke(L"push"_k, {v_ax.invoke(L"M"_k, {v_lerp({v_a0, v_a1, v_s}), (v_b[L"edge"_k] + ((v_b[L"s"_k] * v_h) * v_y))})});
                v_inn.invoke(L"push"_k, {v_ax.invoke(L"M"_k, {v_lerp({v_a0, v_a1, v_s}), (v_b[L"edge"_k] + (v_b[L"s"_k] * ((v_h * v_y) - (v_th * V(std::sin(((V(3.141592653589793) * v_s)).number()))))))})});
            }
            if(v_dash){
                v_stroke({v_env, v_out, v_c, (V(2.8) * v_u), v_o, record({{L"dash"_k, list({(V(12) * v_u), (V(8) * v_u)})}, {L"cap"_k, L"butt"_v}})});
            }else{
                v_fillPoly({v_env, v_out.invoke(L"concat"_k, {v_inn.invoke(L"reverse"_k)}), v_c, minimum({V(1), (v_o * V(2))})});
                v_stroke({v_env, v_out, v_c, (V(1) * v_u), minimum({V(1), (v_o * V(2))})});
            }
            return {};
        })});
        return {};
    })});
    v_D({L"xlLadder"_v, L"はしご罫"_v, L"Ladder Rule"_v, list({L"graphic"_v, L"glitch"_v, L"editorial"_v}), V(0.8), L"grid"_v, formula([=](Arguments args84) mutable -> V {
        V v_env = args84[0];
        V v_bb = args84[1];
        V v_p = args84[2];
        V v_t = args84[3];
        V v_o = args84[4];
        V v_u = args84[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_b = v_sideBand({v_env, v_ax, (V(26) * v_u), V(!V(!v_p[L"low"_k])), ((V(16) * v_u) + ((v_ax[L"C1"_k] - v_ax[L"C0"_k]) * V(0.08)))});
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_a0 = maximum({v_m, (v_ax[L"L0"_k] - (V(10) * v_u))});
        V v_a1 = minimum({(v_ax[L"AM"_k] - v_m), (v_ax[L"L1"_k] + (V(10) * v_u))});
        V v_hw = minimum({(V(12) * v_u), (v_b[L"h"_k] / V(2))});
        V v_e = v_ein({v_t, V(0.6), V(0), v_E[L"outCubic"_k]});
        V v_step = maximum({(V(26) * v_u), ((v_a1 - v_a0) / V(110))});
        V v_n = maximum({V(1), V(std::floor((((v_a1 - v_a0) / v_step)).number()))});
        V v_st = ((v_a1 - v_a0) / v_n);
        V v_dir = (v_p[L"right"_k] ? (-V(1)) : V(1));
        V v_x0 = (V(v_dir > V(0)) ? v_a0 : v_a1);
        V v_xe = (v_x0 + ((v_dir * (v_a1 - v_a0)) * v_e));
        V v_xo = (v_x0 + ((v_dir * (v_a1 - v_a0)) * (V(1) - v_o)));
        V v_S = formula([=](Arguments args85) mutable -> V {
            V v_x = args85[0];
            V v_c0 = args85[1];
            V v_x2 = args85[2];
            V v_c1 = args85[3];
            return flatten({v_ax.invoke(L"M"_k, {v_x, v_c0}), v_ax.invoke(L"M"_k, {v_x2, v_c1})});
        });
        v_segs({v_env, list({v_S({v_xo, (v_b[L"c"_k] - v_hw), v_xe, (v_b[L"c"_k] - v_hw)}), v_S({v_xo, (v_b[L"c"_k] + v_hw), v_xe, (v_b[L"c"_k] + v_hw)})}), v_env[L"sc"_k][L"fg"_k], (V(2) * v_u), (V(0.9) * v_o)});
        V v_list = list({});
        V v_lit = (V(std::floor(((v_t * (V(5) + (V(8) * v_env[L"fx"_k][L"motion"_k])))).number())) % (v_n + V(1)));
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            if(([&](V t)->V{return bool(t) ? t : V((v_i / v_n) < (V(1) - v_o));})(V((v_i / v_n) > v_e))){
                continue;
            }
            V v_x = (v_x0 + ((v_dir * v_i) * v_st));
            v_list.invoke(L"push"_k, {v_S({v_x, (v_b[L"c"_k] - v_hw), v_x, (v_b[L"c"_k] + v_hw)})});
        }
        v_segs({v_env, v_list, v_env[L"sc"_k][L"fg"_k], (V(1.6) * v_u), (V(0.8) * v_o)});
        for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
            verifyBudget();
            V v_i = (v_lit - v_k);
            if(([&](V t)->V{return bool(t) ? t : V((v_i / v_n) > v_e);})(V(v_i < V(0)))){
                continue;
            }
            V v_x = (v_x0 + ((v_dir * v_i) * v_st));
            v_segs({v_env, list({v_S({v_x, ((v_b[L"c"_k] - v_hw) - (V(3) * v_u)), v_x, ((v_b[L"c"_k] + v_hw) + (V(3) * v_u))})}), v_COL({v_env, record({{L"accent"_k, V(true)}})}), (V(4) * v_u), (v_o * (V(1) - (v_k * V(0.35))))});
        }
        return {};
    })});
    v_D({L"xlWingLines"_v, L"翼の線"_v, L"Wing Lines"_v, list({L"pop"_v, L"emotional"_v, L"graphic"_v}), V(1), L"slash"_v, formula([=](Arguments args86) mutable -> V {
        V v_env = args86[0];
        V v_bb = args86[1];
        V v_p = args86[2];
        V v_t = args86[3];
        V v_o = args86[4];
        V v_u = args86[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_c = v_COL({v_env, v_p});
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_mid = ((v_ax[L"C0"_k] + v_ax[L"C1"_k]) / V(2));
        V v_sp = (v_ax[L"C1"_k] - v_ax[L"C0"_k]);
        V v_len = (v_ax[L"L1"_k] - v_ax[L"L0"_k]);
        V v_K = V(5);
        V v_gc = v_cl({(v_sp / V(6)), (V(9) * v_u), (V(22) * v_u)});
        V v_sym = V((v_p[L"v"_k] % V(2)) == V(1));
        V sourceentry87 = list({(-V(1)), V(1)});
        for(V entry87 : sourceentry87.each()){
            verifyBudget();
            V v_sd = entry87;
            V v_base = ((V(v_sd < V(0)) ? v_ax[L"L0"_k] : v_ax[L"L1"_k]) + ((v_sd * V(16)) * v_u));
            V v_room = (V(v_sd < V(0)) ? (v_base - v_m) : ((v_ax[L"AM"_k] - v_m) - v_base));
            V v_Lm = minimum({v_room, ((v_len * V(0.25)) + (V(70) * v_u)), (V(260) * v_u)});
            if(V(v_Lm < (V(22) * v_u))){
                continue;
            }
            V v_list = list({});
            for(V v_i = V(0); V(v_i < v_K); (v_i++)){
                verifyBudget();
                V v_e = v_ein({v_t, V(0.45), (v_i * V(0.05))});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_f = (v_sym ? (V(1) - (V(std::abs(((v_i - V(2))).number())) * V(0.3))) : (V(1) - (v_i * V(0.17))));
                V v_L = ((v_Lm * v_f) * (V(1) + ((V(0.07) * V(std::sin((((v_t * V(3)) - (v_i * V(0.7)))).number()))) * v_env[L"fx"_k][L"motion"_k])));
                V v_cc = (v_mid + ((v_i - V(2)) * v_gc));
                V v_hd = (v_base + ((v_sd * v_L) * v_e));
                V v_tl = v_lerp({v_hd, v_base, v_o});
                v_list.invoke(L"push"_k, {list({v_i, flatten({v_ax.invoke(L"M"_k, {v_tl, v_cc}), v_ax.invoke(L"M"_k, {v_hd, v_cc})})})});
            }
            V sourceentry88 = v_list;
            for(V entry88 : sourceentry88.each()){
                verifyBudget();
                V item89 = entry88;
                V v_i = item89[0u];
                V v_s = item89[1u];
                v_segs({v_env, list({v_s}), (([&](V t)->V{return bool(t) ? v_p[L"accent"_k] : t;})(V(v_i == (v_sym ? V(2) : V(0)))) ? v_ACC({v_env}) : v_c), ((v_sym ? (V(4) - (V(std::abs(((v_i - V(2))).number())) * V(0.8))) : (V(4.2) - (v_i * V(0.55)))) * v_u), minimum({V(1), (v_o * V(2))}), L"round"_v});
            }
        }
        return {};
    })});
    v_D({L"xlCaliper"_v, L"ノギス"_v, L"Caliper"_v, list({L"graphic"_v, L"editorial"_v}), V(0.8), L"leaders"_v, formula([=](Arguments args90) mutable -> V {
        V v_env = args90[0];
        V v_bb = args90[1];
        V v_p = args90[2];
        V v_t = args90[3];
        V v_o = args90[4];
        V v_u = args90[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_m = (v_MG({v_env}) * V(0.45));
        V v_hB = (V(22) * v_u);
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_len = (v_ax[L"L1"_k] - v_ax[L"L0"_k]);
        V v_sp = (v_ax[L"C1"_k] - v_ax[L"C0"_k]);
        V v_M = v_ax[L"M"_k];
        V v_b = v_sideBand({v_env, v_ax, (v_hB + (V(36) * v_u)), V(!V(!v_p[L"low"_k])), ((V(18) * v_u) + (v_sp * V(0.06)))});
        V v_s = v_b[L"s"_k];
        V v_ci = v_b[L"edge"_k];
        V v_co = (v_b[L"edge"_k] + (v_s * v_hB));
        V v_jl = (((V(18) * v_u) + (v_sp * V(0.06))) + minimum({(v_sp * V(0.45)), (V(80) * v_u)}));
        V v_a = (v_ein({v_t, V(0.3), V(0), v_E[L"outCubic"_k]}) * v_o);
        V v_sw = (V(44) * v_u);
        V v_xa = maximum({(v_m + (V(14) * v_u)), (v_ax[L"L0"_k] - (V(10) * v_u))});
        V v_xbT = minimum({((v_ax[L"AM"_k] - v_m) - v_sw), (v_ax[L"L1"_k] + (V(10) * v_u))});
        V v_xb = v_lerp({minimum({((v_ax[L"AM"_k] - v_m) - v_sw), (v_xbT + maximum({(V(140) * v_u), (v_len * V(0.35))}))}), v_xbT, v_E[L"outBack"_k]({v_cl({((v_t - V(0.15)) / V(0.55))}), V(1.1)})});
        V v_X0 = (v_xa - (V(14) * v_u));
        V v_X1 = v_lerp({v_X0, minimum({(v_ax[L"AM"_k] - v_m), (v_xbT + (V(110) * v_u))}), v_ein({v_t, V(0.45)})});
        v_stroke({v_env, list({v_M({v_X1, v_ci}), v_M({v_X0, v_ci}), v_M({v_X0, v_co}), v_M({v_X1, v_co}), v_M({v_X1, v_ci})}), v_c, (V(1.8) * v_u), v_a, record({{L"join"_k, L"miter"_v}, {L"cap"_k, L"butt"_v}})});
        V v_tk = list({});
        for(V v_i = V(0), v_x = v_xa; ([&](V t)->V{return bool(t) ? V(v_i < V(240)) : t;})(V(v_x < (v_X1 - (V(2) * v_u)))); ((v_i++), (v_x += (V(11) * v_u)))){
            verifyBudget();
            v_tk.invoke(L"push"_k, {flatten({v_M({v_x, v_ci}), v_M({v_x, (v_ci + ((v_s * ((v_i % V(5)) ? V(6) : V(12))) * v_u))})})});
        }
        v_segs({v_env, v_tk, v_c, (V(1.2) * v_u), (V(0.8) * v_a)});
        V v_jaw = formula([=](Arguments args91) mutable -> V {
            V v_x = args91[0];
            V v_d = args91[1];
            return list({v_M({(v_x - ((v_d * V(13)) * v_u)), v_ci}), v_M({(v_x - ((v_d * V(13)) * v_u)), (v_ci - ((v_s * v_jl) * V(0.55)))}), v_M({v_x, (v_ci - (v_s * v_jl))}), v_M({v_x, v_ci})});
        });
        v_stroke({v_env, v_jaw({v_xa, V(1)}), v_c, (V(2.4) * v_u), v_a, record({{L"join"_k, L"miter"_v}})});
        v_stroke({v_env, v_jaw({v_xb, (-V(1))}), v_ACC({v_env}), (V(2.4) * v_u), v_a, record({{L"join"_k, L"miter"_v}})});
        v_stroke({v_env, list({v_M({v_xb, (v_ci - ((V(4) * v_u) * v_s))}), v_M({(v_xb + v_sw), (v_ci - ((V(4) * v_u) * v_s))}), v_M({(v_xb + v_sw), (v_co + ((V(4) * v_u) * v_s))}), v_M({v_xb, (v_co + ((V(4) * v_u) * v_s))})}), v_ACC({v_env}), (V(2.4) * v_u), v_a, record({{L"close"_k, V(true)}, {L"join"_k, L"miter"_v}})});
        V v_vt = list({});
        for(V v_i = V(1); V(v_i < V(6)); (v_i++)){
            verifyBudget();
            v_vt.invoke(L"push"_k, {flatten({v_M({(v_xb + ((v_i * V(7)) * v_u)), (v_co + ((V(4) * v_u) * v_s))}), v_M({(v_xb + ((v_i * V(7)) * v_u)), (v_co - ((v_s * V(5)) * v_u))})})});
        }
        v_segs({v_env, v_vt, v_ACC({v_env}), (V(1.2) * v_u), v_a});
        V v_lp = v_M({(v_xb + (v_sw / V(2))), (v_co + ((v_s * V(22)) * v_u))});
        v_label({v_env, ((v_xb - v_xa) / V(10)).invoke(L"toFixed"_k, {V(1)}), v_lp[V(0)], v_lp[V(1)], record({{L"size"_k, maximum({V(11), (V(16) * v_u)})}, {L"color"_k, (v_p[L"accent"_k] ? v_ACC({v_env}) : v_c)}, {L"alpha"_k, (v_ein({v_t, V(0.3), V(0.3)}) * v_o)}})});
        return {};
    })});
    v_D({L"xlProtractor"_v, L"分度器"_v, L"Protractor"_v, list({L"graphic"_v, L"editorial"_v, L"calm"_v}), V(0.8), L"rings"_v, formula([=](Arguments args92) mutable -> V {
        V v_env = args92[0];
        V v_bb = args92[1];
        V v_p = args92[2];
        V v_t = args92[3];
        V v_o = args92[4];
        V v_u = args92[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_sp = (v_ax[L"C1"_k] - v_ax[L"C0"_k]);
        V v_len = (v_ax[L"L1"_k] - v_ax[L"L0"_k]);
        V v_b = v_sideBand({v_env, v_ax, (V(180) * v_u), V(!V(!v_p[L"low"_k])), ((V(18) * v_u) + (v_sp * V(0.05)))});
        if(V(v_b[L"room"_k] < (V(44) * v_u))){
            return V{};
        }
        V v_R = v_cl({minimum({(v_len * V(0.45)), (v_b[L"room"_k] - (V(28) * v_u))}), (V(34) * v_u), (V(260) * v_u)});
        V v_ca = v_cl({((v_ax[L"L0"_k] + v_ax[L"L1"_k]) / V(2)), (v_R + (V(10) * v_u)), ((v_ax[L"AM"_k] - v_R) - (V(10) * v_u))});
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_pt = formula([=](Arguments args93) mutable -> V {
            V v_d = args93[0];
            V v_r = args93[1];
            return v_ax.invoke(L"M"_k, {(v_ca + (V(std::cos(((v_d * v_DEG)).number())) * v_r)), (v_b[L"edge"_k] + ((v_b[L"s"_k] * V(std::sin(((v_d * v_DEG)).number()))) * v_r))});
        });
        V v_e = v_ein({v_t, V(0.65), V(0), v_E[L"inOutCubic"_k]});
        V v_a = minimum({V(1), (v_o * V(1.5))});
        V v_k = (v_R / (V(150) * v_u));
        V v_eb = v_ein({v_t, V(0.4)});
        v_segs({v_env, list({flatten({v_ax.invoke(L"M"_k, {(v_ca - (v_R * v_eb)), v_b[L"edge"_k]}), v_ax.invoke(L"M"_k, {(v_ca + (v_R * v_eb)), v_b[L"edge"_k]})})}), v_c, (V(1.8) * v_u), v_a});
        V v_arc = list({});
        for(V v_i = V(0); V(v_i <= V(40)); (v_i++)){
            verifyBudget();
            v_arc.invoke(L"push"_k, {v_pt({(((V(180) * v_e) * v_i) / V(40)), v_R})});
        }
        v_stroke({v_env, v_arc, v_c, (V(2.2) * v_u), v_a, record({{L"cap"_k, L"butt"_v}})});
        V v_tk = list({});
        for(V v_d = V(0); V(v_d <= V(180)); (v_d += V(5))){
            verifyBudget();
            if(V(v_d > (V(180) * v_e))){
                break;
            }
            V v_l = (((V((v_d % V(30)) == V(0)) ? V(17) : (V((v_d % V(10)) == V(0)) ? V(10) : V(6))) * v_u) * v_cl({v_k, V(0.6), V(1.2)}));
            V v_A = v_pt({v_d, v_R});
            V v_B = v_pt({v_d, (v_R - v_l)});
            v_tk.invoke(L"push"_k, {list({v_A[V(0)], v_A[V(1)], v_B[V(0)], v_B[V(1)]})});
        }
        v_segs({v_env, v_tk, v_c, (V(1.2) * v_u), (V(0.85) * v_a)});
        V v_tg = (V(25) + (v_p[L"r"_k] * V(130)));
        V v_ang = ((v_tg * v_E[L"outBack"_k]({v_cl({((v_t - V(0.3)) / V(0.6))}), V(1.5)})) + ((V(2) * V(std::sin(((v_t * V(2.1))).number()))) * v_env[L"fx"_k][L"motion"_k]));
        V v_na = (v_ein({v_t, V(0.2), V(0.3)}) * v_o);
        V v_N = v_pt({v_ang, (v_R * V(0.84))});
        V v_O = v_pt({V(0), V(0)});
        v_segs({v_env, list({list({v_O[V(0)], v_O[V(1)], v_N[V(0)], v_N[V(1)]})}), v_ACC({v_env}), (V(3) * v_u), v_na, L"round"_v});
        v_ring({v_env, v_O[V(0)], v_O[V(1)], (V(5) * v_u), v_ACC({v_env}), (V(2.2) * v_u), v_na});
        V v_Lp = v_pt({v_ang, (v_R + (V(20) * v_u))});
        if(V(v_R > (V(60) * v_u))){
            v_label({v_env, (round(v_ang) + L"°"_v), v_Lp[V(0)], v_Lp[V(1)], record({{L"size"_k, maximum({V(11), (V(15) * v_u)})}, {L"color"_k, v_env[L"sc"_k][L"sub"_k]}, {L"alpha"_k, (v_ein({v_t, V(0.3), V(0.5)}) * v_o)}})});
        }
        return {};
    })});
    v_D({L"xlAngleMark"_v, L"角度記号"_v, L"Angle Mark"_v, list({L"graphic"_v, L"editorial"_v}), V(0.8), L"rings"_v, formula([=](Arguments args94) mutable -> V {
        V v_env = args94[0];
        V v_bb = args94[1];
        V v_p = args94[2];
        V v_t = args94[3];
        V v_o = args94[4];
        V v_u = args94[5];
        V item95 = v_env;
        V v_W = item95[L"W"_k];
        V v_H = item95[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.6));
        V v_c = v_COL({v_env, v_p});
        V v_sx = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_sy = (v_p[L"low"_k] ? V(1) : (-V(1)));
        V v_vx = formula([=](Arguments args96) mutable -> V {
            V v_s = args96[0];
            return (V(v_s > V(0)) ? (v_bb[L"x1"_k] + (V(10) * v_u)) : (v_bb[L"x0"_k] - (V(10) * v_u)));
        });
        V v_rm = formula([=](Arguments args97) mutable -> V {
            V v_s = args97[0];
            return (V(v_s > V(0)) ? ((v_W - v_m) - v_vx({v_s})) : (v_vx({v_s}) - v_m));
        });
        V v_vy = formula([=](Arguments args98) mutable -> V {
            V v_s = args98[0];
            return (V(v_s > V(0)) ? (v_bb[L"y1"_k] + (V(10) * v_u)) : (v_bb[L"y0"_k] - (V(10) * v_u)));
        });
        V v_rv = formula([=](Arguments args99) mutable -> V {
            V v_s = args99[0];
            return (V(v_s > V(0)) ? ((v_H - v_m) - v_vy({v_s})) : (v_vy({v_s}) - v_m));
        });
        if(([&](V t)->V{return bool(t) ? V(v_rv({(-v_sy)}) > v_rv({v_sy})) : t;})(V(v_rv({v_sy}) < (V(34) * v_u)))){
            (v_sy = (-v_sy));
        }
        V v_dir = v_sx;
        V v_len;
        if(V(v_rm({v_sx}) >= (V(120) * v_u))){
            (v_len = v_rm({v_sx}));
        }else{
            if(V(v_rm({(-v_sx)}) >= (V(120) * v_u))){
                (v_sx = (-v_sx));
                (v_dir = v_sx);
                (v_len = v_rm({v_sx}));
            }else{
                (v_dir = (-v_sx));
                (v_len = (v_bw({v_bb}) * V(0.55)));
            }
        }
        (v_len = v_cl({(v_len * V(0.8)), (V(90) * v_u), (V(230) * v_u)}));
        V v_V = list({v_vx({v_sx}), v_vy({v_sy})});
        V v_room = maximum({(V(8) * v_u), v_rv({v_sy})});
        V v_th = v_cl({minimum({(V(22) + (v_p[L"r"_k] * V(38))), (V(std::atan2((v_room).number(), ((v_len * V(0.85))).number())) / v_DEG)}), V(7), V(60)});
        V v_the = (v_th * v_E[L"outBack"_k]({v_cl({((v_t - V(0.2)) / V(0.5))}), V(1.7)}));
        V v_a = minimum({V(1), (v_o * V(1.5))});
        V v_ray = formula([=](Arguments args100) mutable -> V {
            V v_d = args100[0];
            V v_r = args100[1];
            return list({(v_V[V(0)] + ((v_dir * V(std::cos(((v_d * v_DEG)).number()))) * v_r)), (v_V[V(1)] + ((v_sy * V(std::sin(((v_d * v_DEG)).number()))) * v_r))});
        });
        V v_e = v_ein({v_t, V(0.4)});
        V v_A = v_ray({V(0), ((v_len * v_e) * v_o)});
        v_stroke({v_env, list({v_V, v_A}), v_env[L"sc"_k][L"fg"_k], (V(1.8) * v_u), (v_a * V(0.7)), record({{L"dash"_k, list({(V(8) * v_u), (V(6) * v_u)})}, {L"cap"_k, L"butt"_v}})});
        V v_B = v_ray({v_the, ((v_len * v_e) * v_o)});
        v_segs({v_env, list({list({v_V[V(0)], v_V[V(1)], v_B[V(0)], v_B[V(1)]})}), v_c, (V(3) * v_u), v_a, L"round"_v});
        V v_ra = ((v_len * V(0.42)) * v_e);
        V v_arc = list({});
        for(V v_i = V(0); V(v_i <= V(14)); (v_i++)){
            verifyBudget();
            v_arc.invoke(L"push"_k, {v_ray({((v_the * v_i) / V(14)), v_ra})});
        }
        v_stroke({v_env, v_arc, v_c, (V(2) * v_u), v_a, record({{L"cap"_k, L"butt"_v}})});
        v_dot({v_env, v_V[V(0)], v_V[V(1)], (V(5) * v_u), v_ACC({v_env}), v_a});
        V v_Lp = v_ray({(v_the / V(2)), (v_ra + (V(30) * v_u))});
        v_label({v_env, (round(V(std::abs((v_the).number()))) + L"°"_v), v_Lp[V(0)], v_Lp[V(1)], record({{L"size"_k, maximum({V(11), (V(17) * v_u)})}, {L"color"_k, v_c}, {L"alpha"_k, (v_ein({v_t, V(0.3), V(0.4)}) * v_o)}})});
        return {};
    })});
    v_D({L"xlLevel"_v, L"水準器"_v, L"Spirit Level"_v, list({L"calm"_v, L"graphic"_v, L"editorial"_v}), V(0.8), L"bars"_v, formula([=](Arguments args101) mutable -> V {
        V v_env = args101[0];
        V v_bb = args101[1];
        V v_p = args101[2];
        V v_t = args101[3];
        V v_o = args101[4];
        V v_u = args101[5];
        V v_ax = v_axes({v_env, v_bb, V(true)});
        V v_b = v_sideBand({v_env, v_ax, (V(40) * v_u), V(!V(!v_p[L"low"_k])), ((V(16) * v_u) + (v_bh({v_bb}) * V(0.07)))});
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
        V v_e = v_ein({v_t, V(0.45)});
        V v_w = (v_cl({(v_bw({v_bb}) * V(0.4)), (V(150) * v_u), (V(290) * v_u)}) * v_e);
        V v_h = minimum({(V(34) * v_u), v_b[L"h"_k]});
        V v_y = v_b[L"c"_k];
        V v_a = minimum({V(1), (v_o * V(1.5))});
        v_stroke({v_env, v_rrectPts({(v_cx - (v_w / V(2))), (v_y - (v_h / V(2))), (v_cx + (v_w / V(2))), (v_y + (v_h / V(2))), (v_h / V(2)), V(6)}), v_c, (V(2.4) * v_u), v_a, record({{L"close"_k, V(true)}})});
        v_segs({v_env, list({list({(v_cx - ((V(24) * v_u) * v_e)), (v_y - (v_h / V(2))), (v_cx - ((V(24) * v_u) * v_e)), (v_y + (v_h / V(2)))}), list({(v_cx + ((V(24) * v_u) * v_e)), (v_y - (v_h / V(2))), (v_cx + ((V(24) * v_u) * v_e)), (v_y + (v_h / V(2)))})}), v_c, (V(1.8) * v_u), v_a});
        V v_x0 = maximum({v_m, (v_bb[L"x0"_k] - (V(6) * v_u))});
        V v_x1 = minimum({(v_env[L"W"_k] - v_m), (v_bb[L"x1"_k] + (V(6) * v_u))});
        V v_e2 = (v_ein({v_t, V(0.5), V(0.1)}) * v_o);
        if(V((v_x1 - v_x0) > (v_w + (V(40) * v_u)))){
            v_segs({v_env, list({list({((v_cx - (v_w / V(2))) - (V(10) * v_u)), v_y, v_lerp({((v_cx - (v_w / V(2))) - (V(10) * v_u)), v_x0, v_e2}), v_y}), list({((v_cx + (v_w / V(2))) + (V(10) * v_u)), v_y, v_lerp({((v_cx + (v_w / V(2))) + (V(10) * v_u)), v_x1, v_e2}), v_y}), list({v_x0, (v_y - ((V(6) * v_u) * v_e2)), v_x0, (v_y + ((V(6) * v_u) * v_e2))}), list({v_x1, (v_y - ((V(6) * v_u) * v_e2)), v_x1, (v_y + ((V(6) * v_u) * v_e2))})}), v_env[L"sc"_k][L"sub"_k], (V(1.6) * v_u), v_a});
        }
        V v_bx = (v_cx + (((((((v_w / V(2)) - (V(30) * v_u)) * V(std::exp((((-v_t) * V(1.5))).number()))) * V(std::cos(((v_t * V(5.5))).number()))) * (v_p[L"right"_k] ? V(1) : (-V(1)))) + ((V(2.5) * v_u) * V(std::sin(((v_t * V(1.3))).number())))) * (V(0.3) + (V(0.7) * v_env[L"fx"_k][L"motion"_k]))));
        V v_ba = (v_ein({v_t, V(0.25), V(0.15)}) * v_o);
        V v_bwd = (V(19) * v_u);
        V v_bhh = maximum({(V(2) * v_u), minimum({(V(11) * v_u), ((v_h / V(2)) - (V(4) * v_u))})});
        v_stroke({v_env, v_rrectPts({(v_bx - v_bwd), (v_y - v_bhh), (v_bx + v_bwd), (v_y + v_bhh), v_bhh, V(6)}), v_ACC({v_env}), (V(2.6) * v_u), v_ba, record({{L"close"_k, V(true)}})});
        v_segs({v_env, list({list({(v_bx - (v_bwd * V(0.45))), (v_y - (v_bhh * V(0.35))), (v_bx - (v_bwd * V(0.05))), (v_y - (v_bhh * V(0.35)))})}), v_ACC({v_env}), (V(1.3) * v_u), v_ba, L"round"_v});
        return {};
    })});
    v_D({L"xlPlumb"_v, L"下げ振り"_v, L"Plumb Line"_v, list({L"calm"_v, L"emotional"_v, L"graphic"_v}), V(0.8), L"leaders"_v, formula([=](Arguments args102) mutable -> V {
        V v_env = args102[0];
        V v_bb = args102[1];
        V v_p = args102[2];
        V v_t = args102[3];
        V v_o = args102[4];
        V v_u = args102[5];
        V item103 = v_env;
        V v_W = item103[L"W"_k];
        V v_H = item103[L"H"_k];
        V v_m = v_MG({v_env});
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_wr = (v_W - v_bb[L"x1"_k]);
        V v_wl = v_bb[L"x0"_k];
        V v_bob = (V(46) * v_u);
        V v_x;
        V v_L;
        V v_lim;
        V v_side = ((v_p[L"right"_k] ? V(v_wr >= (V(90) * v_u)) : V(v_wl < (V(90) * v_u))) ? V(1) : (-V(1)));
        if(V(maximum({v_wr, v_wl}) >= (V(90) * v_u))){
            V v_sp = (V(v_side > V(0)) ? v_wr : v_wl);
            (v_x = (V(v_side > V(0)) ? (v_bb[L"x1"_k] + (v_sp * V(0.5))) : (v_sp * V(0.5))));
            (v_L = v_cl({(((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2)) + (v_bh({v_bb}) * V(0.2))), (v_H * V(0.25)), (v_H * V(0.72))}));
            (v_lim = ((v_sp * V(0.5)) - (V(16) * v_u)));
        }else{
            if(V(v_bb[L"y0"_k] >= (V(110) * v_u))){
                (v_x = (((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)) + (((v_p[L"right"_k] ? V(1) : (-V(1))) * v_bw({v_bb})) * V(0.3))));
                (v_L = ((v_bb[L"y0"_k] - (V(22) * v_u)) - v_bob));
                (v_lim = (v_L * V(0.3)));
            }else{
                (v_x = (v_p[L"right"_k] ? (v_W - (v_m * V(0.5))) : (v_m * V(0.5))));
                (v_L = (v_H * V(0.4)));
                (v_lim = (v_m * V(0.3)));
            }
        }
        (v_L *= (v_E[L"outBack"_k]({v_cl({(v_t / V(0.55))}), V(1.2)}) * v_lerp({V(0.2), V(1), v_o})));
        if(V(v_L < V(4))){
            return V{};
        }
        V v_A = minimum({(V(9) * v_DEG), V(std::atan2((maximum({V(2), v_lim})).number(), (v_L).number()))});
        V v_th = (((((v_A * V(std::exp((((-v_t) * V(0.9))).number()))) * V(std::cos(((v_t * V(4.2))).number()))) + ((V(1.2) * v_DEG) * V(std::sin(((v_t * V(1.7))).number())))) * (V(0.25) + (V(0.75) * v_env[L"fx"_k][L"motion"_k]))) * (v_p[L"low"_k] ? (-V(1)) : V(1)));
        V v_dx = V(std::sin((v_th).number()));
        V v_dy = V(std::cos((v_th).number()));
        V v_bx = (v_x + (v_dx * v_L));
        V v_by = (v_dy * v_L);
        V v_nx = v_dy;
        V v_ny = (-v_dx);
        V v_a = minimum({V(1), (v_o * V(1.6))});
        v_segs({v_env, list({list({v_x, V(0), v_bx, v_by})}), v_c, (V(1.8) * v_u), v_a});
        v_segs({v_env, list({list({(v_x - (V(12) * v_u)), (V(2) * v_u), (v_x + (V(12) * v_u)), (V(2) * v_u)})}), v_c, (V(4) * v_u), v_a});
        V v_w = (V(13) * v_u);
        V v_T = formula([=](Arguments args104) mutable -> V {
            V v_k = args104[0];
            V v_d = args104[1];
            return list({((v_bx + (v_nx * v_k)) + (v_dx * v_d)), ((v_by + (v_ny * v_k)) + (v_dy * v_d))});
        });
        v_fillPoly({v_env, list({v_T({(-v_w), V(0)}), v_T({v_w, V(0)}), v_T({v_w, (v_bob * V(0.35))}), v_T({V(0), v_bob}), v_T({(-v_w), (v_bob * V(0.35))})}), v_COL({v_env, v_p}), v_a});
        v_dot({v_env, (v_bx + ((v_dx * v_bob) * V(0.2))), (v_by + ((v_dy * v_bob) * V(0.2))), (V(3.2) * v_u), v_env[L"sc"_k][L"bg"_k], v_a});
        return {};
    })});
    v_D({L"xlCompass"_v, L"コンパス"_v, L"Compass Arc"_v, list({L"graphic"_v, L"editorial"_v, L"calm"_v}), V(0.7), L"rings"_v, formula([=](Arguments args105) mutable -> V {
        V v_env = args105[0];
        V v_bb = args105[1];
        V v_p = args105[2];
        V v_t = args105[3];
        V v_o = args105[4];
        V v_u = args105[5];
        V v_mn = minimum({v_env[L"W"_k], v_env[L"H"_k]});
        V v_R = v_cl({(v_mn * V(0.095)), (V(50) * v_u), (V(112) * v_u)});
        V v_hg = (v_R * V(2.1));
        V v_w = ((v_R * V(2)) + (V(12) * v_u));
        V v_h = ((v_hg + v_R) + (V(28) * v_u));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_px = (v_sp[L"x"_k] + (v_w / V(2)));
        V v_py = (((v_sp[L"y"_k] + v_h) - v_R) - (V(6) * v_u));
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_a = (v_ein({v_t, V(0.3), V(0), v_E[L"outCubic"_k]}) * v_o);
        V v_ph0 = (((-V(90)) + (v_p[L"r"_k] * V(360))) * v_DEG);
        V v_sw = (((v_TAU * v_E[L"inOutCubic"_k]({v_cl({((v_t - V(0.25)) / V(1.2))})})) + ((maximum({V(0), (v_t - V(1.45))}) * V(0.25)) * v_env[L"fx"_k][L"motion"_k])) * v_dir);
        V v_ph = (v_ph0 + v_sw);
        V v_qx = (v_px + (V(std::cos((v_ph).number())) * v_R));
        V v_qy = (v_py + (V(std::sin((v_ph).number())) * v_R));
        V v_hx = ((v_px + v_qx) / V(2));
        V v_hy = (v_py - (v_hg * v_ein({v_t, V(0.35)})));
        V v_n = maximum({V(2), V(std::ceil(((minimum({V(std::abs((v_sw).number())), v_TAU}) / V(0.12))).number()))});
        v_stroke({v_env, v_arcPts({v_px, v_py, v_R, (v_ph - (sign(([&](V t)->V{return bool(t) ? t : V(1);})(v_sw)) * minimum({V(std::abs((v_sw).number())), v_TAU}))), v_ph, v_n}), v_COL({v_env, v_p}), (V(3) * v_u), v_a, record({{L"cap"_k, L"butt"_v}})});
        v_stroke({v_env, list({list({v_px, v_py}), list({v_hx, v_hy}), list({v_qx, v_qy})}), v_env[L"sc"_k][L"fg"_k], (V(2.6) * v_u), v_a, record({{L"join"_k, L"round"_v}})});
        v_segs({v_env, list({list({v_hx, v_hy, v_hx, (v_hy - (V(18) * v_u))})}), v_env[L"sc"_k][L"fg"_k], (V(6) * v_u), v_a, L"round"_v});
        v_dot({v_env, v_hx, v_hy, (V(7) * v_u), v_env[L"sc"_k][L"bg"_k], v_a});
        v_ring({v_env, v_hx, v_hy, (V(7) * v_u), v_env[L"sc"_k][L"fg"_k], (V(2.2) * v_u), v_a});
        v_dot({v_env, v_hx, v_hy, (V(2.6) * v_u), v_ACC({v_env}), v_a});
        v_segs({v_env, list({list({(v_px - (V(6) * v_u)), v_py, (v_px + (V(6) * v_u)), v_py}), list({v_px, (v_py - (V(6) * v_u)), v_px, (v_py + (V(6) * v_u))})}), v_env[L"sc"_k][L"sub"_k], (V(1) * v_u), v_a});
        v_dot({v_env, v_qx, v_qy, (V(4.5) * v_u), v_ACC({v_env}), v_a});
        return {};
    })});
    v_D({L"xlBezier"_v, L"ベジェ曲線"_v, L"Bezier Handles"_v, list({L"graphic"_v, L"editorial"_v, L"calm"_v}), V(1), L"waveform"_v, formula([=](Arguments args106) mutable -> V {
        V v_env = args106[0];
        V v_bb = args106[1];
        V v_p = args106[2];
        V v_t = args106[3];
        V v_o = args106[4];
        V v_u = args106[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_len = (v_ax[L"L1"_k] - v_ax[L"L0"_k]);
        V v_hh0 = v_cl({(v_len * V(0.14)), (V(54) * v_u), (V(130) * v_u)});
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_b = v_sideBand({v_env, v_ax, (v_hh0 + (V(8) * v_u)), V(!V(!v_p[L"low"_k])), ((V(18) * v_u) + ((v_ax[L"C1"_k] - v_ax[L"C0"_k]) * V(0.06)))});
        V v_hh = maximum({(V(6) * v_u), (v_b[L"h"_k] - (V(8) * v_u))});
        V v_s = v_b[L"s"_k];
        V v_mo = (V(0.3) + (V(0.7) * v_env[L"fx"_k][L"motion"_k]));
        V v_a0 = maximum({v_m, (v_ax[L"L0"_k] - (V(10) * v_u))});
        V v_a1 = minimum({(v_ax[L"AM"_k] - v_m), (v_ax[L"L1"_k] + (V(10) * v_u))});
        V v_e1 = v_ein({v_t, V(0.3), V(0.1)});
        V v_ph = (v_p[L"r"_k] * V(6));
        V v_A = list({v_a0, v_b[L"edge"_k]});
        V v_B = list({v_a1, v_b[L"edge"_k]});
        V v_HA = list({(v_a0 + ((v_len * (V(0.28) + ((V(0.06) * V(std::sin((((v_t * V(0.9)) + v_ph)).number()))) * v_mo))) * v_e1)), (v_b[L"edge"_k] + (((v_s * v_hh) * (V(0.6) + ((V(0.38) * V(std::sin((((v_t * V(1.3)) + v_ph)).number()))) * v_mo))) * v_e1))});
        V v_HB = list({(v_a1 - ((v_len * (V(0.28) + ((V(0.06) * V(std::cos((((v_t * V(1.1)) + v_ph)).number()))) * v_mo))) * v_e1)), (v_b[L"edge"_k] + (((v_s * v_hh) * (V(0.6) + ((V(0.38) * V(std::sin(((((v_t * V(1.3)) + v_ph) + V(2.3))).number()))) * v_mo))) * v_e1))});
        V v_cv = list({});
        for(V v_i = V(0); V(v_i <= V(32)); (v_i++)){
            verifyBudget();
            V v_q = (v_i / V(32));
            V v_k = (V(1) - v_q);
            v_cv.invoke(L"push"_k, {v_ax.invoke(L"M"_k, {((((((v_k * v_k) * v_k) * v_A[V(0)]) + ((((V(3) * v_k) * v_k) * v_q) * v_HA[V(0)])) + ((((V(3) * v_k) * v_q) * v_q) * v_HB[V(0)])) + (((v_q * v_q) * v_q) * v_B[V(0)])), ((((((v_k * v_k) * v_k) * v_A[V(1)]) + ((((V(3) * v_k) * v_k) * v_q) * v_HA[V(1)])) + ((((V(3) * v_k) * v_q) * v_q) * v_HB[V(1)])) + (((v_q * v_q) * v_q) * v_B[V(1)]))})});
        }
        V v_pa = v_mk({v_cv});
        V v_e = v_ein({v_t, V(0.55), V(0.2), v_E[L"inOutCubic"_k]});
        V v_a = minimum({V(1), (v_o * V(1.5))});
        v_stroke({v_env, v_span({v_pa, (v_pa[L"L"_k] * (V(1) - v_o)), (v_pa[L"L"_k] * v_e)}), v_COL({v_env, v_p}), (V(3) * v_u), v_a});
        V v_mA = v_ax.invoke(L"M"_k, {v_A[V(0)], v_A[V(1)]});
        V v_mB = v_ax.invoke(L"M"_k, {v_B[V(0)], v_B[V(1)]});
        V v_mHA = v_ax.invoke(L"M"_k, {v_HA[V(0)], v_HA[V(1)]});
        V v_mHB = v_ax.invoke(L"M"_k, {v_HB[V(0)], v_HB[V(1)]});
        V v_pa2 = (v_E[L"outBack"_k]({v_cl({(v_t / V(0.25))}), V(2)}) * v_o);
        v_segs({v_env, list({list({v_mA[V(0)], v_mA[V(1)], v_mHA[V(0)], v_mHA[V(1)]}), list({v_mB[V(0)], v_mB[V(1)], v_mHB[V(0)], v_mHB[V(1)]})}), v_env[L"sc"_k][L"sub"_k], (V(1.6) * v_u), v_a});
        V sourceentry107 = list({v_mA, v_mB});
        for(V entry107 : sourceentry107.each()){
            verifyBudget();
            V v_q = entry107;
            V v_r = ((V(6) * v_u) * v_pa2);
            v_fillPoly({v_env, list({list({(v_q[V(0)] - v_r), (v_q[V(1)] - v_r)}), list({(v_q[V(0)] + v_r), (v_q[V(1)] - v_r)}), list({(v_q[V(0)] + v_r), (v_q[V(1)] + v_r)}), list({(v_q[V(0)] - v_r), (v_q[V(1)] + v_r)})}), v_ACC({v_env}), V(1)});
        }
        V sourceentry108 = list({v_mHA, v_mHB});
        for(V entry108 : sourceentry108.each()){
            verifyBudget();
            V v_q = entry108;
            v_dot({v_env, v_q[V(0)], v_q[V(1)], ((V(6) * v_u) * v_e1), v_env[L"sc"_k][L"bg"_k], v_o});
            v_ring({v_env, v_q[V(0)], v_q[V(1)], ((V(6) * v_u) * v_e1), v_ACC({v_env}), (V(2) * v_u), v_o});
        }
        return {};
    })});
    v_D({L"xlEdgeTether"_v, L"張り糸"_v, L"Edge Tethers"_v, list({L"graphic"_v, L"emotional"_v, L"glitch"_v}), V(1), L"leaders"_v, formula([=](Arguments args109) mutable -> V {
        V v_env = args109[0];
        V v_bb = args109[1];
        V v_p = args109[2];
        V v_t = args109[3];
        V v_o = args109[4];
        V v_u = args109[5];
        V item110 = v_env;
        V v_W = item110[L"W"_k];
        V v_H = item110[L"H"_k];
        V v_f = v_frame({v_env, v_bb, v_PAD({v_bb, v_u, V(0.8)})});
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_dirs = list({list({V(1), V(0)}), list({(-V(1)), V(0)}), list({V(0), (-V(1))}), list({V(0), V(1)})});
        V v_n = (v_p[L"n"_k] + V(1));
        for(V v_k = V(0); V(v_k < v_n); (v_k++)){
            verifyBudget();
            V item111 = v_dirs[(((v_k + v_p[L"v"_k]) + (v_p[L"right"_k] ? V(0) : V(1))) % V(4))];
            V v_dx = item111[0u];
            V v_dy = item111[1u];
            V v_lat = (root[L"rs"_k]({v_p[L"seed"_k], v_k, V(1)}) * V(0.3));
            V v_ax = (v_dx ? (V(v_dx > V(0)) ? v_f[L"x1"_k] : v_f[L"x0"_k]) : (v_f[L"cx"_k] + (v_lat * v_f[L"w"_k])));
            V v_ay = (v_dy ? (V(v_dy > V(0)) ? v_f[L"y1"_k] : v_f[L"y0"_k]) : (v_f[L"cy"_k] + (v_lat * v_f[L"h"_k])));
            V v_ex = (v_dx ? (V(v_dx > V(0)) ? v_W : V(0)) : v_ax);
            V v_ey = (v_dy ? (V(v_dy > V(0)) ? v_H : V(0)) : v_ay);
            V v_L = V(std::hypot(((v_ex - v_ax)).number(), ((v_ey - v_ay)).number()));
            if(V(v_L < (V(12) * v_u))){
                continue;
            }
            V v_dl = (v_k * V(0.07));
            V v_e = v_ein({v_t, V(0.3), v_dl, v_E[L"outCubic"_k]});
            if(V(v_e <= V(0))){
                continue;
            }
            V v_tau = ((v_t - V(0.3)) - v_dl);
            V v_cyc = (V(v_tau > V(0)) ? (v_tau % V(1.9)) : V(99));
            V v_amp = (((((V(10) * v_u) * V(std::exp((((-v_cyc) * V(3))).number()))) * V(std::sin(((v_cyc * V(40))).number()))) * v_env[L"fx"_k][L"motion"_k]) * (V(v_e >= V(1)) ? V(1) : V(0)));
            V v_pts = list({});
            for(V v_i = V(0); V(v_i <= V(16)); (v_i++)){
                verifyBudget();
                V v_s = v_lerp({(V(1) - v_o), v_e, (v_i / V(16))});
                V v_d = (v_amp * V(std::sin(((V(3.141592653589793) * v_s)).number())));
                v_pts.invoke(L"push"_k, {list({(v_lerp({v_ax, v_ex, v_s}) - (v_dy * v_d)), (v_lerp({v_ay, v_ey, v_s}) + (v_dx * v_d))})});
            }
            v_stroke({v_env, v_pts, v_c, (V(2) * v_u), V(0.9), record({{L"cap"_k, L"butt"_v}})});
            v_dot({v_env, v_ax, v_ay, (V(5.5) * v_u), v_env[L"sc"_k][L"bg"_k], (v_e * v_o)});
            v_ring({v_env, v_ax, v_ay, (V(5.5) * v_u), v_ACC({v_env}), (V(2.2) * v_u), (v_e * v_o)});
            if(V(v_e >= V(1))){
                V v_q = (V(7) * v_u);
                v_env.invoke(L"rect"_k, {(v_ex - (V(v_dx > V(0)) ? (v_q * V(2)) : (V(v_dx < V(0)) ? V(0) : v_q))), (v_ey - (V(v_dy > V(0)) ? (v_q * V(2)) : (V(v_dy < V(0)) ? V(0) : v_q))), (v_q * V(2)), (v_q * V(2)), v_ACC({v_env}), v_o, V(false)});
            }
        }
        return {};
    })});
    v_D({L"xlHandArrow"_v, L"手描き矢印"_v, L"Sketch Arrow"_v, list({L"pop"_v, L"emotional"_v, L"editorial"_v}), V(1.2), L"arrows"_v, formula([=](Arguments args112) mutable -> V {
        V v_env = args112[0];
        V v_bb = args112[1];
        V v_p = args112[2];
        V v_t = args112[3];
        V v_o = args112[4];
        V v_u = args112[5];
        V item113 = v_env;
        V v_W = item113[L"W"_k];
        V v_H = item113[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.8));
        V v_c = v_COL({v_env, v_p});
        V v_sx = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_sy = (v_p[L"low"_k] ? V(1) : (-V(1)));
        V v_rooms = record({{L"r"_k, ((v_W - v_m) - v_bb[L"x1"_k])}, {L"l"_k, (v_bb[L"x0"_k] - v_m)}, {L"t"_k, (v_bb[L"y0"_k] - v_m)}, {L"b"_k, ((v_H - v_m) - v_bb[L"y1"_k])}});
        V v_hs = (V(v_sx > V(0)) ? list({L"r"_v, L"l"_v}) : list({L"l"_v, L"r"_v}));
        V v_vs = (V(v_sy > V(0)) ? list({L"b"_v, L"t"_v}) : list({L"t"_v, L"b"_v}));
        V v_ord = ((v_p[L"v"_k] % V(2)) ? list({v_hs[V(0)], v_vs[V(0)], v_hs[V(1)], v_vs[V(1)]}) : list({v_vs[V(0)], v_hs[V(0)], v_vs[V(1)], v_hs[V(1)]}));
        V v_sd = v_ord.invoke(L"find"_k, {formula([&](Arguments args114) mutable -> V {
            V v_k = args114[0];
            return V(v_rooms[v_k] >= (V(110) * v_u));
        })});
        if(V(!v_sd)){
            (v_sd = v_ord.invoke(L"slice"_k).invoke(L"sort"_k, {formula([&](Arguments args115) mutable -> V {
                V v_a = args115[0];
                V v_b = args115[1];
                return (v_rooms[v_b] - v_rooms[v_a]);
            })})[V(0)]);
        }
        V v_room = maximum({v_rooms[v_sd], (V(30) * v_u)});
        V v_len = v_cl({(v_room * V(0.75)), (V(30) * v_u), (V(240) * v_u)});
        V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
        V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
        V v_T;
        V v_S;
        V v_C;
        if(([&](V t)->V{return bool(t) ? t : V(v_sd == L"l"_v);})(V(v_sd == L"r"_v))){
            V v_d = (V(v_sd == L"r"_v) ? V(1) : (-V(1)));
            (v_T = list({((V(v_d > V(0)) ? v_bb[L"x1"_k] : v_bb[L"x0"_k]) + ((v_d * V(16)) * v_u)), (v_cy + ((v_sy * v_bh({v_bb})) * V(0.15)))}));
            (v_S = list({(v_T[V(0)] + (v_d * v_len)), v_cl({(v_T[V(1)] + ((v_sy * v_len) * V(0.6))), v_m, (v_H - v_m)})}));
            (v_C = list({v_lerp({v_T[V(0)], v_S[V(0)], V(0.8)}), (v_T[V(1)] - ((v_sy * v_len) * V(0.1)))}));
        }else{
            V v_d = (V(v_sd == L"b"_v) ? V(1) : (-V(1)));
            (v_T = list({(v_cx + ((v_sx * v_bw({v_bb})) * V(0.2))), ((V(v_d > V(0)) ? v_bb[L"y1"_k] : v_bb[L"y0"_k]) + ((v_d * V(16)) * v_u))}));
            (v_S = list({v_cl({(v_T[V(0)] + ((v_sx * v_len) * V(0.7))), v_m, (v_W - v_m)}), (v_T[V(1)] + (v_d * v_len))}));
            (v_C = list({(v_T[V(0)] - ((v_sx * v_len) * V(0.12))), v_lerp({v_T[V(1)], v_S[V(1)], V(0.8)})}));
        }
        V v_raw = v_quad({v_S, v_C, v_T, V(26)}).invoke(L"map"_k, {formula([&](Arguments args116) mutable -> V {
            V v_q = args116[0];
            V v_i = args116[1];
            V v_k = ((V(std::sin((((v_i / V(26)) * V(3.141592653589793))).number())) * V(2.6)) * v_u);
            return list({(v_q[V(0)] + (root[L"noise1"_k]({(v_i * V(0.45)), v_p[L"seed"_k]}) * v_k)), (v_q[V(1)] + (root[L"noise1"_k]({((v_i * V(0.45)) + V(9)), v_p[L"seed"_k]}) * v_k))});
        })});
        V v_pa = v_mk({v_raw});
        V v_e = v_ein({v_t, V(0.5), V(0), v_E[L"inOutCubic"_k]});
        V v_a = minimum({V(1), (v_o * V(1.6))});
        v_stroke({v_env, v_span({v_pa, (v_pa[L"L"_k] * (V(1) - v_o)), (v_pa[L"L"_k] * v_e)}), v_c, (V(3.2) * v_u), v_a});
        V v_eh = v_ein({v_t, V(0.2), V(0.45)});
        if(V(v_eh <= V(0))){
            return V{};
        }
        V v_an = V(std::atan2(((v_C[V(1)] - v_T[V(1)])).number(), ((v_C[V(0)] - v_T[V(0)])).number()));
        V v_hl = (minimum({(V(26) * v_u), (v_len * V(0.4))}) * v_eh);
        V sourceentry117 = list({(-V(0.52)), V(0.48)});
        for(V entry117 : sourceentry117.each()){
            verifyBudget();
            V v_k = entry117;
            v_stroke({v_env, list({v_T, list({(v_T[V(0)] + ((V(std::cos(((v_an + v_k)).number())) * v_hl) * (V(v_k < V(0)) ? V(1) : V(0.85)))), (v_T[V(1)] + ((V(std::sin(((v_an + v_k)).number())) * v_hl) * (V(v_k < V(0)) ? V(1) : V(0.85))))})}), v_c, (V(3.2) * v_u), v_a});
        }
        return {};
    })});
    v_D({L"xlAccentTicks"_v, L"ちょん線"_v, L"Accent Ticks"_v, list({L"pop"_v, L"emotional"_v}), V(1.2), L"sparks"_v, formula([=](Arguments args118) mutable -> V {
        V v_env = args118[0];
        V v_bb = args118[1];
        V v_p = args118[2];
        V v_t = args118[3];
        V v_o = args118[4];
        V v_u = args118[5];
        V v_sx = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_c = v_COL({v_env, v_p});
        V v_k0 = v_cl({(v_bh({v_bb}) / (V(170) * v_u)), V(0.8), V(1.7)});
        V v_cs = list({list({v_sx, (-V(1))}), list({(-v_sx), V(1)}), list({(-v_sx), (-V(1))})}).invoke(L"slice"_k, {V(0), v_p[L"n"_k]});
        v_cs.invoke(L"forEach"_k, {formula([&](Arguments args119) mutable -> V {
            V item120 = args119[0];
            V v_cxs = item120[0u];
            V v_cys = item120[1u];
            V v_ci = args119[1];
            V v_ox = ((V(v_cxs > V(0)) ? v_bb[L"x1"_k] : v_bb[L"x0"_k]) - ((v_cxs * V(6)) * v_u));
            V v_oy = ((V(v_cys > V(0)) ? v_bb[L"y1"_k] : v_bb[L"y0"_k]) - ((v_cys * V(6)) * v_u));
            V v_base = V(std::atan2(((v_cys * V(0.75))).number(), (v_cxs).number()));
            V v_tau = (v_t - (v_ci * V(0.12)));
            if(V(v_tau <= V(0))){
                return V{};
            }
            V v_cyc = (v_tau % V(1.5));
            V v_nud = ((((V(7) * v_u) * V(std::exp((((-v_cyc) * V(7))).number()))) * (V(v_tau > V(1.5)) ? V(1) : V(0))) * v_env[L"fx"_k][L"motion"_k]);
            list({(-V(0.46)), V(0), V(0.46)}).invoke(L"forEach"_k, {formula([&](Arguments args121) mutable -> V {
                V v_da = args121[0];
                V v_i = args121[1];
                V v_an = (v_base + ((v_da * v_cxs) * v_cys));
                V v_L = (((V(v_i == V(1)) ? V(42) : V(30)) * v_u) * v_k0);
                V v_rb = (((V(20) * v_u) * v_k0) + v_nud);
                V v_r1 = (v_rb + (v_L * v_ein({v_tau, V(0.28), (v_i * V(0.03))})));
                V v_r0 = v_lerp({v_r1, v_rb, v_o});
                if(V((v_r1 - v_r0) < V(0.5))){
                    return V{};
                }
                v_segs({v_env, list({list({(v_ox + (V(std::cos((v_an).number())) * v_r0)), (v_oy + (V(std::sin((v_an).number())) * v_r0)), (v_ox + (V(std::cos((v_an).number())) * v_r1)), (v_oy + (V(std::sin((v_an).number())) * v_r1))})}), v_c, ((V(4.4) * v_u) * minimum({v_k0, V(1.3)})), minimum({V(1), (v_o * V(2))}), L"round"_v});
                return {};
            })});
            return {};
        })});
        return {};
    })});
    v_D({L"xlPennant"_v, L"旗ピン"_v, L"Pennant Pin"_v, list({L"pop"_v, L"graphic"_v}), V(0.9), L"shapes"_v, formula([=](Arguments args122) mutable -> V {
        V v_env = args122[0];
        V v_bb = args122[1];
        V v_p = args122[2];
        V v_t = args122[3];
        V v_o = args122[4];
        V v_u = args122[5];
        V item123 = v_env;
        V v_W = item123[L"W"_k];
        V v_H = item123[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_rt = (v_bb[L"y0"_k] - v_m);
        V v_rb = ((v_H - v_m) - v_bb[L"y1"_k]);
        V v_sy = (([&](V t)->V{return bool(t) ? t : V(v_rt >= v_rb);})(V(v_rt >= (V(60) * v_u))) ? (-V(1)) : V(1));
        V v_room = (V(v_sy < V(0)) ? v_rt : v_rb);
        V v_hgt = v_cl({(v_room * V(0.8)), (V(24) * v_u), (V(120) * v_u)});
        V v_xs = (v_p[L"big"_k] ? list({(v_p[L"right"_k] ? V(1) : (-V(1))), (v_p[L"right"_k] ? (-V(1)) : V(1))}) : list({(v_p[L"right"_k] ? V(1) : (-V(1)))}));
        V v_c = v_COL({v_env, record({{L"accent"_k, V(!v_p[L"accent"_k])}})});
        v_xs.invoke(L"forEach"_k, {formula([&](Arguments args124) mutable -> V {
            V v_sx = args124[0];
            V v_k = args124[1];
            V v_x = v_cl({(V(v_sx > V(0)) ? (v_bb[L"x1"_k] + (V(6) * v_u)) : (v_bb[L"x0"_k] - (V(6) * v_u))), v_m, (v_W - v_m)});
            V v_y0 = (V(v_sy < V(0)) ? (v_bb[L"y0"_k] - (V(6) * v_u)) : (v_bb[L"y1"_k] + (V(6) * v_u)));
            V v_rise = (v_E[L"outBack"_k]({v_cl({((v_t - (v_k * V(0.12))) / V(0.4))}), V(1.4)}) * v_o);
            if(V(v_rise <= V(0))){
                return V{};
            }
            V v_yT = (v_y0 + ((v_sy * v_hgt) * v_rise));
            v_segs({v_env, list({list({v_x, v_y0, v_x, v_yT})}), v_env[L"sc"_k][L"fg"_k], (V(2.4) * v_u), V(1), L"round"_v});
            v_dot({v_env, v_x, v_y0, (V(3.6) * v_u), v_env[L"sc"_k][L"fg"_k], V(1)});
            V v_fl = ((v_cl({(v_hgt * V(0.8)), (V(26) * v_u), (V(96) * v_u)}) * v_ein({v_t, V(0.45), (V(0.2) + (v_k * V(0.12)))})) * v_o);
            V v_fh = (v_cl({(v_hgt * V(0.42)), (V(14) * v_u), (V(50) * v_u)}) * minimum({V(1), v_rise}));
            if(V(v_fl < V(1))){
                return V{};
            }
            V v_dir = ((V(v_sx > V(0)) ? V((v_x + (v_fl * V(1.05))) < (v_W - (v_m * V(0.6)))) : V((v_x - (v_fl * V(1.05))) < (v_m * V(0.6)))) ? V(1) : (-V(1)));
            V v_yB = (v_yT - (v_sy * v_fh));
            V v_ym = ((v_yT + v_yB) / V(2));
            V v_wv = formula([=](Arguments args125) mutable -> V {
                V v_s = args125[0];
                return ((((V(std::sin((((v_s * V(5)) - (v_env[L"ltb"_k] * V(6)))).number())) * v_fh) * V(0.16)) * v_s) * (V(0.3) + (V(0.7) * v_env[L"fx"_k][L"motion"_k])));
            });
            V v_A = list({});
            V v_B = list({});
            for(V v_i = V(0); V(v_i <= V(8)); (v_i++)){
                verifyBudget();
                V v_s = (v_i / V(8));
                v_A.invoke(L"push"_k, {list({(v_x + ((v_dir * v_fl) * v_s)), (v_lerp({v_yT, v_ym, v_s}) + v_wv({v_s}))})});
                v_B.invoke(L"push"_k, {list({(v_x + ((v_dir * v_fl) * v_s)), (v_lerp({v_yB, v_ym, v_s}) + v_wv({v_s}))})});
            }
            v_fillPoly({v_env, v_A.invoke(L"concat"_k, {v_B.invoke(L"reverse"_k)}), v_c, V(0.95)});
            return {};
        })});
        return {};
    })});
    v_D({L"xlCheckBox"_v, L"チェック欄"_v, L"Check Box"_v, list({L"pop"_v, L"editorial"_v}), V(0.8), L"shapes"_v, formula([=](Arguments args126) mutable -> V {
        V v_env = args126[0];
        V v_bb = args126[1];
        V v_p = args126[2];
        V v_t = args126[3];
        V v_o = args126[4];
        V v_u = args126[5];
        V v_s = v_cl({(minimum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.5)), (V(46) * v_u), (V(92) * v_u)});
        V v_sp = v_spot({v_env, v_bb, (v_s * V(1.25)), (v_s * V(1.25)), assign({record(), v_p, record({{L"corner"_k, V(false)}})}), (V(18) * v_u)});
        V v_x = (v_sp[L"x"_k] + (v_s * V(0.05)));
        V v_y = (v_sp[L"y"_k] + (v_s * V(0.2)));
        V v_sd = v_p[L"seed"_k];
        V v_j = formula([=](Arguments args127) mutable -> V {
            V v_k = args127[0];
            return ((root[L"rs"_k]({v_sd, v_k}) * v_s) * V(0.035));
        });
        V v_a = minimum({V(1), (v_o * V(1.6))});
        V v_k = (v_s / (V(44) * v_u));
        V v_pts;
        if((v_p[L"v"_k] % V(2))){
            (v_pts = list({}));
            for(V v_i = V(0); V(v_i <= V(30)); (v_i++)){
                verifyBudget();
                V v_an = ((-V(2)) + (((v_i / V(30)) * v_TAU) * V(1.07)));
                V v_r = ((v_s * V(0.5)) * (V(1) + (V(0.04) * V(std::sin((((v_i * V(0.9)) + (v_sd % V(7)))).number())))));
                v_pts.invoke(L"push"_k, {list({((v_x + (v_s / V(2))) + (V(std::cos((v_an).number())) * v_r)), ((v_y + (v_s / V(2))) + (V(std::sin((v_an).number())) * v_r))})});
            }
        }else{
            (v_pts = list({list({(v_x + v_j({V(1)})), (v_y + v_j({V(2)}))}), list({((v_x + v_s) + v_j({V(3)})), (v_y + v_j({V(4)}))}), list({((v_x + v_s) + v_j({V(5)})), ((v_y + v_s) + v_j({V(6)}))}), list({(v_x + v_j({V(7)})), ((v_y + v_s) + v_j({V(8)}))}), list({((v_x + v_j({V(1)})) - V(1)), ((v_y + v_j({V(2)})) - (v_s * V(0.08)))})}));
        }
        V v_pa = v_mk({v_pts});
        v_stroke({v_env, v_span({v_pa, V(0), (v_pa[L"L"_k] * v_ein({v_t, V(0.4), V(0), v_E[L"inOutCubic"_k]}))}), v_env[L"sc"_k][L"fg"_k], ((V(2.4) * v_u) * maximum({V(0.8), v_k})), v_a});
        V v_pc = v_mk({v_quad({list({(v_x + (v_s * V(0.2))), (v_y + (v_s * V(0.5)))}), list({(v_x + (v_s * V(0.34))), (v_y + (v_s * V(0.62)))}), list({(v_x + (v_s * V(0.44))), (v_y + (v_s * V(0.8)))}), V(4)}).invoke(L"concat"_k, {v_quad({list({(v_x + (v_s * V(0.44))), (v_y + (v_s * V(0.8)))}), list({(v_x + (v_s * V(0.66))), (v_y + (v_s * V(0.2)))}), list({(v_x + (v_s * V(1.12))), (v_y - (v_s * V(0.14)))}), V(8)})})});
        v_stroke({v_env, v_span({v_pc, V(0), (v_pc[L"L"_k] * v_ein({v_t, V(0.28), V(0.42), v_E[L"inOutCubic"_k]}))}), v_ACC({v_env}), ((V(4.6) * v_u) * maximum({V(0.8), v_k})), v_a});
        return {};
    })});
    v_D({L"xlCutLine"_v, L"切り取り線"_v, L"Cut Line"_v, list({L"pop"_v, L"editorial"_v, L"graphic"_v}), V(0.9), L"slash"_v, formula([=](Arguments args128) mutable -> V {
        V v_env = args128[0];
        V v_bb = args128[1];
        V v_p = args128[2];
        V v_t = args128[3];
        V v_o = args128[4];
        V v_u = args128[5];
        V v_ax = v_axes({v_env, v_bb});
        V v_b = v_sideBand({v_env, v_ax, (V(56) * v_u), V(!V(!v_p[L"low"_k])), ((V(16) * v_u) + ((v_ax[L"C1"_k] - v_ax[L"C0"_k]) * V(0.08)))});
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_rev = V(!V(!v_p[L"right"_k]));
        V v_ctx = v_env[L"ctx"_k];
        V v_mv = v_E[L"inOutCubic"_k]({v_cl({(v_t / V(0.85))})});
        V v_s = ((v_ax[L"AM"_k] * v_lerp({V(0.03), V(0.88), v_mv})) + (((maximum({V(0), (v_t - V(0.85))}) * V(5)) * v_u) * v_env[L"fx"_k][L"motion"_k]));
        V v_X = formula([=](Arguments args129) mutable -> V {
            V v_a = args129[0];
            return (v_rev ? (v_ax[L"AM"_k] - v_a) : v_a);
        });
        V v_A = v_ax.invoke(L"M"_k, {v_X({((v_ax[L"AM"_k] * (V(1) - v_o)) * V(0.9))}), v_b[L"c"_k]});
        V v_B = v_ax.invoke(L"M"_k, {v_X({maximum({V(0), (v_s - (V(28) * v_u))})}), v_b[L"c"_k]});
        V v_a = minimum({V(1), (v_o * V(1.6))});
        if(V((v_s - (V(28) * v_u)) > ((v_ax[L"AM"_k] * (V(1) - v_o)) * V(0.9)))){
            v_stroke({v_env, list({v_A, v_B}), v_c, (V(2.2) * v_u), (V(0.9) * v_a), record({{L"dash"_k, list({(V(14) * v_u), (V(9) * v_u)})}, {L"cap"_k, L"butt"_v}})});
        }
        V v_q = v_ax.invoke(L"M"_k, {v_X({v_s}), v_b[L"c"_k]});
        V v_ang = (((V(9) + (V(15) * V(std::abs((V(std::sin(((v_t * (V(v_mv < V(1)) ? V(11) : V(3.5)))).number()))).number())))) * v_DEG) * (V(0.4) + (V(0.6) * v_env[L"fx"_k][L"motion"_k])));
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_q[V(0)], v_q[V(1)]});
        v_ctx.invoke(L"rotate"_k, {((v_ax[L"vert"_k] ? (V(3.141592653589793) / V(2)) : V(0)) + (v_rev ? V(3.141592653589793) : V(0)))});
        v_ctx.invoke(L"scale"_k, {(v_u * V(1.7)), (v_u * V(1.7))});
        (v_ctx.at(L"globalAlpha"_k) = (v_a * v_ein({v_t, V(0.2)})));
        (v_ctx.at(L"strokeStyle"_k) = (v_p[L"accent"_k] ? v_ACC({v_env}) : v_c));
        (v_ctx.at(L"lineWidth"_k) = V(2.2));
        (v_ctx.at(L"lineCap"_k) = L"round"_v);
        V sourceentry130 = list({(-V(1)), V(1)});
        for(V entry130 : sourceentry130.each()){
            verifyBudget();
            V v_sg = entry130;
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"rotate"_k, {(v_sg * v_ang)});
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {V(24), V(0)});
            v_ctx.invoke(L"lineTo"_k, {(-V(13)), V(0)});
            v_ctx.invoke(L"stroke"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {(-V(19.5)), (v_sg * (-V(2.5))), V(6.5), V(0), v_TAU});
            v_ctx.invoke(L"stroke"_k);
            v_ctx.invoke(L"restore"_k);
        }
        (v_ctx.at(L"fillStyle"_k) = v_ctx[L"strokeStyle"_k]);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"arc"_k, {V(0), V(0), V(1.8), V(0), v_TAU});
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    })});
    v_D({L"xlSeam"_v, L"縫い目"_v, L"Stitched Seam"_v, list({L"pop"_v, L"emotional"_v, L"calm"_v}), V(0.8), L"leaders"_v, formula([=](Arguments args131) mutable -> V {
        V v_env = args131[0];
        V v_bb = args131[1];
        V v_p = args131[2];
        V v_t = args131[3];
        V v_o = args131[4];
        V v_u = args131[5];
        V item132 = v_env;
        V v_W = item132[L"W"_k];
        V v_H = item132[L"H"_k];
        V v_ins = (v_MG({v_env}) * V(0.55));
        V v_c = v_COL({v_env, v_p});
        V v_v = (v_p[L"v"_k] % V(3));
        V v_pa = v_mk({v_rrectPts({v_ins, v_ins, (v_W - v_ins), (v_H - v_ins), (V(20) * v_u), V(5)}), V(true)});
        V v_L = v_pa[L"L"_k];
        V v_a = (V(0.85) * minimum({V(1), (v_o * V(1.5))}));
        V v_st0 = (v_pa[L"L"_k] * ((v_p[L"right"_k] ? V(0.25) : V(0)) + (v_p[L"low"_k] ? V(0.5) : V(0))));
        V v_spans = list({});
        if(v_p[L"corner"_k]){
            V v_ln = (((minimum({v_W, v_H}) * V(0.34)) * v_ein({v_t, V(0.7), V(0), v_E[L"inOutCubic"_k]})) * v_o);
            V sourceentry133 = list({v_st0, (v_st0 + (v_L / V(2)))});
            for(V entry133 : sourceentry133.each()){
                verifyBudget();
                V v_cc = entry133;
                v_spans.invoke(L"push"_k, {list({(v_cc - v_ln), (v_cc + v_ln)})});
            }
        }else{
            V v_e = v_ein({v_t, V(1), V(0), v_E[L"inOutCubic"_k]});
            v_spans.invoke(L"push"_k, {list({(v_st0 + ((v_L * v_e) * (V(1) - v_o))), (v_st0 + (v_L * v_e))})});
        }
        V sourceentry134 = v_spans;
        for(V entry134 : sourceentry134.each()){
            verifyBudget();
            V item135 = entry134;
            V v_s0 = item135[0u];
            V v_s1 = item135[1u];
            if(V(!V(v_s1 > v_s0))){
                continue;
            }
            if(V(v_v == V(0))){
                v_stroke({v_env, v_span({v_pa, v_s0, v_s1, V(true)}), v_c, (V(2.8) * v_u), v_a, record({{L"dash"_k, list({(V(17) * v_u), (V(11) * v_u)})}, {L"cap"_k, L"butt"_v}})});
            }else{
                V v_step = (((V(v_v == V(1)) ? V(12) : V(27)) * v_u) * maximum({V(1), (v_L / ((V(400) * (V(v_v == V(1)) ? V(12) : V(27))) * v_u))}));
                V v_zz = list({});
                V v_xs = list({});
                for(V v_i = V(std::ceil(((v_s0 / v_step)).number())), v_g = V(0); ([&](V t)->V{return bool(t) ? V(v_g < V(420)) : t;})(V((v_i * v_step) <= v_s1)); ((v_i++), (v_g++))){
                    verifyBudget();
                    V v_q = v_at({v_pa, v_mod({(v_i * v_step), v_L})});
                    V v_nx = (-V(std::sin((v_q[V(2)]).number())));
                    V v_ny = V(std::cos((v_q[V(2)]).number()));
                    V v_tx = V(std::cos((v_q[V(2)]).number()));
                    V v_ty = V(std::sin((v_q[V(2)]).number()));
                    V v_d = (V(5) * v_u);
                    if(V(v_v == V(1))){
                        v_zz.invoke(L"push"_k, {list({(v_q[V(0)] + ((v_nx * v_d) * ((v_i % V(2)) ? V(1) : (-V(1))))), (v_q[V(1)] + ((v_ny * v_d) * ((v_i % V(2)) ? V(1) : (-V(1)))))})});
                    }else{
                        v_xs.invoke(L"push"_k, {list({((v_q[V(0)] - (v_tx * v_d)) - (v_nx * v_d)), ((v_q[V(1)] - (v_ty * v_d)) - (v_ny * v_d)), ((v_q[V(0)] + (v_tx * v_d)) + (v_nx * v_d)), ((v_q[V(1)] + (v_ty * v_d)) + (v_ny * v_d))}), list({((v_q[V(0)] - (v_tx * v_d)) + (v_nx * v_d)), ((v_q[V(1)] - (v_ty * v_d)) + (v_ny * v_d)), ((v_q[V(0)] + (v_tx * v_d)) - (v_nx * v_d)), ((v_q[V(1)] + (v_ty * v_d)) - (v_ny * v_d))})});
                    }
                }
                if(V(v_v == V(1))){
                    v_stroke({v_env, v_zz, v_c, (V(2.2) * v_u), v_a, record({{L"join"_k, L"miter"_v}, {L"cap"_k, L"butt"_v}})});
                }else{
                    v_segs({v_env, v_xs, v_c, (V(2.2) * v_u), v_a, L"round"_v});
                }
            }
        }
        if(V(!v_p[L"corner"_k])){
            V v_e = v_ein({v_t, V(1), V(0), v_E[L"inOutCubic"_k]});
            V v_na = ((V(1) - v_ein({v_t, V(0.3), V(0.95), v_E[L"inCubic"_k]})) * v_o);
            if(V(v_na <= V(0.01))){
                return V{};
            }
            V v_q = v_at({v_pa, v_mod({(v_st0 + (v_L * v_e)), v_L})});
            V v_tx = V(std::cos(((v_q[V(2)] - V(0.35))).number()));
            V v_ty = V(std::sin(((v_q[V(2)] - V(0.35))).number()));
            v_segs({v_env, list({list({v_q[V(0)], v_q[V(1)], (v_q[V(0)] + ((v_tx * V(50)) * v_u)), (v_q[V(1)] + ((v_ty * V(50)) * v_u))})}), v_env[L"sc"_k][L"fg"_k], (V(2) * v_u), v_na, L"round"_v});
            v_ring({v_env, (v_q[V(0)] + ((v_tx * V(5)) * v_u)), (v_q[V(1)] + ((v_ty * V(5)) * v_u)), (V(2.6) * v_u), v_env[L"sc"_k][L"fg"_k], (V(1.2) * v_u), v_na});
        }
        return {};
    })});
}
}
