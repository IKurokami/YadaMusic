// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 09_render
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_render(V root){
    (root.at(L"makeEnv"_k) = formula([=](Arguments args1) mutable -> V {
        V v_ctx = args1[0];
        V v_plan = args1[1];
        V v_cut = args1[2];
        V v_sc = args1[3];
        V v_o = args1[4];
        V v_W = (v_o[L"zone"_k] ? v_o[L"zone"_k][L"w"_k] : v_plan[L"W"_k]);
        V v_H = (v_o[L"zone"_k] ? v_o[L"zone"_k][L"h"_k] : v_plan[L"H"_k]);
        V v_env = assign({record({{L"ctx"_k, v_ctx}, {L"W"_k, v_W}, {L"H"_k, v_H}, {L"sc"_k, v_sc}, {L"st"_k, v_plan[L"style"_k]}, {L"fx"_k, v_plan[L"fx"_k]}, {L"fps"_k, v_plan[L"fps"_k]}, {L"cut"_k, v_cut}, {L"plan"_k, v_plan}}), v_o});
        if(v_cut){
            (v_env.at(L"pIn"_k) = root[L"clamp"_k]({(v_o[L"lt"_k] / maximum({V(0.01), v_cut[L"inDur"_k]}))}));
            (v_env.at(L"pOut"_k) = (V(v_cut[L"outDur"_k] > V(0)) ? root[L"clamp"_k]({((v_o[L"lt"_k] - (v_cut[L"dur"_k] - v_cut[L"outDur"_k])) / v_cut[L"outDur"_k])}) : V(0)));
        }else{
            (v_env.at(L"pIn"_k) = V(1));
            (v_env.at(L"pOut"_k) = V(0));
        }
        V v_ghost = V(v_env[L"pass"_k] != L"main"_v);
        V v_colOf = formula([=](Arguments args2) mutable -> V {
            V v_c = args2[0];
            V v_g = args2[1];
            return (v_ghost ? (V(v_g == V(false)) ? V(nullptr) : v_env[L"passColor"_k]) : v_c);
        });
        (v_env.at(L"draw"_k) = formula([=](Arguments args3) mutable -> V {
            V v_it = args3[0];
            return root[L"drawItem"_k]({v_env, v_it});
        }));
        (v_env.at(L"rect"_k) = formula([=](Arguments args4) mutable -> V {
            V v_x = args4[0];
            V v_y = args4[1];
            V v_w = args4[2];
            V v_h = args4[3];
            V v_c = args4[4];
            V v_a = fallback(args4[5], V(1));
            V v_g = fallback(args4[6], V(true));
            V v_col = v_colOf({v_c, v_g});
            if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0));})(V(!v_col))){
                return V{};
            }
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"fillStyle"_k) = v_col);
            v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_w, v_h});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            return {};
        }));
        (v_env.at(L"line"_k) = formula([=](Arguments args5) mutable -> V {
            V v_pts = args5[0];
            V v_c = args5[1];
            V v_lw = fallback(args5[2], V(1));
            V v_a = fallback(args5[3], V(1));
            V v_g = fallback(args5[4], V(true));
            V v_col = v_colOf({v_c, v_g});
            if(([&](V t)->V{return bool(t) ? t : V(v_pts[L"length"_k] < V(2));})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0));})(V(!v_col)))){
                return V{};
            }
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"strokeStyle"_k) = v_col);
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            (v_ctx.at(L"lineJoin"_k) = L"miter"_v);
            (v_ctx.at(L"lineCap"_k) = L"butt"_v);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
            for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"lineTo"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)]});
            }
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            return {};
        }));
        (v_env.at(L"polyPartial"_k) = formula([=](Arguments args6) mutable -> V {
            V v_pts = args6[0];
            V v_e = args6[1];
            V v_c = args6[2];
            V v_lw = fallback(args6[3], V(1));
            V v_a = fallback(args6[4], V(1));
            V v_g = fallback(args6[5], V(true));
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_L = V(0);
            V v_seg = list({});
            for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
                verifyBudget();
                V v_d = V(std::hypot(((v_pts[v_i][V(0)] - v_pts[(v_i - V(1))][V(0)])).number(), ((v_pts[v_i][V(1)] - v_pts[(v_i - V(1))][V(1)])).number()));
                v_seg.invoke(L"push"_k, {v_d});
                (v_L += v_d);
            }
            V v_rem = (v_L * root[L"clamp"_k]({v_e}));
            V v_out = list({v_pts[V(0)]});
            for(V v_i = V(1); ([&](V t)->V{return bool(t) ? V(v_rem > V(0)) : t;})(V(v_i < v_pts[L"length"_k])); (v_i++)){
                verifyBudget();
                V v_d = v_seg[(v_i - V(1))];
                if(V(v_rem >= v_d)){
                    v_out.invoke(L"push"_k, {v_pts[v_i]});
                    (v_rem -= v_d);
                }else{
                    V v_k = (v_rem / v_d);
                    v_out.invoke(L"push"_k, {list({root[L"lerp"_k]({v_pts[(v_i - V(1))][V(0)], v_pts[v_i][V(0)], v_k}), root[L"lerp"_k]({v_pts[(v_i - V(1))][V(1)], v_pts[v_i][V(1)], v_k})})});
                    (v_rem = V(0));
                }
            }
            v_env.invoke(L"line"_k, {v_out, v_c, v_lw, v_a, v_g});
            return {};
        }));
        (v_env.at(L"circle"_k) = formula([=](Arguments args7) mutable -> V {
            V v_cx = args7[0];
            V v_cy = args7[1];
            V v_r = args7[2];
            V v_fill = args7[3];
            V v_stroke = args7[4];
            V v_lw = fallback(args7[5], V(1));
            V v_a = fallback(args7[6], V(1));
            V v_g = fallback(args7[7], V(true));
            if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0));})(V(v_r <= V(0)))){
                return V{};
            }
            V v_f = (v_fill ? v_colOf({v_fill, v_g}) : V(nullptr));
            V v_s = (v_stroke ? v_colOf({v_stroke, v_g}) : V(nullptr));
            if(([&](V t)->V{return bool(t) ? V(!v_s) : t;})(V(!v_f))){
                return V{};
            }
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), root[L"TAU"_k]});
            if(v_f){
                (v_ctx.at(L"fillStyle"_k) = v_f);
                v_ctx.invoke(L"fill"_k);
            }
            if(v_s){
                (v_ctx.at(L"strokeStyle"_k) = v_s);
                (v_ctx.at(L"lineWidth"_k) = v_lw);
                v_ctx.invoke(L"stroke"_k);
            }
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            return {};
        }));
        (v_env.at(L"arc"_k) = formula([=](Arguments args8) mutable -> V {
            V v_cx = args8[0];
            V v_cy = args8[1];
            V v_r = args8[2];
            V v_a0 = args8[3];
            V v_a1 = args8[4];
            V v_c = args8[5];
            V v_lw = fallback(args8[6], V(1));
            V v_a = fallback(args8[7], V(1));
            V v_g = fallback(args8[8], V(true));
            V v_col = v_colOf({v_c, v_g});
            if(([&](V t)->V{return bool(t) ? t : V(v_r <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0));})(V(!v_col)))){
                return V{};
            }
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"strokeStyle"_k) = v_col);
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, (v_a0 * root[L"DEG"_k]), (v_a1 * root[L"DEG"_k])});
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            return {};
        }));
        (v_env.at(L"rrect"_k) = formula([=](Arguments args9) mutable -> V {
            V v_x = args9[0];
            V v_y = args9[1];
            V v_w = args9[2];
            V v_h = args9[3];
            V v_r = args9[4];
            V v_fill = args9[5];
            V v_a = fallback(args9[6], V(1));
            V v_g = fallback(args9[7], V(true));
            V v_stroke = args9[8];
            V v_lw = fallback(args9[9], V(1));
            if(([&](V t)->V{return bool(t) ? t : V(v_h <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_w <= V(0));})(V(v_a <= V(0))))){
                return V{};
            }
            V v_f = (v_fill ? (v_ghost ? v_colOf({v_fill, v_g}) : v_fill) : V(nullptr));
            V v_s = (v_stroke ? v_colOf({v_stroke, v_g}) : V(nullptr));
            if(([&](V t)->V{return bool(t) ? V(!v_s) : t;})(V(!v_f))){
                return V{};
            }
            (v_r = minimum({v_r, (v_w / V(2)), (v_h / V(2))}));
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
            v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), v_y, (v_x + v_w), (v_y + v_h), v_r});
            v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), (v_y + v_h), v_x, (v_y + v_h), v_r});
            v_ctx.invoke(L"arcTo"_k, {v_x, (v_y + v_h), v_x, v_y, v_r});
            v_ctx.invoke(L"arcTo"_k, {v_x, v_y, (v_x + v_w), v_y, v_r});
            v_ctx.invoke(L"closePath"_k);
            if(v_f){
                (v_ctx.at(L"fillStyle"_k) = v_f);
                v_ctx.invoke(L"fill"_k);
            }
            if(v_s){
                (v_ctx.at(L"strokeStyle"_k) = v_s);
                (v_ctx.at(L"lineWidth"_k) = v_lw);
                v_ctx.invoke(L"stroke"_k);
            }
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            return {};
        }));
        (v_env.at(L"poly"_k) = formula([=](Arguments args10) mutable -> V {
            V v_pts = args10[0];
            V v_c = args10[1];
            V v_a = fallback(args10[2], V(1));
            V v_g = fallback(args10[3], V(true));
            V v_col = v_colOf({v_c, v_g});
            if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0));})(V(!v_col))){
                return V{};
            }
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"fillStyle"_k) = v_col);
            v_ctx.invoke(L"beginPath"_k);
            v_pts.invoke(L"forEach"_k, {formula([&](Arguments args11) mutable -> V {
                V v_p = args11[0];
                V v_i = args11[1];
                return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
            })});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            return {};
        }));
        (v_env.at(L"blob"_k) = formula([=](Arguments args12) mutable -> V {
            V v_pts = args12[0];
            V v_c = args12[1];
            V v_a = fallback(args12[2], V(1));
            V v_g = fallback(args12[3], V(true));
            V v_col = v_colOf({v_c, v_g});
            if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0));})(V(!v_col))){
                return V{};
            }
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"fillStyle"_k) = v_col);
            v_ctx.invoke(L"beginPath"_k);
            V v_n = v_pts[L"length"_k];
            V v_mid = formula([=](Arguments args13) mutable -> V {
                V v_i = args13[0];
                return list({((v_pts[(v_i % v_n)][V(0)] + v_pts[((v_i + V(1)) % v_n)][V(0)]) / V(2)), ((v_pts[(v_i % v_n)][V(1)] + v_pts[((v_i + V(1)) % v_n)][V(1)]) / V(2))});
            });
            V v_m0 = v_mid({V(0)});
            v_ctx.invoke(L"moveTo"_k, {v_m0[V(0)], v_m0[V(1)]});
            for(V v_i = V(1); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                V v_p = v_pts[(v_i % v_n)];
                V v_m = v_mid({v_i});
                v_ctx.invoke(L"quadraticCurveTo"_k, {v_p[V(0)], v_p[V(1)], v_m[V(0)], v_m[V(1)]});
            }
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            return {};
        }));
        return v_env;
    }));
}
}
