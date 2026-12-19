// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_decB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_decB(V root){
    V v_getBB=deferred();
    V v_frame=deferred();
    V v_spot=deferred();
    V v_band=deferred();
    V v_stroke=deferred();
    V v_seg=deferred();
    V v_fillPoly=deferred();
    V v_box=deferred();
    V v_sq=deferred();
    V v_dot=deferred();
    V v_ring=deferred();
    V v_D=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2decB"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_cl = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_R = root[L"r"_k];
    V v_RR = root[L"rr"_k];
    V v_RS = root[L"rs"_k];
    V v_U = formula([=](Arguments args1) mutable -> V {
        V v_env = args1[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) / V(1080));
    });
    V v_MG = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.05));
    });
    V v_vis = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        V v_c = args3[1];
        V v_min = fallback(args3[2], V(1.6));
        return (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_env[L"sc"_k][L"bg"_k]}) >= v_min) : t;})(v_c) ? v_c : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_ACC = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return v_vis({v_env, v_env[L"sc"_k][L"accent"_k]});
    });
    V v_ACC2 = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return v_vis({v_env, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"accent"_k];})(v_env[L"sc"_k][L"accent2"_k])});
    });
    V v_SUB = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        return v_vis({v_env, v_env[L"sc"_k][L"sub"_k], V(1.4)});
    });
    V v_COL = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        V v_p = args7[1];
        return (v_p[L"accent"_k] ? v_ACC({v_env}) : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_DIM = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        V v_d = v_env[L"sc"_k][L"dim"_k];
        V v_c = (v_d ? root[L"contrast"_k]({v_d, v_env[L"sc"_k][L"bg"_k]}) : V(0));
        return (([&](V t)->V{return bool(t) ? V(v_c <= V(2.4)) : t;})(V(v_c >= V(1.3))) ? v_d : root[L"mix"_k]({v_env[L"sc"_k][L"bg"_k], v_env[L"sc"_k][L"fg"_k], V(0.2)}));
    });
    V v_LN = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return root[L"mix"_k]({v_env[L"sc"_k][L"bg"_k], v_env[L"sc"_k][L"fg"_k], V(0.36)});
    });
    V v_ein = formula([=](Arguments args10) mutable -> V {
        V v_t = args10[0];
        V v_d = fallback(args10[1], V(0.4));
        V v_delay = fallback(args10[2], V(0));
        V v_ease = fallback(args10[3], v_E[L"outExpo"_k]);
        return v_ease({v_cl({((v_t - v_delay) / v_d)})});
    });
    V v_mod = formula([=](Arguments args11) mutable -> V {
        V v_a = args11[0];
        V v_n = args11[1];
        return (((v_a % v_n) + v_n) % v_n);
    });
    V v_tri = formula([=](Arguments args12) mutable -> V {
        V v_x = args12[0];
        return (V(1) - V(std::abs((((V(2) * v_mod({v_x, V(1)})) - V(1))).number())));
    });
    V v_bw = formula([=](Arguments args13) mutable -> V {
        V v_bb = args13[0];
        return (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
    });
    V v_bh = formula([=](Arguments args14) mutable -> V {
        V v_bb = args14[0];
        return (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
    });
    V v_hit = formula([=](Arguments args15) mutable -> V {
        V v_x0 = args15[0];
        V v_y0 = args15[1];
        V v_x1 = args15[2];
        V v_y1 = args15[3];
        V v_bb = args15[4];
        V v_pad = fallback(args15[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    V v_SP = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        return (V(0.45) + (V(0.8) * v_env[L"fx"_k][L"motion"_k]));
    });
    V v_keepOut = formula([=](Arguments args17) mutable -> V {
        V v_x = args17[0];
        V v_y = args17[1];
        V v_bb = args17[2];
        V v_pad = args17[3];
        return v_cl({(V(std::hypot((maximum({(v_bb[L"x0"_k] - v_x), V(0), (v_x - v_bb[L"x1"_k])})).number(), (maximum({(v_bb[L"y0"_k] - v_y), V(0), (v_y - v_bb[L"y1"_k])})).number())) / v_pad)});
    });
    V v_BT = formula([=](Arguments args18) mutable -> V {
        V v_env = args18[0];
        V v_t = args18[1];
        return (v_env[L"beat"_k] ? record({{L"idx"_k, (v_env[L"beat"_k][L"index"_k] | V(0))}, {L"since"_k, maximum({V(0), v_env[L"beat"_k][L"since"_k]})}}) : record({{L"idx"_k, V(std::floor(((v_t / V(0.5))).number()))}, {L"since"_k, v_mod({v_t, V(0.5)})}}));
    });
    V v_EN = formula([=](Arguments args19) mutable -> V {
        V v_env = args19[0];
        V v_t = args19[1];
        V v_s = args19[2];
        return (V((v_env[L"energy"_k]).present()) ? v_cl({v_env[L"energy"_k]}) : v_cl({((V(0.42) + (V(0.3) * root[L"noise1"_k]({(v_env[L"t"_k] * V(1.7)), v_s}))) + (V(0.3) * V(std::exp((((-v_BT({v_env, v_t})[L"since"_k]) * V(6))).number()))))}));
    });
    V v_BBC = cache();
    bindFormula(v_getBB, [=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        V v_bb = args20[1];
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
    V v_PAD = formula([=](Arguments args21) mutable -> V {
        V v_bb = args21[0];
        V v_u = args21[1];
        V v_k = fallback(args21[2], V(1));
        return (((V(24) * v_u) + (minimum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.14))) * v_k);
    });
    bindFormula(v_frame, [=](Arguments args22) mutable -> V {
        V v_env = args22[0];
        V v_bb = args22[1];
        V v_pad = args22[2];
        V v_m = (v_MG({v_env}) * V(0.35));
        V v_x0 = maximum({v_m, (v_bb[L"x0"_k] - v_pad)});
        V v_y0 = maximum({v_m, (v_bb[L"y0"_k] - v_pad)});
        V v_x1 = minimum({(v_env[L"W"_k] - v_m), (v_bb[L"x1"_k] + v_pad)});
        V v_y1 = minimum({(v_env[L"H"_k] - v_m), (v_bb[L"y1"_k] + v_pad)});
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"w"_k, (v_x1 - v_x0)}, {L"h"_k, (v_y1 - v_y0)}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}});
    });
    bindFormula(v_spot, [=](Arguments args23) mutable -> V {
        V v_env = args23[0];
        V v_bb = args23[1];
        V v_w = args23[2];
        V v_h = args23[3];
        V v_p = args23[4];
        V v_gap = args23[5];
        V item24 = v_env;
        V v_W = item24[L"W"_k];
        V v_H = item24[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.8));
        V v_sx = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_sy = (v_p[L"low"_k] ? V(1) : (-V(1)));
        V v_c = list({});
        V v_X = formula([=](Arguments args25) mutable -> V {
            V v_a = args25[0];
            return (V(v_a > V(0)) ? ((v_W - v_m) - v_w) : (V(v_a < V(0)) ? v_m : ((v_W - v_w) / V(2))));
        });
        V v_Y = formula([=](Arguments args26) mutable -> V {
            V v_b = args26[0];
            return (V(v_b > V(0)) ? ((v_H - v_m) - v_h) : (V(v_b < V(0)) ? v_m : ((v_H - v_h) / V(2))));
        });
        V sourceentry27 = list({list({v_sx, v_sy}), list({(-v_sx), v_sy}), list({v_sx, (-v_sy)}), list({(-v_sx), (-v_sy)}), list({V(0), v_sy}), list({V(0), (-v_sy)}), list({v_sx, V(0)}), list({(-v_sx), V(0)})});
        for(V entry27 : sourceentry27.each()){
            verifyBudget();
            V item28 = entry27;
            V v_a = item28[0u];
            V v_b = item28[1u];
            v_c.invoke(L"push"_k, {list({v_X({v_a}), v_Y({v_b})})});
        }
        V sourceentry29 = v_c;
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V item30 = entry29;
            V v_x = item30[0u];
            V v_y = item30[1u];
            if(([&](V t)->V{return bool(t) ? V(!v_hit({v_x, v_y, (v_x + v_w), (v_y + v_h), v_bb, v_gap})) : t;})(([&](V t)->V{return bool(t) ? V(v_y >= V(0)) : t;})(V(v_x >= V(0))))){
                return record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"w"_k, v_w}, {L"h"_k, v_h}, {L"cx"_k, (v_x + (v_w / V(2)))}, {L"cy"_k, (v_y + (v_h / V(2)))}});
            }
        }
        return V(nullptr);
    });
    bindFormula(v_band, [=](Arguments args31) mutable -> V {
        V v_env = args31[0];
        V v_bb = args31[1];
        V v_h = args31[2];
        V v_low = args31[3];
        V v_gap = args31[4];
        V v_edgeOK = fallback(args31[5], V(true));
        V item32 = v_env;
        V v_H = item32[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_dn = V(((v_bb[L"y1"_k] + v_gap) + v_h) <= (v_H - v_m));
        V v_up = V(((v_bb[L"y0"_k] - v_gap) - v_h) >= v_m);
        if((v_low ? v_dn : v_up)){
            return (v_low ? record({{L"y"_k, (v_bb[L"y1"_k] + v_gap)}, {L"h"_k, v_h}, {L"s"_k, V(1)}}) : record({{L"y"_k, ((v_bb[L"y0"_k] - v_gap) - v_h)}, {L"h"_k, v_h}, {L"s"_k, (-V(1))}}));
        }
        if((v_low ? v_up : v_dn)){
            return (v_low ? record({{L"y"_k, ((v_bb[L"y0"_k] - v_gap) - v_h)}, {L"h"_k, v_h}, {L"s"_k, (-V(1))}}) : record({{L"y"_k, (v_bb[L"y1"_k] + v_gap)}, {L"h"_k, v_h}, {L"s"_k, V(1)}}));
        }
        if(V(!v_edgeOK)){
            return V(nullptr);
        }
        V v_m2 = v_MG({v_env});
        V sourceentry33 = (v_low ? list({V(1), (-V(1))}) : list({(-V(1)), V(1)}));
        for(V entry33 : sourceentry33.each()){
            verifyBudget();
            V v_s = entry33;
            V v_y = (V(v_s > V(0)) ? ((v_H - v_m2) - v_h) : v_m2);
            if(([&](V t)->V{return bool(t) ? t : V(v_y > (v_bb[L"y1"_k] + (v_gap * V(0.5))));})(V((v_y + v_h) < (v_bb[L"y0"_k] - (v_gap * V(0.5)))))){
                return record({{L"y"_k, v_y}, {L"h"_k, v_h}, {L"s"_k, v_s}});
            }
        }
        return V(nullptr);
    });
    bindFormula(v_stroke, [=](Arguments args34) mutable -> V {
        V v_env = args34[0];
        V v_pts = args34[1];
        V v_c = args34[2];
        V v_lw = args34[3];
        V v_a = fallback(args34[4], V(1));
        V v_close = args34[5];
        V v_cap = args34[6];
        if(([&](V t)->V{return bool(t) ? t : V(!V(v_lw > V(0)));})(([&](V t)->V{return bool(t) ? t : V(v_pts[L"length"_k] < V(2));})(([&](V t)->V{return bool(t) ? t : V(!v_pts);})(V(v_a <= V(0.003)))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        (v_ctx.at(L"lineCap"_k) = ([&](V t)->V{return bool(t) ? t : L"round"_v;})(v_cap));
        (v_ctx.at(L"lineJoin"_k) = L"round"_v);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
        for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            v_ctx.invoke(L"lineTo"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)]});
        }
        if(v_close){
            v_ctx.invoke(L"closePath"_k);
        }
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_seg, [=](Arguments args35) mutable -> V {
        V v_env = args35[0];
        V v_x0 = args35[1];
        V v_y0 = args35[2];
        V v_x1 = args35[3];
        V v_y1 = args35[4];
        V v_c = args35[5];
        V v_lw = args35[6];
        V v_a = fallback(args35[7], V(1));
        V v_cap = args35[8];
        if(([&](V t)->V{return bool(t) ? t : V(!V(v_lw > V(0)));})(V(v_a <= V(0.003)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        (v_ctx.at(L"lineCap"_k) = ([&](V t)->V{return bool(t) ? t : L"round"_v;})(v_cap));
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {v_x0, v_y0});
        v_ctx.invoke(L"lineTo"_k, {v_x1, v_y1});
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_fillPoly, [=](Arguments args36) mutable -> V {
        V v_env = args36[0];
        V v_pts = args36[1];
        V v_c = args36[2];
        V v_a = fallback(args36[3], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_pts[L"length"_k] < V(3));})(V(v_a <= V(0.003)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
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
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_box, [=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_x = args37[1];
        V v_y = args37[2];
        V v_w = args37[3];
        V v_h = args37[4];
        V v_c = args37[5];
        V v_a = fallback(args37[6], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_h <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_w <= V(0));})(V(v_a <= V(0.003))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_c);
        v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_w, v_h});
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_sq, [=](Arguments args38) mutable -> V {
        V v_env = args38[0];
        V v_x = args38[1];
        V v_y = args38[2];
        V v_r = args38[3];
        V v_rot = args38[4];
        V v_c = args38[5];
        V v_a = fallback(args38[6], V(1));
        V v_lw = args38[7];
        if(([&](V t)->V{return bool(t) ? t : V(v_r <= V(0.05));})(V(v_a <= V(0.003)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_x, v_y});
        if(v_rot){
            v_ctx.invoke(L"rotate"_k, {v_rot});
        }
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        if(v_lw){
            (v_ctx.at(L"strokeStyle"_k) = v_c);
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_ctx.invoke(L"strokeRect"_k, {(-v_r), (-v_r), (v_r * V(2)), (v_r * V(2))});
        }else{
            (v_ctx.at(L"fillStyle"_k) = v_c);
            v_ctx.invoke(L"fillRect"_k, {(-v_r), (-v_r), (v_r * V(2)), (v_r * V(2))});
        }
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_dot, [=](Arguments args39) mutable -> V {
        V v_env = args39[0];
        V v_x = args39[1];
        V v_y = args39[2];
        V v_r = args39[3];
        V v_c = args39[4];
        V v_a = fallback(args39[5], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_r <= V(0.05));})(V(v_a <= V(0.003)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_c);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
        v_ctx.invoke(L"fill"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_ring, [=](Arguments args40) mutable -> V {
        V v_env = args40[0];
        V v_x = args40[1];
        V v_y = args40[2];
        V v_r = args40[3];
        V v_c = args40[4];
        V v_lw = args40[5];
        V v_a = fallback(args40[6], V(1));
        V v_a0 = fallback(args40[7], V(0));
        V v_a1 = fallback(args40[8], v_TAU);
        if(([&](V t)->V{return bool(t) ? t : V(!V(v_lw > V(0)));})(([&](V t)->V{return bool(t) ? t : V(v_r <= V(0.05));})(V(v_a <= V(0.003))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, v_a0, v_a1});
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    });
    bindFormula(v_D, [=](Arguments args41) mutable -> V {
        V v_key = args41[0];
        V v_name = args41[1];
        V v_en = args41[2];
        V v_tags = args41[3];
        V v_w = args41[4];
        V v_ae = args41[5];
        V v_layer = args41[6];
        V v_fn = args41[7];
        V v_extra = args41[8];
        root[L"register"_k]({L"decor"_v, v_key, assign({record({
            {L"name"_k, v_name},
            {L"en"_k, v_en},
            {L"tags"_k, v_tags},
            {L"w"_k, v_w},
            {L"ae"_k, v_ae},
            {L"layer"_k, v_layer},
            {L"draw"_k, formula([=](Arguments args42) mutable -> V {
                V v_env = args42[0];
                V v_bb0 = args42[1];
                V v_p = args42[2];
                if(V(v_env[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_front = V(v_layer == L"front"_v);
                V v_t = (v_env[L"lt"_k] - (v_front ? v_cl({(([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"inDur"_k] : t;})(v_env[L"cut"_k])) * V(0.6)), V(0), V(0.35)}) : V(0)));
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
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                v_fn({v_env, (v_front ? v_getBB({v_env, v_bb0}) : V(nullptr)), v_q, v_t, v_o, v_U({v_env})});
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                return {};
            })}
        }), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)}), v_P});
        return {};
    });
    v_D({L"xmSettle"_v, L"積もる粒"_v, L"Settling Grains"_v, list({L"pop"_v, L"emotional"_v, L"calm"_v}), V(1), L"dots"_v, L"front"_v, formula([=](Arguments args43) mutable -> V {
        V v_env = args43[0];
        V v_bb = args43[1];
        V v_p = args43[2];
        V v_t = args43[3];
        V v_o = args43[4];
        V v_u = args43[5];
        V item44 = v_env;
        V v_W = item44[L"W"_k];
        V v_H = item44[L"H"_k];
        V v_sc = item44[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_sz = ((v_p[L"big"_k] ? V(17) : V(13)) * v_u);
        V v_gap = (V(8) * v_u);
        V v_top = V((v_bb[L"y0"_k] - v_gap) > (v_sz * V(5)));
        V v_xa = (v_top ? v_bb[L"x0"_k] : V(0));
        V v_xw = (v_top ? v_bw({v_bb}) : v_W);
        V v_base = (v_top ? (v_bb[L"y0"_k] - v_gap) : v_H);
        V v_nb = v_cl({round((v_xw / (v_sz * V(1.2)))), V(3), V(64)});
        V v_N = minimum({(V(22) + (v_p[L"n"_k] * V(10))), (v_nb * V(4))});
        V v_lev = array(v_nb);
        std::ranges::fill(v_lev.items(),V(0));
        V v_span = v_cl({(([&](V t)->V{return bool(t) ? t : V(2);})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"dur"_k] : t;})(v_env[L"cut"_k])) * V(0.32)), V(0.5), V(2)});
        V v_cols = list({v_sc[L"fg"_k], v_ACC({v_env}), v_ACC2({v_env})});
        V v_out = (V(1) - v_o);
        for(V v_i = V(0); V(v_i < v_N); (v_i++)){
            verifyBudget();
            V v_b = minimum({(v_nb - V(1)), V(std::floor(((v_R({v_s, v_i, V(1)}) * v_nb)).number()))});
            V v_L = (v_lev.at(v_b)++);
            V v_q = v_cl({((v_t - (v_R({v_s, v_i, V(3)}) * v_span)) / V(0.6))});
            if(V(v_q <= V(0))){
                continue;
            }
            V v_x = (v_xa + (((v_b + V(0.5)) + (v_RS({v_s, v_i, V(2)}) * V(0.16))) * (v_xw / v_nb)));
            V v_yr = (v_base - ((v_L + V(0.5)) * v_sz));
            V v_b2 = v_cl({(((v_t - (v_R({v_s, v_i, V(3)}) * v_span)) - V(0.6)) / V(0.22))});
            V v_y = ((v_lerp({minimum({((-v_sz) * V(2)), (v_yr - (v_H * V(0.3)))}), v_yr, v_E[L"inQuad"_k]({v_q})}) - ((V(std::sin(((V(3.141592653589793) * v_b2)).number())) * v_sz) * V(0.4))) - (((v_out * v_H) * V(0.07)) * v_R({v_s, v_i, V(6)})));
            V v_a = (((v_top ? V(1) : v_keepOut({v_x, v_y, v_bb, (v_sz * V(2.5))})) * v_o) * V(0.92));
            v_sq({v_env, (v_x + (((v_out * v_RS({v_s, v_i, V(5)})) * v_W) * V(0.1))), v_y, (v_sz * V(0.43)), ((((V(1) - v_q) * v_RS({v_s, v_i, V(4)})) * V(5)) + ((v_out * v_RS({v_s, v_i, V(7)})) * V(2))), v_cols[(V((v_i % V(5)) == V(0)) ? V(1) : (V((v_i % V(7)) == V(0)) ? V(2) : V(0)))], v_a});
        }
        return {};
    })});
    v_D({L"xmSwarm"_v, L"よける群れ"_v, L"Parting Swarm"_v, list({L"graphic"_v, L"emotional"_v, L"calm"_v, L"glitch"_v}), V(1.2), L"sparks"_v, L"front"_v, formula([=](Arguments args45) mutable -> V {
        V v_env = args45[0];
        V v_bb = args45[1];
        V v_p = args45[2];
        V v_t = args45[3];
        V v_o = args45[4];
        V v_u = args45[5];
        V item46 = v_env;
        V v_W = item46[L"W"_k];
        V v_H = item46[L"H"_k];
        V v_sc = item46[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_M = (V(34) + (v_p[L"n"_k] * V(14)));
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_gap = (V(26) * v_u);
        V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
        V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
        V v_a = (((v_bw({v_bb}) / V(2)) * V(1.35)) + (v_gap * V(2)));
        V v_B = (((v_bh({v_bb}) / V(2)) + v_gap) / V(0.72));
        V v_m = (V(40) * v_u);
        V v_span = (v_W + (V(2) * v_m));
        V v_e = v_ein({v_t, V(0.5), V(0), v_E[L"outCubic"_k]});
        V v_sp = v_SP({v_env});
        V v_acc = v_ACC({v_env});
        V v_pos = formula([=](Arguments args47) mutable -> V {
            V v_i = args47[0];
            V v_tt = args47[1];
            V v_x = (v_mod({((v_R({v_s, v_i, V(1)}) * v_span) + ((((v_dir * v_tt) * v_W) * v_RR({V(0.1), V(0.2), v_s, v_i, V(2)})) * v_sp)), v_span}) - v_m);
            V v_d = ((v_H * v_RR({V(0.03), V(0.97), v_s, v_i, V(3)})) - v_cy);
            V v_k = ((v_x - v_cx) / v_a);
            V v_hy = (v_B * V(std::exp((((((-v_k) * v_k) * v_k) * v_k)).number())));
            return list({v_x, (v_cy + ((V(v_d >= V(0)) ? V(1) : (-V(1))) * V(std::sqrt((((v_d * v_d) + (v_hy * v_hy))).number()))))});
        });
        for(V v_i = V(0); V(v_i < v_M); (v_i++)){
            verifyBudget();
            V v_q = v_pos({v_i, v_t});
            V v_q0 = v_pos({v_i, (v_t - (V(0.1) * v_e))});
            if(([&](V t)->V{return bool(t) ? t : V(v_q[V(1)] > (v_H + V(20)));})(([&](V t)->V{return bool(t) ? t : V(v_q[V(1)] < (-V(20)));})(V(V(std::abs(((v_q[V(0)] - v_q0[V(0)])).number())) > (v_W * V(0.5)))))){
                continue;
            }
            v_seg({v_env, v_q0[V(0)], v_q0[V(1)], v_q[V(0)], v_q[V(1)], (V((v_i % V(6)) == V(0)) ? v_acc : v_sc[L"fg"_k]), ((V((v_i % V(6)) == V(0)) ? V(5.5) : V(3.6)) * v_u), ((V(0.8) * v_e) * v_o)});
        }
        return {};
    })});
    v_D({L"xmBounce"_v, L"跳ねる玉"_v, L"Bouncing Balls"_v, list({L"pop"_v, L"graphic"_v}), V(1), L"dots"_v, L"front"_v, formula([=](Arguments args48) mutable -> V {
        V v_env = args48[0];
        V v_bb = args48[1];
        V v_p = args48[2];
        V v_t = args48[3];
        V v_o = args48[4];
        V v_u = args48[5];
        V item49 = v_env;
        V v_H = item49[L"H"_k];
        V v_sc = item49[L"sc"_k];
        V v_gap = (V(10) * v_u);
        V v_r = ((v_p[L"big"_k] ? V(22) : V(16)) * v_u);
        V v_m = (v_MG({v_env}) * V(0.4));
        V v_up = (((v_bb[L"y0"_k] - v_gap) - (V(2) * v_r)) - v_m);
        V v_dn = ((((v_H - v_m) - v_bb[L"y1"_k]) - v_gap) - (V(2) * v_r));
        V v_top = V(!v_p[L"low"_k]);
        if(V((v_top ? v_up : v_dn) < (V(44) * v_u))){
            (v_top = V(!v_top));
        }
        V v_room = (v_top ? v_up : v_dn);
        if(V(v_room < (V(16) * v_u))){
            return V{};
        }
        V v_hh = minimum({(V(130) * v_u), v_room});
        V v_yB = (v_top ? (v_bb[L"y0"_k] - v_gap) : (((v_bb[L"y1"_k] + v_gap) + v_hh) + (V(2) * v_r)));
        V v_xa = (v_bb[L"x0"_k] + v_r);
        V v_xb = maximum({(v_xa + V(1)), (v_bb[L"x1"_k] - v_r)});
        V v_hops = v_cl({round(((v_xb - v_xa) / (V(150) * v_u))), V(2), V(9)});
        V v_Th = (V(0.5) / (V(0.6) + (V(0.6) * v_env[L"fx"_k][L"motion"_k])));
        V v_e = v_ein({v_t, V(0.45), V(0), v_E[L"outCubic"_k]});
        V v_X = formula([=](Arguments args50) mutable -> V {
            V v_q = args50[0];
            return v_lerp({v_xa, v_xb, v_tri({(v_q / (V(2) * v_hops))})});
        });
        V v_ctx = v_env[L"ctx"_k];
        if(V(!v_top)){
            v_seg({v_env, v_lerp({((v_xa + v_xb) / V(2)), (v_xa - v_r), v_e}), v_yB, v_lerp({((v_xa + v_xb) / V(2)), (v_xb + v_r), v_e}), v_yB, v_SUB({v_env}), (V(1.6) * v_u), (V(0.8) * v_o), L"butt"_v});
        }
        for(V v_k = V(0); V(v_k < v_p[L"n"_k]); (v_k++)){
            verifyBudget();
            V v_ph = ((v_t / v_Th) + (v_k * (V(0.37) + ((V(2) * v_hops) / v_p[L"n"_k]))));
            V v_j = V(std::floor((v_ph).number()));
            V v_f = (v_ph - v_j);
            V v_c = minimum({v_f, (V(1) - v_f)});
            V v_s2 = (V(1) - (V(0.34) * V(std::exp((((-v_c) * V(20))).number()))));
            V v_x = v_X({v_ph});
            V v_y = (((v_yB - (v_r * v_s2)) - (((v_hh * V(4)) * v_f) * (V(1) - v_f))) - ((V(1) - v_e) * v_hh));
            V v_xl = v_X({v_j});
            V v_col = (V(v_k == V(0)) ? v_COL({v_env, v_p}) : (V(v_k == V(1)) ? v_ACC({v_env}) : v_sc[L"fg"_k]));
            v_seg({v_env, (v_xl - (v_r * (V(0.5) + (V(1.5) * v_f)))), v_yB, (v_xl + (v_r * (V(0.5) + (V(1.5) * v_f)))), v_yB, v_col, (V(2) * v_u), ((((V(1) - v_f) * V(0.7)) * v_e) * v_o), L"butt"_v});
            (v_ctx.at(L"globalAlpha"_k) = (v_cl({(v_e * V(1.5))}) * v_o));
            (v_ctx.at(L"fillStyle"_k) = v_col);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"ellipse"_k, {v_x, v_y, ((v_r * v_o) / v_s2), ((v_r * v_o) * v_s2), V(0), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"globalAlpha"_k) = V(1));
        }
        return {};
    })});
    v_D({L"xmFuse"_v, L"導火線"_v, L"Burning Fuse"_v, list({L"pop"_v, L"glitch"_v, L"emotional"_v}), V(0.9), L"sparks"_v, L"front"_v, formula([=](Arguments args51) mutable -> V {
        V v_env = args51[0];
        V v_bb = args51[1];
        V v_p = args51[2];
        V v_t = args51[3];
        V v_o = args51[4];
        V v_u = args51[5];
        V item52 = v_env;
        V v_W = item52[L"W"_k];
        V v_H = item52[L"H"_k];
        V v_sc = item52[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_gap = (V(24) * v_u);
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_vert = V(v_bh({v_bb}) > (v_bw({v_bb}) * V(1.25)));
        V v_A;
        V v_B;
        V v_nx = V(0);
        V v_ny = V(0);
        if(V(!v_vert)){
            V v_low = v_p[L"low"_k];
            if((v_low ? V((v_bb[L"y1"_k] + v_gap) > (v_H - v_m)) : V((v_bb[L"y0"_k] - v_gap) < v_m))){
                (v_low = V(!v_low));
            }
            V v_y = (v_low ? (v_bb[L"y1"_k] + v_gap) : (v_bb[L"y0"_k] - v_gap));
            (v_A = list({v_bb[L"x0"_k], v_y}));
            (v_B = list({v_bb[L"x1"_k], v_y}));
            (v_ny = (v_low ? V(1) : (-V(1))));
        }else{
            V v_rt = v_p[L"low"_k];
            if((v_rt ? V((v_bb[L"x1"_k] + v_gap) > (v_W - v_m)) : V((v_bb[L"x0"_k] - v_gap) < v_m))){
                (v_rt = V(!v_rt));
            }
            V v_x = (v_rt ? (v_bb[L"x1"_k] + v_gap) : (v_bb[L"x0"_k] - v_gap));
            (v_A = list({v_x, v_bb[L"y0"_k]}));
            (v_B = list({v_x, v_bb[L"y1"_k]}));
            (v_nx = (v_rt ? V(1) : (-V(1))));
        }
        if(V(!v_p[L"right"_k])){
            V v_q = v_A;
            (v_A = v_B);
            (v_B = v_q);
        }
        V v_L = V(std::hypot(((v_B[V(0)] - v_A[V(0)])).number(), ((v_B[V(1)] - v_A[V(1)])).number()));
        V v_n = v_cl({round((v_L / (V(12) * v_u))), V(8), V(120)});
        V v_pt = formula([=](Arguments args53) mutable -> V {
            V v_q = args53[0];
            V v_w = ((V(std::sin((((v_q * v_L) / (V(40) * v_u))).number())) * V(5)) * v_u);
            return list({(v_lerp({v_A[V(0)], v_B[V(0)], v_q}) + (v_nx * v_w)), (v_lerp({v_A[V(1)], v_B[V(1)], v_q}) + (v_ny * v_w))});
        });
        V v_e = v_ein({v_t, V(0.4), V(0), v_E[L"outCubic"_k]});
        V v_dur = ([&](V t)->V{return bool(t) ? t : V(2);})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"dur"_k] : t;})(v_env[L"cut"_k]));
        V v_q = (v_cl({((v_t - V(0.3)) / maximum({V(0.6), ((v_dur - ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"outDur"_k] : t;})(v_env[L"cut"_k]))) - V(1))}))}) * V(0.93));
        V v_acc = v_ACC({v_env});
        V v_pts = list({});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_v = v_lerp({v_q, maximum({v_q, v_e}), (v_i / v_n)});
            v_pts.invoke(L"push"_k, {v_pt({v_v})});
        }
        v_stroke({v_env, v_pts, v_sc[L"fg"_k], (V(3.2) * v_u), v_o});
        for(V v_i = V(0), v_k = V(std::floor(((v_q * v_n)).number())); V(v_i < v_k); (v_i += V(2))){
            verifyBudget();
            V v_a = v_pt({(v_i / v_n)});
            v_dot({v_env, v_a[V(0)], v_a[V(1)], (V(2) * v_u), v_SUB({v_env}), (V(0.5) * v_o)});
        }
        if(V(v_e > V(0.98))){
            v_ring({v_env, v_pt({V(1)})[V(0)], v_pt({V(1)})[V(1)], (V(5) * v_u), v_sc[L"fg"_k], (V(2) * v_u), v_o});
        }
        if(V(v_e <= v_q)){
            return V{};
        }
        V v_h = v_pt({v_q});
        for(V v_i = V(0); V(v_i < V(7)); (v_i++)){
            verifyBudget();
            V v_an = (v_R({v_s, v_env[L"step"_k], v_i, V(1)}) * v_TAU);
            V v_l = ((v_RR({V(13), V(38), v_s, v_env[L"step"_k], v_i, V(2)}) * v_u) * v_o);
            v_seg({v_env, (v_h[V(0)] + ((V(std::cos((v_an).number())) * V(5)) * v_u)), (v_h[V(1)] + ((V(std::sin((v_an).number())) * V(5)) * v_u)), (v_h[V(0)] + (V(std::cos((v_an).number())) * v_l)), (v_h[V(1)] + (V(std::sin((v_an).number())) * v_l)), ((v_i % V(3)) ? v_acc : v_sc[L"fg"_k]), (V(2.6) * v_u), v_o});
        }
        for(V v_i = V(0); V(v_i < V(6)); (v_i++)){
            verifyBudget();
            V v_ph = ((v_t * V(1.8)) + (v_i / V(6)));
            V v_a = (v_ph - V(std::floor((v_ph).number())));
            V v_an = (V(std::atan2((v_ny).number(), (v_nx).number())) + (v_RS({v_s, v_i, V(std::floor((v_ph).number())), V(3)}) * V(1.2)));
            v_dot({v_env, (v_h[V(0)] + (((V(std::cos((v_an).number())) * v_a) * V(60)) * v_u)), (v_h[V(1)] + (((V(std::sin((v_an).number())) * v_a) * V(60)) * v_u)), ((V(3) * v_u) * (V(1) - (v_a * V(0.5)))), v_acc, ((V(1) - v_a) * v_o)});
        }
        v_dot({v_env, v_h[V(0)], v_h[V(1)], ((V(6.5) * v_u) * v_o), v_acc, V(1)});
        return {};
    })});
    v_D({L"xmMagnet"_v, L"吸いつく粒"_v, L"Magnet Dust"_v, list({L"graphic"_v, L"glitch"_v, L"emotional"_v}), V(1), L"dots"_v, L"front"_v, formula([=](Arguments args54) mutable -> V {
        V v_env = args54[0];
        V v_bb = args54[1];
        V v_p = args54[2];
        V v_t = args54[3];
        V v_o = args54[4];
        V v_u = args54[5];
        V item55 = v_env;
        V v_W = item55[L"W"_k];
        V v_H = item55[L"H"_k];
        V v_sc = item55[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_f = v_frame({v_env, v_bb, v_PAD({v_bb, v_u})});
        V v_N = (V(34) + (v_p[L"n"_k] * V(14)));
        V v_Lp = (V(2) * (v_f[L"w"_k] + v_f[L"h"_k]));
        V v_mn = minimum({v_W, v_H});
        V v_per = formula([=](Arguments args56) mutable -> V {
            V v_d = args56[0];
            (v_d = v_mod({v_d, v_Lp}));
            if(V(v_d < v_f[L"w"_k])){
                return list({(v_f[L"x0"_k] + v_d), v_f[L"y0"_k], V(0), (-V(1))});
            }
            (v_d -= v_f[L"w"_k]);
            if(V(v_d < v_f[L"h"_k])){
                return list({v_f[L"x1"_k], (v_f[L"y0"_k] + v_d), V(1), V(0)});
            }
            (v_d -= v_f[L"h"_k]);
            if(V(v_d < v_f[L"w"_k])){
                return list({(v_f[L"x1"_k] - v_d), v_f[L"y1"_k], V(0), V(1)});
            }
            (v_d -= v_f[L"w"_k]);
            return list({v_f[L"x0"_k], (v_f[L"y1"_k] - v_d), (-V(1)), V(0)});
        });
        V v_out = v_E[L"inCubic"_k]({([&](V t)->V{return bool(t) ? t : V(0);})(v_env[L"pOut"_k])});
        V v_acc = v_ACC({v_env});
        V v_dr = ((((v_t * V(12)) * v_u) * v_SP({v_env})) * (v_p[L"right"_k] ? V(1) : (-V(1))));
        for(V v_i = V(0); V(v_i < v_N); (v_i++)){
            verifyBudget();
            V v_a = v_per({((((v_i + (v_R({v_s, v_i, V(1)}) * V(0.6))) / v_N) * v_Lp) + v_dr)});
            V v_q = v_E[L"outCubic"_k]({v_cl({((v_t - (v_R({v_s, v_i, V(2)}) * V(0.45))) / V(0.6))})});
            V v_k = ((V(1) - v_q) + (v_out * V(1.2)));
            V v_dist = ((v_RR({V(0.16), V(0.5), v_s, v_i, V(3)}) * v_mn) * v_k);
            V v_tg = ((v_RS({v_s, v_i, V(4)}) * v_dist) * V(0.5));
            V v_wob = (((V(std::sin((((v_t * V(3)) + (v_i * V(1.7)))).number())) * V(2.5)) * v_u) * v_q);
            V v_x = ((v_a[V(0)] + (v_a[V(2)] * (v_dist + v_wob))) - (v_a[V(3)] * v_tg));
            V v_y = ((v_a[V(1)] + (v_a[V(3)] * (v_dist + v_wob))) + (v_a[V(2)] * v_tg));
            V v_al = (v_cl({(v_q * V(3))}) * (V(1) - v_out));
            V v_big = V((v_i % V(5)) == V(0));
            if(V(v_k > V(0.02))){
                v_seg({v_env, v_x, v_y, ((v_x + ((v_a[V(2)] * v_dist) * V(0.22))) - ((v_a[V(3)] * v_tg) * V(0.22))), ((v_y + ((v_a[V(3)] * v_dist) * V(0.22))) + ((v_a[V(2)] * v_tg) * V(0.22))), v_sc[L"fg"_k], (V(1.2) * v_u), (V(0.4) * v_al)});
            }
            v_dot({v_env, v_x, v_y, ((v_big ? V(5.5) : V(3.4)) * v_u), (v_big ? v_acc : v_sc[L"fg"_k]), (v_al * V(0.95))});
        }
        return {};
    })});
    v_D({L"xmPendulum"_v, L"振り子の波"_v, L"Pendulum Wave"_v, list({L"calm"_v, L"graphic"_v, L"emotional"_v}), V(1), L"dots"_v, L"front"_v, formula([=](Arguments args57) mutable -> V {
        V v_env = args57[0];
        V v_bb = args57[1];
        V v_p = args57[2];
        V v_t = args57[3];
        V v_o = args57[4];
        V v_u = args57[5];
        V item58 = v_env;
        V v_W = item58[L"W"_k];
        V v_H = item58[L"H"_k];
        V v_sc = item58[L"sc"_k];
        V v_gap = (V(16) * v_u);
        V v_rb = (V(8.5) * v_u);
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_dn = ((((v_H - v_m) - v_bb[L"y1"_k]) - v_gap) - (v_rb * V(2)));
        V v_up = (((v_bb[L"y0"_k] - v_gap) - (v_rb * V(2))) - v_m);
        V v_low = v_p[L"low"_k];
        if(V((v_low ? v_dn : v_up) < (V(64) * v_u))){
            (v_low = V(!v_low));
        }
        V v_room = (v_low ? v_dn : v_up);
        if(V(v_room < (V(40) * v_u))){
            return V{};
        }
        V v_Lmax = minimum({((v_p[L"big"_k] ? V(200) : V(150)) * v_u), v_room});
        V v_py = (v_low ? (v_bb[L"y1"_k] + v_gap) : (((v_bb[L"y0"_k] - v_gap) - (v_rb * V(2))) - v_Lmax));
        V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
        V v_wid = minimum({maximum({v_bw({v_bb}), (V(280) * v_u)}), (v_W - (v_m * V(4)))});
        V v_xa = v_cl({(v_cx - (v_wid / V(2))), (v_m * V(2)), ((v_W - (v_m * V(2))) - v_wid)});
        V v_xb = (v_xa + v_wid);
        V v_N = v_cl({round((v_wid / (V(46) * v_u))), V(5), V(17)});
        V v_k0 = V(8);
        V v_Tc = (V(16) / v_SP({v_env}));
        V v_e = v_ein({v_t, V(0.5), V(0), v_E[L"outCubic"_k]});
        V v_acc = v_ACC({v_env});
        v_seg({v_env, v_lerp({((v_xa + v_xb) / V(2)), v_xa, v_e}), v_py, v_lerp({((v_xa + v_xb) / V(2)), v_xb, v_e}), v_py, v_sc[L"fg"_k], (V(2.2) * v_u), v_o, L"butt"_v});
        for(V v_i = V(0); V(v_i < v_N); (v_i++)){
            verifyBudget();
            V v_x = v_lerp({v_xa, v_xb, ((v_i + V(0.5)) / v_N)});
            V v_fq = (v_k0 + ((v_i * V(8)) / v_N));
            V v_L = (((v_Lmax * V(std::pow(((v_k0 / v_fq)).number(), (V(2)).number()))) * v_e) * v_o);
            V v_an = ((V(24) * v_DEG) * V(std::cos(((((v_TAU * v_fq) * v_t) / v_Tc)).number())));
            V v_bx = (v_x + (V(std::sin((v_an).number())) * v_L));
            V v_by = (v_py + (V(std::cos((v_an).number())) * v_L));
            v_seg({v_env, v_x, v_py, v_bx, v_by, v_SUB({v_env}), (V(1.6) * v_u), (V(0.85) * v_o)});
            v_dot({v_env, v_bx, v_by, (v_rb * v_cl({(v_e * V(1.4))})), (V((v_i % V(4)) == V(0)) ? v_acc : v_sc[L"fg"_k]), v_o});
        }
        return {};
    })});
    v_D({L"xmFountain"_v, L"粒の噴水"_v, L"Particle Fountain"_v, list({L"pop"_v, L"emotional"_v}), V(0.9), L"sparks"_v, L"front"_v, formula([=](Arguments args59) mutable -> V {
        V v_env = args59[0];
        V v_bb = args59[1];
        V v_p = args59[2];
        V v_t = args59[3];
        V v_o = args59[4];
        V v_u = args59[5];
        V item60 = v_env;
        V v_W = item60[L"W"_k];
        V v_H = item60[L"H"_k];
        V v_sc = item60[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_M = (V(36) + (v_p[L"n"_k] * V(12)));
        V v_Tl = (V(1.25) / v_SP({v_env}));
        V v_Tf = (v_Tl * V(0.94));
        V v_acc = v_ACC({v_env});
        V v_a2 = v_ACC2({v_env});
        V v_ems = (v_p[L"corner"_k] ? list({V(0.12), V(0.88)}) : list({(v_p[L"right"_k] ? V(0.86) : V(0.14))}));
        for(V v_k = V(0); V(v_k < v_ems[L"length"_k]); (v_k++)){
            verifyBudget();
            for(V v_i = V(0); V(v_i < v_M); (v_i++)){
                verifyBudget();
                V v_ph = ((v_t / v_Tl) + ((v_i + v_R({v_s, v_i, v_k, V(9)})) / v_M));
                V v_j = V(std::floor((v_ph).number()));
                V v_a = ((v_ph - v_j) * v_Tl);
                if(([&](V t)->V{return bool(t) ? t : V(v_a > v_Tf);})(V((v_t - v_a) < V(0)))){
                    continue;
                }
                V v_h = (v_H * v_RR({V(0.22), V(0.5), v_s, v_i, v_j, (v_k + V(1))}));
                V v_v = ((V(4) * v_h) / v_Tf);
                V v_g = ((V(2) * v_v) / v_Tf);
                V v_x = ((v_W * v_ems[v_k]) + (((v_RS({v_s, v_i, v_j, (v_k + V(4))}) * minimum({v_W, v_H})) * V(0.11)) * v_a));
                V v_y = (((v_H + (V(6) * v_u)) - (v_v * v_a)) + (((v_g * v_a) * v_a) / V(2)));
                V v_al = ((v_keepOut({v_x, v_y, v_bb, (V(40) * v_u)}) * v_o) * v_cl({(v_a * V(8))}));
                v_dot({v_env, v_x, v_y, ((v_RR({V(5.5), V(10), v_s, v_i, (v_k + V(7))}) * v_u) * (V(1) - ((V(0.45) * v_a) / v_Tf))), (V((v_i % V(3)) == V(0)) ? v_acc : (V((v_i % V(5)) == V(0)) ? v_a2 : v_sc[L"fg"_k])), v_al});
            }
        }
        return {};
    })});
    v_D({L"xmDominoes"_v, L"ドミノ倒し"_v, L"Dominoes"_v, list({L"pop"_v, L"graphic"_v, L"editorial"_v}), V(1), L"bars"_v, L"front"_v, formula([=](Arguments args61) mutable -> V {
        V v_env = args61[0];
        V v_bb = args61[1];
        V v_p = args61[2];
        V v_t = args61[3];
        V v_o = args61[4];
        V v_u = args61[5];
        V item62 = v_env;
        V v_W = item62[L"W"_k];
        V v_H = item62[L"H"_k];
        V v_sc = item62[L"sc"_k];
        V v_gap = (V(14) * v_u);
        V v_h = ((v_p[L"big"_k] ? V(68) : V(52)) * v_u);
        V v_w = (V(8.5) * v_u);
        V v_m = (v_MG({v_env}) * V(0.4));
        V v_ctx = v_env[L"ctx"_k];
        V v_dn = ((((v_H - v_m) - v_bb[L"y1"_k]) - v_gap) - v_h);
        V v_up = (((v_bb[L"y0"_k] - v_gap) - v_h) - v_m);
        V v_low = v_p[L"low"_k];
        if(V((v_low ? v_dn : v_up) < V(0))){
            (v_low = V(!v_low));
        }
        if(V((v_low ? v_dn : v_up) < V(0))){
            return V{};
        }
        V v_yb = (v_low ? ((v_bb[L"y1"_k] + v_gap) + v_h) : (v_bb[L"y0"_k] - v_gap));
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_xa = (v_bb[L"x0"_k] + v_w);
        V v_xb = (v_bb[L"x1"_k] - v_w);
        if(V((v_xb - v_xa) < (V(220) * v_u))){
            V v_c = v_cl({((v_xa + v_xb) / V(2)), (v_m + (V(110) * v_u)), ((v_W - v_m) - (V(110) * v_u))});
            (v_xa = (v_c - (V(110) * v_u)));
            (v_xb = (v_c + (V(110) * v_u)));
        }
        V v_lenAll = ((v_xb - v_xa) - (v_h * V(0.9)));
        V v_N = v_cl({(V(std::ceil(((v_lenAll / (v_h * V(0.66)))).number())) + V(1)), V(4), V(40)});
        V v_pitch = (v_lenAll / (v_N - V(1)));
        V v_thMax = minimum({(V(std::acos((v_cl({(v_w / v_pitch), V(0), V(1)})).number())) * V(0.985)), (V(86) * v_DEG)});
        V v_rate = (V(15) * v_SP({v_env}));
        V v_Tf = ((v_N + V(3)) / v_rate);
        V v_T = ((V(2) * v_Tf) + V(1.3));
        V v_tc = (V(v_t > V(0.5)) ? v_mod({(v_t - V(0.5)), v_T}) : (-V(1)));
        V v_wf = (v_tc * v_rate);
        V v_wr = (((v_tc - v_Tf) - V(0.7)) * v_rate);
        v_seg({v_env, v_lerp({((v_xa + v_xb) / V(2)), v_xa, v_ein({v_t, V(0.4)})}), v_yb, v_lerp({((v_xa + v_xb) / V(2)), v_xb, v_ein({v_t, V(0.4)})}), v_yb, v_SUB({v_env}), (V(1.4) * v_u), (V(0.7) * v_o), L"butt"_v});
        for(V v_i = V(0); V(v_i < v_N); (v_i++)){
            verifyBudget();
            V v_he = ((v_h * v_ein({v_t, V(0.3), (v_i * V(0.012)), v_E[L"outBack"_k]})) * v_o);
            if(V(v_he <= V(0.5))){
                continue;
            }
            V v_an = (V(v_tc < V(0)) ? V(0) : (((V(v_i == (v_N - V(1))) ? (V(90) * v_DEG) : v_thMax) * v_E[L"inQuad"_k]({v_cl({((v_wf - v_i) / V(2.2))})})) * (V(1) - root[L"smooth"_k]({V(0), V(2.2), (v_wr - ((v_N - V(1)) - v_i))}))));
            V v_x = (V(v_dir > V(0)) ? (v_xa + (v_i * v_pitch)) : (v_xb - (v_i * v_pitch)));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_x + ((v_dir * v_w) / V(2))), v_yb});
            v_ctx.invoke(L"rotate"_k, {(v_dir * v_an)});
            (v_ctx.at(L"globalAlpha"_k) = v_o);
            (v_ctx.at(L"fillStyle"_k) = (V(v_i == V(0)) ? v_ACC({v_env}) : v_sc[L"fg"_k]));
            v_ctx.invoke(L"fillRect"_k, {(V(v_dir > V(0)) ? (-v_w) : V(0)), (-v_he), v_w, v_he});
            v_ctx.invoke(L"restore"_k);
        }
        return {};
    })});
    v_D({L"xmPong"_v, L"ピンポン"_v, L"Pong Rally"_v, list({L"pop"_v, L"glitch"_v, L"graphic"_v}), V(0.6), L"dots"_v, L"front"_v, formula([=](Arguments args63) mutable -> V {
        V v_env = args63[0];
        V v_bb = args63[1];
        V v_p = args63[2];
        V v_t = args63[3];
        V v_o = args63[4];
        V v_u = args63[5];
        V item64 = v_env;
        V v_W = item64[L"W"_k];
        V v_sc = item64[L"sc"_k];
        V v_m = v_MG({v_env});
        V v_hB = ((v_p[L"big"_k] ? V(210) : V(160)) * v_u);
        V v_bd = v_band({v_env, v_bb, v_hB, v_p[L"low"_k], (V(20) * v_u), V(false)});
        if(V(!v_bd)){
            return V{};
        }
        V v_e = v_ein({v_t, V(0.45)});
        V v_xa = (v_m * V(1.2));
        V v_xb = (v_W - (v_m * V(1.2)));
        V v_pw = (V(13) * v_u);
        V v_ph = (V(66) * v_u);
        V v_bs = (V(11) * v_u);
        V v_sp = v_SP({v_env});
        V v_acc = v_ACC({v_env});
        V v_y0 = (v_bd[L"y"_k] + v_bs);
        V v_y1 = ((v_bd[L"y"_k] + v_bd[L"h"_k]) - v_bs);
        V v_mid = ((v_y0 + v_y1) / V(2));
        V v_ball = formula([=](Arguments args65) mutable -> V {
            V v_tt = args65[0];
            V v_k = v_tri({(((v_tt * v_sp) / V(2.3)) + v_p[L"r"_k])});
            return list({v_lerp({((v_xa + v_pw) + v_bs), ((v_xb - v_pw) - v_bs), v_k}), v_lerp({v_y0, v_y1, v_tri({(((v_tt * v_sp) / V(1.37)) + (v_p[L"r"_k] * V(3)))})}), v_k});
        });
        V v_b = v_ball({v_t});
        V v_yl = v_cl({v_lerp({v_b[V(1)], v_mid, (v_b[V(2)] * V(0.85))}), ((v_y0 + (v_ph / V(2))) - v_bs), ((v_y1 - (v_ph / V(2))) + v_bs)});
        V v_yr = v_cl({v_lerp({v_mid, v_b[V(1)], (V(0.15) + (v_b[V(2)] * V(0.85)))}), ((v_y0 + (v_ph / V(2))) - v_bs), ((v_y1 - (v_ph / V(2))) + v_bs)});
        V v_off = ((((V(1) - v_e) * V(120)) * v_u) + (((V(1) - v_o) * V(120)) * v_u));
        v_box({v_env, (v_xa - v_off), (v_yl - (v_ph / V(2))), v_pw, v_ph, (V(v_b[V(2)] < V(0.05)) ? v_acc : v_sc[L"fg"_k]), v_o});
        v_box({v_env, ((v_xb - v_pw) + v_off), (v_yr - (v_ph / V(2))), v_pw, v_ph, (V(v_b[V(2)] > V(0.95)) ? v_acc : v_sc[L"fg"_k]), v_o});
        for(V v_y = (v_bd[L"y"_k] + (V(4) * v_u)); V(v_y < ((v_bd[L"y"_k] + v_bd[L"h"_k]) - (V(8) * v_u))); (v_y += (V(22) * v_u))){
            verifyBudget();
            v_box({v_env, ((v_W / V(2)) - (V(2) * v_u)), v_y, (V(4) * v_u), ((V(11) * v_u) * v_e), v_SUB({v_env}), (V(0.55) * v_o)});
        }
        for(V v_k = V(4); V(v_k >= V(0)); (v_k--)){
            verifyBudget();
            V v_q = v_ball({(v_t - (v_k * V(0.035)))});
            v_sq({v_env, v_q[V(0)], v_q[V(1)], (v_bs * (V(1) - (v_k * V(0.12)))), V(0), (v_k ? v_sc[L"fg"_k] : v_COL({v_env, v_p})), (((v_k ? (V(0.4) - (v_k * V(0.08))) : V(1)) * v_cl({(v_e * V(1.2))})) * v_o)});
        }
        return {};
    })});
    v_D({L"xmConveyor"_v, L"ベルト運搬"_v, L"Conveyor Belt"_v, list({L"pop"_v, L"graphic"_v}), V(0.7), L"shapes"_v, L"front"_v, formula([=](Arguments args66) mutable -> V {
        V v_env = args66[0];
        V v_bb = args66[1];
        V v_p = args66[2];
        V v_t = args66[3];
        V v_o = args66[4];
        V v_u = args66[5];
        V item67 = v_env;
        V v_W = item67[L"W"_k];
        V v_sc = item67[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_m = v_MG({v_env});
        V v_bd = v_band({v_env, v_bb, (V(140) * v_u), v_p[L"low"_k], (V(14) * v_u)});
        if(V(!v_bd)){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        V v_e = v_ein({v_t, V(0.45), V(0), v_E[L"outCubic"_k]});
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_sz = (V(17) * v_u);
        V v_v = ((V(90) * v_u) * v_SP({v_env}));
        V v_spc = (V(120) * v_u);
        V v_xa = maximum({v_m, (v_bb[L"x0"_k] - (V(30) * v_u))});
        V v_xb = minimum({(v_W - v_m), (v_bb[L"x1"_k] + (V(30) * v_u))});
        if(V((v_xb - v_xa) < (V(340) * v_u))){
            V v_c = v_cl({((v_xa + v_xb) / V(2)), (v_m + (V(170) * v_u)), ((v_W - v_m) - (V(170) * v_u))});
            (v_xa = (v_c - (V(170) * v_u)));
            (v_xb = (v_c + (V(170) * v_u)));
        }
        (v_xb -= ((V(50) * v_u) * (V(v_dir > V(0)) ? V(1) : V(0))));
        (v_xa += ((V(50) * v_u) * (V(v_dir > V(0)) ? V(0) : V(1))));
        V v_len = (v_xb - v_xa);
        V v_yT = (v_bd[L"y"_k] + (V(58) * v_u));
        V v_bt = (V(16) * v_u);
        V v_cx = ((v_xa + v_xb) / V(2));
        V v_X0 = v_lerp({v_cx, v_xa, v_e});
        V v_X1 = v_lerp({v_cx, v_xb, v_e});
        (v_ctx.at(L"globalAlpha"_k) = v_o);
        (v_ctx.at(L"strokeStyle"_k) = v_sc[L"fg"_k]);
        (v_ctx.at(L"lineWidth"_k) = (V(2.6) * v_u));
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {v_X0, v_yT});
        v_ctx.invoke(L"lineTo"_k, {v_X1, v_yT});
        v_ctx.invoke(L"arc"_k, {v_X1, (v_yT + (v_bt / V(2))), (v_bt / V(2)), ((-V(90)) * v_DEG), (V(90) * v_DEG)});
        v_ctx.invoke(L"lineTo"_k, {v_X0, (v_yT + v_bt)});
        v_ctx.invoke(L"arc"_k, {v_X0, (v_yT + (v_bt / V(2))), (v_bt / V(2)), (V(90) * v_DEG), (V(270) * v_DEG)});
        v_ctx.invoke(L"stroke"_k);
        v_ctx.invoke(L"setLineDash"_k, {list({(V(5) * v_u), (V(15) * v_u)})});
        (v_ctx.at(L"lineDashOffset"_k) = (((-v_dir) * v_t) * v_v));
        (v_ctx.at(L"lineWidth"_k) = (V(3) * v_u));
        (v_ctx.at(L"strokeStyle"_k) = v_SUB({v_env}));
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {v_X0, (v_yT + (v_bt / V(2)))});
        v_ctx.invoke(L"lineTo"_k, {v_X1, (v_yT + (v_bt / V(2)))});
        v_ctx.invoke(L"stroke"_k);
        v_ctx.invoke(L"setLineDash"_k, {list({})});
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        V v_cnt = (V(std::ceil(((v_len / v_spc)).number())) + V(1));
        V v_loop = (v_cnt * v_spc);
        V v_cols = list({v_sc[L"fg"_k], v_ACC({v_env}), v_ACC2({v_env})});
        for(V v_i = V(0); V(v_i < v_cnt); (v_i++)){
            verifyBudget();
            V v_raw = ((v_i * v_spc) + (v_t * v_v));
            V v_d = v_mod({v_raw, v_loop});
            V v_id = (v_i + (V(std::floor(((v_raw / v_loop)).number())) * v_cnt));
            V v_over = (v_d - v_len);
            V v_x = ((V(v_dir > V(0)) ? v_xa : v_xb) + (v_dir * minimum({v_d, v_len})));
            V v_y = ((v_yT - v_sz) - (V(2) * v_u));
            V v_rot = V(0);
            V v_a = v_cl({(v_d / (V(26) * v_u))});
            V v_sc2 = (v_E[L"outBack"_k]({v_cl({(v_d / (V(30) * v_u))})}) * v_ein({v_t, V(0.3), (V(0.1) + ((v_i % V(5)) * V(0.05))), v_E[L"outBack"_k]}));
            if(V(v_over > V(0))){
                V v_tt = (v_over / v_v);
                (v_x += ((v_dir * v_over) * V(0.75)));
                (v_y += minimum({(((v_tt * v_tt) * V(900)) * v_u), (V(60) * v_u)}));
                (v_rot = ((v_dir * v_tt) * V(5)));
                (v_a = (V(1) - v_cl({(v_over / (v_spc * V(0.55)))})));
            }
            V v_ty = V(std::floor(((v_R({v_s, v_id, V(1)}) * V(3))).number()));
            V v_c = v_cols[V(std::floor(((v_R({v_s, v_id, V(2)}) * V(3))).number()))];
            V v_r = (v_sz * v_sc2);
            if(V(v_ty == V(0))){
                v_dot({v_env, v_x, v_y, v_r, v_c, ((v_a * v_o) * v_e)});
            }else{
                if(V(v_ty == V(1))){
                    v_sq({v_env, v_x, v_y, (v_r * V(0.9)), v_rot, v_c, ((v_a * v_o) * v_e)});
                }else{
                    V v_q = list({});
                    for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                        verifyBudget();
                        V v_an = ((v_rot - (V(90) * v_DEG)) + ((v_k * v_TAU) / V(3)));
                        v_q.invoke(L"push"_k, {list({(v_x + ((V(std::cos((v_an).number())) * v_r) * V(1.2))), ((v_y + (v_r * V(0.2))) + ((V(std::sin((v_an).number())) * v_r) * V(1.2)))})});
                    }
                    v_fillPoly({v_env, v_q, v_c, ((v_a * v_o) * v_e)});
                }
            }
        }
        return {};
    })});
    v_D({L"xmStairs"_v, L"階段ブロック"_v, L"Step Blocks"_v, list({L"pop"_v, L"graphic"_v}), V(1), L"bars"_v, L"front"_v, formula([=](Arguments args68) mutable -> V {
        V v_env = args68[0];
        V v_bb = args68[1];
        V v_p = args68[2];
        V v_t = args68[3];
        V v_o = args68[4];
        V v_u = args68[5];
        V item69 = v_env;
        V v_W = item69[L"W"_k];
        V v_H = item69[L"H"_k];
        V v_sc = item69[L"sc"_k];
        V v_b = ((v_p[L"big"_k] ? V(56) : V(44)) * v_u);
        V v_S = (V(4) + v_p[L"n"_k]);
        V v_g = (V(3) * v_u);
        V v_sx = (v_p[L"right"_k] ? (-V(1)) : V(1));
        V v_sy = (v_p[L"low"_k] ? (-V(1)) : V(1));
        V v_X0 = (v_p[L"right"_k] ? v_W : V(0));
        V v_Y0 = (v_p[L"low"_k] ? v_H : V(0));
        V v_out = (V(1) - v_o);
        V v_acc = v_ACC({v_env});
        V v_cellX = formula([=](Arguments args70) mutable -> V {
            V v_j = args70[0];
            return (V(v_sx > V(0)) ? (v_X0 + (v_j * v_b)) : (v_X0 - ((v_j + V(1)) * v_b)));
        });
        V v_cellY = formula([=](Arguments args71) mutable -> V {
            V v_i = args71[0];
            return (V(v_sy > V(0)) ? (v_Y0 + (v_i * v_b)) : (v_Y0 - ((v_i + V(1)) * v_b)));
        });
        V v_idx = V(0);
        for(V v_i = V(0); V(v_i < v_S); (v_i++)){
            verifyBudget();
            for(V v_j = V(0); V(v_j < (v_S - v_i)); ((v_j++), (v_idx++))){
                verifyBudget();
                V v_q = v_cl({((v_t - (v_idx * V(0.022))) / V(0.34))});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_x = v_cellX({v_j});
                V v_y = ((v_cellY({v_i}) + (((v_sy * (V(1) - v_E[L"outCubic"_k]({v_q}))) * v_b) * V(3))) - (((v_sy * v_out) * v_b) * (v_S + V(1))));
                if(v_hit({v_x, v_y, (v_x + v_b), (v_y + v_b), v_bb, (V(8) * v_u)})){
                    continue;
                }
                v_box({v_env, (v_x + (v_g / V(2))), (v_y + (v_g / V(2))), (v_b - v_g), (v_b - v_g), (V(v_i == ((v_S - V(1)) - v_j)) ? v_acc : v_sc[L"fg"_k]), (v_cl({(v_q * V(2))}) * (V(v_i == ((v_S - V(1)) - v_j)) ? V(1) : V(0.86)))});
            }
        }
        V v_ph = (((v_t - V(0.5)) - ((v_S * v_S) * V(0.018))) / (V(0.34) / v_SP({v_env})));
        if(V(v_ph < V(0))){
            return V{};
        }
        V v_jj = (V(std::floor((v_ph).number())) % (v_S + V(1)));
        V v_f = (v_ph - V(std::floor((v_ph).number())));
        V v_r = (V(9.5) * v_u);
        if(V(v_jj >= (v_S - V(1)))){
            return V{};
        }
        V v_ja = ((v_S - V(1)) - v_jj);
        V v_jb = (v_ja - V(1));
        V v_top = formula([=](Arguments args72) mutable -> V {
            V v_j = args72[0];
            return (v_Y0 + (v_sy * ((((v_S - v_j) * v_b) + v_r) + (V(2) * v_u))));
        });
        V v_cxs = formula([=](Arguments args73) mutable -> V {
            V v_j = args73[0];
            return (v_X0 + ((v_sx * (v_j + V(0.5))) * v_b));
        });
        V v_x = v_lerp({v_cxs({v_ja}), v_cxs({v_jb}), v_f});
        V v_y = (v_lerp({v_top({v_ja}), v_top({v_jb}), v_f}) + (((((v_sy * V(4)) * v_f) * (V(1) - v_f)) * v_b) * V(0.7)));
        if(V(v_keepOut({v_x, v_y, v_bb, (V(10) * v_u)}) > V(0.5))){
            v_dot({v_env, v_x, v_y, v_r, v_sc[L"fg"_k], v_o});
        }
        return {};
    })});
    v_D({L"xmIsoCubes"_v, L"積む立方体"_v, L"Iso Cubes"_v, list({L"graphic"_v, L"pop"_v, L"editorial"_v}), V(1), L"shapes"_v, L"front"_v, formula([=](Arguments args74) mutable -> V {
        V v_env = args74[0];
        V v_bb = args74[1];
        V v_p = args74[2];
        V v_t = args74[3];
        V v_o = args74[4];
        V v_u = args74[5];
        V item75 = v_env;
        V v_sc = item75[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_a = ((v_p[L"big"_k] ? V(46) : V(36)) * v_u);
        V v_sp = v_spot({v_env, v_bb, (v_a * V(5.4)), (v_a * V(6.2)), v_p, (V(14) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_ox = v_sp[L"cx"_k];
        V v_oy = (v_sp[L"y"_k] + (v_a * V(3.6)));
        V v_kx = (v_a * V(0.866));
        V v_acc = v_ACC({v_env});
        V v_cL = root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.55)});
        V v_cR = root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.28)});
        for(V v_x = V(0); V(v_x < V(3)); (v_x++)){
            verifyBudget();
            for(V v_y = V(0); V(v_y < V(3)); (v_y++)){
                verifyBudget();
                V v_hgt = (V((v_x + v_y) == V(0)) ? V(3) : v_cl({(((V(3) - v_x) - v_y) + V(std::floor(((v_R({v_s, v_x, v_y, V(1)}) * V(2.3))).number()))), V(0), V(3)}));
                for(V v_z = V(0); V(v_z < v_hgt); (v_z++)){
                    verifyBudget();
                    V v_q = v_cl({((v_t - ((v_z + ((v_x + v_y) * V(0.3))) * V(0.2))) / V(0.36))});
                    if(V(v_q <= V(0))){
                        continue;
                    }
                    V v_cx = (v_ox + ((v_x - v_y) * v_kx));
                    V v_cy = (((((v_oy + (((v_x + v_y) * v_a) / V(2))) - (v_z * v_a)) - v_a) - (((V(1) - v_E[L"outCubic"_k]({v_q})) * v_a) * V(2.5))) - (((V(1) - v_o) * v_a) * V(1.5)));
                    V v_al = (v_cl({(v_q * V(2.5))}) * v_o);
                    v_fillPoly({v_env, list({list({(v_cx - v_kx), v_cy}), list({v_cx, (v_cy + (v_a / V(2)))}), list({v_cx, (v_cy + (v_a * V(1.5)))}), list({(v_cx - v_kx), (v_cy + v_a)})}), v_cL, v_al});
                    v_fillPoly({v_env, list({list({(v_cx + v_kx), v_cy}), list({v_cx, (v_cy + (v_a / V(2)))}), list({v_cx, (v_cy + (v_a * V(1.5)))}), list({(v_cx + v_kx), (v_cy + v_a)})}), v_cR, v_al});
                    v_fillPoly({v_env, list({list({v_cx, (v_cy - (v_a / V(2)))}), list({(v_cx + v_kx), v_cy}), list({v_cx, (v_cy + (v_a / V(2)))}), list({(v_cx - v_kx), v_cy})}), (([&](V t)->V{return bool(t) ? V(v_R({v_s, v_x, v_y, V(2)}) < V(0.3)) : t;})(V(v_z == (v_hgt - V(1)))) ? v_acc : v_sc[L"fg"_k]), v_al});
                }
            }
        }
        return {};
    })});
    v_D({L"xmSlide"_v, L"スライドパズル"_v, L"Sliding Tiles"_v, list({L"graphic"_v, L"pop"_v, L"glitch"_v}), V(0.8), L"shapes"_v, L"front"_v, formula([=](Arguments args76) mutable -> V {
        V v_env = args76[0];
        V v_bb = args76[1];
        V v_p = args76[2];
        V v_t = args76[3];
        V v_o = args76[4];
        V v_u = args76[5];
        V item77 = v_env;
        V v_sc = item77[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_ts = ((v_p[L"big"_k] ? V(60) : V(46)) * v_u);
        V v_g = (V(7) * v_u);
        V v_wd = ((v_ts * V(3)) + (v_g * V(2)));
        V v_sp = v_spot({v_env, v_bb, v_wd, v_wd, v_p, (V(16) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_grid = list({V(0), V(1), V(2), V(3), V(4), V(5), V(6), V(7), (-V(1))});
        V v_stepT = (V(0.48) / v_SP({v_env}));
        V v_ph = maximum({V(0), ((v_t - V(0.55)) / v_stepT)});
        V v_m = minimum({V(std::floor((v_ph).number())), V(400)});
        V v_hole = V(8);
        V v_prev = (-V(1));
        V v_mvFrom = (-V(1));
        V v_next = formula([=,&v_hole,&v_prev](Arguments args78) mutable -> V {
            V v_q = args78[0];
            V v_c = list({});
            V v_hx = (v_hole % V(3));
            V v_hy = ((v_hole / V(3)) | V(0));
            if(V(v_hx > V(0))){
                v_c.invoke(L"push"_k, {(v_hole - V(1))});
            }
            if(V(v_hx < V(2))){
                v_c.invoke(L"push"_k, {(v_hole + V(1))});
            }
            if(V(v_hy > V(0))){
                v_c.invoke(L"push"_k, {(v_hole - V(3))});
            }
            if(V(v_hy < V(2))){
                v_c.invoke(L"push"_k, {(v_hole + V(3))});
            }
            V v_d = v_c.invoke(L"filter"_k, {formula([&](Arguments args79) mutable -> V {
                V v_k = args79[0];
                return V(v_k != v_prev);
            })});
            return v_d[(root[L"h"_k]({v_s, v_q, V(7)}) % v_d[L"length"_k])];
        });
        for(V v_q = V(0); V(v_q <= v_m); (v_q++)){
            verifyBudget();
            V v_k = v_next({v_q});
            if(V(v_q == v_m)){
                (v_mvFrom = v_k);
                break;
            }
            (v_grid.at(v_hole) = v_grid[v_k]);
            (v_grid.at(v_k) = (-V(1)));
            (v_prev = v_hole);
            (v_hole = v_k);
        }
        V v_f = (V(v_t < V(0.55)) ? V(0) : v_E[L"inOutCubic"_k]({v_cl({((v_ph - v_m) / V(0.62))})}));
        V v_acc = v_ACC({v_env});
        for(V v_c = V(0); V(v_c < V(9)); (v_c++)){
            verifyBudget();
            V v_id = v_grid[v_c];
            if(V(v_id < V(0))){
                continue;
            }
            V v_dst = (V(v_c == v_mvFrom) ? v_hole : v_c);
            V v_e = (v_ein({v_t, V(0.3), (v_id * V(0.035)), v_E[L"outBack"_k]}) * v_o);
            V v_x = ((v_sp[L"x"_k] + (v_lerp({(v_c % V(3)), (v_dst % V(3)), (V(v_c == v_mvFrom) ? v_f : V(0))}) * (v_ts + v_g))) + (v_ts / V(2)));
            V v_y = ((v_sp[L"y"_k] + (v_lerp({((v_c / V(3)) | V(0)), ((v_dst / V(3)) | V(0)), (V(v_c == v_mvFrom) ? v_f : V(0))}) * (v_ts + v_g))) + (v_ts / V(2)));
            v_env.invoke(L"rrect"_k, {(v_x - ((v_ts / V(2)) * v_e)), (v_y - ((v_ts / V(2)) * v_e)), (v_ts * v_e), (v_ts * v_e), (V(7) * v_u), (V(v_id == V(0)) ? v_acc : v_sc[L"fg"_k]), (V(v_id == V(0)) ? V(1) : (V(0.6) + (V(0.3) * (v_id % V(2))))), V(false)});
        }
        return {};
    })});
    v_D({L"xmGears"_v, L"歯車"_v, L"Gears"_v, list({L"graphic"_v, L"editorial"_v, L"pop"_v}), V(0.9), L"rings"_v, L"front"_v, formula([=](Arguments args80) mutable -> V {
        V v_env = args80[0];
        V v_bb = args80[1];
        V v_p = args80[2];
        V v_t = args80[3];
        V v_o = args80[4];
        V v_u = args80[5];
        V item81 = v_env;
        V v_sc = item81[L"sc"_k];
        V v_k = (v_p[L"big"_k] ? V(1.9) : V(1.5));
        V v_R1 = ((V(56) * v_u) * v_k);
        V v_N1 = V(12);
        V v_N2 = V(7);
        V v_R2 = ((v_R1 * v_N2) / v_N1);
        V v_md = ((V(9) * v_u) * v_k);
        V v_phi = ((-V(28)) * v_DEG);
        V v_w = ((((v_R1 + ((v_R1 + v_R2) * V(std::cos((v_phi).number())))) + v_R2) + (v_md * V(2))) + (V(8) * v_u));
        V v_h = (((v_R1 * V(2)) + (v_md * V(2))) + ((V(26) * v_u) * v_k));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(14) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_fl = (v_p[L"right"_k] ? (-V(1)) : V(1));
        V v_c1x = (V(v_fl > V(0)) ? (((v_sp[L"x"_k] + v_md) + (V(4) * v_u)) + v_R1) : ((((v_sp[L"x"_k] + v_w) - v_md) - (V(4) * v_u)) - v_R1));
        V v_c1y = ((((v_sp[L"y"_k] + v_h) - v_md) - (V(4) * v_u)) - v_R1);
        V v_c2x = (v_c1x + ((v_fl * (v_R1 + v_R2)) * V(std::cos((v_phi).number()))));
        V v_c2y = (v_c1y + ((v_R1 + v_R2) * V(std::sin((v_phi).number()))));
        V v_ph2 = (V(v_fl > V(0)) ? v_phi : (V(3.141592653589793) - v_phi));
        V v_e = (v_ein({v_t, V(0.5), V(0), v_E[L"outBack"_k]}) * v_o);
        V v_e2 = (v_ein({v_t, V(0.5), V(0.12), v_E[L"outBack"_k]}) * v_o);
        V v_w0 = (((v_t * V(0.75)) * v_SP({v_env})) + ((V(1) - v_ein({v_t, V(0.9), V(0), v_E[L"outCubic"_k]})) * V(3)));
        V v_ctx = v_env[L"ctx"_k];
        V v_gear = formula([=](Arguments args82) mutable -> V {
            V v_cx = args82[0];
            V v_cy = args82[1];
            V v_Rp = args82[2];
            V v_N = args82[3];
            V v_th = args82[4];
            V v_sc1 = args82[5];
            V v_ro = ((v_Rp + (v_md * V(0.5))) * v_sc1);
            V v_ri = ((v_Rp - (v_md * V(0.6))) * v_sc1);
            V v_Pt = (v_TAU / v_N);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V sourceentry83 = list({list({V(0.2), v_ri}), list({V(0.31), v_ro}), list({V(0.69), v_ro}), list({V(0.8), v_ri})});
                for(V entry83 : sourceentry83.each()){
                    verifyBudget();
                    V item84 = entry83;
                    V v_fr = item84[0u];
                    V v_rr = item84[1u];
                    V v_a = (v_th + ((v_i + v_fr) * v_Pt));
                    v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a).number())) * v_rr)), (v_cy + (V(std::sin((v_a).number())) * v_rr))});
                }
            }
            v_ctx.invoke(L"closePath"_k);
            return {};
        });
        V v_th1 = (v_ph2 + v_w0);
        V v_th2 = (((v_ph2 + V(3.141592653589793)) - ((V(0.5) * v_TAU) / v_N2)) - ((v_w0 * v_N1) / v_N2));
        if(V(v_e > V(0.01))){
            (v_ctx.at(L"globalAlpha"_k) = v_cl({v_e}));
            (v_ctx.at(L"strokeStyle"_k) = v_sc[L"fg"_k]);
            (v_ctx.at(L"lineWidth"_k) = (V(2.4) * v_u));
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            v_gear({v_c1x, v_c1y, v_R1, v_N1, v_th1, v_e});
            v_ctx.invoke(L"stroke"_k);
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                V v_a = (v_th1 + ((v_i * v_TAU) / V(3)));
                v_seg({v_env, (v_c1x + (((V(std::cos((v_a).number())) * v_R1) * V(0.2)) * v_e)), (v_c1y + (((V(std::sin((v_a).number())) * v_R1) * V(0.2)) * v_e)), (v_c1x + ((V(std::cos((v_a).number())) * (v_R1 - v_md)) * v_e)), (v_c1y + ((V(std::sin((v_a).number())) * (v_R1 - v_md)) * v_e)), v_sc[L"fg"_k], (V(2) * v_u), v_cl({v_e}), L"butt"_v});
            }
            v_ring({v_env, v_c1x, v_c1y, ((v_R1 * V(0.2)) * v_e), v_sc[L"fg"_k], (V(2.4) * v_u), v_cl({v_e})});
        }
        if(V(v_e2 > V(0.01))){
            (v_ctx.at(L"globalAlpha"_k) = v_cl({v_e2}));
            (v_ctx.at(L"fillStyle"_k) = v_COL({v_env, (v_p[L"accent"_k] ? record({{L"accent"_k, V(false)}}) : record({{L"accent"_k, V(true)}}))}));
            v_gear({v_c2x, v_c2y, v_R2, v_N2, v_th2, v_e2});
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            v_dot({v_env, v_c2x, v_c2y, ((v_R2 * V(0.26)) * v_e2), v_sc[L"bg"_k], v_cl({v_e2})});
        }
        return {};
    })});
    v_D({L"xmSortBars"_v, L"並べ替え棒"_v, L"Sorting Bars"_v, list({L"graphic"_v, L"editorial"_v, L"glitch"_v}), V(0.9), L"bars"_v, L"front"_v, formula([=](Arguments args85) mutable -> V {
        V v_env = args85[0];
        V v_bb = args85[1];
        V v_p = args85[2];
        V v_t = args85[3];
        V v_o = args85[4];
        V v_u = args85[5];
        V item86 = v_env;
        V v_sc = item86[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_N = (V(8) + (v_p[L"n"_k] * V(2)));
        V v_k = (v_p[L"big"_k] ? V(1.9) : V(1.5));
        V v_bwid = ((V(9) * v_u) * v_k);
        V v_pit = ((V(15) * v_u) * v_k);
        V v_hm = ((V(84) * v_u) * v_k);
        V v_sp = v_spot({v_env, v_bb, (v_N * v_pit), (v_hm + (V(8) * v_u)), v_p, (V(14) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_arr = list({});
        for(V v_i = V(0); V(v_i < v_N); (v_i++)){
            verifyBudget();
            v_arr.invoke(L"push"_k, {v_i});
        }
        for(V v_i = (v_N - V(1)); V(v_i > V(0)); (v_i--)){
            verifyBudget();
            V v_j = (root[L"h"_k]({v_s, v_i, V(3)}) % (v_i + V(1)));
            V v_q = v_arr[v_i];
            (v_arr.at(v_i) = v_arr[v_j]);
            (v_arr.at(v_j) = v_q);
        }
        V v_sw = list({});
        V v_c = v_arr.invoke(L"slice"_k);
        for(V v_a = V(0); V(v_a < v_N); (v_a++)){
            verifyBudget();
            for(V v_b = V(0); V(v_b < ((v_N - V(1)) - v_a)); (v_b++)){
                verifyBudget();
                if(V(v_c[v_b] > v_c[(v_b + V(1))])){
                    V v_q = v_c[v_b];
                    (v_c.at(v_b) = v_c[(v_b + V(1))]);
                    (v_c.at((v_b + V(1))) = v_q);
                    v_sw.invoke(L"push"_k, {v_b});
                }
            }
        }
        V v_stepT = v_cl({((([&](V t)->V{return bool(t) ? t : V(3);})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"dur"_k] : t;})(v_env[L"cut"_k])) - V(1.3)) / maximum({V(1), v_sw[L"length"_k]})), V(0.05), V(0.2)});
        V v_ph = maximum({V(0), ((v_t - V(0.5)) / v_stepT)});
        V v_m = minimum({V(std::floor((v_ph).number())), v_sw[L"length"_k]});
        for(V v_i = V(0); V(v_i < v_m); (v_i++)){
            verifyBudget();
            V v_b = v_sw[v_i];
            V v_q = v_arr[v_b];
            (v_arr.at(v_b) = v_arr[(v_b + V(1))]);
            (v_arr.at((v_b + V(1))) = v_q);
        }
        V v_cur = (([&](V t)->V{return bool(t) ? V(v_t > V(0.5)) : t;})(V(v_m < v_sw[L"length"_k])) ? v_sw[v_m] : (-V(1)));
        V v_f = v_E[L"inOutCubic"_k]({v_cl({((v_ph - v_m) / V(0.8))})});
        V v_acc = v_ACC({v_env});
        V v_yb = ((v_sp[L"y"_k] + v_sp[L"h"_k]) - (V(3) * v_u));
        V v_done = (([&](V t)->V{return bool(t) ? V(v_t > V(0.5)) : t;})(V(v_cur < V(0))) ? (((v_ph - v_sw[L"length"_k]) * v_stepT) * V(14)) : (-V(9)));
        v_seg({v_env, v_sp[L"x"_k], (v_yb + (V(3) * v_u)), (v_sp[L"x"_k] + ((v_N * v_pit) * v_ein({v_t, V(0.4)}))), (v_yb + (V(3) * v_u)), v_SUB({v_env}), (V(1.4) * v_u), (V(0.8) * v_o), L"butt"_v});
        for(V v_i = V(0); V(v_i < v_N); (v_i++)){
            verifyBudget();
            V v_h = ((((v_hm * (v_arr[v_i] + V(1))) / v_N) * v_ein({v_t, V(0.35), (v_i * V(0.02)), v_E[L"outBack"_k]})) * v_o);
            V v_dx = (V(v_i == v_cur) ? v_f : (([&](V t)->V{return bool(t) ? V(v_cur >= V(0)) : t;})(V(v_i == (v_cur + V(1)))) ? (-v_f) : V(0)));
            V v_lit = ([&](V t)->V{return bool(t) ? t : V(V(std::abs(((v_done - v_i)).number())) < V(1));})(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_i == (v_cur + V(1))) : t;})(V(v_cur >= V(0)));})(V(v_i == v_cur)));
            v_box({v_env, ((v_sp[L"x"_k] + ((v_i + v_dx) * v_pit)) + ((v_pit - v_bwid) / V(2))), (v_yb - v_h), v_bwid, v_h, (v_lit ? v_acc : v_sc[L"fg"_k]), (v_lit ? V(1) : V(0.85))});
        }
        return {};
    })});
    v_D({L"xmPie"_v, L"分割パイ"_v, L"Exploded Pie"_v, list({L"pop"_v, L"editorial"_v, L"graphic"_v}), V(0.9), L"shapes"_v, L"front"_v, formula([=](Arguments args87) mutable -> V {
        V v_env = args87[0];
        V v_bb = args87[1];
        V v_p = args87[2];
        V v_t = args87[3];
        V v_o = args87[4];
        V v_u = args87[5];
        V item88 = v_env;
        V v_sc = item88[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_Rd = ((v_p[L"big"_k] ? V(124) : V(96)) * v_u);
        V v_sp = v_spot({v_env, v_bb, ((v_Rd * V(2)) + (V(50) * v_u)), ((v_Rd * V(2)) + (V(50) * v_u)), v_p, (V(14) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_K = (V(3) + v_p[L"n"_k]);
        V v_fr = list({});
        V v_sum = V(0);
        for(V v_i = V(0); V(v_i < v_K); (v_i++)){
            verifyBudget();
            v_fr.invoke(L"push"_k, {v_RR({V(0.6), V(1.7), v_s, v_i, V(1)})});
            (v_sum += v_fr[v_i]);
        }
        V v_ctx = v_env[L"ctx"_k];
        V v_pulse = V(std::exp((((-v_BT({v_env, v_t})[L"since"_k]) * V(7))).number()));
        V v_cols = list({v_ACC({v_env}), v_env[L"sc"_k][L"fg"_k], v_SUB({v_env}), v_sc[L"fg"_k], v_ACC2({v_env}), v_SUB({v_env})});
        V v_a0 = (((((v_t * V(9)) * v_DEG) * v_SP({v_env})) * (v_p[L"right"_k] ? V(1) : (-V(1)))) + (v_p[L"r"_k] * v_TAU));
        for(V v_i = V(0); V(v_i < v_K); (v_i++)){
            verifyBudget();
            V v_a1 = (v_a0 + ((v_fr[v_i] / v_sum) * v_TAU));
            V v_e = (v_ein({v_t, V(0.36), (v_i * V(0.07)), v_E[L"outBack"_k]}) * v_o);
            V v_am = ((v_a0 + v_a1) / V(2));
            V v_off = ((V(v_i == V(0)) ? (V(12) + (V(14) * v_pulse)) : V(0)) * v_u);
            if(V(v_e > V(0.01))){
                V v_cx = (v_sp[L"cx"_k] + (V(std::cos((v_am).number())) * v_off));
                V v_cy = (v_sp[L"cy"_k] + (V(std::sin((v_am).number())) * v_off));
                V v_gp = (V(1.6) * v_DEG);
                (v_ctx.at(L"globalAlpha"_k) = (v_cl({v_e}) * (V(v_i == V(0)) ? V(1) : ((v_i % V(2)) ? V(0.88) : V(0.7)))));
                (v_ctx.at(L"fillStyle"_k) = v_cols[(v_i % v_cols[L"length"_k])]);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_Rd * v_e), (v_a0 + v_gp), (v_a1 - v_gp)});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, ((v_Rd * V(0.44)) * v_e), (v_a1 - (v_gp * V(2))), (v_a0 + (v_gp * V(2))), V(true)});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            (v_a0 = v_a1);
        }
        return {};
    })});
    v_D({L"xmScatter"_v, L"散布図"_v, L"Scatter Plot"_v, list({L"editorial"_v, L"graphic"_v, L"calm"_v}), V(0.9), L"dots"_v, L"front"_v, formula([=](Arguments args89) mutable -> V {
        V v_env = args89[0];
        V v_bb = args89[1];
        V v_p = args89[2];
        V v_t = args89[3];
        V v_o = args89[4];
        V v_u = args89[5];
        V item90 = v_env;
        V v_sc = item90[L"sc"_k];
        V v_s = v_p[L"seed"_k];
        V v_w = ((v_p[L"big"_k] ? V(330) : V(260)) * v_u);
        V v_h = (v_w * V(0.72));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(14) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_x0 = (v_sp[L"x"_k] + (V(10) * v_u));
        V v_y0 = ((v_sp[L"y"_k] + v_h) - (V(10) * v_u));
        V v_pw = (v_w - (V(18) * v_u));
        V v_phh = (v_h - (V(18) * v_u));
        V v_M = (V(10) + (v_p[L"n"_k] * V(5)));
        V v_up = V((v_p[L"v"_k] % V(2)) == V(0));
        V v_e = v_ein({v_t, V(0.45), V(0), v_E[L"outCubic"_k]});
        V v_fy = formula([=](Arguments args91) mutable -> V {
            V v_x = args91[0];
            return (v_up ? (V(0.14) + (V(0.7) * v_x)) : (V(0.86) - (V(0.7) * v_x)));
        });
        v_env.invoke(L"polyPartial"_k, {list({list({v_x0, (v_y0 - v_phh)}), list({v_x0, v_y0}), list({(v_x0 + v_pw), v_y0})}), v_e, v_sc[L"fg"_k], (V(2.6) * v_u), v_o, V(false)});
        for(V v_i = V(1); V(v_i <= V(4)); (v_i++)){
            verifyBudget();
            v_seg({v_env, (v_x0 + ((v_pw * v_i) / V(4.4))), v_y0, (v_x0 + ((v_pw * v_i) / V(4.4))), (v_y0 + ((V(5) * v_u) * v_e)), v_sc[L"fg"_k], (V(1.4) * v_u), (v_o * v_e), L"butt"_v});
            v_seg({v_env, v_x0, (v_y0 - ((v_phh * v_i) / V(4.4))), (v_x0 - ((V(5) * v_u) * v_e)), (v_y0 - ((v_phh * v_i) / V(4.4))), v_sc[L"fg"_k], (V(1.4) * v_u), (v_o * v_e), L"butt"_v});
        }
        for(V v_i = V(0); V(v_i < v_M); (v_i++)){
            verifyBudget();
            V v_x = (V(0.06) + (V(0.88) * v_R({v_s, v_i, V(1)})));
            V v_y = v_cl({(v_fy({v_x}) + (v_RS({v_s, v_i, V(2)}) * V(0.15))), V(0.04), V(0.97)});
            V v_q = v_ein({v_t, V(0.26), (V(0.3) + (v_i * V(0.05))), v_E[L"outBack"_k]});
            v_dot({v_env, (v_x0 + (v_x * v_pw)), (v_y0 - (v_y * v_phh)), (((V(5.5) * v_u) * v_q) * v_o), (V((v_i % V(6)) == V(2)) ? v_ACC2({v_env}) : v_sc[L"fg"_k]), V(0.95)});
        }
        V v_l = v_ein({v_t, V(0.5), (V(0.45) + (v_M * V(0.05))), v_E[L"inOutCubic"_k]});
        if(V(v_l > V(0))){
            v_seg({v_env, (v_x0 + (V(0.03) * v_pw)), (v_y0 - (v_fy({V(0.03)}) * v_phh)), (v_x0 + (v_lerp({V(0.03), V(0.97), v_l}) * v_pw)), (v_y0 - (v_fy({v_lerp({V(0.03), V(0.97), v_l})}) * v_phh)), v_ACC({v_env}), (V(3.2) * v_u), v_o});
        }
        return {};
    })});
    v_D({L"xmBeatSteps"_v, L"拍ステップ"_v, L"Beat Steps"_v, list({L"pop"_v, L"graphic"_v, L"glitch"_v}), V(1.1), L"dots"_v, L"front"_v, formula([=](Arguments args92) mutable -> V {
        V v_env = args92[0];
        V v_bb = args92[1];
        V v_p = args92[2];
        V v_t = args92[3];
        V v_o = args92[4];
        V v_u = args92[5];
        V item93 = v_env;
        V v_W = item93[L"W"_k];
        V v_sc = item93[L"sc"_k];
        V v_K = V(8);
        V v_s2 = ((v_p[L"big"_k] ? V(40) : V(30)) * v_u);
        V v_g = (v_s2 * V(0.55));
        V v_wid = ((v_K * v_s2) + ((v_K - V(1)) * v_g));
        V v_m = v_MG({v_env});
        V v_bd = v_band({v_env, v_bb, (v_s2 * V(1.7)), v_p[L"low"_k], (V(18) * v_u)});
        if(V(!v_bd)){
            return V{};
        }
        V v_cx = v_cl({((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)), (v_m + (v_wid / V(2))), ((v_W - v_m) - (v_wid / V(2)))});
        V v_yc = (v_bd[L"y"_k] + (v_bd[L"h"_k] / V(2)));
        V v_b = v_BT({v_env, v_t});
        V v_idx = v_mod({v_b[L"idx"_k], v_K});
        V v_pulse = V(std::exp((((-v_b[L"since"_k]) * V(7))).number()));
        V v_acc = v_ACC({v_env});
        for(V v_i = V(0); V(v_i < v_K); (v_i++)){
            verifyBudget();
            V v_e = (v_ein({v_t, V(0.3), (v_i * V(0.03)), v_E[L"outBack"_k]}) * v_o);
            V v_x = (((v_cx - (v_wid / V(2))) + (v_i * (v_s2 + v_g))) + (v_s2 / V(2)));
            if(V(v_e <= V(0.01))){
                continue;
            }
            if(V(v_i == v_idx)){
                v_sq({v_env, v_x, v_yc, (((v_s2 / V(2)) * (V(1) + (V(0.4) * v_pulse))) * v_e), V(0), v_acc, V(1)});
            }else{
                if(V(v_i < v_idx)){
                    v_sq({v_env, v_x, v_yc, ((v_s2 * V(0.4)) * v_e), V(0), v_sc[L"fg"_k], V(0.6)});
                }else{
                    v_sq({v_env, v_x, v_yc, ((v_s2 * V(0.4)) * v_e), V(0), v_sc[L"fg"_k], V(0.8), (V(2.2) * v_u)});
                }
            }
            if(V((v_i % V(4)) == V(0))){
                v_seg({v_env, (v_x - (v_s2 / V(2))), (v_yc + ((v_bd[L"s"_k] * v_s2) * V(0.82))), (v_x + (v_s2 / V(2))), (v_yc + ((v_bd[L"s"_k] * v_s2) * V(0.82))), v_SUB({v_env}), (V(1.6) * v_u), (V(0.8) * v_cl({v_e})), L"butt"_v});
            }
        }
        return {};
    })});
    v_D({L"xmGauge"_v, L"針メーター"_v, L"Needle Gauge"_v, list({L"graphic"_v, L"editorial"_v, L"glitch"_v}), V(0.9), L"rings"_v, L"front"_v, formula([=](Arguments args94) mutable -> V {
        V v_env = args94[0];
        V v_bb = args94[1];
        V v_p = args94[2];
        V v_t = args94[3];
        V v_o = args94[4];
        V v_u = args94[5];
        V item95 = v_env;
        V v_sc = item95[L"sc"_k];
        V v_Rd = ((v_p[L"big"_k] ? V(140) : V(108)) * v_u);
        V v_sp = v_spot({v_env, v_bb, ((v_Rd * V(2)) + (V(24) * v_u)), (v_Rd + (V(30) * v_u)), v_p, (V(14) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_cx = v_sp[L"cx"_k];
        V v_cy = ((v_sp[L"y"_k] + v_sp[L"h"_k]) - (V(14) * v_u));
        V v_e = v_ein({v_t, V(0.5), V(0), v_E[L"outCubic"_k]});
        V v_acc = v_ACC({v_env});
        V v_al = v_o;
        v_ring({v_env, v_cx, v_cy, v_Rd, v_sc[L"fg"_k], (V(2.6) * v_u), v_al, V(3.141592653589793), (V(3.141592653589793) + (V(3.141592653589793) * v_e))});
        if(V(v_e > V(0.72))){
            v_ring({v_env, v_cx, v_cy, (v_Rd - (V(7) * v_u)), v_acc, (V(6) * v_u), v_al, (V(3.141592653589793) * V(1.72)), (V(3.141592653589793) + (V(3.141592653589793) * v_e))});
        }
        for(V v_i = V(0); V(v_i <= V(10)); (v_i++)){
            verifyBudget();
            if(V((v_i / V(10)) > v_e)){
                break;
            }
            V v_a = (V(3.141592653589793) * (V(1) + (v_i / V(10))));
            V v_l = ((V((v_i % V(5)) == V(0)) ? V(22) : V(12)) * v_u);
            v_seg({v_env, (v_cx + (V(std::cos((v_a).number())) * (v_Rd - (V(3) * v_u)))), (v_cy + (V(std::sin((v_a).number())) * (v_Rd - (V(3) * v_u)))), (v_cx + (V(std::cos((v_a).number())) * ((v_Rd - (V(3) * v_u)) - v_l))), (v_cy + (V(std::sin((v_a).number())) * ((v_Rd - (V(3) * v_u)) - v_l))), (V(v_i >= V(8)) ? v_acc : v_sc[L"fg"_k]), ((V((v_i % V(5)) == V(0)) ? V(2.4) : V(1.5)) * v_u), v_al, L"butt"_v});
        }
        V v_v = v_lerp({(V(1) - V(std::abs(((V(1) - (v_cl({(v_t / V(0.5))}) * V(2)))).number()))), v_EN({v_env, v_t, v_p[L"seed"_k]}), v_cl({((v_t - V(0.45)) / V(0.25))})});
        V v_a = (V(3.141592653589793) * (V(1) + v_cl({v_v, V(0.02), V(0.98)})));
        v_seg({v_env, (v_cx - ((V(std::cos((v_a).number())) * V(10)) * v_u)), (v_cy - ((V(std::sin((v_a).number())) * V(10)) * v_u)), (v_cx + (((V(std::cos((v_a).number())) * v_Rd) * V(0.84)) * v_o)), (v_cy + (((V(std::sin((v_a).number())) * v_Rd) * V(0.84)) * v_o)), (V(v_v > V(0.75)) ? v_acc : v_sc[L"fg"_k]), (V(4) * v_u), (v_al * v_cl({(v_t / V(0.15))}))});
        v_dot({v_env, v_cx, v_cy, ((V(8) * v_u) * v_e), v_sc[L"fg"_k], v_al});
        return {};
    })});
    v_D({L"xmHatch"_v, L"斜線の影"_v, L"Hatch Shadow"_v, list({L"editorial"_v, L"graphic"_v, L"pop"_v}), V(1.2), L"stripes"_v, L"front"_v, formula([=](Arguments args96) mutable -> V {
        V v_env = args96[0];
        V v_bb = args96[1];
        V v_p = args96[2];
        V v_t = args96[3];
        V v_o = args96[4];
        V v_u = args96[5];
        V item97 = v_env;
        V v_W = item97[L"W"_k];
        V v_H = item97[L"H"_k];
        V v_f = v_frame({v_env, v_bb, v_PAD({v_bb, v_u, V(0.8)})});
        V v_d = ((V(18) + (v_p[L"n"_k] * V(11))) * v_u);
        V v_dx = (v_p[L"right"_k] ? v_d : (-v_d));
        V v_dy = (v_p[L"low"_k] ? v_d : (-v_d));
        V v_ctx = v_env[L"ctx"_k];
        V v_e = v_ein({v_t, V(0.55), V(0), v_E[L"inOutCubic"_k]});
        V v_sp = (V(11) * v_u);
        V v_x0 = (v_f[L"x0"_k] + v_dx);
        V v_y0 = (v_f[L"y0"_k] + v_dy);
        V v_cnt = (V(std::ceil((((v_f[L"w"_k] + v_f[L"h"_k]) / v_sp)).number())) + V(1));
        V v_off = v_mod({(((v_t * V(9)) * v_u) * v_SP({v_env})), v_sp});
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"rect"_k, {v_x0, v_y0, v_f[L"w"_k], v_f[L"h"_k]});
        v_ctx.invoke(L"clip"_k);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"rect"_k, {(-V(10)), (-V(10)), (v_W + V(20)), (v_H + V(20))});
        v_ctx.invoke(L"rect"_k, {v_f[L"x0"_k], v_f[L"y0"_k], v_f[L"w"_k], v_f[L"h"_k]});
        v_ctx.invoke(L"clip"_k, {L"evenodd"_v});
        (v_ctx.at(L"globalAlpha"_k) = (V(0.9) * v_o));
        (v_ctx.at(L"strokeStyle"_k) = v_COL({v_env, v_p}));
        (v_ctx.at(L"lineWidth"_k) = (V(2.2) * v_u));
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        v_ctx.invoke(L"beginPath"_k);
        V v_lim = (v_cnt * v_e);
        for(V v_k = V(0); ([&](V t)->V{return bool(t) ? V(v_k < V(600)) : t;})(V(v_k < v_lim)); (v_k++)){
            verifyBudget();
            V v_kk = (v_p[L"right"_k] ? v_k : ((v_cnt - V(1)) - v_k));
            V v_xs = ((v_x0 + (v_kk * v_sp)) + v_off);
            v_ctx.invoke(L"moveTo"_k, {v_xs, v_y0});
            v_ctx.invoke(L"lineTo"_k, {(v_xs - v_f[L"h"_k]), (v_y0 + v_f[L"h"_k])});
        }
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    })});
    v_D({L"xmPolyGrow"_v, L"増える角"_v, L"Growing Polygon"_v, list({L"graphic"_v, L"calm"_v, L"editorial"_v}), V(1), L"shapes"_v, L"back"_v, formula([=](Arguments args98) mutable -> V {
        V v_env = args98[0];
        V v_bb = args98[1];
        V v_p = args98[2];
        V v_t = args98[3];
        V v_o = args98[4];
        V v_u = args98[5];
        V item99 = v_env;
        V v_W = item99[L"W"_k];
        V v_H = item99[L"H"_k];
        V v_m = minimum({v_W, v_H});
        V v_c = v_LN({v_env});
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_cx = (v_p[L"corner"_k] ? (v_W * (v_p[L"right"_k] ? V(0.8) : V(0.2))) : (v_W * V(0.5)));
        V v_cy = (v_p[L"corner"_k] ? (v_H * (v_p[L"low"_k] ? V(0.74) : V(0.26))) : (v_H * V(0.5)));
        V v_R0 = (((v_m * (v_p[L"corner"_k] ? V(0.25) : V(0.4))) * (v_p[L"big"_k] ? V(1.12) : V(1))) * v_ein({v_t, V(0.5), V(0), v_E[L"outCubic"_k]}));
        V v_ph = (v_t / (V(0.95) / v_SP({v_env})));
        V v_k = V(std::floor((v_ph).number()));
        V v_f = v_E[L"inOutCubic"_k]({v_cl({((v_ph - v_k) / V(0.5))})});
        V v_sq2 = formula([=](Arguments args100) mutable -> V {
            V v_n = args100[0];
            return (V(3) + (V(v_mod({(v_n + v_p[L"v"_k]), V(10)}) < V(5)) ? v_mod({(v_n + v_p[L"v"_k]), V(10)}) : (V(10) - v_mod({(v_n + v_p[L"v"_k]), V(10)}))));
        });
        V v_ne = v_lerp({v_sq2({v_k}), v_sq2({(v_k + V(1))}), v_f});
        V v_poly = formula([=](Arguments args101) mutable -> V {
            V v_rad = args101[0];
            V v_rot = args101[1];
            V v_q = list({});
            V v_mm = V(std::ceil(((v_ne - V(0.000001))).number()));
            for(V v_i = V(0); V(v_i < v_mm); (v_i++)){
                verifyBudget();
                V v_a = (v_rot + ((v_i * v_TAU) / v_ne));
                v_q.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_rad)), (v_cy + (V(std::sin((v_a).number())) * v_rad))})});
            }
            return v_q;
        });
        V v_A = v_poly({v_R0, (((-V(90)) * v_DEG) + (((v_dir * v_t) * V(6)) * v_DEG))});
        V v_B = v_poly({(v_R0 * V(0.62)), (((-V(90)) * v_DEG) - (((v_dir * v_t) * V(9)) * v_DEG))});
        v_stroke({v_env, v_A, v_c, (V(4.5) * v_u), (V(0.9) * v_o), V(true)});
        v_stroke({v_env, v_B, v_c, (V(2.4) * v_u), (V(0.8) * v_o), V(true)});
        V sourceentry102 = v_A;
        for(V entry102 : sourceentry102.each()){
            verifyBudget();
            V v_q = entry102;
            v_dot({v_env, v_q[V(0)], v_q[V(1)], (V(9) * v_u), v_c, v_o});
        }
        return {};
    }), record({{L"subtle"_k, V(true)}})});
    v_D({L"xmTriLattice"_v, L"三角タイル"_v, L"Triangle Lattice"_v, list({L"graphic"_v, L"pop"_v, L"glitch"_v}), V(1), L"grid"_v, L"back"_v, formula([=](Arguments args103) mutable -> V {
        V v_env = args103[0];
        V v_bb = args103[1];
        V v_p = args103[2];
        V v_t = args103[3];
        V v_o = args103[4];
        V v_u = args103[5];
        V item104 = v_env;
        V v_W = item104[L"W"_k];
        V v_H = item104[L"H"_k];
        V v_s = v_p[L"seed"_k];
        V v_m = minimum({v_W, v_H});
        V v_sd = ((v_m * V(0.088)) * (v_p[L"big"_k] ? V(1.2) : V(1)));
        V v_hT = (v_sd * V(0.866));
        V v_c = v_DIM({v_env});
        V v_acc = v_ACC({v_env});
        V v_ox = (v_p[L"right"_k] ? v_W : V(0));
        V v_oy = (v_p[L"low"_k] ? v_H : V(0));
        V v_sx = (v_p[L"right"_k] ? (-V(1)) : V(1));
        V v_sy = (v_p[L"low"_k] ? (-V(1)) : V(1));
        V v_reach = (v_m * (V(0.5) + (V(0.06) * v_p[L"n"_k])));
        V v_rows = V(std::ceil(((v_reach / v_hT)).number()));
        V v_cols = V(std::ceil(((v_reach / (v_sd / V(2)))).number()));
        for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
            verifyBudget();
            for(V v_q = (-V(1)); V(v_q < v_cols); (v_q++)){
                verifyBudget();
                V v_upT = V(((v_q + v_r) % V(2)) == V(0));
                V v_gx = (((v_q + V(1)) * v_sd) / V(2));
                V v_gy = ((v_r + V(0.5)) * v_hT);
                V v_dd = (V(std::hypot((v_gx).number(), (v_gy).number())) / v_reach);
                V v_fall = v_cl({((V(1) - v_dd) * V(1.6))});
                if(V(v_fall <= V(0))){
                    continue;
                }
                V v_e = v_ein({v_t, V(0.36), ((v_dd * V(0.5)) + (v_R({v_s, v_r, v_q, V(1)}) * V(0.22))), v_E[L"outCubic"_k]});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_ya = ((v_upT ? (v_r + V(1)) : v_r) * v_hT);
                V v_yb = ((v_upT ? v_r : (v_r + V(1))) * v_hT);
                V v_pts = list({list({((v_q * v_sd) / V(2)), v_ya}), list({(((v_q + V(2)) * v_sd) / V(2)), v_ya}), list({v_gx, v_yb})});
                V v_cy2 = (((v_ya * V(2)) + v_yb) / V(3));
                V v_P2 = v_pts.invoke(L"map"_k, {formula([&](Arguments args105) mutable -> V {
                    V v_v = args105[0];
                    return list({(v_ox + (v_sx * (v_gx + (((v_v[V(0)] - v_gx) * v_e) * V(0.9))))), (v_oy + (v_sy * (v_cy2 + (((v_v[V(1)] - v_cy2) * v_e) * V(0.9)))))});
                })});
                V v_h = v_R({v_s, v_r, v_q, V(2)});
                V v_tg = (V(0.5) + (V(0.5) * V(std::sin(((((v_t * V(0.9)) * v_SP({v_env})) + (v_R({v_s, v_r, v_q, V(3)}) * v_TAU))).number()))));
                if(V(v_h < V(0.05))){
                    v_fillPoly({v_env, v_P2, v_acc, ((((v_fall * v_e) * v_o) * V(0.3)) * v_tg)});
                }else{
                    if(V(v_h < V(0.48))){
                        v_fillPoly({v_env, v_P2, v_c, (((v_fall * v_e) * v_o) * (V(0.25) + (V(0.7) * v_tg)))});
                    }else{
                        v_stroke({v_env, v_P2, v_c, (V(1.6) * v_u), (((v_fall * v_e) * v_o) * V(0.8)), V(true)});
                    }
                }
            }
        }
        return {};
    })});
    v_D({L"xmDotWave"_v, L"点灯ドット"_v, L"Dot Matrix Wave"_v, list({L"graphic"_v, L"glitch"_v, L"pop"_v, L"calm"_v}), V(1.1), L"grid"_v, L"back"_v, formula([=](Arguments args106) mutable -> V {
        V v_env = args106[0];
        V v_bb = args106[1];
        V v_p = args106[2];
        V v_t = args106[3];
        V v_o = args106[4];
        V v_u = args106[5];
        V item107 = v_env;
        V v_W = item107[L"W"_k];
        V v_H = item107[L"H"_k];
        V v_m = minimum({v_W, v_H});
        V v_d = (v_m * V(0.042));
        V v_strip = V(v_p[L"v"_k] >= V(3));
        V v_ctx = v_env[L"ctx"_k];
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_cols = minimum({V(64), V(std::floor((((v_W * V(0.92)) / v_d)).number()))});
        V v_rows = minimum({V(26), maximum({V(3), round(((v_H * (v_strip ? V(0.2) : V(0.52))) / v_d))})});
        V v_cy = (v_strip ? (v_H * (v_p[L"low"_k] ? V(0.82) : V(0.18))) : (v_H * V(0.5)));
        V v_x0 = ((v_W / V(2)) - (((v_cols - V(1)) * v_d) / V(2)));
        V v_y0 = (v_cy - (((v_rows - V(1)) * v_d) / V(2)));
        V v_sp = v_SP({v_env});
        V v_lit = list({});
        (v_ctx.at(L"globalAlpha"_k) = (V(0.95) * v_o));
        (v_ctx.at(L"fillStyle"_k) = v_DIM({v_env}));
        v_ctx.invoke(L"beginPath"_k);
        for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
            verifyBudget();
            for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                verifyBudget();
                V v_nx = ((v_i - ((v_cols - V(1)) / V(2))) / v_cols);
                V v_ny = ((v_j - ((v_rows - V(1)) / V(2))) / v_rows);
                V v_e = v_cl({((v_t * V(2.6)) - (V(std::hypot((v_nx).number(), (v_ny).number())) * V(2.2)))});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_wv = V(std::pow(((V(0.5) + (V(0.5) * V(std::sin((((((v_i * V(0.33)) * v_dir) + (v_j * V(0.52))) - ((v_t * V(2.6)) * v_sp))).number()))))).number(), (V(3)).number()));
                V v_r = ((v_d * (V(0.085) + (V(0.2) * v_wv))) * v_e);
                V v_x = (v_x0 + (v_i * v_d));
                V v_y = (v_y0 + (v_j * v_d));
                v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
                v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                if(V(v_wv > V(0.7))){
                    v_lit.invoke(L"push"_k, {v_x, v_y, (v_r * V(0.62))});
                }
            }
        }
        v_ctx.invoke(L"fill"_k);
        (v_ctx.at(L"globalAlpha"_k) = (V(0.3) * v_o));
        (v_ctx.at(L"fillStyle"_k) = v_COL({v_env, v_p}));
        v_ctx.invoke(L"beginPath"_k);
        for(V v_k = V(0); V(v_k < v_lit[L"length"_k]); (v_k += V(3))){
            verifyBudget();
            v_ctx.invoke(L"moveTo"_k, {(v_lit[v_k] + v_lit[(v_k + V(2))]), v_lit[(v_k + V(1))]});
            v_ctx.invoke(L"arc"_k, {v_lit[v_k], v_lit[(v_k + V(1))], v_lit[(v_k + V(2))], V(0), v_TAU});
        }
        v_ctx.invoke(L"fill"_k);
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    })});
    v_D({L"xmContour"_v, L"等高線"_v, L"Contour Lines"_v, list({L"calm"_v, L"editorial"_v, L"emotional"_v}), V(1.1), L"rings"_v, L"back"_v, formula([=](Arguments args108) mutable -> V {
        V v_env = args108[0];
        V v_bb = args108[1];
        V v_p = args108[2];
        V v_t = args108[3];
        V v_o = args108[4];
        V v_u = args108[5];
        V item109 = v_env;
        V v_W = item109[L"W"_k];
        V v_H = item109[L"H"_k];
        V v_s = v_p[L"seed"_k];
        V v_m = minimum({v_W, v_H});
        V v_c = v_LN({v_env});
        V v_ax = (V(v_W > v_H) ? V(1.4) : V(1));
        V v_ay = (V(v_H > v_W) ? V(1.4) : V(1));
        V v_sp = v_SP({v_env});
        V v_M = V(60);
        for(V v_hI = V(0); V(v_hI < (V(v_p[L"n"_k] >= V(2)) ? V(2) : V(1))); (v_hI++)){
            verifyBudget();
            V v_cx = (v_W * (v_hI ? v_RR({V(0.12), V(0.88), v_s, v_hI, V(1)}) : v_RR({V(0.38), V(0.62), v_s, V(0), V(1)})));
            V v_cy = (v_H * (v_hI ? v_RR({V(0.15), V(0.85), v_s, v_hI, V(2)}) : v_RR({V(0.4), V(0.6), v_s, V(0), V(2)})));
            V v_Rm = (v_m * (v_hI ? V(0.24) : V(0.5)));
            V v_K = (v_hI ? V(4) : (v_p[L"big"_k] ? V(7) : V(6)));
            V v_f1 = (v_R({v_s, v_hI, V(3)}) * v_TAU);
            V v_f2 = (v_R({v_s, v_hI, V(4)}) * v_TAU);
            V v_f3 = (v_R({v_s, v_hI, V(5)}) * v_TAU);
            for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                verifyBudget();
                V v_e = v_ein({v_t, V(0.8), ((((v_K - V(1)) - v_k) * V(0.06)) + (v_hI * V(0.2))), v_E[L"inOutCubic"_k]});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_rad = ((v_Rm * (v_k + V(0.6))) / v_K);
                V v_pts = list({});
                V v_cnt = V(std::ceil(((v_M * v_e)).number()));
                V v_wk = (V(0.5) + ((V(0.5) * v_k) / v_K));
                for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i <= v_M) : t;})(V(v_i <= v_cnt)); (v_i++)){
                    verifyBudget();
                    V v_th = (((v_i / v_M) * v_TAU) + v_f1);
                    V v_wob = (((V(0.17) * V(std::sin((((((V(2) * v_th) + v_f1) + (v_k * V(0.25))) + ((v_t * V(0.12)) * v_sp))).number()))) + (V(0.1) * V(std::sin((((((V(3) * v_th) + v_f2) - (v_k * V(0.2))) - ((v_t * V(0.09)) * v_sp))).number())))) + (V(0.05) * V(std::sin(((((V(5) * v_th) + v_f3) + (v_k * V(0.3)))).number()))));
                    v_pts.invoke(L"push"_k, {list({(v_cx + (((V(std::cos((v_th).number())) * v_rad) * (V(1) + (v_wob * v_wk))) * v_ax)), (v_cy + (((V(std::sin((v_th).number())) * v_rad) * (V(1) + (v_wob * v_wk))) * v_ay))})});
                }
                v_stroke({v_env, v_pts, v_c, ((V((v_k % V(3)) == V(0)) ? V(3.4) : V(2)) * v_u), (V(0.9) * v_o)});
            }
        }
        return {};
    }), record({{L"subtle"_k, V(true)}})});
    v_D({L"xmMoire"_v, L"モアレ"_v, L"Moire Rings"_v, list({L"graphic"_v, L"glitch"_v, L"calm"_v}), V(0.6), L"rings"_v, L"back"_v, formula([=](Arguments args110) mutable -> V {
        V v_env = args110[0];
        V v_bb = args110[1];
        V v_p = args110[2];
        V v_t = args110[3];
        V v_o = args110[4];
        V v_u = args110[5];
        V item111 = v_env;
        V v_W = item111[L"W"_k];
        V v_H = item111[L"H"_k];
        V v_m = minimum({v_W, v_H});
        V v_c = v_LN({v_env});
        V v_K = (V(12) + (v_p[L"n"_k] * V(2)));
        V v_spc = (v_m * V(0.03));
        V v_ctx = v_env[L"ctx"_k];
        V v_cx = (v_p[L"corner"_k] ? (v_W * (v_p[L"right"_k] ? V(0.78) : V(0.22))) : (v_W * V(0.5)));
        V v_cy = (v_p[L"corner"_k] ? (v_H * (v_p[L"low"_k] ? V(0.72) : V(0.28))) : (v_H * V(0.5)));
        V v_an = ((((v_t * V(0.4)) * v_SP({v_env})) * (v_p[L"right"_k] ? V(1) : (-V(1)))) + (v_p[L"r"_k] * v_TAU));
        V v_d = ((v_spc * V(1.5)) * v_ein({v_t, V(0.8), V(0), v_E[L"outCubic"_k]}));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = (V(2.4) * v_u));
        for(V v_q = V(0); V(v_q < V(2)); (v_q++)){
            verifyBudget();
            V v_x = (v_cx + ((V(std::cos((v_an).number())) * v_d) * (v_q ? V(1) : (-V(1)))));
            V v_y = (v_cy + ((V(std::sin((v_an).number())) * v_d) * (v_q ? V(1) : (-V(1)))));
            for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                verifyBudget();
                V v_e = v_ein({v_t, V(0.5), (v_k * V(0.025)), v_E[L"outCubic"_k]});
                if(V(v_e <= V(0))){
                    continue;
                }
                (v_ctx.at(L"globalAlpha"_k) = (((V(0.8) * v_o) * v_e) * (V(1) - ((V(0.5) * v_k) / v_K))));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_x, v_y, ((v_spc * (v_k + V(1))) * (V(0.6) + (V(0.4) * v_e))), V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
            }
        }
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    }), record({{L"subtle"_k, V(true)}})});
    v_D({L"xmTruchet"_v, L"円弧タイル"_v, L"Truchet Tiles"_v, list({L"graphic"_v, L"pop"_v, L"editorial"_v}), V(0.9), L"grid"_v, L"back"_v, formula([=](Arguments args112) mutable -> V {
        V v_env = args112[0];
        V v_bb = args112[1];
        V v_p = args112[2];
        V v_t = args112[3];
        V v_o = args112[4];
        V v_u = args112[5];
        V item113 = v_env;
        V v_W = item113[L"W"_k];
        V v_H = item113[L"H"_k];
        V v_s = v_p[L"seed"_k];
        V v_m = minimum({v_W, v_H});
        V v_c = ((v_m * V(0.092)) * (v_p[L"big"_k] ? V(1.2) : V(1)));
        V v_col = v_LN({v_env});
        V v_ctx = v_env[L"ctx"_k];
        V v_ox = (v_p[L"right"_k] ? v_W : V(0));
        V v_oy = (v_p[L"low"_k] ? v_H : V(0));
        V v_sx = (v_p[L"right"_k] ? (-V(1)) : V(1));
        V v_sy = (v_p[L"low"_k] ? (-V(1)) : V(1));
        V v_reach = (v_m * (V(0.5) + (V(0.05) * v_p[L"n"_k])));
        V v_nn = V(std::ceil(((v_reach / v_c)).number()));
        V v_T = (V(2.8) / v_SP({v_env}));
        (v_ctx.at(L"strokeStyle"_k) = v_col);
        (v_ctx.at(L"lineWidth"_k) = (V(3.6) * v_u));
        (v_ctx.at(L"lineCap"_k) = L"butt"_v);
        for(V v_j = V(0); V(v_j < v_nn); (v_j++)){
            verifyBudget();
            for(V v_i = V(0); V(v_i < v_nn); (v_i++)){
                verifyBudget();
                V v_gx = ((v_i + V(0.5)) * v_c);
                V v_gy = ((v_j + V(0.5)) * v_c);
                V v_dd = (V(std::hypot((v_gx).number(), (v_gy).number())) / v_reach);
                V v_fall = v_cl({((V(1) - v_dd) * V(1.7))});
                if(V(v_fall <= V(0))){
                    continue;
                }
                V v_e = v_ein({v_t, V(0.4), ((v_dd * V(0.55)) + (v_R({v_s, v_i, v_j, V(1)}) * V(0.2))), v_E[L"outBack"_k]});
                if(V(v_e <= V(0.01))){
                    continue;
                }
                V v_ph = ((v_t + (v_R({v_s, v_i, v_j, V(2)}) * v_T)) / v_T);
                V v_fl = V(std::floor((v_ph).number()));
                V v_turn = ((((root[L"h"_k]({v_s, v_i, v_j, V(3)}) & V(1)) + v_fl) - V(1)) + v_E[L"inOutCubic"_k]({v_cl({(((v_ph - v_fl) * v_T) / V(0.4))})}));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_ox + (v_sx * v_gx)), (v_oy + (v_sy * v_gy))});
                v_ctx.invoke(L"rotate"_k, {((v_turn * V(90)) * v_DEG)});
                v_ctx.invoke(L"scale"_k, {v_e, v_e});
                (v_ctx.at(L"globalAlpha"_k) = ((v_fall * v_o) * V(0.9)));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {((-v_c) / V(2)), ((-v_c) / V(2)), (v_c / V(2)), V(0), (V(90) * v_DEG)});
                v_ctx.invoke(L"moveTo"_k, {V(0), (v_c / V(2))});
                v_ctx.invoke(L"arc"_k, {(v_c / V(2)), (v_c / V(2)), (v_c / V(2)), (V(180) * v_DEG), (V(270) * v_DEG)});
                v_ctx.invoke(L"stroke"_k);
                v_ctx.invoke(L"restore"_k);
            }
        }
        (v_ctx.at(L"globalAlpha"_k) = V(1));
        return {};
    })});
    v_D({L"xmSpiro"_v, L"スピログラフ"_v, L"Spirograph"_v, list({L"calm"_v, L"graphic"_v, L"emotional"_v}), V(0.9), L"rings"_v, L"back"_v, formula([=](Arguments args114) mutable -> V {
        V v_env = args114[0];
        V v_bb = args114[1];
        V v_p = args114[2];
        V v_t = args114[3];
        V v_o = args114[4];
        V v_u = args114[5];
        V item115 = v_env;
        V v_W = item115[L"W"_k];
        V v_H = item115[L"H"_k];
        V v_m = minimum({v_W, v_H});
        V item116 = list({list({V(5), V(3), V(2.2)}), list({V(7), V(3), V(2.4)}), list({V(8), V(5), V(3.6)}), list({V(7), V(2), V(1.6)}), list({V(9), V(4), V(3)}), list({V(10), V(3), V(2.4)})})[v_mod({v_p[L"v"_k], V(6)})];
        V v_a = item116[0u];
        V v_b = item116[1u];
        V v_d = item116[2u];
        V v_cx = (v_p[L"corner"_k] ? (v_W * (v_p[L"right"_k] ? V(0.78) : V(0.22))) : (v_W * V(0.5)));
        V v_cy = (v_p[L"corner"_k] ? (v_H * (v_p[L"low"_k] ? V(0.72) : V(0.28))) : (v_H * V(0.5)));
        V v_S = (((v_m * (v_p[L"corner"_k] ? V(0.25) : V(0.4))) * (v_p[L"big"_k] ? V(1.1) : V(1))) / ((v_a - v_b) + v_d));
        V v_n = (V(64) * v_b);
        V v_q = v_E[L"inOutCubic"_k]({v_cl({(v_t / V(1.9))})});
        V v_cnt = V(std::ceil(((v_n * v_q)).number()));
        V v_rot = (((((v_t * V(4)) * v_DEG) * v_SP({v_env})) * (v_p[L"right"_k] ? V(1) : (-V(1)))) + (v_p[L"r"_k] * v_TAU));
        V v_cr = V(std::cos((v_rot).number()));
        V v_sr = V(std::sin((v_rot).number()));
        V v_pts = list({});
        for(V v_i = V(0); V(v_i <= v_cnt); (v_i++)){
            verifyBudget();
            V v_th = (((minimum({v_i, (v_n * v_q)}) / v_n) * v_TAU) * v_b);
            V v_x = (((v_a - v_b) * V(std::cos((v_th).number()))) + (v_d * V(std::cos(((((v_a - v_b) / v_b) * v_th)).number()))));
            V v_y = (((v_a - v_b) * V(std::sin((v_th).number()))) - (v_d * V(std::sin(((((v_a - v_b) / v_b) * v_th)).number()))));
            v_pts.invoke(L"push"_k, {list({(v_cx + (((v_x * v_cr) - (v_y * v_sr)) * v_S)), (v_cy + (((v_x * v_sr) + (v_y * v_cr)) * v_S))})});
        }
        v_stroke({v_env, v_pts, v_LN({v_env}), (V(2.6) * v_u), (V(0.95) * v_o)});
        if(([&](V t)->V{return bool(t) ? v_pts[L"length"_k] : t;})(V(v_q < V(1)))){
            v_dot({v_env, v_pts[(v_pts[L"length"_k] - V(1))][V(0)], v_pts[(v_pts[L"length"_k] - V(1))][V(1)], (V(7) * v_u), v_SUB({v_env}), (V(0.7) * v_o)});
        }
        return {};
    }), record({{L"subtle"_k, V(true)}})});
    v_D({L"xmIris"_v, L"絞り羽根"_v, L"Iris Blades"_v, list({L"graphic"_v, L"emotional"_v, L"editorial"_v}), V(1), L"rings"_v, L"back"_v, formula([=](Arguments args117) mutable -> V {
        V v_env = args117[0];
        V v_bb = args117[1];
        V v_p = args117[2];
        V v_t = args117[3];
        V v_o = args117[4];
        V v_u = args117[5];
        V item118 = v_env;
        V v_W = item118[L"W"_k];
        V v_H = item118[L"H"_k];
        V v_m = minimum({v_W, v_H});
        V v_c = v_LN({v_env});
        V v_N = (V(5) + v_p[L"n"_k]);
        V v_cx = (v_p[L"corner"_k] ? (v_W * (v_p[L"right"_k] ? V(0.78) : V(0.22))) : (v_W * V(0.5)));
        V v_cy = (v_p[L"corner"_k] ? (v_H * (v_p[L"low"_k] ? V(0.7) : V(0.3))) : (v_H * V(0.5)));
        V v_Rd = ((v_m * (v_p[L"corner"_k] ? V(0.27) : V(0.42))) * (v_p[L"big"_k] ? V(1.08) : V(1)));
        V v_e = v_ein({v_t, V(0.6), V(0), v_E[L"outCubic"_k]});
        V v_pulse = (V(std::exp((((-v_BT({v_env, v_t})[L"since"_k]) * V(5))).number())) * (v_env[L"beat"_k] ? V(1) : V(0.4)));
        V v_open = v_cl({((v_e * ((V(0.4) + (V(0.08) * V(std::sin(((v_t * V(0.8))).number())))) + (V(0.1) * v_pulse))) * (V(0.15) + (V(0.85) * v_o))), V(0.02), V(0.9)});
        V v_r = (v_Rd * v_open);
        V v_rot = (((((v_t * V(8)) * v_SP({v_env})) + ((V(1) - v_e) * V(70))) * v_DEG) * (v_p[L"right"_k] ? V(1) : (-V(1))));
        V v_I = list({});
        for(V v_k = V(0); V(v_k < v_N); (v_k++)){
            verifyBudget();
            V v_a = (v_rot + ((v_k * v_TAU) / v_N));
            v_I.invoke(L"push"_k, {list({(V(std::cos((v_a).number())) * v_r), (V(std::sin((v_a).number())) * v_r)})});
        }
        v_ring({v_env, v_cx, v_cy, v_Rd, v_c, (V(4) * v_u), ((V(0.9) * v_o) * v_e)});
        v_ring({v_env, v_cx, v_cy, (v_Rd * V(1.05)), v_c, (V(1.8) * v_u), ((V(0.7) * v_o) * v_e)});
        for(V v_k = V(0); V(v_k < v_N); (v_k++)){
            verifyBudget();
            V v_a = v_I[v_k];
            V v_b = v_I[((v_k + V(1)) % v_N)];
            V v_L = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot(((v_a[V(0)] - v_b[V(0)])).number(), ((v_a[V(1)] - v_b[V(1)])).number())));
            V v_dx = ((v_a[V(0)] - v_b[V(0)]) / v_L);
            V v_dy = ((v_a[V(1)] - v_b[V(1)]) / v_L);
            V v_pd = ((v_a[V(0)] * v_dx) + (v_a[V(1)] * v_dy));
            V v_sN = ((-v_pd) + V(std::sqrt((maximum({V(0), ((v_pd * v_pd) - ((v_r * v_r) - (v_Rd * v_Rd)))})).number())));
            v_seg({v_env, (v_cx + v_b[V(0)]), (v_cy + v_b[V(1)]), ((v_cx + v_a[V(0)]) + (v_dx * v_sN)), ((v_cy + v_a[V(1)]) + (v_dy * v_sN)), v_c, (V(3) * v_u), ((V(0.9) * v_o) * v_e), L"butt"_v});
        }
        return {};
    }), record({{L"subtle"_k, V(true)}})});
    v_D({L"xmWhirl"_v, L"渦巻く四角"_v, L"Whirl Squares"_v, list({L"graphic"_v, L"calm"_v, L"glitch"_v}), V(0.9), L"shapes"_v, L"back"_v, formula([=](Arguments args119) mutable -> V {
        V v_env = args119[0];
        V v_bb = args119[1];
        V v_p = args119[2];
        V v_t = args119[3];
        V v_o = args119[4];
        V v_u = args119[5];
        V item120 = v_env;
        V v_W = item120[L"W"_k];
        V v_H = item120[L"H"_k];
        V v_m = minimum({v_W, v_H});
        V v_c = v_LN({v_env});
        V v_K = (V(11) + (v_p[L"n"_k] * V(2)));
        V v_cx = (v_p[L"corner"_k] ? (v_W * (v_p[L"right"_k] ? V(0.8) : V(0.2))) : (v_W * V(0.5)));
        V v_cy = (v_p[L"corner"_k] ? (v_H * (v_p[L"low"_k] ? V(0.72) : V(0.28))) : (v_H * V(0.5)));
        V v_dl = (((V(8) + (V(5) * V(std::sin(((((v_t * V(0.5)) * v_SP({v_env})) + (v_p[L"r"_k] * v_TAU))).number())))) * v_DEG) * (v_p[L"right"_k] ? V(1) : (-V(1))));
        V v_k2 = (V(1) / (V(std::cos((V(std::abs((v_dl).number()))).number())) + V(std::sin((V(std::abs((v_dl).number()))).number()))));
        V v_hf = (((v_m * (v_p[L"corner"_k] ? V(0.22) : V(0.37))) * (v_p[L"big"_k] ? V(1.1) : V(1))) * V(1.4142135623730951));
        for(V v_k = V(0); V(v_k < v_K); ((v_k++), (v_hf *= v_k2))){
            verifyBudget();
            V v_e = v_ein({v_t, V(0.45), (v_k * V(0.035)), v_E[L"outCubic"_k]});
            if(V(v_e <= V(0))){
                continue;
            }
            V v_rot = (((V(45) * v_DEG) + (v_k * v_dl)) + ((v_t * V(3)) * v_DEG));
            V v_pts = list({});
            for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                verifyBudget();
                v_pts.invoke(L"push"_k, {list({(v_cx + ((V(std::cos(((v_rot + ((v_i * v_TAU) / V(4)))).number())) * v_hf) * (V(0.85) + (V(0.15) * v_e)))), (v_cy + ((V(std::sin(((v_rot + ((v_i * v_TAU) / V(4)))).number())) * v_hf) * (V(0.85) + (V(0.15) * v_e))))})});
            }
            v_stroke({v_env, v_pts, v_c, ((V((v_k % V(4)) == V(0)) ? V(3) : V(2)) * v_u), ((V(0.9) * v_o) * v_e), V(true)});
        }
        return {};
    }), record({{L"subtle"_k, V(true)}})});
    v_D({L"xmWaves"_v, L"重なる波"_v, L"Layered Waves"_v, list({L"calm"_v, L"emotional"_v, L"pop"_v}), V(1), L"waveform"_v, L"back"_v, formula([=](Arguments args121) mutable -> V {
        V v_env = args121[0];
        V v_bb = args121[1];
        V v_p = args121[2];
        V v_t = args121[3];
        V v_o = args121[4];
        V v_u = args121[5];
        V item122 = v_env;
        V v_W = item122[L"W"_k];
        V v_H = item122[L"H"_k];
        V v_c = v_DIM({v_env});
        V v_sy = (v_p[L"low"_k] ? V(1) : (-V(1)));
        V v_edge = (v_p[L"low"_k] ? (v_H + V(4)) : (-V(4)));
        V v_sp = v_SP({v_env});
        V v_n = V(48);
        for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
            verifyBudget();
            V v_e = (v_ein({v_t, V(0.6), (v_k * V(0.08)), v_E[L"outCubic"_k]}) * v_o);
            V v_yb = ((v_H * (v_p[L"low"_k] ? (V(0.8) + (V(0.055) * v_k)) : (V(0.2) - (V(0.055) * v_k)))) + (((v_sy * (V(1) - v_e)) * v_H) * V(0.26)));
            V v_wl = (v_W / ((V(1.25) + (V(0.55) * v_k)) + (V(0.2) * v_p[L"n"_k])));
            V v_amp = ((v_H * V(0.02)) * (V(1) + (V(0.25) * v_k)));
            V v_ph = ((((((v_t * (V(0.9) + (V(0.5) * v_k))) * v_sp) * ((v_k % V(2)) ? (-V(1)) : V(1))) * (v_p[L"right"_k] ? V(1) : (-V(1)))) + (v_k * V(1.7))) + (v_p[L"r"_k] * V(6)));
            V v_pts = list({list({V(0), v_edge})});
            for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                V v_x = ((v_W * v_i) / v_n);
                v_pts.invoke(L"push"_k, {list({v_x, ((v_yb + (V(std::sin(((((v_x / v_wl) * v_TAU) + v_ph)).number())) * v_amp)) + ((V(std::sin((((((v_x / v_wl) * v_TAU) * V(0.47)) - (v_ph * V(0.6)))).number())) * v_amp) * V(0.5)))})});
            }
            v_pts.invoke(L"push"_k, {list({v_W, v_edge})});
            v_fillPoly({v_env, v_pts, v_c, V(0.5)});
        }
        return {};
    }), record({{L"subtle"_k, V(true)}})});
}
}
