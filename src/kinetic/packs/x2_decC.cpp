// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_decC
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_decC(V root){
    V v_getBB=deferred();
    V v_spot=deferred();
    V v_band=deferred();
    V v_segs=deferred();
    V v_stroke=deferred();
    V v_part=deferred();
    V v_fillPoly=deferred();
    V v_box=deferred();
    V v_rrPath=deferred();
    V v_rr=deferred();
    V v_dot=deferred();
    V v_ring=deferred();
    V v_T=deferred();
    V v_D=deferred();
    V v_syllables=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2decC"_v;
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
    V v_FS = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return maximum({V(12), (V(17) * v_U({v_env}))});
    });
    V v_monoF = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_bodyF = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_vis = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        V v_c = args6[1];
        V v_min = fallback(args6[2], V(1.6));
        return (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_env[L"sc"_k][L"bg"_k]}) >= v_min) : t;})(v_c) ? v_c : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_ACC = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        return v_vis({v_env, v_env[L"sc"_k][L"accent"_k]});
    });
    V v_ACC2 = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return v_vis({v_env, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"accent"_k];})(v_env[L"sc"_k][L"accent2"_k])});
    });
    V v_SUB = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return v_vis({v_env, v_env[L"sc"_k][L"sub"_k], V(1.8)});
    });
    V v_onC = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        V v_c = args10[1];
        return (V(root[L"contrast"_k]({v_env[L"sc"_k][L"bg"_k], v_c}) >= V(3)) ? v_env[L"sc"_k][L"bg"_k] : (V(root[L"lum"_k]({v_c}) > V(0.5)) ? L"#000000"_v : L"#ffffff"_v));
    });
    V v_ein = formula([=](Arguments args11) mutable -> V {
        V v_t = args11[0];
        V v_d = fallback(args11[1], V(0.4));
        V v_delay = fallback(args11[2], V(0));
        V v_ease = fallback(args11[3], v_E[L"outExpo"_k]);
        return v_ease({v_cl({((v_t - v_delay) / v_d)})});
    });
    V v_bw = formula([=](Arguments args12) mutable -> V {
        V v_bb = args12[0];
        return (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
    });
    V v_bh = formula([=](Arguments args13) mutable -> V {
        V v_bb = args13[0];
        return (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
    });
    V v_hit = formula([=](Arguments args14) mutable -> V {
        V v_x0 = args14[0];
        V v_y0 = args14[1];
        V v_x1 = args14[2];
        V v_y1 = args14[3];
        V v_bb = args14[4];
        V v_pad = fallback(args14[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    V v_pad2 = formula([=](Arguments args15) mutable -> V {
        V v_n = args15[0];
        V v_k = fallback(args15[1], V(2));
        return string(maximum({V(0), V(std::floor((v_n).number()))})).invoke(L"padStart"_k, {v_k, L"0"_v});
    });
    V v_chars = formula([=](Arguments args16) mutable -> V {
        V v_s = args16[0];
        return flatten({string((V(!(v_s).present()) ? L""_v : v_s))});
    });
    V v_glyphs = formula([=](Arguments args17) mutable -> V {
        V v_s = args17[0];
        return v_chars({v_s}).invoke(L"filter"_k, {formula([&](Arguments args18) mutable -> V {
            V v_c = args18[0];
            return v_c.invoke(L"trim"_k);
        })});
    });
    V v_clip = formula([=](Arguments args19) mutable -> V {
        V v_s = args19[0];
        V v_n = args19[1];
        V v_a = v_chars({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_s)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k)});
        return (V(v_a[L"length"_k] > v_n) ? (v_a.invoke(L"slice"_k, {V(0), maximum({V(1), (v_n - V(1))})}).invoke(L"join"_k, {L""_v}) + L"…"_v) : v_a.invoke(L"join"_k, {L""_v}));
    });
    V v_cutText = formula([=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k]))).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k);
    });
    V v_lineText = formula([=](Arguments args21) mutable -> V {
        V v_env = args21[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"text"_k];})(v_env[L"cut"_k][L"lineText"_k]) : t;})(v_env[L"cut"_k]))).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k);
    });
    V v_hasCJK = formula([=](Arguments args22) mutable -> V {
        V v_s = args22[0];
        return regex(L"[぀-ヿ㐀-鿿]", L"").invoke(L"test"_k, {v_s});
    });
    V v_noNo = formula([=](Arguments args23) mutable -> V {
        V v_env = args23[0];
        return V(!V(!([&](V t)->V{return bool(t) ? v_env[L"fx"_k][L"hideNo"_k] : t;})(v_env[L"fx"_k])));
    });
    V v_noTime = formula([=](Arguments args24) mutable -> V {
        V v_env = args24[0];
        return V(!V(!([&](V t)->V{return bool(t) ? v_env[L"fx"_k][L"hideTime"_k] : t;})(v_env[L"fx"_k])));
    });
    V v_BBC = cache();
    bindFormula(v_getBB, [=](Arguments args25) mutable -> V {
        V v_env = args25[0];
        V v_bb = args25[1];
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
    bindFormula(v_spot, [=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        V v_bb = args26[1];
        V v_w = args26[2];
        V v_h = args26[3];
        V v_p = args26[4];
        V v_gap = args26[5];
        V item27 = v_env;
        V v_W = item27[L"W"_k];
        V v_H = item27[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.8));
        V v_sx = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_sy = (v_p[L"low"_k] ? V(1) : (-V(1)));
        V v_ord = list({list({v_sx, v_sy}), list({(-v_sx), v_sy}), list({v_sx, (-v_sy)}), list({(-v_sx), (-v_sy)})});
        V v_near = list({});
        V v_cor = list({});
        V sourceentry28 = v_ord;
        for(V entry28 : sourceentry28.each()){
            verifyBudget();
            V item29 = entry28;
            V v_a = item29[0u];
            V v_b = item29[1u];
            v_near.invoke(L"push"_k, {list({(V(v_a > V(0)) ? (v_bb[L"x1"_k] - v_w) : v_bb[L"x0"_k]), (V(v_b > V(0)) ? (v_bb[L"y1"_k] + v_gap) : ((v_bb[L"y0"_k] - v_gap) - v_h))})});
            v_near.invoke(L"push"_k, {list({(V(v_a > V(0)) ? (v_bb[L"x1"_k] + v_gap) : ((v_bb[L"x0"_k] - v_gap) - v_w)), (((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2)) - (v_h / V(2)))})});
            v_cor.invoke(L"push"_k, {list({(V(v_a > V(0)) ? ((v_W - v_m) - v_w) : v_m), (V(v_b > V(0)) ? ((v_H - v_m) - v_h) : v_m)})});
        }
        V v_all = (v_p[L"corner"_k] ? v_cor.invoke(L"concat"_k, {v_near}) : v_near.invoke(L"concat"_k, {v_cor}));
        V sourceentry30 = v_all;
        for(V entry30 : sourceentry30.each()){
            verifyBudget();
            V item31 = entry30;
            V v_x = item31[0u];
            V v_y = item31[1u];
            if(([&](V t)->V{return bool(t) ? t : V((v_y + v_h) > ((v_H - v_m) + V(1)));})(([&](V t)->V{return bool(t) ? t : V((v_x + v_w) > ((v_W - v_m) + V(1)));})(([&](V t)->V{return bool(t) ? t : V(v_y < (v_m - V(1)));})(V(v_x < (v_m - V(1))))))){
                continue;
            }
            if(V(!v_hit({v_x, v_y, (v_x + v_w), (v_y + v_h), v_bb, (v_gap * V(0.4))}))){
                return record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"ok"_k, V(true)}});
            }
        }
        return record({{L"x"_k, v_cl({v_cor[V(0)][V(0)], V(0), maximum({V(0), (v_W - v_w)})})}, {L"y"_k, v_cl({v_cor[V(0)][V(1)], V(0), maximum({V(0), (v_H - v_h)})})}, {L"ok"_k, V(false)}});
    });
    bindFormula(v_band, [=](Arguments args32) mutable -> V {
        V v_env = args32[0];
        V v_bb = args32[1];
        V v_w = args32[2];
        V v_h = args32[3];
        V v_p = args32[4];
        V v_gap = args32[5];
        V item33 = v_env;
        V v_W = item33[L"W"_k];
        V v_H = item33[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.8));
        V sourceentry34 = (v_p[L"low"_k] ? list({V(true), V(false)}) : list({V(false), V(true)}));
        for(V entry34 : sourceentry34.each()){
            verifyBudget();
            V v_below = entry34;
            V v_y = (v_below ? (v_bb[L"y1"_k] + v_gap) : ((v_bb[L"y0"_k] - v_gap) - v_h));
            if(([&](V t)->V{return bool(t) ? t : V(v_w > (v_W - (V(2) * v_m)));})(([&](V t)->V{return bool(t) ? t : V((v_y + v_h) > (v_H - v_m));})(V(v_y < v_m)))){
                continue;
            }
            return record({{L"x"_k, v_cl({(((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)) - (v_w / V(2))), v_m, ((v_W - v_m) - v_w)})}, {L"y"_k, v_y}, {L"ok"_k, V(true)}, {L"below"_k, v_below}});
        }
        return v_spot({v_env, v_bb, v_w, v_h, v_p, v_gap});
    });
    bindFormula(v_segs, [=](Arguments args35) mutable -> V {
        V v_env = args35[0];
        V v_list = args35[1];
        V v_c = args35[2];
        V v_lw = args35[3];
        V v_a = fallback(args35[4], V(1));
        V v_cap = args35[5];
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
        V sourceentry36 = v_list;
        for(V entry36 : sourceentry36.each()){
            verifyBudget();
            V v_s = entry36;
            v_ctx.invoke(L"moveTo"_k, {v_s[V(0)], v_s[V(1)]});
            v_ctx.invoke(L"lineTo"_k, {v_s[V(2)], v_s[V(3)]});
        }
        v_ctx.invoke(L"stroke"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_stroke, [=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_pts = args37[1];
        V v_c = args37[2];
        V v_lw = args37[3];
        V v_a = fallback(args37[4], V(1));
        V v_o = args37[5];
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
    bindFormula(v_part, [=](Arguments args38) mutable -> V {
        V v_pts = args38[0];
        V v_e = args38[1];
        if(V(v_e >= V(1))){
            return v_pts;
        }
        if(V(v_e <= V(0))){
            return list({});
        }
        V v_L = V(0);
        V v_ls = list({});
        for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            V v_d = V(std::hypot(((v_pts[v_i][V(0)] - v_pts[(v_i - V(1))][V(0)])).number(), ((v_pts[v_i][V(1)] - v_pts[(v_i - V(1))][V(1)])).number()));
            v_ls.invoke(L"push"_k, {v_d});
            (v_L += v_d);
        }
        V v_rem = (v_L * v_e);
        V v_out = list({v_pts[V(0)]});
        for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            V v_d = v_ls[(v_i - V(1))];
            if(V(v_rem >= v_d)){
                v_out.invoke(L"push"_k, {v_pts[v_i]});
                (v_rem -= v_d);
                continue;
            }
            V v_k = (V(v_d > V(0)) ? (v_rem / v_d) : V(0));
            v_out.invoke(L"push"_k, {list({v_lerp({v_pts[(v_i - V(1))][V(0)], v_pts[v_i][V(0)], v_k}), v_lerp({v_pts[(v_i - V(1))][V(1)], v_pts[v_i][V(1)], v_k})})});
            break;
        }
        return v_out;
    });
    bindFormula(v_fillPoly, [=](Arguments args39) mutable -> V {
        V v_env = args39[0];
        V v_pts = args39[1];
        V v_c = args39[2];
        V v_a = fallback(args39[3], V(1));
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
    bindFormula(v_box, [=](Arguments args40) mutable -> V {
        V v_env = args40[0];
        V v_x = args40[1];
        V v_y = args40[2];
        V v_w = args40[3];
        V v_h = args40[4];
        V v_c = args40[5];
        V v_a = fallback(args40[6], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_h <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_w <= V(0));})(V(v_a <= V(0.003))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"fillStyle"_k) = v_c);
        v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_w, v_h});
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_rrPath, [=](Arguments args41) mutable -> V {
        V v_ctx = args41[0];
        V v_x = args41[1];
        V v_y = args41[2];
        V v_w = args41[3];
        V v_h = args41[4];
        V v_r = args41[5];
        (v_r = maximum({V(0), minimum({v_r, (v_w / V(2)), (v_h / V(2))})}));
        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
        v_ctx.invoke(L"lineTo"_k, {((v_x + v_w) - v_r), v_y});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), v_y, (v_x + v_w), (v_y + v_r), v_r});
        v_ctx.invoke(L"lineTo"_k, {(v_x + v_w), ((v_y + v_h) - v_r)});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), (v_y + v_h), ((v_x + v_w) - v_r), (v_y + v_h), v_r});
        v_ctx.invoke(L"lineTo"_k, {(v_x + v_r), (v_y + v_h)});
        v_ctx.invoke(L"arcTo"_k, {v_x, (v_y + v_h), v_x, ((v_y + v_h) - v_r), v_r});
        v_ctx.invoke(L"lineTo"_k, {v_x, (v_y + v_r)});
        v_ctx.invoke(L"arcTo"_k, {v_x, v_y, (v_x + v_r), v_y, v_r});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    bindFormula(v_rr, [=](Arguments args42) mutable -> V {
        V v_env = args42[0];
        V v_x = args42[1];
        V v_y = args42[2];
        V v_w = args42[3];
        V v_h = args42[4];
        V v_r = args42[5];
        V v_fill = args42[6];
        V v_a = fallback(args42[7], V(1));
        V v_strokeC = args42[8];
        V v_lw = args42[9];
        if(([&](V t)->V{return bool(t) ? t : V(v_h <= V(0.2));})(([&](V t)->V{return bool(t) ? t : V(v_w <= V(0.2));})(V(v_a <= V(0.003))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        v_ctx.invoke(L"beginPath"_k);
        v_rrPath({v_ctx, v_x, v_y, v_w, v_h, v_r});
        if(v_fill){
            (v_ctx.at(L"fillStyle"_k) = v_fill);
            v_ctx.invoke(L"fill"_k);
        }
        if(([&](V t)->V{return bool(t) ? V(v_lw > V(0)) : t;})(v_strokeC)){
            (v_ctx.at(L"strokeStyle"_k) = v_strokeC);
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_ctx.invoke(L"stroke"_k);
        }
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_dot, [=](Arguments args43) mutable -> V {
        V v_env = args43[0];
        V v_x = args43[1];
        V v_y = args43[2];
        V v_r = args43[3];
        V v_c = args43[4];
        V v_a = fallback(args43[5], V(1));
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
    bindFormula(v_ring, [=](Arguments args44) mutable -> V {
        V v_env = args44[0];
        V v_x = args44[1];
        V v_y = args44[2];
        V v_r = args44[3];
        V v_c = args44[4];
        V v_lw = args44[5];
        V v_a = fallback(args44[6], V(1));
        V v_a0 = fallback(args44[7], V(0));
        V v_a1 = fallback(args44[8], v_TAU);
        if(([&](V t)->V{return bool(t) ? t : V(v_a1 <= v_a0);})(([&](V t)->V{return bool(t) ? t : V(v_r <= V(0.05));})(V(v_a <= V(0.003))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = v_lw);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, v_a0, v_a1});
        v_ctx.invoke(L"stroke"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_T, [=](Arguments args45) mutable -> V {
        V v_env = args45[0];
        V v_text = args45[1];
        V v_x = args45[2];
        V v_y = args45[3];
        V v_size = args45[4];
        V v_o = args45[5];
        (v_o = ([&](V t)->V{return bool(t) ? t : record();})(v_o));
        V v_a = (V(!(v_o[L"a"_k]).present()) ? V(1) : v_o[L"a"_k]);
        if(([&](V t)->V{return bool(t) ? t : V(!(v_text).present());})(([&](V t)->V{return bool(t) ? t : V(v_text == L""_v);})(V(v_a <= V(0.003))))){
            return V{};
        }
        if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? v_noTime({v_env}) : t;})(v_o[L"time"_k]);})(([&](V t)->V{return bool(t) ? v_noNo({v_env}) : t;})(v_o[L"num"_k]))){
            return V{};
        }
        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_o[L"f"_k])}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"left"_v;})(v_o[L"al"_k])}, {L"track"_k, (V(!(v_o[L"tr"_k]).present()) ? V(0.06) : v_o[L"tr"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_SUB({v_env});})(v_o[L"c"_k])}, {L"alpha"_k, minimum({V(1), v_a})}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}})});
        return {};
    });
    V v_tw = formula([=](Arguments args46) mutable -> V {
        V v_env = args46[0];
        V v_text = args46[1];
        V v_size = args46[2];
        V v_f = args46[3];
        V v_tr = fallback(args46[4], V(0.06));
        return (V(v_text == L""_v) ? V(0) : root[L"measure"_k]({record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_f)}, {L"size"_k, v_size}, {L"track"_k, v_tr}})})[L"w"_k]);
    });
    bindFormula(v_D, [=](Arguments args47) mutable -> V {
        V v_key = args47[0];
        V v_name = args47[1];
        V v_en = args47[2];
        V v_tags = args47[3];
        V v_w = args47[4];
        V v_ae = args47[5];
        V v_fn = args47[6];
        V v_layer = args47[7];
        root[L"register"_k]({L"decor"_v, v_key, record({
            {L"name"_k, v_name},
            {L"en"_k, v_en},
            {L"tags"_k, v_tags},
            {L"w"_k, v_w},
            {L"ae"_k, v_ae},
            {L"layer"_k, ([&](V t)->V{return bool(t) ? t : L"front"_v;})(v_layer)},
            {L"draw"_k, formula([=](Arguments args48) mutable -> V {
                V v_env = args48[0];
                V v_bb0 = args48[1];
                V v_p = args48[2];
                if(V(v_env[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_t = (v_env[L"lt"_k] - V(0.04));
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
    v_D({L"xnPrompt"_v, L"入力行"_v, L"Prompt Line"_v, list({L"glitch"_v, L"graphic"_v, L"editorial"_v}), V(1.1), L"leaders"_v, formula([=](Arguments args49) mutable -> V {
        V v_env = args49[0];
        V v_bb = args49[1];
        V v_p = args49[2];
        V v_t = args49[3];
        V v_o = args49[4];
        V v_u = args49[5];
        V v_fs = v_FS({v_env});
        V v_mf = v_monoF({v_env});
        V v_bf = v_bodyF({v_env});
        V v_pre = list({L"$ say"_v, L"> print"_v, L">>> sing"_v, L"# echo"_v})[(v_p[L"v"_k] % V(4))];
        V v_body = ((L"\""_v + v_clip({v_cutText({v_env}), V(14)})) + L"\""_v);
        V v_wp = (v_tw({v_env, v_pre, v_fs, v_mf}) + (v_fs * V(0.6)));
        V v_wb = v_tw({v_env, v_body, v_fs, v_bf});
        V v_w = ((v_wp + v_wb) + (v_fs * V(0.9)));
        V v_lh = (v_fs * V(1.55));
        V v_h = (v_lh * V(3));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_e0 = v_ein({v_t, V(0.25)});
        V v_cp = v_chars({v_pre});
        V v_cb = v_chars({v_body});
        V v_nT = (v_cp[L"length"_k] + v_cb[L"length"_k]);
        V v_dT = minimum({V(0.75), (v_nT * V(0.045))});
        V v_k = V(std::floor((((v_nT * v_cl({((v_t - V(0.12)) / v_dT)})) + V(0.000001))).number()));
        V v_kb = maximum({V(0), (v_k - v_cp[L"length"_k])});
        V v_y1 = (v_sp[L"y"_k] + (v_lh * V(0.5)));
        V v_sb = v_cb.invoke(L"slice"_k, {V(0), v_kb}).invoke(L"join"_k, {L""_v});
        v_T({v_env, v_cp.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v}), v_sp[L"x"_k], v_y1, v_fs, record({{L"c"_k, v_ACC({v_env})}, {L"a"_k, (v_A * v_e0)}})});
        v_T({v_env, v_sb, (v_sp[L"x"_k] + v_wp), v_y1, v_fs, record({{L"f"_k, v_bf}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, (v_A * V(0.9))}})});
        V v_done = V(v_t > ((V(0.12) + v_dT) + V(0.18)));
        V v_blink = V((V(std::floor(((v_env[L"lt"_k] * V(2.6))).number())) % V(2)) == V(0));
        if(V(!v_done)){
            v_box({v_env, ((v_sp[L"x"_k] + (V(v_kb > V(0)) ? (v_wp + v_tw({v_env, v_sb, v_fs, v_bf})) : v_tw({v_env, v_cp.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v}), v_fs, v_mf}))) + (v_fs * V(0.15))), (v_y1 - (v_fs * V(0.55))), (v_fs * V(0.55)), (v_fs * V(1.1)), v_env[L"sc"_k][L"fg"_k], ((v_A * V(0.85)) * v_e0)});
        }else{
            V v_n = v_glyphs({v_cutText({v_env})})[L"length"_k];
            V v_e2 = v_ein({v_t, V(0.25), ((V(0.12) + v_dT) + V(0.18))});
            v_T({v_env, (v_noNo({v_env}) ? L"[ok]"_v : (L"[ok] "_v + string(v_n) + L" glyph"_v + string((V(v_n == V(1)) ? L""_v : L"s"_v)) + L" out"_v)), v_sp[L"x"_k], (v_y1 + v_lh), (v_fs * V(0.92)), record({{L"a"_k, (v_A * v_e2)}})});
            v_T({v_env, v_pre.invoke(L"split"_k, {L" "_v})[V(0)], v_sp[L"x"_k], (v_y1 + (v_lh * V(2))), v_fs, record({{L"c"_k, v_ACC({v_env})}, {L"a"_k, (v_A * v_e2)}})});
            if(v_blink){
                v_box({v_env, ((v_sp[L"x"_k] + v_tw({v_env, v_pre.invoke(L"split"_k, {L" "_v})[V(0)], v_fs, v_mf})) + (v_fs * V(0.5))), ((v_y1 + (v_lh * V(2))) - (v_fs * V(0.55))), (v_fs * V(0.55)), (v_fs * V(1.1)), v_env[L"sc"_k][L"fg"_k], ((v_A * V(0.85)) * v_e2)});
            }
        }
        return {};
    })});
    v_D({L"xnMicroPara"_v, L"小さな段落"_v, L"Micro Paragraph"_v, list({L"editorial"_v, L"calm"_v, L"emotional"_v}), V(1.1), L"leaders"_v, formula([=](Arguments args50) mutable -> V {
        V v_env = args50[0];
        V v_bb = args50[1];
        V v_p = args50[2];
        V v_t = args50[3];
        V v_o = args50[4];
        V v_u = args50[5];
        V v_src = (v_glyphs({v_lineText({v_env})})[L"length"_k] ? v_lineText({v_env}) : L"lyric"_v);
        V v_cj = v_hasCJK({v_src});
        V v_fs = (v_FS({v_env}) * V(0.82));
        V v_f = v_bodyF({v_env});
        V v_per = (v_cj ? V(12) : V(24));
        V v_nL = (V(3) + v_p[L"n"_k]);
        V v_lh = (v_fs * V(1.6));
        V v_unit = v_chars({(v_src + (v_cj ? L"／"_v : L" / "_v))});
        V v_lines = list({});
        for(V v_i = V(0); V(v_i < v_nL); (v_i++)){
            verifyBudget();
            V v_s = L""_v;
            for(V v_j = V(0); V(v_j < v_per); (v_j++)){
                verifyBudget();
                (v_s += v_unit[(((v_i * v_per) + v_j) % v_unit[L"length"_k])]);
            }
            v_lines.invoke(L"push"_k, {v_s.invoke(L"trim"_k)});
        }
        V v_w = V(0);
        V sourceentry51 = v_lines;
        for(V entry51 : sourceentry51.each()){
            verifyBudget();
            V v_s = entry51;
            (v_w = maximum({v_w, v_tw({v_env, v_s, v_fs, v_f, V(0.04)})}));
        }
        V v_ind = (v_fs * V(1.5));
        V v_W2 = (v_w + v_ind);
        V v_h = (v_nL * v_lh);
        V v_sp = v_spot({v_env, v_bb, v_W2, v_h, v_p, (V(24) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_rt = V(!V(!v_p[L"right"_k]));
        V v_rx = (v_rt ? (v_sp[L"x"_k] + v_W2) : v_sp[L"x"_k]);
        v_segs({v_env, list({list({v_rx, v_sp[L"y"_k], v_rx, (v_sp[L"y"_k] + (v_h * v_ein({v_t, V(0.5)})))})}), (v_p[L"accent"_k] ? v_ACC({v_env}) : v_SUB({v_env})), maximum({V(1), (V(1.5) * v_u)}), (v_A * V(0.9))});
        v_T({v_env, L"¶"_v, (v_rt ? ((v_sp[L"x"_k] + v_W2) - (v_ind * V(0.45))) : (v_sp[L"x"_k] + (v_ind * V(0.45)))), (v_sp[L"y"_k] + (v_lh * V(0.5))), (v_fs * V(1.15)), record({{L"c"_k, v_ACC({v_env})}, {L"a"_k, (v_A * v_ein({v_t, V(0.3), V(0.1)}))}, {L"al"_k, L"center"_v}, {L"f"_k, v_f}})});
        for(V v_i = V(0); V(v_i < v_nL); (v_i++)){
            verifyBudget();
            V v_e = v_ein({v_t, V(0.4), (V(0.08) + (v_i * V(0.07))), v_E[L"outCubic"_k]});
            if(V(v_e <= V(0))){
                continue;
            }
            v_T({v_env, v_lines[v_i], (v_rt ? ((v_sp[L"x"_k] + v_w) + (((V(1) - v_e) * (-V(10))) * v_u)) : ((v_sp[L"x"_k] + v_ind) + (((V(1) - v_e) * V(10)) * v_u))), (v_sp[L"y"_k] + (v_lh * (v_i + V(0.5)))), v_fs, record({{L"f"_k, v_f}, {L"tr"_k, V(0.04)}, {L"a"_k, ((v_A * v_e) * (V(v_i == V(0)) ? V(0.95) : V(0.6)))}, {L"c"_k, (V(v_i == V(0)) ? v_env[L"sc"_k][L"fg"_k] : v_SUB({v_env}))}, {L"al"_k, (v_rt ? L"right"_v : L"left"_v)}})});
        }
        return {};
    })});
    v_D({L"xnFootnote"_v, L"脚注"_v, L"Footnote"_v, list({L"editorial"_v, L"calm"_v, L"emotional"_v}), V(1.2), L"leaders"_v, formula([=](Arguments args52) mutable -> V {
        V v_env = args52[0];
        V v_bb = args52[1];
        V v_p = args52[2];
        V v_t = args52[3];
        V v_o = args52[4];
        V v_u = args52[5];
        V item53 = v_env;
        V v_W = item53[L"W"_k];
        V v_H = item53[L"H"_k];
        V v_m = v_MG({v_env});
        V v_fs = v_FS({v_env});
        V v_mk = list({L"*"_v, L"†"_v, L"※"_v, L"‡"_v})[(v_p[L"v"_k] % V(4))];
        V v_f = v_bodyF({v_env});
        V v_ac = v_ACC({v_env});
        V v_ms = (v_fs * V(1.7));
        V v_e0 = v_ein({v_t, V(0.35), V(0.1), formula([=](Arguments args54) mutable -> V {
            V v_x = args54[0];
            return v_E[L"outBack"_k]({v_x, V(1.8)});
        })});
        V v_mx = (v_bb[L"x1"_k] + (v_ms * V(0.55)));
        V v_my = (v_bb[L"y0"_k] + (v_ms * V(0.1)));
        if(V(v_mx > (v_W - (v_m * V(0.5))))){
            (v_mx = v_cl({((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)), v_m, (v_W - v_m)}));
            (v_my = (v_bb[L"y0"_k] - (v_ms * V(0.7))));
        }
        if(([&](V t)->V{return bool(t) ? V(v_e0 > V(0)) : t;})(V(v_my > (v_m * V(0.4))))){
            V v_ctx = v_env[L"ctx"_k];
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_mx, v_my});
            v_ctx.invoke(L"scale"_k, {v_e0, v_e0});
            v_T({v_env, v_mk, V(0), V(0), v_ms, record({{L"f"_k, v_f}, {L"c"_k, v_ac}, {L"a"_k, v_o}, {L"al"_k, L"center"_v}, {L"tr"_k, V(0)}})});
            v_ctx.invoke(L"restore"_k);
        }
        V v_rj = root[L"romaji"_k]({v_cutText({v_env}).invoke(L"replace"_k, {regex(L"[、。！？!?,.・「」]", L"g"), L" "_v}).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k)});
        V v_lt2 = v_lineText({v_env});
        V v_note = (v_env[L"cut"_k][L"note"_k] ? string(v_env[L"cut"_k][L"note"_k]) : (([&](V t)->V{return bool(t) ? V(v_lt2 != v_cutText({v_env})) : t;})(v_lt2) ? v_lt2 : (v_rj ? v_rj : v_lt2)));
        V v_txt = v_clip({v_note, (v_hasCJK({v_note}) ? V(26) : V(44))});
        V v_nw = (v_tw({v_env, v_txt, (v_fs * V(0.9)), v_f, V(0.05)}) + (v_fs * V(1.4)));
        V v_h = (v_fs * V(2.3));
        V v_below = V(!V((v_H - v_bb[L"y1"_k]) < ((v_h + v_m) + (V(16) * v_u))));
        if(([&](V t)->V{return bool(t) ? V(v_bb[L"y0"_k] < ((v_h + v_m) + (V(16) * v_u))) : t;})(V(!v_below))){
            (v_below = V((v_H - v_bb[L"y1"_k]) > v_bb[L"y0"_k]));
        }
        V v_y0 = (v_below ? ((v_H - v_m) - v_h) : v_m);
        V v_A = (v_o * (([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? V(v_bb[L"x1"_k] > v_m) : t;})(V(v_bb[L"x0"_k] < (v_m + v_nw))) : t;})(v_hit({V(0), v_y0, v_W, (v_y0 + v_h), v_bb, (V(4) * v_u)})) ? V(0.3) : V(1)));
        V v_x0 = (v_p[L"right"_k] ? ((v_W - v_m) - v_nw) : v_m);
        V v_e1 = v_ein({v_t, V(0.45), V(0.25)});
        v_segs({v_env, list({list({v_x0, v_y0, (v_x0 + (minimum({v_nw, (V(150) * v_u)}) * v_e1)), v_y0})}), v_SUB({v_env}), maximum({V(1), v_u}), (v_A * V(0.8))});
        v_T({v_env, v_mk, v_x0, (v_y0 + (v_fs * V(1.25))), (v_fs * V(1.05)), record({{L"f"_k, v_f}, {L"c"_k, v_ac}, {L"a"_k, (v_A * v_e1)}, {L"tr"_k, V(0)}})});
        V v_cs = v_chars({v_txt});
        V v_k = V(std::ceil(((v_cs[L"length"_k] * v_cl({((v_t - V(0.35)) / minimum({V(0.7), (v_cs[L"length"_k] * V(0.03))}))}))).number()));
        v_T({v_env, v_cs.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v}), (v_x0 + (v_fs * V(1.3))), (v_y0 + (v_fs * V(1.3))), (v_fs * V(0.9)), record({{L"f"_k, v_f}, {L"tr"_k, V(0.05)}, {L"a"_k, (v_A * V(0.85))}})});
        return {};
    })});
    v_D({L"xnDiff"_v, L"差分表示"_v, L"Diff Lines"_v, list({L"glitch"_v, L"editorial"_v, L"graphic"_v}), V(0.9), L"leaders"_v, formula([=](Arguments args55) mutable -> V {
        V v_env = args55[0];
        V v_bb = args55[1];
        V v_p = args55[2];
        V v_t = args55[3];
        V v_o = args55[4];
        V v_u = args55[5];
        V v_fs = v_FS({v_env});
        V v_mf = v_monoF({v_env});
        V v_bf = v_bodyF({v_env});
        V v_lh = (v_fs * V(1.7));
        V v_ac = v_ACC({v_env});
        V v_g = v_chars({v_cutText({v_env})});
        V v_neu = v_clip({v_cutText({v_env}), V(14)});
        V v_old = (V(v_g[L"length"_k] > V(2)) ? (v_clip({v_g.invoke(L"slice"_k, {V(0), maximum({V(1), ((v_g[L"length"_k] - V(1)) - (v_p[L"v"_k] % V(2)))})}).invoke(L"join"_k, {L""_v}), V(12)}) + (v_hasCJK({v_neu}) ? L"？"_v : L"?"_v)) : L"……"_v);
        V v_ln = ((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1));
        V v_gut = (v_noNo({v_env}) ? V(0) : (v_fs * V(2.1)));
        V v_sg = (v_fs * V(1.2));
        V v_w = (((v_gut + v_sg) + maximum({v_tw({v_env, v_neu, v_fs, v_bf}), v_tw({v_env, v_old, v_fs, v_bf})})) + (v_fs * V(0.8)));
        V v_h = ((v_lh * V(2)) + (v_fs * V(1.3)));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        v_T({v_env, L"@@ lyric.txt @@"_v, v_sp[L"x"_k], (v_sp[L"y"_k] + (v_fs * V(0.5))), (v_fs * V(0.72)), record({{L"a"_k, ((v_A * V(0.7)) * v_ein({v_t, V(0.3)}))}})});
        V v_y1 = ((v_sp[L"y"_k] + (v_fs * V(1.3))) + (v_lh * V(0.5)));
        V v_y2 = (v_y1 + v_lh);
        V v_e1 = v_ein({v_t, V(0.35), V(0.08)});
        V v_e2 = v_ein({v_t, V(0.4), V(0.32)});
        v_T({v_env, v_pad2({v_ln}), v_sp[L"x"_k], v_y1, (v_fs * V(0.8)), record({{L"num"_k, V(1)}, {L"a"_k, ((v_A * V(0.6)) * v_e1)}})});
        v_T({v_env, v_pad2({(v_ln + V(1))}), v_sp[L"x"_k], v_y2, (v_fs * V(0.8)), record({{L"num"_k, V(1)}, {L"a"_k, ((v_A * V(0.6)) * v_e2)}})});
        v_T({v_env, L"-"_v, (v_sp[L"x"_k] + v_gut), v_y1, v_fs, record({{L"a"_k, (v_A * v_e1)}})});
        v_T({v_env, v_old, ((v_sp[L"x"_k] + v_gut) + v_sg), v_y1, v_fs, record({{L"f"_k, v_bf}, {L"a"_k, ((v_A * V(0.75)) * v_e1)}})});
        V v_ow = v_tw({v_env, v_old, v_fs, v_bf});
        v_segs({v_env, list({list({(((v_sp[L"x"_k] + v_gut) + v_sg) - (V(3) * v_u)), v_y1, ((((v_sp[L"x"_k] + v_gut) + v_sg) - (V(3) * v_u)) + ((v_ow + (V(6) * v_u)) * v_ein({v_t, V(0.3), V(0.45), v_E[L"inOutCubic"_k]}))), v_y1})}), v_SUB({v_env}), maximum({V(1), (V(1.4) * v_u)}), v_A});
        v_box({v_env, ((v_sp[L"x"_k] + v_gut) - (v_fs * V(0.3))), (v_y2 - (v_lh * V(0.46))), (((v_w - v_gut) + (v_fs * V(0.3))) * v_e2), (v_lh * V(0.92)), v_ac, (v_A * V(0.16))});
        v_T({v_env, L"+"_v, (v_sp[L"x"_k] + v_gut), v_y2, v_fs, record({{L"c"_k, v_ac}, {L"a"_k, (v_A * v_e2)}})});
        V v_cs = v_chars({v_neu});
        V v_k = V(std::ceil(((v_cs[L"length"_k] * v_cl({((v_t - V(0.4)) / minimum({V(0.5), (v_cs[L"length"_k] * V(0.04))}))}))).number()));
        v_T({v_env, v_cs.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v}), ((v_sp[L"x"_k] + v_gut) + v_sg), v_y2, v_fs, record({{L"f"_k, v_bf}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, (v_A * V(0.95))}})});
        return {};
    })});
    bindFormula(v_syllables, [=](Arguments args56) mutable -> V {
        V v_s = args56[0];
        V v_a = v_chars({v_s});
        V v_out = list({});
        for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_out[L"length"_k] < V(12)) : t;})(V(v_i < v_a[L"length"_k])); (v_i++)){
            verifyBudget();
            V v_c = v_a[v_i];
            if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? root[L"isPunct"_k]({v_c}) : t;})(root[L"isPunct"_k]);})(V(!v_c.invoke(L"trim"_k)))){
                continue;
            }
            V v_tok = v_c;
            V v_kana = V(false);
            if(([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_c});})(root[L"isHira"_k]({v_c}))){
                V v_grp = v_c;
                while(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_a[(v_i + V(1))]});})(root[L"isHira"_k]({v_a[(v_i + V(1))]})) : t;})(([&](V t)->V{return bool(t) ? V(v_grp[L"length"_k] == V(1)) : t;})(regex(L"[っッ]", L"").invoke(L"test"_k, {v_grp})));})(regex(L"[ゃゅょャュョーぁぃぅぇぉァィゥェォ]", L"").invoke(L"test"_k, {v_a[(v_i + V(1))]})) : t;})(V((v_i + V(1)) < v_a[L"length"_k]))){
                    verifyBudget();
                    (v_grp += v_a[(++v_i)]);
                }
                V v_r = root[L"romaji"_k]({v_grp});
                if(v_r){
                    (v_tok = v_r);
                    (v_kana = V(true));
                }else{
                    (v_tok = v_grp);
                }
            }else{
                if(([&](V t)->V{return bool(t) ? root[L"isLatin"_k]({v_c}) : t;})(root[L"isLatin"_k])){
                    V v_wd = v_c;
                    while(([&](V t)->V{return bool(t) ? V(v_wd[L"length"_k] < V(10)) : t;})(([&](V t)->V{return bool(t) ? root[L"isLatin"_k]({v_a[(v_i + V(1))]}) : t;})(([&](V t)->V{return bool(t) ? v_a[(v_i + V(1))].invoke(L"trim"_k) : t;})(V((v_i + V(1)) < v_a[L"length"_k]))))){
                        verifyBudget();
                        (v_wd += v_a[(++v_i)]);
                    }
                    (v_tok = v_wd.invoke(L"toLowerCase"_k));
                    (v_kana = V(true));
                }
            }
            v_out.invoke(L"push"_k, {list({v_tok, v_kana})});
        }
        return v_out;
    });
    v_D({L"xnSyllables"_v, L"音節分け"_v, L"Syllable Split"_v, list({L"editorial"_v, L"calm"_v, L"pop"_v}), V(1), L"leaders"_v, formula([=](Arguments args57) mutable -> V {
        V v_env = args57[0];
        V v_bb = args57[1];
        V v_p = args57[2];
        V v_t = args57[3];
        V v_o = args57[4];
        V v_u = args57[5];
        V v_toks = v_syllables({v_cutText({v_env})});
        if(V(!v_toks[L"length"_k])){
            return V{};
        }
        V item58 = v_env;
        V v_W = item58[L"W"_k];
        V v_m = v_MG({v_env});
        V v_mf = v_monoF({v_env});
        V v_bf = v_bodyF({v_env});
        V v_fs = (v_FS({v_env}) * V(1.05));
        V v_gap;
        V v_ws;
        V v_tot;
        for(V v_it = V(0); V(v_it < V(4)); (v_it++)){
            verifyBudget();
            (v_gap = (v_fs * V(1.1)));
            (v_ws = v_toks.invoke(L"map"_k, {formula([&](Arguments args59) mutable -> V {
                V item60 = args59[0];
                V v_s = item60[0u];
                V v_k = item60[1u];
                return v_tw({v_env, v_s, v_fs, (v_k ? v_mf : v_bf), V(0.04)});
            })}));
            (v_tot = (v_ws.invoke(L"reduce"_k, {formula([&](Arguments args61) mutable -> V {
                V v_a = args61[0];
                V v_b = args61[1];
                return (v_a + v_b);
            }), V(0)}) + (v_gap * (v_toks[L"length"_k] - V(1)))));
            if(V(v_tot <= (v_W - (v_m * V(2.4))))){
                break;
            }
            (v_fs *= V(0.8));
        }
        V v_h = (v_fs * V(2.2));
        V v_sp = v_band({v_env, v_bb, v_tot, v_h, v_p, ((V(20) * v_u) + (v_bh({v_bb}) * V(0.06)))});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_y = (v_sp[L"y"_k] + (v_h * V(0.42)));
        V v_x = v_sp[L"x"_k];
        for(V v_i = V(0); V(v_i < v_toks[L"length"_k]); (v_i++)){
            verifyBudget();
            V v_e = v_ein({v_t, V(0.3), (V(0.08) + (v_i * V(0.055))), v_E[L"outCubic"_k]});
            v_T({v_env, v_toks[v_i][V(0)], (v_x + (v_ws[v_i] / V(2))), (v_y + (((V(1) - v_e) * v_fs) * V(0.5))), v_fs, record({{L"f"_k, (v_toks[v_i][V(1)] ? v_mf : v_bf)}, {L"tr"_k, V(0.04)}, {L"al"_k, L"center"_v}, {L"a"_k, (v_A * v_e)}, {L"c"_k, (v_toks[v_i][V(1)] ? v_SUB({v_env}) : v_env[L"sc"_k][L"fg"_k])}})});
            if(V(v_i < (v_toks[L"length"_k] - V(1)))){
                v_dot({v_env, ((v_x + v_ws[v_i]) + (v_gap / V(2))), v_y, ((V(1.8) * v_u) * v_e), (v_p[L"accent"_k] ? v_ACC({v_env}) : v_SUB({v_env})), (v_A * V(0.9))});
            }
            (v_x += (v_ws[v_i] + v_gap));
        }
        V v_e2 = v_ein({v_t, V(0.5), V(0.25)});
        V v_yb = (v_sp[L"y"_k] + (v_h * V(0.92)));
        V v_c = v_ACC({v_env});
        v_stroke({v_env, v_part({list({list({v_sp[L"x"_k], (v_yb - (V(5) * v_u))}), list({v_sp[L"x"_k], v_yb}), list({(v_sp[L"x"_k] + v_tot), v_yb}), list({(v_sp[L"x"_k] + v_tot), (v_yb - (V(5) * v_u))})}), v_e2}), v_c, maximum({V(1), (V(1.2) * v_u)}), (v_A * V(0.8)), record({{L"cap"_k, L"butt"_v}, {L"join"_k, L"miter"_v}})});
        return {};
    })});
    v_D({L"xnGlyphStats"_v, L"字種の内訳"_v, L"Glyph Breakdown"_v, list({L"editorial"_v, L"graphic"_v, L"calm"_v}), V(1), L"bars"_v, formula([=](Arguments args62) mutable -> V {
        V v_env = args62[0];
        V v_bb = args62[1];
        V v_p = args62[2];
        V v_t = args62[3];
        V v_o = args62[4];
        V v_u = args62[5];
        V v_g = v_glyphs({v_cutText({v_env})}).invoke(L"filter"_k, {formula([&](Arguments args63) mutable -> V {
            V v_c = args63[0];
            return V(!([&](V t)->V{return bool(t) ? root[L"isPunct"_k]({v_c}) : t;})(root[L"isPunct"_k]));
        })});
        if(V(!v_g[L"length"_k])){
            return V{};
        }
        V v_cnt = list({V(0), V(0), V(0), V(0)});
        V sourceentry64 = v_g;
        for(V entry64 : sourceentry64.each()){
            verifyBudget();
            V v_c = entry64;
            (v_cnt.at((root[L"isKanji"_k]({v_c}) ? V(0) : (([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_c});})(root[L"isHira"_k]({v_c})) ? V(1) : (([&](V t)->V{return bool(t) ? root[L"isLatin"_k]({v_c}) : t;})(root[L"isLatin"_k]) ? V(2) : V(3)))))++);
        }
        V v_names = list({L"漢字"_v, L"かな"_v, L"ABC"_v, L"他"_v});
        V v_pal = list({v_env[L"sc"_k][L"fg"_k], v_ACC({v_env}), v_ACC2({v_env}), v_SUB({v_env})});
        V v_ci = V(0);
        V v_fs = (v_FS({v_env}) * V(0.9));
        V v_bf = v_bodyF({v_env});
        V v_w = v_cl({(v_bw({v_bb}) * V(0.6)), (V(220) * v_u), (V(340) * v_u)});
        V v_barH = maximum({V(6), (V(9) * v_u)});
        V v_h = (((v_fs * V(1.5)) + v_barH) + (v_fs * V(1.9)));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_e = v_ein({v_t, V(0.55), V(0.05)});
        v_T({v_env, L"GLYPHS"_v, v_sp[L"x"_k], (v_sp[L"y"_k] + (v_fs * V(0.5))), (v_fs * V(0.8)), record({{L"a"_k, (v_A * v_ein({v_t, V(0.3)}))}, {L"tr"_k, V(0.14)}})});
        v_T({v_env, v_pad2({round((v_g[L"length"_k] * v_e))}), (v_sp[L"x"_k] + v_w), (v_sp[L"y"_k] + (v_fs * V(0.5))), v_fs, record({{L"al"_k, L"right"_v}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, v_A}, {L"num"_k, V(1)}})});
        V v_by = (v_sp[L"y"_k] + (v_fs * V(1.5)));
        V v_x = v_sp[L"x"_k];
        V v_lx = v_sp[L"x"_k];
        v_box({v_env, v_sp[L"x"_k], v_by, (v_w * v_e), v_barH, v_SUB({v_env}), (v_A * V(0.18))});
        for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
            verifyBudget();
            if(V(!v_cnt[v_i])){
                continue;
            }
            V v_sw = ((v_w * v_cnt[v_i]) / v_g[L"length"_k]);
            V v_e2 = v_ein({v_t, V(0.45), (V(0.15) + (v_i * V(0.1))), v_E[L"outCubic"_k]});
            V v_col = v_pal[([&]()->V{V before19821=(v_ci++);return before19821 % V(4);}())];
            v_box({v_env, (v_x + V(1)), v_by, maximum({V(0), ((v_sw * v_e2) - V(2))}), v_barH, v_col, v_A});
            v_box({v_env, v_lx, ((v_by + v_barH) + (v_fs * V(0.75))), (v_fs * V(0.55)), (v_fs * V(0.55)), v_col, (v_A * v_e2)});
            V v_lab = (v_noNo({v_env}) ? v_names[v_i] : (L""_v + string(v_names[v_i]) + L" "_v + string(round((v_cnt[v_i] * v_e2)))));
            v_T({v_env, v_lab, (v_lx + (v_fs * V(0.85))), ((v_by + v_barH) + (v_fs * V(1.03))), (v_fs * V(0.82)), record({{L"f"_k, v_bf}, {L"a"_k, ((v_A * v_e2) * V(0.9))}})});
            (v_lx += (((v_fs * V(0.85)) + v_tw({v_env, v_lab, (v_fs * V(0.82)), v_bf})) + (v_fs * V(0.9))));
            (v_x += v_sw);
        }
        return {};
    })});
    v_D({L"xnBoxCoords"_v, L"隅の座標"_v, L"Corner Coordinates"_v, list({L"graphic"_v, L"glitch"_v, L"editorial"_v}), V(1), L"brackets"_v, formula([=](Arguments args65) mutable -> V {
        V v_env = args65[0];
        V v_bb = args65[1];
        V v_p = args65[2];
        V v_t = args65[3];
        V v_o = args65[4];
        V v_u = args65[5];
        V item66 = v_env;
        V v_W = item66[L"W"_k];
        V v_H = item66[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_fs = (v_FS({v_env}) * V(0.8));
        V v_pd = (V(12) * v_u);
        V v_c = (v_p[L"accent"_k] ? v_ACC({v_env}) : v_env[L"sc"_k][L"fg"_k]);
        V v_k = (V(6) * v_u);
        V v_all = list({list({v_bb[L"x0"_k], v_bb[L"y0"_k], (-V(1)), (-V(1)), L"TL"_v}), list({v_bb[L"x1"_k], v_bb[L"y1"_k], V(1), V(1), L"BR"_v}), list({v_bb[L"x1"_k], v_bb[L"y0"_k], V(1), (-V(1)), L"TR"_v}), list({v_bb[L"x0"_k], v_bb[L"y1"_k], (-V(1)), V(1), L"BL"_v})});
        V v_list = (v_p[L"big"_k] ? v_all : ((v_p[L"v"_k] % V(2)) ? v_all.invoke(L"slice"_k, {V(2)}) : v_all.invoke(L"slice"_k, {V(0), V(2)})));
        v_list.invoke(L"forEach"_k, {formula([&](Arguments args67) mutable -> V {
            V item68 = args67[0];
            V v_x = item68[0u];
            V v_y = item68[1u];
            V v_sx = item68[2u];
            V v_sy = item68[3u];
            V v_nm = item68[4u];
            V v_i = args67[1];
            V v_e = v_ein({v_t, V(0.45), (v_i * V(0.08))});
            V v_px = v_cl({(v_x + ((v_sx * v_pd) * (V(2) - v_e))), v_m, (v_W - v_m)});
            V v_py = v_cl({(v_y + ((v_sy * v_pd) * (V(2) - v_e))), v_m, (v_H - v_m)});
            v_segs({v_env, list({list({(v_px - v_k), v_py, (v_px + v_k), v_py}), list({v_px, (v_py - v_k), v_px, (v_py + v_k)})}), v_c, maximum({V(1), (V(1.3) * v_u)}), (v_o * v_e)});
            V v_txt = (v_noNo({v_env}) ? v_nm : (L""_v + string(v_nm) + L" "_v + string(v_pad2({(v_x * v_e), V(4)})) + L","_v + string(v_pad2({(v_y * v_e), V(4)}))));
            V v_wt = v_tw({v_env, v_txt, v_fs});
            V v_ty = (v_py + (v_sy * (v_k + (v_fs * V(0.9)))));
            if(([&](V t)->V{return bool(t) ? t : V(v_ty > ((v_H - v_m) - (v_fs * V(0.5))));})(V(v_ty < (v_m + (v_fs * V(0.5)))))){
                (v_ty = (v_py - (v_sy * (v_k + (v_fs * V(0.9))))));
            }
            V v_tx = (V(v_sx < V(0)) ? v_cl({(v_px - v_k), v_m, ((v_W - v_m) - v_wt)}) : v_cl({((v_px + v_k) - v_wt), v_m, ((v_W - v_m) - v_wt)}));
            if(V(!v_hit({v_tx, (v_ty - (v_fs * V(0.6))), (v_tx + v_wt), (v_ty + (v_fs * V(0.6))), v_bb, V(0)}))){
                v_T({v_env, v_txt, v_tx, v_ty, v_fs, record({{L"a"_k, ((v_o * v_e) * V(0.9))}, {L"num"_k, (v_noNo({v_env}) ? V(0) : V(1))}})});
            }
            return {};
        })});
        return {};
    })});
    v_D({L"xnRemain"_v, L"残り時間"_v, L"Time Remaining"_v, list({L"glitch"_v, L"graphic"_v, L"emotional"_v}), V(0.9), L"counter"_v, formula([=](Arguments args69) mutable -> V {
        V v_env = args69[0];
        V v_bb = args69[1];
        V v_p = args69[2];
        V v_t = args69[3];
        V v_o = args69[4];
        V v_u = args69[5];
        if(v_noTime({v_env})){
            return V{};
        }
        V v_fs = v_FS({v_env});
        V v_dur = maximum({V(0.2), ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"cut"_k][L"dur"_k])});
        V v_rem = maximum({V(0), (v_dur - v_env[L"lt"_k])});
        V v_fr = v_cl({(v_rem / v_dur)});
        V v_w = (V(230) * v_u);
        V v_h = (v_fs * V(3.6));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_e = v_ein({v_t, V(0.45)});
        V v_hot = V(v_fr < V(0.22));
        V v_c = (v_hot ? v_ACC({v_env}) : v_env[L"sc"_k][L"fg"_k]);
        v_T({v_env, L"REMAIN"_v, v_sp[L"x"_k], (v_sp[L"y"_k] + (v_fs * V(0.45))), (v_fs * V(0.72)), record({{L"a"_k, ((v_A * v_e) * V(0.8))}, {L"tr"_k, V(0.16)}})});
        v_T({v_env, (L"-"_v + root[L"fmtTime"_k]({v_rem})), (v_sp[L"x"_k] + v_w), ((v_sp[L"y"_k] + (v_fs * V(1.6))) + (((V(1) - v_e) * v_fs) * V(0.4))), (v_fs * V(1.45)), record({{L"al"_k, L"right"_v}, {L"c"_k, v_c}, {L"a"_k, (v_A * v_e)}, {L"time"_k, V(1)}, {L"tr"_k, V(0.04)}})});
        V v_y = ((v_sp[L"y"_k] + v_h) - (v_fs * V(0.5)));
        V v_n = minimum({V(12), V(std::ceil((v_dur).number()))});
        V v_tk = list({});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_x = ((v_sp[L"x"_k] + v_w) - (v_w * minimum({V(1), (v_i / v_dur)})));
            v_tk.invoke(L"push"_k, {list({v_x, (v_y - (V(4) * v_u)), v_x, (v_y + (V(4) * v_u))})});
        }
        v_segs({v_env, v_tk, v_SUB({v_env}), maximum({V(1), v_u}), ((v_A * V(0.6)) * v_e)});
        v_segs({v_env, list({list({v_sp[L"x"_k], v_y, (v_sp[L"x"_k] + (v_w * v_e)), v_y})}), v_SUB({v_env}), maximum({V(1), v_u}), (v_A * V(0.35))});
        v_segs({v_env, list({list({((v_sp[L"x"_k] + v_w) - ((v_w * v_fr) * v_e)), v_y, (v_sp[L"x"_k] + v_w), v_y})}), v_c, maximum({V(2), (V(3) * v_u)}), v_A});
        v_dot({v_env, ((v_sp[L"x"_k] + v_w) - ((v_w * v_fr) * v_e)), v_y, (V(4) * v_u), v_c, v_A});
        return {};
    })});
    v_D({L"xnAsciiGauge"_v, L"文字ゲージ"_v, L"ASCII Gauge"_v, list({L"glitch"_v, L"graphic"_v, L"pop"_v}), V(1), L"bars"_v, formula([=](Arguments args70) mutable -> V {
        V v_env = args70[0];
        V v_bb = args70[1];
        V v_p = args70[2];
        V v_t = args70[3];
        V v_o = args70[4];
        V v_u = args70[5];
        V v_fs = (v_FS({v_env}) * V(1.05));
        V v_N = (V(12) + (V(4) * (v_p[L"n"_k] - V(1))));
        V v_cw = (v_fs * V(0.66));
        V v_dur = maximum({V(0.3), ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"cut"_k][L"dur"_k])});
        V v_pr = v_cl({((v_env[L"lt"_k] - V(0.2)) / maximum({V(0.2), ((v_dur * V(0.88)) - V(0.2))}))});
        V v_k = V(std::floor((((v_pr * v_N) + V(0.000001))).number()));
        V v_w = ((v_cw * (v_N + V(2))) + (v_fs * V(3.4)));
        V v_h = (v_fs * V(2.9));
        V v_sp = v_band({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_y = (v_sp[L"y"_k] + (v_fs * V(2.1)));
        V v_fillC = list({L"#"_v, L"="_v, L"|"_v, L"■"_v})[(v_p[L"v"_k] % V(4))];
        V v_ac = v_ACC({v_env});
        V v_spin = (V(v_pr >= V(1)) ? L"✓"_v : L"|/-\\"_v[(V(std::floor(((v_env[L"ltb"_k] * V(9))).number())) % V(4))]);
        v_T({v_env, v_spin, (v_sp[L"x"_k] + (v_cw * V(0.5))), (v_sp[L"y"_k] + (v_fs * V(0.6))), (v_fs * V(0.85)), record({{L"al"_k, L"center"_v}, {L"c"_k, v_ac}, {L"a"_k, (v_A * v_ein({v_t, V(0.3)}))}})});
        v_T({v_env, (V(v_pr >= V(1)) ? L"done"_v : L"rendering"_v), (v_sp[L"x"_k] + (v_cw * V(1.4))), (v_sp[L"y"_k] + (v_fs * V(0.6))), (v_fs * V(0.8)), record({{L"a"_k, (v_A * v_ein({v_t, V(0.3)}))}, {L"tr"_k, V(0.1)}})});
        for(V v_i = V(0); V(v_i < (v_N + V(2))); (v_i++)){
            verifyBudget();
            V v_e = v_ein({v_t, V(0.2), (v_i * V(0.018)), v_E[L"outCubic"_k]});
            if(V(v_e <= V(0))){
                continue;
            }
            V v_ch = (V(v_i == V(0)) ? L"["_v : (V(v_i == (v_N + V(1))) ? L"]"_v : (V((v_i - V(1)) < v_k) ? v_fillC : L"-"_v)));
            V v_on = ([&](V t)->V{return bool(t) ? V((v_i - V(1)) < v_k) : t;})(([&](V t)->V{return bool(t) ? V(v_i <= v_N) : t;})(V(v_i > V(0))));
            V v_hop = (([&](V t)->V{return bool(t) ? V(v_pr < V(1)) : t;})(([&](V t)->V{return bool(t) ? V((v_i - V(1)) == (v_k - V(1))) : t;})(v_on)) ? ((v_fs * V(0.3)) * V(std::exp((((-((v_pr * v_N) % V(1))) * V(5))).number()))) : V(0));
            v_T({v_env, v_ch, (v_sp[L"x"_k] + (v_cw * (v_i + V(0.5)))), (v_y - v_hop), v_fs, record({{L"al"_k, L"center"_v}, {L"tr"_k, V(0)}, {L"c"_k, (v_on ? v_ac : (([&](V t)->V{return bool(t) ? t : V(v_i == (v_N + V(1)));})(V(v_i == V(0))) ? v_env[L"sc"_k][L"fg"_k] : v_SUB({v_env})))}, {L"a"_k, ((v_A * v_e) * (([&](V t)->V{return bool(t) ? t : V(v_i == (v_N + V(1)));})(([&](V t)->V{return bool(t) ? t : V(v_i == V(0));})(v_on)) ? V(1) : V(0.6)))}})});
        }
        v_T({v_env, (v_pad2({(v_pr * V(100)), V(3)}) + L"%"_v), (v_sp[L"x"_k] + v_w), v_y, v_fs, record({{L"al"_k, L"right"_v}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, (v_A * v_ein({v_t, V(0.3), V(0.2)}))}, {L"num"_k, V(1)}})});
        return {};
    })});
    v_D({L"xnBreadcrumb"_v, L"パンくず"_v, L"Breadcrumb"_v, list({L"editorial"_v, L"graphic"_v, L"pop"_v}), V(1), L"arrows"_v, formula([=](Arguments args71) mutable -> V {
        V v_env = args71[0];
        V v_bb = args71[1];
        V v_p = args71[2];
        V v_t = args71[3];
        V v_o = args71[4];
        V v_u = args71[5];
        V v_fs = (v_FS({v_env}) * V(0.95));
        V v_mf = v_monoF({v_env});
        V v_bf = v_bodyF({v_env});
        V v_nn = v_noNo({v_env});
        V v_items = list({list({list({L"song"_v, L"lyrics"_v, L"home"_v, L"track"_v})[(v_p[L"v"_k] % V(4))], v_mf}), list({(v_nn ? L"verse"_v : (L"line "_v + v_pad2({((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))}))), v_mf}), list({(v_nn ? L"cut"_v : (L"cut "_v + v_pad2({((v_env[L"cut"_k][L"index"_k] | V(0)) + V(1))}))), v_mf}), list({v_clip({v_cutText({v_env}), V(7)}), v_bf})});
        V v_gap = (v_fs * V(1.5));
        V v_ws = v_items.invoke(L"map"_k, {formula([&](Arguments args72) mutable -> V {
            V item73 = args72[0];
            V v_s = item73[0u];
            V v_f = item73[1u];
            return v_tw({v_env, v_s, v_fs, v_f});
        })});
        V v_tot = (v_ws.invoke(L"reduce"_k, {formula([&](Arguments args74) mutable -> V {
            V v_a = args74[0];
            V v_b = args74[1];
            return (v_a + v_b);
        }), V(0)}) + (v_gap * (v_items[L"length"_k] - V(1))));
        V v_h = (v_fs * V(1.6));
        V v_sp = v_band({v_env, v_bb, v_tot, v_h, v_p, ((V(22) * v_u) + (v_bh({v_bb}) * V(0.05)))});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_y = (v_sp[L"y"_k] + (v_h / V(2)));
        V v_x = v_sp[L"x"_k];
        v_items.invoke(L"forEach"_k, {formula([&](Arguments args75) mutable -> V {
            V item76 = args75[0];
            V v_s = item76[0u];
            V v_f = item76[1u];
            V v_i = args75[1];
            V v_e = v_ein({v_t, V(0.35), (v_i * V(0.13))});
            V v_last = V(v_i == (v_items[L"length"_k] - V(1)));
            v_T({v_env, v_s, (v_x - (((V(1) - v_e) * V(14)) * v_u)), v_y, v_fs, record({{L"f"_k, v_f}, {L"a"_k, ((v_A * v_e) * (v_last ? V(1) : V(0.8)))}, {L"c"_k, (v_last ? v_env[L"sc"_k][L"fg"_k] : v_SUB({v_env}))}})});
            if(v_last){
                v_segs({v_env, list({list({v_x, (v_y + (v_fs * V(0.75))), (v_x + (v_ws[v_i] * v_ein({v_t, V(0.4), V(0.55)}))), (v_y + (v_fs * V(0.75)))})}), v_ACC({v_env}), maximum({V(1.5), (V(2) * v_u)}), v_A});
            }else{
                V v_cx = ((v_x + v_ws[v_i]) + (v_gap / V(2)));
                V v_k = (v_fs * V(0.24));
                v_stroke({v_env, list({list({(v_cx - (v_k * V(0.6))), (v_y - v_k)}), list({(v_cx + (v_k * V(0.6))), v_y}), list({(v_cx - (v_k * V(0.6))), (v_y + v_k)})}), v_ACC({v_env}), maximum({V(1), (V(1.4) * v_u)}), (v_A * v_e)});
            }
            (v_x += (v_ws[v_i] + v_gap));
            return {};
        })});
        return {};
    })});
    v_D({L"xnVersionTags"_v, L"版数タグ"_v, L"Version Tags"_v, list({L"pop"_v, L"graphic"_v, L"editorial"_v}), V(1), L"shapes"_v, formula([=](Arguments args77) mutable -> V {
        V v_env = args77[0];
        V v_bb = args77[1];
        V v_p = args77[2];
        V v_t = args77[3];
        V v_o = args77[4];
        V v_u = args77[5];
        V v_fs = (v_FS({v_env}) * V(0.9));
        V v_nn = v_noNo({v_env});
        V v_ln = ((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1));
        V v_ix = ((v_env[L"cut"_k][L"index"_k] | V(0)) + V(1));
        V v_ac = v_ACC({v_env});
        V v_word = list({L"draft"_v, L"final"_v, L"beta"_v, L"wip"_v, L"stable"_v, L"demo"_v})[(v_p[L"v"_k] % V(6))];
        V v_tags = (v_nn ? list({L"lyric.txt"_v, v_word, L"text"_v}).invoke(L"slice"_k, {V(0), (V(1) + v_p[L"n"_k])}) : list({(L"v"_v + string((V(1) + (v_ln % V(3)))) + L"."_v + string(v_pad2({v_ix}))), v_word, (L"take "_v + string(v_pad2({v_ln})))}).invoke(L"slice"_k, {V(0), (V(1) + v_p[L"n"_k])}));
        V v_ph = (v_fs * V(1.9));
        V v_px = (v_fs * V(0.8));
        V v_gap = (v_fs * V(0.55));
        V v_ws = v_tags.invoke(L"map"_k, {formula([&](Arguments args78) mutable -> V {
            V v_s = args78[0];
            return (v_tw({v_env, v_s, v_fs}) + (v_px * V(2)));
        })});
        V v_tot = (v_ws.invoke(L"reduce"_k, {formula([&](Arguments args79) mutable -> V {
            V v_a = args79[0];
            V v_b = args79[1];
            return (v_a + v_b);
        }), V(0)}) + (v_gap * (v_tags[L"length"_k] - V(1))));
        V v_sp = v_spot({v_env, v_bb, v_tot, v_ph, v_p, (V(20) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_x = v_sp[L"x"_k];
        v_tags.invoke(L"forEach"_k, {formula([&](Arguments args80) mutable -> V {
            V v_s = args80[0];
            V v_i = args80[1];
            V v_e = v_ein({v_t, V(0.4), (V(0.05) + (v_i * V(0.12))), formula([=](Arguments args81) mutable -> V {
                V v_z = args81[0];
                return v_E[L"outBack"_k]({v_z, V(1.4)});
            })});
            V v_w = (v_ws[v_i] * v_cl({v_e, V(0), V(1.06)}));
            V v_fill = V(v_i == ((v_p[L"accent"_k] ? V(0) : V(1)) % v_tags[L"length"_k]));
            v_rr({v_env, v_x, v_sp[L"y"_k], v_w, v_ph, (v_p[L"big"_k] ? (V(4) * v_u) : (v_ph / V(2))), (v_fill ? v_ac : V(nullptr)), (v_A * v_cl({(v_e * V(2))})), (v_fill ? V(nullptr) : v_SUB({v_env})), maximum({V(1), (V(1.2) * v_u)})});
            v_T({v_env, v_s, (v_x + (v_ws[v_i] / V(2))), (v_sp[L"y"_k] + (v_ph / V(2))), v_fs, record({{L"al"_k, L"center"_v}, {L"c"_k, (v_fill ? v_onC({v_env, v_ac}) : v_env[L"sc"_k][L"fg"_k])}, {L"a"_k, (v_A * v_ein({v_t, V(0.25), (V(0.2) + (v_i * V(0.12)))}))}, {L"num"_k, (v_nn ? V(0) : (V(v_i != V(1)) ? V(1) : V(0)))}})});
            (v_x += (v_ws[v_i] + v_gap));
            return {};
        })});
        return {};
    })});
    v_D({L"xnTooltip"_v, L"ヒント吹き出し"_v, L"Tooltip"_v, list({L"pop"_v, L"graphic"_v, L"editorial"_v}), V(0.9), L"leaders"_v, formula([=](Arguments args82) mutable -> V {
        V v_env = args82[0];
        V v_bb = args82[1];
        V v_p = args82[2];
        V v_t = args82[3];
        V v_o = args82[4];
        V v_u = args82[5];
        V item83 = v_env;
        V v_W = item83[L"W"_k];
        V v_H = item83[L"H"_k];
        V v_m = v_MG({v_env});
        V v_fs = (v_FS({v_env}) * V(0.9));
        V v_bf = v_bodyF({v_env});
        V v_rj = root[L"romaji"_k]({v_cutText({v_env}).invoke(L"replace"_k, {regex(L"[、。！？!?,.・「」]", L"g"), L" "_v}).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k)});
        V v_cj = v_hasCJK({v_cutText({v_env})});
        V v_txt = (V((v_p[L"v"_k] % V(3)) == V(0)) ? string(([&](V t)->V{return bool(t) ? t : L"display"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"display"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"display"_k]))).invoke(L"replace"_k, {regex(L"_", L"g"), L" "_v}) : (V((v_p[L"v"_k] % V(3)) == V(1)) ? (v_cj ? L"クリックして編集"_v : L"click to edit"_v) : (v_rj ? v_clip({v_rj, V(22)}) : (v_cj ? L"テキストレイヤー"_v : L"text layer"_v))));
        V v_w = (v_tw({v_env, v_txt, v_fs, v_bf}) + (v_fs * V(1.6)));
        V v_h = (v_fs * V(2));
        V v_tip = (V(9) * v_u);
        V v_gap = ((V(10) * v_u) + (v_bh({v_bb}) * V(0.04)));
        V v_below = V(!V(!v_p[L"low"_k]));
        if((v_below ? V((((v_bb[L"y1"_k] + v_gap) + v_tip) + v_h) > (v_H - v_m)) : V((((v_bb[L"y0"_k] - v_gap) - v_tip) - v_h) < v_m))){
            (v_below = V(!v_below));
        }
        V v_ok = (v_below ? V((((v_bb[L"y1"_k] + v_gap) + v_tip) + v_h) <= (v_H - (v_m * V(0.6)))) : V((((v_bb[L"y0"_k] - v_gap) - v_tip) - v_h) >= (v_m * V(0.6))));
        V v_A = (v_o * (v_ok ? V(1) : V(0.3)));
        V v_ax = v_cl({v_lerp({v_bb[L"x0"_k], v_bb[L"x1"_k], (v_p[L"right"_k] ? V(0.72) : V(0.28))}), (v_m + (V(20) * v_u)), ((v_W - v_m) - (V(20) * v_u))});
        V v_ay = (v_below ? (v_bb[L"y1"_k] + v_gap) : (v_bb[L"y0"_k] - v_gap));
        V v_e = v_ein({v_t, V(0.35), V(0.3), formula([=](Arguments args84) mutable -> V {
            V v_z = args84[0];
            return v_E[L"outBack"_k]({v_z, V(1.7)});
        })});
        if(V(v_e <= V(0))){
            return V{};
        }
        V v_bob = (((V(std::sin(((v_env[L"ltb"_k] * V(2.2))).number())) * V(2)) * v_u) * v_env[L"fx"_k][L"motion"_k]);
        V v_s = (v_below ? V(1) : (-V(1)));
        V v_x0 = v_cl({(v_ax - (v_w / V(2))), v_m, ((v_W - v_m) - v_w)});
        V v_ctx = v_env[L"ctx"_k];
        V v_c = v_env[L"sc"_k][L"fg"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_ax, (v_ay + v_bob)});
        v_ctx.invoke(L"scale"_k, {v_e, v_e});
        v_ctx.invoke(L"translate"_k, {(-v_ax), (-v_ay)});
        v_fillPoly({v_env, list({list({v_ax, v_ay}), list({(v_ax - (v_tip * V(0.8))), (v_ay + (v_s * (v_tip + V(1))))}), list({(v_ax + (v_tip * V(0.8))), (v_ay + (v_s * (v_tip + V(1))))})}), v_c, v_A});
        v_rr({v_env, v_x0, (v_below ? (v_ay + v_tip) : ((v_ay - v_tip) - v_h)), v_w, v_h, (V(5) * v_u), v_c, v_A});
        v_T({v_env, v_txt, (v_x0 + (v_w / V(2))), ((v_below ? (v_ay + v_tip) : ((v_ay - v_tip) - v_h)) + (v_h / V(2))), v_fs, record({{L"f"_k, v_bf}, {L"al"_k, L"center"_v}, {L"c"_k, v_onC({v_env, v_c})}, {L"a"_k, v_A}})});
        v_ctx.invoke(L"restore"_k);
        return {};
    })});
    v_D({L"xnSparkline"_v, L"スパークライン"_v, L"Sparkline"_v, list({L"editorial"_v, L"graphic"_v, L"calm"_v}), V(1.1), L"waveform"_v, formula([=](Arguments args85) mutable -> V {
        V v_env = args85[0];
        V v_bb = args85[1];
        V v_p = args85[2];
        V v_t = args85[3];
        V v_o = args85[4];
        V v_u = args85[5];
        V v_fs = (v_FS({v_env}) * V(0.85));
        V v_w = ((V(190) * v_u) + ((V(40) * v_u) * v_p[L"n"_k]));
        V v_gh = (V(46) * v_u);
        V v_h = (v_gh + (v_fs * V(1.6)));
        V v_n = V(18);
        V v_sp = v_spot({v_env, v_bb, (v_w + (v_fs * V(3.2))), v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_ac = v_ACC({v_env});
        V v_vals = list({});
        V v_lo = V(0);
        V v_hi = V(0);
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_v = (((V(0.5) + (V(0.42) * root[L"noise1"_k]({(v_i * V(0.55)), v_p[L"seed"_k]}))) + ((((v_i / v_n) - V(0.5)) * V(0.35)) * (v_p[L"right"_k] ? V(1) : (-V(1))))) + (root[L"rs"_k]({v_p[L"seed"_k], v_i, V(3)}) * V(0.07)));
            v_vals.invoke(L"push"_k, {v_v});
            if(V(v_v < v_vals[v_lo])){
                (v_lo = v_i);
            }
            if(V(v_v > v_vals[v_hi])){
                (v_hi = v_i);
            }
        }
        V v_mn = v_vals[v_lo];
        V v_mx = v_vals[v_hi];
        V v_Y = formula([=](Arguments args86) mutable -> V {
            V v_v = args86[0];
            return ((v_sp[L"y"_k] + (v_fs * V(1.4))) + (v_gh * (V(1) - ((v_v - v_mn) / maximum({V(0.001), (v_mx - v_mn)})))));
        });
        V v_X = formula([=](Arguments args87) mutable -> V {
            V v_i = args87[0];
            return (v_sp[L"x"_k] + ((v_w * v_i) / (v_n - V(1))));
        });
        V v_pts = v_vals.invoke(L"map"_k, {formula([&](Arguments args88) mutable -> V {
            V v_v = args88[0];
            V v_i = args88[1];
            return list({v_X({v_i}), v_Y({v_v})});
        })});
        V v_e = v_ein({v_t, V(0.8), V(0.1), v_E[L"inOutCubic"_k]});
        V v_head = v_part({v_pts, v_e});
        v_T({v_env, list({L"TREND"_v, L"PULSE"_v, L"MOOD"_v, L"TEMPO"_v})[(v_p[L"v"_k] % V(4))], v_sp[L"x"_k], (v_sp[L"y"_k] + (v_fs * V(0.5))), (v_fs * V(0.82)), record({{L"a"_k, (v_A * v_ein({v_t, V(0.3)}))}, {L"tr"_k, V(0.14)}})});
        v_stroke({v_env, list({list({v_sp[L"x"_k], ((v_sp[L"y"_k] + (v_fs * V(1.4))) + v_gh)}), list({(v_sp[L"x"_k] + (v_w * v_ein({v_t, V(0.4)}))), ((v_sp[L"y"_k] + (v_fs * V(1.4))) + v_gh)})}), v_SUB({v_env}), maximum({V(1), v_u}), (v_A * V(0.5)), record({{L"dash"_k, list({(V(2) * v_u), (V(4) * v_u)})}, {L"cap"_k, L"butt"_v}})});
        v_stroke({v_env, v_head, v_env[L"sc"_k][L"fg"_k], maximum({V(1.4), (V(2) * v_u)}), v_A});
        if(V(v_e > (v_lo / (v_n - V(1))))){
            v_ring({v_env, v_X({v_lo}), v_Y({v_mn}), (V(3.5) * v_u), v_SUB({v_env}), maximum({V(1), (V(1.2) * v_u)}), v_A});
        }
        if(V(v_e > (v_hi / (v_n - V(1))))){
            v_ring({v_env, v_X({v_hi}), v_Y({v_mx}), (V(3.5) * v_u), v_ac, maximum({V(1), (V(1.2) * v_u)}), v_A});
        }
        if(v_head[L"length"_k]){
            V v_q = v_head[(v_head[L"length"_k] - V(1))];
            V v_cur = (V(0.12) + (V(0.8) * v_cl({(V(1) - (((v_q[V(1)] - v_sp[L"y"_k]) - (v_fs * V(1.4))) / v_gh))})));
            v_dot({v_env, v_q[V(0)], v_q[V(1)], (V(4) * v_u), v_ac, v_A});
            v_T({v_env, (v_cur * V(100)).invoke(L"toFixed"_k, {V(1)}), ((v_sp[L"x"_k] + v_w) + (v_fs * V(0.5))), v_cl({v_q[V(1)], (v_sp[L"y"_k] + (v_fs * V(1.4))), ((v_sp[L"y"_k] + (v_fs * V(1.4))) + v_gh)}), v_fs, record({{L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, (v_A * v_ein({v_t, V(0.3), V(0.2)}))}, {L"num"_k, V(1)}})});
        }
        return {};
    })});
    v_D({L"xnVowels"_v, L"母音グラフ"_v, L"Vowel Chart"_v, list({L"editorial"_v, L"graphic"_v, L"pop"_v}), V(0.9), L"bars"_v, formula([=](Arguments args89) mutable -> V {
        V v_env = args89[0];
        V v_bb = args89[1];
        V v_p = args89[2];
        V v_t = args89[3];
        V v_o = args89[4];
        V v_u = args89[5];
        V v_g = v_glyphs({v_lineText({v_env}).invoke(L"toLowerCase"_k)}).invoke(L"filter"_k, {formula([&](Arguments args90) mutable -> V {
            V v_c = args90[0];
            return V(!([&](V t)->V{return bool(t) ? root[L"isPunct"_k]({v_c}) : t;})(root[L"isPunct"_k]));
        })});
        if(V(!v_g[L"length"_k])){
            return V{};
        }
        V v_cv = record({{L"a"_k, V(0)}, {L"i"_k, V(0)}, {L"u"_k, V(0)}, {L"e"_k, V(0)}, {L"o"_k, V(0)}});
        V v_tot = V(0);
        V sourceentry91 = v_g;
        for(V entry91 : sourceentry91.each()){
            verifyBudget();
            V v_c = entry91;
            V v_r = (([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_c});})(root[L"isHira"_k]({v_c})) ? root[L"romaji"_k]({v_c}) : (regex(L"[a-z]", L"").invoke(L"test"_k, {v_c}) ? v_c : V(nullptr)));
            if(v_r){
                V sourceentry92 = v_r;
                for(V entry92 : sourceentry92.each()){
                    verifyBudget();
                    V v_ch = entry92;
                    if(V((v_cv[v_ch]).present())){
                        (v_cv.at(v_ch)++);
                        (v_tot++);
                    }
                }
            }
        }
        V v_rows;
        V v_vow = V(v_tot >= V(2));
        if(v_vow){
            (v_rows = list({L"a"_v, L"i"_v, L"u"_v, L"e"_v, L"o"_v}).invoke(L"map"_k, {formula([&](Arguments args93) mutable -> V {
                V v_v = args93[0];
                return list({v_v.invoke(L"toUpperCase"_k), v_cv[v_v]});
            })}));
        }else{
            V v_map = cache();
            v_g.invoke(L"forEach"_k, {formula([&](Arguments args94) mutable -> V {
                V v_c = args94[0];
                return v_map.invoke(L"set"_k, {v_c, (([&](V t)->V{return bool(t) ? t : V(0);})(v_map.invoke(L"get"_k, {v_c})) + V(1))});
            })});
            (v_rows = flatten({v_map.invoke(L"entries"_k)}).invoke(L"sort"_k, {formula([&](Arguments args95) mutable -> V {
                V v_x = args95[0];
                V v_y = args95[1];
                return (v_y[V(1)] - v_x[V(1)]);
            })}).invoke(L"slice"_k, {V(0), (V(3) + v_p[L"n"_k])}));
        }
        V v_mx = maximum(flatten({list({V(1)}), v_rows.invoke(L"map"_k, {formula([&](Arguments args96) mutable -> V {
            V v_r = args96[0];
            return v_r[V(1)];
        })})}).items());
        V v_top = v_rows.invoke(L"findIndex"_k, {formula([&](Arguments args97) mutable -> V {
            V v_r = args97[0];
            return V(v_r[V(1)] == v_mx);
        })});
        V v_fs = v_FS({v_env});
        V v_f = (v_vow ? v_monoF({v_env}) : v_bodyF({v_env}));
        V v_rh = (v_fs * V(1.45));
        V v_barW = (V(150) * v_u);
        V v_w = (((v_fs * V(1.6)) + v_barW) + (v_fs * V(1.8)));
        V v_h = (v_rows[L"length"_k] * v_rh);
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_x0 = (v_sp[L"x"_k] + (v_fs * V(1.6)));
        v_segs({v_env, list({list({(v_x0 - (V(4) * v_u)), v_sp[L"y"_k], (v_x0 - (V(4) * v_u)), (v_sp[L"y"_k] + (v_h * v_ein({v_t, V(0.4)})))})}), v_SUB({v_env}), maximum({V(1), v_u}), (v_A * V(0.7))});
        v_rows.invoke(L"forEach"_k, {formula([&](Arguments args98) mutable -> V {
            V item99 = args98[0];
            V v_c = item99[0u];
            V v_n = item99[1u];
            V v_i = args98[1];
            V v_e = v_ein({v_t, V(0.5), (V(0.1) + (v_i * V(0.07)))});
            V v_y = (v_sp[L"y"_k] + (v_rh * (v_i + V(0.5))));
            V v_bwd = (maximum({(V(2) * v_u), (v_barW * (v_n / v_mx))}) * v_e);
            v_T({v_env, v_c, (v_sp[L"x"_k] + (v_fs * V(0.6))), v_y, v_fs, record({{L"f"_k, v_f}, {L"al"_k, L"center"_v}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, ((v_A * v_cl({(v_e * V(2))})) * V(0.9))}, {L"tr"_k, V(0)}})});
            v_box({v_env, v_x0, (v_y - (v_rh * V(0.26))), v_bwd, (v_rh * V(0.52)), (V(v_i == v_top) ? v_ACC({v_env}) : v_SUB({v_env})), (v_A * (V(v_i == v_top) ? V(1) : V(0.55)))});
            v_T({v_env, string(round((v_n * v_e))), ((v_x0 + v_bwd) + (v_fs * V(0.4))), v_y, (v_fs * V(0.85)), record({{L"a"_k, (v_A * v_e)}, {L"num"_k, V(1)}})});
            return {};
        })});
        return {};
    })});
    v_D({L"xnLegend"_v, L"凡例"_v, L"Chart Legend"_v, list({L"editorial"_v, L"graphic"_v, L"calm"_v}), V(1), L"leaders"_v, formula([=](Arguments args100) mutable -> V {
        V v_env = args100[0];
        V v_bb = args100[1];
        V v_p = args100[2];
        V v_t = args100[3];
        V v_o = args100[4];
        V v_u = args100[5];
        V v_txt = v_cutText({v_env});
        V v_g = v_glyphs({v_txt});
        if(V(!v_g[L"length"_k])){
            return V{};
        }
        V v_labs;
        V v_wds = v_txt.invoke(L"split"_k, {L" "_v}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
        if(V(v_wds[L"length"_k] >= V(2))){
            V v_k = minimum({V(3), v_wds[L"length"_k]});
            V v_per = V(std::ceil(((v_wds[L"length"_k] / v_k)).number()));
            (v_labs = list({}));
            for(V v_i = V(0); V(v_i < v_wds[L"length"_k]); (v_i += v_per)){
                verifyBudget();
                v_labs.invoke(L"push"_k, {v_wds.invoke(L"slice"_k, {v_i, (v_i + v_per)}).invoke(L"join"_k, {L" "_v})});
            }
        }else{
            V v_k = minimum({V(3), v_g[L"length"_k]});
            V v_per = V(std::ceil(((v_g[L"length"_k] / v_k)).number()));
            (v_labs = list({}));
            for(V v_i = V(0); V(v_i < v_g[L"length"_k]); (v_i += v_per)){
                verifyBudget();
                v_labs.invoke(L"push"_k, {v_g.invoke(L"slice"_k, {v_i, (v_i + v_per)}).invoke(L"join"_k, {L""_v})});
            }
        }
        (v_labs = v_labs.invoke(L"slice"_k, {V(0), V(3)}).invoke(L"map"_k, {formula([&](Arguments args101) mutable -> V {
            V v_s = args101[0];
            return v_clip({v_s, V(9)});
        })}));
        V v_fs = (v_FS({v_env}) * V(0.95));
        V v_bf = v_bodyF({v_env});
        V v_rh = (v_fs * V(1.7));
        V v_sw = (V(34) * v_u);
        V v_pd = (v_p[L"big"_k] ? (v_fs * V(0.8)) : V(0));
        V v_w = (((v_sw + (v_fs * V(0.7))) + maximum(flatten({v_labs.invoke(L"map"_k, {formula([&](Arguments args102) mutable -> V {
            V v_s = args102[0];
            return v_tw({v_env, v_s, v_fs, v_bf});
        })})}).items())) + (v_pd * V(2)));
        V v_h = ((v_labs[L"length"_k] * v_rh) + (v_pd * V(2)));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_cols = list({v_env[L"sc"_k][L"fg"_k], v_ACC({v_env}), v_ACC2({v_env})});
        if(v_p[L"big"_k]){
            v_rr({v_env, v_sp[L"x"_k], v_sp[L"y"_k], v_w, v_h, (V(3) * v_u), V(nullptr), ((v_A * V(0.6)) * v_ein({v_t, V(0.3)})), v_SUB({v_env}), maximum({V(1), v_u})});
        }
        v_labs.invoke(L"forEach"_k, {formula([&](Arguments args103) mutable -> V {
            V v_s = args103[0];
            V v_i = args103[1];
            V v_e = v_ein({v_t, V(0.45), (V(0.08) + (v_i * V(0.12)))});
            V v_y = ((v_sp[L"y"_k] + v_pd) + (v_rh * (v_i + V(0.5))));
            V v_x = (v_sp[L"x"_k] + v_pd);
            V v_k = ((v_i + v_p[L"v"_k]) % V(3));
            if(V(v_k == V(0))){
                v_segs({v_env, list({list({v_x, v_y, (v_x + (v_sw * v_e)), v_y})}), v_cols[v_i], maximum({V(2), (V(2.6) * v_u)}), v_A});
            }else{
                if(V(v_k == V(1))){
                    v_stroke({v_env, list({list({v_x, v_y}), list({(v_x + (v_sw * v_e)), v_y})}), v_cols[v_i], maximum({V(2), (V(2.6) * v_u)}), v_A, record({{L"dash"_k, list({(V(6) * v_u), (V(4) * v_u)})}, {L"cap"_k, L"butt"_v}})});
                }else{
                    v_segs({v_env, list({list({v_x, v_y, (v_x + (v_sw * v_e)), v_y})}), v_cols[v_i], maximum({V(1), (V(1.2) * v_u)}), v_A});
                    v_dot({v_env, (v_x + ((v_sw * V(0.5)) * v_e)), v_y, ((V(4.5) * v_u) * v_e), v_cols[v_i], v_A});
                }
            }
            v_T({v_env, v_s, (((v_x + v_sw) + (v_fs * V(0.7))) + (((V(1) - v_e) * V(8)) * v_u)), v_y, v_fs, record({{L"f"_k, v_bf}, {L"a"_k, ((v_A * v_e) * V(0.9))}})});
            return {};
        })});
        return {};
    })});
    v_D({L"xnAxes"_v, L"グラフ軸"_v, L"Chart Axes"_v, list({L"editorial"_v, L"graphic"_v, L"calm"_v}), V(1), L"grid"_v, formula([=](Arguments args104) mutable -> V {
        V v_env = args104[0];
        V v_bb = args104[1];
        V v_p = args104[2];
        V v_t = args104[3];
        V v_o = args104[4];
        V v_u = args104[5];
        V item105 = v_env;
        V v_W = item105[L"W"_k];
        V v_H = item105[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.5));
        V v_fs = (v_FS({v_env}) * V(0.78));
        V v_pd = ((V(18) * v_u) + (minimum({v_bw({v_bb}), v_bh({v_bb})}) * V(0.1)));
        V v_c = (v_p[L"accent"_k] ? v_ACC({v_env}) : v_env[L"sc"_k][L"fg"_k]);
        V v_lw = maximum({V(1), (V(1.4) * v_u)});
        V v_ox = maximum({v_m, (v_bb[L"x0"_k] - v_pd)});
        V v_oy = minimum({((v_H - v_m) - (v_fs * V(1.7))), (v_bb[L"y1"_k] + v_pd)});
        V v_xe = minimum({(v_W - v_m), (v_bb[L"x1"_k] + (v_pd * V(1.7)))});
        V v_ye = maximum({v_m, (v_bb[L"y0"_k] - (v_pd * V(1.7)))});
        if(([&](V t)->V{return bool(t) ? t : V(v_ox > (v_bb[L"x0"_k] - (V(4) * v_u)));})(V(v_oy < (v_bb[L"y1"_k] + (V(4) * v_u))))){
            return V{};
        }
        V v_e1 = v_ein({v_t, V(0.5), V(0), v_E[L"inOutCubic"_k]});
        V v_e2 = v_ein({v_t, V(0.5), V(0.12), v_E[L"inOutCubic"_k]});
        V v_ah = (V(6) * v_u);
        V v_xx = v_lerp({v_ox, v_xe, v_e1});
        V v_yy = v_lerp({v_oy, v_ye, v_e2});
        v_segs({v_env, list({list({v_ox, v_oy, v_xx, v_oy}), list({v_ox, v_oy, v_ox, v_yy})}), v_c, v_lw, v_o});
        v_stroke({v_env, list({list({(v_xx - v_ah), (v_oy - (v_ah * V(0.7)))}), list({v_xx, v_oy}), list({(v_xx - v_ah), (v_oy + (v_ah * V(0.7)))})}), v_c, v_lw, (v_o * v_cl({(v_e1 * V(3))}))});
        v_stroke({v_env, list({list({(v_ox - (v_ah * V(0.7))), (v_yy + v_ah)}), list({v_ox, v_yy}), list({(v_ox + (v_ah * V(0.7))), (v_yy + v_ah)})}), v_c, v_lw, (v_o * v_cl({(v_e2 * V(3))}))});
        V v_n = maximum({V(1), minimum({v_glyphs({v_cutText({v_env})})[L"length"_k], V(12), V(std::floor(((v_bw({v_bb}) / (v_fs * V(1.5)))).number()))})});
        V v_tk = list({});
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_x = (v_bb[L"x0"_k] + ((v_bw({v_bb}) * (v_i + V(0.5))) / v_n));
            if(V(v_x > v_xx)){
                break;
            }
            v_tk.invoke(L"push"_k, {list({v_x, v_oy, v_x, (v_oy + (V(6) * v_u))})});
            if(([&](V t)->V{return bool(t) ? t : V((v_i % V(2)) == V(0));})(V(v_n <= V(8)))){
                v_T({v_env, string((v_i + V(1))), v_x, ((v_oy + (V(6) * v_u)) + (v_fs * V(0.8))), v_fs, record({{L"al"_k, L"center"_v}, {L"a"_k, ((v_o * v_ein({v_t, V(0.3), (V(0.25) + (v_i * V(0.03)))})) * V(0.85))}, {L"num"_k, V(1)}})});
            }
        }
        for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
            verifyBudget();
            V v_y = v_lerp({v_bb[L"y1"_k], v_bb[L"y0"_k], (v_i / V(2))});
            if(V(v_y >= v_yy)){
                v_tk.invoke(L"push"_k, {list({v_ox, v_y, (v_ox - (V(6) * v_u)), v_y})});
            }
        }
        v_segs({v_env, v_tk, v_c, v_lw, (v_o * V(0.9))});
        V v_cj = v_hasCJK({v_cutText({v_env})});
        V v_bf = v_bodyF({v_env});
        V v_e3 = v_ein({v_t, V(0.35), V(0.45)});
        V v_tx = (v_cj ? list({L"とき"_v, L"ことば"_v}) : list({L"time"_v, L"words"_v}));
        V v_ty = (v_cj ? list({L"想い"_v, L"声"_v}) : list({L"feeling"_v, L"voice"_v}));
        if(V((v_xe - v_bb[L"x1"_k]) > (V(10) * v_u))){
            v_T({v_env, v_tx[(v_p[L"v"_k] % V(2))], v_xe, (v_oy - (v_fs * V(0.9))), v_fs, record({{L"f"_k, v_bf}, {L"al"_k, L"right"_v}, {L"a"_k, ((v_o * v_e3) * V(0.9))}})});
        }
        if(V((v_bb[L"y0"_k] - v_ye) > (v_fs * V(1.7)))){
            v_T({v_env, v_ty[(v_p[L"v"_k] % V(2))], (v_ox + (V(9) * v_u)), (v_ye + (v_fs * V(0.6))), v_fs, record({{L"f"_k, v_bf}, {L"a"_k, ((v_o * v_e3) * V(0.9))}})});
        }
        return {};
    }), L"front"_v});
    v_D({L"xnLevelMeter"_v, L"レベルメーター"_v, L"Level Meter"_v, list({L"graphic"_v, L"glitch"_v, L"pop"_v}), V(1), L"waveform"_v, formula([=](Arguments args106) mutable -> V {
        V v_env = args106[0];
        V v_bb = args106[1];
        V v_p = args106[2];
        V v_t = args106[3];
        V v_o = args106[4];
        V v_u = args106[5];
        V v_fs = (v_FS({v_env}) * V(0.8));
        V v_N = V(16);
        V v_sw = (V(12) * v_u);
        V v_sg = (V(4) * v_u);
        V v_shh = (V(12) * v_u);
        V v_rg = (V(8) * v_u);
        V v_lab = (v_fs * V(1.4));
        V v_w = (v_lab + (v_N * (v_sw + v_sg)));
        V v_h = (((v_shh * V(2)) + v_rg) + (v_fs * V(1.6)));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_e = v_ein({v_t, V(0.45)});
        V v_ac = v_ACC({v_env});
        V v_x0 = (v_sp[L"x"_k] + v_lab);
        V v_lvl = formula([=](Arguments args107) mutable -> V {
            V v_ch = args107[0];
            V v_tt = args107[1];
            return v_cl({((([&](V t)->V{return bool(t) ? V(v_tt == v_env[L"ltb"_k]) : t;})(V((v_env[L"energy"_k]).present())) ? ((v_env[L"energy"_k] * (v_ch ? V(0.92) : V(1))) + (root[L"rs"_k]({v_p[L"seed"_k], v_ch, v_env[L"step"_k]}) * V(0.04))) : ((V(0.52) + (V(0.36) * root[L"noise1"_k]({((v_tt * V(3.1)) + (v_ch * V(7.3))), (v_p[L"seed"_k] + v_ch)}))) + (V(0.1) * V(std::sin((((v_tt * V(9)) + v_ch)).number()))))) * v_e)});
        });
        for(V v_ch = V(0); V(v_ch < V(2)); (v_ch++)){
            verifyBudget();
            V v_y = (v_sp[L"y"_k] + (v_ch * (v_shh + v_rg)));
            V v_L = v_lvl({v_ch, v_env[L"ltb"_k]});
            V v_k = round((v_L * v_N));
            V v_pk = v_L;
            for(V v_j = V(1); V(v_j <= V(6)); (v_j++)){
                verifyBudget();
                (v_pk = maximum({v_pk, (v_lvl({v_ch, (v_env[L"ltb"_k] - (v_j * V(0.07)))}) - (v_j * V(0.02)))}));
            }
            V v_pi = minimum({(v_N - V(1)), round((v_pk * v_N))});
            v_T({v_env, (v_ch ? L"R"_v : L"L"_v), v_sp[L"x"_k], (v_y + (v_shh / V(2))), v_fs, record({{L"a"_k, (v_A * v_e)}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}})});
            V v_nShow = V(std::ceil(((v_N * v_e)).number()));
            for(V v_i = V(0); V(v_i < v_nShow); (v_i++)){
                verifyBudget();
                V v_on = V(v_i < v_k);
                V v_hotc = V(v_i >= (v_N * V(0.75)));
                v_box({v_env, (v_x0 + (v_i * (v_sw + v_sg))), v_y, v_sw, v_shh, (v_on ? (v_hotc ? v_ac : v_env[L"sc"_k][L"fg"_k]) : v_SUB({v_env})), (v_A * (v_on ? V(1) : V(0.22)))});
            }
            if(V(v_pi >= v_k)){
                v_box({v_env, (v_x0 + (v_pi * (v_sw + v_sg))), v_y, v_sw, v_shh, (V(v_pi >= (v_N * V(0.75))) ? v_ac : v_env[L"sc"_k][L"fg"_k]), (v_A * V(0.9))});
            }
        }
        V v_ys = (((v_sp[L"y"_k] + (v_shh * V(2))) + v_rg) + (v_fs * V(0.95)));
        list({list({L"-24"_v, V(0.2)}), list({L"-12"_v, V(0.5)}), list({L"-6"_v, V(0.75)}), list({L"0"_v, V(1)})}).invoke(L"forEach"_k, {formula([&](Arguments args108) mutable -> V {
            V item109 = args108[0];
            V v_s = item109[0u];
            V v_f = item109[1u];
            return v_T({v_env, v_s, (v_x0 + (((v_N * (v_sw + v_sg)) - v_sg) * v_f)), v_ys, (v_fs * V(0.85)), record({{L"al"_k, (V(v_f == V(1)) ? L"right"_v : L"center"_v)}, {L"a"_k, ((v_A * v_e) * V(0.8))}, {L"num"_k, V(1)}})});
        })});
        if(v_noNo({v_env})){
            v_T({v_env, L"dB"_v, v_x0, v_ys, (v_fs * V(0.85)), record({{L"a"_k, ((v_A * v_e) * V(0.8))}})});
        }
        return {};
    })});
    v_D({L"xnTimeline"_v, L"タイムライン"_v, L"Timeline Tracks"_v, list({L"graphic"_v, L"glitch"_v, L"editorial"_v}), V(1), L"bars"_v, formula([=](Arguments args110) mutable -> V {
        V v_env = args110[0];
        V v_bb = args110[1];
        V v_p = args110[2];
        V v_t = args110[3];
        V v_o = args110[4];
        V v_u = args110[5];
        V v_fs = (v_FS({v_env}) * V(0.72));
        V v_nT = (V(2) + (V(v_p[L"n"_k] > V(1)) ? V(1) : V(0)));
        V v_th = (V(15) * v_u);
        V v_tg = (V(6) * v_u);
        V v_lab = (v_fs * V(2));
        V v_w = (V(340) * v_u);
        V v_ruler = (V(13) * v_u);
        V v_h = (v_ruler + (v_nT * (v_th + v_tg)));
        V v_sp = v_spot({v_env, v_bb, (v_w + v_lab), v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_x0 = (v_sp[L"x"_k] + v_lab);
        V v_ac = v_ACC({v_env});
        V v_e = v_ein({v_t, V(0.5)});
        V v_tk = list({});
        for(V v_i = V(0); V(v_i <= V(30)); (v_i++)){
            verifyBudget();
            V v_x = (v_x0 + ((v_w * v_i) / V(30)));
            if(V(v_x > (v_x0 + (v_w * v_e)))){
                break;
            }
            v_tk.invoke(L"push"_k, {list({v_x, ((v_sp[L"y"_k] + v_ruler) - (V(3) * v_u)), v_x, ((v_sp[L"y"_k] + v_ruler) - (((v_i % V(5)) ? V(6) : V(10)) * v_u))})});
        }
        v_segs({v_env, v_tk, v_SUB({v_env}), maximum({V(1), v_u}), (v_A * V(0.6))});
        V v_c0 = V(0.3);
        V v_c1 = V(0.7);
        for(V v_k = V(0); V(v_k < v_nT); (v_k++)){
            verifyBudget();
            V v_y = ((v_sp[L"y"_k] + v_ruler) + (v_k * (v_th + v_tg)));
            v_T({v_env, list({L"V1"_v, L"A1"_v, L"A2"_v})[v_k], v_sp[L"x"_k], (v_y + (v_th / V(2))), v_fs, record({{L"a"_k, ((v_A * v_e) * V(0.8))}, {L"num"_k, V(1)}})});
            V v_x = (root[L"r"_k]({v_p[L"seed"_k], v_k, V(1)}) * V(0.08));
            V v_i = V(0);
            while(([&](V t)->V{return bool(t) ? V(v_i < V(6)) : t;})(V(v_x < V(0.98)))){
                verifyBudget();
                V v_len = minimum({(V(1) - v_x), (V(0.14) + (root[L"r"_k]({v_p[L"seed"_k], v_k, v_i, V(2)}) * V(0.26)))});
                V v_cur = ([&](V t)->V{return bool(t) ? V(v_i == V(1)) : t;})(V(v_k == V(0)));
                V v_ee = v_ein({v_t, V(0.45), ((V(0.05) + (v_i * V(0.05))) + (v_k * V(0.04)))});
                V v_off = (((V(1) - v_ee) * V(40)) * v_u);
                if(v_cur){
                    (v_c0 = v_x);
                    (v_c1 = (v_x + v_len));
                }
                v_rr({v_env, ((v_x0 + (v_x * v_w)) + v_off), v_y, maximum({V(2), ((v_len * v_w) - (V(3) * v_u))}), v_th, (V(2.5) * v_u), (v_cur ? v_ac : (v_k ? v_SUB({v_env}) : v_env[L"sc"_k][L"fg"_k])), ((v_A * v_ee) * (v_cur ? V(0.95) : (v_k ? V(0.3) : V(0.38))))});
                (v_x += (v_len + V(0.012)));
                (v_i++);
            }
        }
        V v_pr = v_cl({(v_env[L"lt"_k] / maximum({V(0.2), ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"cut"_k][L"dur"_k])}))});
        V v_px = (v_x0 + ((v_w * v_lerp({v_c0, v_c1, v_pr})) * v_e));
        V v_c = v_env[L"sc"_k][L"fg"_k];
        v_segs({v_env, list({list({v_px, ((v_sp[L"y"_k] + v_ruler) - (V(2) * v_u)), v_px, ((v_sp[L"y"_k] + v_h) - v_tg)})}), v_c, maximum({V(1.2), (V(1.6) * v_u)}), v_A});
        v_fillPoly({v_env, list({list({(v_px - (V(5) * v_u)), v_sp[L"y"_k]}), list({(v_px + (V(5) * v_u)), v_sp[L"y"_k]}), list({(v_px + (V(5) * v_u)), (v_sp[L"y"_k] + (V(5) * v_u))}), list({v_px, ((v_sp[L"y"_k] + v_ruler) - (V(2) * v_u))}), list({(v_px - (V(5) * v_u)), (v_sp[L"y"_k] + (V(5) * v_u))})}), v_c, (v_A * v_e)});
        return {};
    })});
    v_D({L"xnTrackList"_v, L"曲順リスト"_v, L"Track List"_v, list({L"pop"_v, L"graphic"_v, L"editorial"_v}), V(1), L"leaders"_v, formula([=](Arguments args111) mutable -> V {
        V v_env = args111[0];
        V v_bb = args111[1];
        V v_p = args111[2];
        V v_t = args111[3];
        V v_o = args111[4];
        V v_u = args111[5];
        V v_fs = (v_FS({v_env}) * V(0.9));
        V v_bf = v_bodyF({v_env});
        V v_rows = (V(3) + (V(v_p[L"n"_k] > V(2)) ? V(1) : V(0)));
        V v_rh = (v_fs * V(1.9));
        V v_w = (V(290) * v_u);
        V v_h = (v_rows * v_rh);
        V v_cur = V(1);
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_ac = v_ACC({v_env});
        V v_base = ((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1));
        V v_nx = (v_fs * V(1.9));
        for(V v_i = V(0); V(v_i < v_rows); (v_i++)){
            verifyBudget();
            V v_e = v_ein({v_t, V(0.4), (v_i * V(0.08))});
            V v_y = (v_sp[L"y"_k] + (v_rh * (v_i + V(0.5))));
            V v_dx = (((V(1) - v_e) * V(18)) * v_u);
            V v_is = V(v_i == v_cur);
            if(V(v_i > V(0))){
                v_segs({v_env, list({list({v_sp[L"x"_k], (v_sp[L"y"_k] + (v_rh * v_i)), (v_sp[L"x"_k] + (v_w * v_e)), (v_sp[L"y"_k] + (v_rh * v_i))})}), v_SUB({v_env}), maximum({V(1), (V(0.8) * v_u)}), (v_A * V(0.3))});
            }
            if(v_is){
                V v_b = list({});
                for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                    verifyBudget();
                    V v_hh = ((v_fs * (V(0.25) + (V(0.6) * V(std::abs((V(std::sin((((v_env[L"ltb"_k] * (V(5) + (v_k * V(1.7)))) + (v_k * V(2)))).number()))).number()))))) * v_e);
                    v_b.invoke(L"push"_k, {list({((v_sp[L"x"_k] + ((v_k * V(5)) * v_u)) + (V(1.5) * v_u)), (v_y + (v_fs * V(0.45))), ((v_sp[L"x"_k] + ((v_k * V(5)) * v_u)) + (V(1.5) * v_u)), ((v_y + (v_fs * V(0.45))) - v_hh)})});
                }
                v_segs({v_env, v_b, v_ac, (V(3) * v_u), v_A});
                v_T({v_env, v_clip({v_lineText({v_env}), (v_hasCJK({v_lineText({v_env})}) ? V(11) : V(20))}), ((v_sp[L"x"_k] + v_nx) + v_dx), v_y, v_fs, record({{L"f"_k, v_bf}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, ((v_A * v_e) * V(0.95))}, {L"tr"_k, V(0.04)}})});
            }else{
                v_T({v_env, v_pad2({maximum({V(1), ((v_base - v_cur) + v_i)})}), (v_sp[L"x"_k] + v_dx), v_y, (v_fs * V(0.85)), record({{L"a"_k, ((v_A * v_e) * V(0.7))}, {L"num"_k, V(1)}})});
                v_rr({v_env, ((v_sp[L"x"_k] + v_nx) + v_dx), (v_y - (v_fs * V(0.22))), ((v_w * (V(0.25) + (V(0.3) * root[L"r"_k]({v_p[L"seed"_k], v_i, V(5)})))) * v_e), (v_fs * V(0.44)), (v_fs * V(0.22)), v_SUB({v_env}), (v_A * V(0.32))});
            }
            v_T({v_env, (L""_v + string((V(2) + (root[L"h"_k]({v_p[L"seed"_k], v_i, V(7)}) % V(3)))) + L":"_v + string(v_pad2({(root[L"h"_k]({v_p[L"seed"_k], v_i, V(8)}) % V(60))}))), (v_sp[L"x"_k] + v_w), v_y, (v_fs * V(0.82)), record({{L"al"_k, L"right"_v}, {L"a"_k, ((v_A * v_e) * (v_is ? V(0.9) : V(0.55)))}, {L"time"_k, V(1)}})});
        }
        return {};
    })});
    V v_STAR = formula([=](Arguments ) mutable -> V {
        V v_a = list({});
        for(V v_i = V(0); V(v_i < V(10)); (v_i++)){
            verifyBudget();
            V v_an = (((-V(90)) * v_DEG) + ((v_i * v_TAU) / V(10)));
            V v_r = ((v_i % V(2)) ? V(0.42) : V(1));
            v_a.invoke(L"push"_k, {list({(V(std::cos((v_an).number())) * v_r), (V(std::sin((v_an).number())) * v_r)})});
        }
        return v_a;
    })({});
    v_D({L"xnStars"_v, L"星評価"_v, L"Star Rating"_v, list({L"pop"_v, L"emotional"_v, L"editorial"_v}), V(0.8), L"shapes"_v, formula([=](Arguments args113) mutable -> V {
        V v_env = args113[0];
        V v_bb = args113[1];
        V v_p = args113[2];
        V v_t = args113[3];
        V v_o = args113[4];
        V v_u = args113[5];
        V v_R = ((V(13) * v_u) + ((V(3) * v_u) * v_p[L"n"_k]));
        V v_gap = (v_R * V(2.35));
        V v_fs = v_FS({v_env});
        V v_rating = (V(3.5) + ((root[L"h"_k]({v_p[L"seed"_k], V(3)}) % V(4)) * V(0.5)));
        V v_nn = v_noNo({v_env});
        V v_w = (((v_gap * V(4)) + (v_R * V(2))) + (v_nn ? V(0) : (v_fs * V(2.4))));
        V v_h = (v_R * V(2.1));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(20) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_ac = v_ACC({v_env});
        V v_ctx = v_env[L"ctx"_k];
        for(V v_i = V(0); V(v_i < V(5)); (v_i++)){
            verifyBudget();
            V v_cx = ((v_sp[L"x"_k] + v_R) + (v_i * v_gap));
            V v_cy = ((v_sp[L"y"_k] + (v_h / V(2))) + (v_R * V(0.06)));
            V v_e = v_ein({v_t, V(0.35), (v_i * V(0.06)), formula([=](Arguments args114) mutable -> V {
                V v_z = args114[0];
                return v_E[L"outBack"_k]({v_z, V(1.6)});
            })});
            if(V(v_e <= V(0))){
                continue;
            }
            V v_ft = (V(0.45) + (v_i * V(0.16)));
            V v_f = (v_cl({(v_rating - v_i)}) * v_cl({((v_t - v_ft) / V(0.12))}));
            V v_pop = (V(1) + (V(0.35) * V(std::sin(((V(3.141592653589793) * v_cl({((v_t - v_ft) / V(0.3))}))).number()))));
            V v_pts = v_STAR.invoke(L"map"_k, {formula([&](Arguments args115) mutable -> V {
                V item116 = args115[0];
                V v_x = item116[0u];
                V v_y = item116[1u];
                return list({(v_cx + (((v_x * v_R) * v_e) * v_pop)), (v_cy + (((v_y * v_R) * v_e) * v_pop))});
            })});
            if(V(v_f > V(0))){
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(v_cx - (v_R * V(1.5))), (v_cy - (v_R * V(1.5))), ((v_R * V(1.5)) + (V(v_f >= V(1)) ? (v_R * V(1.5)) : V(0))), (v_R * V(3))});
                v_ctx.invoke(L"clip"_k);
                v_fillPoly({v_env, v_pts, v_ac, v_A});
                v_ctx.invoke(L"restore"_k);
            }
            v_stroke({v_env, v_pts, (V(v_f > V(0)) ? v_ac : v_SUB({v_env})), maximum({V(1.2), (V(1.6) * v_u)}), v_A, record({{L"close"_k, V(true)}, {L"join"_k, L"round"_v}})});
        }
        v_T({v_env, (v_rating * v_cl({((v_t - V(0.4)) / V(0.55))})).invoke(L"toFixed"_k, {V(1)}), (v_sp[L"x"_k] + v_w), (v_sp[L"y"_k] + (v_h / V(2))), (v_fs * V(1.15)), record({{L"al"_k, L"right"_v}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, (v_A * v_ein({v_t, V(0.3), V(0.3)}))}, {L"num"_k, V(1)}})});
        return {};
    })});
    v_D({L"xnBattery"_v, L"電池残量"_v, L"Status Icons"_v, list({L"pop"_v, L"graphic"_v, L"glitch"_v}), V(0.7), L"bars"_v, formula([=](Arguments args117) mutable -> V {
        V v_env = args117[0];
        V v_bb = args117[1];
        V v_p = args117[2];
        V v_t = args117[3];
        V v_o = args117[4];
        V v_u = args117[5];
        V v_fs = (v_FS({v_env}) * V(0.9));
        V v_hh = (v_fs * V(1.05));
        V v_nn = v_noNo({v_env});
        V v_nt = v_noTime({v_env});
        V v_sigW = (V(26) * v_u);
        V v_batW = (V(34) * v_u);
        V v_pcW = (v_nn ? V(0) : (v_fs * V(2.5)));
        V v_tmW = (v_nt ? V(0) : (v_fs * V(3.2)));
        V v_g = (v_fs * V(0.7));
        V v_w = ((((((v_sigW + v_g) + v_tmW) + (v_tmW ? v_g : V(0))) + v_pcW) + v_batW) + (V(4) * v_u));
        V v_sp = v_spot({v_env, v_bb, v_w, v_hh, assign({record(), v_p, record({{L"corner"_k, V(true)}})}), (V(20) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_cy = (v_sp[L"y"_k] + (v_hh / V(2)));
        V v_x = v_sp[L"x"_k];
        for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
            verifyBudget();
            V v_e = v_ein({v_t, V(0.25), (V(0.1) + (v_i * V(0.12))), v_E[L"outCubic"_k]});
            V v_bhh = (v_hh * (V(0.3) + (V(0.23) * v_i)));
            v_box({v_env, (v_x + ((v_i * V(7)) * v_u)), ((v_sp[L"y"_k] + v_hh) - (v_bhh * (V(0.4) + (V(0.6) * v_e)))), (V(4.5) * v_u), (v_bhh * (V(0.4) + (V(0.6) * v_e))), v_c, (v_A * (V(0.25) + (V(0.75) * v_e)))});
        }
        (v_x += (v_sigW + v_g));
        if(v_tmW){
            V v_mm = (root[L"h"_k]({v_p[L"seed"_k], V(2)}) % V(60));
            V v_hr = (V(1) + (root[L"h"_k]({v_p[L"seed"_k], V(1)}) % V(12)));
            v_T({v_env, (L""_v + string(v_hr) + L":"_v + string(v_pad2({((v_mm + V(std::floor(((v_env[L"lt"_k] / V(2))).number()))) % V(60))}))), v_x, v_cy, v_fs, record({{L"c"_k, v_c}, {L"a"_k, (v_A * v_ein({v_t, V(0.3), V(0.1)}))}, {L"time"_k, V(1)}})});
            (v_x += (v_tmW + v_g));
        }
        V v_lvl = (v_cl({(V(1) - (V(0.85) * v_cl({(v_env[L"lt"_k] / maximum({V(0.3), ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"cut"_k][L"dur"_k])}))})))}) * v_ein({v_t, V(0.5), V(0.15)}));
        V v_low = V(v_lvl < V(0.3));
        v_T({v_env, (round((v_lvl * V(100))) + L"%"_v), ((v_x + v_pcW) - (v_fs * V(0.4))), v_cy, (v_fs * V(0.9)), record({{L"al"_k, L"right"_v}, {L"c"_k, v_c}, {L"a"_k, (v_A * v_ein({v_t, V(0.3), V(0.15)}))}, {L"num"_k, V(1)}})});
        (v_x += v_pcW);
        v_rr({v_env, v_x, (v_sp[L"y"_k] + (v_hh * V(0.08))), v_batW, (v_hh * V(0.84)), (V(3) * v_u), V(nullptr), (v_A * v_ein({v_t, V(0.3)})), v_c, maximum({V(1), (V(1.3) * v_u)})});
        v_box({v_env, ((v_x + v_batW) + (V(1.5) * v_u)), (v_cy - (v_hh * V(0.16))), (V(2.5) * v_u), (v_hh * V(0.32)), v_c, (v_A * v_ein({v_t, V(0.3)}))});
        V v_blink = (([&](V t)->V{return bool(t) ? V((V(std::floor(((v_env[L"lt"_k] * V(4))).number())) % V(2)) == V(0)) : t;})(v_low) ? V(0.45) : V(1));
        v_rr({v_env, (v_x + (V(3) * v_u)), ((v_sp[L"y"_k] + (v_hh * V(0.08))) + (V(3) * v_u)), maximum({V(0), ((v_batW - (V(6) * v_u)) * v_lvl)}), ((v_hh * V(0.84)) - (V(6) * v_u)), (V(1.5) * v_u), (v_low ? v_ACC({v_env}) : v_c), (v_A * v_blink)});
        return {};
    })});
    V v_SL_LABS = list({list({L"TEMPO"_v, L"PITCH"_v, L"REVERB"_v}), list({L"GAIN"_v, L"PAN"_v, L"ECHO"_v}), list({L"WARMTH"_v, L"BLUR"_v, L"GRAIN"_v}), list({L"想い"_v, L"距離"_v, L"温度"_v}), list({L"きもち"_v, L"ことば"_v, L"おと"_v})});
    v_D({L"xnSliders"_v, L"スライダー"_v, L"Sliders"_v, list({L"pop"_v, L"graphic"_v, L"editorial"_v}), V(1), L"bars"_v, formula([=](Arguments args118) mutable -> V {
        V v_env = args118[0];
        V v_bb = args118[1];
        V v_p = args118[2];
        V v_t = args118[3];
        V v_o = args118[4];
        V v_u = args118[5];
        V v_fs = (v_FS({v_env}) * V(0.85));
        V v_bf = v_bodyF({v_env});
        V v_n = minimum({V(3), (V(1) + v_p[L"n"_k])});
        V v_labs = v_SL_LABS[(v_p[L"v"_k] % (v_hasCJK({v_cutText({v_env})}) ? V(5) : V(3)))];
        V v_rh = (v_fs * V(2.1));
        V v_tr = (V(150) * v_u);
        V v_nn = v_noNo({v_env});
        V v_lw0 = (maximum(flatten({v_labs.invoke(L"slice"_k, {V(0), v_n}).invoke(L"map"_k, {formula([&](Arguments args119) mutable -> V {
            V v_s = args119[0];
            return v_tw({v_env, v_s, v_fs, v_bf, V(0.1)});
        })})}).items()) + (v_fs * V(0.9)));
        V v_w = ((v_lw0 + v_tr) + (v_nn ? (V(8) * v_u) : (v_fs * V(2.2))));
        V v_h = (v_n * v_rh);
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_ac = v_ACC({v_env});
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_e = v_ein({v_t, V(0.4), (v_i * V(0.08))});
            V v_y = (v_sp[L"y"_k] + (v_rh * (v_i + V(0.5))));
            V v_x0 = (v_sp[L"x"_k] + v_lw0);
            V v_tgt = (V(0.2) + (V(0.7) * root[L"r"_k]({v_p[L"seed"_k], v_i, V(4)})));
            V v_v = ((v_tgt * v_ein({v_t, V(0.6), (V(0.3) + (v_i * V(0.18))), formula([=](Arguments args120) mutable -> V {
                V v_z = args120[0];
                return v_E[L"outBack"_k]({v_z, V(1.3)});
            })})) + (((V(0.03) * V(std::sin((((v_env[L"ltb"_k] * V(1.7)) + (v_i * V(2)))).number()))) * v_env[L"fx"_k][L"motion"_k]) * v_cl({(v_t - V(1))})));
            V v_kx = (v_x0 + ((v_tr * v_cl({v_v})) * v_e));
            v_T({v_env, v_labs[v_i], v_sp[L"x"_k], v_y, v_fs, record({{L"f"_k, v_bf}, {L"tr"_k, V(0.1)}, {L"a"_k, ((v_A * v_e) * V(0.9))}})});
            v_segs({v_env, list({list({v_x0, v_y, (v_x0 + (v_tr * v_e)), v_y})}), v_SUB({v_env}), maximum({V(2), (V(3) * v_u)}), (v_A * V(0.4)), L"round"_v});
            v_segs({v_env, list({list({v_x0, v_y, v_kx, v_y})}), v_ac, maximum({V(2), (V(3) * v_u)}), v_A, L"round"_v});
            v_dot({v_env, v_kx, v_y, ((V(7) * v_u) * v_e), v_env[L"sc"_k][L"fg"_k], v_A});
            v_dot({v_env, v_kx, v_y, ((V(3) * v_u) * v_e), v_env[L"sc"_k][L"bg"_k], v_A});
            v_T({v_env, v_pad2({(v_cl({v_v}) * V(100))}), (v_sp[L"x"_k] + v_w), v_y, v_fs, record({{L"al"_k, L"right"_v}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, (v_A * v_e)}, {L"num"_k, V(1)}})});
        }
        return {};
    })});
    V v_DD_OPTS = list({list({L"Verse"_v, L"Chorus"_v, L"Bridge"_v}), list({L"Soft"_v, L"Normal"_v, L"Loud"_v}), list({L"Slow"_v, L"Mid"_v, L"Fast"_v}), list({L"きのう"_v, L"きょう"_v, L"あした"_v}), list({L"ひとり"_v, L"ふたり"_v, L"みんな"_v})});
    v_D({L"xnDropdown"_v, L"プルダウン"_v, L"Dropdown"_v, list({L"pop"_v, L"graphic"_v}), V(0.8), L"shapes"_v, formula([=](Arguments args121) mutable -> V {
        V v_env = args121[0];
        V v_bb = args121[1];
        V v_p = args121[2];
        V v_t = args121[3];
        V v_o = args121[4];
        V v_u = args121[5];
        V v_fs = (v_FS({v_env}) * V(0.92));
        V v_bf = v_bodyF({v_env});
        V v_opts = v_DD_OPTS[(v_p[L"v"_k] % (v_hasCJK({v_cutText({v_env})}) ? V(5) : V(3)))];
        V v_rh = (v_fs * V(1.9));
        V v_sel = (V(1) + (root[L"h"_k]({v_p[L"seed"_k], V(2)}) % V(2)));
        V v_w = (maximum(flatten({v_opts.invoke(L"map"_k, {formula([&](Arguments args122) mutable -> V {
            V v_s = args122[0];
            return v_tw({v_env, v_s, v_fs, v_bf});
        })})}).items()) + (v_fs * V(3.4)));
        V v_h = ((v_rh * V(4)) + (V(6) * v_u));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_ac = v_ACC({v_env});
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_lw = maximum({V(1), (V(1.3) * v_u)});
        V v_dur = maximum({V(0.6), ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"cut"_k][L"dur"_k])});
        V v_tc = minimum({V(1.45), (v_dur * V(0.62))});
        V v_open = (v_ein({v_t, V(0.3), V(0.3)}) * (V(1) - v_ein({v_t, V(0.25), v_tc, v_E[L"inOutCubic"_k]})));
        V v_closed = V(v_t > (v_tc + V(0.1)));
        V v_e = v_ein({v_t, V(0.35)});
        v_rr({v_env, v_sp[L"x"_k], v_sp[L"y"_k], (v_w * v_e), v_rh, (V(5) * v_u), V(nullptr), v_A, (v_closed ? v_ac : v_c), v_lw});
        v_T({v_env, v_opts[(v_closed ? v_sel : V(0))], (v_sp[L"x"_k] + (v_fs * V(0.8))), (v_sp[L"y"_k] + (v_rh / V(2))), v_fs, record({{L"f"_k, v_bf}, {L"c"_k, v_c}, {L"a"_k, (v_A * v_ein({v_t, V(0.3), V(0.1)}))}})});
        V v_kx = ((v_sp[L"x"_k] + v_w) - (v_fs * V(1.1)));
        V v_ky = (v_sp[L"y"_k] + (v_rh / V(2)));
        V v_k = (v_fs * V(0.28));
        V v_fl = (V(1) - (V(2) * v_open));
        v_stroke({v_env, list({list({(v_kx - v_k), (v_ky - ((v_k * V(0.5)) * v_fl))}), list({v_kx, (v_ky + ((v_k * V(0.5)) * v_fl))}), list({(v_kx + v_k), (v_ky - ((v_k * V(0.5)) * v_fl))})}), (v_closed ? v_ac : v_c), (v_lw * V(1.2)), (v_A * v_e)});
        if(V(v_open > V(0.01))){
            V v_ly = ((v_sp[L"y"_k] + v_rh) + (V(6) * v_u));
            V v_lh = ((v_rh * V(3)) * v_open);
            V v_ctx = v_env[L"ctx"_k];
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(v_sp[L"x"_k] - V(2)), (v_ly - V(1)), (v_w + V(4)), (v_lh + V(2))});
            v_ctx.invoke(L"clip"_k);
            v_rr({v_env, v_sp[L"x"_k], v_ly, v_w, (v_rh * V(3)), (V(5) * v_u), V(nullptr), v_A, v_SUB({v_env}), v_lw});
            V v_hl = v_lerp({V(0), v_sel, v_ein({v_t, V(0.45), V(0.6), v_E[L"inOutCubic"_k]})});
            v_rr({v_env, (v_sp[L"x"_k] + (V(3) * v_u)), ((v_ly + (v_rh * v_hl)) + (V(3) * v_u)), (v_w - (V(6) * v_u)), (v_rh - (V(6) * v_u)), (V(3) * v_u), v_ac, (v_A * V(0.9))});
            v_opts.invoke(L"forEach"_k, {formula([&](Arguments args123) mutable -> V {
                V v_s = args123[0];
                V v_i = args123[1];
                return v_T({v_env, v_s, (v_sp[L"x"_k] + (v_fs * V(0.8))), (v_ly + (v_rh * (v_i + V(0.5)))), v_fs, record({{L"f"_k, v_bf}, {L"c"_k, (V(V(std::abs(((v_hl - v_i)).number())) < V(0.5)) ? v_onC({v_env, v_ac}) : v_SUB({v_env}))}, {L"a"_k, v_A}})});
            })});
            v_ctx.invoke(L"restore"_k);
        }
        return {};
    })});
    v_D({L"xnPager"_v, L"ページ送り"_v, L"Pager"_v, list({L"pop"_v, L"graphic"_v, L"editorial"_v}), V(1), L"dots"_v, formula([=](Arguments args124) mutable -> V {
        V v_env = args124[0];
        V v_bb = args124[1];
        V v_p = args124[2];
        V v_t = args124[3];
        V v_o = args124[4];
        V v_u = args124[5];
        V v_fs = (v_FS({v_env}) * V(0.95));
        V v_c = (v_fs * V(1.9));
        V v_g = (v_fs * V(0.35));
        V v_n = V(5);
        V v_ln = (v_env[L"cut"_k][L"line"_k] | V(0));
        V v_base = (V(std::floor(((v_ln / v_n)).number())) * v_n);
        V v_act = (v_ln % v_n);
        V v_nn = v_noNo({v_env});
        V v_w = (((v_n + V(2)) * v_c) + ((v_n + V(1)) * v_g));
        V v_sp = v_band({v_env, v_bb, v_w, v_c, v_p, ((V(24) * v_u) + (v_bh({v_bb}) * V(0.05)))});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_ac = v_ACC({v_env});
        V v_lw = maximum({V(1), (V(1.3) * v_u)});
        V v_cx = formula([=](Arguments args125) mutable -> V {
            V v_i = args125[0];
            return ((v_sp[L"x"_k] + ((v_i + V(1)) * (v_c + v_g))) + (v_c / V(2)));
        });
        V v_cy = (v_sp[L"y"_k] + (v_c / V(2)));
        V v_k = (v_fs * V(0.3));
        V v_eA = v_ein({v_t, V(0.3)});
        V v_eB = v_ein({v_t, V(0.3), V(0.1)});
        v_stroke({v_env, list({list({((v_sp[L"x"_k] + (v_c / V(2))) + (v_k * V(0.5))), (v_cy - v_k)}), list({((v_sp[L"x"_k] + (v_c / V(2))) - (v_k * V(0.5))), v_cy}), list({((v_sp[L"x"_k] + (v_c / V(2))) + (v_k * V(0.5))), (v_cy + v_k)})}), v_SUB({v_env}), (v_lw * V(1.2)), (v_A * v_eA)});
        v_stroke({v_env, list({list({(((v_sp[L"x"_k] + v_w) - (v_c / V(2))) - (v_k * V(0.5))), (v_cy - v_k)}), list({(((v_sp[L"x"_k] + v_w) - (v_c / V(2))) + (v_k * V(0.5))), v_cy}), list({(((v_sp[L"x"_k] + v_w) - (v_c / V(2))) - (v_k * V(0.5))), (v_cy + v_k)})}), v_env[L"sc"_k][L"fg"_k], (v_lw * V(1.2)), (v_A * v_eB)});
        V v_from = (V(v_act == V(0)) ? V(0) : (v_act - V(1)));
        V v_pos = v_lerp({v_from, v_act, v_ein({v_t, V(0.4), V(0.4), formula([=](Arguments args126) mutable -> V {
            V v_z = args126[0];
            return v_E[L"outBack"_k]({v_z, V(1.5)});
        })})});
        V v_hx = v_lerp({v_cx({v_from}), v_cx({v_act}), v_ein({v_t, V(0.4), V(0.4), formula([=](Arguments args127) mutable -> V {
            V v_z = args127[0];
            return v_E[L"outBack"_k]({v_z, V(1.5)});
        })})});
        v_rr({v_env, (v_hx - (v_c / V(2))), v_sp[L"y"_k], v_c, v_c, (v_p[L"big"_k] ? (v_c / V(2)) : (V(4) * v_u)), v_ac, (v_A * v_ein({v_t, V(0.3), V(0.15)}))});
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_e = v_ein({v_t, V(0.3), (V(0.04) * v_i), v_E[L"outCubic"_k]});
            V v_on = V(V(std::abs(((v_pos - v_i)).number())) < V(0.5));
            if(V(!v_on)){
                v_rr({v_env, (v_cx({v_i}) - (v_c / V(2))), v_sp[L"y"_k], v_c, v_c, (v_p[L"big"_k] ? (v_c / V(2)) : (V(4) * v_u)), V(nullptr), ((v_A * v_e) * V(0.5)), v_SUB({v_env}), v_lw});
            }
            if(v_nn){
                v_dot({v_env, v_cx({v_i}), v_cy, ((V(3) * v_u) * v_e), (v_on ? v_onC({v_env, v_ac}) : v_SUB({v_env})), v_A});
            }else{
                v_T({v_env, string(((v_base + v_i) + V(1))), v_cx({v_i}), v_cy, v_fs, record({{L"al"_k, L"center"_v}, {L"tr"_k, V(0)}, {L"c"_k, (v_on ? v_onC({v_env, v_ac}) : v_SUB({v_env}))}, {L"a"_k, (v_A * v_e)}, {L"num"_k, V(1)}})});
            }
        }
        return {};
    })});
    v_D({L"xnSearch"_v, L"検索窓"_v, L"Search Field"_v, list({L"pop"_v, L"graphic"_v, L"editorial"_v}), V(1), L"shapes"_v, formula([=](Arguments args128) mutable -> V {
        V v_env = args128[0];
        V v_bb = args128[1];
        V v_p = args128[2];
        V v_t = args128[3];
        V v_o = args128[4];
        V v_u = args128[5];
        V v_fs = v_FS({v_env});
        V v_bf = v_bodyF({v_env});
        V v_q = v_clip({v_cutText({v_env}), V(12)});
        V v_cj = v_hasCJK({v_q});
        V v_hgt = (v_fs * V(2.3));
        V v_w = v_cl({(v_tw({v_env, v_q, v_fs, v_bf}) + (v_fs * V(4.2))), (V(230) * v_u), (V(420) * v_u)});
        V v_h = (v_hgt + (v_fs * V(1.7)));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_lw = maximum({V(1), (V(1.4) * v_u)});
        V v_e = v_ein({v_t, V(0.4)});
        v_rr({v_env, (v_sp[L"x"_k] + ((v_w * (V(1) - v_e)) / V(2))), v_sp[L"y"_k], (v_w * v_e), v_hgt, (v_p[L"big"_k] ? (V(5) * v_u) : (v_hgt / V(2))), V(nullptr), v_A, v_c, v_lw});
        V v_mx = (v_sp[L"x"_k] + (v_fs * V(1.3)));
        V v_my = (v_sp[L"y"_k] + (v_hgt / V(2)));
        V v_mr = (v_fs * V(0.36));
        v_ring({v_env, v_mx, (v_my - (v_mr * V(0.2))), (v_mr * v_e), v_SUB({v_env}), (v_lw * V(1.2)), v_A});
        v_segs({v_env, list({list({(v_mx + (v_mr * V(0.7))), (v_my + (v_mr * V(0.5))), (v_mx + (v_mr * V(1.35))), (v_my + (v_mr * V(1.15)))})}), v_SUB({v_env}), (v_lw * V(1.4)), (v_A * v_e), L"round"_v});
        V v_cs = v_chars({v_q});
        V v_dT = minimum({V(0.7), (v_cs[L"length"_k] * V(0.07))});
        V v_k = V(std::floor((((v_cs[L"length"_k] * v_cl({((v_t - V(0.3)) / v_dT)})) + V(0.000001))).number()));
        V v_s = v_cs.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v});
        V v_tx = (v_sp[L"x"_k] + (v_fs * V(2.4)));
        v_T({v_env, v_s, v_tx, v_my, v_fs, record({{L"f"_k, v_bf}, {L"c"_k, v_c}, {L"a"_k, (v_A * V(0.9))}})});
        V v_done = V(v_t > ((V(0.3) + v_dT) + V(0.15)));
        if(([&](V t)->V{return bool(t) ? t : V((V(std::floor(((v_env[L"lt"_k] * V(2.4))).number())) % V(2)) == V(0));})(V(!v_done))){
            v_segs({v_env, list({list({((v_tx + v_tw({v_env, v_s, v_fs, v_bf})) + (V(3) * v_u)), (v_my - (v_fs * V(0.6))), ((v_tx + v_tw({v_env, v_s, v_fs, v_bf})) + (V(3) * v_u)), (v_my + (v_fs * V(0.6)))})}), v_ACC({v_env}), maximum({V(1.5), (V(2) * v_u)}), (v_A * v_cl({((v_t - V(0.2)) * V(5))}))});
        }
        if(v_done){
            V v_e2 = v_ein({v_t, V(0.3), ((V(0.3) + v_dT) + V(0.15))});
            V v_n = (V(100) + (root[L"h"_k]({v_p[L"seed"_k], V(9)}) % V(9000)));
            V v_ns = v_n.invoke(L"toLocaleString"_k, {L"en-US"_v});
            v_T({v_env, (v_noNo({v_env}) ? (v_cj ? L"検索結果"_v : L"results"_v) : (v_cj ? (L"約 "_v + string(v_ns) + L" 件"_v) : (L""_v + string(v_ns) + L" results"_v))), (v_sp[L"x"_k] + (v_fs * V(1))), ((v_sp[L"y"_k] + v_hgt) + (v_fs * V(1))), (v_fs * V(0.8)), record({{L"f"_k, v_bf}, {L"a"_k, ((v_A * v_e2) * V(0.85))}})});
        }
        return {};
    })});
    v_D({L"xnKeycaps"_v, L"キーの列"_v, L"Keycaps"_v, list({L"pop"_v, L"graphic"_v, L"glitch"_v}), V(0.9), L"shapes"_v, formula([=](Arguments args129) mutable -> V {
        V v_env = args129[0];
        V v_bb = args129[1];
        V v_p = args129[2];
        V v_t = args129[3];
        V v_o = args129[4];
        V v_u = args129[5];
        V v_rj = v_syllables({v_cutText({v_env})}).invoke(L"filter"_k, {formula([&](Arguments args130) mutable -> V {
            V v_q = args130[0];
            return v_q[V(1)];
        })}).invoke(L"map"_k, {formula([&](Arguments args131) mutable -> V {
            V v_q = args131[0];
            return v_q[V(0)];
        })}).invoke(L"join"_k, {L""_v});
        V v_ks = v_chars({v_rj.invoke(L"toUpperCase"_k)}).invoke(L"filter"_k, {formula([&](Arguments args132) mutable -> V {
            V v_c = args132[0];
            return regex(L"[A-Z]", L"").invoke(L"test"_k, {v_c});
        })}).invoke(L"slice"_k, {V(0), V(8)});
        if(V(!v_ks[L"length"_k])){
            (v_ks = v_chars({L"LYRIC"_v}));
        }
        V v_fs = (v_FS({v_env}) * V(0.9));
        V v_k = (v_fs * V(2));
        V v_g = (v_fs * V(0.35));
        V v_n = v_ks[L"length"_k];
        V v_ew = (v_k * V(1.8));
        V v_w = ((v_n * (v_k + v_g)) + v_ew);
        V v_h = (v_k + (V(5) * v_u));
        V v_sp = v_band({v_env, v_bb, v_w, v_h, v_p, ((V(22) * v_u) + (v_bh({v_bb}) * V(0.05)))});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_ac = v_ACC({v_env});
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_lw = maximum({V(1), (V(1.3) * v_u)});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_e = v_ein({v_t, V(0.3), (v_i * V(0.035)), formula([=](Arguments args133) mutable -> V {
                V v_z = args133[0];
                return v_E[L"outBack"_k]({v_z, V(1.5)});
            })});
            if(V(v_e <= V(0))){
                continue;
            }
            V v_tp = (V(0.4) + (v_i * V(0.13)));
            V v_dt = (v_t - v_tp);
            V v_pr = (V(v_dt > V(0)) ? V(std::exp((((-v_dt) * V(9))).number())) : V(0));
            V v_kw = (V(v_i == v_n) ? v_ew : v_k);
            V v_x = (v_sp[L"x"_k] + (v_i * (v_k + v_g)));
            V v_y = ((v_sp[L"y"_k] + ((v_pr * V(4)) * v_u)) + (((V(1) - v_e) * V(8)) * v_u));
            V v_ent = V(v_i == v_n);
            v_rr({v_env, v_x, (v_sp[L"y"_k] + (V(5) * v_u)), v_kw, v_k, (V(5) * v_u), V(nullptr), ((v_A * v_e) * V(0.6)), v_SUB({v_env}), v_lw});
            v_rr({v_env, v_x, v_y, v_kw, v_k, (V(5) * v_u), v_env[L"sc"_k][L"bg"_k], (v_A * v_e)});
            v_rr({v_env, v_x, v_y, v_kw, v_k, (V(5) * v_u), v_ac, (((v_A * v_e) * v_pr) * V(0.9)), (([&](V t)->V{return bool(t) ? V(v_dt > V(0)) : t;})(v_ent) ? v_ac : v_c), v_lw});
            if(v_ent){
                v_stroke({v_env, list({list({(v_x + (v_kw * V(0.7))), (v_y + (v_k * V(0.3)))}), list({(v_x + (v_kw * V(0.7))), (v_y + (v_k * V(0.58)))}), list({(v_x + (v_kw * V(0.3))), (v_y + (v_k * V(0.58)))}), list({(v_x + (v_kw * V(0.42))), (v_y + (v_k * V(0.45)))}), list({(v_x + (v_kw * V(0.3))), (v_y + (v_k * V(0.58)))}), list({(v_x + (v_kw * V(0.42))), (v_y + (v_k * V(0.71)))})}), (V(v_pr > V(0.5)) ? v_onC({v_env, v_ac}) : v_c), (v_lw * V(1.2)), (v_A * v_e)});
            }else{
                v_T({v_env, v_ks[v_i], (v_x + (v_kw / V(2))), (v_y + (v_k / V(2))), v_fs, record({{L"al"_k, L"center"_v}, {L"tr"_k, V(0)}, {L"c"_k, (V(v_pr > V(0.5)) ? v_onC({v_env, v_ac}) : v_c)}, {L"a"_k, (v_A * v_e)}})});
            }
        }
        return {};
    })});
    v_D({L"xnTyping"_v, L"入力中"_v, L"Typing Dots"_v, list({L"pop"_v, L"emotional"_v, L"calm"_v}), V(0.8), L"dots"_v, formula([=](Arguments args134) mutable -> V {
        V v_env = args134[0];
        V v_bb = args134[1];
        V v_p = args134[2];
        V v_t = args134[3];
        V v_o = args134[4];
        V v_u = args134[5];
        V v_fs = (v_FS({v_env}) * V(0.8));
        V v_bf = v_bodyF({v_env});
        V v_R = ((V(5) * v_u) + ((V(1.5) * v_u) * v_p[L"n"_k]));
        V v_bwid = (v_R * V(11));
        V v_bht = (v_R * V(5.4));
        V v_cj = v_hasCJK({v_cutText({v_env})});
        V v_h = (v_bht + (v_fs * V(1.7)));
        V v_sp = v_spot({v_env, v_bb, (v_bwid + v_R), v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_rt = V(!V(!v_p[L"right"_k]));
        V v_e = v_ein({v_t, V(0.4), V(0.05), formula([=](Arguments args135) mutable -> V {
            V v_z = args135[0];
            return v_E[L"outBack"_k]({v_z, V(1.5)});
        })});
        if(V(v_e <= V(0))){
            return V{};
        }
        V v_x0 = (v_sp[L"x"_k] + (v_rt ? V(0) : v_R));
        V v_ax = (v_rt ? (v_x0 + v_bwid) : v_x0);
        V v_ay = (v_sp[L"y"_k] + v_bht);
        V v_ctx = v_env[L"ctx"_k];
        V v_fillC = (v_p[L"accent"_k] ? v_ACC({v_env}) : v_env[L"sc"_k][L"fg"_k]);
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_ax, v_ay});
        v_ctx.invoke(L"scale"_k, {v_e, v_e});
        v_ctx.invoke(L"translate"_k, {(-v_ax), (-v_ay)});
        v_rr({v_env, v_x0, v_sp[L"y"_k], v_bwid, v_bht, (v_bht / V(2)), v_fillC, (v_A * (v_p[L"accent"_k] ? V(0.95) : V(0.14))), (v_p[L"accent"_k] ? V(nullptr) : v_SUB({v_env})), maximum({V(1), (V(1.2) * v_u)})});
        v_dot({v_env, (v_ax + (((v_rt ? V(1) : (-V(1))) * v_R) * V(0.3))), (v_ay - (v_R * V(0.2))), (v_R * V(0.8)), v_fillC, (v_A * (v_p[L"accent"_k] ? V(0.95) : V(0.3)))});
        for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
            verifyBudget();
            V v_ph = (((v_env[L"ltb"_k] * V(1.5)) - (v_i * V(0.16))) % V(1));
            V v_b = (V(v_ph < V(0.4)) ? V(std::sin((((v_ph / V(0.4)) * V(3.141592653589793))).number())) : V(0));
            v_dot({v_env, ((v_x0 + (v_bwid / V(2))) + (((v_i - V(1)) * v_R) * V(2.6))), ((v_sp[L"y"_k] + (v_bht / V(2))) - ((v_b * v_R) * V(1.3))), (v_R * (V(0.85) + (V(0.15) * v_b))), (v_p[L"accent"_k] ? v_onC({v_env, v_fillC}) : v_env[L"sc"_k][L"fg"_k]), (v_A * (V(0.55) + (V(0.45) * v_b)))});
        }
        v_ctx.invoke(L"restore"_k);
        v_T({v_env, (v_cj ? L"入力中…"_v : L"typing…"_v), (v_rt ? ((v_x0 + v_bwid) - v_R) : (v_x0 + v_R)), ((v_sp[L"y"_k] + v_bht) + (v_fs * V(1))), v_fs, record({{L"f"_k, v_bf}, {L"al"_k, (v_rt ? L"right"_v : L"left"_v)}, {L"a"_k, ((v_A * v_ein({v_t, V(0.3), V(0.3)})) * V(0.85))}})});
        return {};
    })});
    V v_MONTHS = list({L"JAN"_v, L"FEB"_v, L"MAR"_v, L"APR"_v, L"MAY"_v, L"JUN"_v, L"JUL"_v, L"AUG"_v, L"SEP"_v, L"OCT"_v, L"NOV"_v, L"DEC"_v});
    v_D({L"xnCalendar"_v, L"カレンダー"_v, L"Mini Calendar"_v, list({L"pop"_v, L"editorial"_v, L"emotional"_v}), V(0.8), L"grid"_v, formula([=](Arguments args136) mutable -> V {
        V v_env = args136[0];
        V v_bb = args136[1];
        V v_p = args136[2];
        V v_t = args136[3];
        V v_o = args136[4];
        V v_u = args136[5];
        if(v_noNo({v_env})){
            return V{};
        }
        V v_fs = (v_FS({v_env}) * V(0.72));
        V v_cw = (v_fs * V(1.75));
        V v_chh = (v_fs * V(1.5));
        V v_mo = (root[L"h"_k]({v_p[L"seed"_k], V(1)}) % V(12));
        V v_off = (root[L"h"_k]({v_p[L"seed"_k], V(2)}) % V(7));
        V v_days = list({V(31), V(28), V(31), V(30), V(31), V(30), V(31), V(31), V(30), V(31), V(30), V(31)})[v_mo];
        V v_rowsN = V(std::ceil((((v_off + v_days) / V(7))).number()));
        V v_w = (v_cw * V(7));
        V v_h = ((v_fs * V(1.9)) + (v_chh * (v_rowsN + V(1))));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_ac = v_ACC({v_env});
        V v_today = (V(1) + (((((v_env[L"cut"_k][L"line"_k] | V(0)) * V(7)) + ((v_env[L"cut"_k][L"index"_k] | V(0)) * V(3))) + root[L"h"_k]({v_p[L"seed"_k], V(3)})) % v_days));
        V v_e0 = v_ein({v_t, V(0.4)});
        v_T({v_env, v_MONTHS[v_mo], (v_sp[L"x"_k] + (v_cw * V(0.15))), (v_sp[L"y"_k] + (v_fs * V(0.6))), (v_fs * V(1.25)), record({{L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, (v_A * v_e0)}, {L"tr"_k, V(0.14)}})});
        v_segs({v_env, list({list({v_sp[L"x"_k], (v_sp[L"y"_k] + (v_fs * V(1.55))), (v_sp[L"x"_k] + (v_w * v_e0)), (v_sp[L"y"_k] + (v_fs * V(1.55)))})}), v_SUB({v_env}), maximum({V(1), v_u}), (v_A * V(0.7))});
        V v_y0 = (v_sp[L"y"_k] + (v_fs * V(1.9)));
        L"SMTWTFS"_v.invoke(L"split"_k, {L""_v}).invoke(L"forEach"_k, {formula([&](Arguments args137) mutable -> V {
            V v_d = args137[0];
            V v_i = args137[1];
            return v_T({v_env, v_d, (v_sp[L"x"_k] + (v_cw * (v_i + V(0.5)))), (v_y0 + (v_chh * V(0.5))), (v_fs * V(0.85)), record({{L"al"_k, L"center"_v}, {L"tr"_k, V(0)}, {L"a"_k, ((v_A * v_ein({v_t, V(0.3), (V(0.05) + (v_i * V(0.02)))})) * (V(v_i == V(0)) ? V(1) : V(0.7)))}, {L"c"_k, (V(v_i == V(0)) ? v_ac : v_SUB({v_env}))}})});
        })});
        for(V v_d = V(1); V(v_d <= v_days); (v_d++)){
            verifyBudget();
            V v_k = ((v_off + v_d) - V(1));
            V v_col = (v_k % V(7));
            V v_row = V(std::floor(((v_k / V(7))).number()));
            V v_e = v_ein({v_t, V(0.3), ((V(0.12) + (v_row * V(0.07))) + (v_col * V(0.012))), v_E[L"outCubic"_k]});
            if(V(v_e <= V(0))){
                continue;
            }
            V v_x = (v_sp[L"x"_k] + (v_cw * (v_col + V(0.5))));
            V v_y = (v_y0 + (v_chh * (v_row + V(1.5))));
            V v_is = V(v_d == v_today);
            if(v_is){
                V v_ce = v_ein({v_t, V(0.4), V(0.65), v_E[L"inOutCubic"_k]});
                v_ring({v_env, v_x, v_y, (v_chh * V(0.62)), v_ac, maximum({V(1.2), (V(1.6) * v_u)}), v_A, ((-V(3.141592653589793)) / V(2)), (((-V(3.141592653589793)) / V(2)) + (v_TAU * v_ce))});
            }
            v_T({v_env, string(v_d), v_x, (v_y + (((V(1) - v_e) * V(4)) * v_u)), v_fs, record({{L"al"_k, L"center"_v}, {L"tr"_k, V(0)}, {L"c"_k, (v_is ? v_env[L"sc"_k][L"fg"_k] : v_SUB({v_env}))}, {L"a"_k, ((v_A * v_e) * (v_is ? V(1) : (V(v_col == V(0)) ? V(0.85) : V(0.7))))}, {L"num"_k, V(1)}})});
        }
        return {};
    })});
    v_D({L"xnClock"_v, L"時計"_v, L"Clock Face"_v, list({L"calm"_v, L"emotional"_v, L"editorial"_v}), V(0.9), L"rings"_v, formula([=](Arguments args138) mutable -> V {
        V v_env = args138[0];
        V v_bb = args138[1];
        V v_p = args138[2];
        V v_t = args138[3];
        V v_o = args138[4];
        V v_u = args138[5];
        if(v_noTime({v_env})){
            return V{};
        }
        V v_fs = (v_FS({v_env}) * V(0.85));
        V v_R = ((V(38) * v_u) + ((V(9) * v_u) * v_p[L"n"_k]));
        V v_w = (v_R * V(2.1));
        V v_h = ((v_R * V(2.1)) + (v_fs * V(1.7)));
        V v_sp = v_spot({v_env, v_bb, v_w, v_h, v_p, (V(22) * v_u)});
        V v_A = (v_o * (v_sp[L"ok"_k] ? V(1) : V(0.3)));
        V v_cx = (v_sp[L"x"_k] + (v_w / V(2)));
        V v_cy = (v_sp[L"y"_k] + (v_R * V(1.05)));
        V v_c = v_env[L"sc"_k][L"fg"_k];
        V v_ac = v_ACC({v_env});
        V v_lw = maximum({V(1), (V(1.4) * v_u)});
        V v_e = v_ein({v_t, V(0.55), V(0), v_E[L"inOutCubic"_k]});
        v_ring({v_env, v_cx, v_cy, v_R, v_c, v_lw, v_A, ((-V(3.141592653589793)) / V(2)), (((-V(3.141592653589793)) / V(2)) + (v_TAU * v_e))});
        V v_tk = list({});
        V v_tk2 = list({});
        for(V v_i = V(0); V(v_i < V(60)); (v_i++)){
            verifyBudget();
            if(V((v_i / V(60)) > v_e)){
                break;
            }
            if(([&](V t)->V{return bool(t) ? V(!v_p[L"big"_k]) : t;})((v_i % V(5)))){
                continue;
            }
            V v_a = (((-V(3.141592653589793)) / V(2)) + ((v_i / V(60)) * v_TAU));
            V v_r0 = (v_R * (V((v_i % V(15)) == V(0)) ? V(0.8) : (V((v_i % V(5)) == V(0)) ? V(0.86) : V(0.93))));
            ((v_i % V(5)) ? v_tk2 : v_tk).invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_r0)), (v_cy + (V(std::sin((v_a).number())) * v_r0)), (v_cx + ((V(std::cos((v_a).number())) * v_R) * V(0.96))), (v_cy + ((V(std::sin((v_a).number())) * v_R) * V(0.96)))})});
        }
        v_segs({v_env, v_tk, v_c, v_lw, (v_A * V(0.9))});
        v_segs({v_env, v_tk2, v_SUB({v_env}), maximum({V(1), v_u}), (v_A * V(0.5))});
        V v_hr = (V(1) + (root[L"h"_k]({v_p[L"seed"_k], V(1)}) % V(12)));
        V v_mm = ((root[L"h"_k]({v_p[L"seed"_k], V(2)}) % V(12)) * V(5));
        V v_sw2 = v_ein({v_t, V(0.9), V(0.2), formula([=](Arguments args139) mutable -> V {
            V v_z = args139[0];
            return v_E[L"outBack"_k]({v_z, V(1.1)});
        })});
        V v_aM = (((-V(3.141592653589793)) / V(2)) + (((v_mm / V(60)) * v_TAU) * v_sw2));
        V v_aH = (((-V(3.141592653589793)) / V(2)) + (((((v_hr % V(12)) + (v_mm / V(60))) / V(12)) * v_TAU) * v_sw2));
        v_segs({v_env, list({list({v_cx, v_cy, (v_cx + ((V(std::cos((v_aH).number())) * v_R) * V(0.48))), (v_cy + ((V(std::sin((v_aH).number())) * v_R) * V(0.48)))})}), v_c, maximum({V(2.4), (V(3.6) * v_u)}), (v_A * v_e), L"round"_v});
        v_segs({v_env, list({list({v_cx, v_cy, (v_cx + ((V(std::cos((v_aM).number())) * v_R) * V(0.74))), (v_cy + ((V(std::sin((v_aM).number())) * v_R) * V(0.74)))})}), v_c, maximum({V(1.6), (V(2.4) * v_u)}), (v_A * v_e), L"round"_v});
        V v_s0 = V(std::floor((v_env[L"ltb"_k]).number()));
        V v_fr = (v_env[L"ltb"_k] - v_s0);
        V v_aS = (((-V(3.141592653589793)) / V(2)) + (((v_s0 + v_E[L"outBack"_k]({v_cl({(v_fr / V(0.2))}), V(2.2)})) / V(60)) * v_TAU));
        v_segs({v_env, list({list({(v_cx - ((V(std::cos((v_aS).number())) * v_R) * V(0.16))), (v_cy - ((V(std::sin((v_aS).number())) * v_R) * V(0.16))), (v_cx + ((V(std::cos((v_aS).number())) * v_R) * V(0.84))), (v_cy + ((V(std::sin((v_aS).number())) * v_R) * V(0.84)))})}), v_ac, maximum({V(1), (V(1.3) * v_u)}), (v_A * v_e)});
        v_dot({v_env, v_cx, v_cy, (V(3.5) * v_u), v_ac, (v_A * v_e)});
        v_T({v_env, (L""_v + string(v_pad2({v_hr})) + L":"_v + string(v_pad2({v_mm}))), v_cx, ((v_sp[L"y"_k] + (v_R * V(2.1))) + (v_fs * V(0.95))), v_fs, record({{L"al"_k, L"center"_v}, {L"a"_k, ((v_A * v_ein({v_t, V(0.3), V(0.5)})) * V(0.9))}, {L"time"_k, V(1)}, {L"tr"_k, V(0.12)}})});
        return {};
    })});
    v_D({L"xnTicker"_v, L"ティッカー"_v, L"Ticker Tape"_v, list({L"graphic"_v, L"glitch"_v, L"pop"_v, L"editorial"_v}), V(1.1), L"bars"_v, formula([=](Arguments args140) mutable -> V {
        V v_env = args140[0];
        V v_bb = args140[1];
        V v_p = args140[2];
        V v_t = args140[3];
        V v_o = args140[4];
        V v_u = args140[5];
        V item141 = v_env;
        V v_W = item141[L"W"_k];
        V v_H = item141[L"H"_k];
        V v_fs = v_FS({v_env});
        V v_bf = v_bodyF({v_env});
        V v_bhh = (v_fs * V(2.4));
        V v_nn = v_noNo({v_env});
        V v_src = v_clip({([&](V t)->V{return bool(t) ? t : L"lyric"_v;})(v_lineText({v_env})), V(30)});
        V v_top = V(!v_p[L"low"_k]);
        if(V((v_top ? v_bb[L"y0"_k] : (v_H - v_bb[L"y1"_k])) < (v_bhh + (V(14) * v_u)))){
            (v_top = V(!v_top));
        }
        V v_A = (v_o * (V((v_top ? v_bb[L"y0"_k] : (v_H - v_bb[L"y1"_k])) < (v_bhh + (V(4) * v_u))) ? V(0.3) : V(1)));
        V v_e = v_ein({v_t, V(0.45)});
        V v_y0 = (v_top ? ((-v_bhh) * (V(1) - v_e)) : (v_H - (v_bhh * v_e)));
        V v_cy = (v_y0 + (v_bhh / V(2)));
        v_box({v_env, V(0), v_y0, v_W, v_bhh, v_env[L"sc"_k][L"fg"_k], (v_A * V(0.07))});
        V v_ry = (v_top ? (v_y0 + v_bhh) : v_y0);
        V v_ex = (v_W * v_ein({v_t, V(0.6), V(0.05), v_E[L"inOutCubic"_k]}));
        v_segs({v_env, list({(v_p[L"right"_k] ? list({(v_W - v_ex), v_ry, v_W, v_ry}) : list({V(0), v_ry, v_ex, v_ry}))}), (v_p[L"accent"_k] ? v_ACC({v_env}) : v_env[L"sc"_k][L"fg"_k]), maximum({V(1.2), (V(1.6) * v_u)}), (v_A * V(0.9))});
        V v_wl = v_tw({v_env, v_src, v_fs, v_bf, V(0.05)});
        V v_g = (v_fs * V(1.1));
        V v_tri = (v_fs * V(0.5));
        V v_wd = (v_nn ? V(0) : (v_fs * V(3.2)));
        V v_per = ((((v_wl + v_g) + v_tri) + (v_wd ? ((v_fs * V(0.5)) + v_wd) : V(0))) + (v_g * V(1.6)));
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_sc0 = ((v_env[L"ltb"_k] * (V(50) + (V(60) * v_env[L"fx"_k][L"motion"_k]))) * v_u);
        V v_k0 = V(std::floor(((v_sc0 / v_per)).number()));
        V v_offx = (v_sc0 - (v_k0 * v_per));
        V v_cnt = minimum({V(40), (V(std::ceil(((v_W / v_per)).number())) + V(2))});
        for(V v_j = (-V(1)); V(v_j < v_cnt); (v_j++)){
            verifyBudget();
            V v_x = (V(v_dir > V(0)) ? ((v_j * v_per) + v_offx) : ((v_W - ((v_j * v_per) + v_offx)) - v_per));
            V v_id = (V(v_dir > V(0)) ? (v_j - v_k0) : (v_j - v_k0));
            if(([&](V t)->V{return bool(t) ? t : V((v_x + v_per) < V(0));})(V(v_x > v_W))){
                continue;
            }
            V v_up = V(root[L"r"_k]({v_p[L"seed"_k], v_id, V(1)}) < V(0.6));
            V v_c = (v_up ? v_ACC({v_env}) : v_SUB({v_env}));
            V v_txx = ((v_x + v_wl) + v_g);
            V v_s = (v_up ? (-V(1)) : V(1));
            v_T({v_env, v_src, v_x, v_cy, v_fs, record({{L"f"_k, v_bf}, {L"tr"_k, V(0.05)}, {L"c"_k, v_env[L"sc"_k][L"fg"_k]}, {L"a"_k, ((v_A * v_e) * V(0.8))}})});
            v_fillPoly({v_env, list({list({v_txx, (v_cy - ((v_s * v_tri) * V(0.45)))}), list({(v_txx + v_tri), (v_cy - ((v_s * v_tri) * V(0.45)))}), list({(v_txx + (v_tri / V(2))), (v_cy + ((v_s * v_tri) * V(0.45)))})}), v_c, (v_A * v_e)});
            if(v_wd){
                v_T({v_env, ((v_up ? L"+"_v : L"-"_v) + (V(0.1) + (root[L"r"_k]({v_p[L"seed"_k], v_id, V(2)}) * V(4.8))).invoke(L"toFixed"_k, {V(2)})), ((v_txx + v_tri) + (v_fs * V(0.5))), v_cy, (v_fs * V(0.88)), record({{L"c"_k, v_c}, {L"a"_k, (v_A * v_e)}, {L"num"_k, V(1)}})});
            }
        }
        return {};
    })});
}
}
